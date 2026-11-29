#include "StatsNet.h"
#include "Sha256.h"

// KN_STATS_URL and KN_STATS_KEY of the build (engine/CMakeLists.txt): generated in the build folder, never in the sources
#include <kn_stats_config.h>
#include <obfuscate.h>

#include <AUI/Common/AException.h>
#include <AUI/Logging/ALogger.h>

#include <array>
#include <cstdlib>
#include <memory>

#if AUI_PLATFORM_EMSCRIPTEN
#include <emscripten/fetch.h>
#include <cstring>
#else
#include <AUI/Curl/ACurl.h>
#endif

namespace kn::stats {

namespace {
constexpr auto LOG_TAG = "Stats";

/// The shared secret of docs/ANALYTICS.md (the server's KUNI_STATS_KEY) and the server, as the build got them from its
/// environment. The game is open source: neither is in the repository. In the binary they are XOR-ed (AY_OBFUSCATE): no
/// plain `strings` of them. Not a secret from a player who digs deeper: the key only keeps random bots off the endpoint.
/// The literals are touched only by the compile-time obfuscator and sizeof: never an object of their own in the binary.
constexpr bool CONFIGURED = sizeof(KN_STATS_KEY) > 1 && sizeof(KN_STATS_URL) > 1;

/// A copy: the decrypted text lives in thread_local storage of the obfuscator, the network thread must not share it.
AString key() { return AString(static_cast<const char*>(AY_OBFUSCATE(KN_STATS_KEY))); }
AString url() { return AString(static_cast<const char*>(AY_OBFUSCATE(KN_STATS_URL))); }
constexpr auto TIMEOUT_S = 20;

#if AUI_PLATFORM_EMSCRIPTEN
/// The request in flight: what emscripten_fetch's callbacks need, freed by them.
struct WebRequest {
    AFuture<Answer>::Resolver resolver;
    AString body;
    AString signature;
    std::array<const char*, 5> headers { "Content-Type", "application/json", "X-Kuni-Sig", nullptr, nullptr };
};

void webDone(emscripten_fetch_t* fetch) {
    std::unique_ptr<WebRequest> request(static_cast<WebRequest*>(fetch->userData));
    if (fetch->status == 200) {
        request->resolver.supplyValue(AString(fetch->data, fetch->numBytes));
    } else {
        ALogger::info(LOG_TAG) << "not sent: HTTP " << fetch->status;
        request->resolver.supplyValue(std::nullopt);
    }
    emscripten_fetch_close(fetch);
}
#endif
}   // namespace

bool available() noexcept { return CONFIGURED; }

AString signature(const AString& body, std::string_view key) {
    return toHex(hmacSha256(std::as_bytes(std::span(key)), bytesOf(body)));
}

AOptional<AString> endpoint() {
    if (!available()) return std::nullopt;
    if (const char* overridden = std::getenv("KN_STATS_URL")) {
        if (*overridden == 0) return std::nullopt;
        return AString(overridden);
    }
    if (const char* save = std::getenv("KN_SAVE_DIR"); save && *save) return std::nullopt;
    return url();
}

AString checkinUrl(AStringView sessionUrl) {
    const std::string url = sessionUrl.toStdString();
    const auto tail = url.find_first_of("?#");
    const std::string path = url.substr(0, tail);
    const auto slash = path.rfind('/');
    if (slash == std::string::npos) return AString(url);
    return AString(path.substr(0, slash + 1) + "checkin" + (tail == std::string::npos ? "" : url.substr(tail)));
}

AFuture<Answer> post(const AString& url, AString body) {
    AString sig = signature(body, key());
#if AUI_PLATFORM_EMSCRIPTEN
    return AFuture<Answer>::create([&](AFuture<Answer>::Resolver resolver) {
        auto request = std::make_unique<WebRequest>(WebRequest { .resolver = resolver, .body = std::move(body), .signature = std::move(sig) });
        emscripten_fetch_attr_t attr;
        emscripten_fetch_attr_init(&attr);
        std::strcpy(attr.requestMethod, "POST");
        attr.attributes = EMSCRIPTEN_FETCH_LOAD_TO_MEMORY;
        attr.timeoutMSecs = TIMEOUT_S * 1'000;
        // the body and the headers stay alive in `request` until the callbacks free it
        request->headers[3] = request->signature.c_str();
        attr.requestHeaders = request->headers.data();
        attr.requestData = request->body.data();
        attr.requestDataSize = request->body.size();
        attr.onsuccess = webDone;
        attr.onerror = webDone;
        attr.userData = request.release();
        emscripten_fetch(&attr, url.c_str());
    });
#else
    return AFuture<Answer>::create([&](AFuture<Answer>::Resolver resolver) {
        auto response = ACurl::Builder(url)
                            .withMethod(ACurl::Method::HTTP_POST)
                            .withHeaders({ "Content-Type: application/json", "X-Kuni-Sig: " + sig })
                            // the body as is, with a Content-Length (withBody() would send it chunked)
                            .withParams(std::move(body))
                            .withTimeout(std::chrono::seconds(TIMEOUT_S))
                            .runAsync();
        response.onValue([resolver](const ACurl::Response& r) {
            if (r.code == ACurl::ResponseCode::HTTP_200_OK) {
                resolver.supplyValue(AString(reinterpret_cast<const char*>(r.body.data()), r.body.size()));
                return;
            }
            ALogger::info(LOG_TAG) << "not sent: HTTP " << int(r.code);
            resolver.supplyValue(std::nullopt);
        });
        response.onException([resolver](const AException& e) {
            ALogger::info(LOG_TAG) << "not sent: " << e.getMessage();
            resolver.supplyValue(std::nullopt);
        });
        response.keepAlive();   // finishes even if nobody waits for the answer: the server gets the session anyway
    });
#endif
}

}   // namespace kn::stats

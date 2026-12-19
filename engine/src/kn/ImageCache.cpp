#include "ImageCache.h"
#include "Resources.h"

#include <AUI/Json/AJson.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/Render/IRenderer.h>
#include <AUI/Thread/AThread.h>
#include <AUI/Thread/AThreadPool.h>
#include <AUI/Util/kAUI.h>

#include <algorithm>
#include <array>
#include <coroutine>   // load() is a coroutine: Apple clang finds no coroutine_traits through AFuture alone

#if AUI_PLATFORM_EMSCRIPTEN
#include <AUI/Platform/emscripten/JsPromise.h>

#include <emscripten.h>
#endif

static constexpr auto LOG_TAG = "ImageCache";

namespace kn {

namespace {

AString idOf(const AString& key) {
    auto at = key.find('@');
    return AString(key.substr(0, at));
}

AString toneOf(const AString& key) {
    auto at = key.find('@');
    return at == AString::NPOS ? AString {} : AString(key.substr(at + 1));
}

/// RGBA8 pixels of the image with the tone of its key applied.
_<AImage> toned(_<AImage> img, const AString& tone) {
    if (!img) return nullptr;
    if (img->format() != APixelFormat::RGBA_BYTE) {
        // normalize to RGBA8 so we can process pixels
        auto out = _new<AImage>(img->size(), APixelFormat::RGBA_BYTE);
        img->convert<APixelFormat::RGBA_BYTE>([&](const auto& view) {
            std::copy(view.begin(), view.end(),
                      reinterpret_cast<AFormattedImage<APixelFormat::RGBA_BYTE>&>(*out).begin());
        });
        img = std::move(out);
    }

    auto& f = reinterpret_cast<AFormattedImage<APixelFormat::RGBA_BYTE>&>(*img);
    if (tone == "halo") {
        // the white rim drawn under black lettering (ImageCache::haloKey): the ink's alpha grown by a few pixels, white,
        // so a sound drawn over dark art reads (w23 e, the pessimist reader: black «ВЖЖЖ» on the dark build frame)
        constexpr float PAPER = 225.f;
        const int w = int(img->width()), h = int(img->height());
        const int r = std::max(2, w / 70);
        std::vector<std::uint8_t> ink(size_t(w) * h), wide(size_t(w) * h);
        {
            size_t i = 0;
            for (const auto& p : f) {
                const float l = 0.299f * p.r + 0.587f * p.g + 0.114f * p.b;
                ink[i++] = std::uint8_t(glm::clamp((PAPER - l) / PAPER, 0.f, 1.f) * 255.f);
            }
        }
        // a separable max filter: rows, then columns
        for (int y = 0; y < h; ++y) {
            for (int x = 0; x < w; ++x) {
                std::uint8_t m = 0;
                for (int k = std::max(0, x - r); k <= std::min(w - 1, x + r); ++k) m = std::max(m, ink[size_t(y) * w + k]);
                wide[size_t(y) * w + x] = m;
            }
        }
        size_t i = 0;
        for (auto& p : f) {
            const int x = int(i % size_t(w)), y = int(i / size_t(w));
            std::uint8_t m = 0;
            for (int k = std::max(0, y - r); k <= std::min(h - 1, y + r); ++k) m = std::max(m, wide[size_t(k) * w + x]);
            p.r = p.g = p.b = 255;
            p.a = std::uint8_t(std::min(255, m * 2));   // a solid rim even around the soft edge of the brush
            ++i;
        }
        return img;
    }
    if (tone == "multiply") {
        // lettering on white paper as black ink whose alpha is its darkness: drawn over the art with normal blending it
        // is MULTIPLY for black-and-white ink (white paper changes nothing, black ink darkens what lies under it)
        // The paper of the generated lettering is not pure white (239..252 at the corners): as ink it was a grey
        // patch around the word (letterer: «CLICK», «БАМ» on the white room). Everything this light is paper
        constexpr float PAPER = 225.f;
        for (auto& p : f) {
            const float l = 0.299f * p.r + 0.587f * p.g + 0.114f * p.b;
            p.a = std::uint8_t(glm::clamp((PAPER - l) / PAPER, 0.f, 1.f) * 255.f);
            p.r = p.g = p.b = 0;
        }
        return img;
    }
    if (tone.empty()) return img;
    for (auto& p : f) {
        float l = (0.299f * p.r + 0.587f * p.g + 0.114f * p.b) / 255.f;
        if (tone == "mono") {
            // manga-like: slight contrast boost
            l = glm::clamp((l - 0.5f) * 1.15f + 0.5f, 0.f, 1.f);
            p.r = p.g = p.b = std::uint8_t(l * 255);
        } else if (tone == "sepia") {
            p.r = std::uint8_t(glm::clamp(l * 1.07f, 0.f, 1.f) * 255);
            p.g = std::uint8_t(glm::clamp(l * 0.93f, 0.f, 1.f) * 255);
            p.b = std::uint8_t(glm::clamp(l * 0.74f, 0.f, 1.f) * 255);
        }
    }
    return img;
}

struct ImageFile {
    AString path;   // in the packs (kn/Resources.h)
};

AString imageStem(const AString& id) {
    if (id.starts_with("res:")) return AString(id.substr(4));
    return "img/" + id;
}

AOptional<ImageFile> fileOf(const AString& id) {
    for (auto ext : { ".webp", ".png", ".jpg" }) {
        AString path = imageStem(id) + ext;
        if (res::exists(path)) return ImageFile { .path = std::move(path) };
    }
    return std::nullopt;
}

#if AUI_PLATFORM_EMSCRIPTEN

// clang-format off
EM_JS_DEPS(kn_image_decoder, "$UTF8ToString");

/// Decodes a file of the packs (web/pre.js: a slice of the archive in Cache Storage, read from disk by the browser) in a
/// Web Worker with the browser's own decoder: the main thread only takes the pixels. Settles the aui::js::promise `id`
/// with `[width, height, RGBA8 pixels, not premultiplied]`; rejects if the browser can't.
EM_JS(void, kn_image_load_in_worker, (int id, const char* path), {
    if (!('knImageDecoder' in Module)) {
        Module.knImageDecoder = null;
        if (typeof Worker !== 'undefined' && typeof OffscreenCanvas !== 'undefined' && typeof createImageBitmap !== 'undefined') {
            const work = () => {
                onmessage = async ({ data }) => {
                    const { n, blob } = data;
                    try {
                        const bitmap = await createImageBitmap(blob, { premultiplyAlpha: 'none', colorSpaceConversion: 'none' });
                        const { width, height } = bitmap;
                        const context = new OffscreenCanvas(width, height).getContext('2d', { willReadFrequently: true });
                        context.drawImage(bitmap, 0, 0);
                        bitmap.close();
                        const pixels = context.getImageData(0, 0, width, height).data.buffer;
                        postMessage({ n, width, height, pixels }, [pixels]);
                    } catch (error) {
                        postMessage({ n, error: String(error) });
                    }
                };
            };
            try {
                const worker = new Worker(URL.createObjectURL(new Blob(['(' + work + ')()'], { type: 'text/javascript' })));
                const decoder = Module.knImageDecoder = { worker, pending: new Map(), last: 0, broken: false };
                worker.onmessage = ({ data }) => {
                    const job = decoder.pending.get(data.n);
                    if (!job) return;   // aborted
                    decoder.pending.delete(data.n);
                    if (data.error) job.reject(new Error(data.error));
                    else job.resolve([data.width, data.height, data.pixels]);
                };
                worker.onerror = (event) => {
                    decoder.broken = true;
                    for (const job of decoder.pending.values()) job.reject(new Error('image worker: ' + event.message));
                    decoder.pending.clear();
                };
            } catch (error) {
                console.warn('[ImageCache] no image worker:', error);
            }
        }
    }
    const decoder = Module.knImageDecoder;
    const file = UTF8ToString(path);
    Module.auiSettle(id, (signal) => {
        if (!decoder || decoder.broken) throw new Error('the browser has no image worker');
        return Module.knPacks.file(file).then((blob) => new Promise((resolve, reject) => {
            if (signal.aborted) return reject(signal.reason);
            const n = ++decoder.last;
            decoder.pending.set(n, { resolve, reject });
            signal.addEventListener('abort', () => {
                decoder.pending.delete(n);   // the worker finishes it, the result is dropped
                reject(signal.reason);
            });
            decoder.worker.postMessage({ n, blob });
        }));
    });
});

/// The file's bytes, for a browser without the worker (no OffscreenCanvas before Safari 16.4).
EM_JS(void, kn_image_bytes, (int id, const char* path), {
    const file = UTF8ToString(path);
    Module.auiSettle(id, () => Module.knPacks.file(file).then((blob) => blob.arrayBuffer()));
});
// clang-format on

AFuture<_<AImage>> decodeAsync(AString key) {
    auto file = fileOf(idOf(key));
    if (!file) co_return nullptr;
    const auto path = file->path.toStdString();
    _<AImage> image;
    try {
        auto [width, height, rgba] = co_await aui::js::promise<std::tuple<std::uint32_t, std::uint32_t, AByteBuffer>>(
            [&](int id) { kn_image_load_in_worker(id, path.c_str()); });
        image = _new<AImage>(std::move(rgba), glm::uvec2(width, height), APixelFormat::RGBA_BYTE);   // no copy
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "The browser can't decode " << key << ", decoding it here: " << e;
    }
    if (!image) {
        // co_await can't be in a catch block: hence the flag above
        auto bytes = co_await aui::js::promise<AByteBuffer>([&](int id) { kn_image_bytes(id, path.c_str()); });
        auto decoded = AUI_THREADPOOL_X[bytes = std::move(bytes)] { return AImage::fromBuffer(bytes); };
        image = co_await decoded;
    }
    co_return toned(std::move(image), toneOf(key));
}

#else

/// Decodes on the calling thread.
_<AImage> decode(const AString& key) {
    auto file = fileOf(idOf(key));
    if (!file) return nullptr;
    try {
        return toned(AImage::fromBuffer(res::read(file->path)), toneOf(key));
    } catch (const AException& e) {
        ALogger::err(LOG_TAG) << "Can't decode " << file->path << ": " << e;
    }
    return nullptr;
}

AFuture<_<AImage>> decodeAsync(AString key) {
    return AUI_THREADPOOL { return decode(key); };
}

#endif

}   // namespace

ImageCache::Layout ImageCache::readLayout(const AString& id) {
    ImageCache::Layout layout;
    const AString path = imageStem(id) + ".json";
    if (!res::exists(path)) return layout;
    try {
        auto json = AJson::fromBuffer(res::read(path));
        auto boxes = [&](const char* key) {
            std::vector<glm::vec4> out;
            if (!json.contains(key)) return out;
            for (const auto& box : json[key].asArray()) {
                const auto& b = box.asArray();
                if (b.size() == 4) out.emplace_back(b[0].asNumber(), b[1].asNumber(), b[2].asNumber(), b[3].asNumber());
            }
            return out;
        };
        layout.avoid = boxes("avoid");
        layout.censor = boxes("censor");
        if (json.contains("screen")) {
            const auto& b = json["screen"].asArray();
            if (b.size() >= 4) layout.screen = glm::vec4(b[0].asNumber(), b[1].asNumber(), b[2].asNumber(), b[3].asNumber());
            if (b.size() >= 5) layout.screenAngle = float(b[4].asNumber());
        }
        if (json.contains("anchors")) {
            for (const auto& [who, pt] : json["anchors"].asObject()) {
                const auto& p = pt.asArray();
                if (p.size() == 2) layout.anchors[who] = glm::vec2(p[0].asNumber(), p[1].asNumber());
            }
        }
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "Bad layout " << path << ": " << e;
    }
    return layout;
}

bool ImageCache::exists(const AString& id) { return fileOf(id).hasValue(); }

AFuture<> ImageCache::load(AString key) {
    _<AImage> image;
    try {
        image = co_await decodeAsync(key);
    } catch (const AThread::Interrupted&) {
        throw;   // cancelled: the cache may be gone
    } catch (const AException& e) {
        ALogger::err(LOG_TAG) << "Can't load " << key << ": " << e;
    }
    // co_await resumes on the thread that awaited, the main one, and only if this load is not cancelled
    arrived(key, std::move(image));
}

void ImageCache::request(const std::set<AString>& keys) {
    std::erase_if(mLoading, [](const auto& kv) { return kv.second.hasResult(); });
    for (const auto& k : keys) {
        if (mEntries.contains(k) || mLoading.contains(k)) continue;
        mLoading.emplace(k, load(k));
    }
}

bool ImageCache::ready(const std::set<AString>& keys) const {
    return std::ranges::all_of(keys, [&](const AString& k) { return mEntries.contains(k); });
}

void ImageCache::arrived(const AString& key, _<AImage> image) {
    if (!mEntries.contains(key)) {   // or preload has decoded it meanwhile
        auto& e = mEntries[key];
        e.layout = readLayout(idOf(key));
        e.missing = image == nullptr;
        if (image) e.size = image->size();
        e.image = std::move(image);
    }
    if (onLoaded) onLoaded();
}

#if AUI_PLATFORM_EMSCRIPTEN

void ImageCache::preload(const std::set<AString>& keys) { request(keys); }

#else

void ImageCache::preload(const std::set<AString>& keys) {
    std::vector<std::pair<AString, AFuture<_<AImage>>>> jobs;
    for (const auto& k : keys) {
        if (mEntries.contains(k)) continue;
        jobs.emplace_back(k, decodeAsync(k));
        mEntries[k].layout = readLayout(idOf(k));
    }
    for (auto& [k, future] : jobs) {
        auto& e = mEntries[k];   // created above with its layout
        try {
            e.image = *future;
        } catch (const AException& ex) {
            ALogger::err(LOG_TAG) << "decode failed " << k << ": " << ex;
        }
        e.missing = e.image == nullptr;
        if (e.image) e.size = e.image->size();
    }
}

#endif

void ImageCache::retainOnly(const std::set<AString>& keep) {
    std::erase_if(mEntries, [&](const auto& kv) { return !keep.contains(kv.first); });
    std::erase_if(mLoading, [&](const auto& kv) { return !keep.contains(kv.first); });
}

void ImageCache::forget(const AString& id) {
    auto isOf = [&](const auto& kv) { return idOf(kv.first) == id; };
    std::erase_if(mEntries, isOf);
    std::erase_if(mLoading, isOf);
}

const ImageCache::Entry* ImageCache::peek(const AString& key) const {
    auto it = mEntries.find(key);
    return it == mEntries.end() || it->second.missing ? nullptr : &it->second;
}

ImageCache::Entry* ImageCache::get(const AString& key, IRenderer& render) {
    auto it = mEntries.find(key);
    if (it == mEntries.end()) {
        preload({ key });   // natively: decoded now; on the web: requested, onLoaded redraws when it comes
        it = mEntries.find(key);
        if (it == mEntries.end()) return nullptr;
    }
    auto& e = it->second;
    if (e.missing) return nullptr;
    if (!e.texture) {
        e.texture = render.getNewTexture();
        e.texture->setImage(*e.image);
        e.image = nullptr;   // GPU has it now; free CPU memory
    }
    return &e;
}

}   // namespace kn


/*
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@*-.:%@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@#-:::..:@@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@#::::::::..=@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%=::.:::::::...@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%=:.. .:::::::::..@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@.... .*@@@@@@@@@@@@@@@@@@@@@@%@@@@@@@@%#@@@@@@@@@@@@@@@@@@@@@@@%-:.    .---:::::::..%@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@# .:::::..-=*@@@@@@@@@@@@@@%@@@@@@@@@@@@@@%@@@%#*###%@@@@@@@@@-....   .:------:::::..#@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@.:::::::::..-==++#@@@@@@%@@@@@@@@#***+++*++===+++++++****-::....... .--------:::::..*@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@ .:::::::::::.-+++++++#%@@@@@+========++*+=----==++++++=........... .::.:==--::::::.=@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@+..:::::::-----::+++++++++========-=++**+++----=++**++-.  .  ....       :==---:::::.:@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@%..::::::--------::=+++++**+++:-::-=+++***+=--.    .:.      ..              :-:::::.:@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@-.::::::-----:...  .-++**+=..   .--   .-======----.   ..           ...    :---::::.:@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@# .:::::---==-:      .=+-..    ..  .:--:=:+++=-++++++-   ..          .    :::::::: :@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@ .:::::::---.          .     .         ..   ::-    .-:-. .--:.......      .:::::. -@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@* :::::::.      ...   ..              .        ..  .....   .-++=+++=-=.    ::::: .*@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@:.:::::::.    ...  ...         ... ..   .... ...            :+++*##%**=  :::::. :%@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@# .::::::.        ....                     .    .             -+=*%%#+*+:  ::.  ::@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@- .::::..       .. .                                          :-++++++++=     :-%@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@: .:::::      .   ...                                   ...   .:-+++++++=...:=-#@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@: ..:. .          .    .                            ....       .-==+++++===-=*+%@@@@@@@*===+@@%@@@@@
@@@@@@@@@@@@@@@@@@@@.   .:..              ...  .        .          . . .--           :-=+++++=++=*+*%@@@@@@++=======#@@@
@@@@@@@@@@@@@@@@@@@@%-                        :.   ... . ... .:::--. -:              ..:=++=++++++*+#@@@@@@@*+++++++@@@@
@@@@@@@@@@@@@@@@@@@@@*                          .-  .:--. :===--.:.  :*=             ...:=+=++=++++++%@@@@@@@***#%@@@@@@
@@@@@@@@@@@@@@@@@@@%@=:                         =-     ..   ..       :##=.             :..===++=++++++@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@#::.                       .*-                    #%#=:             : .=-++=+++++=#@@@@@@@@@##@@@@@@
@@@@@@@@@@@@@@@@@@@@:.:..                      =%+.                   +%%%*-     ...    .  ::++=+=+++++#@@@@@@@@**+#@@@@
@@@@@@@@@@@@@@@@@@@:*::.                     ..#%*:                   -%%%%#- ..-. .    .. ..=++===+++=+%@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@:%#:.                       -%%#-.  .   ..      .   :#=:......:-.    ... ..==+==-=+++=+%@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@#%@+..                   .:. *%%%+:. .......     -....###%%%#-..#*:    ..  .=-++---=++=%+@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@+@@=.                    =: .*+-:::.......... .. ::...#%%%%%%%..:%#:   ..  .-:++=:.=+++#@+@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@+@@@=.                   .=..:%%##*+:.+:. ....... -#-..*#%%%%%%=#:=%%=  .. .:.:+++ ::=+=*@@*@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@%:.                   +%=.:%%%%%#=:=+..........:#%-.-%##*##= .. .-+- ..  :..=++.: -+=+%@@#@@@@@@@@@@@
@@@@@@@@@@@@@@@%@@@=:                   .#%+::%%%%%%#=.#+.--.......*%#--+#*-  .  .-:       ...:=++.. :++++@@@#@@@@@@@@@@
@@@@@@@@@@@@@@@%@@@-.                   :%%*+==####****=#*.*#-......+%%*+:  .==.. -#*-   ..  ..=+=.. .=++=*@@@@@@@@@@@@@
@@@@@@@@@@@@@@#%@@+:.               ..  .#=:      .:=###*%#+=%*-+=..+*##+-.:...-=:=%%+-....  ..===.. .=++=+%@@@@@@@@@@@@
@@@@@@@@@@@@@@+%@@-:.               ..  :   -= ...=-  :+#%%%%%%%%%%%%%%%%%-++=+*+=#%#+#..   ..:=== . .==++=*@@@@@@@@@@@@
@@@@@@@@@@@@@@=*@#-.                 .    :**- .::..::.##%%%%%%%%%%%%%%%%%#++**+=##*#%=.   ...:=== . .==++:+@@@%@@@@@@@@
@@@@@@@@@@@@@@#:*#:                   ..-.-#%#.-++==++-%%%%%%%%%%%%%%%%%%%%#########%+.     ..:=:- . .-=+=:=*@*#@@@@@@@@
@@@@@@@@@@@@@@@-:..                   ..-#++#%%+=**#++#%%%%%%%#####%%%%%%%%########+-:+:.  ...:+.-   :-+==.:=+-@@@@@@@@@
@@@@@@@@@@@@@@@%:..                     .-###****+####%%%%%%%%%%%@@@%%%%%%%%%###%##*%%%  ....---::.. --==- :=-@@@@@@@@@@
@@@@@@@@@@@@@@@@#.                .    -..:*###########%%%%%%%%%%#%%%%%%%%%%%%%%%%%%%@=  ...:.-.:.  :.===-..=@@@@@@@@@@@
@@@@@@@@@@@@@@@@=.                ..   +=:=+-=+######%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%@%+......:-.: .. :=--%=:+@@@@@@@@@@@
@@@@@@@@@@@@@@@@:.                 ..   =***%%%%%#%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%=  ..::::.::.: .=::*@--#@@@@@@@@@@@
@@@@@@@@@@@@@@@@:.:#         .     .::     .-#%%%%%%%%%%%%%%%%%%%%%%%%%%#%%%%%%%%%%%-. ......-.- =%.:::=%@:+@@@@@@@@@@@@
@@@@@@@@@@@@@@@@- ....  . .   . ..  ...     -=%%%%%%%%%%%%%%%#%#*#####*%%%%%%%%%%%#:..  ....: : =#=.::#@@#+@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@#.%@%.   ..#+        ... :. ...=%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%*:..  .  ... :..+=..+@@%%@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@=*@@@.  *:--         .:.   .....-#%%%%%%%%%%%%%%%%%%%%%%%%%%%*:...    ...  . ...-%@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@=@@@@- -#+         . ..   ........:+#%%%%%%%%%%%%%%%%%%%%#=-...... ...      -.+*@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@%%@@@---. :. .           .........:..-*%%%%%%%%%%%%%#==+*:....  ..     .  :+**@@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@@=..-@  .            ........:.-======+*#%%%*+==+**+.... ....     ...:+*@*@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@@@=.:=**-....           .........=*++===========+****:.........    .:-:.+*@%@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@@@#%####==##:++.  .    .  ...=:... .+***+=======+******..........   ..=+:::+@@%@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@@##########*+#=-#=  ..  ..  .:#..:.    .=**************= .........   .:+-=..-*@@%@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@@%############*++-+ .... .=+=:******+:      .:-=++++++-.  ...-=....  ..=-:=..:+%@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@%%#####%@%######*: .*+- ..=++=-*********-   .    ..      ....+#..... .:=: =:..=*@@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@@*%###############*:-***-  .**#++*+***********+=-.=-.:=**++=..#@=...  .:-. --..:-*@@@@@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@#%#############%%#==+-+**-  .**+-#####*******#***+==*###**+***+*#.*.. ..=. :=:..:-*@@#@@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@#%###########%%%#==*##+:+*-  -*::*####%%####****=++*@*******##****=-....= ..--...::+@@*@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@%%########%%#%%%=**####*+. .   .:##########%%#++++*-.#+*#######*#***=*:.:::..=-...:*=#+@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@@#######%##%%%%#=+#########+..   -#############*=*%#=+#*****######***=*-..+@%%--+#+++*@@#@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@@%+######%%%%%#*=#%#######%%#-.. .#############%##*++**#####%%###@@@%#*#=--.=*#*::=+++@@@%@@%@@@@@@@@@@@
@@@@@@@@@@@@@@@@@%##***##***##+*%#%%#####%%%#=... =############%%%%###%%###%%%%%%@@@%###+=#*-:=:...:=+#%@@@@#@@@@@@@@@@@
@@@@@@@@@@@@@@@@@########%%%++#%%%%%%####%%%%=... .+%##########%%%%%%%%%%%%@%@@@%%@@@###++%###****-+%%##%@@@@@@@@@@@@@@@
@@@@@@@@@@@@@@@@%######%%#+=##%%%%%%%####%%%%=...::-*%%%########%%%%%%%@@@@@@@@@@@@@@%%@%-@@@@%%%*-%%%%%%%%%@@@@@@@@@@@@
@@@@@@@@@@@@@@@@*######*=+#%#####%%%%####%%%%- ..=+.*#%%%%###%%%%%%%%@@@@@@@@@@@@@@@@@%%@+#@@@@@%=%%%%%%%%%#%@@@@@@@@@@@
@@@@@@@@@@@@@@@%@----+#####%###%%%%%%%#**#%%#:...#%==##%%%#%#%%%%%%@@@@@@@@@@@@@@@@@@@@@%@*#@@@@+%%%%%%%%%%%%@@@@@@@@@@@
@@@@@@@@@@@@@@%@%##########%%#%%%#%%%%%*+##%*...*%%#-#%%%#%%#%%%@@@@@@@@@@@@@@@@@@@@@@@@@@@#=++*@@@%%%%%%%%%%@@@@@@@@@@@
@@@@@@@@@@@@@%@@#*#########%%%#%%%%%%%%#-###:..+%%%#:#%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%%%%%%%@@@@@@@@@@@
@@@@@@@@@@@@@#@@###########%%######%%%%#=*#-..+##*=#+@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%%%%%%@@@@@@@@@@@
@@@@@@@@@@@@%@@@:###########%%#####%%%%#-=-..-=*#%%+%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%%%%%%@@@@@@@@@@@
@@@@@@@@@@@@@@@*:*###########%####%%%%%#=..=##%%%##%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%%%%%%%@@%@@@@@@@@
@@@@@@@@@@@%@@@-.+###########%####+###*=.:*###%#%%%%%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%#%####%@@@@@@@@@@@@
@@@@@@@@@@@#@@*..=##########%%%%##%%%%##+-####%%%%%%%@@@@@@@@@@@@@@@@@@@@@@@%%%%@@@@@@@@@@@@@@@@@@@@**#####%@@%@@@@@@@@@
@@@@@@@@@@@#@@-.*%*#########%%##%#%%%%#%%=####%%%%%%%@@@@@@@@@@@@@@@@@@@@@@%%%%%%@@@@@@@@@@@@@@@@@%+=######%@@%@@@@@@@@@
@@@@@@@@@@@#@#.=@%*##########%%%#%%%%%%@@**###%%%%%%%%@@@@@@@@@@@@@@@@@@@@%%%%%%%%@@@@@@@@@@@@@@@%==#######%%##@@@@@@@@@
@@@@@@@@@@@#@:-@%+=########%#%%%%%%%%@@@@%*##%%%%%%%%%%%@@@@@@@@@@@@@@@@@@%%%%%%%%%@@@@@@@@@@@@@@#-*#######%#++@@@@@@@@@

*/

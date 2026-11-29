#pragma once

/// SHA-256 and HMAC-SHA256 (FIPS 180-4, RFC 2104), self-contained: the signature of the play statistics
/// (docs/ANALYTICS.md) is made the same way in the native and the web build, and the web one links no aui.crypt/mbedTLS.

#include <AUI/Common/AString.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace kn {

using Sha256Digest = std::array<uint8_t, 32>;

[[nodiscard]] Sha256Digest sha256(std::span<const std::byte> data);
[[nodiscard]] Sha256Digest hmacSha256(std::span<const std::byte> key, std::span<const std::byte> message);

/// Lower case hex, two digits a byte.
[[nodiscard]] AString toHex(std::span<const uint8_t> bytes);

/// The bytes of a UTF-8 string as they are.
[[nodiscard]] inline std::span<const std::byte> bytesOf(const AString& s) noexcept {
    return std::as_bytes(std::span(s.data(), s.size()));
}

}   // namespace kn

#include "Sha256.h"

#include <bit>

namespace kn {

namespace {
constexpr std::array<uint32_t, 64> K = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01,
    0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147,
    0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08,
    0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
};

constexpr size_t BLOCK = 64;

class Sha256 {
public:
    void update(std::span<const std::byte> data) {
        for (const std::byte b : data) {
            mBlock[mFill++] = uint8_t(b);
            if (mFill == BLOCK) {
                compress();
                mFill = 0;
            }
        }
        mLength += data.size();
    }

    [[nodiscard]] Sha256Digest finish() && {
        const uint64_t bits = mLength * 8;
        constexpr std::array<std::byte, 1> ONE { std::byte { 0x80 } };
        constexpr std::array<std::byte, 1> ZERO {};
        update(ONE);
        while (mFill != BLOCK - 8) update(ZERO);
        std::array<std::byte, 8> length {};
        for (size_t i = 0; i < length.size(); ++i) length[i] = std::byte(bits >> (56 - 8 * i));
        update(length);
        Sha256Digest out {};
        for (size_t i = 0; i < mState.size(); ++i) {
            for (size_t j = 0; j < 4; ++j) out[i * 4 + j] = uint8_t(mState[i] >> (24 - 8 * j));
        }
        return out;
    }

private:
    std::array<uint32_t, 8> mState { 0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                                     0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19 };
    std::array<uint8_t, BLOCK> mBlock {};
    size_t mFill = 0;
    uint64_t mLength = 0;

    void compress() {
        std::array<uint32_t, 64> w {};
        for (size_t i = 0; i < 16; ++i) {
            w[i] = uint32_t(mBlock[i * 4]) << 24 | uint32_t(mBlock[i * 4 + 1]) << 16 | uint32_t(mBlock[i * 4 + 2]) << 8 |
                   uint32_t(mBlock[i * 4 + 3]);
        }
        for (size_t i = 16; i < w.size(); ++i) {
            const uint32_t s0 = std::rotr(w[i - 15], 7) ^ std::rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const uint32_t s1 = std::rotr(w[i - 2], 17) ^ std::rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        auto [a, b, c, d, e, f, g, h] = mState;
        for (size_t i = 0; i < w.size(); ++i) {
            const uint32_t s1 = std::rotr(e, 6) ^ std::rotr(e, 11) ^ std::rotr(e, 25);
            const uint32_t ch = (e & f) ^ (~e & g);
            const uint32_t t1 = h + s1 + ch + K[i] + w[i];
            const uint32_t s0 = std::rotr(a, 2) ^ std::rotr(a, 13) ^ std::rotr(a, 22);
            const uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
            const uint32_t t2 = s0 + maj;
            h = g;
            g = f;
            f = e;
            e = d + t1;
            d = c;
            c = b;
            b = a;
            a = t1 + t2;
        }
        const std::array<uint32_t, 8> add { a, b, c, d, e, f, g, h };
        for (size_t i = 0; i < mState.size(); ++i) mState[i] += add[i];
    }
};
}   // namespace

Sha256Digest sha256(std::span<const std::byte> data) {
    Sha256 s;
    s.update(data);
    return std::move(s).finish();
}

Sha256Digest hmacSha256(std::span<const std::byte> key, std::span<const std::byte> message) {
    std::array<std::byte, BLOCK> block {};
    if (key.size() > BLOCK) {
        const auto hashed = sha256(key);
        std::ranges::copy(std::as_bytes(std::span(hashed)), block.begin());
    } else {
        std::ranges::copy(key, block.begin());
    }
    const auto padded = [&](std::byte pad) {
        auto out = block;
        for (auto& b : out) b ^= pad;
        return out;
    };
    Sha256 inner;
    inner.update(padded(std::byte { 0x36 }));
    inner.update(message);
    const auto innerDigest = std::move(inner).finish();
    Sha256 outer;
    outer.update(padded(std::byte { 0x5c }));
    outer.update(std::as_bytes(std::span(innerDigest)));
    return std::move(outer).finish();
}

AString toHex(std::span<const uint8_t> bytes) {
    static constexpr std::string_view DIGITS = "0123456789abcdef";
    AString out;
    out.reserve(bytes.size() * 2);
    for (const uint8_t b : bytes) {
        out += DIGITS[b >> 4];
        out += DIGITS[b & 0xf];
    }
    return out;
}

}   // namespace kn

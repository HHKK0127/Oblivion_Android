#pragma once

// Placeholder token for a book body <IMG> (#271).
//
// The original draws the texture; the port only reserves its width for now, so
// the stripped body carries an inline token instead of losing the image:
//
//   \x02 + 4 hex digits (width in design px, 0-FFFF) + \x03
//
// The wrapper treats the token as one indivisible run whose advance is
// width * bodyScale. Drawing strips the token (no image yet), so no control
// bytes reach the glyph atlas.
//
// [推測] The original's exact IMG layout (inline? own line? scaled?) is not
// ruled yet; see #261.002 / #271. The token and the fallback width are
// placeholders to be replaced once the canon is known.

#include <cstddef>
#include <cstdint>
#include <string>

namespace oblivion {

inline constexpr char kImageTokenStart = '\x02';
inline constexpr char kImageTokenEnd = '\x03';
inline constexpr std::size_t kImageTokenLength = 6;  // start + 4 hex + end

/// [推測] Width used when the DDS cannot be resolved (design px, ~1/7 page).
inline constexpr uint32_t kBookImageFallbackWidth = 200;

inline std::string makeImageToken(uint32_t widthPx) {
    if (widthPx > 0xFFFFu) {
        widthPx = 0xFFFFu;
    }
    const char hex[] = "0123456789abcdef";
    std::string token;
    token.reserve(kImageTokenLength);
    token.push_back(kImageTokenStart);
    for (int shift = 12; shift >= 0; shift -= 4) {
        token.push_back(hex[(widthPx >> shift) & 0xF]);
    }
    token.push_back(kImageTokenEnd);
    return token;
}

/// Reads the token that starts at `pos`. False when the bytes do not form one
/// (so a stray 0x02 in malformed text is treated as ordinary text).
inline bool readImageTokenAt(const std::string& text, std::size_t pos, uint32_t& widthPx) {
    if (pos + kImageTokenLength > text.size()) {
        return false;
    }
    if (text[pos] != kImageTokenStart || text[pos + 5] != kImageTokenEnd) {
        return false;
    }
    uint32_t value = 0;
    for (std::size_t i = 1; i < 5; ++i) {
        const char c = text[pos + i];
        uint32_t digit = 0;
        if (c >= '0' && c <= '9') {
            digit = static_cast<uint32_t>(c - '0');
        } else if (c >= 'a' && c <= 'f') {
            digit = static_cast<uint32_t>(c - 'a' + 10);
        } else if (c >= 'A' && c <= 'F') {
            digit = static_cast<uint32_t>(c - 'A' + 10);
        } else {
            return false;
        }
        value = (value << 4) | digit;
    }
    widthPx = value;
    return true;
}

/// Removes every token, leaving the rest of the text byte-identical. Used at
/// draw time until images are rendered.
inline std::string stripImageTokens(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (std::size_t i = 0; i < text.size();) {
        uint32_t width = 0;
        if (readImageTokenAt(text, i, width)) {
            i += kImageTokenLength;
            continue;
        }
        out.push_back(text[i]);
        ++i;
    }
    return out;
}

}  // namespace oblivion

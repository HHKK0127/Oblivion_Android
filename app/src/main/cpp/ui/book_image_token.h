#pragma once

// Inline token for a book body <IMG> (#271, #273).
//
// The original draws the texture inline; the port keeps the image in the byte
// stream as a token so wrapText can treat it as one indivisible run and the
// draw pass can paint it:
//
//   \x02 + 4 hex width + 4 hex height + 4 hex src index + \x03   (14 bytes)
//
// width / height are the tag attributes in design px (the original parses them
// with "%i", 0x57834b / 0x57837c) and drive both the wrap advance and the quad
// size; the DDS is only the texture and is stretched onto that quad (UV 0..1).
// The src index points into the per-book table of <IMG src> strings, so the
// draw pass does not need to re-parse markup.
//
// All 299 vanilla <IMG> tags carry both WIDTH and HEIGHT (measured 2026-12-14),
// so height 0 is only reachable from malformed or modded data; the caller then
// skips drawing but keeps the reserved width.

#include <cstddef>
#include <cstdint>
#include <string>

namespace oblivion {

inline constexpr char kImageTokenStart = '\x02';
inline constexpr char kImageTokenEnd = '\x03';
inline constexpr std::size_t kImageTokenLength = 14;  // start + 3 fields + end

/// [推測] Width used when the tag has no WIDTH attribute (~1/7 page).
inline constexpr uint32_t kBookImageFallbackWidth = 200;

struct BookImageToken {
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t sourceIndex = 0;
};

inline void appendHex4(std::string& out, uint32_t value) {
    if (value > 0xFFFFu) {
        value = 0xFFFFu;
    }
    const char hex[] = "0123456789abcdef";
    for (int shift = 12; shift >= 0; shift -= 4) {
        out.push_back(hex[(value >> shift) & 0xF]);
    }
}

inline std::string makeImageToken(uint32_t widthPx, uint32_t heightPx, uint32_t sourceIndex) {
    std::string token;
    token.reserve(kImageTokenLength);
    token.push_back(kImageTokenStart);
    appendHex4(token, widthPx);
    appendHex4(token, heightPx);
    appendHex4(token, sourceIndex);
    token.push_back(kImageTokenEnd);
    return token;
}

inline bool readHex4(const std::string& text, std::size_t pos, uint32_t& value) {
    uint32_t parsed = 0;
    for (std::size_t i = 0; i < 4; ++i) {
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
        parsed = (parsed << 4) | digit;
    }
    value = parsed;
    return true;
}

/// Reads the token that starts at `pos`. False when the bytes do not form one
/// (so a stray 0x02 in malformed text is treated as ordinary text).
inline bool readImageTokenAt(const std::string& text, std::size_t pos, BookImageToken& out) {
    if (pos + kImageTokenLength > text.size()) {
        return false;
    }
    if (text[pos] != kImageTokenStart || text[pos + kImageTokenLength - 1] != kImageTokenEnd) {
        return false;
    }
    BookImageToken token;
    if (!readHex4(text, pos + 1, token.width) || !readHex4(text, pos + 5, token.height) ||
        !readHex4(text, pos + 9, token.sourceIndex)) {
        return false;
    }
    out = token;
    return true;
}

/// Removes every token, leaving the rest of the text byte-identical.
inline std::string stripImageTokens(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (std::size_t i = 0; i < text.size();) {
        BookImageToken token;
        if (readImageTokenAt(text, i, token)) {
            i += kImageTokenLength;
            continue;
        }
        out.push_back(text[i]);
        ++i;
    }
    return out;
}

}  // namespace oblivion

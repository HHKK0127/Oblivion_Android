#pragma once

// DXT3 / DXT5 decoding for book <IMG> textures (#273).
//
// The Book DDS in Oblivion - Textures - Compressed.bsa are DXT5 (100 files) or
// DXT3 (72); the format is per file, not per folder. The three folders are
// menus (content 1:1), menus80 (same canvas, content at 0.8) and menus50 (half
// resolution). DXT1 is absent and the two 16-bit uncompressed files are the
// paper/bookmark, not IMG (measured 2026-12-14, tmp/re/v905_img_pixels.md), so
// only these two are implemented; anything else returns false and the caller
// leaves the image undrawn (IMG_UNRESOLVED).

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace oblivion {

struct RgbaImage {
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<uint8_t> pixels;  // width * height * 4, RGBA
};

/// fourCC at DDS offset 84 ("DXT3" / "DXT5"). False when the header is short.
inline bool readDdsFourCC(const uint8_t* data, std::size_t size, uint32_t& fourCC) {
    if (data == nullptr || size < 88) {
        return false;
    }
    std::memcpy(&fourCC, data + 84, 4);
    return fourCC != 0;
}

inline void decodeRgb565(uint16_t c, uint8_t& r, uint8_t& g, uint8_t& b) {
    const uint8_t r5 = static_cast<uint8_t>((c >> 11) & 0x1F);
    const uint8_t g6 = static_cast<uint8_t>((c >> 5) & 0x3F);
    const uint8_t b5 = static_cast<uint8_t>(c & 0x1F);
    r = static_cast<uint8_t>((r5 << 3) | (r5 >> 2));
    g = static_cast<uint8_t>((g6 << 2) | (g6 >> 4));
    b = static_cast<uint8_t>((b5 << 3) | (b5 >> 2));
}

/// Decodes one 8-byte colour part of a block (DXT3 and DXT5 use the same).
inline void decodeColourBlock(const uint8_t* p, uint8_t rgba[16][4]) {
    uint16_t c0 = 0;
    uint16_t c1 = 0;
    std::memcpy(&c0, p, 2);
    std::memcpy(&c1, p + 2, 2);
    uint8_t r0, g0, b0, r1, g1, b1;
    decodeRgb565(c0, r0, g0, b0);
    decodeRgb565(c1, r1, g1, b1);
    // DXT3/DXT5 always use the 4-colour interpolation (the c0<=c1 branch is a
    // DXT1 transparent-mode artefact and does not apply to them).
    uint8_t r2 = static_cast<uint8_t>((2 * r0 + r1) / 3);
    uint8_t g2 = static_cast<uint8_t>((2 * g0 + g1) / 3);
    uint8_t b2 = static_cast<uint8_t>((2 * b0 + b1) / 3);
    uint8_t r3 = static_cast<uint8_t>((r0 + 2 * r1) / 3);
    uint8_t g3 = static_cast<uint8_t>((g0 + 2 * g1) / 3);
    uint8_t b3 = static_cast<uint8_t>((b0 + 2 * b1) / 3);
    const uint32_t indices =
        static_cast<uint32_t>(p[4]) | (static_cast<uint32_t>(p[5]) << 8) |
        (static_cast<uint32_t>(p[6]) << 16) | (static_cast<uint32_t>(p[7]) << 24);
    for (int i = 0; i < 16; ++i) {
        switch ((indices >> (2 * i)) & 0x3) {
            case 0: rgba[i][0] = r0; rgba[i][1] = g0; rgba[i][2] = b0; break;
            case 1: rgba[i][0] = r1; rgba[i][1] = g1; rgba[i][2] = b1; break;
            case 2: rgba[i][0] = r2; rgba[i][1] = g2; rgba[i][2] = b2; break;
            default: rgba[i][0] = r3; rgba[i][1] = g3; rgba[i][2] = b3; break;
        }
    }
}

/// Decodes a DXT3/DXT5 buffer whose pixel data starts at `data`.
/// `data` points at the first block (the 128-byte DDS header is already skipped).
inline bool decodeDxtData(const uint8_t* data, std::size_t size, uint32_t width,
                          uint32_t height, uint32_t fourCC, RgbaImage& out) {
    const bool dxt5 = std::memcmp(&fourCC, "DXT5", 4) == 0;
    if (!dxt5 && std::memcmp(&fourCC, "DXT3", 4) != 0) {
        return false;
    }
    if (data == nullptr || width == 0 || height == 0) {
        return false;
    }
    const uint32_t bw = (width + 3) / 4;
    const uint32_t bh = (height + 3) / 4;
    const std::size_t block = 16;
    if (size < static_cast<std::size_t>(bw) * bh * block) {
        return false;
    }
    out.width = width;
    out.height = height;
    out.pixels.assign(static_cast<std::size_t>(width) * height * 4, 0);
    for (uint32_t by = 0; by < bh; ++by) {
        for (uint32_t bx = 0; bx < bw; ++bx) {
            const uint8_t* p = data + (static_cast<std::size_t>(by) * bw + bx) * block;
            uint8_t rgba[16][4] = {};
            uint8_t alpha[16] = {};
            if (dxt5) {
                const uint8_t a0 = p[0];
                const uint8_t a1 = p[1];
                uint64_t bits = 0;
                for (int i = 0; i < 6; ++i) {
                    bits |= static_cast<uint64_t>(p[2 + i]) << (8 * i);
                }
                for (int i = 0; i < 16; ++i) {
                    const uint8_t code = static_cast<uint8_t>((bits >> (3 * i)) & 0x7);
                    if (a0 > a1) {
                        static_cast<void>(code);
                        alpha[i] = code == 0 ? a0 : code == 1 ? a1
                                   : static_cast<uint8_t>(((8 - code) * a0 + (code - 1) * a1) / 7);
                    } else {
                        // a0 <= a1: codes 2..5 walk a0->a1 in fifths, and codes 6/7
                        // are the transparent / opaque endpoints (0 and 255).
                        // Cross-checked against Pillow 13.0 BcnDecode.c and bcdec.
                        alpha[i] = code == 0 ? a0 : code == 1 ? a1
                                   : code == 6 ? 0 : code == 7 ? 255
                                   : static_cast<uint8_t>(((6 - code) * a0 + (code - 1) * a1) / 5);
                    }
                }
                decodeColourBlock(p + 8, rgba);
            } else {
                const uint64_t abits =
                    static_cast<uint64_t>(p[0]) | (static_cast<uint64_t>(p[1]) << 8) |
                    (static_cast<uint64_t>(p[2]) << 16) | (static_cast<uint64_t>(p[3]) << 24) |
                    (static_cast<uint64_t>(p[4]) << 32) | (static_cast<uint64_t>(p[5]) << 40) |
                    (static_cast<uint64_t>(p[6]) << 48) | (static_cast<uint64_t>(p[7]) << 56);
                for (int i = 0; i < 16; ++i) {
                    alpha[i] = static_cast<uint8_t>(((abits >> (4 * i)) & 0xF) * 17);
                }
                decodeColourBlock(p + 8, rgba);
            }
            for (int i = 0; i < 16; ++i) {
                const uint32_t x = bx * 4 + (i & 3);
                const uint32_t y = by * 4 + (i >> 2);
                if (x >= width || y >= height) {
                    continue;
                }
                uint8_t* dst = &out.pixels[(static_cast<std::size_t>(y) * width + x) * 4];
                dst[0] = rgba[i][0];
                dst[1] = rgba[i][1];
                dst[2] = rgba[i][2];
                dst[3] = alpha[i];
            }
        }
    }
    return true;
}

/// Decodes a full DDS file (magic + 124-byte header + DXT3/DXT5 payload).
inline bool decodeDds(const uint8_t* file, std::size_t size, RgbaImage& out) {
    if (file == nullptr || size < 128 || std::memcmp(file, "DDS ", 4) != 0) {
        return false;
    }
    uint32_t height = 0;
    uint32_t width = 0;
    std::memcpy(&height, file + 12, 4);
    std::memcpy(&width, file + 16, 4);
    uint32_t fourCC = 0;
    if (!readDdsFourCC(file, size, fourCC)) {
        return false;
    }
    return decodeDxtData(file + 128, size - 128, width, height, fourCC, out);
}

}  // namespace oblivion

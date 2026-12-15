// DXT3 / DXT5 decoder tests (#273).
//
// Synthetic blocks pin the wire layout (alpha nibbles, 565 colours, index
// ordering) instead of relying on shipped assets: a decoder that is wrong in a
// way that still produces "an image" would otherwise pass.
//
// The 6-alpha DXT5 branch was in fact wrong when these tests were first written
// (the 0 / 255 endpoints sat at codes 2/3 instead of 6/7); the literal-byte
// cases below are the negative control that catches it.

#include "dds_decode_tests.h"

#include "../assets/dds_decode.h"
#include "../assets/dds_decode_a4r4g4b4.h"

#include <chrono>
#include <cstdint>
#include <cstring>
#include <vector>

namespace {

void putU32(std::vector<uint8_t>& v, std::size_t off, uint32_t x) {
    std::memcpy(v.data() + off, &x, 4);
}

// 128-byte DDS header with the given fourCC and size.
std::vector<uint8_t> makeHeader(uint32_t w, uint32_t h, const char* fourCC) {
    std::vector<uint8_t> d(128, 0);
    std::memcpy(d.data(), "DDS ", 4);
    putU32(d, 4, 124);
    putU32(d, 12, h);
    putU32(d, 16, w);
    std::memcpy(d.data() + 84, fourCC, 4);
    return d;
}

// One DXT3 block: 8 alpha bytes + 8 colour bytes.
void appendDxt3(std::vector<uint8_t>& out, uint16_t c0, uint16_t c1, uint32_t indices,
                const uint8_t alpha[8]) {
    out.insert(out.end(), alpha, alpha + 8);
    const uint8_t c[8] = {static_cast<uint8_t>(c0 & 0xFF), static_cast<uint8_t>(c0 >> 8),
                          static_cast<uint8_t>(c1 & 0xFF), static_cast<uint8_t>(c1 >> 8),
                          static_cast<uint8_t>(indices & 0xFF),
                          static_cast<uint8_t>((indices >> 8) & 0xFF),
                          static_cast<uint8_t>((indices >> 16) & 0xFF),
                          static_cast<uint8_t>((indices >> 24) & 0xFF)};
    out.insert(out.end(), c, c + 8);
}

// One DXT5 block: 2 alpha endpoints + 6 index bytes + 8 colour bytes.
void appendDxt5(std::vector<uint8_t>& out, uint8_t a0, uint8_t a1,
                const uint8_t abits[6], uint16_t c0, uint16_t c1, uint32_t cindices) {
    out.push_back(a0);
    out.push_back(a1);
    out.insert(out.end(), abits, abits + 6);
    const uint8_t c[8] = {static_cast<uint8_t>(c0 & 0xFF), static_cast<uint8_t>(c0 >> 8),
                          static_cast<uint8_t>(c1 & 0xFF), static_cast<uint8_t>(c1 >> 8),
                          static_cast<uint8_t>(cindices & 0xFF),
                          static_cast<uint8_t>((cindices >> 8) & 0xFF),
                          static_cast<uint8_t>((cindices >> 16) & 0xFF),
                          static_cast<uint8_t>((cindices >> 24) & 0xFF)};
    out.insert(out.end(), c, c + 8);
}

}  // namespace

bool DdsDecodeTests::runAllTests() {
    using namespace oblivion;
    const auto start = std::chrono::high_resolution_clock::now();

    // 1. DXT3 solid red (c0 == c1), all alpha opaque.
    {
        const uint8_t alpha[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
        std::vector<uint8_t> d = makeHeader(4, 4, "DXT3");
        appendDxt3(d, 0xF800, 0xF800, 0, alpha);
        RgbaImage img;
        const bool ok = decodeDds(d.data(), d.size(), img);
        const uint8_t* p = img.pixels.empty() ? nullptr : &img.pixels[(1 * 4 + 1) * 4];
        record("DXT3 solid red decodes",
               ok && img.width == 4 && img.height == 4 && p != nullptr &&
                   p[0] == 255 && p[1] == 0 && p[2] == 0 && p[3] == 255);
    }

    // 2. DXT3 alpha: all 16 nibbles, checked one by one.
    //    bytes 10 32 54 76 98 BA DC FE -> pixel 0..15 nibbles 0,1,..,F (low first).
    {
        const uint8_t alpha[8] = {0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
        std::vector<uint8_t> d = makeHeader(4, 4, "DXT3");
        appendDxt3(d, 0xF800, 0xF800, 0, alpha);
        RgbaImage img;
        const bool ok = decodeDds(d.data(), d.size(), img);
        const uint8_t expected[16] = {0,   17,  34,  51,  68,  85,  102, 119,
                                      136, 153, 170, 187, 204, 221, 238, 255};
        bool same = ok;
        for (int i = 0; i < 16 && same; ++i) {
            same = img.pixels[i * 4 + 3] == expected[i];
        }
        record("DXT3 alpha nibbles are per pixel", same);
    }

    // 3. DXT3 colour indices: c0 red, c1 blue, 0/1/2/3 across the row.
    {
        const uint8_t alpha[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
        const uint32_t indices = 0xE4E4E4E4u;  // 0,1,2,3 repeated
        std::vector<uint8_t> d = makeHeader(4, 4, "DXT3");
        appendDxt3(d, 0xF800, 0x001F, indices, alpha);
        RgbaImage img;
        const bool ok = decodeDds(d.data(), d.size(), img);
        const uint8_t* p0 = &img.pixels[(0 * 4 + 0) * 4];
        const uint8_t* p1 = &img.pixels[(0 * 4 + 1) * 4];
        record("DXT3 colour indices interpolate",
               ok && p0[0] == 255 && p0[2] == 0 && p1[0] == 0 && p1[2] == 255);
    }

    // 4. DXT5 alpha, a0 > a1 (8-step interpolation). Literal index bytes
    //    0x88 0xC6 0xFA repeated encode codes 0..7 twice; the packing is 3 bits
    //    per pixel little endian, so this also pins the bit order.
    {
        const uint8_t abits[6] = {0x88, 0xC6, 0xFA, 0x88, 0xC6, 0xFA};
        std::vector<uint8_t> d = makeHeader(4, 4, "DXT5");
        appendDxt5(d, 255, 0, abits, 0xFFFF, 0xFFFF, 0);
        RgbaImage img;
        const bool ok = decodeDds(d.data(), d.size(), img);
        const uint8_t expected[16] = {255, 0,   218, 182, 145, 109, 72,  36,
                                      255, 0,   218, 182, 145, 109, 72,  36};
        bool same = ok;
        for (int i = 0; i < 16 && same; ++i) {
            same = img.pixels[i * 4 + 3] == expected[i];
        }
        record("DXT5 8-bit alpha levels", same);
    }

    // 5. DXT5 alpha, a0 <= a1: codes 2..5 walk a0->a1 in fifths, codes 6/7 are
    //    0 / 255. Cross-checked against Pillow 13.0 (BcnDecode.c) and bcdec.
    {
        const uint8_t abits[6] = {0x88, 0xC6, 0xFA, 0x88, 0xC6, 0xFA};
        std::vector<uint8_t> d = makeHeader(4, 4, "DXT5");
        appendDxt5(d, 10, 200, abits, 0xFFFF, 0xFFFF, 0);
        RgbaImage img;
        const bool ok = decodeDds(d.data(), d.size(), img);
        const uint8_t expected[16] = {10, 200, 48, 86, 124, 162, 0,   255,
                                      10, 200, 48, 86, 124, 162, 0,   255};
        bool same = ok;
        for (int i = 0; i < 16 && same; ++i) {
            same = img.pixels[i * 4 + 3] == expected[i];
        }
        record("DXT5 6-alpha mode levels", same);
    }

    // 6. DXT5 index packing: the literal 3-byte sequence 0x49 0x92 0x24 is
    //    0b001 repeating, so all 16 codes are 1 (a1 on both branches).
    {
        const uint8_t abits[6] = {0x49, 0x92, 0x24, 0x49, 0x92, 0x24};
        std::vector<uint8_t> d = makeHeader(4, 4, "DXT5");
        appendDxt5(d, 200, 17, abits, 0xFFFF, 0xFFFF, 0);
        RgbaImage img;
        const bool ok = decodeDds(d.data(), d.size(), img);
        bool same = ok;
        for (int i = 0; i < 16 && same; ++i) {
            same = img.pixels[i * 4 + 3] == 17;
        }
        record("DXT5 3-byte index field 0x49 0x92 0x24 is all code 1", same);
    }

    // 7. Non-DXT fourCC (DXT1 / raw 16-bit paper) is refused.
    {
        std::vector<uint8_t> d = makeHeader(4, 4, "DXT1");
        d.resize(128 + 16, 0);
        RgbaImage img;
        record("DXT1 is refused (not shipped for book IMG)", !decodeDds(d.data(), d.size(), img));
        std::vector<uint8_t> raw = makeHeader(4, 4, "\0\0\0\0");
        raw.resize(128 + 32, 0);
        record("16-bit paper is refused by this decoder", !decodeDds(raw.data(), raw.size(), img));
    }

    // 8. Truncated payload is refused.
    {
        std::vector<uint8_t> d = makeHeader(8, 8, "DXT3");
        d.resize(128 + 16, 0);  // needs 4 blocks
        RgbaImage img;
        record("short DXT payload is refused", !decodeDds(d.data(), d.size(), img));
    }

    // 9. A whole 64x64 image: block traversal order and pitch. Every block is a
    //    solid colour carrying its own (bx, by) in the 565 endpoints, so a
    //    transposed loop or a wrong row pitch changes the colour.
    {
        std::vector<uint8_t> d = makeHeader(64, 64, "DXT3");
        const uint8_t alpha[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
        for (int by = 0; by < 16; ++by) {
            for (int bx = 0; bx < 16; ++bx) {
                const uint16_t c0 = static_cast<uint16_t>((bx << 11) | (by << 5));
                appendDxt3(d, c0, c0, 0, alpha);
            }
        }
        RgbaImage img;
        const bool ok = decodeDds(d.data(), d.size(), img);
        bool same = ok && img.width == 64 && img.height == 64 &&
                    img.pixels.size() == 64u * 64u * 4u;
        for (int by = 0; by < 16 && same; ++by) {
            for (int bx = 0; bx < 16 && same; ++bx) {
                const uint8_t r = static_cast<uint8_t>((bx << 3) | (bx >> 2));
                const uint8_t g = static_cast<uint8_t>((by << 2) | (by >> 4));
                for (int dy = 0; dy < 4 && same; ++dy) {
                    for (int dx = 0; dx < 4 && same; ++dx) {
                        const uint8_t* p =
                            &img.pixels[((by * 4 + dy) * 64 + bx * 4 + dx) * 4];
                        same = p[0] == r && p[1] == g && p[2] == 0 && p[3] == 255;
                    }
                }
            }
        }
        record("64x64 block traversal and pitch", same);
    }

    // 10. A4R4G4B4 (paper/bookmark): 16-bit nibbles expand by *17, straight alpha.
    {
        std::vector<uint8_t> d(128, 0);
        std::memcpy(d.data(), "DDS ", 4);
        putU32(d, 4, 124);
        putU32(d, 12, 2);  // height
        putU32(d, 16, 2);  // width
        putU32(d, 88, 16);
        putU32(d, 92, 0x0F00);
        putU32(d, 96, 0x00F0);
        putU32(d, 100, 0x000F);
        putU32(d, 104, 0xF000);
        const uint16_t px[4] = {
            static_cast<uint16_t>(0xF000 | (0xF << 8) | (0 << 4) | 0),  // (255,0,0,255)
            static_cast<uint16_t>((1 << 8) | (8 << 4) | 2),             // (17,136,34,0)
            static_cast<uint16_t>(0x8000 | 0x000F),                     // (0,0,255,136)
            static_cast<uint16_t>(0x7000 | (7 << 8) | (4 << 4) | 9),    // (119,68,153,119)
        };
        for (int i = 0; i < 4; ++i) {
            d.push_back(static_cast<uint8_t>(px[i] & 0xFF));
            d.push_back(static_cast<uint8_t>(px[i] >> 8));
        }
        RgbaImage img;
        const bool ok = decodeDdsA4R4G4B4(d.data(), d.size(), img);
        bool same = ok && img.width == 2 && img.height == 2 &&
                    img.pixels.size() == 16u;
        const uint8_t expected[4][4] = {
            {255, 0, 0, 255}, {17, 136, 34, 0}, {0, 0, 255, 136}, {119, 68, 153, 119}};
        for (int i = 0; i < 4 && same; ++i) {
            for (int c = 0; c < 4 && same; ++c) {
                same = img.pixels[i * 4 + c] == expected[i][c];
            }
        }
        record("A4R4G4B4 nibbles decode to straight RGBA", same);
    }

    // 11. A4R4G4B4 refuses other formats and truncated data.
    {
        std::vector<uint8_t> d(128, 0);
        std::memcpy(d.data(), "DDS ", 4);
        putU32(d, 4, 124);
        putU32(d, 12, 2);
        putU32(d, 16, 2);
        putU32(d, 88, 16);
        putU32(d, 92, 0x0F00);
        putU32(d, 96, 0x00F0);
        putU32(d, 100, 0x000F);
        putU32(d, 104, 0xF000);
        d.resize(128 + 8, 0);
        RgbaImage img;
        record("A4R4G4B4 accepts the shipping masks", decodeDdsA4R4G4B4(d.data(), d.size(), img));

        auto badMask = d;
        putU32(badMask, 92, 0x7C00);  // A1R5G5B5
        record("A4R4G4B4 rejects other masks", !decodeDdsA4R4G4B4(badMask.data(), badMask.size(), img));

        auto dxt = d;
        std::memcpy(dxt.data() + 84, "DXT5", 4);
        record("A4R4G4B4 rejects DXT5 (dds_decode.h owns it)",
               !decodeDdsA4R4G4B4(dxt.data(), dxt.size(), img));

        auto shortBuf = d;
        shortBuf.resize(128 + 6);
        record("A4R4G4B4 rejects a truncated payload",
               !decodeDdsA4R4G4B4(shortBuf.data(), shortBuf.size(), img));
    }

    const auto end = std::chrono::high_resolution_clock::now();
    const float ms = std::chrono::duration<float, std::milli>(end - start).count();
    record("suite completed", true, "", ms);
    static_cast<void>(start);
    return getFailCount() == 0;
}

void DdsDecodeTests::record(const std::string& name, bool passed, const std::string& msg,
                            float ms) {
    results.push_back({name, passed, msg, ms});
}

int DdsDecodeTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) {
        if (r.passed) ++n;
    }
    return n;
}

int DdsDecodeTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) {
        if (!r.passed) ++n;
    }
    return n;
}

std::string DdsDecodeTests::getSummary() const {
    return "DdsDecodeTests: Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

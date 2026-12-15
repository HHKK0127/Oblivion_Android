#pragma once

// A4R4G4B4 uncompressed DDS decoding for the book paper and bookmark (#273).
//
// Only two shipped assets use it: textures/menus/book/book_background.dds
// (2048x1024) and book_mark.dds (128x1024), both with masks
// R=0x0F00 G=0x00F0 B=0x000F A=0xF000. The IMG path (DXT3/DXT5) is a separate
// decoder in dds_decode.h and shares nothing but the RgbaImage result type.

#include <cstddef>
#include <cstdint>
#include <cstring>

#include "dds_decode.h"

namespace oblivion {

inline constexpr uint32_t kA4R4G4B4MaskR = 0x0F00u;
inline constexpr uint32_t kA4R4G4B4MaskG = 0x00F0u;
inline constexpr uint32_t kA4R4G4B4MaskB = 0x000Fu;
inline constexpr uint32_t kA4R4G4B4MaskA = 0xF000u;

/// Decodes a full DDS file whose pixel format is uncompressed 16-bit
/// A4R4G4B4. Returns false for anything else (DXT3/DXT5, other masks, other
/// bit counts, truncated payloads).
inline bool decodeDdsA4R4G4B4(const uint8_t* file, std::size_t size, RgbaImage& out) {
    if (file == nullptr || size < 128 || std::memcmp(file, "DDS ", 4) != 0) {
        return false;
    }
    uint32_t headerSize = 0;
    std::memcpy(&headerSize, file + 4, 4);
    if (headerSize != 124) {
        return false;
    }
    uint32_t height = 0;
    uint32_t width = 0;
    std::memcpy(&height, file + 12, 4);
    std::memcpy(&width, file + 16, 4);
    if (width == 0 || height == 0) {
        return false;
    }
    uint32_t fourCC = 0;
    std::memcpy(&fourCC, file + 84, 4);
    if (fourCC != 0) {
        return false;  // DXT3 / DXT5 belong to dds_decode.h
    }
    uint32_t bitCount = 0;
    std::memcpy(&bitCount, file + 88, 4);
    if (bitCount != 16) {
        return false;
    }
    uint32_t maskR = 0, maskG = 0, maskB = 0, maskA = 0;
    std::memcpy(&maskR, file + 92, 4);
    std::memcpy(&maskG, file + 96, 4);
    std::memcpy(&maskB, file + 100, 4);
    std::memcpy(&maskA, file + 104, 4);
    if (maskR != kA4R4G4B4MaskR || maskG != kA4R4G4B4MaskG ||
        maskB != kA4R4G4B4MaskB || maskA != kA4R4G4B4MaskA) {
        return false;
    }
    const std::size_t pixelCount = static_cast<std::size_t>(width) * height;
    if (size - 128 < pixelCount * 2) {
        return false;
    }
    out.width = width;
    out.height = height;
    out.pixels.resize(pixelCount * 4);
    const uint8_t* src = file + 128;
    for (std::size_t i = 0; i < pixelCount; ++i) {
        const uint16_t px = static_cast<uint16_t>(src[2 * i] | (src[2 * i + 1] << 8));
        uint8_t* dst = &out.pixels[i * 4];
        dst[0] = static_cast<uint8_t>(((px >> 8) & 0xF) * 17);
        dst[1] = static_cast<uint8_t>(((px >> 4) & 0xF) * 17);
        dst[2] = static_cast<uint8_t>((px & 0xF) * 17);
        dst[3] = static_cast<uint8_t>(((px >> 12) & 0xF) * 17);
    }
    return true;
}

}  // namespace oblivion

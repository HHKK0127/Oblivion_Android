#pragma once

// DDS header dimensions without decoding the image (#271).
//
// A book <IMG> reserves the texture's width, so only the header is needed:
// magic "DDS " (4 bytes), dwSize (4 bytes, 124), dwFlags (4), then dwHeight at
// offset 12 and dwWidth at offset 16, both little-endian u32.

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace oblivion {

struct DdsDimensions {
    uint32_t width = 0;
    uint32_t height = 0;
};

/// Returns false when the buffer is too short, not a DDS, or has a zero size.
inline bool readDdsDimensions(const uint8_t* data, std::size_t size, DdsDimensions& out) {
    if (data == nullptr || size < 20) {
        return false;
    }
    if (std::memcmp(data, "DDS ", 4) != 0) {
        return false;
    }
    uint32_t headerSize = 0;
    std::memcpy(&headerSize, data + 4, 4);
    if (headerSize != 124) {
        return false;
    }
    std::memcpy(&out.height, data + 12, 4);
    std::memcpy(&out.width, data + 16, 4);
    return out.width > 0 && out.height > 0;
}

}  // namespace oblivion

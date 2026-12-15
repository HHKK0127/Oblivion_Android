#pragma once

// UV extent for a book <IMG> quad (#273).
//
// The original builds the BookIMG quad in 0x575000 and maps the quad size over
// the texture size: 0x575358..0x575381 does (size * 1.0) / getWidth and
// 0x5753a1..0x5753ce does (size * 1.0) / getHeight (vtable+0x50 / +0x4c), so the
// image is a top-left crop at 1:1 texels, not a 0..1 stretch. A tag wider than
// the texture (i_51x61: 78 > 64) clamps to 1.0; the remaining strip is filled by
// GL_CLAMP_TO_EDGE.

#include <algorithm>
#include <cstdint>

namespace oblivion {

inline void bookImageUvMax(uint32_t tagWidth, uint32_t tagHeight, uint32_t textureWidth,
                           uint32_t textureHeight, float& uMax, float& vMax) {
    uMax = (textureWidth > 0 && tagWidth > 0)
               ? std::min(1.0f, static_cast<float>(tagWidth) / static_cast<float>(textureWidth))
               : 1.0f;
    vMax = (textureHeight > 0 && tagHeight > 0)
               ? std::min(1.0f, static_cast<float>(tagHeight) / static_cast<float>(textureHeight))
               : 1.0f;
}

}  // namespace oblivion

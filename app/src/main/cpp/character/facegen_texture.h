#pragma once

// #288 LT-3b S6: EGT RGBA8 GPU texture upload and shader-side selection
// (v1012 §4, v1002 §2.2).
//
// S3 applyEgt() (facegen_sidecar.{h,cpp}) already produces the deterministic
// width*height RGBA8 pixels (face path clamps to the first 30 modes, planar
// ch0/ch1/ch2 input, 1/65536 accumulation, RGBA8 quantization with alpha 127).
// This module owns only:
//   - uploading that RGBA8 pixel buffer as a GL_TEXTURE_2D (GL_RGBA /
//     GL_UNSIGNED_BYTE, no re-interpretation of the EGT format), and
//   - selecting the texture bound for a shader sampler: the uploaded EGT
//     texture when present, otherwise the neutral default fallback texture.
//
// The GL entry points are behind FaceGenGlApi so host tests can inject an
// instrumented fake GL and assert the exact upload/bind calls without a GL
// context. defaultFaceGenGl() binds the real GLES3 functions.

#include <array>
#include <cstdint>
#include <vector>

#include "facegen_sidecar.h"

namespace facegen {

// Shader wiring constants shared by the renderer and tests.
inline constexpr const char* kFaceTextureUniform = "uFaceTexture";
inline constexpr const char* kUseFaceTextureUniform = "uUseFaceTexture";
inline constexpr int kFaceTextureUnit = 0;

struct FaceGenGlApi {
    void (*genTextures)(int32_t count, uint32_t* ids) = nullptr;
    void (*activeTexture)(uint32_t textureUnit) = nullptr;
    void (*bindTexture)(uint32_t target, uint32_t texture) = nullptr;
    void (*texImage2D)(uint32_t target, int32_t level, int32_t internalFormat,
                       int32_t width, int32_t height, int32_t border,
                       uint32_t format, uint32_t type,
                       const void* pixels) = nullptr;
    void (*texParameteri)(uint32_t target, uint32_t pname, int32_t param) = nullptr;
    void (*generateMipmap)(uint32_t target) = nullptr;
    void (*deleteTextures)(int32_t count, const uint32_t* ids) = nullptr;
};

// Real GLES3 entry points (facegen_texture.cpp).
const FaceGenGlApi& defaultFaceGenGl();

struct FaceGenTexture {
    uint32_t glTextureId = 0;
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<uint8_t> rgba;  // RGBA8, row-major, width*height*4 bytes
    bool uploaded = false;

    bool isUploaded() const { return uploaded && glTextureId != 0; }
};

// Apply S3 applyEgt() with the face-path coefficients and upload the resulting
// width x height RGBA8 pixels as GL_TEXTURE_2D (format GL_RGBA, type
// GL_UNSIGNED_BYTE). Returns false and leaves `out` untouched on invalid EGT,
// applyEgt failure, missing GL callbacks, or glGenTextures returning 0.
bool uploadEgtTexture(const EgtData& egt,
                      const std::array<float, 50>& textureCoefficients,
                      FaceGenTexture& out,
                      const FaceGenGlApi& gl = defaultFaceGenGl());

// Neutral fallback texture used when no EGT texture has been uploaded: a 1x1
// opaque white pixel (255,255,255,255). The NPC shader multiplies its base
// color by the sampled texel, so white preserves the previous flat-color look.
bool uploadDefaultFaceTexture(FaceGenTexture& out,
                              const FaceGenGlApi& gl = defaultFaceGenGl());

// Choose the texture bound to the shader sampler: the uploaded EGT texture if
// valid, otherwise the uploaded default fallback texture. Returns 0 only when
// neither texture is uploaded. `usedFallback` (optional) reports whether the
// default texture was selected.
uint32_t selectFaceTextureId(const FaceGenTexture& egtTexture,
                             const FaceGenTexture& defaultTexture,
                             bool* usedFallback = nullptr);

// Activate kFaceTextureUnit, select the texture for the sampler, and bind it
// as GL_TEXTURE_2D. Returns the bound texture id (0 when neither is uploaded).
uint32_t bindFaceTexture(const FaceGenTexture& egtTexture,
                         const FaceGenTexture& defaultTexture,
                         const FaceGenGlApi& gl,
                         bool* usedFallback = nullptr);

}  // namespace facegen

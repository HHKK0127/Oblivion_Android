#include "facegen_texture.h"

#include <GLES3/gl3.h>

#include <utility>

namespace facegen {
namespace {

// GL signatures use GLsizei/GLint (int32_t on Android and the host stub), so
// trampolines keep the public FaceGenGlApi free of GLES headers.
void genTexturesTrampoline(int32_t count, uint32_t* ids) {
    glGenTextures(static_cast<GLsizei>(count), reinterpret_cast<GLuint*>(ids));
}

void activeTextureTrampoline(uint32_t unit) {
    glActiveTexture(static_cast<GLenum>(unit));
}

void bindTextureTrampoline(uint32_t target, uint32_t texture) {
    glBindTexture(static_cast<GLenum>(target), static_cast<GLuint>(texture));
}

void texImage2DTrampoline(uint32_t target, int32_t level, int32_t internalFormat,
                          int32_t width, int32_t height, int32_t border,
                          uint32_t format, uint32_t type, const void* pixels) {
    glTexImage2D(static_cast<GLenum>(target), static_cast<GLint>(level),
                 static_cast<GLint>(internalFormat),
                 static_cast<GLsizei>(width), static_cast<GLsizei>(height),
                 static_cast<GLint>(border), static_cast<GLenum>(format),
                 static_cast<GLenum>(type), pixels);
}

void texParameteriTrampoline(uint32_t target, uint32_t pname, int32_t param) {
    glTexParameteri(static_cast<GLenum>(target), static_cast<GLenum>(pname),
                    static_cast<GLint>(param));
}

void generateMipmapTrampoline(uint32_t target) {
    glGenerateMipmap(static_cast<GLenum>(target));
}

void deleteTexturesTrampoline(int32_t count, const uint32_t* ids) {
    glDeleteTextures(static_cast<GLsizei>(count),
                     reinterpret_cast<const GLuint*>(ids));
}

}  // namespace

const FaceGenGlApi& defaultFaceGenGl() {
    static const FaceGenGlApi api = {
        &genTexturesTrampoline,
        &activeTextureTrampoline,
        &bindTextureTrampoline,
        &texImage2DTrampoline,
        &texParameteriTrampoline,
        &generateMipmapTrampoline,
        &deleteTexturesTrampoline,
    };
    return api;
}

bool uploadEgtTexture(const EgtData& egt,
                      const std::array<float, 50>& textureCoefficients,
                      FaceGenTexture& out,
                      const FaceGenGlApi& gl) {
    if (!gl.genTextures || !gl.bindTexture || !gl.texImage2D) return false;
    if (egt.width == 0 || egt.height == 0) return false;

    // S3 owns the pixel math (v1012 §4.2): face path 30-mode clamp, planar
    // channels, i32 accumulation / 65536, RGBA8 quantization (alpha 127).
    std::vector<uint8_t> rgba;
    if (!applyEgt(egt, textureCoefficients, rgba)) return false;
    const uint64_t pixelCount =
        static_cast<uint64_t>(egt.width) * static_cast<uint64_t>(egt.height);
    if (rgba.size() != pixelCount * 4ull) return false;

    uint32_t id = 0;
    gl.genTextures(1, &id);
    if (id == 0) return false;

    gl.bindTexture(GL_TEXTURE_2D, id);
    gl.texImage2D(GL_TEXTURE_2D, 0, GL_RGBA, static_cast<int32_t>(egt.width),
                  static_cast<int32_t>(egt.height), 0, GL_RGBA,
                  GL_UNSIGNED_BYTE, rgba.data());
    if (gl.texParameteri) {
        gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                         GL_LINEAR_MIPMAP_LINEAR);
        gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
    // Shipped EGT dimensions are powers of two (256x256 / 32x32, v1012 §4.3);
    // mipmaps keep the sampled face stable at distance.
    if (gl.generateMipmap) gl.generateMipmap(GL_TEXTURE_2D);
    gl.bindTexture(GL_TEXTURE_2D, 0);

    out = FaceGenTexture{};
    out.glTextureId = id;
    out.width = egt.width;
    out.height = egt.height;
    out.rgba = std::move(rgba);
    out.uploaded = true;
    return true;
}

bool uploadDefaultFaceTexture(FaceGenTexture& out, const FaceGenGlApi& gl) {
    if (!gl.genTextures || !gl.bindTexture || !gl.texImage2D) return false;
    static const uint8_t kNeutralWhite[4] = {255, 255, 255, 255};

    uint32_t id = 0;
    gl.genTextures(1, &id);
    if (id == 0) return false;

    gl.bindTexture(GL_TEXTURE_2D, id);
    gl.texImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA,
                  GL_UNSIGNED_BYTE, kNeutralWhite);
    if (gl.texParameteri) {
        gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        gl.texParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
    gl.bindTexture(GL_TEXTURE_2D, 0);

    out = FaceGenTexture{};
    out.glTextureId = id;
    out.width = 1;
    out.height = 1;
    out.rgba.assign(kNeutralWhite, kNeutralWhite + 4);
    out.uploaded = true;
    return true;
}

uint32_t selectFaceTextureId(const FaceGenTexture& egtTexture,
                             const FaceGenTexture& defaultTexture,
                             bool* usedFallback) {
    if (egtTexture.isUploaded()) {
        if (usedFallback) *usedFallback = false;
        return egtTexture.glTextureId;
    }
    if (defaultTexture.isUploaded()) {
        if (usedFallback) *usedFallback = true;
        return defaultTexture.glTextureId;
    }
    if (usedFallback) *usedFallback = false;
    return 0;
}

uint32_t bindFaceTexture(const FaceGenTexture& egtTexture,
                         const FaceGenTexture& defaultTexture,
                         const FaceGenGlApi& gl,
                         bool* usedFallback) {
    const uint32_t id = selectFaceTextureId(egtTexture, defaultTexture,
                                             usedFallback);
    if (gl.activeTexture) gl.activeTexture(GL_TEXTURE0);
    if (gl.bindTexture) gl.bindTexture(GL_TEXTURE_2D, id);
    return id;
}

}  // namespace facegen

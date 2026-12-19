#pragma once

#include <GLES3/gl3.h>

namespace gl_safe {

// #303/#313: a GL name cached from a previous EGL context is not a valid object
// in the new context. Deleting a program name that does not exist raises
// GL_INVALID_VALUE (0x501) and leaves a pending error for the next GL call (the
// emulator logged `s_glDeleteProgram: ... GL error 0x501`). Always probe
// glIs*() before deleting and zero the cached name afterwards, even when the
// probe says the object is gone.
//
// The probe and delete operations are template arguments so host tests can
// exercise the exact same guard with an instrumented fake GL, including the
// negative control where the probe is replaced by an unconditional true (guard
// removed) and the fake GL records the 0x501 log.
template <typename IsObjectFn, typename DeleteObjectFn>
inline bool deleteIfValid(GLuint& id, IsObjectFn&& isObject, DeleteObjectFn&& deleteObject) {
    bool deleted = false;
    if (id != 0 && isObject(id)) {
        deleteObject(id);
        deleted = true;
    }
    id = 0;
    return deleted;
}

// Convenience wrappers used by production cleanup paths.
template <typename DeleteFn>
inline bool deleteProgram(GLuint& id, DeleteFn&& deleteProgramCall) {
    return deleteIfValid(id,
                         [](GLuint x) { return glIsProgram(x) != GL_FALSE; },
                         static_cast<DeleteFn&&>(deleteProgramCall));
}

template <typename DeleteFn>
inline bool deleteFramebuffer(GLuint& id, DeleteFn&& deleteFramebufferCall) {
    return deleteIfValid(id,
                         [](GLuint x) { return glIsFramebuffer(x) != GL_FALSE; },
                         static_cast<DeleteFn&&>(deleteFramebufferCall));
}

template <typename DeleteFn>
inline bool deleteRenderbuffer(GLuint& id, DeleteFn&& deleteRenderbufferCall) {
    return deleteIfValid(id,
                         [](GLuint x) { return glIsRenderbuffer(x) != GL_FALSE; },
                         static_cast<DeleteFn&&>(deleteRenderbufferCall));
}

template <typename DeleteFn>
inline bool deleteTexture(GLuint& id, DeleteFn&& deleteTextureCall) {
    return deleteIfValid(id,
                         [](GLuint x) { return glIsTexture(x) != GL_FALSE; },
                         static_cast<DeleteFn&&>(deleteTextureCall));
}

template <typename DeleteFn>
inline bool deleteVertexArray(GLuint& id, DeleteFn&& deleteVertexArrayCall) {
    return deleteIfValid(id,
                         [](GLuint x) { return glIsVertexArray(x) != GL_FALSE; },
                         static_cast<DeleteFn&&>(deleteVertexArrayCall));
}

template <typename DeleteFn>
inline bool deleteBuffer(GLuint& id, DeleteFn&& deleteBufferCall) {
    return deleteIfValid(id,
                         [](GLuint x) { return glIsBuffer(x) != GL_FALSE; },
                         static_cast<DeleteFn&&>(deleteBufferCall));
}

}  // namespace gl_safe

#include "texture_loader.h"
#include <android/asset_manager.h>
#include <android/log.h>
#include <vector>
#include <atomic>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

extern "C" AAssetManager* jni_audio_get_asset_manager();

#define LOG_TAG "TextureLoader"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

std::unordered_map<GLuint, std::pair<int, int>> TextureLoader::s_textureSizes;
std::mutex TextureLoader::s_textureMutex;
static thread_local bool s_suppressTextureDeletesForContextSwitch = false;

void TextureLoader::setSuppressDeletesForContextSwitch(bool suppress) {
    s_suppressTextureDeletesForContextSwitch = suppress;
}

GLuint TextureLoader::loadTextureFromAsset(const std::string& filename) {
    LOGD("Loading texture: %s", filename.c_str());

    AAssetManager* mgr = jni_audio_get_asset_manager();
    if (!mgr) {
        LOGE("AAssetManager not initialized");
        return 0;
    }

    AAsset* asset = AAssetManager_open(mgr, filename.c_str(), AASSET_MODE_BUFFER);
    if (!asset) {
        LOGE("Failed to open asset: %s", filename.c_str());
        return 0;
    }

    off_t len = AAsset_getLength(asset);
    std::vector<unsigned char> buffer(len);
    size_t bytesRead = AAsset_read(asset, buffer.data(), len);
    AAsset_close(asset);

    if (bytesRead != static_cast<size_t>(len)) {
        LOGE("AAsset_read incomplete for %s: read %zu / %ld bytes", filename.c_str(), bytesRead, static_cast<long>(len));
        return 0;
    }

    int width, height, channels;
    unsigned char* pixels = stbi_load_from_memory(buffer.data(), static_cast<int>(len),
                                                   &width, &height, &channels, 4);
    if (!pixels) {
        LOGE("Failed to decode PNG: %s", filename.c_str());
        return 0;
    }

    GLuint textureId = 0;
    glGenTextures(1, &textureId);
    if (textureId == 0) {
        LOGE("glGenTextures failed");
        stbi_image_free(pixels);
        return 0;
    }

    glBindTexture(GL_TEXTURE_2D, textureId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    stbi_image_free(pixels);

    {
        std::lock_guard<std::mutex> lock(s_textureMutex);
        s_textureSizes[textureId] = {width, height};
    }

    LOGI("Texture loaded: %s (%dx%d, %d channels) -> id=%u",
         filename.c_str(), width, height, channels, textureId);
    return textureId;
}

void TextureLoader::deleteTexture(GLuint textureId) {
    if (textureId == 0) return;
    // #313: on a context-switch cleanup / retired background destructor the old
    // texture names are invalid in the new context; do not touch either the GL
    // context or the size map (which now tracks new-context names).
    if (s_suppressTextureDeletesForContextSwitch) return;
    glDeleteTextures(1, &textureId);
    std::lock_guard<std::mutex> lock(s_textureMutex);
    s_textureSizes.erase(textureId);
    LOGD("Texture deleted: id=%u", textureId);
}

bool TextureLoader::getTextureSize(GLuint textureId, int& width, int& height) {
    if (textureId == 0) return false;
    std::lock_guard<std::mutex> lock(s_textureMutex);
    auto it = s_textureSizes.find(textureId);
    if (it != s_textureSizes.end()) {
        width = it->second.first;
        height = it->second.second;
        return true;
    }
    return false;
}

void TextureLoader::clearCache() {
    std::lock_guard<std::mutex> lock(s_textureMutex);
    s_textureSizes.clear();
}

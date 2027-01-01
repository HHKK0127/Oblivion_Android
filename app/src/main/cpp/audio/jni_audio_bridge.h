#pragma once

#include <jni.h>
#include <android/asset_manager.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set AssetManager to native code
 * @param mgr Android AssetManager pointer
 */
void jni_audio_set_asset_manager(AAssetManager* mgr);

/**
 * @brief Get AssetManager
 * @return AAssetManager pointer
 */
AAssetManager* jni_audio_get_asset_manager();

/**
 * @brief Set JavaVM to audio system
 * @param vm JavaVM pointer
 */
void jni_audio_set_java_vm(JavaVM* vm);

/**
 * @brief Set MainActivity instance to audio system
 * Owns a single global reference to the Activity and caches its method IDs.
 * Any previous reference is deleted safely before the new one is stored.
 * @param activity jobject of MainActivity instance
 */
void jni_audio_set_main_activity(jobject activity);

/**
 * @brief Clear the cached MainActivity global reference and method IDs
 * Called from MainActivity.onDestroy() and native teardown. Safe to call
 * more than once; the stored reference is nulled before deletion so the same
 * jobject cannot be DeleteGlobalRef'd twice.
 */
void jni_audio_clear_main_activity();

/**
 * @brief Set the cache directory used to stage BSA audio for Java playback
 * @param path Absolute cache directory path (e.g. context.getCacheDir())
 */
void jni_audio_set_cache_dir(const char* path);

/**
 * @brief Get the cache directory used to stage BSA audio
 * @return Absolute cache directory path
 */
const char* jni_audio_get_cache_dir();

/**
 * @brief Execute BGM playback from Java side
 * Calls MainActivity.playBGM(path) via JNI
 * @param path Audio file path (relative to assets/)
 */
void jni_audio_call_play_bgm(const char* path);

/**
 * @brief Execute BGM stop from Java side
 * Calls MainActivity.stopBGM() via JNI
 */
void jni_audio_call_stop_bgm();

/**
 * @brief Execute SE playback from Java side
 * Calls MainActivity.playSE(path) via JNI
 * @param path Audio file path (relative to assets/)
 */
void jni_audio_call_play_se(const char* path);

/**
 * @brief Execute book page-turn click playback from Java side
 * Calls MainActivity.playBookClick(int) on the dedicated book click SoundPool.
 * @param variant Normalized UIMenuTabs variant index (0..2)
 * @return true when the JNI call was dispatched, false if the bridge is not ready
 */
bool jni_audio_call_play_book_click(int variant);

#ifdef __cplusplus
}
#endif

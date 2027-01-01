#include <jni.h>
#include <android/log.h>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <android/native_window_jni.h>
#include <chrono>
#include <thread>
#include <vector>
#include "engine/renderer.h"
#include "engine/texture_loader.h"
#include "system/display_modes.h"
#include "system/scene_time_throttle.h"
#include "ui/viewer_3d.h"
#include "video/bink_video_player.h"
#include "video/video_decoder_jni.h"
#include "audio/jni_audio_bridge.h"

#define LOG_TAG "JNI_Bridge"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

static Renderer* g_renderer = nullptr;
// #313: an old Renderer is cleaned synchronously (GL deletes must run before
// the next renderer creates names in the same context) but its heavy CPU
// destructor is deferred until after the first frame swap so onWindowResize
// unblocks quickly. Destructor cleanups are suppressed because cleanup() has
// already run on the old context's names.
static std::vector<Renderer*> g_retiredRenderers;
static int g_framesSinceInit = 0;
AAssetManager* g_assetManager = nullptr;
std::string g_pendingDataPath;

// Phase 66 P19: real frame pacing. Renderer::render() used to be handed the
// constant 1/60 s, so every dt-driven system ran in slow motion below 60 FPS.
// These track the previous frame so nativeRenderFrame() can pass the measured
// interval instead.
static std::chrono::steady_clock::time_point g_lastFrameTime;
static bool g_hasLastFrameTime = false;

extern "C" {
    void jni_audio_set_asset_manager(AAssetManager* mgr);
    void jni_audio_set_java_vm(JavaVM* vm);
    void jni_audio_set_main_activity(jobject activity);
    void jni_audio_clear_main_activity();
}

// Exposes the active Renderer to other translation units.
extern "C" Renderer* jni_bridge_get_renderer() {
    return g_renderer;
}

// Initialize engine and return handle to Java
extern "C" JNIEXPORT jlong JNICALL
Java_com_example_oblivion_GameRenderer_nativeInitEngine(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("=== nativeInitEngine called ===");

    if (g_renderer != nullptr) {
        LOGI("Renderer already existed when new OpenGL context was created (app resume).");
        LOGI("Cleaning up old Renderer synchronously; heavy destructor deferred (#313)...");
        // #313: old texture names are invalid in this new EGL context; skip the
        // raw glDeleteTextures calls (and their per-id logs) while zeroing IDs.
        TextureLoader::setSuppressDeletesForContextSwitch(true);
        g_renderer->cleanupForContextSwitch();
        TextureLoader::setSuppressDeletesForContextSwitch(false);
        g_renderer->suppressDestructorCleanup();
        g_retiredRenderers.push_back(g_renderer);
        g_renderer = nullptr;
        // Phase 66 P19: the paused session's timestamp is meaningless for the new
        // renderer, so start its first frame from the 1/60 s fallback instead of
        // the 100 ms clamp.
        g_hasLastFrameTime = false;
    }

    LOGI("Creating new Renderer instance...");
    try {
        LOGI("STEP 1: Allocating Renderer object...");
        g_renderer = new Renderer();
        LOGI("STEP 1: SUCCESS - Renderer object allocated");

        LOGI("STEP 2: Calling Renderer::initSync(1920, 1080)...");
        bool initResult = g_renderer->initSync(1920, 1080);  // Deferred rest finishes in frames

        LOGI("STEP 2: initSync() returned %d", initResult ? 1 : 0);
        __android_log_print(ANDROID_LOG_INFO, LOG_TAG, "===== INIT RESULT: %s =====",
                            initResult ? "SUCCESS" : "FAILED");

        if (!initResult) {
            LOGE("CRITICAL: Renderer::initSync() returned false - initialization failed");
            LOGE("Deleting Renderer instance...");
            g_renderer->cleanup();
            g_renderer->suppressDestructorCleanup();
            delete g_renderer;
            g_renderer = nullptr;
            LOGE("Renderer deleted, returning 0 to Java");
            return 0;
        }

        g_framesSinceInit = 0;
        LOGI("SUCCESS: Renderer sync essentials initialized; deferred jobs run per-frame");
        jlong handle = reinterpret_cast<jlong>(g_renderer);
        LOGI("Returning handle to Java: %p", g_renderer);
        return handle;
    } catch (const std::exception& e) {
        LOGE("EXCEPTION in nativeInitEngine: %s", e.what());
        LOGE("Exception type details: checking std::exception");
        if (g_renderer) {
            g_renderer->cleanup();
            g_renderer->suppressDestructorCleanup();
            delete g_renderer;
            g_renderer = nullptr;
        }
        return 0;
    } catch (...) {
        LOGE("UNKNOWN EXCEPTION in nativeInitEngine");
        if (g_renderer) {
            g_renderer->cleanup();
            g_renderer->suppressDestructorCleanup();
            delete g_renderer;
            g_renderer = nullptr;
        }
        return 0;
    }
}

// Initialize audio bridge with asset manager & JavaVM (Phase 8+)
extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeInitAudioBridge(
        JNIEnv* env,
        [[maybe_unused]] jclass clazz,
        jobject assetManager,
        jobject mainActivity) {
    LOGI("nativeInitAudioBridge called");

    if (!assetManager) {
        LOGE("AssetManager is null");
        return;
    }

    // Get AAssetManager and set to global variable (used by TextRenderer and Audio)
    AAssetManager* mgr = AAssetManager_fromJava(env, assetManager);
    if (!mgr) {
        LOGE("Failed to get AAssetManager from Java");
        return;
    }
    g_assetManager = mgr;
    LOGI("g_assetManager set successfully: %p", g_assetManager);

#ifdef AUDIO_SYSTEM_ENABLED
    jni_audio_set_asset_manager(mgr);
    LOGD("AAssetManager set for audio system");

    // Get and set JavaVM
    JavaVM* vm = nullptr;
    if (env->GetJavaVM(&vm) != JNI_OK) {
        LOGE("Failed to get JavaVM");
        return;
    }
    jni_audio_set_java_vm(vm);
    LOGD("JavaVM set");

    // Set MainActivity instance. Pass the local jobject directly:
    // jni_audio_set_main_activity() owns the single global reference (and
    // deletes any previous one), so creating one here would leak a second ref
    // per call (GH #8).
    if (mainActivity) {
        jni_audio_set_main_activity(mainActivity);
        LOGD("MainActivity reference passed to audio bridge (bridge owns global ref)");
    } else {
        LOGE("MainActivity object is null");
        return;
    }
#else
    LOGD("Audio system disabled, skipping audio bridge setup");
#endif

    LOGI("Asset manager bridge initialized successfully");
}

// #268: release the Activity global reference when MainActivity is destroyed
// (GH issue #8 global-ref leak). Safe to call repeatedly; method IDs are reset
// with the reference by jni_audio_clear_main_activity().
extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeClearAudioActivity(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jclass clazz) {
    LOGI("nativeClearAudioActivity called");
    jni_audio_clear_main_activity();
}

// Set viewport with handle parameter
extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeSetViewport(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jlong handle,
        jint width,
        jint height) {
    LOGD("nativeSetViewport called: %d x %d", width, height);

    Renderer* renderer = reinterpret_cast<Renderer*>(handle);
    if (renderer) {
        renderer->resize(width, height);
    }
}

// Set view (physical) size for touch coordinate conversion
extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeSetViewSize(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jlong handle,
        jfloat width,
        jfloat height) {
    LOGD("nativeSetViewSize called: %.1f x %.1f", width, height);
    Renderer* renderer = reinterpret_cast<Renderer*>(handle);
    if (renderer) {
        renderer->setViewSize(width, height);
    }
}

// Feed the platform display modes to the shared resolution list (RE section 36).
// Called once from the Java side after the surface exists; the arrays may be
// empty, in which case the authored presets stay in place.
extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeSetDisplayModes(
        JNIEnv* env,
        [[maybe_unused]] jobject obj,
        [[maybe_unused]] jlong handle,
        jintArray widths,
        jintArray heights) {
    if (widths == nullptr || heights == nullptr) {
        return;
    }
    const jsize count = env->GetArrayLength(widths);
    if (count <= 0 || env->GetArrayLength(heights) != count) {
        LOGE("nativeSetDisplayModes: ignoring mismatched arrays");
        return;
    }
    std::vector<jint> width_values(static_cast<size_t>(count));
    std::vector<jint> height_values(static_cast<size_t>(count));
    env->GetIntArrayRegion(widths, 0, count, width_values.data());
    env->GetIntArrayRegion(heights, 0, count, height_values.data());

    // jint is int32_t, which is int on every Android ABI, so the arrays can be
    // handed over without a conversion pass.
    static_assert(sizeof(jint) == sizeof(int), "jint must match int");
    display_modes::set_supported(reinterpret_cast<const int*>(width_values.data()),
                                 reinterpret_cast<const int*>(height_values.data()),
                                 static_cast<int>(count));
    LOGI("nativeSetDisplayModes: %d mode(s) reported, %d kept", static_cast<int>(count),
         display_modes::count());
}

// Render frame with handle parameter
extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeRenderFrame(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jlong handle) {
    Renderer* renderer = reinterpret_cast<Renderer*>(handle);
    if (renderer) {
        ++g_framesSinceInit;
        // #313: after the first frame swap (which unblocks onWindowResize),
        // retire old Renderers whose GL resources were already cleaned.
        if (g_framesSinceInit >= 2 && !g_retiredRenderers.empty()) {
            std::vector<Renderer*> stillRunning;
            int dispatched = 0;
            for (Renderer* retired : g_retiredRenderers) {
                if (!retired->isReadyForDeferredDelete()) {
                    stillRunning.push_back(retired);
                    continue;
                }
                // #313: remaining destructor work is CPU-only after the sync
                // context-switch cleanup; run it off the GL thread so a slow
                // cell/UI teardown cannot stall the next frame or next resize.
                std::thread([retired]() {
                    TextureLoader::setSuppressDeletesForContextSwitch(true);
                    delete retired;
                    TextureLoader::setSuppressDeletesForContextSwitch(false);
                }).detach();
                ++dispatched;
            }
            if (dispatched > 0) {
                LOGI("Retired Renderer destructor dispatched to background (%d instance(s), %zu still parsing)",
                     dispatched, stillRunning.size());
            }
            g_retiredRenderers.swap(stillRunning);
        }
        // Phase 66 P19: see the g_lastFrameTime comment. The clamp below keeps a
        // stale timestamp harmless, but clearing it makes the first frame after
        // a fresh renderer exact rather than merely bounded.
        static constexpr float kFallbackDelta = 1.0f / 60.0f;
        // RE 42.3.4: the original Timer::Update clamps the frame delta at
        // 166.666 ms before converting to seconds, so a hitch never advances
        // game time by more than one sixth of a second.
        static constexpr float kMaxDelta = 0.166666f;

        const std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
        float deltaTime = kFallbackDelta;
        if (g_hasLastFrameTime) {
            deltaTime = std::chrono::duration<float>(now - g_lastFrameTime).count();
            if (deltaTime < 0.0f) deltaTime = 0.0f;
            if (deltaTime > kMaxDelta) deltaTime = kMaxDelta;
        }
        g_lastFrameTime = now;
        g_hasLastFrameTime = true;

        // RE 54.3 (v230 3-2): fGlobalTimeMultiplier must not scale frame
        // delta. The EXE folds it only into the game clock at 0x47D170 (INI
        // node 0xB06704, not a GMST), and it is a distinct mechanism from
        // TimeScale, which only drives the SkyWeatherSystem clock. Scaling dt
        // here would run every subsystem by the multiplier rate. The former
        // frame-dt multiply via gmst::getLive() was removed accordingly.

        // RE §54.2: FUN_00889810 runs right after Timer::Update in
        // PerFrameUpdate (RE §64.4 steps 6-7). It accumulates dt_game and
        // advances the internal time every 2nd/3rd frame per the
        // SetSceneIsComplex latch, then clears the latch (EXE 0x40DBB9-0x40DBCB).
        SceneTimeThrottle::instance().frame_update(deltaTime);

        renderer->render(deltaTime);
    } else {
        LOGD("WARNING: nativeRenderFrame called with null renderer handle");
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeCleanup(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeCleanup called");

    if (g_renderer) {
        g_renderer->cleanup();
        g_renderer->suppressDestructorCleanup();
        delete g_renderer;
        g_renderer = nullptr;
    }
    for (Renderer* retired : g_retiredRenderers) {
        delete retired;
    }
    g_retiredRenderers.clear();
    g_framesSinceInit = 0;
    // Phase 66 P19: drop the frame timestamp so the next renderer's first frame
    // measures from its own start rather than from the previous session.
    g_hasLastFrameTime = false;
    // Native teardown path: drop the cached Activity global ref and method IDs.
    jni_audio_clear_main_activity();
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeSetLanguage(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jint language) {
    LOGD("nativeSetLanguage called: %d", language);

    if (g_renderer) {
        auto locMgr = g_renderer->getLocalizationManager();
        if (locMgr) {
            locMgr->setLanguage(static_cast<Language>(language));
        }
    }
}

extern "C" JNIEXPORT jint JNICALL
Java_com_example_oblivion_GameRenderer_nativeGetLanguage(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    if (g_renderer) {
        auto locMgr = g_renderer->getLocalizationManager();
        if (locMgr) {
            return static_cast<jint>(locMgr->getLanguage());
        }
    }
    return 0;  // ENGLISH
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_oblivion_GameRenderer_nativeGetString(
        JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jstring key) {
    if (!g_renderer) {
        return env->NewStringUTF("");
    }

    auto locMgr = g_renderer->getLocalizationManager();
    if (!locMgr) {
        return env->NewStringUTF("");
    }

    const char* keyStr = env->GetStringUTFChars(key, nullptr);
    std::string result = locMgr->getString(keyStr);
    env->ReleaseStringUTFChars(key, keyStr);

    return env->NewStringUTF(result.c_str());
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeOnTouchEvent(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jlong handle,
        jint pointerId,
        jfloat x,
        jfloat y,
        jint action) {
    __android_log_print(ANDROID_LOG_DEBUG, "JNIBridge", "nativeOnTouchEvent called: handle=%ld, pointerId=%d, x=%.1f, y=%.1f, action=%d", (long)handle, pointerId, x, y, action);
    Renderer* renderer = reinterpret_cast<Renderer*>(handle);
    if (renderer) {
        __android_log_print(ANDROID_LOG_DEBUG, "JNIBridge", "Calling renderer->onTouchEvent...");
        renderer->onTouchEvent(pointerId, x, y, action);
        __android_log_print(ANDROID_LOG_DEBUG, "JNIBridge", "renderer->onTouchEvent returned");
    } else {
        __android_log_print(ANDROID_LOG_ERROR, "JNIBridge", "nativeOnTouchEvent: renderer is NULL!");
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeOnScrollWheel(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jlong handle,
        jfloat delta) {
    Renderer* renderer = reinterpret_cast<Renderer*>(handle);
    if (renderer) {
        renderer->onScrollWheel(delta);
    }
}

// Set BSA data path from Java (e.g., external storage path)
extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeSetDataPath(
        JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jstring dataPath) {
    const char* pathStr = env->GetStringUTFChars(dataPath, nullptr);
    std::string path(pathStr ? pathStr : "");
    env->ReleaseStringUTFChars(dataPath, pathStr);

    // #313: this is called from onSurfaceCreated immediately before
    // nativeInitEngine(). Store the path for the new renderer's initSync/deferred
    // BSA job; never run loadBSAArchives() on the old renderer here (that was a
    // hidden multi-second synchronous BSA/ESM scan during rapid recreations).
    g_pendingDataPath = path;
    LOGI("nativeSetDataPath: stored path for next renderer init/deferred load: %s", path.c_str());
}


// Set the audio cache directory from Java (used to stage BSA audio for playback)
extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeSetAudioCacheDir(
        JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jstring cacheDir) {
    const char* pathStr = env->GetStringUTFChars(cacheDir, nullptr);
    std::string path(pathStr ? pathStr : "");
    env->ReleaseStringUTFChars(cacheDir, pathStr);

    jni_audio_set_cache_dir(path.c_str());
    LOGI("Audio cache dir set to: %s", path.c_str());
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeOnKeyPress(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jint key) {
    if (!g_renderer || !g_renderer->isFullyInitialized()) {
        return;
    }
    if (g_renderer->handleOptionsKey(key)) {
        return;
    }
    if (g_renderer->getTitleScreen()) {
        g_renderer->getTitleScreen()->onKeyPress(key);
    }
}

// NAME-tab keyboard ownership. The Android side polls this to decide whether the
// shared 1x1 input sink belongs to the character-creation panel or to the debug
// console, and pushes every edit back so the field updates as it is typed.
extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeIsCharacterNameInputActive(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    return (g_renderer && g_renderer->isCharacterNameInputActive()) ? JNI_TRUE
                                                                    : JNI_FALSE;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_oblivion_GameRenderer_nativeOnCharacterNameChanged(
        JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jstring name) {
    if (!g_renderer || !name) {
        return name;
    }
    const char* chars = env->GetStringUTFChars(name, nullptr);
    if (!chars) {
        return name;
    }
    // Returns the name the field accepted (the Panel drops an over-wide one), so
    // the Android side can mirror it back into the shared EditText.
    const std::string accepted = g_renderer->setCharacterName(std::string(chars));
    env->ReleaseStringUTFChars(name, chars);
    return env->NewStringUTF(accepted.c_str());
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeTitleScreenActive(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    if (g_renderer) {
        return g_renderer->isTitleScreenActive() ? JNI_TRUE : JNI_FALSE;
    }
    return JNI_TRUE;
}

// Title screen video texture bridge
extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeSetTitleVideoTexture(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jint textureId) {
    LOGI("nativeSetTitleVideoTexture called: textureId=%d", textureId);
    if (g_renderer && g_renderer->getTitleScreen()) {
        g_renderer->getTitleScreen()->setVideoBackgroundTexture(static_cast<GLuint>(textureId));
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeSetTitleVideoLogoPhase(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jboolean active) {
    if (g_renderer && g_renderer->getTitleScreen()) {
        g_renderer->getTitleScreen()->setVideoLogoPhase(active == JNI_TRUE);
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeUpdateTitleVideoTexture(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    if (g_renderer && g_renderer->getTitleScreen()) {
        g_renderer->getTitleScreen()->updateVideoBackground();
    }
}
// End title screen video texture bridge

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeSetTargetFPS(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jint fps) {
    LOGD("nativeSetTargetFPS called: %d", fps);

    if (g_renderer) {
        g_renderer->setTargetFPS(static_cast<int>(fps));
    }
}

extern "C" JNIEXPORT jint JNICALL
Java_com_example_oblivion_GameRenderer_nativeGetTargetFPS(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    if (g_renderer) {
        return static_cast<jint>(g_renderer->getTargetFPS());
    }
    return 60;  // Default
}

// ============================================
// Phase 30 Step 13: Integration Test Runner
// ============================================
#include "tests/phase30_integration_test.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_oblivion_GameRenderer_nativeRunPhase30Test(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jstring assetPath) {
    const char* path = env->GetStringUTFChars(assetPath, nullptr);
    std::string basePathStr(path);
    env->ReleaseStringUTFChars(assetPath, path);

    LOGI("=== Phase 30 Integration Test START ===");
    LOGI("Asset path: %s", basePathStr.c_str());

    Phase30IntegrationTest test;
    bool allPassed = test.runAllTests(basePathStr);

    std::string summary = test.getSummary();
    LOGI("=== Phase 30 Integration Test END: %s ===",
         allPassed ? "ALL PASSED" : "SOME FAILED");

    return env->NewStringUTF(summary.c_str());
}

// Phase 45: Unit Test Runner
// ============================================
#include "tests/phase45_unit_tests.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_oblivion_GameRenderer_nativeRunPhase45Test(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("=== Phase 45 Unit Test START ===");

    Phase45UnitTests test;
    bool allPassed = test.runAllTests();

    std::string summary = test.getSummary();
    LOGI("=== Phase 45 Unit Test END: %s ===",
         allPassed ? "ALL PASSED" : "SOME FAILED");

    return env->NewStringUTF(summary.c_str());
}

// ============================================
// Phase 48: Game Loop Integration Test Runner
// ============================================
#include "tests/phase48_integration_test.h"
#include "tests/phase48_stress_test.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_oblivion_GameRenderer_nativeRunPhase48Tests(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("=== Phase 48 Integration Test START ===");

    Phase48IntegrationTest test;
    bool allPassed = test.runAllTests();

    std::string summary = test.getSummary();
    LOGI("=== Phase 48 Integration Test END: %s ===",
         allPassed ? "ALL PASSED" : "SOME FAILED");

    return env->NewStringUTF(summary.c_str());
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_oblivion_GameRenderer_nativeRunPhase48StressTests(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("=== Phase 48 Stress Test START ===");

    Phase48StressTest test;
    bool allPassed = test.runAllTests();

    std::string summary = test.getSummary();
    LOGI("=== Phase 48 Stress Test END: %s ===",
         allPassed ? "ALL PASSED" : "SOME FAILED");

    return env->NewStringUTF(summary.c_str());
}

// ============================================
// Phase 38: Script VM Unit Test Runner
// ============================================
#include "tests/script_vm_tests.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_oblivion_GameRenderer_nativeRunScriptVmTests(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("=== Phase 38 Script VM Test START ===");

    ScriptVMTests test;
    bool allPassed = test.runAllTests();

    std::string summary = test.getSummary();
    LOGI("=== Phase 38 Script VM Test END: %s ===",
         allPassed ? "ALL PASSED" : "SOME FAILED");

    return env->NewStringUTF(summary.c_str());
}

// ============================================
// Phase 69: Container Persistence Test Runner
// ============================================
#include "tests/phase69_persistence_tests.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_oblivion_GameRenderer_nativeRunPhase69PersistenceTests(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("=== Phase 69 Persistence Test START ===");

    Phase69PersistenceTests test;
    bool allPassed = test.runAllTests();

    std::string summary = test.getSummary();
    LOGI("=== Phase 69 Persistence Test END: %s ===",
         allPassed ? "ALL PASSED" : "SOME FAILED");

    return env->NewStringUTF(summary.c_str());
}

// ============================================
// Phase 70: plugins.txt Grammar / Load Order Test Runner
// ============================================
#include "tests/plugin_list_tests.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_oblivion_GameRenderer_nativeRunPluginListTests(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("=== Plugin List Test START ===");

    PluginListTests test;
    bool allPassed = test.runAllTests();

    std::string summary = test.getSummary();
    LOGI("=== Plugin List Test END: %s ===",
         allPassed ? "ALL PASSED" : "SOME FAILED");

    return env->NewStringUTF(summary.c_str());
}

// ============================================
// Phase 70: FormID Index Remapping Test Runner
// ============================================
#include "tests/formid_index_tests.h"

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_oblivion_GameRenderer_nativeRunFormIDIndexTests(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("=== FormID Index Test START ===");

    FormIDIndexTests test;
    bool allPassed = test.runAllTests();

    std::string summary = test.getSummary();
    LOGI("=== FormID Index Test END: %s ===",
         allPassed ? "ALL PASSED" : "SOME FAILED");

    return env->NewStringUTF(summary.c_str());
}

// ============================================
// Phase 52: FaceGen System Initialization
// ============================================
#include "character/face_gen_morpher.h"

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeInitFaceGen(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("=== nativeInitFaceGen called ===");

    auto& faceGen = facegen::FaceGenMorpher::instance();
    bool result = faceGen.initialize(nullptr);

    if (result) {
        LOGI("FaceGenMorpher initialized successfully");
        LOGI("Base mesh vertices: %lu", static_cast<unsigned long>(faceGen.getBaseMeshVertexCount()));
        LOGI("Morph targets: %lu", static_cast<unsigned long>(faceGen.getMorphTargetCount()));
    } else {
        LOGE("FaceGenMorpher initialization failed");
    }

    return result ? JNI_TRUE : JNI_FALSE;
}

// ============================================
// Phase 53: Bink Video System
// ============================================

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeInitBinkVideo(
        JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jobject surface,
        jstring videoBasePath) {
    LOGI("=== nativeInitBinkVideo called ===");

    if (!surface) {
        LOGE("nativeInitBinkVideo: surface is null");
        return JNI_FALSE;
    }

    // Get ANativeWindow from Surface
    ANativeWindow* window = ANativeWindow_fromSurface(env, surface);
    if (!window) {
        LOGE("nativeInitBinkVideo: failed to get ANativeWindow");
        return JNI_FALSE;
    }

    // Initialize BinkVideoPlayer singleton
    auto& player = oblivion::video::BinkVideoPlayer::instance();
    bool result = player.initialize(window);

    // Release ANativeWindow ref regardless of result
    ANativeWindow_release(window);

    if (result) {
        // Set video base path for resolving relative file paths
        if (videoBasePath) {
            const char* basePathStr = env->GetStringUTFChars(videoBasePath, nullptr);
            if (basePathStr) {
                player.setVideoBasePath(std::string(basePathStr));
                env->ReleaseStringUTFChars(videoBasePath, basePathStr);
            }
        }

        // Initialize JNI references for VideoDecoderJNI
        oblivion::video::VideoDecoderJNI::initJNI(env);
        oblivion::video::registerVideoDecoderNatives(env);

        LOGI("BinkVideoPlayer initialized successfully");
    } else {
        LOGE("BinkVideoPlayer initialization failed");
    }

    return result ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeGenerateNpcFace(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jint npcId) {
    LOGD("nativeGenerateNpcFace called for NPC %d", npcId);

    auto& faceGen = facegen::FaceGenMorpher::instance();
    if (!faceGen.isInitialized()) {
        LOGE("FaceGenMorpher not initialized");
        return JNI_FALSE;
    }

    // Generate face from ESM data if available
    bool result = faceGen.generateFaceFromESM(static_cast<uint32_t>(npcId));
    if (!result) {
        // Generate with default shape if no ESM data
        facegen::FaceShape defaultShape;
        result = faceGen.generateMorphedMesh(static_cast<uint32_t>(npcId), defaultShape);
    }

    return result ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativePlayVideo(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jstring clipId,
        jboolean loop) {
    if (!clipId) {
        LOGE("nativePlayVideo: clipId is null");
        return JNI_FALSE;
    }

    const char* clipIdStr = env->GetStringUTFChars(clipId, nullptr);
    std::string clipIdCpp(clipIdStr);
    env->ReleaseStringUTFChars(clipId, clipIdStr);

    auto& player = oblivion::video::BinkVideoPlayer::instance();
    bool result = player.play(clipIdCpp, loop == JNI_TRUE);

    return result ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeLoadFaceGenData(
        JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jint npcId,
        jbyteArray fggsData,
        jbyteArray fggaData,
        jbyteArray fgtsData) {
    LOGD("nativeLoadFaceGenData called for NPC %d", npcId);

    auto& faceGen = facegen::FaceGenMorpher::instance();
    if (!faceGen.isInitialized()) {
        LOGE("FaceGenMorpher not initialized");
        return JNI_FALSE;
    }

    // Get byte arrays from Java
    jbyte* fggs = fggsData ? env->GetByteArrayElements(fggsData, nullptr) : nullptr;
    jbyte* fgga = fggaData ? env->GetByteArrayElements(fggaData, nullptr) : nullptr;
    jbyte* fgts = fgtsData ? env->GetByteArrayElements(fgtsData, nullptr) : nullptr;

    jsize fggsLen = fggsData ? env->GetArrayLength(fggsData) : 0;
    jsize fggaLen = fggaData ? env->GetArrayLength(fggaData) : 0;
    jsize fgtsLen = fgtsData ? env->GetArrayLength(fgtsData) : 0;

    // Parse FaceGen record
    facegen::FaceGenRecord record = facegen::FaceGenParser::parseFromSubrecords(
        static_cast<uint32_t>(npcId),
        reinterpret_cast<const uint8_t*>(fggs), static_cast<size_t>(fggsLen),
        reinterpret_cast<const uint8_t*>(fgga), static_cast<size_t>(fggaLen),
        reinterpret_cast<const uint8_t*>(fgts), static_cast<size_t>(fgtsLen)
    );

    // Release byte arrays
    if (fggs) env->ReleaseByteArrayElements(fggsData, fggs, JNI_ABORT);
    if (fgga) env->ReleaseByteArrayElements(fggaData, fgga, JNI_ABORT);
    if (fgts) env->ReleaseByteArrayElements(fgtsData, fgts, JNI_ABORT);

    // Load into FaceGenMorpher
    bool result = faceGen.loadFaceGenData(static_cast<uint32_t>(npcId), record);
    return result ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeStopVideo(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    auto& player = oblivion::video::BinkVideoPlayer::instance();
    player.stop();
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativePauseVideo(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    auto& player = oblivion::video::BinkVideoPlayer::instance();
    player.pause();
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeResumeVideo(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    auto& player = oblivion::video::BinkVideoPlayer::instance();
    player.resume();
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeIsVideoPlaying(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    auto& player = oblivion::video::BinkVideoPlayer::instance();
    return player.isPlaying() ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeSetVideoVolume(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jfloat volume) {
    auto& player = oblivion::video::BinkVideoPlayer::instance();
    player.setVolume(volume);
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeShutdownBinkVideo(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeShutdownBinkVideo called");
    auto& player = oblivion::video::BinkVideoPlayer::instance();
    player.shutdown();
}

// ============================================
// Debug System Toggle Methods
// ============================================

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeToggleDebugConsole(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeToggleDebugConsole called");
    if (g_renderer) {
        g_renderer->toggleGameConsole();
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeToggleNpcDebug(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeToggleNpcDebug called");
    if (g_renderer) {
        g_renderer->toggleNpcDebugVisualizer();
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeToggleWorldDebug(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeToggleWorldDebug called");
    if (g_renderer) {
        g_renderer->toggleWorldDebugInfo();
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeTogglePerfGraph(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeTogglePerfGraph called");
    if (g_renderer) {
        g_renderer->togglePerformanceGraph();
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeToggleAllDebug(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeToggleAllDebug called");
    if (g_renderer) {
        g_renderer->toggleAllDebugSystems();
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeToggleDebugMenu(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeToggleDebugMenu called");
    if (g_renderer) {
        g_renderer->toggleDebugMenu();
    }
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeIsDebugMenuVisible(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    if (g_renderer) {
        return g_renderer->isDebugMenuVisible();
    }
    return JNI_FALSE;
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeDebugMenuSelectTab(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jint tabIndex) {
    LOGI("nativeDebugMenuSelectTab(%d) called", tabIndex);
    if (g_renderer) {
        auto* dm = g_renderer->getDebugMenu();
        if (dm) {
            dm->selectTab(static_cast<int>(tabIndex));
        }
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeToggle3DViewer(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeToggle3DViewer called");
    if (g_renderer) {
        auto* dm = g_renderer->getDebugMenu();
        if (dm) {
            auto* v3d = dm->getViewer3D();
            if (v3d) {
                v3d->toggle();
                LOGI("3D Viewer %s", v3d->isVisible() ? "ON" : "OFF");
            }
        }
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeStartGame(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeStartGame called");
    if (g_renderer) {
        g_renderer->startGame();
    }
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeOnBackKey(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    LOGI("nativeOnBackKey called");
    if (g_renderer) {
        return g_renderer->handleBackKey() ? JNI_TRUE : JNI_FALSE;
    }
    return JNI_FALSE;
}

extern "C" JNIEXPORT void JNICALL
Java_com_example_oblivion_GameRenderer_nativeExecuteConsoleCommand(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jstring command) {
    if (!g_renderer) {
        LOGE("nativeExecuteConsoleCommand called but renderer is null");
        return;
    }
    GameConsole* console = g_renderer->getGameConsole();
    if (!console) {
        LOGE("nativeExecuteConsoleCommand called but GameConsole is null");
        return;
    }
    const char* cmdStr = env->GetStringUTFChars(command, nullptr);
    if (cmdStr == nullptr) {
        return;
    }
    std::string cmd(cmdStr);
    env->ReleaseStringUTFChars(command, cmdStr);
    LOGI("nativeExecuteConsoleCommand: %s", cmd.c_str());
    console->executeCommand(cmd);
}

// Soft-keyboard bridge for the debug console.
//
// The command line itself lives in a Kotlin EditText (see ConsoleInputBridge),
// so only the console state queries and the non-text keys need to reach native.
extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeOnConsoleKeyPress(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj,
        jint key) {
    if (!g_renderer) {
        return JNI_FALSE;
    }
    GameConsole* console = g_renderer->getGameConsole();
    if (!console || !console->isVisible()) {
        return JNI_FALSE;
    }
    console->onKeyPress(key);
    return JNI_TRUE;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeIsGameConsoleVisible(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    if (g_renderer) {
        GameConsole* console = g_renderer->getGameConsole();
        if (console) {
            return console->isVisible() ? JNI_TRUE : JNI_FALSE;
        }
    }
    return JNI_FALSE;
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_oblivion_GameRenderer_nativeIsExitRequested(
        [[maybe_unused]] JNIEnv* env,
        [[maybe_unused]] jobject obj) {
    if (g_renderer) {
        return g_renderer->isExitRequested() ? JNI_TRUE : JNI_FALSE;
    }
    return JNI_FALSE;
}

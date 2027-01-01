#include <android/asset_manager.h>
#include <android/log.h>
#include <jni.h>
#include <cstring>
#include <mutex>
#include <string>

#undef LOG_TAG
#define LOG_TAG "AudioJNI"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

extern AAssetManager* g_assetManager;
JavaVM* g_javaVM = nullptr;
jobject g_mainActivity = nullptr;

// Cache directory for staged BSA audio (set from Java)
static std::string g_cacheDir;

// Method IDs for MainActivity audio methods (cached)
static jmethodID g_playBGMMethodId = nullptr;
static jmethodID g_stopBGMMethodId = nullptr;
static jmethodID g_playSEMethodId = nullptr;
static jmethodID g_playBookClickMethodId = nullptr;

// Serializes Activity global-ref ownership between set/clear (Activity destroy
// / native teardown) and JNI audio calls from the render thread.
static std::mutex g_activityMutex;

static void reset_activity_method_ids() {
    g_playBGMMethodId = nullptr;
    g_stopBGMMethodId = nullptr;
    g_playSEMethodId = nullptr;
    g_playBookClickMethodId = nullptr;
}

// Releases g_mainActivity exactly once. A global ref is never dropped from the
// slot without DeleteGlobalRef: if no JNIEnv is available the reference is
// kept intact for a later retry and false is returned. On success the slot is
// nulled before DeleteGlobalRef so repeated/concurrent clears cannot delete the
// same reference twice; cached method IDs are reset because they belong to the
// previous Activity's class and must never be reused after its ref is freed.
static bool clear_activity_locked(JNIEnv* env) {
    if (!g_mainActivity) {
        reset_activity_method_ids();
        return true;
    }
    if (!env) {
        LOGW("Cannot clear MainActivity global ref: no JNIEnv (keeping ref for retry)");
        return false;
    }

    jobject previous = g_mainActivity;
    g_mainActivity = nullptr;
    reset_activity_method_ids();
    env->DeleteGlobalRef(previous);
    LOGI("MainActivity global ref deleted for audio");
    return true;
}

extern "C" {

void jni_audio_set_cache_dir(const char* path) {
    g_cacheDir = path ? path : "";
    LOGI("Audio cache dir set: %s", g_cacheDir.c_str());
}

const char* jni_audio_get_cache_dir() {
    return g_cacheDir.c_str();
}

void jni_audio_set_asset_manager(AAssetManager* mgr) {
    g_assetManager = mgr;
    if (mgr) {
        LOGI("AAssetManager set for audio");
    }
}

AAssetManager* jni_audio_get_asset_manager() {
    return g_assetManager;
}

void jni_audio_set_java_vm(JavaVM* vm) {
    g_javaVM = vm;
    if (vm) {
        LOGI("JavaVM set for audio");
    }
}

void jni_audio_set_main_activity(jobject activity) {
    std::lock_guard<std::mutex> lock(g_activityMutex);
    if (!g_javaVM) {
        LOGE("JavaVM not initialized");
        return;
    }

    JNIEnv* env = nullptr;
    bool attached = false;
    g_javaVM->GetEnv((void**)&env, JNI_VERSION_1_6);
    if (!env) {
        int status = g_javaVM->AttachCurrentThread(&env, nullptr);
        if (status != JNI_OK || !env) {
            LOGE("Failed to get JNI environment: status=%d", status);
            return;
        }
        attached = true;
    }

    // Delete previous activity reference and drop stale method IDs. This is
    // also the recovery path after Activity recreation: the old global ref is
    // released exactly once (null-before-delete in the helper). If it cannot
    // be deleted, abort rather than overwriting/leaking the previous ref.
    if (!clear_activity_locked(env)) {
        LOGE("Cannot replace MainActivity reference: previous global ref was not released");
        if (attached && g_javaVM) {
            g_javaVM->DetachCurrentThread();
        }
        return;
    }

    // Clear any pending exceptions before method lookup
    if (env->ExceptionCheck()) {
        LOGW("Clearing pending exception before method lookup");
        env->ExceptionClear();
    }

    // Create global reference to new activity
    if (activity) {
        g_mainActivity = env->NewGlobalRef(activity);
    } else {
        g_mainActivity = nullptr;
    }
    if (g_mainActivity) {
        LOGI("MainActivity reference set for audio");

        // Cache method IDs for the new activity only
        jclass activityClass = env->GetObjectClass(g_mainActivity);
        if (activityClass) {
            g_playBGMMethodId = env->GetMethodID(activityClass, "playBGM", "(Ljava/lang/String;)V");
            if (env->ExceptionCheck()) {
                LOGE("Exception during playBGM lookup");
                env->ExceptionDescribe();
                env->ExceptionClear();
            }

            g_stopBGMMethodId = env->GetMethodID(activityClass, "stopBGM", "()V");
            if (env->ExceptionCheck()) {
                LOGE("Exception during stopBGM lookup");
                env->ExceptionDescribe();
                env->ExceptionClear();
            }

            g_playSEMethodId = env->GetMethodID(activityClass, "playSE", "(Ljava/lang/String;)V");
            if (env->ExceptionCheck()) {
                LOGE("Exception during playSE lookup");
                env->ExceptionDescribe();
                env->ExceptionClear();
            }

            g_playBookClickMethodId = env->GetMethodID(activityClass, "playBookClick", "(I)V");
            if (env->ExceptionCheck()) {
                LOGE("Exception during playBookClick lookup");
                env->ExceptionDescribe();
                env->ExceptionClear();
            }

            if (!g_playBGMMethodId || !g_stopBGMMethodId || !g_playSEMethodId ||
                !g_playBookClickMethodId) {
                LOGE("Failed to cache audio method IDs: playBGM=%p, stopBGM=%p, playSE=%p, playBookClick=%p",
                     g_playBGMMethodId, g_stopBGMMethodId, g_playSEMethodId,
                     g_playBookClickMethodId);
            } else {
                LOGI("Audio method IDs cached successfully");
            }

            env->DeleteLocalRef(activityClass);
        } else {
            LOGE("Failed to get MainActivity class");
            if (env->ExceptionCheck()) {
                env->ExceptionDescribe();
                env->ExceptionClear();
            }
        }
    } else {
        LOGE("Failed to create global reference to MainActivity");
        if (env->ExceptionCheck()) {
            env->ExceptionDescribe();
            env->ExceptionClear();
        }
    }

    if (attached && g_javaVM) {
        g_javaVM->DetachCurrentThread();
    }
}

void jni_audio_clear_main_activity() {
    std::lock_guard<std::mutex> lock(g_activityMutex);
    JNIEnv* env = nullptr;
    bool attached = false;
    if (g_javaVM) {
        int status = g_javaVM->GetEnv((void**)&env, JNI_VERSION_1_6);
        if (status == JNI_EDETACHED) {
            if (g_javaVM->AttachCurrentThread(&env, nullptr) == JNI_OK && env) {
                attached = true;
            } else {
                env = nullptr;
            }
        } else if (status != JNI_OK) {
            env = nullptr;
        }
    }
    clear_activity_locked(env);
    if (attached && g_javaVM) {
        g_javaVM->DetachCurrentThread();
    }
}

void jni_audio_call_play_bgm(const char* path) {
    std::lock_guard<std::mutex> lock(g_activityMutex);
    if (!g_javaVM || !g_mainActivity || !g_playBGMMethodId) {
        LOGW("Audio JNI not ready: vm=%p, activity=%p, methodId=%p",
             g_javaVM, g_mainActivity, g_playBGMMethodId);
        return;
    }

    JNIEnv* env = nullptr;
    bool needsDetach = false;

    // Get JNIEnv (thread attach may be required)
    int attachStatus = g_javaVM->GetEnv((void**)&env, JNI_VERSION_1_6);
    if (attachStatus == JNI_EDETACHED) {
        g_javaVM->AttachCurrentThread(&env, nullptr);
        needsDetach = true;
    }

    if (!env) {
        LOGE("Failed to get JNI environment for playBGM");
        return;
    }

    // Create Java String
    jstring javaPath = env->NewStringUTF(path ? path : "");

    // Call playBGM(path)
    env->CallVoidMethod(g_mainActivity, g_playBGMMethodId, javaPath);

    // Exception check
    if (env->ExceptionCheck()) {
        LOGE("JNI exception in playBGM");
        env->ExceptionDescribe();
        env->ExceptionClear();
    }

    // Cleanup
    env->DeleteLocalRef(javaPath);

    if (needsDetach) {
        g_javaVM->DetachCurrentThread();
    }

    LOGD("playBGM called: %s", path ? path : "(null)");
}

void jni_audio_call_stop_bgm() {
    std::lock_guard<std::mutex> lock(g_activityMutex);
    if (!g_javaVM || !g_mainActivity || !g_stopBGMMethodId) {
        LOGW("Audio JNI not ready for stopBGM");
        return;
    }

    JNIEnv* env = nullptr;
    bool needsDetach = false;

    int attachStatus = g_javaVM->GetEnv((void**)&env, JNI_VERSION_1_6);
    if (attachStatus == JNI_EDETACHED) {
        g_javaVM->AttachCurrentThread(&env, nullptr);
        needsDetach = true;
    }

    if (!env) {
        LOGE("Failed to get JNI environment for stopBGM");
        return;
    }

    env->CallVoidMethod(g_mainActivity, g_stopBGMMethodId);

    if (env->ExceptionCheck()) {
        LOGE("JNI exception in stopBGM");
        env->ExceptionDescribe();
        env->ExceptionClear();
    }

    if (needsDetach) {
        g_javaVM->DetachCurrentThread();
    }

    LOGD("stopBGM called");
}

void jni_audio_call_play_se(const char* path) {
    std::lock_guard<std::mutex> lock(g_activityMutex);
    if (!g_javaVM || !g_mainActivity || !g_playSEMethodId) {
        LOGW("Audio JNI not ready for playSE");
        return;
    }

    JNIEnv* env = nullptr;
    bool needsDetach = false;

    int attachStatus = g_javaVM->GetEnv((void**)&env, JNI_VERSION_1_6);
    if (attachStatus == JNI_EDETACHED) {
        g_javaVM->AttachCurrentThread(&env, nullptr);
        needsDetach = true;
    }

    if (!env) {
        LOGE("Failed to get JNI environment for playSE");
        return;
    }

    jstring javaPath = env->NewStringUTF(path ? path : "");
    env->CallVoidMethod(g_mainActivity, g_playSEMethodId, javaPath);

    if (env->ExceptionCheck()) {
        LOGE("JNI exception in playSE");
        env->ExceptionDescribe();
        env->ExceptionClear();
    }

    env->DeleteLocalRef(javaPath);

    if (needsDetach) {
        g_javaVM->DetachCurrentThread();
    }

    LOGD("playSE called: %s", path ? path : "(null)");
}

bool jni_audio_call_play_book_click(int variant) {
    std::lock_guard<std::mutex> lock(g_activityMutex);
    if (!g_javaVM || !g_mainActivity || !g_playBookClickMethodId) {
        LOGW("Audio JNI not ready for playBookClick: variant=%d vm=%p activity=%p methodId=%p",
             variant, g_javaVM, g_mainActivity, g_playBookClickMethodId);
        return false;
    }

    JNIEnv* env = nullptr;
    bool needsDetach = false;

    int attachStatus = g_javaVM->GetEnv((void**)&env, JNI_VERSION_1_6);
    if (attachStatus == JNI_EDETACHED) {
        if (g_javaVM->AttachCurrentThread(&env, nullptr) != JNI_OK || !env) {
            LOGE("Failed to attach thread for playBookClick: variant=%d", variant);
            return false;
        }
        needsDetach = true;
    }

    if (!env) {
        LOGE("Failed to get JNI environment for playBookClick: variant=%d", variant);
        return false;
    }

    env->CallVoidMethod(g_mainActivity, g_playBookClickMethodId,
                        static_cast<jint>(variant));

    bool ok = true;
    if (env->ExceptionCheck()) {
        LOGE("JNI exception in playBookClick: variant=%d", variant);
        env->ExceptionDescribe();
        env->ExceptionClear();
        ok = false;
    }

    if (needsDetach) {
        g_javaVM->DetachCurrentThread();
    }

    LOGD("playBookClick called: variant=%d ok=%d", variant, ok ? 1 : 0);
    return ok;
}

}  // extern "C"

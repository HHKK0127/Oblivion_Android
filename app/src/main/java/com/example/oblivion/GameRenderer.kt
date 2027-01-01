package com.example.oblivion

import android.content.Context
import android.content.res.AssetManager
import android.graphics.SurfaceTexture
import android.media.MediaPlayer
import android.opengl.GLES11Ext
import android.opengl.GLES20
import android.opengl.GLSurfaceView
import android.os.Handler
import android.os.Looper
import android.util.Log
import android.view.Surface
import android.view.WindowManager
import kotlin.random.Random
import javax.microedition.khronos.egl.EGLConfig
import javax.microedition.khronos.opengles.GL10

class GameRenderer : GLSurfaceView.Renderer {

    private var nativeEngineHandle: Long = 0
    private var gameSurfaceView: GameSurfaceView? = null
    private var appContext: android.content.Context? = null
    private var frameCount = 0
    private var lastLogTime: Long = 0
    private var onExitRequested: (() -> Unit)? = null

    // Title screen video background
    private var titleVideoPlayer: MediaPlayer? = null
    // Position-log budget for the title video diagnostics (#30); 0 = not running.
    private var titleVideoPositionSamplesLeft = 0
    private var titleVideoSurfaceTexture: SurfaceTexture? = null
    private var titleVideoTextureId: Int = 0
    // Written by the frame-available callback (main looper), read from the GL thread.
    // The callback is informational only: onDrawFrame must not gate updateTexImage on it.
    @Volatile
    private var titleVideoCallbackCount: Int = 0
    private var titleVideoInitAttempted: Boolean = false
    // P17: true once the title screen has actually been shown. The renderer starts in the
    // launcher phase, where isTitleScreenActive() is already false, so the release below
    // must not fire before the title screen has been entered at least once.
    private var titleScreenSeenActive: Boolean = false
    // Diagnostics: frames pulled from the SurfaceTexture per second.
    private var titleVideoFrameCount: Int = 0
    private var titleVideoErrorCount: Int = 0

    // #313: timing of the GL thread callbacks that GLSurfaceView invokes while the
    // UI thread's surfaceChanged/onWindowResize waits for the first frame.
    @Volatile
    private var surfaceCycleStartNanos: Long = 0L
    @Volatile
    private var surfaceCycleLogPending: Boolean = false
    private val RESIZE_BUDGET_MS = 2000L

    companion object {
        private const val TAG = "GameRenderer"
        var dataPath: String = ""

        init {
            try {
                System.loadLibrary("native-lib")
                Log.i(TAG, "Native library loaded successfully")
            } catch (e: UnsatisfiedLinkError) {
                Log.e(TAG, "FATAL: Failed to load native library - ${e.message}", e)
                throw e
            }
        }

        @JvmStatic
        external fun nativeInitAudioBridge(assetManager: AssetManager, mainActivity: Any)

        @JvmStatic
        external fun nativeClearAudioActivity()

        @JvmStatic
        external fun nativeSetAudioCacheDir(path: String)

        @JvmStatic
        external fun nativeSetDataPath(path: String)

        @JvmStatic
        external fun nativeInitBinkVideo(surface: android.view.Surface, videoBasePath: String): Boolean

        @JvmStatic
        external fun nativePlayVideo(clipId: String, loop: Boolean): Boolean

        @JvmStatic
        external fun nativeStopVideo(): Boolean

        @JvmStatic
        external fun nativeShutdownBinkVideo()

        @JvmStatic
        external fun nativeSetTitleVideoTexture(textureId: Int)

        @JvmStatic
        external fun nativeSetTitleVideoLogoPhase(active: Boolean)

        @JvmStatic
        external fun nativeUpdateTitleVideoTexture()

        @JvmStatic
        external fun nativeTitleScreenActive(): Boolean
    }

    constructor()

    constructor(surfaceView: GameSurfaceView) {
        this.gameSurfaceView = surfaceView
        Log.i(TAG, "GameRenderer created with GameSurfaceView reference")
    }

    fun setContext(context: android.content.Context) {
        this.appContext = context.applicationContext
        Log.i(TAG, "Application context set")
    }

    fun setOnExitRequestedListener(listener: () -> Unit) {
        onExitRequested = listener
    }

    override fun onSurfaceCreated(gl: GL10, config: EGLConfig) {
        val surfaceCreatedStartNanos = System.nanoTime()
        surfaceCycleStartNanos = surfaceCreatedStartNanos
        android.util.Log.wtf(TAG, "===== onSurfaceCreated CALLED - THIS SHOULD APPEAR IN LOGS =====")
        Log.i(TAG, "=== onSurfaceCreated called ===")

        try {
            val vendor = gl.glGetString(GL10.GL_VENDOR)
            val rendererName = gl.glGetString(GL10.GL_RENDERER)
            val version = gl.glGetString(GL10.GL_VERSION)

            Log.i(TAG, "OpenGL Info - Vendor: $vendor")
            Log.i(TAG, "OpenGL Info - Renderer: $rendererName")
            Log.i(TAG, "OpenGL Info - Version: $version")
        } catch (e: Exception) {
            Log.e(TAG, "Error getting GL info: ${e.message}", e)
        }

        try {
            // Register the data path before engine creation so the native side
            // loads BSA archives and ESM data before building the world.
            if (dataPath.isNotEmpty()) {
                nativeSetDataPath(dataPath)
                Log.i(TAG, "BSA data path registered on native (pre-init): $dataPath")
            }

            Log.i(TAG, "Calling nativeInitEngine()")
            nativeEngineHandle = nativeInitEngine()
            Log.i(TAG, "nativeInitEngine returned: handle=$nativeEngineHandle")

            if (nativeEngineHandle == 0L) {
                            Log.e(TAG, "CRITICAL ERROR: nativeInitEngine returned 0 (native initialization failed)")
                        } else {
                            Log.i(TAG, "SUCCESS: Native engine initialized with valid handle")
                        }

            gameSurfaceView?.let {
                it.setRenderThreadInitialized(true)
                Log.i(TAG, "Signaled GameSurfaceView that render thread is initialized")
            }
        } catch (e: UnsatisfiedLinkError) {
            Log.e(TAG, "FATAL JNI ERROR: Native library issue - ${e.message}", e)
        } catch (e: Exception) {
            Log.e(TAG, "Exception in onSurfaceCreated: ${e.message}", e)
        }
        val elapsedMs = (System.nanoTime() - surfaceCreatedStartNanos) / 1_000_000L
        Log.i(TAG, "onSurfaceCreated returned in ${elapsedMs} ms (target < ${RESIZE_BUDGET_MS} ms)")
        surfaceCycleLogPending = true
    }

    override fun onSurfaceChanged(gl: GL10, width: Int, height: Int) {
        val surfaceChangedStartNanos = System.nanoTime()
        if (!surfaceCycleLogPending) {
            // A resize without a preceding onSurfaceCreated (same EGL context):
            // start the resize-cycle measurement here.
            surfaceCycleStartNanos = surfaceChangedStartNanos
        }
        Log.i(TAG, "=== onSurfaceChanged: ${width}x${height} ===")

        try {
            gl.glViewport(0, 0, width, height)
            Log.d(TAG, "Viewport set")

            // Notify GameSurfaceView of GL viewport size for touch coordinate scaling
            gameSurfaceView?.setGLViewportSize(width, height)

            if (nativeEngineHandle != 0L) {
                Log.d(TAG, "Calling nativeSetViewport")
                nativeSetViewport(nativeEngineHandle, width, height)
                Log.d(TAG, "nativeSetViewport completed")

                // Send view (physical) size for touch coordinate conversion
                val viewW = gameSurfaceView?.width ?: width
                val viewH = gameSurfaceView?.height ?: height
                nativeSetViewSize(nativeEngineHandle, viewW.toFloat(), viewH.toFloat())
                Log.d(TAG, "View size set: ${viewW}x${viewH}")

                pushDisplayModes()
            } else {
                Log.w(TAG, "onSurfaceChanged: nativeEngineHandle is 0")
            }

            // Initialize BinkVideoPlayer for intro video playback
            // Uses the GL surface for video frame rendering
            initBinkVideo()

            // Initialize title screen video background (Map loop)
            // Note: gameSurfaceView may be null when using XML GLSurfaceView,
            // so we use appContext set via setContext()
            val context = appContext
            Log.i(TAG, "Title video check: appContext=${context != null}, titleVideoInitAttempted=$titleVideoInitAttempted")
            if (context != null && !titleVideoInitAttempted) {
                titleVideoInitAttempted = true
                initTitleVideo(context)
            } else {
                Log.w(TAG, "Title video skipped: context=${context != null}, attempted=$titleVideoInitAttempted")
            }

        } catch (e: Exception) {
            Log.e(TAG, "Exception in onSurfaceChanged: ${e.message}", e)
        }
        // #313: this callback runs back-to-back with onSurfaceCreated and the
        // first onDrawFrame while the UI thread's surfaceChanged waits for the
        // GL thread to finish a frame. Keep the measured callback under 2 s.
        val elapsedMs = (System.nanoTime() - surfaceChangedStartNanos) / 1_000_000L
        val budget = if (elapsedMs < RESIZE_BUDGET_MS) "OK" else "OVER"
        Log.i(TAG, "onSurfaceChanged ${width}x${height} returned in ${elapsedMs} ms " +
            "(target < ${RESIZE_BUDGET_MS} ms, budget=${budget})")
        surfaceCycleLogPending = true
    }

    // RE section 36: the original enumerates the adapter's display modes at
    // runtime (Direct3D9 GetAdapterModeCount / EnumAdapterModes) and discards
    // anything below 640x480. Android exposes the same data through
    // Display.getSupportedModes(); the native side applies the filter, the
    // de-duplication and the ascending ordering.
    private fun pushDisplayModes() {
        if (nativeEngineHandle == 0L) return

        val display = gameSurfaceView?.display ?: run {
            val ctx = appContext ?: return
            @Suppress("DEPRECATION")
            (ctx.getSystemService(Context.WINDOW_SERVICE) as? WindowManager)?.defaultDisplay
        } ?: return

        val modes = try {
            display.supportedModes
        } catch (e: Exception) {
            Log.w(TAG, "pushDisplayModes: ${e.message}")
            null
        } ?: return

        val widths = IntArray(modes.size)
        val heights = IntArray(modes.size)
        for (i in modes.indices) {
            widths[i] = modes[i].physicalWidth
            heights[i] = modes[i].physicalHeight
        }
        nativeSetDisplayModes(nativeEngineHandle, widths, heights)
        Log.i(TAG, "Pushed ${modes.size} display mode(s)")
    }

    private var binkVideoInitialized = false
    private var binkVideoInitFailed = false

    // How long the minimized IV logo frame is held before the looping background starts.
    private val IV_LOGO_HOLD_MS = 1200L

    // Title screen video background
    private fun initTitleVideo(context: android.content.Context) {
        Log.i(TAG, "initTitleVideo called")
        try {
                val extDir = context.getExternalFilesDir(null)
                Log.d(TAG, "External files dir: ${extDir?.absolutePath}")

                // Title flow: Oblivion IV logo (played once), then a looping background
                // (map_loop.mp4 by default; 1% chance of credits_menu.mp4 easter egg).
                val backgroundName = if (Random.nextInt(100) == 0) "credits_menu.mp4" else "map_loop.mp4"
                Log.i(TAG, "Title background selected: $backgroundName (1% credits_menu easter egg)")
                val ivLogoFile = findTitleVideoFile(extDir, "oblivion_iv_logo.mp4")
                val backgroundFile = findTitleVideoFile(extDir, backgroundName)
                if (backgroundFile == null) {
                    Log.w(TAG, "$backgroundName not found at either oblivion_assets/videos/ or videos/ in ${extDir?.absolutePath}")
                    return
                }

                // Create OES texture
                val textures = IntArray(1)
                GLES20.glGenTextures(1, textures, 0)
                titleVideoTextureId = textures[0]
                GLES20.glBindTexture(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, titleVideoTextureId)
                GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_MIN_FILTER, GLES20.GL_LINEAR)
                GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_MAG_FILTER, GLES20.GL_LINEAR)
                GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_WRAP_S, GLES20.GL_CLAMP_TO_EDGE)
                GLES20.glTexParameteri(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, GLES20.GL_TEXTURE_WRAP_T, GLES20.GL_CLAMP_TO_EDGE)
                GLES20.glBindTexture(GLES11Ext.GL_TEXTURE_EXTERNAL_OES, 0)

                // Create SurfaceTexture from OES texture
                titleVideoSurfaceTexture = SurfaceTexture(titleVideoTextureId)
                // The GL thread has no Looper, so the listener must be given a Handler explicitly.
                // Without one this call throws (and the catch below tore the whole video down,
                // leaving the title on its static background).
                titleVideoSurfaceTexture!!.setOnFrameAvailableListener(
                    { titleVideoCallbackCount++ },
                    Handler(Looper.getMainLooper()))

                // Create MediaPlayer. Play the IV logo once (if present), then switch to
                // the looping background on completion. Without the IV logo, play the
                // background directly.
                titleVideoPlayer = MediaPlayer().apply {
                    // Attach before setSurface/setDataSource: a listener added after
                    // prepare() misses errors raised during preparation (#30).
                    attachTitleVideoDiagnostics(this)
                    setSurface(Surface(titleVideoSurfaceTexture))
                    val firstFile = ivLogoFile ?: backgroundFile
                    setDataSource(firstFile.absolutePath)
                    isLooping = ivLogoFile == null
                    if (ivLogoFile != null) {
                        setOnCompletionListener {
                            Log.i(TAG, "Title IV logo completed, holding minimized frame for ${IV_LOGO_HOLD_MS}ms")
                            // The clip shrinks its lockup right up to the last frame, so the
                            // final frame is the minimized logo. Hold it on screen for a beat
                            // before the looping background takes over, then hand the logo
                            // back to the native renderer at the same lockup position.
                            Handler(Looper.getMainLooper()).postDelayed({
                                Log.i(TAG, "Title IV logo hold done, switching to background: $backgroundName")
                                switchToBackgroundVideo(titleVideoPlayer, backgroundFile)
                                nativeSetTitleVideoLogoPhase(false)
                            }, IV_LOGO_HOLD_MS)
                        }
                    }
                    setVolume(0f, 0f) // Muted - game has its own music
                    prepare()
                    start()
                }
                startTitleVideoPositionLogs()

                // While the IV logo clip plays, its own animated lockup is on screen, so the
                // native logo must stay hidden or the two would overlap.
                if (ivLogoFile != null) {
                    nativeSetTitleVideoLogoPhase(true)
                }

                val startedFile = if (ivLogoFile != null) "oblivion_iv_logo.mp4 -> $backgroundName" else backgroundName
                Log.i(TAG, "Title video initialized: textureId=$titleVideoTextureId, file=$startedFile")

                // Notify native of texture ID
                nativeSetTitleVideoTexture(titleVideoTextureId)

            } catch (e: Exception) {
                Log.e(TAG, "Failed to init title video: ${e.message}", e)
                Handler(Looper.getMainLooper()).removeCallbacks(titleVideoPositionLogger)
                titleVideoPositionSamplesLeft = 0
                titleVideoPlayer?.apply {
                    setOnErrorListener(null)
                    setOnInfoListener(null)
                    setOnCompletionListener(null)
                }
                titleVideoPlayer?.release()
                titleVideoPlayer = null
                titleVideoSurfaceTexture?.release()
                titleVideoSurfaceTexture = null
            }
        }

        // Diagnostics for the title video (#30). The player used to have only a
        // completion listener, so a decode/prepare failure silently left the static
        // background with nothing in logcat. The error codes mean different things
        // (UNSUPPORTED = codec/format, IO = file/source), so log both numbers.
        private fun attachTitleVideoDiagnostics(player: MediaPlayer) {
            player.setOnErrorListener { _, what, extra ->
                Log.e(TAG, "Title video error: what=$what extra=$extra " +
                    "(UNKNOWN=1 SERVER_DIED=100 UNSUPPORTED=-1010 IO=-1004 " +
                    "MALFORMED=-1007 TIMED_OUT=-110)")
                true // handled: keep the native static background, no default dialog
            }
            player.setOnInfoListener { _, what, extra ->
                Log.i(TAG, "Title video info: what=$what extra=$extra " +
                    "(VIDEO_RENDERING_START=3)")
                false
            }
        }

        // Proof that frames advance (a still fallback would repeat one position).
        // Three samples, one second apart, once per start; not a continuous log.
        private val titleVideoPositionLogger = object : Runnable {
            override fun run() {
                val player = titleVideoPlayer ?: return
                try {
                    Log.i(TAG, "Title video position: ${player.currentPosition}ms / " +
                        "${player.duration}ms (playing=${player.isPlaying})")
                } catch (e: IllegalStateException) {
                    Log.w(TAG, "Title video position unavailable: ${e.message}")
                }
                titleVideoPositionSamplesLeft--
                if (titleVideoPositionSamplesLeft > 0) {
                    Handler(Looper.getMainLooper()).postDelayed(this, 1000L)
                }
            }
        }

        private fun startTitleVideoPositionLogs() {
            Handler(Looper.getMainLooper()).removeCallbacks(titleVideoPositionLogger)
            titleVideoPositionSamplesLeft = 3
            Handler(Looper.getMainLooper()).postDelayed(titleVideoPositionLogger, 0L)
        }

        // Helper: locate a title video under oblivion_assets/videos/ or videos/.
        private fun findTitleVideoFile(extDir: java.io.File?, name: String): java.io.File? {
            if (extDir == null) return null
            // Primary path: oblivion_assets/videos/ (where AssetExtractor puts it)
            val primary = java.io.File(extDir, "oblivion_assets/videos/$name")
            if (primary.exists()) return primary
            // Fallback: direct videos/ path
            val fallback = java.io.File(extDir, "videos/$name")
            if (fallback.exists()) return fallback
            return null
        }

        // Switch the title MediaPlayer to the looping background video.
        // Runs on the main thread (MediaPlayer completion callback).
        private fun switchToBackgroundVideo(player: MediaPlayer?, backgroundFile: java.io.File?) {
            if (player == null || backgroundFile == null) return
            try {
                player.reset()
                // reset() drops the prepared state; re-attach before setDataSource so a
                // failure in this second prepare is reported as well.
                attachTitleVideoDiagnostics(player)
                player.setDataSource(backgroundFile.absolutePath)
                player.isLooping = true
                player.setOnCompletionListener(null)
                player.setVolume(0f, 0f) // Muted - game has its own music
                player.prepare()
                player.start()
                Log.i(TAG, "Title background playing: ${backgroundFile.absolutePath}")
                startTitleVideoPositionLogs()
            } catch (e: Exception) {
                Log.e(TAG, "Failed to switch title background: ${e.message}", e)
            }
        }

    private fun releaseTitleVideo() {
        try {
            Handler(Looper.getMainLooper()).removeCallbacks(titleVideoPositionLogger)
            titleVideoPositionSamplesLeft = 0
            // Detach before release: a listener left attached can be invoked after
            // release() and crash.
            titleVideoPlayer?.apply {
                setOnErrorListener(null)
                setOnInfoListener(null)
                setOnCompletionListener(null)
            }
            titleVideoPlayer?.stop()
            titleVideoPlayer?.release()
            titleVideoPlayer = null
            titleVideoSurfaceTexture?.release()
            titleVideoSurfaceTexture = null
            if (titleVideoTextureId != 0) {
                val textures = intArrayOf(titleVideoTextureId)
                GLES20.glDeleteTextures(1, textures, 0)
                titleVideoTextureId = 0
            }
        } catch (e: Exception) {
            Log.e(TAG, "Error releasing title video: ${e.message}")
        }
    }

    private fun initBinkVideo() {
        if (binkVideoInitialized || binkVideoInitFailed) return

        try {
            // In GLSurfaceView's renderer thread, we need to get the Surface differently.
            // The holder.surface might be null during GL rendering. Use the view's holder directly.
            val view = gameSurfaceView
            if (view == null) {
                // gameSurfaceView is null when using default constructor (GLSurfaceView from XML)
                // BinkVideoPlayer requires a Surface, so we cannot initialize it in this case.
                // The intro video was already played by IntroVideoActivity, so this is OK.
                Log.d(TAG, "initBinkVideo: gameSurfaceView is null (using XML GLSurfaceView), skipping BinkVideo init")
                binkVideoInitFailed = true
                return
            }

            // Try to get surface from the view's holder
            var surface: android.view.Surface? = null
            try {
                surface = view.holder.surface
            } catch (e: Exception) {
                Log.w(TAG, "initBinkVideo: exception getting surface: ${e.message}")
            }

            if (surface == null) {
                // On GLSurfaceView, the surface is managed by EGL. 
                // We need to get it from the EGL context instead.
                // For now, mark as failed since BinkVideoPlayer won't work without a valid surface.
                Log.w(TAG, "initBinkVideo: surface not available (GLSurfaceView EGL managed)")
                binkVideoInitFailed = true
                return
            }

            // Resolve video base path: external storage oblivion_assets/videos
            val videoBasePath = view.context?.let { ctx ->
                val extDir = ctx.getExternalFilesDir(null)
                if (extDir != null) {
                    val videoDir = java.io.File(extDir, "oblivion_assets/videos")
                    if (videoDir.exists()) {
                        videoDir.absolutePath
                    } else {
                        // Fallback: try filesDir/data
                        val dataVideoDir = java.io.File(ctx.filesDir, "data/videos")
                        if (dataVideoDir.exists()) dataVideoDir.absolutePath else ""
                    }
                } else ""
            } ?: ""

            Log.i(TAG, "Initializing BinkVideoPlayer with videoBasePath: $videoBasePath")
            val result = nativeInitBinkVideo(surface, videoBasePath)
            if (result) {
                Log.i(TAG, "BinkVideoPlayer initialized successfully")
                binkVideoInitialized = true
            } else {
                Log.w(TAG, "BinkVideoPlayer initialization failed (will use fallback intro)")
                binkVideoInitFailed = true
            }
        } catch (e: Exception) {
            Log.w(TAG, "initBinkVideo exception (will use fallback intro): ${e.message}")
            binkVideoInitFailed = true
        }
    }

    override fun onDrawFrame(gl: GL10) {
        try {
            if (nativeEngineHandle != 0L) {
                // Check for exit request before rendering
                if (nativeIsExitRequested()) {
                    Log.i(TAG, "Exit requested by native engine")
                    onExitRequested?.invoke()
                    return
                }

                // Pull the newest video frame every frame while the title video is alive.
                // Gating this on the frame-available callback froze the video: once the
                // callback stopped firing (measured: image stuck at ~7 s of a 25 s clip with
                // updateTexImage called 0 times in 5 s) the BufferQueue filled up, MediaPlayer
                // blocked in dequeueBuffer and the picture never advanced again. The callback
                // is only used as a hint now; it must not gate the update.
                //
                // P17: the video must also stop once the player leaves the title screen.
                // Nothing called releaseTitleVideo(), so MediaPlayer kept decoding and the
                // OES texture kept being uploaded for the whole session.
                val titleSurfaceTexture = titleVideoSurfaceTexture
                if (titleSurfaceTexture != null) {
                    val titleActive = nativeTitleScreenActive()
                    if (titleActive) {
                        titleScreenSeenActive = true
                    }
                    if (titleScreenSeenActive && !titleActive) {
                        Log.i(TAG, "Title screen left - releasing title video")
                        releaseTitleVideo()
                        nativeSetTitleVideoTexture(0)
                    } else {
                        try {
                            titleSurfaceTexture.updateTexImage()
                            nativeUpdateTitleVideoTexture()
                            titleVideoFrameCount++
                        } catch (e: Exception) {
                            if (titleVideoErrorCount++ < 3) {
                                Log.w(TAG, "Error updating title video texture: ${e.message}")
                            }
                        }
                    }
                }

                nativeRenderFrame(nativeEngineHandle)
                if (surfaceCycleLogPending) {
                    surfaceCycleLogPending = false
                    val frameMs = (System.nanoTime() - surfaceCycleStartNanos) / 1_000_000L
                    val budget = if (frameMs < RESIZE_BUDGET_MS) "OK" else "OVER"
                    Log.i(TAG, "first draw frame after surface change returned in ${frameMs} ms " +
                        "(target < ${RESIZE_BUDGET_MS} ms, budget=${budget})")
                    surfaceCycleStartNanos = 0L
                }
                frameCount++

                // Retry BinkVideoPlayer init if it failed in onSurfaceChanged (with rate limiting)
                if (!binkVideoInitialized && !binkVideoInitFailed) {
                    initBinkVideo()
                }

                val currentTime = System.currentTimeMillis()
                if (currentTime - lastLogTime >= 1000) {
                    titleVideoFrameCount = 0
                    titleVideoCallbackCount = 0
                    frameCount = 0
                    lastLogTime = currentTime
                }
            } else {
                if (frameCount == 0) {
                    Log.e(TAG, "CRITICAL: onDrawFrame called but nativeEngineHandle is 0 - native initialization never completed")
                }
                frameCount++
                if (frameCount > 10) {
                    frameCount = 0
                }
            }
        } catch (e: Exception) {
            Log.e(TAG, "Exception in onDrawFrame: ${e.message}", e)
        }
    }

    fun onTouchEvent(pointerId: Int, x: Float, y: Float, action: Int) {
        if (nativeEngineHandle != 0L) {
            nativeOnTouchEvent(nativeEngineHandle, pointerId, x, y, action)
        }
    }

    fun onScrollWheel(delta: Float) {
        if (nativeEngineHandle != 0L) {
            nativeOnScrollWheel(nativeEngineHandle, delta)
        }
    }

    private external fun nativeInitEngine(): Long
    private external fun nativeSetViewport(handle: Long, width: Int, height: Int)
    private external fun nativeSetViewSize(handle: Long, width: Float, height: Float)
    private external fun nativeSetDisplayModes(handle: Long, widths: IntArray, heights: IntArray)
    private external fun nativeRenderFrame(handle: Long)
    private external fun nativeOnTouchEvent(handle: Long, pointerId: Int, x: Float, y: Float, action: Int)
    private external fun nativeOnScrollWheel(handle: Long, delta: Float)

    // Phase 30 Step 13: Integration test
    external fun nativeRunPhase30Test(assetPath: String): String

    // Phase 45: Unit tests
    external fun nativeRunPhase45Test(): String

    // Phase 48: Integration tests and stress tests
    external fun nativeRunPhase48Tests(): String
    external fun nativeRunPhase48StressTests(): String

    // Phase 38: Script VM unit tests
    external fun nativeRunScriptVmTests(): String

    // Phase 69: container persistence (save/load round trip)
    external fun nativeRunPhase69PersistenceTests(): String

    // Phase 70: plugins.txt grammar and load order
    external fun nativeRunPluginListTests(): String

    // Phase 70: FormID index remapping (plugin index space to load order)
    external fun nativeRunFormIDIndexTests(): String

    /**
     * Runs every native test suite and returns a combined summary.
     *
     * Trigger with:
     *   adb shell am start -n com.example.oblivion/.MainActivity --ez run_native_tests true
     */
    fun runAllNativeTests(assetPath: String): String {
        val sb = StringBuilder()
        val suites: List<Pair<String, () -> String>> = listOf(
            "Phase 30 Integration" to { nativeRunPhase30Test(assetPath) },
            "Phase 45 Unit" to { nativeRunPhase45Test() },
            "Phase 48 Integration" to { nativeRunPhase48Tests() },
            "Phase 48 Stress" to { nativeRunPhase48StressTests() },
            "Phase 38 Script VM" to { nativeRunScriptVmTests() },
            "Phase 69 Persistence" to { nativeRunPhase69PersistenceTests() },
            "Plugin List" to { nativeRunPluginListTests() },
            "FormID Index" to { nativeRunFormIDIndexTests() }
        )
        for ((name, run) in suites) {
            try {
                sb.append(run())
            } catch (t: Throwable) {
                sb.append("=== ").append(name).append(" ===\n[FAIL] threw ").append(t).append("\n\n")
            }
        }
        return sb.toString()
    }

    // Debug System Toggles
    external fun nativeToggleDebugConsole()
    external fun nativeToggleNpcDebug()
    external fun nativeToggleWorldDebug()
    external fun nativeTogglePerfGraph()
    external fun nativeToggleAllDebug()
    external fun nativeToggleDebugMenu()
    external fun nativeIsDebugMenuVisible(): Boolean
    external fun nativeDebugMenuSelectTab(tabIndex: Int)
    external fun nativeToggle3DViewer()
    external fun nativeStartGame()
        external fun nativeOnBackKey(): Boolean
        external fun nativeOnKeyPress(key: Int)
        external fun nativeExecuteConsoleCommand(command: String)

    // Debug console soft-keyboard bridge (see ConsoleInputBridge)
    external fun nativeOnConsoleKeyPress(key: Int): Boolean
    external fun nativeIsGameConsoleVisible(): Boolean

    /** True while the character-creation NAME tab owns the soft keyboard. */
    external fun nativeIsCharacterNameInputActive(): Boolean

    /**
     * Pushes the name field as it is typed (RE task #123: realtime write) and
     * returns the name the field actually accepted. The Panel drops a keystroke
     * that would overflow race_name, so the caller mirrors the returned string
     * back into the shared sink.
     */
    external fun nativeOnCharacterNameChanged(name: String): String

    // Exit request check
    external fun nativeIsExitRequested(): Boolean

    // Dialogue system (JPWiki localized DIAL/INFO trees)
    external fun nativeStartDialogue(): Boolean
    external fun nativeCloseDialogue()
    external fun nativeIsDialogueOpen(): Boolean
    external fun nativeOpenBook(bookFormID: Int): Boolean
    external fun nativeCloseBook()
    external fun nativeIsBookOpen(): Boolean
}

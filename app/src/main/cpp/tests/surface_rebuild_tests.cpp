// #313 surfaced-change staged rebuild tests. See surface_rebuild_tests.h.

#include "surface_rebuild_tests.h"

#include "../engine/gl_safe_delete.h"
#include "../engine/surface_rebuild_scheduler.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>

using engine::SurfaceRebuildScheduler;

void SurfaceRebuildTests::record(const std::string& name, bool passed,
                                 const std::string& msg) {
    results.push_back({name, passed, msg});
}

int SurfaceRebuildTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int SurfaceRebuildTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string SurfaceRebuildTests::getSummary() const {
    return "Surface Rebuild Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool SurfaceRebuildTests::runAllTests() {
    results.clear();

    // --- 1. Idle and zero-work cycles are already ready ------------------------
    {
        SurfaceRebuildScheduler s;
        record("idle: not rebuilding, fully ready",
               s.state() == SurfaceRebuildScheduler::State::Idle &&
               !s.isRebuilding() && s.fullyReady() &&
               s.shadersReady() && s.texturesReady() && s.terrainReady());
        record("idle: budgets are zero and step is a no-op",
               s.shaderBudget() == 0 && s.textureBudget() == 0 &&
               s.terrainBudget() == 0 && !s.beginFrame());

        s.begin(0, 0, 0);
        record("zero pending: complete immediately",
               s.state() == SurfaceRebuildScheduler::State::Complete &&
               s.fullyReady() && !s.isRebuilding() && !s.beginFrame());
    }

    // --- 2. Per-frame caps drive the state machine -----------------------------
    {
        SurfaceRebuildScheduler s({1, 4, 1});
        s.begin(3, 9, 2);
        record("begin: rebuilding, nothing ready yet",
               s.isRebuilding() && !s.shadersReady() && !s.texturesReady() &&
               !s.terrainReady() &&
               s.pendingShaders() == 3 && s.pendingTextures() == 9 &&
               s.pendingTerrainCells() == 2);

        bool frameCapsOk = true;
        const int expectShaders[] = {1, 1, 1, 0};
        const int expectTextures[] = {4, 4, 1, 0};
        const int expectTerrain[] = {1, 1, 0, 0};
        bool readyProgressionOk = true;
        int expectedFrames = 0;
        for (int f = 0; f < 4; ++f) {
            const bool active = s.beginFrame();
            if (f < 3 && !active) frameCapsOk = false;
            if (f == 3 && active) frameCapsOk = false;

            const int sh = s.shaderBudget();
            const int tx = s.textureBudget();
            const int tr = s.terrainBudget();
            if (sh != expectShaders[f] || tx != expectTextures[f] ||
                tr != expectTerrain[f]) {
                frameCapsOk = false;
            }
            if (sh > 1 || tx > 4 || tr > 1) frameCapsOk = false;

            if (sh > 0) s.consumeShader(sh);
            if (tx > 0) s.consumeTexture(tx);
            if (tr > 0) s.consumeTerrainCell(tr);

            if (f == 0) {
                readyProgressionOk = readyProgressionOk && !s.shadersReady() &&
                                     !s.texturesReady() && !s.terrainReady() &&
                                     s.pendingShaders() == 2 &&
                                     s.pendingTextures() == 5 &&
                                     s.pendingTerrainCells() == 1;
                expectedFrames = s.framesElapsed();
            } else if (f == 1) {
                readyProgressionOk = readyProgressionOk && !s.shadersReady() &&
                                     !s.texturesReady() && s.terrainReady() &&
                                     s.pendingShaders() == 1 &&
                                     s.pendingTextures() == 1 &&
                                     s.pendingTerrainCells() == 0;
            } else if (f == 2) {
                readyProgressionOk = readyProgressionOk && s.shadersReady() &&
                                     s.texturesReady() && s.terrainReady() &&
                                     s.fullyReady() && !s.isRebuilding() &&
                                     s.state() ==
                                         SurfaceRebuildScheduler::State::Complete;
            }
        }
        record("caps: 1 shader / 4 textures / 1 terrain cell per frame", frameCapsOk);
        record("readiness: each category flips only when its queue drains",
               readyProgressionOk);
        record("totals: consumed exactly the queued work across frames",
               s.totalShadersConsumed() == 3 &&
               s.totalTexturesConsumed() == 9 &&
               s.totalTerrainCellsConsumed() == 2 &&
               s.framesElapsed() == 3 && expectedFrames == 1);
    }

    // --- 3. Categories complete independently ---------------------------------
    {
        SurfaceRebuildScheduler s({1, 4, 1});
        s.begin(1, 5, 3);
        s.beginFrame();
        s.consumeShader();
        s.consumeTexture(4);
        s.consumeTerrainCell();
        record("independent: shaders done, textures/terrain still pending",
               s.shadersReady() && !s.texturesReady() && !s.terrainReady() &&
               s.isRebuilding());
        s.beginFrame();
        s.consumeTexture(1);
        s.consumeTerrainCell();
        record("independent: textures done, terrain still pending",
               s.texturesReady() && !s.terrainReady() && s.isRebuilding());
        s.beginFrame();
        s.consumeTerrainCell();
        record("independent: last terrain cell completes the cycle",
               s.fullyReady() && !s.isRebuilding() &&
               s.state() == SurfaceRebuildScheduler::State::Complete);
    }

    // --- 4. On-demand budget queries outside and inside a rebuild --------------
    {
        SurfaceRebuildScheduler s({1, 2, 1});
        record("on-demand: unlimited outside a rebuild",
               s.canConsumeTextureNow() && s.canConsumeTerrainCellNow());
        s.begin(1, 4, 2);
        s.beginFrame();
        record("on-demand: capped while rebuilding",
               s.canConsumeTextureNow() && s.canConsumeTerrainCellNow());
        s.consumeTexture();
        s.consumeTexture();
        s.consumeTerrainCell();
        record("on-demand: budget exhausted at the per-frame cap",
               !s.canConsumeTextureNow() && !s.canConsumeTerrainCellNow());
        s.beginFrame();
        record("on-demand: next frame resets the caps",
               s.canConsumeTextureNow() && s.canConsumeTerrainCellNow());
    }

    // --- 4b. Deferred UI layout category (same-context resize has real work) --
    {
        SurfaceRebuildScheduler s({1, 4, 1, 1});
        s.begin(0, 0, 0, 2);
        record("layout: pending counts make cycle rebuilding even with 0 shaders",
               s.isRebuilding() && s.shadersReady() &&
               s.texturesReady() && s.terrainReady() &&
               !s.layoutReady() && s.pendingLayoutUpdates() == 2);
        s.beginFrame();
        record("layout: budget capped at 1 per frame",
               s.shaderBudget() == 0 && s.textureBudget() == 0 &&
               s.terrainBudget() == 0 && s.layoutUpdateBudget() == 1);
        s.consumeLayoutUpdate();
        record("layout: one pending layout remains, cycle not complete",
               s.pendingLayoutUpdates() == 1 && s.isRebuilding());
        s.beginFrame();
        s.consumeLayoutUpdate();
        record("layout: second frame completes cycle",
               s.layoutReady() && s.fullyReady() &&
               s.totalLayoutUpdatesConsumed() == 2 &&
               s.state() == SurfaceRebuildScheduler::State::Complete);
    }

    // --- 5. Negative control 1: deferral disabled stretches the sync work -----
    {
        constexpr int kShaders = 12;
        constexpr int kTextures = 16;
        constexpr int kTerrainCells = 5;
        constexpr int kTotalItems = kShaders + kTextures + kTerrainCells;
        const auto itemCost = std::chrono::milliseconds(1);
        // Same-process relative check: absolute wall-clock budgets drift with
        // runner load, so compare the synchronous drain median against the
        // deferred per-frame median. The absolute cap is only a runaway guard.
        constexpr double kMinSyncToDeferredMedianRatio = 1.5;
        constexpr double kDeferredMaxFrameGuardMs = 50.0;
        constexpr int kSyncTrials = 5;

        auto median = [](std::vector<double> values) {
            std::sort(values.begin(), values.end());
            const size_t n = values.size();
            if (n == 0) return 0.0;
            return n % 2 == 1 ? values[n / 2]
                              : 0.5 * (values[n / 2 - 1] + values[n / 2]);
        };
        auto ratioPasses = [kMinSyncToDeferredMedianRatio](
                               double syncMedianMs,
                               double deferredMedianMs) {
            if (deferredMedianMs <= 0.0) return false;
            return syncMedianMs / deferredMedianMs >=
                   kMinSyncToDeferredMedianRatio;
        };

        // Deferred path: caps spread the work across frames.
        SurfaceRebuildScheduler deferred({1, 4, 1});
        deferred.begin(kShaders, kTextures, kTerrainCells);
        std::vector<double> deferredFrameMs;
        long long deferredMaxFrameNs = 0;
        int deferredFrames = 0;
        while (deferred.isRebuilding()) {
            const auto frameStart = std::chrono::steady_clock::now();
            if (!deferred.beginFrame()) break;
            const int sh = deferred.shaderBudget();
            const int tx = deferred.textureBudget();
            const int tr = deferred.terrainBudget();
            for (int i = 0; i < sh; ++i) {
                std::this_thread::sleep_for(itemCost);
                deferred.consumeShader();
            }
            for (int i = 0; i < tx; ++i) {
                std::this_thread::sleep_for(itemCost);
                deferred.consumeTexture();
            }
            for (int i = 0; i < tr; ++i) {
                std::this_thread::sleep_for(itemCost);
                deferred.consumeTerrainCell();
            }
            const auto frameNs = std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::steady_clock::now() - frameStart).count();
            if (frameNs > deferredMaxFrameNs) deferredMaxFrameNs = frameNs;
            deferredFrameMs.push_back(static_cast<double>(frameNs) / 1000000.0);
            ++deferredFrames;
        }
        const double deferredMaxFrameMs =
            static_cast<double>(deferredMaxFrameNs) / 1000000.0;
        const double deferredMedianMs = median(deferredFrameMs);
        const int deferredConsumed = deferred.totalShadersConsumed() +
                                     deferred.totalTexturesConsumed() +
                                     deferred.totalTerrainCellsConsumed();

        // Negative control: deferral off drains everything synchronously in one
        // callback step, so the measured synchronous duration grows. Repeat the
        // trial and use the median so a single scheduler wakeup spike cannot
        // flip the verdict.
        std::vector<double> syncTrialMs;
        bool syncDrainOk = true;
        for (int trial = 0; trial < kSyncTrials; ++trial) {
            SurfaceRebuildScheduler synchronous({1, 4, 1});
            synchronous.setDeferralEnabled(false);
            const auto syncStart = std::chrono::steady_clock::now();
            synchronous.begin(kShaders, kTextures, kTerrainCells);
            const int drained = synchronous.totalShadersConsumed() +
                                synchronous.totalTexturesConsumed() +
                                synchronous.totalTerrainCellsConsumed();
            for (int i = 0; i < drained; ++i) {
                std::this_thread::sleep_for(itemCost);
            }
            const double syncMs =
                static_cast<double>(std::chrono::duration_cast<std::chrono::nanoseconds>(
                    std::chrono::steady_clock::now() - syncStart).count()) / 1000000.0;
            syncTrialMs.push_back(syncMs);
            if (drained != kTotalItems ||
                synchronous.state() != SurfaceRebuildScheduler::State::Complete) {
                syncDrainOk = false;
            }
        }
        const double syncMedianMs = median(syncTrialMs);
        const double syncToDeferredRatio =
            deferredMedianMs > 0.0 ? syncMedianMs / deferredMedianMs : 0.0;

        std::printf("[#313] negative control 1 (deferral off): "
                    "sync median=%.2f ms (%d trials) items=%d | "
                    "deferred max frame=%.2f ms median=%.2f ms frames=%d items=%d | "
                    "ratio=%.2f (threshold=%.2f, max guard=%.2f ms)\n",
                    syncMedianMs, kSyncTrials, kTotalItems,
                    deferredMaxFrameMs, deferredMedianMs, deferredFrames,
                    deferredConsumed, syncToDeferredRatio,
                    kMinSyncToDeferredMedianRatio, kDeferredMaxFrameGuardMs);
        record("negative control 1: sync drain consumes all queued items at once",
               syncDrainOk);
        record("negative control 1: deferred path needs multiple bounded frames",
               deferredFrames > 1 && deferredConsumed == kTotalItems &&
               deferredMaxFrameMs <= kDeferredMaxFrameGuardMs,
               "deferredMaxFrame=" + std::to_string(deferredMaxFrameMs) +
                   "ms guard=" + std::to_string(kDeferredMaxFrameGuardMs) + "ms");
        record("negative control 1: ratio predicate rejects sub-1.5x timing",
               !ratioPasses(5.0, 5.0) && !ratioPasses(7.4, 5.0) &&
               ratioPasses(7.5, 5.0));
        record("negative control 1: sync median is at least 1.5x deferred median",
               ratioPasses(syncMedianMs, deferredMedianMs),
               "syncMedian=" + std::to_string(syncMedianMs) +
                   "ms deferredMedian=" + std::to_string(deferredMedianMs) +
                   "ms ratio=" + std::to_string(syncToDeferredRatio));
    }

    // --- 6. Negative control 2: removing the glIs* guard logs 0x501 -----------
    {
        struct FakeGl {
            std::string log;
            int deleteCalls = 0;
            int guarded501 = 0;
            int unguarded501 = 0;

            bool isValidProgram(GLuint id) const { return id == 7; }
            void deleteProgram(GLuint id, bool countGuarded) {
                ++deleteCalls;
                if (!isValidProgram(id)) {
                    // Emulator log line from #303: s_glDeleteProgram reports 0x501
                    // when the name does not belong to the current context.
                    log += "s_glDeleteProgram: GL error 0x501 condition "
                           "[!isShaderOrProgramObject]\n";
                    if (countGuarded) ++guarded501; else ++unguarded501;
                }
            }
        };

        FakeGl gl;
        // Guarded valid program (normal cleanup).
        GLuint live = 7;
        const bool liveDeleted = gl_safe::deleteIfValid(
            live, [&gl](GLuint x) { return gl.isValidProgram(x); },
            [&gl](GLuint x) { gl.deleteProgram(x, true); });
        const int guardedLogsAfterLive = gl.log.empty() ? 0 : 1;

        // Guarded stale id from a previous EGL context: no glDeleteProgram call.
        GLuint stale = 9;
        const int callsBeforeStale = gl.deleteCalls;
        const bool staleDeleted = gl_safe::deleteIfValid(
            stale, [&gl](GLuint x) { return gl.isValidProgram(x); },
            [&gl](GLuint x) { gl.deleteProgram(x, true); });
        const int guardedStaleCalls = gl.deleteCalls - callsBeforeStale;
        const bool guardedLogClean = gl.log.empty();

        // Negative control: guard removed (predicate always true).
        GLuint staleUnguarded = 9;
        const int guarded501Count = gl.guarded501;
        const bool unguardedDeleted = gl_safe::deleteIfValid(
            staleUnguarded, [](GLuint) { return true; },
            [&gl](GLuint x) { gl.deleteProgram(x, false); });
        const int unguarded501Count = gl.unguarded501;

        std::printf("[#313] negative control 2 (guard off): guarded_0x501=%d "
                    "unguarded_0x501=%d log=\"%s\"\n",
                    guarded501Count, unguarded501Count, gl.log.c_str());
        record("guard control: guarded valid delete removes id without 0x501",
               liveDeleted && live == 0 && guardedLogsAfterLive == 0);
        record("guard control: guarded stale id is zeroed without glDeleteProgram",
               !staleDeleted && stale == 0 && guardedStaleCalls == 0 &&
               guardedLogClean);
        record("negative control 2: unguarded stale delete logs 0x501",
               unguardedDeleted && staleUnguarded == 0 &&
               unguarded501Count == 1 &&
               gl.log.find("0x501") != std::string::npos);
    }

    // --- 7. Reset clears counters but keeps configured limits ------------------
    {
        SurfaceRebuildScheduler s({1, 2, 1});
        s.begin(2, 2, 1);
        s.beginFrame();
        s.consumeShader();
        s.reset();
        record("reset: idle with limits preserved",
               s.state() == SurfaceRebuildScheduler::State::Idle &&
               s.framesElapsed() == 0 && s.pendingShaders() == 0 &&
               s.limits().maxTexturesPerFrame == 2 && s.deferralEnabled());
    }

    return getFailCount() == 0;
}

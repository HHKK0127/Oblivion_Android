#pragma once

#include <algorithm>

namespace engine {

// #313: surface (re)configuration is split into two halves:
//   * synchronous essentials: viewport + RetroFilter FBO/RBO regeneration, kept
//     on the callback path, and
//   * deferred GL cache rebuilds: shaders, landscape textures and dense terrain
//     LRU/expansion, advanced with per-frame caps after the callback returns.
//
// This header is the pure state machine for the deferred half. It has no GL or
// Android dependencies so the transitions and per-frame budgets can be driven by
// host tests. Renderer owns one instance; Renderer::resize() begins a cycle and
// Renderer::render() advances it before world draws.
class SurfaceRebuildScheduler {
public:
    struct Limits {
        int maxShadersPerFrame = 1;
        int maxTexturesPerFrame = 4;
        int maxTerrainCellsPerFrame = 1;
        int maxLayoutUpdatesPerFrame = 1;
    };

    enum class State {
        Idle,        // no surface change has run yet
        Rebuilding,  // deferred work remains; per-frame caps apply
        Complete,    // deferred work drained (or there was none)
    };

    SurfaceRebuildScheduler() = default;
    explicit SurfaceRebuildScheduler(const Limits& limits) : limits_(sanitize(limits)) {}

    void setLimits(const Limits& limits) { limits_ = sanitize(limits); }
    const Limits& limits() const { return limits_; }

    // Test/negative-control switch. Production leaves this true. When false,
    // begin() drains every queued item synchronously, which is the "delayed
    // work put back into the synchronous callback" control from #313.
    void setDeferralEnabled(bool enabled) { deferralEnabled_ = enabled; }
    bool deferralEnabled() const { return deferralEnabled_; }

    // Queue the deferred rebuild after the synchronous essentials have run.
    // Zero pending counts complete immediately.
    void begin(int pendingShaders, int pendingTextures, int pendingTerrainCells,
               int pendingLayoutUpdates = 0) {
        pendingShaders_ = std::max(0, pendingShaders);
        pendingTextures_ = std::max(0, pendingTextures);
        pendingTerrainCells_ = std::max(0, pendingTerrainCells);
        pendingLayoutUpdates_ = std::max(0, pendingLayoutUpdates);
        frameShaders_ = 0;
        frameTextures_ = 0;
        frameTerrainCells_ = 0;
        frameLayoutUpdates_ = 0;
        totalShaders_ = 0;
        totalTextures_ = 0;
        totalTerrainCells_ = 0;
        totalLayoutUpdates_ = 0;
        framesElapsed_ = 0;

        if (!deferralEnabled_) {
            totalShaders_ = pendingShaders_;
            totalTextures_ = pendingTextures_;
            totalTerrainCells_ = pendingTerrainCells_;
            totalLayoutUpdates_ = pendingLayoutUpdates_;
            pendingShaders_ = 0;
            pendingTextures_ = 0;
            pendingTerrainCells_ = 0;
            pendingLayoutUpdates_ = 0;
            state_ = State::Complete;
            return;
        }

        state_ = (pendingShaders_ == 0 && pendingTextures_ == 0 &&
                  pendingTerrainCells_ == 0 && pendingLayoutUpdates_ == 0)
                     ? State::Complete
                     : State::Rebuilding;
    }

    // Frame boundary: resets the per-frame budgets and returns true while a
    // deferred rebuild is active for this frame.
    bool beginFrame() {
        if (state_ != State::Rebuilding) return false;
        ++framesElapsed_;
        frameShaders_ = 0;
        frameTextures_ = 0;
        frameTerrainCells_ = 0;
        frameLayoutUpdates_ = 0;
        return true;
    }

    // Per-frame work remaining right now (0 once the cap or the category is
    // exhausted). Renderer uses these to loop over queued shader/texture/terrain
    // jobs, then calls the matching consume*().
    int shaderBudget() const {
        if (state_ != State::Rebuilding) return 0;
        return std::min(pendingShaders_,
                        std::max(0, limits_.maxShadersPerFrame - frameShaders_));
    }
    int textureBudget() const {
        if (state_ != State::Rebuilding) return 0;
        return std::min(pendingTextures_,
                        std::max(0, limits_.maxTexturesPerFrame - frameTextures_));
    }
    int terrainBudget() const {
        if (state_ != State::Rebuilding) return 0;
        return std::min(pendingTerrainCells_,
                        std::max(0, limits_.maxTerrainCellsPerFrame - frameTerrainCells_));
    }
    int layoutUpdateBudget() const {
        if (state_ != State::Rebuilding) return 0;
        return std::min(pendingLayoutUpdates_,
                        std::max(0, limits_.maxLayoutUpdatesPerFrame - frameLayoutUpdates_));
    }

    // On-demand loaders inside a render pass (landscape texture acquisition and
    // dense terrain expansion) ask these before doing work. Outside a rebuild
    // they are unlimited so steady-state streaming is unchanged.
    bool canConsumeTextureNow() const {
        if (state_ != State::Rebuilding) return true;
        return frameTextures_ < limits_.maxTexturesPerFrame;
    }
    bool canConsumeTerrainCellNow() const {
        if (state_ != State::Rebuilding) return true;
        return frameTerrainCells_ < limits_.maxTerrainCellsPerFrame;
    }

    void consumeShader(int count = 1) {
        consume(pendingShaders_, frameShaders_, totalShaders_, count);
    }
    void consumeTexture(int count = 1) {
        consume(pendingTextures_, frameTextures_, totalTextures_, count);
    }
    void consumeTerrainCell(int count = 1) {
        consume(pendingTerrainCells_, frameTerrainCells_, totalTerrainCells_, count);
    }
    void consumeLayoutUpdate(int count = 1) {
        consume(pendingLayoutUpdates_, frameLayoutUpdates_, totalLayoutUpdates_, count);
    }

    bool isRebuilding() const { return state_ == State::Rebuilding; }
    bool fullyReady() const { return state_ != State::Rebuilding; }
    bool shadersReady() const { return pendingShaders_ == 0; }
    bool texturesReady() const { return pendingTextures_ == 0; }
    bool terrainReady() const { return pendingTerrainCells_ == 0; }
    bool layoutReady() const { return pendingLayoutUpdates_ == 0; }
    State state() const { return state_; }

    int pendingShaders() const { return pendingShaders_; }
    int pendingTextures() const { return pendingTextures_; }
    int pendingTerrainCells() const { return pendingTerrainCells_; }
    int pendingLayoutUpdates() const { return pendingLayoutUpdates_; }
    int totalShadersConsumed() const { return totalShaders_; }
    int totalTexturesConsumed() const { return totalTextures_; }
    int totalTerrainCellsConsumed() const { return totalTerrainCells_; }
    int totalLayoutUpdatesConsumed() const { return totalLayoutUpdates_; }
    int frameShadersConsumed() const { return frameShaders_; }
    int frameTexturesConsumed() const { return frameTextures_; }
    int frameTerrainCellsConsumed() const { return frameTerrainCells_; }
    int frameLayoutUpdatesConsumed() const { return frameLayoutUpdates_; }
    int framesElapsed() const { return framesElapsed_; }

    void reset() {
        const bool deferral = deferralEnabled_;
        *this = SurfaceRebuildScheduler(limits_);
        deferralEnabled_ = deferral;
    }

private:
    static Limits sanitize(Limits limits) {
        if (limits.maxShadersPerFrame < 0) limits.maxShadersPerFrame = 0;
        if (limits.maxTexturesPerFrame < 0) limits.maxTexturesPerFrame = 0;
        if (limits.maxTerrainCellsPerFrame < 0) limits.maxTerrainCellsPerFrame = 0;
        if (limits.maxLayoutUpdatesPerFrame < 0) limits.maxLayoutUpdatesPerFrame = 0;
        return limits;
    }

    void consume(int& pending, int& frame, int& total, int count) {
        if (count <= 0) return;
        frame += count;
        total += count;
        pending = std::max(0, pending - count);
        if (state_ == State::Rebuilding && pendingShaders_ == 0 &&
            pendingTextures_ == 0 && pendingTerrainCells_ == 0 &&
            pendingLayoutUpdates_ == 0) {
            state_ = State::Complete;
        }
    }

    Limits limits_{};
    bool deferralEnabled_ = true;
    State state_ = State::Idle;
    int pendingShaders_ = 0;
    int pendingTextures_ = 0;
    int pendingTerrainCells_ = 0;
    int pendingLayoutUpdates_ = 0;
    int totalShaders_ = 0;
    int totalTextures_ = 0;
    int totalTerrainCells_ = 0;
    int totalLayoutUpdates_ = 0;
    int frameShaders_ = 0;
    int frameTextures_ = 0;
    int frameTerrainCells_ = 0;
    int frameLayoutUpdates_ = 0;
    int framesElapsed_ = 0;
};

}  // namespace engine

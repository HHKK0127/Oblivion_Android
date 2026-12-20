#pragma once

// #288 LT-3a S7: BSFaceGenAnimationData per-frame weight path (v1004 §2).
//
// v1004 §2.1-2.3/2.6: BSFaceGenAnimationData owns four getter arrays read by
// BSFaceGenNiNode vtable+0x9c -> animData vtable+0x54/+0x5c/+0x68/+0x70:
// expression 13, modifier 17, phoneme 16, custom 1 floats. The constructor
// zero-initializes them (0x54caf0 -> 0x54ea00 -> 0x54e860 -> 0x54f630 memset).
// The per-frame NiNode Update override (0x55d4c0) calls animData vtable+0xdc
// (0x54c090) each frame before 0x55d1b0 applies the TRI Md/Ms with the getter
// values (0<w<=1 checked there, v1012 §5.1).
//
// This runtime mirrors the getter arrays and the per-frame publish point:
// external weights supplied for the frame (the same 4 C-array categories;
// v1004 §3 leaves their list/setter callers [部分確定]) are published to the
// getters by updatePerFrame(). With no supplied weights the getter arrays hold
// the constructor defaults (all zero), which keeps static faces unchanged.

#include <cstdint>

#include "facegen_sidecar.h"

namespace facegen {

class FaceGenAnimationData {
public:
    FaceGenAnimationData() = default;

    // Per-frame update (0x54c090 path). externalWeights == nullptr publishes
    // the zero defaults (no external weight supplied).
    void updatePerFrame(float deltaTime,
                        const FaceGenAnimationWeights* externalWeights);
    void updatePerFrame(float deltaTime) {
        updatePerFrame(deltaTime, nullptr);
    }

    // Getter source (C subobjects; vtable+0x54/+0x5c/+0x68/+0x70).
    const FaceGenAnimationWeights& getterWeights() const {
        return getterWeights_;
    }
    uint64_t frameCount() const { return frameCount_; }
    float lastDeltaTime() const { return lastDeltaTime_; }
    bool hasExternalWeights() const { return hasExternal_; }

private:
    FaceGenAnimationWeights getterWeights_{};  // C arrays, zero at ctor
    uint64_t frameCount_ = 0;
    float lastDeltaTime_ = 0.0f;
    bool hasExternal_ = false;
};

}  // namespace facegen

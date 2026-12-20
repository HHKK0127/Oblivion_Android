#include "facegen_animation.h"

namespace facegen {

void FaceGenAnimationData::updatePerFrame(
    float deltaTime, const FaceGenAnimationWeights* externalWeights) {
    if (externalWeights) {
        getterWeights_ = *externalWeights;
        hasExternal_ = true;
    } else {
        // Constructor default (zero) when no external weight is supplied.
        getterWeights_ = FaceGenAnimationWeights{};
        hasExternal_ = false;
    }
    lastDeltaTime_ = deltaTime;
    ++frameCount_;
}

}  // namespace facegen

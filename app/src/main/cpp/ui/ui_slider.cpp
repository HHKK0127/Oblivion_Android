#include "ui_slider.h"

#include "ui_draw_helper.h"

#include <algorithm>

namespace {
// #8 stage 1 (v676 §2): canon race_template_slider_bar geometry, in CANVAS px
// (scaled by the layout scale at draw time).
constexpr float kBarInsetLeft = 50.0f;    // child(horizontal_scroll_left).width
constexpr float kBarInsetTotal = 101.0f;  // left 50 + right 51
constexpr float kBarY = 45.0f;
constexpr float kBarHeight = 16.0f;
constexpr float kBarAlpha = 128.0f / 255.0f;  // user13 = 128
// horizontal_scrollbar_line.png is 1024x16 with the line opaque in x 0..722.
constexpr float kBarTexContentU = 723.0f / 1024.0f;
}  // namespace

UISlider::UISlider(const std::string& name) : UIComponent(name) {}

void UISlider::setCanonTrack(unsigned int texture, float layoutScale) {
    canon_track_texture_ = texture;
    layoutScale_ = layoutScale > 0.0f ? layoutScale : 1.0f;
    canon_track_ = true;
}

void UISlider::setValue(float v) {
    value_ = std::max(min_, std::min(max_, v));
}

void UISlider::stepValue(int direction) {
    if (direction == 0) return;
    setValue(value_ + (direction > 0 ? step_ : -step_));
}

float UISlider::normalized() const {
    if (max_ <= min_) return 0.0f;
    return (value_ - min_) / (max_ - min_);
}

void UISlider::render() {
    if (!isVisible()) return;

    // Draw in absolute (screen) coordinates so the slider lands correctly under
    // a parent whose origin is not (0,0) - UIButton and MenuTextComponent already
    // do this. The chargen panel is the only user of this widget.
    const glm::vec2 abs = getAbsolutePosition();
    const glm::vec4 handleColor(0.95f, 0.90f, 0.70f, 1.0f);

    // #8 stage 1: canon track (opt-in seam; see setCanonTrack). The default path
    // below stays untouched ("ui_slider 既定は変えず").
    if (canon_track_) {
        const float s = layoutScale_;
        const float barX = abs.x + kBarInsetLeft * s;                    // 50
        const float barY = abs.y + kBarY * s;                            // 45
        const float barW = std::max(0.0f, size.x - kBarInsetTotal * s);  // width - 101
        const float barH = kBarHeight * s;                               // 16
        const glm::vec4 tint(1.0f, 1.0f, 1.0f, kBarAlpha);  // no RGB tint, alpha 128
        if (canon_track_texture_ != 0) {
            // The extracted PNG (1024x16) carries the line in x 0..722 and
            // transparent padding after, so map only the opaque part or the bar
            // renders ~70% wide. (The canon's repeathorizontal is not reproduced:
            // the loader uses GL_CLAMP_TO_EDGE, so UV > 1 would smear the edge.)
            const float uMax = kBarTexContentU;  // 723/1024
            UIDrawHelper::drawTexturedQuad(barX, barY, barW, barH, canon_track_texture_,
                                           tint, screenWidth, screenHeight,
                                           0.0f, 0.0f, uMax, 1.0f);
        } else {
            UIDrawHelper::drawColoredQuad(barX, barY, barW, barH,
                                          glm::vec4(0.25f, 0.25f, 0.28f, 0.9f),
                                          screenWidth, screenHeight);
        }
        // The position indicator (handle) is a later #8 stage; keep the current one.
        const float canonHandleW = size.x * 0.06f;
        const float canonHandleX = abs.x + (size.x - canonHandleW) * normalized();
        UIDrawHelper::drawColoredQuad(canonHandleX, abs.y, canonHandleW, size.y, handleColor,
                                      screenWidth, screenHeight);
        renderChildren();
        return;
    }

    const glm::vec4 trackColor(0.25f, 0.25f, 0.28f, 0.9f);
    const glm::vec4 fillColor(0.70f, 0.60f, 0.30f, 1.0f);

    const float trackH = size.y * 0.25f;
    const float trackY = abs.y + (size.y - trackH) * 0.5f;
    const float handleW = size.x * 0.06f;

    UIDrawHelper::drawColoredQuad(abs.x, trackY, size.x, trackH, trackColor,
                                  screenWidth, screenHeight);
    UIDrawHelper::drawColoredQuad(abs.x, trackY, size.x * normalized(), trackH,
                                  fillColor, screenWidth, screenHeight);

    const float handleX = abs.x + (size.x - handleW) * normalized();
    UIDrawHelper::drawColoredQuad(handleX, abs.y, handleW, size.y, handleColor,
                                  screenWidth, screenHeight);

    renderChildren();
}

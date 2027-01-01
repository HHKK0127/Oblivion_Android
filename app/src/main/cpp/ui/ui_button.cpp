#include "ui_button.h"
#include "text_renderer.h"
#include "ui_draw_helper.h"
#include "ui_system.h"
#include "../audio/audio_manager.h"
#include <algorithm>
#include <cmath>
#include <android/log.h>

#define LOG_TAG "UIButton"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace {

// Monotonic clock for the press-marker minimum-display tail, matching
// asset_manager.cpp's steadyMillis().
long long steadyMillis() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

// #234 item 3: dialog_selection_full.png is 2048x64 but only the left 1053 px
// are painted (alpha > 0 up to x=1052, measured); the rest is transparent
// padding. The marker samples just that span.
constexpr float kMarkerU1 = 1053.0f / 2048.0f;

// #234 item 3 (Done): button_long_on is shared_button_long_on.dds, a 256x64
// atlas whose painted button is the top-left 176x51 (v706). uMax/vMax select it.
constexpr float kLongOnU1 = 176.0f / 256.0f;
constexpr float kLongOnV1 = 51.0f / 64.0f;

}  // namespace

UIButton::UIButton(const std::string& name)
    : UIComponent(name),
      label("Button"),
      labelColor(1.0f, 1.0f, 1.0f),
      labelScale(1.0f),
      textRenderer(nullptr),
      enabled(true),
      pressed(false),
      hovered(false),
      touchHeld(false),
      normalColor(0.25f, 0.25f, 0.3f, 0.9f),
      pressedColor(0.15f, 0.15f, 0.18f, 1.0f),
      hoverColor(0.35f, 0.35f, 0.4f, 0.95f),
      disabledColor(0.15f, 0.15f, 0.15f, 0.5f),
      pressAnimTimer(0.0f),
      hoverScaleTimer(0.0f) {
}

UIButton::~UIButton() {
    cleanup();
}

bool UIButton::initialize() {
    if (!UIComponent::initialize()) return false;
    updateVisualState();
    return true;
}

void UIButton::update(float deltaTime) {
    UIComponent::update(deltaTime);

    // Press animation decay (visual only, does NOT reset pressed state)
    if (pressAnimTimer > 0.0f) {
        pressAnimTimer -= deltaTime;
        if (pressAnimTimer < 0.0f) {
            pressAnimTimer = 0.0f;
            updateVisualState();
        }
    }

    // Hover scale animation
    if (hovered && hoverScaleTimer < HOVER_SCALE_DURATION) {
        hoverScaleTimer += deltaTime;
        if (hoverScaleTimer > HOVER_SCALE_DURATION) hoverScaleTimer = HOVER_SCALE_DURATION;
    } else if (!hovered && hoverScaleTimer > 0.0f) {
        hoverScaleTimer -= deltaTime;
        if (hoverScaleTimer < 0.0f) hoverScaleTimer = 0.0f;
    }
}

void UIButton::render() {
    if (!isVisible()) return;

    // Update texture based on state before rendering
    GLuint stateTexture = 0;
    if (!enabled && disabledTexture != 0) {
        stateTexture = disabledTexture;
    } else if (pressed && pressedTexture != 0) {
        stateTexture = pressedTexture;
    } else if (hovered && hoverTexture != 0) {
        stateTexture = hoverTexture;
    } else if (normalTexture != 0) {
        stateTexture = normalTexture;
    }
    if (stateTexture != 0) {
        setTexture(stateTexture);
    }

    // Save OpenGL state
    GLboolean depthTestEnabled;
    glGetBooleanv(GL_DEPTH_TEST, &depthTestEnabled);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Apply hover scale: expand around center. `hovered` is driven by the owner
    // from the item currently under the finger (see setHovered), and the rest of
    // this class treats pressed and hovered as the same state, so the scale must
    // not be suppressed while pressed or it would never show on touch input.
    const bool scaleActive = hoverScaleTimer > 0.0f;
    glm::vec2 origPos = getPosition();
    glm::vec2 origSize = getSize();
    if (scaleActive) {
        float t = hoverScaleTimer / HOVER_SCALE_DURATION;
        float scale = 1.0f + (HOVER_SCALE_MAX - 1.0f) * t;
        float dw = origSize.x * (scale - 1.0f) * 0.5f;
        float dh = origSize.y * (scale - 1.0f) * 0.5f;
        setPosition(origPos.x - dw, origPos.y - dh);
        setSize(origSize.x * scale, origSize.y * scale);
    }

    // Render button background using updated visual state (includes children)
    UIComponent::render();

    // #234 item 3: the original's row marker (race_template_button_marker). The
    // original gates it on mouseover and touch has none, so the port draws it
    // while the row is held (isPressed()) - an intentional deviation
    // (tmp/re/v686_button_feedback.md). A short tail also draws it just after
    // release so a fast tap is visible at 60fps (further deviation). Drawn here
    // - after the background/children but before the label - so the marker sits
    // *under* the label, which it overlaps in the row's top band (y 0..22).
    if (markerTexture != 0) {
        const bool tail = (steadyMillis() - pressedAtMs) < MARKER_TAIL_MS;
        const bool markerVisible = isPressed() || tail;
        if (markerVisible) {
            const glm::vec2 absPos = getAbsolutePosition();
            const glm::vec2 btnSize = getSize();
            // Geometry is authored in canvas px (v686): w = min(textWidth + 30,
            // 85), h = 64, x = row centre, y = 15. labelVisibleWidth() is device
            // px, so divide by the scale before clamping, then scale back.
            const float canvasW = std::min(labelVisibleWidth() / markerScale + 30.0f, 85.0f);
            const float w = canvasW * markerScale;
            // The marker geometry (h=64, y=15) is authored for the 93-tall list
            // row (race_sex_menu.xml template 101). A shorter button - the Done
            // row is 44 canvas tall - would spill the marker past its rect, so
            // clamp the height to what is left below y=15 (v686 §h: Done is a
            // button_long, not a template-101 row, so this is a port stopgap).
            const float markerTop = 15.0f * markerScale;
            float h = 64.0f * markerScale;
            if (markerTop + h > btnSize.y) h = std::max(0.0f, btnSize.y - markerTop);
            const float x = absPos.x + (btnSize.x - w) * 0.5f;
            const float y = absPos.y + markerTop;
            // White tint at full alpha (condition 2: alpha = isPressed() ? 1 : 0;
            // the tail keeps the same 1.0 so it is actually visible). The shape
            // comes from the PNG's alpha; uMax selects only its painted left half.
            const glm::vec4 white(1.0f, 1.0f, 1.0f, 1.0f);
            UIDrawHelper::drawTexturedQuad(x, y, w, h, markerTexture, white, screenWidth,
                                           screenHeight, 0.0f, 0.0f, kMarkerU1, 1.0f);
        }
    }

    // #234 item 3 (Done): the original button_long's hover is the button_long_on
    // texture (Menus\Shared\shared_button_long_on.dds), authored 176x51 canvas and
    // NOT clipped - it spills 7 canvas px below the 44-tall button (v702/v705/v706).
    // Touch has no hover, so draw it while held (and for the short tail), like the
    // marker, but with no clip. Distinct from the marker path above.
    if (hoverOverlayTexture != 0) {
        const bool tail = (steadyMillis() - pressedAtMs) < MARKER_TAIL_MS;
        if (isPressed() || tail) {
            const glm::vec2 absPos = getAbsolutePosition();
            const float w = hoverOverlayW * hoverOverlayScale;
            const float h = hoverOverlayH * hoverOverlayScale;
            const glm::vec4 white(1.0f, 1.0f, 1.0f, 1.0f);
            UIDrawHelper::drawTexturedQuad(absPos.x, absPos.y, w, h, hoverOverlayTexture,
                                           white, screenWidth, screenHeight, 0.0f, 0.0f,
                                           kLongOnU1, kLongOnV1);
        }
    }

    // Render label text
    renderLabel();

    // Restore position/size if scaled
    if (scaleActive) {
        setPosition(origPos.x, origPos.y);
        setSize(origSize.x, origSize.y);
    }

    // Restore state
    if (depthTestEnabled) glEnable(GL_DEPTH_TEST);
}

void UIButton::cleanup() {
    UIComponent::cleanup();
}

bool UIButton::onEvent(const UIEvent& event) {
    if (!isVisible() || !enabled) {
        // #234 item 3 (chargen press path): a button that becomes hidden during
        // the gesture (a chargen tab navigates on DOWN) never gets a visible UP,
        // so clear the press on TOUCH_UP even while hidden - otherwise `pressed`
        // (and the press marker / pressed fill) would stick. Other event types
        // keep the visibility guard.
        if (event.type == UIEventType::TOUCH_UP) {
            touchHeld = false;
            pressed = false;
            updateVisualState();
        }
        return false;
    }

    const bool inside = contains(event.x, event.y);

    // #230: while a press latched on DOWN is still held, MOVE updates the visual
    // from the pointer position without firing. Leaving the rect hides the
    // marker / Done hover overlay and clears the quick-tap tail; re-entering
    // restores the pressed visual. Without an active press a MOVE is ignored.
    if (event.type == UIEventType::TOUCH_MOVE) {
        if (touchHeld) {
            if (inside) {
                if (!pressed) {
                    pressed = true;
                    pressedAtMs = steadyMillis();
                    updateVisualState();
                }
            } else {
                if (pressed) {
                    pressed = false;
                    updateVisualState();
                }
                pressedAtMs = -MARKER_TAIL_MS * 1000;
            }
        }
        return inside;
    }

    if (!inside) {
        if (event.type == UIEventType::TOUCH_UP) {
            touchHeld = false;
            pressed = false;
            pressedAtMs = -MARKER_TAIL_MS * 1000;
            updateVisualState();
        }
        return false;
    }

    switch (event.type) {
        case UIEventType::TOUCH_DOWN:
            touchHeld = true;
            pressed = true;
            // #234 item 3: stamp the press so render() can keep the marker up for
            // a short tail after a fast tap (see MARKER_TAIL_MS).
            pressedAtMs = steadyMillis();
            pressAnimTimer = PRESS_ANIM_DURATION;
            updateVisualState();
            return true;

        case UIEventType::TOUCH_UP: {
            // An inside release ends the held press even if a MOVE outside had
            // already cleared the visual; it still counts as a click (the
            // original fires on release while hovering the pressed row).
            const bool wasHeld = touchHeld;
            touchHeld = false;
            if (pressed || wasHeld) {
                pressed = false;
                updateVisualState();
                // Fire click callback on release (standard button behavior)
                if (onClickCallback) {
                    onClickCallback();
                }
                // Play notification sound
                if (g_audioManager) {
                    g_audioManager->playSound("ui/notification");
                }
            }
            return true;
        }

        default:
            return true;
    }
}

bool UIButton::onTouchDown(float x, float y, int pointerId) {
    UIEvent event(UIEventType::TOUCH_DOWN, x, y, pointerId);
    return onEvent(event);
}

bool UIButton::onTouchUp(float x, float y, int pointerId) {
    UIEvent event(UIEventType::TOUCH_UP, x, y, pointerId);
    return onEvent(event);
}

bool UIButton::onTouchMove(float x, float y, float dx, float dy,
                           int pointerId) {
    UIEvent event(UIEventType::TOUCH_MOVE, x, y, pointerId);
    event.dx = dx;
    event.dy = dy;
    return onEvent(event);
}

void UIButton::setLabel(const std::string& text) {
    label = text;
}

void UIButton::setEnabled(bool e) {
    enabled = e;
    if (!enabled) {
        touchHeld = false;
        pressed = false;
        pressedAtMs = -MARKER_TAIL_MS * 1000;
    }
    updateVisualState();
}

void UIButton::updateVisualState() {
    // #234 item 3: a row that carries a press marker is blank in EVERY state.
    // The original chargen button row (race_sex_menu.xml template 101) has no
    // fill at all (<alpha>0</alpha>); its only feedback is the marker image, so
    // a pressed/hover fill would be a second, non-canon feedback
    // (tmp/re/v686_button_feedback.md §a/§g). The Done row is blank too, but its
    // feedback is the hover overlay (button_long_on), not the marker (v702/v705).
    // Marker-less/overlay-less buttons (HUD / launcher / settings / spell /
    // title) keep their fill.
    if (markerTexture != 0 || hoverOverlayTexture != 0) {
        setBackgroundColor(glm::vec4(0.0f, 0.0f, 0.0f, 0.0f));
        return;
    }
    if (!enabled) {
        setBackgroundColor(disabledColor);
    } else if (pressed) {
        setBackgroundColor(pressedColor);
    } else if (hovered) {
        setBackgroundColor(hoverColor);
    } else {
        setBackgroundColor(normalColor);
    }
}

float UIButton::labelVisibleWidth() const {
    if (!textRenderer || label.empty()) return 0.0f;
    // getTextWidth returns sum of advanceX; renderText adds bearingX to the first
    // glyph, so factor that in to keep the glyph bounds visually centered.
    float textWidth = textRenderer->getTextWidth(label, labelScale);
    float firstBearingX = textRenderer->getGlyphBearingX(label[0]) * labelScale;
    return textWidth + firstBearingX;
}

void UIButton::renderLabel() const {
    if (!textRenderer || label.empty()) return;

    glm::vec2 absPos = getAbsolutePosition();

    // Accurate text dimensions
    float visibleWidth = labelVisibleWidth();

    // Calculate vertical metrics from first character's glyph data.
    // renderText places the glyph bitmap at y + (FONT_SIZE + bearingY) * scale.
    // The glyph bitmap height is (y1 - y0) * ATLAS_HEIGHT * scale.
    // So the glyph top relative to the y coordinate is: offsetY
    // And the glyph bottom is: offsetY + height
    // The center of the glyph vertically is: offsetY + height/2
    // To center the glyph in the button, we want:
    //   y + offsetY + height/2 = absPos.y + btnSize.y/2
    // => y = absPos.y + btnSize.y/2 - offsetY - height/2
    float glyphHeight = textRenderer->getGlyphHeight(label[0], labelScale);
    float glyphOffsetY = textRenderer->getGlyphOffsetY(label[0], labelScale);

    // Center the glyph bounds within the button
    glm::vec2 btnSize = getSize();
    float textX = absPos.x + (btnSize.x - visibleWidth) * 0.5f;
    float textY = absPos.y + (btnSize.y * 0.5f) - glyphOffsetY - (glyphHeight * 0.5f);

    // Clamp to integer positions for sharper text
    textX = std::round(textX);
    textY = std::round(textY);

    // If button has transparent background, highlight the label itself on press/hover (classic Oblivion style)
    glm::vec3 drawColor = labelColor;
    if (normalColor.w == 0.0f) {
        if (pressed || hovered) {
            drawColor = glm::vec3(0.95f, 0.88f, 0.65f); // Bright gold highlight
        }
        // else: keep labelColor. The bronze override here destroyed the #230
        // canon (117,59,33) now that the fill default is transparent (#234 ③).
    } else {
        if (!enabled) {
            drawColor = labelColor * 0.5f;
        } else if (pressed) {
            drawColor = glm::vec3(1.0f, 1.0f, 1.0f);
        }
    }

    textRenderer->renderText(label, textX, textY, drawColor, labelScale);
}

glm::vec4 UIButton::getCurrentColor() const {
    if (!enabled) return disabledColor;
    if (pressed) return pressedColor;
    if (hovered) return hoverColor;
    return normalColor;
}

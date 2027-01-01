#pragma once

#include "ui_component.h"
#include <string>
#include <functional>
#include <chrono>

// Forward declaration
class TextRenderer;
class UISystem;

/**
 * @brief UI button
 *
 * Phase 9: Clickable/tappable button component.
 * Supports text labels, texture backgrounds, hover/press/disabled state
 * visual feedback.
 */
class UIButton : public UIComponent {
public:
    UIButton(const std::string& name = "UIButton");
    ~UIButton() override;

    bool initialize() override;
    void update(float deltaTime) override;
    void render() override;
    void cleanup() override;

    bool onEvent(const UIEvent& event) override;
    bool onTouchDown(float x, float y, int pointerId) override;
    bool onTouchUp(float x, float y, int pointerId) override;
    bool onTouchMove(float x, float y, float dx, float dy,
                     int pointerId = 0) override;

    // === Label ===
    void setLabel(const std::string& text);
    const std::string& getLabel() const { return label; }
    void setLabelColor(const glm::vec3& color) { labelColor = color; }
    const glm::vec3& getLabelColor() const { return labelColor; }
    void setLabelScale(float scale) { labelScale = scale; }

    // === State ===
    void setEnabled(bool enabled);
    bool isEnabled() const { return enabled; }
    bool isPressed() const { return pressed; }
    bool isHovered() const { return hovered; }
    // Touch input has no OS hover event, so the owner drives this explicitly
    // (e.g. the item currently under the finger). Ticking update() afterwards
    // ramps the hover scale in/out.
    void setHovered(bool hoveredState) {
        if (hovered == hoveredState) return;
        hovered = hoveredState;
        updateVisualState();
    }

    // === Color Settings ===
    void setNormalColor(const glm::vec4& color) { normalColor = color; }
    void setPressedColor(const glm::vec4& color) { pressedColor = color; }
    void setHoverColor(const glm::vec4& color) { hoverColor = color; }
    void setDisabledColor(const glm::vec4& color) { disabledColor = color; }

    // === Callbacks ===
    using ClickCallback = std::function<void()>;
    void setOnClick(ClickCallback cb) { onClickCallback = cb; }

    // === Text renderer ===
    void setTextRenderer(TextRenderer* renderer) { textRenderer = renderer; }

    // === Texture ===
    void setNormalTexture(GLuint texId) { normalTexture = texId; }
    void setHoverTexture(GLuint texId) { hoverTexture = texId; }
    void setPressedTexture(GLuint texId) { pressedTexture = texId; }
    void setDisabledTexture(GLuint texId) { disabledTexture = texId; }

    // === Press marker (#234 item 3) ===
    // The original chargen button row (race_sex_menu.xml template 101) is blank:
    // no fill, and its only feedback is race_template_button_marker
    // (Menus\Shared\dialog_selection_full.dds) drawn while the cursor hovers the
    // row (alpha = 255 * parent().mouseover). Touch has no hover, so the port
    // substitutes the press state and draws the marker while the row is held -
    // an intentional deviation (tmp/re/v686_button_feedback.md). A zero texture
    // id means "off": the row stays blank (canon), never a coloured-quad fallback.
    void setMarkerTexture(GLuint texId) { markerTexture = texId; }
    // The marker geometry is authored in canvas px; the panel passes
    // layoutScale() so it scales with the row. Default 1.0 keeps the raw values.
    void setMarkerScale(float scale) { markerScale = scale; }

    // === Hover overlay (#234 item 3, Done) ===
    // The original Done (race_sex_menu.xml race_button_done, button_long.xml) is
    // NOT a marker row: its hover feedback is the button_long_on texture
    // (Menus\Shared\shared_button_long_on.dds), authored 176x51 canvas and NOT
    // clipped - it spills 7 canvas px below the 44-tall button (v702/v705/v706).
    // Touch has no hover, so the port draws it while held, like the marker - but
    // with no clip. Distinct from setMarkerTexture (which IS clipped to the row).
    void setHoverOverlay(GLuint texId, float canvasW, float canvasH) {
        hoverOverlayTexture = texId;
        hoverOverlayW = canvasW;
        hoverOverlayH = canvasH;
    }
    void setHoverOverlayScale(float scale) { hoverOverlayScale = scale; }

protected:
    void updateVisualState();
    void renderLabel() const;
    // Device-px width of the drawn label (advance width of the first glyph's
    // bearing included), the same measure renderLabel() centres on. Used to size
    // the press marker (v686: min(textWidth + 30, 85) canvas px).
    float labelVisibleWidth() const;
    glm::vec4 getCurrentColor() const;

private:
    std::string label;
    glm::vec3 labelColor;
    float labelScale;
    TextRenderer* textRenderer;

    // State
    bool enabled;
    bool pressed;
    bool hovered;
    // #230: true from an inside TOUCH_DOWN until UP/CANCEL/hidden release. MOVE
    // updates the pressed visual only while this is true, so a MOVE can never
    // start a press on its own.
    bool touchHeld;

    // Colors
    glm::vec4 normalColor;
    glm::vec4 pressedColor;
    glm::vec4 hoverColor;
    glm::vec4 disabledColor;

    // Callbacks
    ClickCallback onClickCallback;

    // Animation timer
    float pressAnimTimer;
    float hoverScaleTimer;  // Hover scale animation
    static constexpr float PRESS_ANIM_DURATION = 0.1f;
    static constexpr float HOVER_SCALE_DURATION = 0.1f;
    static constexpr float HOVER_SCALE_MAX = 1.05f;

    // Texture (per state)
    GLuint normalTexture = 0;
    GLuint hoverTexture = 0;
    GLuint pressedTexture = 0;
    GLuint disabledTexture = 0;

    // Press marker (#234 item 3). Texture 0 = off (blank stays blank).
    GLuint markerTexture = 0;
    float markerScale = 1.0f;
    // Hover overlay (#234 item 3, Done). Texture 0 = off. Authored in canvas px;
    // the panel passes layoutScale() via setHoverOverlayScale().
    GLuint hoverOverlayTexture = 0;
    float hoverOverlayW = 0.0f;
    float hoverOverlayH = 0.0f;
    float hoverOverlayScale = 1.0f;
    // steady_clock ms of the last press. The 120 ms tail keeps a quick tap
    // visible at 60fps (deviation, see the .cpp); the sentinel is far enough
    // before boot that the tail test is false until the first press.
    static constexpr long long MARKER_TAIL_MS = 120;
    long long pressedAtMs = -MARKER_TAIL_MS * 1000;
};

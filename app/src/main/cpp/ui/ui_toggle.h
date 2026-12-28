#pragma once

#include "ui_component.h"

#include <string>

/**
 * @brief Toggle widget (index cycler: arrows + position cell; no checkbox).
 *
 * The canon toggle template (race_sex_menu.xml id 102) has no checkbox: the
 * child art is the two arrows and the value / marker texts (#8, v676). The
 * checked flag remains as plain state for callers.
 *
 * Like UISlider, the codebase has no generic toggle widget (toggles elsewhere
 * are panel-local immediate-mode rows). This follows UIButton's base and naming
 * and is renderer-free so it can be constructed without a TextRenderer.
 */
class UIToggle : public UIComponent {
public:
    UIToggle(const std::string& name = "UIToggle");
    ~UIToggle() override = default;

    void render() override;

    // Index cycler drawing (spec §10.9): the toggles that step through a list
    // (211 Race, 214 Style, 215 Hair Color, 204 Eyes) draw the pressed markers
    // (#8 stage 4) and left/right arrows. The value lives in the panel's
    // Element descriptor and is passed in at draw time, so UIToggle keeps no
    // index state (#195).
    void renderIndex(int index, int count);

    void setChecked(bool checked) { checked_ = checked; }
    bool isChecked() const { return checked_; }
    void toggleChecked() { checked_ = !checked_; }

    void setLabel(const std::string& label) { label_ = label; }
    const std::string& getLabel() const { return label_; }

    // #225: override the index-cycler arrow geometry. The XML toggle template
    // (race_sex_menu.xml L473/L508) draws shared_arrow_left/right at y=35,
    // height=36, width 124 (left) / 121 (right) - NOT the vertically centred
    // 0.8*row the default formula in renderIndex() uses. The default stays for
    // every screen that does not call this; the chargen instantiator overrides
    // it with the XML values (scaled to device pixels) so the label at the row
    // origin (0,0) is not covered by the left arrow.
    void setArrowGeometry(float leftW, float rightW, float height, float y) {
        arrowWLeft_ = leftW;
        arrowWRight_ = rightW;
        arrowH_ = height;
        arrowY_ = y;
        hasArrowGeometry_ = true;
    }
    bool hasArrowGeometry() const { return hasArrowGeometry_; }

    // #235: the index-cycler arrows as textures (shared_arrow_left/right.dds,
    // extracted to PNG at 128x64 with the arrow itself in the top-left 121x36).
    // Zero means "no texture": renderIndex() then draws the coloured quads.
    void setArrowTextures(unsigned int left, unsigned int right) {
        arrowTexLeft_ = left;
        arrowTexRight_ = right;
    }
    bool hasArrowTextures() const { return arrowTexLeft_ != 0 && arrowTexRight_ != 0; }

    // #8 stage 4: the canon row markers (race_template_toggle_marker /
    // _marker_2, v676 section 4). The original gates both on the dynamic
    // _mouseover_any trait (alpha = 255 on hover, 0 otherwise); touch has no
    // hover, so the port shows them while the row is pressed. Geometry is
    // canvas px (x=-10/y=25/w=parent.width/h=64 for the full bar, 104x64 for
    // the cut cap), so the instantiator hands over layoutScale().
    void setMarkerTextures(unsigned int full, unsigned int cut) {
        markerTexFull_ = full;
        markerTexCut_ = cut;
    }
    bool hasMarkerTextures() const { return markerTexFull_ != 0 && markerTexCut_ != 0; }
    void setMarkerScale(float scale) { markerScale_ = scale; }
    void setPressed(bool pressed) { pressed_ = pressed; }
    bool isPressed() const { return pressed_; }
    // Marker alpha in 0..255: 255 while held, 0 otherwise (the touch
    // counterpart of the canon mouseover alpha). Pinned by the host suite.
    int markerAlpha() const { return pressed_ ? 255 : 0; }

    // Effective index-cycler arrow geometry (device px); `y` is relative to the
    // row top. Used by renderIndex() and pinned by the host suite: with no
    // override it is the historical default (0.8*row height, vertically centred,
    // 0.6*height wide); after setArrowGeometry() it is exactly what was passed.
    struct ArrowGeometry {
        float leftW = 0.0f;
        float rightW = 0.0f;
        float height = 0.0f;
        float y = 0.0f;
    };
    ArrowGeometry arrowGeometry() const;

private:
    bool checked_ = false;
    std::string label_;
    bool hasArrowGeometry_ = false;
    float arrowWLeft_ = 0.0f;
    float arrowWRight_ = 0.0f;
    float arrowH_ = 0.0f;
    float arrowY_ = 0.0f;
    unsigned int arrowTexLeft_ = 0;
    unsigned int arrowTexRight_ = 0;
    unsigned int markerTexFull_ = 0;
    unsigned int markerTexCut_ = 0;
    float markerScale_ = 0.0f;
    bool pressed_ = false;
};

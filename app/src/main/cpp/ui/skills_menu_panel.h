#pragma once

#include "skills_menu_controller.h"
#include "ui_panel.h"

#include <functional>
#include <string>
#include <utility>

class TextRenderer;

/**
 * @brief SkillsMenu (menu 0x408) single-list panel — #9 stage 7a.
 *
 * Renders one SkillsMenu list page (heading + rows + selected highlight) and
 * turns a tap into a selection change through the stage 6 controller
 * (oblivion::ui::skillsmenu::Controller), which composes the stage 1 row model,
 * the stage 2 selection model and the stage 4 row hit-test. This stage draws and
 * routes only; renderer.cpp wires it in a later stage, and the panel keeps no GL
 * state beyond the base UIPanel.
 *
 * Canon: ui/skills_menu_layout.h (skills_menu.xml: list window 270x550 at
 * (10,75), row template 270x55 at y = listindex*55), ui/skills_menu_rows.h
 * (row sets + AV indices), ui/skills_menu_selection.h (per-row 0xFB1 flags +
 * required count), ui/skills_menu_controller.h (pane-local tap -> toggle).
 *
 * The panel is host-buildable: render() uses only UIDrawHelper / the base
 * UIPanel and an optional TextRenderer, so the host suite links it directly.
 */
class SkillsMenuPanel : public UIPanel {
public:
    SkillsMenuPanel();
    ~SkillsMenuPanel() override = default;

    // Build the panel. Nothing GL-specific beyond the base: the row model lives
    // in controller_. Resets the selection (the original rebuilds the page on
    // open).
    void init();

    // --- Row model (delegates to the stage 6 controller) ---
    // Switches the page mode; the selection resets (Selection::setMode rebuilds
    // the per-row flags from scratch).
    void setMode(oblivion::ui::skillsmenu::RowMode mode) { controller_.setMode(mode); }
    oblivion::ui::skillsmenu::RowMode mode() const { return controller_.selection().mode(); }
    int rowCount() const { return controller_.rowCount(); }
    int requiredCount() const { return controller_.requiredCount(); }
    bool isComplete() const { return controller_.isComplete(); }
    bool isRowSelected(int row) const { return controller_.selection().isSelected(row); }

    // --- Labels ---
    // The original reads the AV name table at 0xB0A1A8; the port has no shared
    // accessor, so the caller supplies the AV-name lookup (the panel must not
    // hardcode names). rowLabel() returns provider(avIndexForRow(mode(), row)),
    // or "" when no provider is set or the row has no AV binding (e.g.
    // Specialization).
    void setLabelProvider(std::function<std::string(int avIndex)> provider) {
        label_provider_ = std::move(provider);
    }
    std::string rowLabel(int row) const;

    void setHeading(std::string heading) { heading_ = std::move(heading); }
    const std::string& heading() const { return heading_; }

    // --- Tap ---
    // Pane-local point -> row (stage 4 hit-test) -> toggle. Returns whether the
    // selection changed (false when the point misses every row).
    bool tapLocal(float localX, float localY) { return controller_.tapRow(localX, localY); }
    // Row whose rect contains the pane-local point, or -1 (stage 4 hit-test).
    int hitTestRow(float localX, float localY) const {
        return oblivion::ui::skillsmenu::hitTestRow(localX, localY, rowCount());
    }

    // --- Geometry / draw ---
    // Canvas (1280x960) -> device px, the same transform RaceSexPanel uses.
    float layoutScale() const;
    float canvasOriginX() const;
    float canvasOriginY() const;
    float panelOriginX() const;
    float panelOriginY() const;

    // Device-space rectangle (mirrors RaceSexPanel::RectF).
    struct RectF {
        float x = 0.0f;
        float y = 0.0f;
        float w = 0.0f;
        float h = 0.0f;
    };
    // Row rect in device px: panel-local (kListX, kListY + row*55) scaled by
    // layoutScale() and offset by the panel origin. Same transform hitTestRow
    // inverts (local = device - panelOrigin, / layoutScale).
    RectF rowRectDevice(int row) const;

    // Draw the heading and the rows, highlighting the selected rows. The base
    // UIPanel::render() draws the panel fill first. Text is drawn only when a
    // TextRenderer has been supplied; the host suite never renders.
    void render() override;

    // The draw path needs a TextRenderer for the labels; null (the default, and
    // always on the host) draws the highlight quads only.
    void setTextRenderer(TextRenderer* renderer) { text_renderer_ = renderer; }

private:
    // The 1280x960 reference canvas the layout constants are authored on.
    static constexpr float kCanvasHeight = 960.0f;
    // Heading baseline offset above the list window (canvas y); the list starts
    // at kListY (75).
    static constexpr float kHeadingY = 40.0f;
    // Label inset inside a row (canvas px).
    static constexpr float kRowTextPadX = 8.0f;
    static constexpr float kRowTextPadY = 12.0f;

    oblivion::ui::skillsmenu::Controller controller_;
    std::function<std::string(int avIndex)> label_provider_;
    std::string heading_;
    TextRenderer* text_renderer_ = nullptr;
};

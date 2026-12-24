#include "skills_menu_panel.h"

#include "text_renderer.h"
#include "ui_draw_helper.h"

#include <glm/glm.hpp>

// SkillsMenu (#9 stage 7a) panel: draws one SkillsMenu list page and routes a
// pane-local tap to the stage 6 controller. Pure geometry + delegation; the
// only GL-side work is render(), which the host suite never calls.

namespace {

// Same ink as the chargen rows (engine default RGB(117,59,33), RE_EXE_REPORT.md
// 2174). const, not constexpr: glm types are not literal.
const glm::vec3 kLabelColor(0.459f, 0.231f, 0.129f);

// Selected-row highlight (trait 0xFB1 set). A translucent gold so the row's own
// label stays legible on top; the exact tint is a port choice (the original's
// selection marker art is not modelled in this stage).
const glm::vec4 kSelectedColor(0.85f, 0.65f, 0.13f, 0.45f);

}  // namespace

SkillsMenuPanel::SkillsMenuPanel() : UIPanel("SkillsMenuPanel") {}

void SkillsMenuPanel::init() {
    // The original rebuilds the page on open (Selection::setMode re-allocates
    // the per-row flags, i.e. the selection resets). The row model is the
    // controller's, so there is nothing GL to build here.
    controller_.setMode(controller_.selection().mode());
}

std::string SkillsMenuPanel::rowLabel(int row) const {
    if (!label_provider_) return {};
    const int av = oblivion::ui::skillsmenu::avIndexForRow(mode(), row);
    if (av < 0) return {};
    return label_provider_(av);
}

float SkillsMenuPanel::layoutScale() const {
    return UIDrawHelper::canvasScale(screenWidth, screenHeight);
}

float SkillsMenuPanel::canvasOriginX() const {
    // #237 (v675): the original left-anchors an absolute canvas x at ui*s, so
    // there is no horizontal centering. Mirrors RaceSexPanel::canvasOriginX().
    return 0.0f;
}

float SkillsMenuPanel::canvasOriginY() const {
    const float s = layoutScale();
    return (static_cast<float>(screenHeight) - kCanvasHeight * s) * 0.5f;
}

float SkillsMenuPanel::panelOriginX() const { return canvasOriginX(); }

float SkillsMenuPanel::panelOriginY() const { return canvasOriginY(); }

SkillsMenuPanel::RectF SkillsMenuPanel::rowRectDevice(int row) const {
    using namespace oblivion::ui::skillsmenu;
    const float s = layoutScale();
    RectF r;
    r.x = panelOriginX() + static_cast<float>(kListX) * s;
    r.y = panelOriginY() + (static_cast<float>(kListY) + rowTopY(row)) * s;
    r.w = static_cast<float>(kRowWidth) * s;
    r.h = static_cast<float>(kRowHeight) * s;
    return r;
}

void SkillsMenuPanel::render() {
    // The panel fill / border first (UIPanel), then the list content on top.
    UIPanel::render();

    const float s = layoutScale();

    // Heading, just above the list window.
    if (text_renderer_ != nullptr && !heading_.empty()) {
        text_renderer_->renderText(
            heading_,
            panelOriginX() + static_cast<float>(oblivion::ui::skillsmenu::kListX) * s,
            panelOriginY() + kHeadingY * s, kLabelColor, s);
    }

    for (int row = 0; row < rowCount(); ++row) {
        const RectF r = rowRectDevice(row);
        // Selected rows (trait 0xFB1) get a highlight behind the label.
        if (isRowSelected(row)) {
            UIDrawHelper::drawColoredQuad(r.x, r.y, r.w, r.h, kSelectedColor,
                                          screenWidth, screenHeight);
        }
        if (text_renderer_ == nullptr) continue;
        const std::string label = rowLabel(row);
        if (label.empty()) continue;
        text_renderer_->renderText(label, r.x + kRowTextPadX * s,
                                   r.y + kRowTextPadY * s, kLabelColor, s);
    }
}

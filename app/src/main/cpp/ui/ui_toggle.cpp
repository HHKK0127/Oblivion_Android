#include "ui_toggle.h"

#include "ui_draw_helper.h"

UIToggle::UIToggle(const std::string& name) : UIComponent(name) {}

void UIToggle::render() {
    if (!isVisible()) return;

    // #8 (v676 §1): the XML toggle template (race_sex_menu.xml id 102) has NO
    // checkbox. Its six children are label / toggle_left / toggle_value /
    // toggle_right / toggle_marker / toggle_marker_2, and the toggle builder
    // FUN_005c4630 creates no child tile either [確定(XML)+確定(命令)]. The port
    // used to draw an invented checkbox box here (boxColor/markColor/borderColor
    // quads at size.y*0.8), which overlapped the row label at (0,0). Removed: the
    // row now draws only the arrows (renderIndex) - the canon state indicator is
    // the value text (toggle_value, user6), which is a separate step.
    renderChildren();
}

UIToggle::ArrowGeometry UIToggle::arrowGeometry() const {
    // #225: the XML toggle template authors the arrows at y=35, height=36 and
    // width 124 (left) / 121 (right). The default (0.8*row, vertically centred,
    // 0.6*height wide) stays for any screen that does not override it.
    ArrowGeometry g;
    if (hasArrowGeometry_) {
        g.leftW = arrowWLeft_;
        g.rightW = arrowWRight_;
        g.height = arrowH_;
        g.y = arrowY_;
    } else {
        g.height = size.y * 0.8f;
        g.y = (size.y - g.height) * 0.5f;
        g.leftW = g.height * 0.6f;
        g.rightW = g.leftW;
    }
    return g;
}

void UIToggle::renderIndex(int index, int count) {
    if (!isVisible()) return;

    // Absolute (screen) coordinates, like render()/UIButton, so the arrows land
    // under a parent with a non-(0,0) origin.
    const glm::vec2 abs = getAbsolutePosition();
    const ArrowGeometry g = arrowGeometry();
    const float h = g.height;
    const float y = abs.y + g.y;
    const float w = size.x;
    const float awL = g.leftW;
    const float awR = g.rightW;

    // #8 stage 4: row markers (race_template_toggle_marker / _marker_2, v676
    // section 4). Touched: alpha is 255 only while the row is pressed (the
    // touch substitute for the canon mouseover alpha); non-pressed draws
    // nothing. Depth 1/2 sits below the arrows (depth 4) and value (depth 5).
    if (markerAlpha() == 255 && hasMarkerTextures()) {
        const float ms = markerScale_ > 0.0f ? markerScale_ : 1.0f;
        const float mh = 64.0f * ms;
        const float my = abs.y + 25.0f * ms;
        const glm::vec4 white(1.0f, 1.0f, 1.0f, 1.0f);
        // marker: dialog_selection_full.dds (atlas 2048x64, painted left 1053px)
        // at x=-10, w=parent.width.
        const float fullU1 = 1053.0f / 2048.0f;
        UIDrawHelper::drawTexturedQuad(abs.x - 10.0f * ms, my,
                                       w, mh, markerTexFull_, white, screenWidth, screenHeight,
                                       0.0f, 0.0f, fullU1, 1.0f);
        // marker_2: dialog_selection_cut.dds (128x64, painted left 104px) at
        // x=parent.width+15-104 with w=104.
        const float cutW = 104.0f * ms;
        const float cutU1 = 104.0f / 128.0f;
        UIDrawHelper::drawTexturedQuad(abs.x + w + (15.0f - 104.0f) * ms, my,
                                       cutW, mh, markerTexCut_, white, screenWidth, screenHeight,
                                       0.0f, 0.0f, cutU1, 1.0f);
    }

    // Left / right arrows (race_template_toggle_left/_right, spec §10.9).
    if (hasArrowTextures()) {
        // #235: draw the extracted shared_arrow_left/right art. The PNG is 128x64
        // with the arrow itself in the top-left 121x36, so the UVs select that
        // region (the rest is transparent padding). Colour is white - the arrow
        // shape comes from the texture's alpha, not a quad colour.
        const glm::vec4 white(1.0f, 1.0f, 1.0f, 1.0f);
        const float u1 = 121.0f / 128.0f;
        const float v1 = 36.0f / 64.0f;
        UIDrawHelper::drawTexturedQuad(abs.x, y, awL, h, arrowTexLeft_, white, screenWidth,
                                       screenHeight, 0.0f, 0.0f, u1, v1);
        UIDrawHelper::drawTexturedQuad(abs.x + w - awR, y, awR, h, arrowTexRight_, white,
                                       screenWidth, screenHeight, 0.0f, 0.0f, u1, v1);
    } else {
        const glm::vec4 arrowColor(0.80f, 0.75f, 0.55f, 1.0f);
        UIDrawHelper::drawColoredQuad(abs.x, y, awL, h, arrowColor, screenWidth, screenHeight);
        UIDrawHelper::drawColoredQuad(abs.x + w - awR, y, awR, h, arrowColor, screenWidth,
                                      screenHeight);
    }

    // #8 stage 4: the invented blue index cell (stage 1 placeholder) is gone;
    // the canon position feedback is the value text (stage 3) plus the pressed
    // marker above.
    (void)index;
    (void)count;
}

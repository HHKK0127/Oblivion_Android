#include "ui_toggle.h"

#include "ui_draw_helper.h"

UIToggle::UIToggle(const std::string& name) : UIComponent(name) {}

void UIToggle::render() {
    if (!isVisible()) return;

    const glm::vec4 boxColor(0.20f, 0.20f, 0.22f, 0.9f);
    const glm::vec4 markColor(0.70f, 0.60f, 0.30f, 1.0f);
    const glm::vec4 borderColor(0.80f, 0.75f, 0.55f, 1.0f);

    // Absolute (screen) coordinates, matching UIButton/MenuTextComponent, so the
    // widget is placed correctly under a parent with a non-(0,0) origin.
    const glm::vec2 abs = getAbsolutePosition();

    const float box = size.y * 0.8f;
    const float boxX = abs.x;
    const float boxY = abs.y + (size.y - box) * 0.5f;

    UIDrawHelper::drawColoredQuad(boxX, boxY, box, box, boxColor, screenWidth, screenHeight);
    if (checked_) {
        const float inset = box * 0.25f;
        UIDrawHelper::drawColoredQuad(boxX + inset, boxY + inset, box - inset * 2.0f,
                                      box - inset * 2.0f, markColor, screenWidth, screenHeight);
    }
    UIDrawHelper::drawBorder(boxX, boxY, box, box, 2.0f, borderColor, screenWidth, screenHeight);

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

    // Position marker: cell `index` of `count` between the arrows. `count` is the
    // descriptor's index span (index_max - index_min + 1); `index` is the value
    // the panel holds.
    if (count > 0) {
        const float track = w - awL - awR;
        if (track > 0.0f) {
            const float cell = track / static_cast<float>(count);
            const glm::vec4 markColor(0.30f, 0.45f, 0.70f, 0.9f);
            UIDrawHelper::drawColoredQuad(abs.x + awL + cell * static_cast<float>(index), y, cell,
                                          h, markColor, screenWidth, screenHeight);
        }
    }
}

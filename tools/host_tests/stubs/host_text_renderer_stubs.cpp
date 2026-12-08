#include "ui/text_renderer.h"

// Host stand-ins for the five TextRenderer symbols UIButton references (#224.1).
// ui_button.cpp measures its label for layout, so getTextWidth returns a
// deterministic width (8 px per byte at scale 1); the rest never draw on host.
// Keep these signatures identical to text_renderer.h - the linker matches on
// the mangled name, and a const mismatch silently leaves the symbol undefined.

float TextRenderer::getTextWidth(const std::string& text, float scale) {
    return static_cast<float>(text.size()) * 8.0f * scale;
}

float TextRenderer::getGlyphBearingX(char) const {
    return 0.0f;
}

float TextRenderer::getGlyphHeight(char, float scale) const {
    return 8.0f * scale;
}

float TextRenderer::getGlyphOffsetY(char, float) const {
    return 0.0f;
}

void TextRenderer::renderText(const std::string&, float, float,
                              const glm::vec3&, float) {
}

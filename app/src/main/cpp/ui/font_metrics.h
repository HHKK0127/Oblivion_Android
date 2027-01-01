#pragma once

// Pure font metric helpers shared by TextRenderer, UIBookReader and the host
// suite. No GL, asset or logging dependencies: every value here can be pinned
// from the tracked .fnt files and exercised without a device.

#include <cstdint>
#include "font_type.h"

namespace oblivion::ui {

// 0xB12E08[font] = {35,35,30,60,60} (virtual px per line) for the five .fnt
// faces, mapped onto FontType. Roboto has no .fnt and keeps the 35 fallback.
// <user7>32 has no consuming instruction yet (#270), so it is not used.
// Daedric/Handwritten are tall (60/66 px ink) and need 60.
inline constexpr float lineHeightVirtual(FontType face) {
    switch (face) {
        case FontType::TahomaBoldSmall:    return 30.0f;
        case FontType::Daedric:            return 60.0f;
        case FontType::Handwritten:        return 60.0f;
        case FontType::KingthingsShadowed: return 35.0f;
        case FontType::KingthingsRegular:  return 35.0f;
        default:                           return 35.0f;
    }
}

// Guards array indexing by FontType; an out-of-range cast is treated as
// Roboto by the metric resolver.
inline constexpr bool isValidFontType(FontType face) {
    return static_cast<unsigned int>(face) <
           static_cast<unsigned int>(FontType::COUNT);
}

// Roboto is rasterized into the 32 px atlas (TextRenderer::FONT_SIZE);
// Oblivion faces use the .fnt design size and are magnified by
// (atlasFontSize / 22) * fontSizeMultiplier in the draw path.
inline constexpr float kRobotoFontSize = 32.0f;
inline constexpr float kOblivionReferenceSize = 22.0f;

// Per-glyph atlas metrics at face scale 1. Roboto entries use Roboto atlas
// pixels; Oblivion entries use .fnt design pixels (topOffset is
// capBaseline - baseline_rel, or -vertical_offset in book-strict mode).
struct GlyphMetricSource {
    bool usable = false;
    float bearingX = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    float topOffset = 0.0f;
    float atlasFontSize = 0.0f;  // .fnt offset 0; unused by Roboto
};

// Resolved glyph metrics. bearingX is per unit caller scale (it carries the
// Oblivion face magnification but not the caller's scale, because callers
// multiply it by their own scale); width/height/offsetY already include the
// caller's scale.
struct GlyphMetrics {
    float bearingX = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    float offsetY = 0.0f;
};

// Magnification applied on top of the caller's scale for an Oblivion face.
inline constexpr float oblivionFaceScale(float atlasFontSize,
                                         float fontSizeMultiplier) {
    return (atlasFontSize / kOblivionReferenceSize) * fontSizeMultiplier;
}

// Scales every atlas metric by a final draw scale (already includes the
// caller's scale and the Oblivion magnification). Used by the draw path,
// where the bearing is a screen-space offset too.
inline GlyphMetrics scaleGlyphMetrics(const GlyphMetricSource& src,
                                      float fontScale) {
    GlyphMetrics out;
    out.bearingX = src.bearingX * fontScale;
    out.width = src.width * fontScale;
    out.height = src.height * fontScale;
    out.offsetY = src.topOffset * fontScale;
    return out;
}

// Nominal Roboto cell used only when neither the active face nor Roboto has
// usable glyph data: height and offsetY stay at FONT_SIZE * scale so vertical
// centering does not collapse to zero.
inline GlyphMetrics nominalRobotoMetrics(float scale) {
    GlyphMetrics out;
    out.bearingX = 0.0f;
    out.width = 0.0f;
    out.height = kRobotoFontSize * scale;
    out.offsetY = kRobotoFontSize * scale;
    return out;
}

// Resolves glyph metrics for the active face. Roboto, an invalid FontType, an
// unloaded atlas and a missing glyph all fall back explicitly to the Roboto
// source rather than zero; only an unusable Roboto source falls back to the
// nominal cell.
inline GlyphMetrics resolveGlyphMetrics(FontType activeFont,
                                        const GlyphMetricSource& face,
                                        const GlyphMetricSource& roboto,
                                        float scale,
                                        float fontSizeMultiplier) {
    const bool faceUsable = activeFont != FontType::Roboto &&
                            isValidFontType(activeFont) && face.usable &&
                            face.atlasFontSize > 0.0f;
    if (faceUsable) {
        const float faceScale =
            oblivionFaceScale(face.atlasFontSize, fontSizeMultiplier);
        GlyphMetrics out = scaleGlyphMetrics(face, scale * faceScale);
        out.bearingX = face.bearingX * faceScale;
        return out;
    }
    if (roboto.usable) {
        GlyphMetrics out = scaleGlyphMetrics(roboto, scale);
        out.bearingX = roboto.bearingX;
        return out;
    }
    return nominalRobotoMetrics(scale);
}

}  // namespace oblivion::ui

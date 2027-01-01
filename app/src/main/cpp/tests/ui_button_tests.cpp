#include "ui_button_tests.h"

#include "ui/ui_button.h"
#include "ui/font_metrics.h"
// text_wrap.cpp is not part of the host SOURCES list; include it here so the
// inventory wrap pins (#262) exercise the exact production algorithm without
// changing the host test gate.
#include "ui/text_wrap.cpp"

#include <cmath>

void UIButtonTests::record(const std::string& name, bool passed,
                           const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int UIButtonTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) ++n;
    return n;
}

int UIButtonTests::getFailCount() const {
    return static_cast<int>(results.size()) - getPassCount();
}

std::string UIButtonTests::getSummary() const {
    return "UIButtonTests: Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool UIButtonTests::runAllTests() {
    results.clear();

    // #224.1 acceptance: DOWN inside the rect sets pressed, UP clears it.
    {
        UIButton button("press");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        button.setLabel("Done");
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        record("onTouchDown inside sets pressed",
               down && button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
        const bool up = button.onTouchUp(100.0f, 25.0f, 0);
        record("onTouchUp clears pressed",
               up && !button.isPressed(),
               std::string("up=") + (up ? "true" : "false") +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
    }

    // The same DOWN outside the rect must not latch a press (the renderer calls
    // onTouchDown for the row under the finger only, but the guard lives here).
    {
        UIButton button("outside");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        const bool down = button.onTouchDown(400.0f, 25.0f, 0);
        record("onTouchDown outside is ignored",
               !down && !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
    }

    // Hover and press share the same row in chargen, so the press must win:
    // a hovered button still latches pressed on DOWN and releases on UP.
    {
        UIButton button("hover");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        button.setHovered(true);
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        const bool pressed = button.isPressed();
        const bool up = button.onTouchUp(100.0f, 25.0f, 0);
        record("hovered button still presses and releases",
               down && pressed && up && !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " pressed=" + (pressed ? "true" : "false") +
                   " up=" + (up ? "true" : "false") +
                   " after=" + (button.isPressed() ? "true" : "false"));
    }

    // Disabled buttons reject the gesture entirely.
    {
        UIButton button("disabled");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        button.setEnabled(false);
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        record("disabled button ignores DOWN",
               !down && !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
    }

    // Invisible buttons reject the gesture before the rect test.
    {
        UIButton button("invisible");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        button.setVisible(false);
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        record("invisible button ignores DOWN",
               !down && !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
    }

    // A row that hides during the gesture (chargen tabs navigate on DOWN) must
    // still clear pressed when the UP arrives; otherwise the marker sticks.
    // onEvent's early return keeps only the TOUCH_UP branch for this case.
    {
        UIButton button("hidden-after-down");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        const bool pressedBeforeHide = button.isPressed();
        button.setVisible(false);
        const bool up = button.onTouchUp(100.0f, 25.0f, 0);
        record("UP clears pressed after the button is hidden",
               down && pressedBeforeHide && !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " before=" + (pressedBeforeHide ? "true" : "false") +
                   " up=" + (up ? "true" : "false") +
                   " after=" + (button.isPressed() ? "true" : "false"));
    }

    // #230: while a press is held, MOVE follows the pointer position without
    // firing: leaving the rect clears pressed, re-entering restores it, and the
    // click only fires on an UP released inside (re-entry included).
    {
        UIButton button("move-held");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        int clicks = 0;
        button.setOnClick([&clicks]() { ++clicks; });
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        const bool pressedDown = button.isPressed();
        const bool moveOut = button.onTouchMove(300.0f, 25.0f, 0.0f, 0.0f, 0);
        const bool clearedOutside = !button.isPressed();
        const bool moveIn = button.onTouchMove(100.0f, 25.0f, 0.0f, 0.0f, 0);
        const bool restoredInside = button.isPressed();
        const bool noClickOnMove = clicks == 0;
        const bool upInside = button.onTouchUp(100.0f, 25.0f, 0);
        record("move while held: outside clears, inside restores, UP inside fires once",
               down && pressedDown && !moveOut && clearedOutside && moveIn &&
                   restoredInside && noClickOnMove && upInside && clicks == 1 &&
                   !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " moveOut=" + (moveOut ? "true" : "false") +
                   " cleared=" + (clearedOutside ? "true" : "false") +
                   " moveIn=" + (moveIn ? "true" : "false") +
                   " restored=" + (restoredInside ? "true" : "false") +
                   " clicks=" + std::to_string(clicks));
    }

    // #230: an UP released outside clears the held visual and does not fire;
    // with no active press a MOVE never starts one.
    {
        UIButton button("up-outside");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        int clicks = 0;
        button.setOnClick([&clicks]() { ++clicks; });
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        button.onTouchMove(300.0f, 25.0f, 0.0f, 0.0f, 0);
        const bool upOutside = button.onTouchUp(300.0f, 25.0f, 0);
        const bool released = !button.isPressed() && clicks == 0;
        // Held state was cleared on release: a later move inside cannot re-press.
        const bool moveAfterRelease =
            button.onTouchMove(100.0f, 25.0f, 0.0f, 0.0f, 0);
        record("UP outside after move clears pressed and does not fire",
               down && !upOutside && released && moveAfterRelease &&
                   !button.isPressed() && clicks == 0,
               std::string("upOutside=") + (upOutside ? "true" : "false") +
                   " clicks=" + std::to_string(clicks) +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
    }

    // #230: MOVE with no press active must not latch a press.
    {
        UIButton button("move-no-press");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        int clicks = 0;
        button.setOnClick([&clicks]() { ++clicks; });
        button.onTouchMove(100.0f, 25.0f, 0.0f, 0.0f, 0);
        record("MOVE without DOWN never presses or fires",
               !button.isPressed() && clicks == 0,
               std::string("pressed=") + (button.isPressed() ? "true" : "false") +
                   " clicks=" + std::to_string(clicks));
    }

    // #230: UP clears the held latch, so a following MOVE inside stays off.
    {
        UIButton button("up-clears-held");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        button.onTouchDown(100.0f, 25.0f, 0);
        button.onTouchUp(100.0f, 25.0f, 0);
        button.onTouchMove(100.0f, 25.0f, 0.0f, 0.0f, 0);
        record("UP clears held latch: later MOVE inside stays released",
               !button.isPressed(),
               std::string("pressed=") + (button.isPressed() ? "true" : "false"));
    }

    // #10: glyph metrics follow activeFont. Pins use the tracked .fnt values
    // (ink width/height from the record, capBaseline - baseline_rel measured from
    // the atlas PNG) at scale 1.0 with the renderer's default multiplier 1.15.
    {
        const auto approx = [](float a, float b) {
            return std::fabs(a - b) <= 1e-3f;
        };
        const float mult = 1.15f;

        // Line-height table 0xB12E08[font] = {35,35,30,60,60}.
        const bool lineHeightsOk =
            oblivion::ui::lineHeightVirtual(FontType::Roboto) == 35.0f &&
            oblivion::ui::lineHeightVirtual(FontType::KingthingsRegular) == 35.0f &&
            oblivion::ui::lineHeightVirtual(FontType::KingthingsShadowed) == 35.0f &&
            oblivion::ui::lineHeightVirtual(FontType::TahomaBoldSmall) == 30.0f &&
            oblivion::ui::lineHeightVirtual(FontType::Daedric) == 60.0f &&
            oblivion::ui::lineHeightVirtual(FontType::Handwritten) == 60.0f &&
            oblivion::ui::lineHeightVirtual(static_cast<FontType>(99)) == 35.0f;
        record("line height table matches 0xB12E08[font]", lineHeightsOk,
               std::string("Roboto=") +
                   std::to_string(oblivion::ui::lineHeightVirtual(FontType::Roboto)) +
                   " Tahoma=" +
                   std::to_string(
                       oblivion::ui::lineHeightVirtual(FontType::TahomaBoldSmall)) +
                   " Daedric=" +
                   std::to_string(oblivion::ui::lineHeightVirtual(FontType::Daedric)));

        // Roboto glyph metrics: atlas bitmap 17x23, bearingX 1, topOffset 9
        // (FONT_SIZE 32 + bearingY -23), scaled linearly by the caller scale.
        {
            oblivion::ui::GlyphMetricSource roboto;
            roboto.usable = true;
            roboto.bearingX = 1.0f;
            roboto.width = 17.0f;
            roboto.height = 23.0f;
            roboto.topOffset = 9.0f;
            oblivion::ui::GlyphMetricSource unusedFace;
            const oblivion::ui::GlyphMetrics m =
                oblivion::ui::resolveGlyphMetrics(FontType::Roboto, unusedFace,
                                                  roboto, 2.0f, mult);
            const bool ok = approx(m.bearingX, 1.0f) && approx(m.width, 34.0f) &&
                            approx(m.height, 46.0f) && approx(m.offsetY, 18.0f);
            record("Roboto glyph metrics scale linearly", ok,
                   "bearingX=" + std::to_string(m.bearingX) +
                       " width=" + std::to_string(m.width) +
                       " height=" + std::to_string(m.height) +
                       " offsetY=" + std::to_string(m.offsetY));
        }

        // Face-specific pins from the tracked .fnt files. A face glyph with
        // bearing_x 0 uses the (atlasFontSize / 22) * 1.15 magnification.
        struct FacePin {
            FontType face;
            const char* glyph;
            float atlasFontSize;
            float width;
            float height;
            float topOffset;
            float expectedWidth;
            float expectedHeight;
            float expectedOffset;
        };
        const FacePin pins[] = {
            // kingthings_regular: 'A' w27 h27 top 24-24=0; 'u' w22 h19 top 24-16=8.
            {FontType::KingthingsRegular, "A", 28.0f, 27.0f, 27.0f, 0.0f,
             39.51818f, 39.51818f, 0.0f},
            {FontType::KingthingsRegular, "u", 28.0f, 22.0f, 19.0f, 8.0f,
             32.2f, 27.80909f, 11.70909f},
            // kingthings_shadowed: capBaseline 29; 'A' w35 h36; 'u' w30 h29 top 8.
            {FontType::KingthingsShadowed, "A", 35.0f, 35.0f, 36.0f, 0.0f,
             64.03409f, 65.86364f, 0.0f},
            {FontType::KingthingsShadowed, "u", 35.0f, 30.0f, 29.0f, 8.0f,
             54.88636f, 53.05682f, 14.63636f},
            // tahoma_bold_small: capBaseline 16; 'A' w17 h18; 'u' w14 h15 top 3.
            {FontType::TahomaBoldSmall, "A", 22.0f, 17.0f, 18.0f, 0.0f,
             19.55f, 20.7f, 0.0f},
            {FontType::TahomaBoldSmall, "u", 22.0f, 14.0f, 15.0f, 3.0f,
             16.1f, 17.25f, 3.45f},
            // daedric_font: capBaseline 44; 'A' w25 h50; 'M' w27 h47 top 1.
            {FontType::Daedric, "A", 55.0f, 25.0f, 50.0f, 0.0f,
             71.875f, 143.75f, 0.0f},
            {FontType::Daedric, "M", 55.0f, 27.0f, 47.0f, 1.0f,
             77.625f, 135.125f, 2.875f},
            // handwritten: capBaseline 34; 'A' w34 h32 top 5; 'u' w16 h25 top 12.
            {FontType::Handwritten, "A", 57.0f, 34.0f, 32.0f, 5.0f,
             101.30455f, 95.34545f, 14.89773f},
            {FontType::Handwritten, "u", 57.0f, 16.0f, 25.0f, 12.0f,
             47.67273f, 74.48864f, 35.75455f},
        };
        oblivion::ui::GlyphMetricSource roboto;
        roboto.usable = true;
        roboto.bearingX = 1.0f;
        roboto.width = 17.0f;
        roboto.height = 23.0f;
        roboto.topOffset = 9.0f;
        bool allPinsOk = true;
        std::string pinFailure;
        for (const FacePin& pin : pins) {
            oblivion::ui::GlyphMetricSource face;
            face.usable = true;
            face.bearingX = 0.0f;  // loader tightens cells to bearing_x 0
            face.width = pin.width;
            face.height = pin.height;
            face.topOffset = pin.topOffset;
            face.atlasFontSize = pin.atlasFontSize;
            const oblivion::ui::GlyphMetrics m =
                oblivion::ui::resolveGlyphMetrics(pin.face, face, roboto, 1.0f, mult);
            const bool ok = approx(m.bearingX, 0.0f) &&
                            approx(m.width, pin.expectedWidth) &&
                            approx(m.height, pin.expectedHeight) &&
                            approx(m.offsetY, pin.expectedOffset);
            if (!ok) {
                allPinsOk = false;
                pinFailure = std::string(pin.glyph) + " got width=" +
                             std::to_string(m.width) + " height=" +
                             std::to_string(m.height) + " offsetY=" +
                             std::to_string(m.offsetY);
                break;
            }
        }
        record("Oblivion face glyph metrics match .fnt pins", allPinsOk,
               allPinsOk ? "10 face/glyph pins OK" : pinFailure);

        // A nonzero face bearingX is scaled by the face factor (handwritten 'A'
        // record left side bearing is -4, though the loader folds it into advance).
        {
            oblivion::ui::GlyphMetricSource face;
            face.usable = true;
            face.bearingX = -4.0f;
            face.width = 34.0f;
            face.height = 32.0f;
            face.topOffset = 5.0f;
            face.atlasFontSize = 57.0f;
            const oblivion::ui::GlyphMetrics m = oblivion::ui::resolveGlyphMetrics(
                FontType::Handwritten, face, roboto, 1.0f, mult);
            const bool ok = approx(m.bearingX, -11.91818f);
            record("Oblivion face bearingX scales by face factor", ok,
                   "bearingX=" + std::to_string(m.bearingX));
        }

        // Unknown/unloaded faces fall back to Roboto metrics, never zero.
        {
            oblivion::ui::GlyphMetricSource face;
            face.usable = true;
            face.width = 25.0f;
            face.height = 50.0f;
            face.topOffset = 1.0f;
            face.atlasFontSize = 55.0f;
            const auto checkFallback = [&](const char* name, FontType active,
                                           const oblivion::ui::GlyphMetricSource& src) {
                const oblivion::ui::GlyphMetrics m =
                    oblivion::ui::resolveGlyphMetrics(active, src, roboto, 2.0f, mult);
                const bool ok = approx(m.bearingX, 1.0f) &&
                                approx(m.width, 34.0f) &&
                                approx(m.height, 46.0f) &&
                                approx(m.offsetY, 18.0f);
                record(name, ok,
                       "bearingX=" + std::to_string(m.bearingX) +
                           " width=" + std::to_string(m.width) +
                           " height=" + std::to_string(m.height) +
                           " offsetY=" + std::to_string(m.offsetY));
            };
            checkFallback("invalid FontType falls back to Roboto",
                          static_cast<FontType>(99), face);
            oblivion::ui::GlyphMetricSource unloadedFace;
            checkFallback("unloaded face falls back to Roboto", FontType::Daedric,
                          unloadedFace);
            oblivion::ui::GlyphMetricSource zeroSizeFace = face;
            zeroSizeFace.atlasFontSize = 0.0f;
            checkFallback("face with zero atlas size falls back to Roboto",
                          FontType::Daedric, zeroSizeFace);
        }

        // When neither source is usable the nominal Roboto cell keeps height and
        // offsetY non-zero (FONT_SIZE * scale = 64 at scale 2), so centering does
        // not collapse.
        {
            oblivion::ui::GlyphMetricSource none;
            const oblivion::ui::GlyphMetrics m = oblivion::ui::resolveGlyphMetrics(
                FontType::TahomaBoldSmall, none, none, 2.0f, mult);
            const bool ok = approx(m.bearingX, 0.0f) && approx(m.width, 0.0f) &&
                            approx(m.height, 64.0f) && approx(m.offsetY, 64.0f);
            record("nominal fallback cell is non-zero", ok,
                   "height=" + std::to_string(m.height) +
                       " offsetY=" + std::to_string(m.offsetY));
        }
    }

    // #262: inventory item-name wrap pins against the shared text_wrap
    // algorithm (host stub measures 8 px per UTF-8 byte at scale 1; no ellipsis
    // and hard codepoint splits keep the XML wraplines=2 canon).
    {
        TextRenderer renderer;
        const auto wordLines =
            text_wrap::wrapText(&renderer, "Leather Helm", 80.0f, 1.0f, 2);
        const bool wordOk = wordLines.size() == 2 &&
                            wordLines[0] == "Leather" &&
                            wordLines[1] == "Helm";
        record("wrap space candidate splits Leather Helm", wordOk,
               "lines=" + std::to_string(wordLines.size()));

        const auto cjkLines =
            text_wrap::wrapText(&renderer, "日本語アイテム名", 72.0f, 1.0f, 2);
        const bool cjkOk = cjkLines.size() == 2 &&
                           cjkLines[0] == "日本語-" &&
                           cjkLines[1] == "アイテ-";
        record("wrap CJK breaks by codepoint and stops at wraplines", cjkOk,
               "lines=" + std::to_string(cjkLines.size()));

        const auto cappedLines =
            text_wrap::wrapText(&renderer, "abcdefghij", 16.0f, 1.0f, 2);
        const bool cappedOk = cappedLines.size() == 2 &&
                              cappedLines[0] == "ab-" &&
                              cappedLines[1] == "cd-";
        record("wrap drops lines past maxLines without ellipsis", cappedOk,
               "lines=" + std::to_string(cappedLines.size()));

        const auto allLines =
            text_wrap::wrapText(&renderer, "abcdefghij", 16.0f, 1.0f, 0);
        const bool allOk = allLines.size() == 5 && allLines[4] == "ij";
        record("wrap keeps all lines when maxLines is zero", allOk,
               "lines=" + std::to_string(allLines.size()));
    }

    return getFailCount() == 0;
}

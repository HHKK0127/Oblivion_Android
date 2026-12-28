#include "race_sex_panel.h"

#include "../engine/texture_loader.h"
#include "menu_text_component.h"
#include "ui_button.h"
#include "ui_component.h"
#include "ui_slider.h"
#include "ui_toggle.h"

#include <array>
#include <glm/glm.hpp>
#include <memory>

// Device-only: turns the built descriptors into live widgets and lays them out.
// Kept in its own translation unit so the host suite (which links
// race_sex_panel.cpp but not this file) stays free of the GL / TextRenderer /
// UISystem stack. This mirrors the menu_ui_builder (descriptor, host-testable)
// vs menu_ui_instantiator (device-only) split.
//
// Element identity is by id (spec §0); the widget is presentation only.

namespace {

// #230: the Toggle/Slider row label colour is the engine default RGB(117,59,33).
// Source: RE_EXE_REPORT.md:2174; TileText vtable 0xA6AEC4 slot+4 = FUN_00592250
// (v664 訂正 - the default is NOT white; FUN_00581CC0 is the cursor). Canon, not
// a preference: the original draws medium brown ink on the parchment
// race_background (#229) at ~7.19:1 (centre) / 3.00:1 (corners). This replaced
// COLOR_PARCHMENT (0.72,0.64,0.49), which was borrowed from title_screen.h and
// was an eyeball estimate with no spec basis (opencode-parchment-provenance-20261203).
// (const, not constexpr: glm::vec4 is not a literal type.)
const glm::vec4 kLabelColor(0.459f, 0.231f, 0.129f, 1.0f);  // RGB(117,59,33)

// Set the text scale on whichever label-bearing widget this is. Both setters are
// inline on their classes, so the dynamic_cast only needs the headers (no link
// dependency on ui_button.cpp / menu_text_component.cpp).
void setWidgetScale(UIComponent* widget, float scale) {
    if (auto* button = dynamic_cast<UIButton*>(widget)) {
        button->setLabelScale(scale);
    } else if (auto* text = dynamic_cast<oblivion::ui::MenuTextComponent*>(widget)) {
        text->setTextScale(scale);
    }
}

// #8 stage 1: the canon slider track is race_template_slider_bar =
// \Menus\Shared\horizontal_scrollbar_line.dds (race_sex_menu.xml L624, include
// horiz_floating_scroll.xml). Loaded ONCE per process; a zero id leaves the
// slider on its coloured-quad fallback (the #235 arrow pattern).
unsigned int sliderTrackTexture() {
    static const unsigned int id = TextureLoader::loadTextureFromAsset(
        "textures/ui/menus/shared__horizontal_scrollbar_line.png");
    return id;
}

}  // namespace

void RaceSexPanel::instantiate(TextRenderer* text_renderer) {
    // Idempotent: drop any widgets from a previous call before rebuilding, so a
    // re-open (which may call this again) never doubles the children.
    for (Element& e : elements_) {
        if (e.widget) {
            removeChild(e.widget);
            e.widget.reset();
        }
    }

    // #235: the index-cycler arrows are the shared_arrow_left/right art, extracted
    // to PNG (128x64, the arrow itself in the top-left 121x36). Load ONCE per
    // process; a zero id leaves the widget on the coloured-quad fallback.
    static const unsigned int arrowTexLeft =
        TextureLoader::loadTextureFromAsset("textures/ui/menus/shared__shared_arrow_left.png");
    static const unsigned int arrowTexRight =
        TextureLoader::loadTextureFromAsset("textures/ui/menus/shared__shared_arrow_right.png");

    // #8 stage 4: the canon toggle row markers (v676 section 4):
    // race_template_toggle_marker = dialog_selection_full.dds (2048x64 atlas,
    // painted left 1053px) and race_template_toggle_marker_2 =
    // dialog_selection_cut.dds (128x64, painted left 104px). Loaded ONCE per
    // process; a zero id leaves the widgets with no marker.
    static const unsigned int toggleMarkerFull = TextureLoader::loadTextureFromAsset(
        "textures/ui/menus/dialog__dialog_selection_full.png");
    static const unsigned int toggleMarkerCut = TextureLoader::loadTextureFromAsset(
        "textures/ui/menus/dialog__dialog_selection_cut.png");

    // #234 item 3: the chargen button row's canon feedback is
    // race_template_button_marker = Menus\Shared\dialog_selection_full.dds
    // (race_sex_menu.xml L360-394), extracted to PNG (2048x64, painted in the
    // left 1053 px). Load ONCE per process; UIButton draws it as the press
    // marker, and a zero id leaves the row blank (canon - no coloured-quad
    // fallback, the opposite of the #235 arrow fallback).
    static const unsigned int buttonMarkerTex = TextureLoader::loadTextureFromAsset(
        "textures/ui/menus/dialog__dialog_selection_full.png");

    // #234 item 3 (Done): the Done row's hover is button_long_on
    // (Menus\Shared\shared_button_long_on.dds), NOT the row marker (v702/v705).
    // 256x64 atlas, painted top-left 176x51 (v706).
    static const unsigned int doneHoverTex = TextureLoader::loadTextureFromAsset(
        "textures/ui/menus/shared__shared_button_long_on.png");

    for (Element& e : elements_) {
        std::shared_ptr<UIComponent> widget;
        switch (e.type) {
            case ElemType::Button: {
                auto button = std::make_shared<UIButton>(e.label);
                button->setLabel(e.label);
                button->setTextRenderer(text_renderer);
                // #367: the button row's TileText uses the engine default ink
                // (RGB 117,59,33, #230) like the toggle/slider labels. UIButton's
                // default white label washed out on the parchment once the
                // title's plain outline stopped leaking into chargen.
                button->setLabelColor(glm::vec3(kLabelColor.x, kLabelColor.y, kLabelColor.z));
                // #234 item 3: blank row + press marker (the touch substitute for
                // the original's hover marker). The marker geometry is canvas px,
                // so hand the button the row's layout scale.
                button->setMarkerTexture(buttonMarkerTex);
                button->setMarkerScale(layoutScale());
                widget = button;
                break;
            }
            case ElemType::Text: {
                auto text =
                    std::make_shared<oblivion::ui::MenuTextComponent>(e.label, text_renderer);
                text->setText(e.label);
                widget = text;
                break;
            }
            case ElemType::Toggle: {
                auto toggle = std::make_shared<UIToggle>(e.label);
                toggle->setLabel(e.label);
                toggle->setChecked(e.checked);
                // #225: the XML toggle template's arrows (race_sex_menu.xml L473/L508):
                // left x=0, right x=parent.width-121, both y=35 h=36 w=124/121. The
                // template is authored in canvas px, so scale to device px here. This is
                // the per-instance override: UIToggle's default formula stays untouched
                // for every other screen.
                const float arrowScale = layoutScale();
                toggle->setArrowGeometry(124.0f * arrowScale, 121.0f * arrowScale,
                                         36.0f * arrowScale, 35.0f * arrowScale);
                // #235: texture the arrows (falls back to quads if a load failed).
                toggle->setArrowTextures(arrowTexLeft, arrowTexRight);
                // #8 stage 4: canon row markers drawn while the row is pressed.
                toggle->setMarkerTextures(toggleMarkerFull, toggleMarkerCut);
                toggle->setMarkerScale(arrowScale);
                widget = toggle;
                break;
            }
            case ElemType::Slider: {
                auto slider = std::make_shared<UISlider>(e.label);
                slider->setLabel(e.label);
                slider->setRange(e.min, e.max, e.step, e.jump);
                slider->setValue(e.value);
                widget = slider;
                break;
            }
        }
        e.widget = widget;
        if (widget) {
            // Every UIComponent starts with initialized == false and
            // UIComponent::render() early-returns in that state, so widgets must be
            // initialized explicitly (title_screen.cpp:222 / launcher_screen.cpp:111
            // do the same for their buttons).
            widget->initialize();
            addChild(widget);
        }
        // #217 A: the XML gives Toggle/Slider rows a label <text> child of the row <rect>
        // (offset (0,0), left justified). The XML <font> value is 3, which is
        // Tahoma_Bold_Small (sFontFile_3), NOT TextRenderer::FontType value 3: the two
        // numberings differ (xmlFontToFontType in menu_ui_builder.cpp:53-62 maps XML 3 ->
        // FontType::TahomaBoldSmall(5); XML 2 -> KingthingsShadowed(3)). Button rows draw
        // their own label, so only these two types get one. It is not pushed into
        // elements_, so rowOfElement()/hitTest() never see it.
        if (widget && (e.type == ElemType::Toggle || e.type == ElemType::Slider)) {
            auto label =
                std::make_shared<oblivion::ui::MenuTextComponent>(e.label, text_renderer);
            label->setText(e.label);
            label->setFont(FontType::TahomaBoldSmall);  // XML font 3
            label->setJustify("left");  // XML has no <justify>; the default anchor is left
            label->setTextColor(kLabelColor);
            label->initialize();
            e.label_widget = label;
            // Deliberately NOT addChild(): RaceSexPanel::render() draws the index-cycler
            // arrows/marker after UIPanel::render(), so a child label would sit under the
            // left arrow (the XML puts the label at the row origin (0,0), the same x as the
            // arrow). Rendering it after the arrows keeps it visible at the authored spot.
        }
        // #8 stage 3: Toggle rows also carry the value text (race_template_toggle_value,
        // user6; v677): centre-justified at x = parent.width/2, y = (93 - h)/2 + 5 (canvas
        // px). Drawn after the arrows like the label, and kept out of elements_ so hit
        // testing never sees it.
        if (widget && e.type == ElemType::Toggle) {
            auto value =
                std::make_shared<oblivion::ui::MenuTextComponent>(e.label, text_renderer);
            value->setFont(FontType::TahomaBoldSmall);  // XML has no <font> on the value
            value->setJustify("center");
            value->setTextColor(kLabelColor);
            value->initialize();
            e.value_widget = value;
        }
    }

    // #003 [推測]: Age row numeric label. The original shows no value text on a
    // slider (v676/v677), so this is a touch substitute and is NOT pushed into
    // elements_ (rowOfElement/hitTest must not see it). Drawn after the row
    // labels, like them, so the arrows cannot cover it.
    if (!age_value_widget_) {
        auto age = std::make_shared<oblivion::ui::MenuTextComponent>("AgeValue", text_renderer);
        age->setFont(FontType::TahomaBoldSmall);
        age->setJustify("right");
        age->setTextColor(kLabelColor);
        age->initialize();
        age_value_widget_ = age;
    }
    // The pane-external controls (spec §9.3) have no descriptor; give them plain
    // placeholder widgets so they pass through the same layout transform. Their
    // final art (button_long.xml / vertical_scroll.xml) is a later step.
    if (!done_widget_) {
        auto done = std::make_shared<UIButton>("RaceDone");
        done->setLabel("Done");
        done->setTextRenderer(text_renderer);
        // #234 item 3 (Done): NOT a marker row. The original button_long's hover
        // is the button_long_on texture, 176x51 canvas, unclipped (it spills 7
        // canvas px below the 44-tall button). v702/v705/v706.
        done->setHoverOverlay(doneHoverTex, 176.0f, 51.0f);
        done->setHoverOverlayScale(layoutScale());
        done->initialize();
        done_widget_ = done;
        addChild(done_widget_);
    }
    if (!scroll_bar_widget_) {
        auto bar = std::make_shared<UIComponent>("RaceScrollBar");
        bar->setBackgroundColor(glm::vec4(0.55f, 0.55f, 0.60f, 0.6f));
        bar->initialize();
        scroll_bar_widget_ = bar;
        addChild(scroll_bar_widget_);
    }
    // §10.1 race_name (id 10): the name label. Text is filled from the player
    // name in applyLayout().
    if (!name_widget_) {
        auto label =
            std::make_shared<oblivion::ui::MenuTextComponent>("RaceName", text_renderer);
        label->setJustify("center");
        label->initialize();
        name_widget_ = label;
        addChild(name_widget_);
    }

    // The chargen menu is a game screen, not a desktop window: no title bar and
    // no close button (spec §9.5).
    setTitleBarHeight(0.0f);
    setCloseButtonVisible(false);

    // #229: race_background (generic_background.xml) is a 9-slice of the same
    // Menus\GenericBackground art the Options menus draw. Load it ONCE here (never
    // per frame) and hand the ids to the panel. If ANY slice is missing the panel
    // keeps UIPanel's solid fill as the fallback and stays opaque, so a device
    // without the texture degrades to the old look instead of a blank panel.
    {
        const std::string dir = "textures/ui/menus/";
        const char* const names[9] = {
            "genericbackground__center_background.png",   // 0 centre
            "genericbackground__edge_top.png",            // 1 top
            "genericbackground__edge_bottom.png",         // 2 bottom
            "genericbackground__edge_left.png",           // 3 left
            "genericbackground__edge_right.png",          // 4 right
            "genericbackground__top_left_corner.png",     // 5 top-left
            "genericbackground__top_right_corner.png",    // 6 top-right
            "genericbackground__bottom_left_corner.png",  // 7 bottom-left
            "genericbackground__bottom_right_corner.png", // 8 bottom-right
        };
        std::array<unsigned int, 9> slices{};
        bool ok = true;
        for (int i = 0; i < 9; ++i) {
            slices[i] = TextureLoader::loadTextureFromAsset(dir + names[i]);
            if (slices[i] == 0) ok = false;
        }
        setBackgroundSlices(ok ? slices : std::array<unsigned int, 9>{});
        // Transparent ONLY once the texture is in place; otherwise keep UIPanel's
        // default solid fill (the same value) so the fallback is the old look.
        setBackgroundColor(ok ? glm::vec4(0.0f, 0.0f, 0.0f, 0.0f)
                              : glm::vec4(0.1f, 0.1f, 0.12f, 0.9f));
    }

    // Page switches and scroll changes go through setScrollRows/handleClick, which
    // call this hook to re-place and re-cull the widgets (spec §9.7).
    setOnLayoutChanged([this]() { applyLayout(); });

    // belt and braces: addChild() also propagates the parent's screen size to every child
    // (#222), so this is a second copy of the same value. Kept because the panel sets its
    // own size explicitly and a child added outside addChild() would still be covered.
    // #217: before #222 the widgets created above kept UIComponent's default 1920x1080 and
    // every quad (button background, toggle box, slider track) was drawn scaled by
    // actual/default while the text, which goes through TextRenderer, stayed put.
    onScreenResize(screenWidth, screenHeight);

    applyLayout();
}

void RaceSexPanel::applyLayout() {
    // The panel itself is fixed at the device origin and spans the screen; its
    // children then carry absolute (device) coordinates, so the parent offset
    // getAbsolutePosition() adds is (0,0) and does not double-count.
    setPosition(0.0f, 0.0f);
    setSize(static_cast<float>(screenWidth), static_cast<float>(screenHeight));

    const float s = layoutScale();
    for (Element& e : elements_) {
        if (!e.widget) continue;
        const int row = rowOfElement(e.id);
        if (row < 0) continue;
        const RectF r = itemRectDevice(e.page_slot, row);
        e.widget->setPosition(r.x, r.y);
        e.widget->setSize(r.w, r.h);
        e.widget->setVisible(isElementVisible(e.page_slot, row));
        setWidgetScale(e.widget.get(), s);
        // #8 stage 1: opt the slider into the canon track (setCanonTrack seam).
        // The canon rect is canvas px, so hand over the canvas->device scale here,
        // where layoutScale() is known for this screen.
        if (auto* slider = dynamic_cast<UISlider*>(e.widget.get())) {
            slider->setCanonTrack(sliderTrackTexture(), s);
        }
        // #8 stage 4: marker geometry is canvas px too; keep its scale in sync
        // with the current screen layout.
        if (auto* toggle = dynamic_cast<UIToggle*>(e.widget.get())) {
            toggle->setMarkerScale(s);
        }
        // #217 A: the label sits at the row rect's origin (XML offset (0, 0)), so it
        // shares the row's rect and visibility.
        if (e.label_widget) {
            e.label_widget->setPosition(r.x, r.y);
            e.label_widget->setSize(r.w, r.h);
            e.label_widget->setVisible(isElementVisible(e.page_slot, row));
            setWidgetScale(e.label_widget.get(), s);
        }
        // #8 stage 3: the value text (user6) is centre-justified at the row centre with
        // y = (parent.height - me.height)/2 + 5 canvas px (v677). MenuTextComponent centres
        // on the widget's x, so place the widget at the row centre.
        if (e.value_widget) {
            e.value_widget->setPosition(r.x + r.w * 0.5f,
                                        r.y + ((ROW_HEIGHT - 22.0f) * 0.5f + 5.0f) * s);
            e.value_widget->setSize(r.w, 22.0f * s);  // font 3 em size (v662b)
            e.value_widget->setVisible(isElementVisible(e.page_slot, row));
            setWidgetScale(e.value_widget.get(), s);
            if (auto* text =
                    dynamic_cast<oblivion::ui::MenuTextComponent*>(e.value_widget.get())) {
                text->setText(toggleValueText(e.id));
            }
        }
        // §10.4: the race toggle shows the selected race name; the description
        // text shows the selected race's description.
        if (e.id == AGE_SLIDER_ID && age_value_widget_) {
            // Right-justified at the row edge: a two-digit value must not clip at
            // the right end (the label anchor is the rect right edge, minus margin).
            age_value_widget_->setPosition(r.x + r.w - 10.0f * s, r.y);
            age_value_widget_->setSize(r.w * 0.28f, r.h);
            age_value_widget_->setVisible(isElementVisible(e.page_slot, row));
            setWidgetScale(age_value_widget_.get(), s);
            if (auto* text = dynamic_cast<oblivion::ui::MenuTextComponent*>(age_value_widget_.get())) {
                text->setText(std::to_string(ageNumber(e.value)));
            }
        }
        if (e.id == RACE_TOGGLE_ID) {
            if (auto* toggle = dynamic_cast<UIToggle*>(e.widget.get())) {
                toggle->setLabel(selectedRaceName());
            }
        } else if (e.id == RACE_DESC_ID) {
            if (auto* text = dynamic_cast<oblivion::ui::MenuTextComponent*>(e.widget.get())) {
                text->setText(selectedRaceDescription());
            }
        }
    }

    if (done_widget_) {
        const RectF r = doneRectDevice();
        done_widget_->setPosition(r.x, r.y);
        done_widget_->setSize(r.w, r.h);
        done_widget_->setVisible(true);
    }
    if (scroll_bar_widget_) {
        const RectF r = scrollBarRectDevice();
        scroll_bar_widget_->setPosition(r.x, r.y);
        scroll_bar_widget_->setSize(r.w, r.h);
        // §9.2: the scroll bar only exists when the page overflows the window.
        scroll_bar_widget_->setVisible(itemCount(current_page_) > SCROLL_VISIBLE);
    }
    if (name_widget_) {
        // §10.1: race_name is centre-justified, so MenuTextComponent centres the
        // text on the widget's x. Place the widget at the rect's CENTRE (the rect
        // itself is only for hitTest), or the text sits at the rect's left edge.
        const RectF r = nameRectDevice();
        name_widget_->setPosition(r.x + r.w * 0.5f, r.y);
        name_widget_->setSize(r.w, r.h);
        name_widget_->setVisible(true);
        setWidgetScale(name_widget_.get(), s);
        if (auto* text = dynamic_cast<oblivion::ui::MenuTextComponent*>(name_widget_.get())) {
            // §10.1: while the field is armed the original draws a caret at the
            // cursor (FUN_00580120 inserts 0x7F/0x7C); the port has no cursor
            // position, so it shows the caret at the end. The width clamp
            // measures player_name_ without the caret (see NAME_MAX_WIDTH).
            text->setText(nameDisplayText(player_name_, name_input_active_));
        }
    }
}

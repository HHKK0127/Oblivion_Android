#pragma once

// #261 1b: BookMenu traits UIBookReader evaluates from menus/book_menu.xml.
//
// The original evaluates the book text tiles' <wrapwidth> and <font> through
// the menu XML expression evaluator after BookMenu::Open writes the runtime
// traits: user0 = 1.0 when BOOK DATA bit0 (Scroll) is set, 2.0 when clear
// (0x59604d / 0x5960a5, tmp/re/v881). book_menu.xml's <user4> starts with
// <copy>260</copy>, but <onlyifnot src="me()" trait="user0"/> zeroes the
// accumulator for both 1.0 and 2.0 (non-zero is true), so both evaluate to
// 510. Leaving user0 at the XML default (false = 0) would keep 260 and add
// 510 -> 770 (the negative control in the host tests). The scroll text tile
// subtracts 20 in its own <wrapwidth> expression (510 - 20 = 490).
//
// The fallback values are only used when menus/book_menu.xml cannot be loaded
// or parsed (missing game asset); they equal the retail XML's evaluated values.
//
// #268: BookMenu.user8 is the page-turn clicksound id (book_menu.xml:23
// <user8> 5 </user8>, copied into <clicksound> by book_prev/book_next and read
// by the scrollwheel handler; tmp/re/v918_pageturn_sound.md). The trait is
// optional here: when absent the sound id is 0 (silent), never an error.
// Resolving a sound id to an ESM/SOUN record stays outside this header; the
// port only maps the confirmed id 5 (UIMenuTabs, tmp/re/v970_sound_paths.md).

#include "menu_xml_interpreter.h"

#include <string>

namespace oblivion::ui {

struct BookMenuTraits {
    bool ok = false;
    float page_width = 510.0f;   // BookMenu.user4
    float wrap_width = 510.0f;   // text tile <wrapwidth> (book 510 / scroll 490)
    int font_index = 1;          // text tile <font> (1-based XML font index)
    int click_sound_id = 0;      // BookMenu.user8 clicksound (0 = silent; optional)
    std::string error;
};

inline constexpr float kBookMenuFallbackPageWidth = 510.0f;
inline constexpr float kBookMenuFallbackScrollWrapWidth = 490.0f;
inline constexpr int kBookMenuFallbackFontIndex = 1;

// #268 canon (tmp/re/v918_pageturn_sound.md, tmp/re/v970_sound_paths.md):
// clicksound id 5 -> dispatcher 0x57de50 jump table index 4 -> SOUN UIMenuTabs
// (FNAM fx\ui\menu\tabs\). The original enumerates the directory's 3 *.wav and
// chooses one with rand() % count (0x6a9d86). Only id 5 is confirmed; id 0 and
// unknown ids play nothing.
// Pure helper only: no AudioManager/OpenAL/ESM dependency. The returned
// variant 0..2 selects the dedicated Android SoundPool sample loaded from
// assets/audio/sounds/ui/menu/tabs/ui_menu_tab_01..03.wav.
inline constexpr int kBookClickSoundTabsId = 5;
inline constexpr int kBookClickSoundTabsVariants = 3;

// Normalizes an injected random index to 0..2 for confirmed sound id 5.
// Returns -1 for silent/unmapped ids (including 0); negative and large
// random values wrap into range.
inline int bookPageTurnVariant(int sound_id, int random_index) {
    if (sound_id != kBookClickSoundTabsId) return -1;
    const int n = kBookClickSoundTabsVariants;
    return ((random_index % n) + n) % n;
}

inline const ResolvedWidget* findResolvedWidgetByName(const ResolvedWidget& widget,
                                                      const std::string& name) {
    if (widget.name == name) return &widget;
    for (const ResolvedWidget& child : widget.children) {
        if (const ResolvedWidget* found = findResolvedWidgetByName(child, name)) {
            return found;
        }
    }
    return nullptr;
}

inline BookMenuTraits resolveBookMenuTraits(const std::string& xml, bool is_scroll) {
    BookMenuTraits out;
    MenuDef def;
    if (!MenuXmlInterpreter::buildMenuDef(xml, def, out.error)) return out;
    MenuEvalContext ctx;
    ctx.screen_width = 1280.0f;
    ctx.screen_height = 960.0f;
    ctx.menu_trait_overrides["user0"] = EvalValue::makeNumber(is_scroll ? 1.0f : 2.0f);
    const ResolvedMenu menu = MenuXmlInterpreter::resolveMenu(def, ctx);

    const char* text_name = is_scroll ? "book_scroll_text" : "book_page_1_text";
    const ResolvedWidget* text = nullptr;
    for (const ResolvedWidget& widget : menu.widgets) {
        text = findResolvedWidgetByName(widget, text_name);
        if (text) break;
    }
    if (!text) {
        out.error = std::string("text widget not found: ") + text_name;
        return out;
    }
    const auto user4 = menu.traits.find("user4");
    const auto wrap = text->traits.find("wrapwidth");
    const auto font = text->traits.find("font");
    if (user4 == menu.traits.end() || wrap == text->traits.end() ||
        font == text->traits.end()) {
        out.error = "book_menu.xml is missing user4 / wrapwidth / font";
        return out;
    }
    out.page_width = user4->second.toNumber();
    out.wrap_width = wrap->second.toNumber();
    out.font_index = static_cast<int>(font->second.toNumber());
    if (out.page_width <= 0.0f || out.wrap_width <= 0.0f || out.font_index < 1 ||
        out.font_index > 5) {
        out.error = "book_menu.xml evaluated out of range";
        return out;
    }
    // #268: user8 is optional; missing keeps the default 0 (silent).
    const auto user8 = menu.traits.find("user8");
    if (user8 != menu.traits.end()) {
        out.click_sound_id = static_cast<int>(user8->second.toNumber());
    }
    out.ok = true;
    return out;
}

}  // namespace oblivion::ui

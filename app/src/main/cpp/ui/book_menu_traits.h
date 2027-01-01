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

#include "menu_xml_interpreter.h"

#include <string>

namespace oblivion::ui {

struct BookMenuTraits {
    bool ok = false;
    float page_width = 510.0f;   // BookMenu.user4
    float wrap_width = 510.0f;   // text tile <wrapwidth> (book 510 / scroll 490)
    int font_index = 1;          // text tile <font> (1-based XML font index)
    std::string error;
};

inline constexpr float kBookMenuFallbackPageWidth = 510.0f;
inline constexpr float kBookMenuFallbackScrollWrapWidth = 490.0f;
inline constexpr int kBookMenuFallbackFontIndex = 1;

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
    out.ok = true;
    return out;
}

}  // namespace oblivion::ui

#include "ui_book_reader.h"
#include "font_metrics.h"
#include "../audio/jni_audio_bridge.h"
#include "menu_ui_builder.h"
#include "placeholder_assets.h"
#include "ui_draw_helper.h"
#include "book_image_token.h"
#include "book_image_uv.h"
#include <GLES3/gl3.h>
#include <android/log.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <sstream>

#ifndef LOG_TAG
#define LOG_TAG "UIBookReader"
#endif
#ifndef LOGI
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#endif

namespace {

// Temporary stage-0 diagnostic: first n codepoints as %04X, space separated.
std::string hexCps(const std::string& s, size_t n = 40) {
    std::string out;
    char buf[8];
    size_t k = 0;
    for (size_t i = 0; i < s.size() && k < n; ) {
        const unsigned char c = static_cast<unsigned char>(s[i]);
        unsigned int cp = c;
        size_t len = 1;
        if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; len = 2; }
        else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; len = 3; }
        else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; len = 4; }
        for (size_t j = 1; j < len && i + j < s.size(); ++j) {
            cp = (cp << 6) | (static_cast<unsigned char>(s[i + j]) & 0x3F);
        }
        std::snprintf(buf, sizeof(buf), "%04X", cp);
        if (!out.empty()) out += ' ';
        out += buf;
        ++k;
        i += len;
    }
    return out;
}

// book_menu.xml geometry. XML lengths live in the 1280x960 menu canvas, so the
// drawn size is the XML value times min(screenW/1280, screenH/960).
constexpr float kMenuCanvasWidth = 1280.0f;
constexpr float kMenuCanvasHeight = 960.0f;
// #261 1b: page width (BookMenu.user4) and wrap width come from
// menus/book_menu.xml through book_menu_traits.h, no fixed width here.
constexpr float kBookWindowX = 45.0f;         // book_page_1_window <x>
constexpr float kBookWindowY = 45.0f;         // book_page_1_window <y>
constexpr float kBookWindowHeightXml = 600.0f; // book_page_1_window <height>
constexpr float kBookRightWindowX = 600.0f;    // book_page_2 <x>
constexpr float kBookSpreadWidthXml = 1065.0f; // x45..1110 (45 + 1065)
constexpr float kBookFooterYXml = 765.0f;      // num/prev/next <y>
constexpr float kBookNum1X = 300.0f;           // book_page_1_num <x>
constexpr float kBookNum2X = 850.0f;           // book_page_2_num <x>
constexpr float kBookPrevRightXml = 553.0f;    // book_prev right edge = x + width
constexpr float kBookNextX = 600.0f;           // book_next <x>
constexpr float kBookTakeX = 50.0f;            // book_take <x>, grows right
constexpr float kBookExitX = 1110.0f;          // book_exit right edge, grows left
constexpr float kBookButtonH = 44.0f;          // button_short <height>
constexpr float kBookButtonTextScale = 0.8f;   // label scale used for draw+measure
constexpr float kBookBgWidthXml = 1152.0f;     // book_background <width>
constexpr float kBookBgHeightXml = 856.0f;     // book_background <height>
// book_menu.xml 285..475 book_background_scroll (#261.008). All values are in
// the same 1280x960 menu canvas as the book geometry.
constexpr float kScrollPaperWidthXml = 990.0f;       // book_background_scroll <width>
constexpr float kScrollPaperHeightXml = 740.0f;      // <height>
constexpr float kScrollRollerHeightXml = 148.0f;     // book_scroll_roller <height> (:313)
constexpr float kScrollRollerYXml = 739.0f;          // parent.height - 1
constexpr float kScrollWindowX = 115.0f;             // book_scroll_window <x>
constexpr float kScrollWindowY = 156.0f;             // book_scroll_window <y>
constexpr float kScrollWindowWidthXml = 530.0f;      // BookMenu.user4 + 20
constexpr float kScrollWindowHeightXml = 623.0f;     // roller.y - 116
constexpr float kScrollTextX = 10.0f;                // book_scroll_text <x>
constexpr float kScrollBarX = 562.0f;                // window.width + 32, inside window
constexpr float kScrollBarY = 32.0f;                 // inside window
constexpr float kScrollBarWidthXml = 20.0f;          // vertical_scroll.xml:7
constexpr float kScrollBarHeightXml = 543.0f;        // window.height - 80
constexpr float kScrollMarkerHeightXml = 42.0f;      // vertical_scroll.xml:115
constexpr float kScrollMarkerTrackXml = 501.0f;      // bar.height - marker.height = 543 - 42
constexpr float kScrollStepXml = 35.0f;              // bar.user3
constexpr float kScrollJumpXml = 588.0f;             // bar.user4 = window.height - 35
constexpr float kScrollTakeX = 50.0f;                // book_scroll_take <x>
constexpr float kScrollExitX = 845.0f;               // book_scroll_exit <x>
constexpr float kScrollButtonYXml = 811.0f;          // roller.y + 72
constexpr float kScrollMaxPadXml = 30.0f;            // user2 = text.height - window.height + 30
// scroll_background.dds is 1024x1024 DXT5 (menus bucket); the menu image uses
// the top-left 1:1 crop of the tag size (990x740), like book_background.
constexpr float kScrollPaperCanvasPx = 1024.0f;
constexpr float kScrollPaperUvMaxU = kScrollPaperWidthXml / kScrollPaperCanvasPx;
constexpr float kScrollPaperUvMaxV = kScrollPaperHeightXml / kScrollPaperCanvasPx;

// Oblivion book bodies carry HTML-like markup (<font>, <DIV>, <br>, <IMG>).
// The panel renders plain text, so tags are stripped and <br>/<p> become
// line breaks.
// Per-book <IMG> census (#271). images = tags found, resolved = DDS header
// read, fallback = the [推測] width was used. Logged once per open.
struct ImageStats {
    int images = 0;
    int resolved = 0;      // DDS header read (rendering only)
    int unresolved = 0;    // DDS missing/bad: rendering only, layout is unaffected
    int fallback = 0;      // no usable WIDTH attribute: 200 design px placeholder
    // #271 landmarks (v904): a reserved width over the 510 column and a height
    // at or above 680 - 35 + 1 (646) are the cases where the models could
    // diverge. They are counted per book, not per line.
    int overwidth = 0;
    int tall = 0;
};

// v904: the 680 page cap minus the 35 line height; 646 is the first height
// that would exceed the cap if the image height were accumulated (it is not:
// acc + 0, so this stays a landmark, not a page-break trigger).
constexpr uint32_t kBookImageTallMinPx = 646;

// Reads attribute `key` from the inside of a tag. [推測] simple quoted/bare form.
std::string tagAttribute(const std::string& tag, const std::string& key) {
    size_t pos = 0;
    while ((pos = tag.find(key, pos)) != std::string::npos) {
        if (pos > 0) {
            const unsigned char prev = static_cast<unsigned char>(tag[pos - 1]);
            if (std::isalnum(prev) || tag[pos - 1] == '_') {
                pos += key.size();
                continue;
            }
        }
        size_t p = pos + key.size();
        while (p < tag.size() && std::isspace(static_cast<unsigned char>(tag[p]))) ++p;
        if (p >= tag.size() || tag[p] != '=') {
            pos += key.size();
            continue;
        }
        ++p;
        while (p < tag.size() && std::isspace(static_cast<unsigned char>(tag[p]))) ++p;
        if (p < tag.size() && (tag[p] == '"' || tag[p] == '\'')) {
            const char quote = tag[p++];
            const size_t end = tag.find(quote, p);
            if (end == std::string::npos) return std::string();
            return tag.substr(p, end - p);
        }
        size_t end = p;
        while (end < tag.size() && !std::isspace(static_cast<unsigned char>(tag[end]))) ++end;
        return tag.substr(p, end - p);
    }
    return std::string();
}

// 0x57834b / 0x57837c parse WIDTH/HEIGHT with "%i": the leading digit run is
// the number and any trailing non-digit (the 0x00088935 "height=325\"" case)
// is ignored. Layout must not use the DDS header: the original never reads it.
bool tagAttributeNumber(const std::string& tag, const std::string& key, uint32_t& out) {
    std::string lower = tag;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    size_t pos = 0;
    while ((pos = lower.find(key, pos)) != std::string::npos) {
        if (pos > 0) {
            const unsigned char prev = static_cast<unsigned char>(lower[pos - 1]);
            if (std::isalnum(prev) || lower[pos - 1] == '_') {
                pos += key.size();
                continue;
            }
        }
        size_t p = pos + key.size();
        while (p < tag.size() && std::isspace(static_cast<unsigned char>(tag[p]))) ++p;
        if (p >= tag.size() || tag[p] != '=') {
            pos += key.size();
            continue;
        }
        ++p;
        while (p < tag.size() && std::isspace(static_cast<unsigned char>(tag[p]))) ++p;
        if (p < tag.size() && (tag[p] == '"' || tag[p] == '\'')) ++p;
        uint64_t value = 0;
        bool any = false;
        while (p < tag.size() && std::isdigit(static_cast<unsigned char>(tag[p]))) {
            value = value * 10 + static_cast<uint64_t>(tag[p] - '0');
            if (value > 0xFFFFFFFFull) value = 0xFFFFFFFFull;
            any = true;
            ++p;
        }
        if (!any) return false;
        out = static_cast<uint32_t>(value);
        return true;
    }
    return false;
}

std::string stripMarkup(const std::string& in,
                        const std::function<bool(const std::string&, uint32_t&, uint32_t&)>& resolveImage,
                        ImageStats& stats, std::vector<std::string>& srcs,
                        bool scroll, float pageWidthXml) {
    std::string out;
    out.reserve(in.size());

    for (size_t i = 0; i < in.size(); ) {
        // The default path does accumulate the byte (0x577120 stores it at
        // run+4 and 0x577b40 appends the run), but the advance is 0: the glyph
        // record for 0x0A/0x0D has +0x24 == 0, which takes the zero branch at
        // 0x57715c..0x577170. Nothing in the book text band compares 0x0A/0x0D,
        // so raw CR/LF are invisible, not breaks. Drop them: keeping them would
        // let the port's CJK fallback supply a 21.51px advance that the original
        // never has.
        if (in[i] == '\r' || in[i] == '\n') {
            ++i;
            continue;
        }
        if (in[i] != '<') {
            out.push_back(in[i++]);
            continue;
        }

        const size_t close = in.find('>', i);
        if (close == std::string::npos) {
            // Unterminated tag: keep the remainder verbatim.
            out.append(in, i, std::string::npos);
            break;
        }

        // 0x577c10 compares tag names with strcmp: "BR" (+1), "P" (+2),
        // "HR", "DIV" (+1) and "/FONT". A leading '/' is preserved, so closing
        // tags ("/P", "/DIV") never match those names and add no break.
        size_t nameEnd = i + 1;
        while (nameEnd < close &&
               !std::isspace(static_cast<unsigned char>(in[nameEnd]))) {
            ++nameEnd;
        }
        std::string name = in.substr(i + 1, nameEnd - i - 1);
        std::transform(name.begin(), name.end(), name.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

        if (name == "br" || name == "div") {
            out.push_back('\n');
        } else if (name == "p") {
            out.push_back('\n');
            out.push_back('\n');
        } else if (name == "hr") {
            if (scroll) {
                // 0x578807..0x578818: scroll text has wraplimit INT_MAX, so <hr>
                // adds 2 pending breaks (same as <p>, 0x5787eb) and never sets
                // the forced page-break flag.
                out.push_back('\n');
                out.push_back('\n');
            } else {
                // 0x57881d..0x578826: finite wraplimit (book) discards pending
                // breaks and sets the one-shot page-break flag, emitted here as
                // the \x01 sentinel wrapText turns into a new page.
                while (!out.empty() && out.back() == '\n') {
                    out.pop_back();
                }
                out.push_back('\x01');
            }
        } else if (name == "img") {
            // #271: layout uses the tag attributes only (the original parses
            // WIDTH/HEIGHT with "%i", 0x57834b/0x57837c); the DDS header is
            // for drawing. IMG_UNRESOLVED therefore means "not drawn", never
            // "line breaks changed".
            const std::string tag = in.substr(i + 1, close - i - 1);
            const std::string src = tagAttribute(tag, "src");
            uint32_t wEsm = 0;
            uint32_t hEsm = 0;
            const bool hasW = tagAttributeNumber(tag, "width", wEsm);
            const bool hasH = tagAttributeNumber(tag, "height", hEsm);
            const uint32_t layoutW = (hasW && wEsm > 0) ? wEsm
                                     : oblivion::kBookImageFallbackWidth;
            uint32_t wDds = 0;
            uint32_t hDds = 0;
            const bool hasDds = !src.empty() && resolveImage && resolveImage(src, wDds, hDds);
            stats.images++;
            if (!hasW) {
                stats.fallback++;
            }
            if (hasDds) {
                stats.resolved++;
            } else {
                stats.unresolved++;
            }
            if (layoutW > static_cast<uint32_t>(pageWidthXml)) {
                stats.overwidth++;
            }
            if (hasH && hEsm >= kBookImageTallMinPx) {
                stats.tall++;
            }
            LOGI("IMG %s: w_esm=%u h_esm=%u w_dds=%u h_dds=%u src=%s",
                 hasDds ? "ok" : "no-dds", layoutW, hEsm, wDds, hDds, src.c_str());
            // #273: the quad is the tag size; the DDS only supplies the texture.
            // Every vanilla tag carries both attributes, so height 0 means
            // malformed/modded data and the draw pass skips it.
            const uint32_t drawH = hasH ? hEsm : 0;
            uint32_t srcIndex = 0;
            if (!src.empty()) {
                const auto found = std::find(srcs.begin(), srcs.end(), src);
                if (found == srcs.end()) {
                    srcIndex = static_cast<uint32_t>(srcs.size());
                    srcs.push_back(src);
                } else {
                    srcIndex = static_cast<uint32_t>(found - srcs.begin());
                }
            }
            out += oblivion::makeImageToken(layoutW, drawH, srcIndex);
        }

        i = close + 1;
    }

    // 0x577c10 only applies pending breaks when the next visible character is
    // appended (0x577f05); breaks left at the very end of the text are never
    // emitted. 139 of the 887 books end with two or more break tags, so this
    // trim removes a phantom trailing blank line.
    while (!out.empty() && out.back() == '\n') {
        out.pop_back();
    }

    return out;
}

// Byte offset of each UTF-8 codepoint in s (its lead byte).
std::vector<size_t> utf8Offsets(const std::string& s) {
    std::vector<size_t> offsets;
    for (size_t i = 0; i < s.size();) {
        offsets.push_back(i);
        const unsigned char c = static_cast<unsigned char>(s[i]);
        size_t len = 1;
        if ((c & 0xE0) == 0xC0) {
            len = 2;
        } else if ((c & 0xF0) == 0xE0) {
            len = 3;
        } else if ((c & 0xF8) == 0xF0) {
            len = 4;
        }
        i += std::min(len, s.size() - i);
    }
    return offsets;
}

// One wrapped line plus the codepoint range [startChar, endChar) it was taken
// from, so pagination can report where each page starts and ends in the body.
struct WrappedLine {
    std::string text;
    size_t startChar = 0;
    size_t endChar = 0;
    float width = 0.0f;
    // Face in effect at the start of the line (stage 2 fills this from the inline
    // <font> runs; stage 1 is always the book base face).
    FontType face = FontType::KingthingsRegular;
    // True for the first wrapped line of a logical (newline-delimited) line; a
    // width-wrapped continuation is false and does not add page height (AO).
    bool logicalStart = true;
    // True when a preceding <hr> forces this line onto a new page.
    bool pageBreakBefore = false;
};

// Greedy wrap measured in pixels with TextRenderer::getTextWidth, so a line that
// paginate accepts never overflows the drawn width. Paragraph breaks ('\n' from
// stripMarkup's <br>/<p>) stay hard breaks. CJK runs carry no spaces, so when no
// word boundary fits the line is split between codepoints.
std::vector<WrappedLine> wrapText(const std::string& text, float maxWidth,
                                  TextRenderer* tr, float scale, float imageScale,
                                  FontType face) {
    std::vector<WrappedLine> lines;
    const std::vector<size_t> offsets = utf8Offsets(text);
    const size_t count = offsets.size();

    if (!tr || maxWidth <= 0.0f) {
        lines.push_back(WrappedLine{text, 0, count});
        return lines;
    }

    auto byteEnd = [&](size_t cp) {
        return (cp + 1 < count) ? offsets[cp + 1] : text.size();
    };
    // Page-height grouping (AO): a logical (newline-delimited) line adds one
    // line height; a width-wrapped continuation adds nothing. <hr> is a
    // \x01 sentinel from stripMarkup and forces the next line onto a new page.
    bool atLogicalStart = true;
    bool pendingPageBreak = false;
    auto emit = [&](size_t startCp, size_t endCp) {
        WrappedLine line;
        if (endCp > startCp) {
            const size_t begin = offsets[startCp];
            line.text = text.substr(begin, byteEnd(endCp - 1) - begin);
        }
        line.startChar = startCp;
        line.endChar = endCp;
        line.logicalStart = atLogicalStart;
        line.pageBreakBefore = pendingPageBreak;
        pendingPageBreak = false;
        // Exact width of what will be drawn: a word break shortens the line below
        // the value the scan accumulated, and the oracle compares this number.
        line.face = face;
        // Width including image tokens: a token advances by its reserved
        // design-px width scaled like the page, not by glyph advances [推測].
        line.width = 0.0f;
        for (size_t cp = startCp; cp < endCp;) {
            oblivion::BookImageToken imgToken;
            if (oblivion::readImageTokenAt(text, offsets[cp], imgToken)) {
                line.width += static_cast<float>(imgToken.width) * imageScale;
                const size_t endByte = offsets[cp] + oblivion::kImageTokenLength;
                size_t j = cp;
                while (j < endCp && offsets[j] < endByte) ++j;
                cp = (j > cp) ? j : cp + 1;
                continue;
            }
            const size_t endByte = (cp + 1 < count) ? offsets[cp + 1] : text.size();
            line.width += tr->getTextWidth(
                text.substr(offsets[cp], endByte - offsets[cp]), scale, face);
            ++cp;
        }
        lines.push_back(std::move(line));
    };

    size_t start = 0;
    while (start < count) {
        size_t i = start;
        size_t lastSpace = std::string::npos;
        float x = 0.0f;
        while (i < count) {
            // #271: an image token is one indivisible run. Break before it when
            // it would overflow (unless it starts the line), never inside it.
            oblivion::BookImageToken token;
            if (oblivion::readImageTokenAt(text, offsets[i], token)) {
                const float advance = static_cast<float>(token.width) * imageScale;
                if (x + advance > maxWidth && i > start) {
                    break;
                }
                x += advance;
                const size_t endByte = offsets[i] + oblivion::kImageTokenLength;
                size_t j = i;
                while (j < count && offsets[j] < endByte) ++j;
                i = (j > i) ? j : i + 1;
                continue;
            }
            const char ch = text[offsets[i]];
            if (ch == '\n' || ch == '\x01') {
                break;
            }
            // No kerning: the width of a run is the sum of per-codepoint advances,
            // so accumulate one codepoint at a time instead of re-measuring the
            // whole prefix on each step.
            const size_t end = byteEnd(i);
            const float advance =
                tr->getTextWidth(text.substr(offsets[i], end - offsets[i]), scale, face);
            if (x + advance > maxWidth && i > start) {
                break;
            }
            x += advance;
            if (ch == ' ') {
                lastSpace = i;
            }
            ++i;
        }

        if (i >= count) {
            emit(start, count);
            start = count;
        } else if (text[offsets[i]] == '\x01') {
            if (i > start) emit(start, i);   // text before the rule
            start = i + 1;
            atLogicalStart = true;
            pendingPageBreak = true;         // <hr> forces a page break
        } else if (text[offsets[i]] == '\n') {
            emit(start, i);            // hard break; empty lines stay empty
            start = i + 1;
            atLogicalStart = true;
        } else if (lastSpace != std::string::npos && lastSpace > start) {
            emit(start, lastSpace);    // break at the word boundary, drop the space
            start = lastSpace + 1;
            atLogicalStart = false;
        } else {
            emit(start, i);            // no boundary: split before the overflowing cp
            start = i;
            atLogicalStart = false;
        }
    }

    if (lines.empty()) {
        lines.push_back(WrappedLine{std::string(), 0, 0});
    }
    return lines;
}

} // namespace

UIBookReader::UIBookReader(const std::string& title)
    : UIPanel(title.empty() ? "BookReader" : title) {
    // The paper is book_background.dds, one centred image drawn in render();
    // the panel itself must stay transparent so an empty right slot does not
    // look like it has its own page.
    setBackgroundColor(glm::vec4(0.0f, 0.0f, 0.0f, 0.0f));
    setBorderWidth(0.0f);  // book_menu.xml has no border trait
    setTitleBarColor(glm::vec4(0.0f, 0.0f, 0.0f, 0.0f));  // title drawn in the body
    setCloseButtonVisible(false);  // book_exit at (1110-w, 765) replaces it
    setDraggable(false);
}

bool UIBookReader::initialize(TextRenderer* tr) {
    if (!tr) return false;
    textRenderer = tr;
    if (!UIPanel::initialize()) return false;
    // UIComponent defaults to visible; openBook() shows the panel. Left visible
    // it would swallow touches and keep Renderer::anyMenuOpen() always true.
    setVisible(false);
    return true;
}

void UIBookReader::openBook(const std::string& title, const std::string& body,
                            uint8_t flags) {
    bookTitle = title;
    bookFlags_ = flags;
    spread_ = 0;
    isScroll_ = (flags & 0x01) != 0;
    scrollValue_ = 0.0f;
    scrollMax_ = 0.0f;
    scrollDragging_ = false;
    touchDown_ = false;
    clickSoundId_ = 0;

    // book_menu.xml:107 sets the body font from BookMenu.user5, which is 1
    // (1-based: 1 = Kingthings_Regular, menu_ui_builder.cpp:44-63). The face is
    // passed EXPLICITLY to wrapText and set only around renderBody, so a
    // concurrent render-thread font switch cannot change the book (the old
    // open-duration setActiveFont raced with the console and made 1 book in 35
    // wrap with Tahoma).
    // Take the book window's geometry from book_menu.xml instead of leaving the
    // panel at UIPanel's 100x100 default. The window is a plain rect: no title
    // bar, no content margin, so the text content is the window itself.
    const float scale = menuScale();
    setTitleBarHeight(0.0f);
    setContentMargin(0.0f);
    // book_menu.xml nests every element inside image/book_background (book) or
    // image/book_background_scroll (scroll), so all x/y are paper-relative.
    // The panel IS the paper:
    //   book   1152x856, x=(screen.w-1152)/2, y=(screen.h-856)/2
    //   scroll  990x740, x=(screen.w-990)/2,
    //           y=((screen.h-740-roller.h)/2)-25 with roller.h=148 (:313)
    // On 1920x1200 canvasScale=1.25 -> screen design 1536x960 -> scroll y=11.
    float paperW = 0.0f;
    float paperH = 0.0f;
    if (isScroll_) {
        paperW = kScrollPaperWidthXml * scale;
        paperH = kScrollPaperHeightXml * scale;
        const float screenHDesign = static_cast<float>(screenHeight) / scale;
        const float yXml = ((screenHDesign - kScrollPaperHeightXml -
                             kScrollRollerHeightXml) * 0.5f) - 25.0f;
        setPosition((screenWidth - paperW) * 0.5f, yXml * scale);
    } else {
        paperW = kBookBgWidthXml * scale;
        paperH = kBookBgHeightXml * scale;
        setPosition((screenWidth - paperW) * 0.5f, (screenHeight - paperH) * 0.5f);
    }
    setSize(paperW, paperH);
    releasePaperTexture();  // book_background vs scroll_background
    LOGI("book window: x=%.1f y=%.1f w=%.1f h=%.1f scale=%.4f%s",
         getAbsolutePosition().x, getAbsolutePosition().y, size.x, size.y, scale,
         isScroll_ ? " scroll=1" : "");

    // #261 1b: wrapwidth and base font come from menus/book_menu.xml evaluated
    // the way BookMenu::Open does (user0 = 1.0 Scroll / 2.0 book; see
    // book_menu_traits.h). The fallback only runs when the asset is missing.
    bool menuOk = false;
    std::string menuError;
    int fontIndex = oblivion::ui::kBookMenuFallbackFontIndex;
    if (menuXmlLoader_) {
        if (bookMenuXml_.empty()) {
            std::string xml;
            if (menuXmlLoader_(xml) && !xml.empty()) bookMenuXml_ = std::move(xml);
        }
        if (!bookMenuXml_.empty()) {
            const oblivion::ui::BookMenuTraits traits =
                oblivion::ui::resolveBookMenuTraits(bookMenuXml_, isScroll_);
            if (traits.ok) {
                pageWidthXml_ = traits.page_width;
                wrapWidthXml_ = traits.wrap_width;
                fontIndex = traits.font_index;
                clickSoundId_ = traits.click_sound_id;
                bodyFont_ = static_cast<FontType>(oblivion::ui::MenuUiBuilder::fontIndex(
                    std::to_string(traits.font_index)));
                menuOk = true;
            } else {
                menuError = traits.error;
            }
        } else {
            menuError = "menus/book_menu.xml unavailable";
        }
    } else {
        menuError = "no menu XML loader";
    }
    if (!menuOk) {
        pageWidthXml_ = oblivion::ui::kBookMenuFallbackPageWidth;
        wrapWidthXml_ = isScroll_ ? oblivion::ui::kBookMenuFallbackScrollWrapWidth
                                  : oblivion::ui::kBookMenuFallbackPageWidth;
        bodyFont_ = static_cast<FontType>(oblivion::ui::MenuUiBuilder::fontIndex(
            std::to_string(oblivion::ui::kBookMenuFallbackFontIndex)));
        LOGW("book menu: %s; using fallback page=%.0f wrap=%.0f font=%s",
             menuError.c_str(), pageWidthXml_, wrapWidthXml_,
             textRenderer ? textRenderer->getFontTypeName(bodyFont_) : "?");
    }
    LOGI("book menu: wrap=%.0f page=%.0f font=%s fontIndex=%d clickSound=%d source=%s",
         wrapWidthXml_, pageWidthXml_,
         textRenderer ? textRenderer->getFontTypeName(bodyFont_) : "?", fontIndex,
         clickSoundId_, menuOk ? "book_menu.xml" : "fallback");

    ImageStats imgStats;
    std::vector<std::string> srcs;
    const std::string stripped = stripMarkup(body, imageSizeResolver_, imgStats, srcs,
                                             isScroll_, pageWidthXml_);
    // The src table follows the pages: the draw pass indexes it from the tokens.
    releaseImageTextures();
    imageSrcs_ = std::move(srcs);
    LOGI("bookraw: bytes=%zu cps=%zu head=%s",
         body.size(), utf8Offsets(body).size(), hexCps(body).c_str());
    LOGI("bookstrip: bytes=%zu cps=%zu head=%s",
         stripped.size(), utf8Offsets(stripped).size(), hexCps(stripped).c_str());
    paginate(stripped);
    if (imgStats.images > 0) {
        LOGI("IMG: book='%s' images=%d resolved=%d unresolved=%d fallback=%d "
             "overwidth=%d tall=%d pages=%zu",
             bookTitle.c_str(), imgStats.images, imgStats.resolved,
             imgStats.unresolved, imgStats.fallback, imgStats.overwidth,
             imgStats.tall, pages.size());
        if (imgStats.overwidth > 0) {
            LOGW("IMG_OVERWIDTH: book='%s' %d/%d image(s) wider than %.0f design px "
                 "- left unbroken and unresized (no clip)",
                 bookTitle.c_str(), imgStats.overwidth, imgStats.images,
                 pageWidthXml_);
        }
        if (imgStats.tall > 0) {
            LOGW("IMG_TALL: book='%s' %d/%d image(s) at or above %u design px "
                 "(height is not accumulated: acc + 0)",
                 bookTitle.c_str(), imgStats.tall, imgStats.images,
                 kBookImageTallMinPx);
        }
        if (imgStats.unresolved > 0) {
            LOGW("IMG_UNRESOLVED: book='%s' %d/%d image(s) have no DDS - not drawn "
                 "(layout still uses the ESM attributes)",
                 bookTitle.c_str(), imgStats.unresolved, imgStats.images);
        }
    }
    setVisible(true);
    if (textRenderer) textRenderer->setBookStyle(true);
}

void UIBookReader::closeBook() {
    touchDown_ = false;
    scrollDragging_ = false;
    setVisible(false);
    pages.clear();
    releaseImageTextures();
    releasePaperTexture();
    // #261 1b review: drop the cached menus/book_menu.xml on close so a replaced
    // game-data directory is picked up on the next open without a process restart.
    bookMenuXml_.clear();
    clickSoundId_ = 0;
    imageSrcs_.clear();
    bookTitle.clear();
    spread_ = 0;
    isScroll_ = false;
    scrollValue_ = 0.0f;
    scrollMax_ = 0.0f;
    if (textRenderer) textRenderer->setBookStyle(false);
    if (onClose) onClose();
}

void UIBookReader::paginate(const std::string& body) {
    pages.clear();

    // book_menu.xml:104 / :420 set the text tiles' <wrapwidth> from
    // BookMenu.user4 (scroll subtracts 20 in its own expression); openBook()
    // evaluated those traits through the menu XML evaluator (#261 1b).
    const float canvasScale = menuScale();
    const float wrapWidthXml = wrapWidthXml_;
    const float bodyWidth = wrapWidthXml * canvasScale;
    // The .fnt advances are design-canvas pixels: Kingthings 'A' has a 27 px ink
    // box at fontSize 28, Tahoma 'A' 18 px at 22. The page width above is
    // scaled by canvasScale, so the body must draw at exactly that scale too:
    //   advance_screen = raw_advance * fontScale,  fontScale = canvasScale * mult.
    // bodyScale_ is that target; the renderer applies the (pinned) global
    // multiplier, so wrap and draw share the same bodyScale_ and the same mult.
    // The design size is the evaluated face's .fnt offset 0 (28 for Kingthings).
    const float faceSize = textRenderer ? textRenderer->getFontSize(bodyFont_) : 0.0f;
    bodyScale_ = faceSize > 0.0f ? canvasScale * (22.0f / faceSize) : canvasScale;

    // A zero width would loop forever in wrapText; say why the page is unbroken so
    // the next run does not have to rediscover it.
    if (!textRenderer || bodyWidth <= 0.0f) {
        LOGI("paginate: no width (textRenderer=%p bodyWidth=%.2f) -> single page",
             static_cast<void*>(textRenderer), bodyWidth);
        pages.push_back(body);
        return;
    }

    // The <hr> sentinel counts as one codepoint, mirroring the oracle, which
    // turns the rule into one hard break.
    const size_t bodyChars = utf8Offsets(body).size();

    // openBook() turns book style on right after paginate(), and that selects the
    // TKaisho CJK face the body is drawn with. Measure with it on so the wrapped
    // width matches the drawn width.
    textRenderer->setBookStyle(true);

    // Pin the fixed readability multiplier and the book glyph policy for this
    // call. #261 1b: the base face is the one evaluated from BookMenu.user5;
    // it is passed explicitly here and set only around renderBody, so the
    // render thread's font churn cannot change the wrap.
    const FontType wrapFace = bodyFont_;
    const float savedMult = textRenderer->getFontSizeMultiplier();
    textRenderer->setFontSizeMultiplier(TextRenderer::kDefaultFontSizeMultiplier);
    textRenderer->setBookStrictGlyphs(true);
    const std::vector<WrappedLine> lines =
        wrapText(body, bodyWidth, textRenderer, bodyScale_, canvasScale, wrapFace);
    textRenderer->setBookStrictGlyphs(false);
    textRenderer->setFontSizeMultiplier(savedMult);

    // Wrap and draw must use one scale. The port lays the book out as the
    // original (raw advance vs a wrapwidth-unit page) scaled by the global
    // readability multiplier, so the invariant is fontScale / bodyWidth ==
    // mult / wrapwidth. Use the size of the face actually active and log it,
    // so a wrong face cannot hide behind a healthy-looking scale.
    const float mult = TextRenderer::kDefaultFontSizeMultiplier;
    const float activeSize = textRenderer->getFontSize(wrapFace);
    const float effFontScale = bodyScale_ * (activeSize / 22.0f) * mult;
    // Keep the Kingthings_Regular canary: retail book_menu.xml evaluates user5=1
    // (Kingthings_Regular), so any other wrap face is still reported as WRONG_FONT.
    const bool bookFont = wrapFace == FontType::KingthingsRegular;
    const float expectRatio = mult / wrapWidthXml;
    const float actualRatio = bodyWidth > 0.0f ? effFontScale / bodyWidth : 0.0f;
    const bool ratioOk = std::fabs(actualRatio - expectRatio) <= 1e-6f;
    pages.clear();
    float contentHeightXml = 0.0f;
    if (isScroll_) {
        // scroll: one continuous column, pages=1. text.height in the XML
        // expression (bar.user2 = text.height - window.height + 30) is the
        // column height: every wrapped display row advances by the line pitch
        // (35 design px, the same pitch renderBody advances per drawn row).
        std::string page;
        for (size_t i = 0; i < lines.size(); ++i) {
            if (i > 0) page.push_back('\n');
            page += lines[i].text;
            contentHeightXml += oblivion::ui::lineHeightVirtual(lines[i].face);
        }
        pages.push_back(std::move(page));
        scrollMax_ = std::max(0.0f, contentHeightXml - kScrollWindowHeightXml +
                                      kScrollMaxPadXml);
        scrollValue_ = 0.0f;
        scrollDragging_ = false;
        LOGI("scroll: wrap=%.0f rows=%zu contentH=%.1f windowH=%.0f max=%.1f "
             "step=%.0f jump=%.0f take=%d",
             wrapWidthXml, lines.size(), contentHeightXml,
             kScrollWindowHeightXml, scrollMax_, kScrollStepXml, kScrollJumpXml,
             isTakeVisible() ? 1 : 0);
    } else {
        // Page split (AO, 0x577946): only a logical line adds height; a width-wrapped
        // continuation adds none. A new page starts when acc + HL would exceed 680
        // (strict >, before adding) or when a preceding <hr> forced it.
        float acc = 0.0f;          // virtual px used on the current page
        bool pageStarted = false;
        std::string page;
        for (const WrappedLine& ln : lines) {
            const float hl = oblivion::ui::lineHeightVirtual(ln.face);
            const float accBefore = acc;
            const bool breakBefore = pageStarted && ln.logicalStart &&
                (ln.pageBreakBefore || acc + hl > kBookWrapLimitXml);
            if (ln.logicalStart) {
                if (breakBefore) {
                    pages.push_back(std::move(page));
                    page.clear();
                    acc = 0.0f;
                    pageStarted = false;
                }
                acc += hl;
            }
            if (ln.text.find('\x02') != std::string::npos) {
                // Diagnostic for tall/wide IMG lines: acc before the line and
                // whether this image starts a new page (the image height is NOT
                // accumulated; see tmp/re/v904_img_rules.md 追記5).
                LOGI("paginate: image line accBefore=%.1f pageBreakBefore=%d "
                     "logicalStart=%d", accBefore, ln.pageBreakBefore ? 1 : 0,
                     ln.logicalStart ? 1 : 0);
            }
            if (pageStarted) page.push_back('\n');
            page += ln.text;
            pageStarted = true;
        }
        pages.push_back(std::move(page));
    }

    LOGI("paginate: bodyChars=%zu bodyWidth=%.2f scale=%.4f fontScale=%.4f font=%s "
         "fontSize=%.1f screen=%dx%d canvasScale=%.4f ratio=%.8f expect=%.8f%s%s "
         "wrapLimit=%.0f lines=%zu pages=%zu",
         bodyChars, bodyWidth, bodyScale_, effFontScale,
         textRenderer->getFontTypeName(wrapFace), activeSize,
         screenWidth, screenHeight, canvasScale, actualRatio, expectRatio,
         ratioOk ? "" : " SCALE_INVARIANT_BROKEN",
         bookFont ? "" : " WRONG_FONT",
         isScroll_ ? 2147483647.0f : kBookWrapLimitXml, lines.size(), pages.size());

    for (size_t i = 0; i < lines.size(); ++i) {
        // Tab separated so the harness can diff this against the oracle row by row.
        LOGI("wrapline\t%zu\t%zu\t%zu\t%.2f", i, lines[i].startChar,
             lines[i].endChar, lines[i].width);
    }
}

void UIBookReader::update(float deltaTime) {
    UIPanel::update(deltaTime);
}

bool UIBookReader::onTouchDown(float x, float y, int pointerId) {
    (void)pointerId;
    if (!isVisible() || !isEnabled()) return false;
    // DOWN is the only action that turns a page; ignore repeat DOWNs until UP.
    if (touchDown_) return true;
    touchDown_ = true;

    if (isScroll_) {
        // scroll footer: only book_scroll_take (x50) and book_scroll_exit
        // (x845), both at y = roller.y + 72 = 811; no num / prev / next.
        if (isTakeVisible() &&
            isInsideFooterButton("Take", kScrollTakeX, false, x, y)) {
            LOGI("Book take: inventory not implemented, closing");
            closeBook();
            return true;
        }
        if (isInsideFooterButton("Exit", kScrollExitX, false, x, y)) {
            closeBook();
            return true;
        }
        bool onMarker = false;
        if (scrollBarHit(x, y, onMarker)) {
            if (onMarker) {
                scrollDragging_ = true;
                scrollDragStartY_ = y;
                scrollDragStartValue_ = scrollValue_;
                LOGI("scroll drag start: y=%.1f user7=%.3f max=%.3f",
                     y, scrollValue_, scrollMax_);
            } else {
                // Clicking the track above/below the thumb jumps by bar.user4
                // (parent.height - 35 = 588): vertical_scroll_topside/bottomside
                // clicked x user4 in _value_scrolled_to (:133-137).
                const float scale = menuScale();
                const float barY0 = getContentPosition().y +
                    (kScrollWindowY + kScrollBarY) * scale;
                const float trackH = kScrollMarkerTrackXml * scale;
                const float markerH = kScrollMarkerHeightXml * scale;
                const float markerTop = barY0 + (scrollMax_ > 0.0f ?
                    trackH * (scrollValue_ / scrollMax_) : 0.0f);
                if (y < markerTop) {
                    setScrollValue(scrollValue_ - kScrollJumpXml, "jump-up");
                } else if (y > markerTop + markerH) {
                    setScrollValue(scrollValue_ + kScrollJumpXml, "jump-down");
                }
            }
        }
        return true;  // consume all touches while open
    }

    // Footer: four button_short children at y765. A hidden button never hits;
    // Take follows BOOK DATA bit 1, Prev/Next follow their page conditions.
    if (isTakeVisible() &&
        isInsideFooterButton("Take", kBookTakeX, false, x, y)) {
        // book_take moves the book into the inventory in the original. The port
        // has no inventory path yet, so this only closes. Known gaps: the book
        // stays readable and can be taken again.
        LOGI("Book take: inventory not implemented, closing");
        closeBook();
        return true;
    }

    if (isInsideFooterButton("Exit", kBookExitX, true, x, y)) {
        closeBook();
        return true;
    }

    if (spread_ > 0 && isInsideFooterButton("Prev", kBookPrevRightXml, true, x, y)) {
        const int previous = spread_;
        spread_ = std::max(0, spread_ - 2);
        if (spread_ != previous) playPageTurnSound();
        return true;
    }

    if (spread_ + 2 < static_cast<int>(pages.size()) &&
        isInsideFooterButton("Next", kBookNextX, false, x, y)) {
        const int previous = spread_;
        spread_ += 2;
        if (spread_ != previous) playPageTurnSound();
        return true;
    }

    return true;  // consume all touches while open
}

bool UIBookReader::onTouchMove(float x, float y, float dx, float dy,
                               int pointerId) {
    (void)x; (void)dx; (void)dy; (void)pointerId;
    if (!isVisible() || !isEnabled()) return false;
    if (isScroll_ && scrollDragging_) {
        // 0x595c70 -> 0x595cd0: drag offset is tracked in pixels; marker.user8
        // = (bar.height - marker.height) / _scrollable_range = 501 / range, so
        // Δvalue = Δpx * range / 501.
        const float scale = menuScale();
        const float dyDevice = y - scrollDragStartY_;
        const float deltaDesign = dyDevice / scale;
        const float next = scrollDragStartValue_ +
            deltaDesign * (scrollMax_ / kScrollMarkerTrackXml);
        LOGI("scroll: drag dyDevice=%.2f dyDesign=%.2f user7=%.3f max=%.3f",
             dyDevice, deltaDesign, std::clamp(next, 0.0f, scrollMax_), scrollMax_);
        setScrollValue(next, "drag");
        return true;
    }
    return true;
}

bool UIBookReader::onTouchUp(float x, float y, int pointerId) {
    (void)x; (void)y; (void)pointerId;
    touchDown_ = false;   // release only; page turns happen on DOWN
    scrollDragging_ = false;
    return true;
}

void UIBookReader::setScrollValue(float value, const char* source) {
    const float clamped = std::clamp(value, 0.0f, scrollMax_);
    scrollValue_ = clamped;
    LOGI("scroll: %s user7=%.3f max=%.3f", source, scrollValue_, scrollMax_);
}

void UIBookReader::scrollByWheelSteps(int steps) {
    if (!isVisible() || !isScroll_ || steps == 0) return;
    // 0x595da0: wheel writes marker.user9 = -trunc(input/120), pulse consumed by
    // _value_scrolled_to as (user9 + user10) * bar.user3 = steps * 35.
    const float next = std::clamp(
        scrollValue_ + static_cast<float>(steps) * kScrollStepXml, 0.0f, scrollMax_);
    const bool changed = next != scrollValue_;
    setScrollValue(next, "wheel");
    // #268: the scrollwheel handler reads BookMenu.user8 (0x595ef9..0x595f18);
    // a clamped edge step that moves nothing stays silent.
    if (changed) playPageTurnSound();
}

void UIBookReader::playPageTurnSound() {
    if (clickSoundId_ <= 0) return;
    // Canon: id 5 selects UIMenuTabs, whose 3 wavs are chosen with rand()%3
    // (tmp/re/v918_pageturn_sound.md, tmp/re/v970_sound_paths.md). The Android
    // dedicated SoundPool (maxStreams 2) handles overlapping presses; the JNI
    // bridge calls MainActivity.playBookClick directly from this render/JNI
    // thread (no UI-thread posting for play; only pool creation/load runs on
    // the UI thread) and logs readiness there.
    const int variant =
        oblivion::ui::bookPageTurnVariant(clickSoundId_, std::rand());
    if (variant < 0) {
        LOGI("book sound: click=%d variant=%d result=unmapped", clickSoundId_,
             variant);
        return;
    }
    const bool requested = jni_audio_call_play_book_click(variant);
    LOGI("book sound: click=%d variant=%d result=%s", clickSoundId_, variant,
         requested ? "requested" : "no-bridge");
}

void UIBookReader::onScrollWheel(float delta) {
    if (!isVisible() || !isScroll_ || delta == 0.0f) return;
    // Android AXIS_VSCROLL is positive when the wheel scrolls up.
    scrollByWheelSteps(delta > 0.0f ? -1 : 1);
}

bool UIBookReader::scrollBarHit(float x, float y, bool& onMarker) const {
    onMarker = false;
    const float scale = menuScale();
    const glm::vec2 paper = getContentPosition();
    const float barX0 = paper.x + (kScrollWindowX + kScrollBarX) * scale;
    const float barX1 = barX0 + kScrollBarWidthXml * scale;
    const float barY0 = paper.y + (kScrollWindowY + kScrollBarY) * scale;
    const float barH = kScrollBarHeightXml * scale;
    if (x < barX0 || x > barX1 || y < barY0 || y > barY0 + barH) return false;
    const float markerH = kScrollMarkerHeightXml * scale;
    const float trackH = kScrollMarkerTrackXml * scale;
    const float markerTop = barY0 + (scrollMax_ > 0.0f ?
        trackH * (scrollValue_ / scrollMax_) : 0.0f);
    onMarker = (y >= markerTop && y <= markerTop + markerH);
    return true;
}

void UIBookReader::render() {
    if (!isVisible()) return;

    GLboolean depthTestEnabled;
    glGetBooleanv(GL_DEPTH_TEST, &depthTestEnabled);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    UIPanel::render();

    // book_background.dds: one 1152x856 parchment centred on the normalized
    // screen. UESP (Oblivion XML) says the UI is normalized to height 960 with
    // a variable width and screen() returns that size, so on 1920x1200 the
    // paper starts at (1536-1152)/2 = 192 design = 240 device. The window
    // rects are text areas and are not painted; the empty right slot still
    // sits on this paper. The left window (x45) intentionally overhangs the
    // paper's left edge by 147 design, as the original does.
    const glm::vec2 paper = getContentPosition();
    const glm::vec2 paperSize = getContentSize();
    const GLuint paperTex = acquirePaperTexture();
    if (paperTex != 0) {
        // TileImage UV is the tag-size sub-rectangle (0x58f1ac / v755), not the
        // content bbox. book_background: 1152/2048 x 856/1024 from (0,0).
        // scroll_background: 990/1024 x 740/1024 from (0,0) (already tag size).
        const float uMin = isScroll_ ? 0.0f : kPaperUvMinU;
        const float vMin = isScroll_ ? 0.0f : kPaperUvMinV;
        const float uMax = isScroll_ ? kScrollPaperUvMaxU : kPaperUvMaxU;
        const float vMax = isScroll_ ? kScrollPaperUvMaxV : kPaperUvMaxV;
        UIDrawHelper::drawTexturedQuad(
            paper.x, paper.y, paperSize.x, paperSize.y, paperTex, glm::vec4(1.0f),
            screenWidth, screenHeight, uMin, vMin, uMax, vMax);
    } else {
        // Fallback when the DDS is not on the device: the old flat parchment.
        UIDrawHelper::drawColoredQuad(
            paper.x, paper.y, paperSize.x, paperSize.y,
            glm::vec4(PlaceholderAssets::Colors::PARCHMENT_LIGHT.x,
                      PlaceholderAssets::Colors::PARCHMENT_LIGHT.y,
                      PlaceholderAssets::Colors::PARCHMENT_LIGHT.z, 0.98f),
            screenWidth, screenHeight);
    }

    // The footer is drawn before the body: book_menu.xml appends book_take /
    // book_prev / nums / book_next / book_exit (150..276) AFTER the page windows
    // (75..148), and the engine attaches tiles in document order (v738: NiNode
    // AttachChild append, no sort key), so the later children are in front. The
    // body text therefore paints over the buttons and page numbers; long pages
    // cover them (the original does not clip).
    renderPageFooter();
    renderBody();

    if (depthTestEnabled) glEnable(GL_DEPTH_TEST);
}

GLuint UIBookReader::acquireImageTexture(const std::string& src) {
    if (src.empty() || !imageTextureResolver_) {
        return 0;
    }
    const auto cached = imageTextures_.find(src);
    if (cached != imageTextures_.end()) {
        imageCache_.touch(src);
        return cached->second;
    }
    oblivion::RgbaImage img;
    if (!imageTextureResolver_(src, img) || img.pixels.empty()) {
        return 0;
    }
    GLuint texture = 0;
    glGenTextures(1, &texture);
    if (texture == 0) {
        LOGE("book IMG: glGenTextures failed for %s", src.c_str());
        return 0;
    }
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, static_cast<GLsizei>(img.width),
                 static_cast<GLsizei>(img.height), 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 img.pixels.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
    imageTextures_[src] = texture;
    imageTextureDims_[src] = {img.width, img.height};
    // The DDS is straight alpha RGBA8888; the caller's blend (SRC_ALPHA,
    // ONE_MINUS_SRC_ALPHA) is already set by render().
    for (const std::string& victim : imageCache_.insert(src, img.pixels.size())) {
        const auto it = imageTextures_.find(victim);
        if (it != imageTextures_.end()) {
            glDeleteTextures(1, &it->second);
            imageTextures_.erase(it);
        }
    }
    LOGI("book IMG: %s -> texture %u (%ux%u, %zu bytes)", src.c_str(), texture,
         img.width, img.height, img.pixels.size());
    return texture;
}

void UIBookReader::releaseImageTextures() {
    for (auto& entry : imageTextures_) {
        glDeleteTextures(1, &entry.second);
    }
    imageTextures_.clear();
    imageTextureDims_.clear();
    imageCache_.clear();
}

GLuint UIBookReader::acquirePaperTexture() {
    if (paperTexture_ != 0) {
        return paperTexture_;
    }
    if (!imageTextureResolver_) {
        return 0;
    }
    // book_background.dds is A4R4G4B4; scroll_background.dds is DXT5. The
    // resolver tries the DXT decoder first and falls back to the 16-bit one
    // (book_image_texture.h).
    const char* paperSrc = isScroll_ ? "Book/scroll_background.dds"
                                     : "Book/book_background.dds";
    oblivion::RgbaImage img;
    if (!imageTextureResolver_(paperSrc, img) || img.pixels.empty()) {
        return 0;
    }
    GLuint texture = 0;
    glGenTextures(1, &texture);
    if (texture == 0) {
        LOGE("book paper: glGenTextures failed");
        return 0;
    }
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, static_cast<GLsizei>(img.width),
                 static_cast<GLsizei>(img.height), 0, GL_RGBA, GL_UNSIGNED_BYTE,
                 img.pixels.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
    paperTexture_ = texture;
    // 8 MB decoded for a 1150x854 art area; the transparent right/bottom of the
    // 2048x1024 canvas is uploaded as-is (the UV crop never samples it).
    LOGI("book paper: %s -> texture %u (%ux%u, %zu bytes)",
         paperSrc, texture, img.width, img.height, img.pixels.size());
    return texture;
}

void UIBookReader::releasePaperTexture() {
    if (paperTexture_ != 0) {
        glDeleteTextures(1, &paperTexture_);
        paperTexture_ = 0;
    }
}

void UIBookReader::drawBookImage(uint32_t sourceIndex, float x, float y, uint32_t tagWidth,
                                 uint32_t tagHeight, float scale) {
    if (tagWidth == 0 || tagHeight == 0 || sourceIndex >= imageSrcs_.size()) {
        return;
    }
    const std::string& src = imageSrcs_[sourceIndex];
    const GLuint texture = acquireImageTexture(src);
    if (texture == 0) {
        return;
    }
    // The original maps the quad size over the texture size (0x575358..0x5753ce:
    // size / getWidth, size / getHeight), so the texture is a top-left 1:1 crop,
    // not a 0..1 stretch. Tags wider than the texture clamp to 1.0
    // (book_image_uv.h).
    uint32_t texWidth = 0;
    uint32_t texHeight = 0;
    const auto dims = imageTextureDims_.find(src);
    if (dims != imageTextureDims_.end()) {
        texWidth = dims->second.first;
        texHeight = dims->second.second;
    }
    float uMax = 1.0f;
    float vMax = 1.0f;
    oblivion::bookImageUvMax(tagWidth, tagHeight, texWidth, texHeight, uMax, vMax);
    UIDrawHelper::drawTexturedQuad(x, y, static_cast<float>(tagWidth) * scale,
                                   static_cast<float>(tagHeight) * scale, texture,
                                   glm::vec4(1.0f), screenWidth, screenHeight, 0.0f, 0.0f,
                                   uMax, vMax);
}

void UIBookReader::renderBody() {
    if (!textRenderer || pages.empty()) return;

    const float canvasScale = menuScale();
    float top = getBodyTop();
    const int left = std::clamp(spread_, 0, static_cast<int>(pages.size()) - 1);

    // The face is set only here and restored afterwards; the wrap already used
    // it explicitly, so the render thread's font churn cannot change either.
    // #261 1b: the face is the one evaluated from BookMenu.user5.
    const FontType savedFont = textRenderer->getActiveFont();
    const float savedMult = textRenderer->getFontSizeMultiplier();
    const FontType bookFace = bodyFont_;
    textRenderer->setActiveFont(bookFace);
    textRenderer->setFontSizeMultiplier(TextRenderer::kDefaultFontSizeMultiplier);
    textRenderer->setBookStrictGlyphs(true);

    auto drawPage = [&](const std::string& pageText, float x0) {
        float y = top;
        std::istringstream stream(pageText);
        std::string line;
        while (std::getline(stream, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            // #273: a line is a sequence of text runs and image quads. The
            // image advance equals the wrap advance (token width * canvasScale),
            // so the text after a quad starts where the wrapper put it.
            // #278: the original's row z cursor is decremented by the row
            // height before the row is drawn (0x576c4b..0x576c66: z -= 35), so
            // this row's z face is acc + 35 and the baseline is that face (no
            // extra cap height). #280: in book mode TextRenderer draws each
            // glyph from baseline - g34 to baseline - g34 + g28 using the .fnt
            // +0x34 / +0x28 of that glyph (0x573f10). The BookIMG quad grows up
            // from the z face (0x575000: v0=(x,0,z+H) has UV v=0, v1=(x,0,z)).
            const float linePitch =
                oblivion::ui::lineHeightVirtual(bookFace) * canvasScale;
            const float baseline = y + linePitch;
            float x = x0;
            std::string run;
            for (std::size_t i = 0; i < line.size();) {
                oblivion::BookImageToken token;
                if (oblivion::readImageTokenAt(line, i, token)) {
                    if (!run.empty()) {
                        textRenderer->renderText(run, x, baseline,
                            glm::vec3(0.12f, 0.09f, 0.06f), bodyScale_);
                        x += textRenderer->getTextWidth(run, bodyScale_, bookFace);
                        run.clear();
                    }
                    const float imageTop =
                        baseline - static_cast<float>(token.height) * canvasScale;
                    drawBookImage(token.sourceIndex, x, imageTop, token.width,
                                  token.height, canvasScale);
                    x += static_cast<float>(token.width) * canvasScale;
                    i += oblivion::kImageTokenLength;
                    continue;
                }
                run.push_back(line[i++]);
            }
            if (!run.empty()) {
                textRenderer->renderText(run, x, baseline,
                    glm::vec3(0.12f, 0.09f, 0.06f), bodyScale_);
            }
            y += linePitch;
        }
    };

    const float baseX = getContentPosition().x;
    if (isScroll_) {
        // book_scroll_window (x115 y156) -> book_scroll_pane (x0 y0) ->
        // book_scroll_text (x10, y = -bar.user7). Text column is clipped by the
        // 990x740 paper/window; the top of the first row is at window y - user7.
        top = getContentPosition().y +
              (kScrollWindowY - scrollValue_) * canvasScale;
        drawPage(pages[0], baseX + (kScrollWindowX + kScrollTextX) * canvasScale);
    } else {
        drawPage(pages[left], baseX + kBookWindowX * canvasScale);
        if (left + 1 < static_cast<int>(pages.size())) {
            drawPage(pages[left + 1], baseX + kBookRightWindowX * canvasScale);
        }
    }

    textRenderer->setBookStrictGlyphs(false);
    textRenderer->setFontSizeMultiplier(savedMult);
    textRenderer->setActiveFont(savedFont);
}

void UIBookReader::renderPageFooter() {
    if (!textRenderer) return;

    const float canvasScale = menuScale();
    const float baseX = getContentPosition().x;
    const float footerY = getContentPosition().y + kBookFooterYXml * canvasScale;
    const glm::vec3 ink(PlaceholderAssets::Colors::BROWN_ACCENT);

    // button_short_text takes its font from the prefab default user2 = 1
    // (Kingthings). Set it for the whole footer so measurement and draw agree.
    const FontType savedFont = textRenderer->getActiveFont();
    textRenderer->setActiveFont(FontType::KingthingsRegular);

    auto num = [&](int pageNo, float cx) {
        const std::string label = std::to_string(pageNo);
        const float w = textRenderer->getTextWidth(label, 0.8f, FontType::KingthingsRegular);
        textRenderer->renderText(label, cx - w * 0.5f, footerY, ink, 0.8f);
    };
    // num is <visible>&true</visible> for books: both slots show, even for a
    // missing page. Scroll has no num element (book_background_scroll children
    // are only take and exit), so neither is drawn (#261.008).
    if (!isScroll_) {
        num(spread_ + 1, baseX + kBookNum1X * canvasScale);
        num(spread_ + 2, baseX + kBookNum2X * canvasScale);
    }

    // Labels are strings.xml _take/_prev/_next/_exit ("Take"/"Prev"/"Next"/"Exit").
    // The port used "< Prev"/"Next >"; those arrows are not in the XML.
    auto button = [&](const char* label, float anchorXml, bool growLeft) {
        const FooterButtonRect r = footerButtonRect(label, anchorXml, growLeft);
        UIDrawHelper::drawColoredQuad(
            r.x0, r.y0, r.width, r.height,
            glm::vec4(ink.x, ink.y, ink.z, 0.85f), screenWidth, screenHeight);
        const float tw = textRenderer->getTextWidth(label, kBookButtonTextScale,
                                                   FontType::KingthingsRegular);
        textRenderer->renderText(label, r.x0 + (r.width - tw) * 0.5f, r.y0,
            glm::vec3(1.0f, 0.96f, 0.88f), kBookButtonTextScale);
    };
    if (isScroll_) {
        // scroll has no num / prev / next (book_background_scroll children are
        // only take and exit); both anchors are left edges at x50 / x845.
        if (isTakeVisible()) button("Take", kScrollTakeX, false);
        button("Exit", kScrollExitX, false);
        textRenderer->setActiveFont(savedFont);
        return;
    }
    if (isTakeVisible()) button("Take", kBookTakeX, false);
    // prev visible when _pagenum > 1; next when _pagenum+2 < pagecount.
    if (spread_ > 0) button("Prev", kBookPrevRightXml, true);
    if (spread_ + 2 < static_cast<int>(pages.size())) {
        button("Next", kBookNextX, false);
    }
    button("Exit", kBookExitX, true);  // <visible> &true; no clicksound

    textRenderer->setActiveFont(savedFont);
}

float UIBookReader::getBodyTop() const {
    // book_page_1_text sits at <y>16</y> inside book_page_1_pane (y=0) inside
    // book_page_1_window (y=45), all in the menu canvas. With no title band the
    // body starts there, matching the original (61 virtual * menuScale).
    return getContentPosition().y + 61.0f * menuScale();  // window y45 + text y16
}

float UIBookReader::menuScale() const {
    // The XML coordinates are normalized canvas coordinates: the UI is scaled
    // to height 960 with a variable width when the screen is wider than tall
    // (UESP: Oblivion XML), otherwise to width 1280. This min() is exactly that
    // normalized scale: on 1920x1200 it is 1200/960 = 1.25 (= H/960), not a
    // 1.0 default. Every XML length is multiplied by this one value.
    return std::min(static_cast<float>(screenWidth) / kMenuCanvasWidth,
                    static_cast<float>(screenHeight) / kMenuCanvasHeight);
}

UIBookReader::FooterButtonRect UIBookReader::footerButtonRect(
        const char* label, float anchorXml, bool growLeft) const {
    FooterButtonRect r{0.0f, 0.0f, 0.0f, 0.0f};
    if (!textRenderer) return r;
    const float canvasScale = menuScale();
    // button_short <width> = child(button_short_text) y + width. The text y is
    // 0, so the button is exactly as wide as its label; the anchor is fixed.
    const float w = textRenderer->getTextWidth(label, kBookButtonTextScale,
                                               FontType::KingthingsRegular);
    r.width = w;
    r.height = kBookButtonH * canvasScale;
    if (isScroll_) {
        r.y0 = getContentPosition().y + kScrollButtonYXml * canvasScale;
    } else {
        r.y0 = getContentPosition().y + kBookFooterYXml * canvasScale;
    }
    r.x0 = getContentPosition().x + anchorXml * canvasScale +
           (growLeft ? -w : 0.0f);
    return r;
}

bool UIBookReader::isInsideFooterButton(const char* label, float anchorXml,
                                        bool growLeft, float x, float y) const {
    const FooterButtonRect r = footerButtonRect(label, anchorXml, growLeft);
    return r.width > 0.0f &&
           x >= r.x0 && x <= r.x0 + r.width &&
           y >= r.y0 && y <= r.y0 + r.height;
}

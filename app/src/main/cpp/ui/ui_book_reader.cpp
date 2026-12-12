#include "ui_book_reader.h"
#include "placeholder_assets.h"
#include "ui_draw_helper.h"
#include <GLES3/gl3.h>
#include <android/log.h>
#include <algorithm>
#include <cctype>
#include <sstream>

#ifndef LOG_TAG
#define LOG_TAG "UIBookReader"
#endif
#ifndef LOGI
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#endif

namespace {

// book_menu.xml geometry. XML lengths live in the 1280x960 menu canvas, so the
// drawn size is the XML value times min(screenW/1280, screenH/960).
constexpr float kMenuCanvasWidth = 1280.0f;
constexpr float kMenuCanvasHeight = 960.0f;
constexpr float kBookPageWidthXml = 510.0f;   // <user4> with user0 = true
constexpr float kBookWindowX = 45.0f;         // book_page_1_window <x>
constexpr float kBookWindowY = 45.0f;         // book_page_1_window <y>
constexpr float kBookWindowHeightXml = 600.0f; // book_page_1_window <height>

// Oblivion book bodies carry HTML-like markup (<font>, <DIV>, <br>, <IMG>).
// The panel renders plain text, so tags are stripped and <br>/<p> become
// line breaks.
std::string stripMarkup(const std::string& in) {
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
            // 0x5787f5: the book page has a finite wrap width (book_menu.xml
            // wrapwidth = user4 = 510, wraplimit = 680), so HR clears the pending
            // break count and raises the rule flag instead of adding two lines.
            // The port cannot draw the rule; dropping the tag matches the count.
            while (!out.empty() && out.back() == '\n') {
                out.pop_back();
            }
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
};

// Greedy wrap measured in pixels with TextRenderer::getTextWidth, so a line that
// paginate accepts never overflows the drawn width. Paragraph breaks ('\n' from
// stripMarkup's <br>/<p>) stay hard breaks. CJK runs carry no spaces, so when no
// word boundary fits the line is split between codepoints.
std::vector<WrappedLine> wrapText(const std::string& text, float maxWidth,
                                  TextRenderer* tr, float scale) {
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
    auto emit = [&](size_t startCp, size_t endCp) {
        WrappedLine line;
        if (endCp > startCp) {
            const size_t begin = offsets[startCp];
            line.text = text.substr(begin, byteEnd(endCp - 1) - begin);
        }
        line.startChar = startCp;
        line.endChar = endCp;
        // Exact width of what will be drawn: a word break shortens the line below
        // the value the scan accumulated, and the oracle compares this number.
        line.width = line.text.empty() ? 0.0f
                                       : tr->getTextWidth(line.text, scale);
        lines.push_back(std::move(line));
    };

    size_t start = 0;
    while (start < count) {
        size_t i = start;
        size_t lastSpace = std::string::npos;
        float x = 0.0f;
        while (i < count) {
            const char ch = text[offsets[i]];
            if (ch == '\n') {
                break;
            }
            // No kerning: the width of a run is the sum of per-codepoint advances,
            // so accumulate one codepoint at a time instead of re-measuring the
            // whole prefix on each step.
            const size_t end = byteEnd(i);
            const float advance =
                tr->getTextWidth(text.substr(offsets[i], end - offsets[i]), scale);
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
        } else if (text[offsets[i]] == '\n') {
            emit(start, i);            // hard break; empty lines stay empty
            start = i + 1;
        } else if (lastSpace != std::string::npos && lastSpace > start) {
            emit(start, lastSpace);    // break at the word boundary, drop the space
            start = lastSpace + 1;
        } else {
            emit(start, i);            // no boundary: split before the overflowing cp
            start = i;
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
    setBackgroundColor(glm::vec4(
        PlaceholderAssets::Colors::PARCHMENT_LIGHT.x,
        PlaceholderAssets::Colors::PARCHMENT_LIGHT.y,
        PlaceholderAssets::Colors::PARCHMENT_LIGHT.z, 0.98f));
    setBorderColor(glm::vec4(
        PlaceholderAssets::Colors::BROWN_ACCENT.x,
        PlaceholderAssets::Colors::BROWN_ACCENT.y,
        PlaceholderAssets::Colors::BROWN_ACCENT.z, 1.0f));
    setBorderWidth(3.0f);
    setTitleBarColor(glm::vec4(0.0f, 0.0f, 0.0f, 0.0f));  // title drawn in the body
    setCloseButtonVisible(true);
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

void UIBookReader::openBook(const std::string& title, const std::string& body) {
    bookTitle = title;
    currentPage = 0;

    // Take the book window's geometry from book_menu.xml instead of leaving the
    // panel at UIPanel's 100x100 default. The window is a plain rect: no title
    // bar, no content margin, so the text content is the window itself.
    const float scale = menuScale();
    setTitleBarHeight(0.0f);
    setContentMargin(0.0f);
    setPosition(kBookWindowX * scale, kBookWindowY * scale);
    setSize(kBookPageWidthXml * scale, kBookWindowHeightXml * scale);
    LOGI("book window: x=%.1f y=%.1f w=%.1f h=%.1f scale=%.4f",
         getAbsolutePosition().x, getAbsolutePosition().y, size.x, size.y, scale);

    paginate(stripMarkup(body));
    setVisible(true);
    if (textRenderer) textRenderer->setBookStyle(true);
}

void UIBookReader::closeBook() {
    setVisible(false);
    pages.clear();
    bookTitle.clear();
    currentPage = 0;
    if (textRenderer) textRenderer->setBookStyle(false);
    if (onClose) onClose();
}

void UIBookReader::paginate(const std::string& body) {
    pages.clear();

    // book_menu.xml:104 sets book_page_1_text's <wrapwidth> from BookMenu.user4.
    // For a book, user0 is 1 (book_menu.xml:11 comment "false = scroll, true =
    // book"; 0x596067 writes user0 from the book record), so the <user4> node
    // book_menu.xml:15-19 evaluates to 0 + 510: the 260 is dropped by
    // <onlyifnot ... trait="user0"/>. 1b replaces kBookPageWidthXml with the
    // value supplied by the menu evaluator.
    const float canvasScale = menuScale();
    const float bodyWidth = kBookPageWidthXml * canvasScale;
    const float bodyScale = 0.85f;  // must match renderBody's renderText scale

    // A zero width would loop forever in wrapText; say why the page is unbroken so
    // the next run does not have to rediscover it.
    if (!textRenderer || bodyWidth <= 0.0f) {
        LOGI("paginate: no width (textRenderer=%p bodyWidth=%.2f) -> single page",
             static_cast<void*>(textRenderer), bodyWidth);
        pages.push_back(body);
        return;
    }

    const size_t bodyChars = utf8Offsets(body).size();

    // openBook() turns book style on right after paginate(), and that selects the
    // TKaisho CJK face the body is drawn with. Measure with it on so the wrapped
    // width matches the drawn width.
    textRenderer->setBookStyle(true);

    const std::vector<WrappedLine> lines =
        wrapText(body, bodyWidth, textRenderer, bodyScale);

    LOGI("paginate: bodyChars=%zu bodyWidth=%.2f scale=%.2f font=%s "
         "screen=%dx%d canvasScale=%.4f linesPerPage=unlimited lines=%zu",
         bodyChars, bodyWidth, bodyScale,
         textRenderer->getFontTypeName(textRenderer->getActiveFont()),
         screenWidth, screenHeight, canvasScale, lines.size());

    // 1a compares line breaks, not page boundaries, so every line lands on one
    // page. 1a-2 adds the real vertical cap (book_page_1_window height 600).
    for (size_t i = 0; i < lines.size(); ++i) {
        // Tab separated so the harness can diff this against the oracle row by row.
        LOGI("wrapline\t%zu\t%zu\t%zu\t%.2f", i, lines[i].startChar,
             lines[i].endChar, lines[i].width);
    }

    std::string page;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i > 0) page.push_back('\n');
        page += lines[i].text;
    }
    pages.push_back(std::move(page));
}

void UIBookReader::update(float deltaTime) {
    UIPanel::update(deltaTime);
}

bool UIBookReader::onTouchDown(float x, float y, int pointerId) {
    (void)pointerId;
    if (!isVisible() || !isEnabled()) return false;

    if (isInsideCloseButton(x, y)) {
        closeBook();
        return true;
    }

    if (isInsidePrevButton(x, y)) {
        if (currentPage > 0) currentPage--;
        return true;
    }

    if (isInsideNextButton(x, y)) {
        if (currentPage + 1 < static_cast<int>(pages.size())) currentPage++;
        return true;
    }

    return true;  // consume all touches while open
}

void UIBookReader::render() {
    if (!isVisible()) return;

    GLboolean depthTestEnabled;
    glGetBooleanv(GL_DEPTH_TEST, &depthTestEnabled);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    UIPanel::render();

    renderTitle();
    renderBody();
    renderPageFooter();

    if (depthTestEnabled) glEnable(GL_DEPTH_TEST);
}

void UIBookReader::renderTitle() {
    if (!textRenderer) return;

    const glm::vec2 cp = getContentPosition();
    const float bodyWidth = getBodyWidth();

    textRenderer->renderText(bookTitle, cp.x, cp.y,
        glm::vec3(PlaceholderAssets::Colors::BROWN_ACCENT), 1.15f);

    // Rule under the title
    UIDrawHelper::drawColoredQuad(
        cp.x, cp.y + 30.0f, bodyWidth, 1.5f,
        glm::vec4(PlaceholderAssets::Colors::BROWN_ACCENT.x,
                  PlaceholderAssets::Colors::BROWN_ACCENT.y,
                  PlaceholderAssets::Colors::BROWN_ACCENT.z, 0.6f),
        screenWidth, screenHeight);}

void UIBookReader::renderBody() {
    if (!textRenderer || pages.empty()) return;

    const glm::vec2 cp = getContentPosition();
    const float top = getBodyTop();
    const int page = std::clamp(currentPage, 0, static_cast<int>(pages.size()) - 1);

    float y = top;
    std::istringstream stream(pages[page]);
    std::string line;
    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        textRenderer->renderText(line, cp.x, y,
            glm::vec3(0.12f, 0.09f, 0.06f), 0.85f);
        y += LINE_H;
    }
}

void UIBookReader::renderPageFooter() {
    if (!textRenderer) return;

    const glm::vec2 cp = getContentPosition();
    const glm::vec2 cs = getContentSize();
    const float footerY = cp.y + cs.y - 34.0f;

    const std::string label = std::to_string(currentPage + 1) + " / " +
                              std::to_string(std::max<size_t>(1, pages.size()));
    textRenderer->renderText(label, cp.x + cs.x * 0.5f - 24.0f, footerY,
        glm::vec3(PlaceholderAssets::Colors::BROWN_ACCENT), 0.8f);

    const bool hasPrev = currentPage > 0;
    const bool hasNext = currentPage + 1 < static_cast<int>(pages.size());

    UIDrawHelper::drawColoredQuad(
        cp.x, footerY - 6.0f, 90.0f, 30.0f,
        glm::vec4(PlaceholderAssets::Colors::BROWN_ACCENT.x,
                  PlaceholderAssets::Colors::BROWN_ACCENT.y,
                  PlaceholderAssets::Colors::BROWN_ACCENT.z,
                  hasPrev ? 0.85f : 0.25f),
        screenWidth, screenHeight);
    textRenderer->renderText("< Prev", cp.x + 12.0f, footerY,
        glm::vec3(1.0f, 0.96f, 0.88f), 0.8f);

    UIDrawHelper::drawColoredQuad(
        cp.x + cs.x - 90.0f, footerY - 6.0f, 90.0f, 30.0f,
        glm::vec4(PlaceholderAssets::Colors::BROWN_ACCENT.x,
                  PlaceholderAssets::Colors::BROWN_ACCENT.y,
                  PlaceholderAssets::Colors::BROWN_ACCENT.z,
                  hasNext ? 0.85f : 0.25f),
        screenWidth, screenHeight);
    textRenderer->renderText("Next >", cp.x + cs.x - 78.0f, footerY,
        glm::vec3(1.0f, 0.96f, 0.88f), 0.8f);
}

float UIBookReader::getBodyTop() const {
    return getContentPosition().y + 44.0f;
}

float UIBookReader::menuScale() const {
    return std::min(static_cast<float>(screenWidth) / kMenuCanvasWidth,
                    static_cast<float>(screenHeight) / kMenuCanvasHeight);
}

float UIBookReader::getBodyWidth() const {
    return getContentSize().x;
}

bool UIBookReader::isInsidePrevButton(float x, float y) const {
    const glm::vec2 cp = getContentPosition();
    const glm::vec2 cs = getContentSize();
    const float footerY = cp.y + cs.y - 40.0f;
    return x >= cp.x && x <= cp.x + 90.0f &&
           y >= footerY && y <= footerY + 30.0f;
}

bool UIBookReader::isInsideNextButton(float x, float y) const {
    const glm::vec2 cp = getContentPosition();
    const glm::vec2 cs = getContentSize();
    const float footerY = cp.y + cs.y - 40.0f;
    return x >= cp.x + cs.x - 90.0f && x <= cp.x + cs.x &&
           y >= footerY && y <= footerY + 30.0f;
}

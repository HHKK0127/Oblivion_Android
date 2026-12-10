#include "text_wrap.h"

#include <algorithm>
#include <cmath>

#include "text_renderer.h"

namespace text_wrap {

std::string trimSpaces(const std::string& s) {
    size_t begin = 0;
    size_t end = s.size();
    while (begin < end && (s[begin] == ' ' || s[begin] == '\t' || s[begin] == '\r')) {
        ++begin;
    }
    while (end > begin &&
           (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r')) {
        --end;
    }
    return s.substr(begin, end - begin);
}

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

void appendWrappedParagraph(TextRenderer* renderer, const std::string& paragraph,
                            float maxWidth, float scale, std::vector<std::string>& out) {
    const std::vector<size_t> offsets = utf8Offsets(paragraph);
    const size_t count = offsets.size();
    if (count == 0) {
        out.push_back(std::string());
        return;
    }

    // canon (v721 B-2 / v736): break candidates are ' ' and '~'. A tab advances to the next
    // 75px stop (0x575F6F) and is never a candidate. Width is accumulated one codepoint at a
    // time so the tab stop and the candidates share the same cursor.
    constexpr float kTabStop = 75.0f;

    size_t start = 0;
    while (start < count) {
        size_t i = start;
        float x = 0.0f;
        size_t lastCand = std::string::npos;
        bool lastCandTilde = false;
        while (i < count) {
            const size_t end = (i + 1 < count) ? offsets[i + 1] : paragraph.size();
            const char c = paragraph[offsets[i]];
            float advance;
            if (c == '\t') {
                advance = kTabStop - std::fmod(x, kTabStop);
            } else {
                advance = renderer->getTextWidth(
                    paragraph.substr(offsets[i], end - offsets[i]), scale);
            }
            if (x + advance > maxWidth && i > start) {
                break;
            }
            x += advance;
            if (c == ' ') {
                lastCand = i;
                lastCandTilde = false;
            } else if (c == '~') {
                lastCand = i;
                lastCandTilde = true;
            }
            ++i;
        }

        if (i >= count) {
            std::string tail = paragraph.substr(offsets[start]);
            // A '~' that never became a break point is an invisible soft hyphen.
            tail.erase(std::remove(tail.begin(), tail.end(), '~'), tail.end());
            out.push_back(trimSpaces(tail));
            break;
        }

        if (lastCand != std::string::npos && lastCand > start) {
            std::string line = trimSpaces(
                paragraph.substr(offsets[start], offsets[lastCand] - offsets[start]));
            line.erase(std::remove(line.begin(), line.end(), '~'), line.end());
            if (lastCandTilde) line += "-";  // '~' -> "-" at the break (canon: "-\n")
            out.push_back(line);
            start = lastCand + 1;
        } else {
            // No candidate in range: split between codepoints and append '-' (canon).
            const size_t hard = (i > start) ? i : start + 1;
            std::string line = trimSpaces(
                paragraph.substr(offsets[start], offsets[hard] - offsets[start]));
            line.erase(std::remove(line.begin(), line.end(), '~'), line.end());
            line += "-";
            out.push_back(line);
            start = hard;
        }
        while (start < count && paragraph[offsets[start]] == ' ') {
            ++start;
        }
    }
}

std::vector<std::string> wrapText(TextRenderer* renderer, const std::string& text,
                                  float maxWidth, float scale, int maxLines) {
    std::vector<std::string> lines;
    if (renderer == nullptr) {
        lines.push_back(trimSpaces(text));
        return lines;
    }

    std::string paragraph;
    for (size_t i = 0; i <= text.size(); ++i) {
        if (i == text.size() || text[i] == '\n') {
            appendWrappedParagraph(renderer, paragraph, maxWidth, scale, lines);
            paragraph.clear();
        } else {
            paragraph.push_back(text[i]);
        }
    }
    if (lines.empty()) {
        lines.push_back(std::string());
    }
    // canon B-3: stop at wraplines and drop the rest, with no ellipsis. The line array
    // equivalent of "trim at the last newline" is resizing to maxLines.
    if (maxLines > 0 && static_cast<int>(lines.size()) > maxLines) {
        lines.resize(static_cast<size_t>(maxLines));
    }
    return lines;
}

}  // namespace text_wrap

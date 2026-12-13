#pragma once

#include "ui_panel.h"
#include "text_renderer.h"
#include <string>
#include <vector>
#include <functional>

/**
 * @brief Book reading UI
 *
 * Displays a book's title and body text on a parchment panel, with page
 * navigation for books longer than one screen. Text is supplied by the
 * caller (BookReader::getBookDescription()), so the panel stays free of
 * ESM and localization dependencies.
 */
class UIBookReader : public UIPanel {
public:
    using CloseCallback = std::function<void()>;

    explicit UIBookReader(const std::string& title = "");
    ~UIBookReader() override = default;

        using UIPanel::initialize;
        bool initialize(TextRenderer* textRenderer);

    /**
     * @brief Open a book
     * @param title Book title (already localized)
     * @param body Book body text (already localized)
     */
    void openBook(const std::string& title, const std::string& body);
    void closeBook();

    void update(float deltaTime) override;
    bool onTouchDown(float x, float y, int pointerId) override;
    bool onTouchUp(float x, float y, int pointerId = 0) override;
    void render() override;

    void setScreenSize(int w, int h) { screenWidth = w; screenHeight = h; }

    void setOnClose(CloseCallback cb) { onClose = std::move(cb); }

    const std::string& getBookTitle() const { return bookTitle; }
    int getPageCount() const { return static_cast<int>(pages.size()); }
    int getCurrentPage() const { return spread_; }

private:
    TextRenderer* textRenderer = nullptr;
    CloseCallback onClose;

    std::string bookTitle;
    std::vector<std::string> pages;
    int spread_ = 0;  // left page index of the spread (0,2,4,...)
    // One gesture = one page turn: DOWN fires, UP clears, close clears. Without
    // this a second pointer DOWN (or a re-dispatched DOWN) turns two pages.
    bool touchDown_ = false;

    int screenWidth  = 1080;
    int screenHeight = 1920;

    // book_menu.xml:105 <wraplimit> = 680 virtual px. The paginator does not
    // divide lines by a count: it adds each logical line's height and starts a
    // new page when the sum would exceed this cap (AO, 0x577946).
    static constexpr float kBookWrapLimitXml = 680.0f;
    static constexpr float kBookFontSize = 28.0f; // kingthings_regular.fnt offset 0
    // Line height per face, virtual px. 0xB12E08[font] = {35,35,30,60,60} maps to
    // the five .fnt faces; <user7>32 has no consuming instruction yet (#270), so
    // it is not used. Daedric/Handwritten are tall (60/66 px ink) and need 60.
    static constexpr float lineHeightVirtual(FontType f) {
        switch (f) {
            case FontType::TahomaBoldSmall: return 30.0f;
            case FontType::Daedric:         return 60.0f;
            case FontType::Handwritten:     return 60.0f;
            case FontType::KingthingsShadowed: return 35.0f;
            case FontType::KingthingsRegular:  return 35.0f;
            default:                        return 35.0f;
        }
    }
    // Effective TextRenderer fontScale for the body (advance_screen / advance_raw).
    // The original draws the .fnt at its design size and the page is scaled by
    // menuScale; the global readability multiplier (kDefaultFontSizeMultiplier)
    // is applied by the renderer, exactly as for every other UI face. Wrap and
    // draw share this one value, set in paginate().
    float bodyScale_ = 1.0f;

    void paginate(const std::string& body);
    void renderBody();
    void renderPageFooter();

    float getBodyTop() const;
    float menuScale() const;

    bool isInsidePrevButton(float x, float y) const;
    bool isInsideNextButton(float x, float y) const;
};

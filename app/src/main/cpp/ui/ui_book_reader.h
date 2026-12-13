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
    void render() override;

    void setScreenSize(int w, int h) { screenWidth = w; screenHeight = h; }

    void setOnClose(CloseCallback cb) { onClose = std::move(cb); }

    const std::string& getBookTitle() const { return bookTitle; }
    int getPageCount() const { return static_cast<int>(pages.size()); }
    int getCurrentPage() const { return currentPage; }

private:
    TextRenderer* textRenderer = nullptr;
    // The book body uses BookMenu.user5 (1-based font 1 = Kingthings_Regular).
    // Save the previous active font so closing the book restores the menu UI font.
    FontType previousFont_ = FontType::TahomaBoldSmall;
    bool previousFontSaved_ = false;
    CloseCallback onClose;

    std::string bookTitle;
    std::vector<std::string> pages;
    int currentPage = 0;

    int screenWidth  = 1080;
    int screenHeight = 1920;

    static constexpr float LINE_H = 32.0f;        // book_menu.xml:22 <user7>, virtual px
    static constexpr float kBookFontSize = 28.0f; // kingthings_regular.fnt offset 0
    // Effective TextRenderer fontScale for the body (advance_screen / advance_raw).
    // The original draws the .fnt at its design size and the page is scaled by
    // menuScale; the global readability multiplier (kDefaultFontSizeMultiplier)
    // is applied by the renderer, exactly as for every other UI face. Wrap and
    // draw share this one value, set in paginate().
    float bodyScale_ = 1.0f;
    float previousMultiplier_ = 1.0f;
    bool previousMultiplierSaved_ = false;

    void paginate(const std::string& body);
    void renderBody();
    void renderPageFooter();

    float getBodyTop() const;
    float menuScale() const;

    bool isInsidePrevButton(float x, float y) const;
    bool isInsideNextButton(float x, float y) const;
};

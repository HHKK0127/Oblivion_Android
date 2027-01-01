#pragma once

#include "ui_panel.h"
#include "text_renderer.h"
#include "../assets/dds_decode.h"
#include "book_image_cache.h"
#include "book_menu_traits.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <cstdint>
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

    // Resolves an <IMG src> to the texture size from the DDS header (#271).
    // False when the file cannot be read; the panel reserves the fallback
    // width and reports the per-book count. Rendering the image is out of scope.
    using ImageSizeResolver =
        std::function<bool(const std::string& src, uint32_t& width, uint32_t& height)>;
    // Resolves an <IMG src> to decoded RGBA for drawing (#273). The texture is
    // stretched onto the tag-sized quad, so this only supplies pixels.
    using ImageTextureResolver =
        std::function<bool(const std::string& src, oblivion::RgbaImage& out)>;
    // Supplies menus/book_menu.xml for #261 1b: wrapwidth and base font come
    // from the BookMenu traits evaluated through the menu XML interpreter.
    using MenuXmlLoader = std::function<bool(std::string& xml_out)>;

    explicit UIBookReader(const std::string& title = "");
    ~UIBookReader() override = default;

        using UIPanel::initialize;
        bool initialize(TextRenderer* textRenderer);

    /**
     * @brief Open a book
     * @param title Book title (already localized)
     * @param body Book body text (already localized)
     * @param flags BOOK DATA flags: 0x01 Scroll, 0x02 Can't be taken
     */
    void openBook(const std::string& title, const std::string& body,
                  uint8_t flags = 0);
    void setImageSizeResolver(ImageSizeResolver resolver) {
        imageSizeResolver_ = std::move(resolver);
    }
    void setImageTextureResolver(ImageTextureResolver resolver) {
        imageTextureResolver_ = std::move(resolver);
    }
    void setMenuXmlLoader(MenuXmlLoader loader) { menuXmlLoader_ = std::move(loader); }

    void closeBook();

    void update(float deltaTime) override;
    bool onTouchDown(float x, float y, int pointerId) override;
    bool onTouchMove(float x, float y, float dx, float dy,
                     int pointerId = 0) override;
    bool onTouchUp(float x, float y, int pointerId = 0) override;
    // Original BookMenu tick 0x595da0: wheel steps = -trunc(input/120) written
    // to vertical_scroll_marker.user9 (step 35 design px). Positive delta is
    // Android AXIS_VSCROLL (wheel up), which scrolls toward the top.
    void onScrollWheel(float delta);
    void scrollByWheelSteps(int steps);
    void render() override;

    void setScreenSize(int w, int h) { screenWidth = w; screenHeight = h; }

    void setOnClose(CloseCallback cb) { onClose = std::move(cb); }

    const std::string& getBookTitle() const { return bookTitle; }
    int getPageCount() const { return static_cast<int>(pages.size()); }
    int getCurrentPage() const { return spread_; }
    bool isScrollBook() const { return isScroll_; }
    float getScrollValue() const { return scrollValue_; }
    float getScrollMax() const { return scrollMax_; }

private:
    TextRenderer* textRenderer = nullptr;
    ImageSizeResolver imageSizeResolver_;
    ImageTextureResolver imageTextureResolver_;
    MenuXmlLoader menuXmlLoader_;
    CloseCallback onClose;

    // #261 1b: menus/book_menu.xml cached after the first successful load and
    // the traits evaluated from it for the book currently open.
    std::string bookMenuXml_;
    float pageWidthXml_ = oblivion::ui::kBookMenuFallbackPageWidth;
    float wrapWidthXml_ = oblivion::ui::kBookMenuFallbackPageWidth;
    FontType bodyFont_ = FontType::KingthingsRegular;

    // Book <IMG> textures (#273): the src table is built by stripMarkup, the
    // textures are uploaded lazily on the render thread and evicted by a
    // byte-budgeted LRU (book_image_cache.h).
    std::vector<std::string> imageSrcs_;
    std::unordered_map<std::string, GLuint> imageTextures_;
    std::unordered_map<std::string, std::pair<uint32_t, uint32_t>> imageTextureDims_;
    oblivion::BookImageCache imageCache_;
    GLuint acquireImageTexture(const std::string& src);
    void releaseImageTextures();
    void drawBookImage(uint32_t sourceIndex, float x, float y, uint32_t tagWidth,
                       uint32_t tagHeight, float scale);
    // Paper texture (book_background.dds, A4R4G4B4) kept outside the LRU cache.
    GLuint paperTexture_ = 0;
    GLuint acquirePaperTexture();
    void releasePaperTexture();

    std::string bookTitle;
    std::vector<std::string> pages;
    int spread_ = 0;  // left page index of the spread (0,2,4,...)
    // BOOK DATA flags, needed by book_take: <visible> is BookMenu.user3, which
    // BookMenu::Open sets from bit 1 (0x5960a5). While the parse is unavailable
    // the button is hidden, never shown for a book that cannot be taken.
    uint8_t bookFlags_ = 0;
    // Scroll layout (BOOK DATA flags & 0x01, #261.008). The scroll background
    // is 990x740 at ((960-740-148)/2)-25 = 11; text sits in book_scroll_window
    // (x115 y156 w530 h623) at text x10, y = -bar.user7.
    bool isScroll_ = false;
    float scrollValue_ = 0.0f;   // book_scroll_bar.user7 (design px)
    float scrollMax_ = 0.0f;     // max(0, text.height - 623 + 30)
    bool scrollDragging_ = false;
    float scrollDragStartY_ = 0.0f;
    float scrollDragStartValue_ = 0.0f;
    // One gesture = one page turn: DOWN fires, UP clears, close clears. Without
    // this a second pointer DOWN (or a re-dispatched DOWN) turns two pages.
    bool touchDown_ = false;

    int screenWidth  = 1080;
    int screenHeight = 1920;

    // book_menu.xml:105 <wraplimit> = 680 virtual px. The paginator does not
    // divide lines by a count: it adds each logical line's height and starts a
    // new page when the sum would exceed this cap (AO, 0x577946).
    // Paper geometry: the drawn rect is 1152x856 design px. TileImage's UV is
    // the tag-size sub-rectangle (0x58f1ac / v755): u = 0 + width/texW,
    // v = 0 + height/texH, NOT the content bbox (book_background bbox is
    // 1150x854 @ (1,0), measured in tmp/re/v905_img_pixels.md). So the quad
    // uses 1152/2048 x 856/1024 from (0,0).
    static constexpr float kPaperUvMinU = 0.0f;
    static constexpr float kPaperUvMinV = 0.0f;
    static constexpr float kPaperUvMaxU = 1152.0f / 2048.0f;
    static constexpr float kPaperUvMaxV = 856.0f / 1024.0f;

    static constexpr float kBookWrapLimitXml = 680.0f;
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
    void setScrollValue(float value, const char* source);
    bool scrollBarHit(float x, float y, bool& onMarker) const;

    float getBodyTop() const;
    float menuScale() const;

    // button_short.xml: width = child text.y (0) + child text.width, height 44.
    // The label is the only source of width, and the anchor is fixed:
    // take 50 (grows right), prev 553 (grows left), next 600 (right),
    // exit 1110 (grows left). Draw and hit test share this one rect.
    struct FooterButtonRect { float x0; float width; float y0; float height; };
    FooterButtonRect footerButtonRect(const char* label, float anchorXml,
                                      bool growLeft) const;
    bool isInsideFooterButton(const char* label, float anchorXml,
                              bool growLeft, float x, float y) const;
    bool isTakeVisible() const { return (bookFlags_ & 0x02) == 0; }
};

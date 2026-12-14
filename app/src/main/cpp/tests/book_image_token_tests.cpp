// Book <IMG> token + DDS header helpers (#271).
//
// The token is the only thing that keeps an image from disappearing between
// stripMarkup and wrapText; these tests pin its wire form, the removal used at
// draw time, and the header-only DDS size read.

#include "book_image_token_tests.h"

#include "../assets/dds_header.h"
#include "../ui/book_image_token.h"
#include "../ui/book_image_path.h"

#include <chrono>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace {

std::vector<uint8_t> makeDdsHeader(uint32_t width, uint32_t height) {
    std::vector<uint8_t> data(128, 0);
    std::memcpy(data.data(), "DDS ", 4);
    const uint32_t headerSize = 124;
    std::memcpy(data.data() + 4, &headerSize, 4);
    std::memcpy(data.data() + 12, &height, 4);
    std::memcpy(data.data() + 16, &width, 4);
    return data;
}

}  // namespace

void BookImageTokenTests::record(const std::string& name, bool passed,
                                 const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int BookImageTokenTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int BookImageTokenTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string BookImageTokenTests::getSummary() const {
    std::string out = "Book Image Token Test Results\n"
                      "Total: " + std::to_string(results.size()) +
                      " | Pass: " + std::to_string(getPassCount()) +
                      " | Fail: " + std::to_string(getFailCount());
    for (const auto& r : results) {
        if (!r.passed) {
            out += "\nFAILED: " + r.testName;
            if (!r.message.empty()) out += " (" + r.message + ")";
        }
    }
    return out;
}

bool BookImageTokenTests::runAllTests() {
    results.clear();
    const auto t0 = std::chrono::high_resolution_clock::now();

    // 1. Token wire form: start + 4 hex + end, 6 bytes, width recovered.
    {
        const std::string token = oblivion::makeImageToken(512);
        record("token is six bytes", token.size() == oblivion::kImageTokenLength);
        uint32_t width = 0;
        record("token decodes back to its width",
               oblivion::readImageTokenAt(token, 0, width) && width == 512);
        record("token width is hex", token == std::string("\x02" "0200" "\x03"));

        const std::string zero = oblivion::makeImageToken(0);
        record("zero-width token still parses",
               oblivion::readImageTokenAt(zero, 0, width) && width == 0);

        const std::string clamped = oblivion::makeImageToken(70000);
        record("width clamps at FFFF",
               oblivion::readImageTokenAt(clamped, 0, width) && width == 0xFFFF);
    }

    // 2. Malformed tokens are ordinary text, not silent drops.
    {
        uint32_t width = 0;
        record("missing end byte is rejected",
               !oblivion::readImageTokenAt(std::string("\x02" "0200" "x"), 0, width));
        record("bad hex digit is rejected",
               !oblivion::readImageTokenAt(std::string("\x02" "02g0" "\x03"), 0, width));
        record("short buffer is rejected",
               !oblivion::readImageTokenAt(std::string("\x02" "02"), 0, width));
        record("wrong start byte is rejected",
               !oblivion::readImageTokenAt(std::string("x" "0200" "\x03"), 0, width));
    }

    // 3. Draw-time strip removes every token and nothing else.
    {
        const std::string text = std::string("a") + oblivion::makeImageToken(512) +
                                 "b" + oblivion::makeImageToken(64) + "c";
        record("tokens are stripped, text kept",
               oblivion::stripImageTokens(text) == "abc");
        record("plain text is unchanged",
               oblivion::stripImageTokens("hello") == "hello");
    }

    // 4. DDS header read: width from offset 16, height from 12.
    {
        const auto data = makeDdsHeader(512, 256);
        oblivion::DdsDimensions dims;
        record("DDS header gives width x height",
               oblivion::readDdsDimensions(data.data(), data.size(), dims) &&
               dims.width == 512 && dims.height == 256);

        auto badMagic = data;
        std::memcpy(badMagic.data(), "PNG ", 4);
        record("non-DDS magic is rejected",
               !oblivion::readDdsDimensions(badMagic.data(), badMagic.size(), dims));

        auto badSize = data;
        const uint32_t wrong = 100;
        std::memcpy(badSize.data() + 4, &wrong, 4);
        record("wrong header size is rejected",
               !oblivion::readDdsDimensions(badSize.data(), badSize.size(), dims));

        record("short buffer is rejected",
               !oblivion::readDdsDimensions(data.data(), 10, dims));

        const auto zeroWidth = makeDdsHeader(0, 256);
        record("zero width is rejected",
               !oblivion::readDdsDimensions(zeroWidth.data(), zeroWidth.size(), dims));
    }

    // 5b. Book src -> archive path mapping (#273).
    {
        record("Book/ src maps to textures/menus/book",
               oblivion::bookImageArchivePath("Book/ElderScroll01.dds") ==
                   "textures/menus/book/elderscroll01.dds");
        record("nested fancy_font keeps its folder",
               oblivion::bookImageArchivePath("Book/fancy_font/a_70x61.dds") ==
                   "textures/menus/book/fancy_font/a_70x61.dds");
        record("backslash and case are normalised",
               oblivion::bookImageArchivePath("bOoK\\MadnessArmor.dds") ==
                   "textures/menus/book/madnessarmor.dds");
        record("non-Book src is not remapped",
               oblivion::bookImageArchivePath("Textures/foo.dds").empty());
        record("too-short src is not remapped",
               oblivion::bookImageArchivePath("Bo").empty());
    }
    // 5. The fallback width is smaller than a book page (510 design px).
    {
        record("fallback width fits inside a page",
               oblivion::kBookImageFallbackWidth > 0 &&
               oblivion::kBookImageFallbackWidth < 510);
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    record("suite completed", true, "",
           std::chrono::duration<float, std::milli>(t1 - t0).count());
    return getFailCount() == 0;
}

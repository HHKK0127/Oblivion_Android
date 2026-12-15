// Book <IMG> token + DDS header helpers (#271).
//
// The token is the only thing that keeps an image from disappearing between
// stripMarkup and wrapText; these tests pin its wire form, the removal used at
// draw time, and the header-only DDS size read.

#include "book_image_token_tests.h"

#include "../assets/dds_header.h"
#include "../ui/book_image_token.h"
#include "../ui/book_image_path.h"
#include "../ui/book_image_uv.h"

#include <chrono>
#include <cmath>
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

    // 1. Token wire form: start + width + height + src index + end, 14 bytes.
    {
        const std::string token = oblivion::makeImageToken(512, 650, 7);
        record("token is fourteen bytes", token.size() == oblivion::kImageTokenLength);
        oblivion::BookImageToken read;
        record("token decodes back to its fields",
               oblivion::readImageTokenAt(token, 0, read) && read.width == 512 &&
                   read.height == 650 && read.sourceIndex == 7);
        record("token fields are hex",
               token == std::string("\x02" "0200" "028a" "0007" "\x03"));

        const std::string zero = oblivion::makeImageToken(0, 0, 0);
        record("zero token still parses",
               oblivion::readImageTokenAt(zero, 0, read) && read.width == 0 &&
                   read.height == 0 && read.sourceIndex == 0);

        const std::string clamped = oblivion::makeImageToken(70000, 70000, 70000);
        record("fields clamp at FFFF",
               oblivion::readImageTokenAt(clamped, 0, read) && read.width == 0xFFFF &&
                   read.height == 0xFFFF && read.sourceIndex == 0xFFFF);

        const std::string text = std::string("ab") + oblivion::makeImageToken(78, 61, 3);
        record("token is found at a non-zero offset",
               oblivion::readImageTokenAt(text, 2, read) && read.width == 78 &&
                   read.height == 61 && read.sourceIndex == 3);
    }

    // 2. Malformed tokens are ordinary text, not silent drops.
    {
        oblivion::BookImageToken read;
        record("missing end byte is rejected",
               !oblivion::readImageTokenAt(
                   std::string("\x02" "0200" "028a" "0007" "x"), 0, read));
        record("bad hex digit is rejected",
               !oblivion::readImageTokenAt(
                   std::string("\x02" "02g0" "028a" "0007" "\x03"), 0, read));
        record("short buffer is rejected",
               !oblivion::readImageTokenAt(std::string("\x02" "02"), 0, read));
        record("wrong start byte is rejected",
               !oblivion::readImageTokenAt(
                   std::string("x" "0200" "028a" "0007" "\x03"), 0, read));
        record("truncated tail is rejected",
               !oblivion::readImageTokenAt(
                   std::string("\x02" "0200" "028a" "0007"), 0, read));
    }

    // 3. Draw-time strip removes every token and nothing else.
    {
        const std::string text = std::string("a") + oblivion::makeImageToken(512, 650, 0) +
                                 "b" + oblivion::makeImageToken(64, 61, 1) + "c";
        record("tokens are stripped, text kept",
               oblivion::stripImageTokens(text) == "abc");
        record("plain text is unchanged",
               oblivion::stripImageTokens("hello") == "hello");
        record("adjacent tokens both strip",
               oblivion::stripImageTokens(oblivion::makeImageToken(1, 2, 3) +
                                          oblivion::makeImageToken(4, 5, 6)) == "");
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
    // 6. IMG UV: top-left crop (size / texture size), clamped at 1.0 (#273).
    {
        float u = 0.0f, v = 0.0f;
        oblivion::bookImageUvMax(62, 62, 64, 64, u, v);
        record("62x62 tag on 64x64 texture crops at 62/64",
               std::fabs(u - 62.0f / 64.0f) < 1e-6f && std::fabs(v - 62.0f / 64.0f) < 1e-6f);
        oblivion::bookImageUvMax(490, 650, 512, 1024, u, v);
        record("490x650 tag on 512x1024 texture crops to 490/512 x 650/1024",
               std::fabs(u - 490.0f / 512.0f) < 1e-6f &&
                   std::fabs(v - 650.0f / 1024.0f) < 1e-6f);
        oblivion::bookImageUvMax(78, 61, 64, 64, u, v);
        record("78x61 tag on 64x64 texture clamps to 1.0",
               u == 1.0f && std::fabs(v - 61.0f / 64.0f) < 1e-6f);
        oblivion::bookImageUvMax(100, 100, 0, 0, u, v);
        record("unknown texture size falls back to full UV", u == 1.0f && v == 1.0f);
        oblivion::bookImageUvMax(512, 1024, 512, 1024, u, v);
        record("matching tag and texture is exactly 1.0", u == 1.0f && v == 1.0f);
    }

    record("suite completed", true, "",
           std::chrono::duration<float, std::milli>(t1 - t0).count());
    return getFailCount() == 0;
}

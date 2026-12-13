// Extension classification for the scan-time report (#269).
//
// Two lists (readable / known-but-unread) plus "unknown" for everything else.
// These tests pin the three-way split and the two behaviours that matter:
// a known-but-unread extension is reported, a readable one is not.

#include "asset_extension_tests.h"

#include "../assets/asset_extensions.h"

#include <chrono>
#include <string>
#include <vector>

void AssetExtensionTests::record(const std::string& name, bool passed,
                                 const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int AssetExtensionTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int AssetExtensionTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string AssetExtensionTests::getSummary() const {
    std::string out = "Asset Extension Test Results\n"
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

bool AssetExtensionTests::runAllTests() {
    results.clear();
    const auto t0 = std::chrono::high_resolution_clock::now();

    // 1. Readable: a loader exists, so no report line may be produced.
    {
        for (const char* ext : {"nif", "dds", "xml", "fnt", "mp3", "wav", "lip", "lod"}) {
            record(std::string("supported: ") + ext,
                   oblivion::classifyAssetExtension(ext) ==
                       oblivion::AssetExtensionKind::kSupported);
        }
    }

    // 2. Known but unread: reported, and .tex stays visible for the font work.
    {
        for (const char* ext : {"kf", "egm", "spt", "tri", "cmp", "egt", "scc", "tex",
                                "txt", "obj", "kfm", "ifl", "fim", "html", "bat",
                                "ctl", "psd"}) {
            record(std::string("known but unread: ") + ext,
                   oblivion::classifyAssetExtension(ext) ==
                       oblivion::AssetExtensionKind::kKnownUnimplemented);
        }
    }

    // 3. Neither list: unknown, so a list that fell behind is visible.
    {
        record("unknown extension is classified unknown",
               oblivion::classifyAssetExtension("xyz") ==
                   oblivion::AssetExtensionKind::kUnknown);
    }

    // 4. Normalisation: leading dot and case do not matter.
    {
        record("uppercase extension matches", oblivion::isSupportedAssetExtension("NIF"));
        record("leading dot matches", oblivion::isSupportedAssetExtension(".DDS"));
        record("normalise strips dot and lowercases",
               oblivion::normalizeAssetExtension(".LiP") == "lip");
    }

    // 5. Report input: known-but-unread and unknown are counted, supported dropped.
    {
        const std::vector<std::string> input = {
            "nif", "kf", "KF", ".egm", "kf", "", "lod", "tex", "tex", "xyz",
        };
        const auto counts = oblivion::countUnsupportedExtensions(input);
        record("only unread extensions are counted", counts.size() == 4);
        record("counts are per extension and sorted",
               counts.size() == 4 && counts[0].extension == "egm" && counts[0].files == 1 &&
               counts[1].extension == "kf" && counts[1].files == 3 &&
               counts[2].extension == "tex" && counts[2].files == 2 &&
               counts[3].extension == "xyz" && counts[3].files == 1);
        record("known-but-unread keeps its kind",
               counts.size() == 4 && counts[1].kind ==
                   oblivion::AssetExtensionKind::kKnownUnimplemented);
        record("unknown keeps its kind",
               counts.size() == 4 &&
                   counts[3].kind == oblivion::AssetExtensionKind::kUnknown);
    }

    // 6. Readable-only input: no report lines.
    {
        record("all-supported input yields no report",
               oblivion::countUnsupportedExtensions({"nif", "dds", "xml"}).empty());
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    record("suite completed", true, "",
           std::chrono::duration<float, std::milli>(t1 - t0).count());
    return getFailCount() == 0;
}

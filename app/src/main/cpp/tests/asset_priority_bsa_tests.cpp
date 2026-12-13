// Real-archive loose vs BSA priority (#264).
//
// The synthetic rule is pinned by AssetPathTests case 14 (asset_priority.h).
// This suite repeats the same pick through AssetManager against a shipped
// "Oblivion - Misc.bsa" to confirm the engine path agrees with the rule.

#include "asset_priority_bsa_tests.h"

#include "../assets/asset_manager.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>

namespace {

namespace fs = std::filesystem;

// Locate a real archive without hard-coding one machine's install.
std::string resolveArchivePath() {
    std::error_code ec;
    if (const char* direct = std::getenv("OBLIVION_TEST_BSA")) {
        if (*direct != '\0' && fs::exists(direct, ec)) return direct;
    }
    if (const char* dataDir = std::getenv("OBLIVION_DATA_DIR")) {
        const fs::path candidate = fs::path(dataDir) / "Oblivion - Misc.bsa";
        if (fs::exists(candidate, ec)) return candidate.string();
    }
    const fs::path steamDefault =
        "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion - Misc.bsa";
    if (fs::exists(steamDefault, ec)) return steamDefault.string();
    return {};
}

}  // namespace

void AssetPriorityBsaTests::record(const std::string& name, bool passed,
                                   const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int AssetPriorityBsaTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int AssetPriorityBsaTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string AssetPriorityBsaTests::getSummary() const {
    if (skipped) {
        return "Asset Priority BSA Test Results\n"
               "Total: 0 | Pass: 0 | Fail: 0 | SKIPPED (no BSA found: set OBLIVION_TEST_BSA or OBLIVION_DATA_DIR)";
    }
    return "Asset Priority BSA Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool AssetPriorityBsaTests::runAllTests() {
    results.clear();
    skipped = false;
    const auto t0 = std::chrono::high_resolution_clock::now();

    const std::string bsaPath = resolveArchivePath();
    if (bsaPath.empty()) {
        skipped = true;
        std::printf("[AssetPriorityBsaTests] 0 run / SKIPPED (no BSA found: "
                    "set OBLIVION_TEST_BSA or OBLIVION_DATA_DIR)\n");
        return true;
    }

    std::error_code ec;
    const fs::path dir = fs::temp_directory_path(ec) / "oblivion_asset_priority_bsa";
    fs::remove_all(dir, ec);
    fs::create_directories(dir / "menus", ec);

    // Read-only guard: the archive's own mtime must not move.
    const auto archiveTimeBefore = fs::last_write_time(bsaPath, ec);

    AssetManager assets;
    const bool opened = assets.loadArchive(bsaPath);
    record("real BSA opens", opened);
    if (opened) {
        assets.setDataPath(dir.string());
        const auto bsaData = assets.loadFileData("menus/book_menu.xml");
        const std::string bsaText(bsaData.begin(), bsaData.end());
        const auto archiveTime = fs::last_write_time(bsaPath, ec);
        const fs::path loose = dir / "menus" / "book_menu.xml";
        {
            std::ofstream out(loose);
            out << "LOOSE-CONTENT";
        }
        auto readLoose = [&]() {
            const auto data = assets.loadFileData("menus/book_menu.xml");
            return std::string(data.begin(), data.end());
        };

        // Only the temp-dir loose file's mtime is written below.
        fs::last_write_time(loose, archiveTime + std::chrono::seconds(100), ec);
        record("loose newer wins", readLoose() == "LOOSE-CONTENT");

        fs::last_write_time(loose, archiveTime - std::chrono::seconds(100), ec);
        record("loose older loses", readLoose() == bsaText);

        fs::last_write_time(loose, archiveTime, ec);
        record("equal mtime goes to the BSA", readLoose() == bsaText);

        assets.setInvalidateOlderFiles(false);
        fs::last_write_time(loose, archiveTime + std::chrono::seconds(100), ec);
        record("bInvalidate=0 keeps the BSA", readLoose() == bsaText);

        assets.setInvalidateOlderFiles(true);
        record("fileExists agrees with the pick", assets.fileExists("menus/book_menu.xml"));

        const auto archiveTimeAfter = fs::last_write_time(bsaPath, ec);
        record("archive mtime untouched", archiveTimeBefore == archiveTimeAfter);
    }

    fs::remove_all(dir, ec);

    const auto t1 = std::chrono::high_resolution_clock::now();
    const float totalMs = std::chrono::duration<float, std::milli>(t1 - t0).count();
    std::printf("[AssetPriorityBsaTests] finished in %.1f ms\n", totalMs);

    return getFailCount() == 0;
}

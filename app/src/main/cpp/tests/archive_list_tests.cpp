// sArchiveList parsing and archive search order (#266).
//
// The renderer cannot run on the host, so the pieces it delegates are pinned
// here: the comma split with the 255-character cut, the default-table fallback,
// the load order surviving AssetManager::loadArchive, and the direction flag
// used by pickAsset().

#include "archive_list_tests.h"

#include "../assets/archive_list.h"
#include "../assets/asset_manager.h"
#include "../system/oblivion_ini.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <string>
#include <vector>

namespace {

namespace fs = std::filesystem;

std::string fileName(const std::string& path) {
    return fs::path(path).filename().string();
}

bool hasName(const std::vector<std::string>& names, const std::string& want) {
    return std::find(names.begin(), names.end(), want) != names.end();
}

}  // namespace

void ArchiveListTests::record(const std::string& name, bool passed,
                              const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int ArchiveListTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int ArchiveListTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string ArchiveListTests::getSummary() const {
    std::string out = "Archive List Test Results\n"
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

bool ArchiveListTests::runAllTests() {
    results.clear();
    const auto t0 = std::chrono::high_resolution_clock::now();

    // 1. Comma split keeps file order, trims spaces, drops empty entries.
    {
        const oblivion::ArchiveList list =
            oblivion::parseArchiveList("  Oblivion - Meshes.bsa ,\tOblivion - Misc.bsa,, ,A.bsa");
        record("list keeps file order", list.names.size() == 3 &&
               list.names[0] == "Oblivion - Meshes.bsa" &&
               list.names[1] == "Oblivion - Misc.bsa" &&
               list.names[2] == "A.bsa");
        record("list drops empty entries", !hasName(list.names, ""));
        record("short list is not truncated", !list.truncated);
    }

    // 2. Over 255 characters: cut at the limit and say so.
    {
        const std::string longName(100, 'x');
        const std::string raw = longName + ".bsa, " + longName + ".bsa, " + longName + ".bsa";
        const oblivion::ArchiveList list = oblivion::parseArchiveList(raw);
        record("over-long list reports truncation", list.truncated);
        std::size_t consumed = 0;
        for (const auto& n : list.names) consumed += n.size() + 2;  // name + ", "
        record("truncated list stays under the limit",
               consumed <= oblivion::kArchiveListMaxChars + 2);
        record("truncated list keeps whole entries",
               list.names.size() == 2 && list.names[0] == longName + ".bsa");
    }

    // 2b. The cut lands right after a comma (position 255 is the separator):
    //     the last complete entry must survive and the partial tail is dropped.
    {
        const std::string kept(254, 'y');            // 254 chars
        const std::string raw = kept + ",Dropped.bsa";  // comma at index 254
        const oblivion::ArchiveList list = oblivion::parseArchiveList(raw);
        record("cut right after a comma keeps the complete entry",
               list.truncated && list.names.size() == 1 && list.names[0] == kept);

        const std::string exact(256, 'z');  // exactly the limit: no truncation
        const oblivion::ArchiveList fit = oblivion::parseArchiveList(exact);
        record("exactly 256 chars is not truncated", !fit.truncated && fit.names.size() == 1);

        // 257 chars: one past the limit, cut exactly after a comma at index 255,
        // so the last complete entry survives and the partial tail is dropped.
        const std::string kept255(255, 'q');
        const oblivion::ArchiveList over = oblivion::parseArchiveList(kept255 + ",X");
        record("257 chars truncates but keeps the complete entry",
               over.truncated && over.names.size() == 1 && over.names[0] == kept255);
    }

    // 3. Search order both ways (entry point for pickAsset's priority).
    {
        const auto first = oblivion::archiveSearchOrder(3, oblivion::ArchivePriority::kFirstListed);
        const auto last = oblivion::archiveSearchOrder(3, oblivion::ArchivePriority::kLastListed);
        record("first-listed probes index 0 first", first.size() == 3 && first[0] == 0 && first[2] == 2);
        record("last-listed probes the last index first", last.size() == 3 && last[0] == 2 && last[2] == 0);
        record("empty archive list probes nothing", oblivion::archiveSearchOrder(0, oblivion::ArchivePriority::kFirstListed).empty());
    }

    // 4. No Oblivion.ini: the merged default table answers with the six base
    //    archives, in the shipped order.
    {
        oblivion::OblivionIni ini;
        const bool loaded = ini.load_file("this/file/does/not/exist/Oblivion.ini");
        record("missing INI does not load", !loaded);
        record("sArchiveList falls back to the default table",
               ini.source_of("Archive", "sArchiveList") == oblivion::OblivionIni::ValueSource::kDefault);
        const oblivion::ArchiveList list =
            oblivion::parseArchiveList(ini.get_string("Archive", "sArchiveList"));
        record("default list has six base archives", list.names.size() == 6);
        record("default list starts with Meshes",
               !list.names.empty() && list.names.front() == "Oblivion - Meshes.bsa");
        record("default list ends with Misc",
               !list.names.empty() && list.names.back() == "Oblivion - Misc.bsa");
    }

    // 5. INI file wins over the default table.
    {
        oblivion::OblivionIni ini;
        ini.load_from_string("[Archive]\nsArchiveList=A.bsa, B.bsa\n");
        const oblivion::ArchiveList list =
            oblivion::parseArchiveList(ini.get_string("Archive", "sArchiveList"));
        record("file list replaces the defaults", list.names.size() == 2 &&
               list.names[0] == "A.bsa" && list.names[1] == "B.bsa");
    }

    // 8. Sticky start helper (#272): the archive that answered last time is
    //    probed first; -1 and a missing index keep the normal order.
    {
        const auto rotated = oblivion::rotateSearchOrder({0, 1, 2}, 1);
        record("sticky rotates to the last hit",
               rotated.size() == 3 && rotated[0] == 1 && rotated[2] == 0);
        record("-1 keeps the normal order",
               oblivion::rotateSearchOrder({0, 1, 2}, -1) == std::vector<std::size_t>{0, 1, 2});
        record("missing index keeps the normal order",
               oblivion::rotateSearchOrder({0, 2}, 1) == std::vector<std::size_t>{0, 2});
    }
    // 6. Load order survives loadArchive, and a missing name between two real
    //    ones only skips itself (the DLC-not-installed case).
    {
        std::error_code ec;
        const fs::path fixture = "docs/evidence/fixtures/minimal.bsa";
        if (!fs::exists(fixture, ec)) {
            record("fixture minimal.bsa available", false, "docs/evidence/fixtures/minimal.bsa missing");
        } else {
            const fs::path dir = fs::temp_directory_path(ec) / "oblivion_archive_list";
            fs::remove_all(dir, ec);
            fs::create_directories(dir, ec);
            fs::copy_file(fixture, dir / "A.bsa", fs::copy_options::overwrite_existing, ec);
            fs::copy_file(fixture, dir / "B.bsa", fs::copy_options::overwrite_existing, ec);

            {
                AssetManager assets;
                assets.setDataPath(dir.string());
                const bool a = assets.loadArchive("A.bsa");
                const bool missing = assets.loadArchive("NotInstalled.bsa");
                const bool b = assets.loadArchive("B.bsa");
                record("listed archives load in order", a && !missing && b);
                const auto paths = assets.getArchivePaths();
                record("only the existing archives are kept", paths.size() == 2);
                record("load order is the list order",
                       paths.size() == 2 && fileName(paths[0]) == "A.bsa" &&
                       fileName(paths[1]) == "B.bsa");
            }

            // 7. The priority flag moves the same plugin BSA to the answering
            //    end in both directions. A fresh manager per run keeps the
            //    starting archive set identical, so the two are symmetric.
            auto orderAfterPluginReorder = [&](oblivion::ArchivePriority priority) {
                AssetManager assets;
                assets.setDataPath(dir.string());
                assets.setArchivePriority(priority);
                assets.loadArchive("A.bsa");
                assets.loadArchive("B.bsa");
                assets.reorderArchivesByPluginOrder({"B.esp"});
                std::vector<std::string> order;
                for (const auto& path : assets.getArchivePaths()) {
                    order.push_back(fileName(path));
                }
                return order;
            };
            const auto first = orderAfterPluginReorder(oblivion::ArchivePriority::kFirstListed);
            const auto last = orderAfterPluginReorder(oblivion::ArchivePriority::kLastListed);
            record("first-listed mode puts the plugin BSA first",
                   first.size() == 2 && first[0] == "B.bsa" && first[1] == "A.bsa");
            record("last-listed mode puts the plugin BSA last",
                   last.size() == 2 && last[0] == "A.bsa" && last[1] == "B.bsa");

            // 9. Sticky cache (#272): the same file exists in both archives, so
            //    the answering index alone shows which archive was probed first.
            {
                AssetManager sticky;
                sticky.setDataPath(dir.string());
                sticky.loadArchive("A.bsa");
                sticky.loadArchive("B.bsa");
                const BSArchive* firstArchive = sticky.getArchive(0);
                record("fixture archive has a file to look up",
                       firstArchive != nullptr && !firstArchive->getFiles().empty());
                if (firstArchive != nullptr && !firstArchive->getFiles().empty()) {
                    const std::string lookup = firstArchive->getFiles().front().fullPath;
                    sticky.loadFileData(lookup);
                    record("first lookup hits archive 0", sticky.lastHitArchiveIndex() == 0);

                    sticky.setArchivePriority(oblivion::ArchivePriority::kLastListed);
                    sticky.loadFileData(lookup);
                    record("sticky overrides the last-listed start",
                           sticky.lastHitArchiveIndex() == 0);

                    AssetManager sticky2;
                    sticky2.setDataPath(dir.string());
                    sticky2.setArchivePriority(oblivion::ArchivePriority::kLastListed);
                    sticky2.loadArchive("A.bsa");
                    sticky2.loadArchive("B.bsa");
                    sticky2.loadFileData(lookup);
                    record("last-listed hits archive 1", sticky2.lastHitArchiveIndex() == 1);
                    sticky2.setArchivePriority(oblivion::ArchivePriority::kFirstListed);
                    sticky2.loadFileData(lookup);
                    record("sticky keeps archive 1 after flipping to first-listed",
                           sticky2.lastHitArchiveIndex() == 1);
                    sticky2.closeAllArchives();
                    record("closing archives clears the sticky index",
                           sticky2.lastHitArchiveIndex() == -1);
                }
            }

            fs::remove_all(dir, ec);
        }
    }
    const auto t1 = std::chrono::high_resolution_clock::now();
    const float totalMs = std::chrono::duration<float, std::milli>(t1 - t0).count();
    record("suite completed", true, "", totalMs);
    return getFailCount() == 0;
}

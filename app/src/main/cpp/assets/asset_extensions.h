#pragma once

// Which asset extensions the port can read, which are known but unread, and
// which are neither (#269).
//
// Two lists, never one:
//   kSupportedAssetExtensions      - a loader exists, so no report line.
//   kKnownUnimplementedExtensions  - the format is known (UESP/inventory) but the
//                                    port has no reader yet; reported once per scan.
// Anything in neither list is UNCKNOWN: reported as well, because that is what
// catches a list that fell behind (a new format shipped by a mod).
//
// Moving an extension after wiring its loader is the only edit: remove it from
// kKnownUnimplementedExtensions and add it to kSupportedAssetExtensions. There is
// no separate "stop logging" line to delete.
//
// Handled today, with the entry point that reads them:
//   nif  - AssetManager::loadNifMesh / NifParser
//   dds  - AssetManager::loadDDSTexture / DDSLoader
//   xml  - menu XML (loadFileData "menus/...")
//   fnt  - TextRenderer::loadOblivionFnt (INI Fonts\*.fnt)
//   mp3/wav - AudioManager BSA extraction (sound_definitions.json only lists these)
//   lip  - LipSyncDecoder (renderer dialogue path)
//   lod  - original object LOD (distantlod/*.lod)
//   kf   - NIFParser::parseKFData (U1 companion animation sequence)
//
// Known but unread:
//   egm/spt/tri/cmp/egt/scc/obj/kfm/ifl/fim/html/bat/ctl/psd - no loader path
//   tex  - Bethesda font texture (pairs with .fnt; cs-extra-fonts-menuque.md:12).
//          The font work is still evolving, so keep it visible.
//   txt  - BSA text assets; plugins.txt lives on disk, not in an archive.

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace oblivion {

inline constexpr const char* const kSupportedAssetExtensions[] = {
    "nif", "dds", "xml", "fnt", "mp3", "wav", "lip", "lod", "kf",
};

inline constexpr const char* const kKnownUnimplementedExtensions[] = {
    "egm", "spt", "tri", "cmp", "egt", "scc", "tex", "txt",
    "obj", "kfm", "ifl", "fim", "html", "bat", "ctl", "psd",
};

enum class AssetExtensionKind : unsigned char {
    kSupported = 0,
    kKnownUnimplemented = 1,
    kUnknown = 2,
};

/// Lowercase, no leading dot. Empty stays empty.
inline std::string normalizeAssetExtension(const std::string& extension) {
    std::string out = extension;
    if (!out.empty() && out.front() == '.') {
        out.erase(out.begin());
    }
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return out;
}

inline AssetExtensionKind classifyAssetExtension(const std::string& extension) {
    const std::string ext = normalizeAssetExtension(extension);
    for (const char* supported : kSupportedAssetExtensions) {
        if (ext == supported) {
            return AssetExtensionKind::kSupported;
        }
    }
    for (const char* known : kKnownUnimplementedExtensions) {
        if (ext == known) {
            return AssetExtensionKind::kKnownUnimplemented;
        }
    }
    return AssetExtensionKind::kUnknown;
}

inline bool isSupportedAssetExtension(const std::string& extension) {
    return classifyAssetExtension(extension) == AssetExtensionKind::kSupported;
}

struct ExtensionCount {
    std::string extension;
    std::size_t files = 0;
    AssetExtensionKind kind = AssetExtensionKind::kUnknown;
};

/// Counts every extension with no reader (known-unimplemented and unknown) and
/// returns them sorted by name, so the log order is stable across runs and
/// archive order. Supported extensions are dropped.
inline std::vector<ExtensionCount> countUnsupportedExtensions(
    const std::vector<std::string>& extensions) {
    std::map<std::string, ExtensionCount> counts;
    for (const auto& raw : extensions) {
        const std::string ext = normalizeAssetExtension(raw);
        if (ext.empty()) {
            continue;
        }
        const AssetExtensionKind kind = classifyAssetExtension(ext);
        if (kind == AssetExtensionKind::kSupported) {
            continue;
        }
        auto& entry = counts[ext];
        entry.extension = ext;
        entry.kind = kind;
        entry.files++;
    }
    std::vector<ExtensionCount> out;
    out.reserve(counts.size());
    for (const auto& [name, count] : counts) {
        out.push_back(count);
    }
    return out;
}

}  // namespace oblivion

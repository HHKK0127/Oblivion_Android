#pragma once

// Maps a book <IMG src> to its archive path (#273).
//
// Vanilla srcs are relative to "Book\\" (e.g. "Book\\ElderScroll01.dds",
// "Book/fancy_font/a_70x61.dds"), but the shipped archives store them under
// "textures/menus/book/". The archive ships three variants of the same files:
// menus (content at 1:1), menus80 (same canvas but the content scaled to 0.8,
// measured 0.805/0.803 over 56 pairs) and menus50 (half resolution). The base
// variant is the default: it is the superset (paper/mark exist only there), the
// only 1:1 one, and matches the "Menus%s" format string with an empty suffix.
// The DDS format is per file, not per variant (menus has 2 DXT3, menus80 and
// menus50 have 23 DXT5 each). Measured against Oblivion - Textures - Compressed.bsa:
// 296 of 299 srcs resolve with this mapping; two more (MadnessArmor, AmberArmor)
// are in DLCShiveringIsles - Textures.bsa; one (Vehk_201x325.dds) is absent from
// this install entirely.
//
// Lookup in the archive is case-insensitive on the lowercased path, so the
// mapping lowercases the result.

#include <cctype>
#include <string>

namespace oblivion {

/// Returns the archive path for a Book/-relative src, or an empty string when
/// the src does not start with Book/ (the caller then tries the raw value).
inline std::string bookImageArchivePath(const std::string& src) {
    std::string normalized = src;
    for (char& c : normalized) {
        if (c == '\\') {
            c = '/';
        }
    }
    const std::string prefix = "book/";
    if (normalized.size() < prefix.size()) {
        return std::string();
    }
    for (std::size_t i = 0; i < prefix.size(); ++i) {
        const unsigned char c = static_cast<unsigned char>(normalized[i]);
        if (static_cast<char>(std::tolower(c)) != prefix[i]) {
            return std::string();
        }
    }
    std::string mapped = "textures/menus/book/" + normalized.substr(prefix.size());
    for (char& c : mapped) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return mapped;
}

}  // namespace oblivion

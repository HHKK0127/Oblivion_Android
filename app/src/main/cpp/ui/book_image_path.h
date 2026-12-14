#pragma once

// Maps a book <IMG src> to its archive path (#273).
//
// Vanilla srcs are relative to "Book\\" (e.g. "Book\\ElderScroll01.dds",
// "Book/fancy_font/a_70x61.dds"), but the shipped archives store them under
// "textures/menus/book/". The archive ships three quality tiers, not resolution
// buckets: menus (DXT5, full size) and menus80 (DXT3, same size) differ only in
// compression quality, and menus50 is half size. The base tier is the default:
// it is the superset (paper/mark exist only there), the full-size one, and
// matches the "Menus%s" format string with an empty suffix. Measured against
// Oblivion - Textures - Compressed.bsa:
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

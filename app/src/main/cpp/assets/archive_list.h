#pragma once

// [Archive] sArchiveList parsing and archive search order (#266).
//
// Oblivion.ini stores the archives as one comma separated string:
//
//   sArchiveList=Oblivion - Meshes.bsa, Oblivion - Textures - Compressed.bsa, ...
//
// The original loads them in that order and the first archive that holds a file
// answers for it (UESP mod talk: a custom BSA must be listed *before* the
// official ones to override their files). kFirstListed therefore reproduces the
// retail behaviour; kLastListed keeps the port's pre-#266 convention so the
// direction can be flipped and tested both ways.
//
// UESP (BSAs and Archive Invalidation, "Some Facts"): "The sArchiveList is
// limited to 256 characters." Anything past 256 is cut off. parseArchiveList
// reports that instead of silently dropping entries.

#include <cstddef>
#include <string>
#include <vector>

namespace oblivion {

/// Longest sArchiveList the original can hold (UESP: 256 characters).
inline constexpr std::size_t kArchiveListMaxChars = 256;

enum class ArchivePriority : unsigned char {
    kFirstListed = 0,  ///< First archive in sArchiveList wins (retail).
    kLastListed = 1,   ///< Last archive loaded wins (port default before #266).
};

struct ArchiveList {
    std::vector<std::string> names;  ///< In list order, trimmed, empties dropped.
    bool truncated = false;          ///< The raw text exceeded kArchiveListMaxChars.
};

namespace detail {

inline std::string trimEntry(const std::string& text) {
    const char* ws = " \t\r\n\f\v";
    const std::size_t begin = text.find_first_not_of(ws);
    if (begin == std::string::npos) {
        return std::string();
    }
    const std::size_t end = text.find_last_not_of(ws);
    return text.substr(begin, end - begin + 1);
}

}  // namespace detail

/// Splits the INI string into archive names. The text is cut at `limit` first,
/// so a truncated list never yields a half-written last entry past the limit.
inline ArchiveList parseArchiveList(const std::string& raw,
                                    std::size_t limit = kArchiveListMaxChars) {
    ArchiveList out;
    std::string text = raw;
    if (text.size() > limit) {
        text.resize(limit);
        out.truncated = true;
        // The cut can land inside a name. Only whole entries are usable, so drop
        // the partial tail (the retail engine would see a name that never opens).
        if (!text.empty() && text.back() != ',') {
            const std::size_t lastComma = text.find_last_of(',');
            text.resize(lastComma == std::string::npos ? 0 : lastComma + 1);
        }
    }

    std::size_t begin = 0;
    while (begin <= text.size()) {
        std::size_t end = text.find(',', begin);
        if (end == std::string::npos) {
            end = text.size();
        }
        std::string entry = detail::trimEntry(text.substr(begin, end - begin));
        if (!entry.empty()) {
            out.names.push_back(std::move(entry));
        }
        if (end == text.size()) {
            break;
        }
        begin = end + 1;
    }
    return out;
}

/// Indices of m_archives in the order pickAsset() should probe them.
inline std::vector<std::size_t> archiveSearchOrder(std::size_t count,
                                                   ArchivePriority priority) {
    std::vector<std::size_t> order(count);
    for (std::size_t i = 0; i < count; ++i) {
        order[i] = (priority == ArchivePriority::kFirstListed) ? i : count - 1 - i;
    }
    return order;
}

/// Rotates a search order so it starts at `startIndex`, wrapping around. Used
/// for the sticky cache (#272): the archive that answered last time is probed
/// first. -1, or an index that is not part of the order, leaves it unchanged.
inline std::vector<std::size_t> rotateSearchOrder(std::vector<std::size_t> order,
                                                 int startIndex) {
    if (startIndex < 0 || order.empty()) {
        return order;
    }
    const auto it = std::find(order.begin(), order.end(),
                              static_cast<std::size_t>(startIndex));
    if (it == order.end()) {
        return order;
    }
    std::rotate(order.begin(), it, order.end());
    return order;
}

}  // namespace oblivion

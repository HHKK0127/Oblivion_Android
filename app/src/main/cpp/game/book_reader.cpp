#include "book_reader.h"
#include <android/log.h>

#define LOG_TAG "BookReader"
#ifdef ENABLE_DEBUG_LOGS
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#else
#define LOGD(...) do {} while(0)
#endif
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace oblivion {

BookReader::BookReader() {
}

BookReader::~BookReader() {
}

void BookReader::initialize(const ESMManager* esmMgr) {
    esmManager = esmMgr;
    LOGI("BookReader initialized");
}

bool BookReader::readBook(uint32_t bookFormID, CharacterStatus& playerStatus) {
    if (!esmManager) {
        LOGW("BookReader not initialized");
        return false;
    }

    const BookData* book = esmManager->findBook(bookFormID);
    if (!book) {
        LOGW("Book not found: 0x%08X", bookFormID);
        return false;
    }

    LOGD("Reading book: %s", book->fullName.c_str());

    // Check if this is a skill book. DATA.Teaches is a skill index (0..20,
    // 0xFF = none) that maps to actor values 12..32 (index + 12); it is not a
    // FormID. The SKIL record's SKDT[0] holds the same index (AH v881).
    if (book->teaches >= 0) {
        LOGD("Skill book: teaches index %d", book->teaches);

        std::string skillName = resolveSkillName(static_cast<uint32_t>(book->teaches));

        if (skillName.empty()) {
            LOGW("Could not resolve skill index %d to a skill name", book->teaches);
            return false;
        }

        // BUG FIX #70 & #71: Find the specific skill in player's skill map
        auto it = playerStatus.skills.find(skillName);
        if (it != playerStatus.skills.end()) {
            if (it->second < 100.0f) {
                it->second += 1.0f;
                if (it->second > 100.0f) it->second = 100.0f;
                LOGD("Increased skill %s by 1 (now %.0f)", skillName.c_str(), it->second);
            } else {
                LOGD("Skill %s already at max (100)", skillName.c_str());
            }
        } else {
            // BUG FIX #70: If player doesn't have this skill yet, add it
            playerStatus.skills[skillName] = 1.0f;
            LOGD("Added new skill %s at level 1", skillName.c_str());
        }
    }

    return true;
}

bool BookReader::isSkillBook(uint32_t bookFormID) const {
    if (!esmManager) return false;

    const BookData* book = esmManager->findBook(bookFormID);
    if (!book) return false;

    return book->teaches >= 0;
}

std::string BookReader::getBookDescription(uint32_t bookFormID) const {
    if (!esmManager) return "";

    const BookData* book = esmManager->findBook(bookFormID);
    if (!book) return "";

    if (localizationManager) {
        return localizationManager->getBookText(bookFormID, book->description);
    }
    return book->description;
}

std::string BookReader::resolveSkillName(uint32_t skillIndex) const {
    if (!esmManager) return "";

    // DATA.Teaches is a skill index (0..20); SKDT's first u32 is the same
    // index, so the SKIL record is the name source. The old FormID fallback
    // belonged to the 4-byte misread of DATA and is gone.
    for (const auto& skill : esmManager->getAllSkills()) {
        if (skill.skillID == skillIndex) {
            LOGD("Resolved skill index %u to '%s' (formID 0x%08X)",
                 skillIndex, skill.fullName.c_str(), skill.formID);
            return skill.fullName;
        }
    }

    LOGW("Could not resolve skill index %u", skillIndex);
    return "";
}

} // namespace oblivion

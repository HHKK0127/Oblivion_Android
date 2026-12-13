#pragma once

// Loose file vs BSA priority (Oblivion.ini [Archive] bInvalidateOlderFiles).
//
// UESP "Oblivion Mod:BSAs and Archive Invalidation" line 11: the engine looks
// through the BSAs first and then looks for *newer* loose files; a loose file
// dated earlier than the archive loses. The BSA has no per-entry timestamp, so
// the comparison is the loose file's mtime against the archive file's mtime.
//
// Rules (measured against the design review):
//   * bInvalidateOlderFiles=0 -> the archive always wins.
//   * Unknown mtime on either side -> the archive wins (copies/extractions can
//     drop the archive mtime; never throw).
//   * Strictly greater only: equal seconds go to the archive, so the default
//     behaviour does not change for files copied in the same second.
inline bool looseFileBeatsArchive(bool invalidateOlderFiles,
                                  long long looseMtimeSeconds,
                                  long long archiveMtimeSeconds) {
    if (!invalidateOlderFiles) {
        return false;
    }
    if (looseMtimeSeconds <= 0 || archiveMtimeSeconds <= 0) {
        return false;
    }
    return looseMtimeSeconds > archiveMtimeSeconds;
}

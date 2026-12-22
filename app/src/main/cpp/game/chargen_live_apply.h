// game/chargen_live_apply.h — #016 stages 2b/3: RaceSexPanel race live apply.
//
// v714: RACE ATTR (16 B) holds the per-sex base attributes and level-1 HP is
// 2 x Endurance. v719/v752: the original commit guard compares the actor class
// against CharactergenClass (0x230E6) and skips the commit re-apply because the
// race was already applied live. The caller therefore applies the full race on
// an actual selection change (never on an unchanged selection: a per-frame or
// slider-tick re-apply would overwrite the player's current base attributes)
// and once with the panel's default race when the panel opens.
#pragma once

#include <cstdint>

#include "npc_manager.h"
#include "player.h"

namespace chargen {

// Applies the selected race to `player` only when it differs from the
// previously selected race. Returns true when applyRaceToPlayer ran.
// Keeping this free of renderer state lets the host suite pin the same
// "only on change" decision the renderer's Race-toggle callback uses.
inline bool applyRaceLiveOnChange(NpcManager* npcMgr, Player& player,
                                  uint32_t previousRaceID,
                                  uint32_t selectedRaceID) {
    if (selectedRaceID == 0 || selectedRaceID == previousRaceID) {
        return false;
    }
    if (npcMgr == nullptr) {
        return false;
    }
    if (!npcMgr->applyRaceToPlayer(player, selectedRaceID)) {
        return false;
    }
    player.raceFormID = selectedRaceID;
    return true;
}

// Applies the panel's default race once when the panel opens. The original
// applies the initially displayed race live, so the commit class guard can
// skip the re-apply without inspecting the race at all. A player that already
// has a race keeps it (panel reopen / late list re-seed is not an initial
// apply). Returns true when applyRaceToPlayer ran.
inline bool applyInitialRaceOnOpen(NpcManager* npcMgr, Player& player,
                                   uint32_t defaultRaceID) {
    if (player.raceFormID != 0) {
        return false;
    }
    return applyRaceLiveOnChange(npcMgr, player, 0, defaultRaceID);
}

}  // namespace chargen

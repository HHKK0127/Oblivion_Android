// game/chargen_live_apply.h — #016 stage 2b: RaceSexPanel Race-toggle live apply.
//
// v714: RACE ATTR (16 B) holds the per-sex base attributes and level-1 HP is
// 2 x Endurance. v719/v752: the original commit guard compares the actor class
// against CharactergenClass (0x230E6) and skips the re-apply because the race
// was already applied live. The caller therefore applies the full race on an
// actual selection change and never on an unchanged selection (a per-frame or
// slider-tick re-apply would overwrite the player's current base attributes).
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

}  // namespace chargen

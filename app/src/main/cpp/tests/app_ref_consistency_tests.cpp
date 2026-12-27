// #308 §2b app reference consistency tests.
//
// The enums and label tables stay in app code; these host checks read the
// canonical docs/data TSVs from the repo root and fail when the two drift.
// The anim_groups.tsv table is covered separately by AnimationS234Tests
// (S2_TableMatchesCanonicalTsv).

#include "app_ref_consistency_tests.h"

#include "../character/facegen_chargen.h"
#include "../inventory/armor_biped.h"
#include "../inventory/item_base.h"
#include "../ui/race_sex_panel.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {

using Cells = std::vector<std::string>;

std::vector<Cells> readTsv(const char* path) {
    std::vector<Cells> rows;
    std::ifstream in(path);
    std::string line;
    if (!in) return rows;
    std::getline(in, line);  // header
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        Cells cells;
        std::string cell;
        std::istringstream ss(line);
        while (std::getline(ss, cell, '\t')) cells.push_back(cell);
        rows.push_back(cells);
    }
    return rows;
}

}  // namespace

void AppRefConsistencyTests::record(const std::string& name, bool passed,
                                    const std::string& msg) {
    results.push_back({name, passed, msg});
}

int AppRefConsistencyTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) ++n;
    return n;
}

int AppRefConsistencyTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) ++n;
    return n;
}

std::string AppRefConsistencyTests::getSummary() const {
    std::string out = "AppRefConsistency Test Results\n"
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

bool AppRefConsistencyTests::runAllTests() {
    results.clear();

    // biped_slots.tsv: slot order/names/bits/body mapping == EquipSlot enum.
    {
        const auto rows = readTsv("docs/data/biped_slots.tsv");
        struct SlotRow {
            inventory::EquipSlot slot;
            const char* name;
        };
        const SlotRow kSlots[16] = {
            {inventory::EquipSlot::Head, "Head"},
            {inventory::EquipSlot::Hair, "Hair"},
            {inventory::EquipSlot::UpperBody, "UpperBody"},
            {inventory::EquipSlot::LowerBody, "LowerBody"},
            {inventory::EquipSlot::Hand, "Hand"},
            {inventory::EquipSlot::Foot, "Foot"},
            {inventory::EquipSlot::RightRing, "RightRing"},
            {inventory::EquipSlot::LeftRing, "LeftRing"},
            {inventory::EquipSlot::Amulet, "Amulet"},
            {inventory::EquipSlot::Weapon, "Weapon"},
            {inventory::EquipSlot::BackWeapon, "BackWeapon"},
            {inventory::EquipSlot::SideWeapon, "SideWeapon"},
            {inventory::EquipSlot::Quiver, "Quiver"},
            {inventory::EquipSlot::Shield, "Shield"},
            {inventory::EquipSlot::Torch, "Torch"},
            {inventory::EquipSlot::Tail, "Tail"},
        };
        const char* const kBodyLocal[16] = {
            "", "", "0", "1", "2", "3", "", "", "", "", "", "", "", "", "", "4",
        };
        bool ok = rows.size() == 16;
        std::string msg;
        if (!ok) {
            msg = "tsv rows=" + std::to_string(rows.size());
        } else {
            for (uint32_t slot = 0; slot < 16 && ok; ++slot) {
                const auto& c = rows[slot];
                char bit[8];
                std::snprintf(bit, sizeof(bit), "0x%04X", 1u << slot);
                // Named enumerators, not static_cast<EquipSlot>(slot): this
                // fails if an enum value/order is changed.
                if (c.size() < 5 || c[0] != std::to_string(slot) ||
                    c[1] != kSlots[slot].name || c[2] != bit ||
                    c[3] != kBodyLocal[slot] ||
                    static_cast<uint32_t>(kSlots[slot].slot) != slot ||
                    inventory::armorBipedToSlot(1u << slot) !=
                        kSlots[slot].slot) {
                    ok = false;
                    msg = "row " + std::to_string(slot) + " mismatch";
                }
            }
        }
        record("biped_slots.tsv matches EquipSlot enum order and BMDT bits",
               ok, msg);
    }

    // facegen_sliders.tsv: 90 slider builder order, pane names, selector /
    // control binding and non-morph labels == RaceSexPanel + bindings table.
    {
        RaceSexPanel panel;
        const bool built = panel.init();
        const auto& elements = panel.elements();
        std::vector<const RaceSexPanel::Element*> sliders;
        for (const auto& e : elements) {
            if (e.type == RaceSexPanel::ElemType::Slider) sliders.push_back(&e);
        }
        const auto rows = readTsv("docs/data/facegen_sliders.tsv");
        const auto& bindings = facegen::chargenSliderBindings();
        const char* const kPaneName[RaceSexPanel::PAGE_COUNT] = {
            "Main", "", "Hair", "", "", "", "General(Face)", "Brow", "Cheeks",
            "Chin", "Eyes", "Forehead", "Jaw", "Mouth", "Nose",
            "General(Skin)", "Beard", "Eye shades", "Eyebrows", "Mouth(Lips)",
            "Nose shades",
        };
        bool ok = built && rows.size() == 90 && sliders.size() == 90 &&
                  bindings.size() == 90;
        std::string msg;
        if (!ok) {
            msg = "built=" + std::to_string(built) + " tsv=" +
                  std::to_string(rows.size()) + " sliders=" +
                  std::to_string(sliders.size()) + " bindings=" +
                  std::to_string(bindings.size());
        } else {
            for (size_t i = 0; i < 90 && ok; ++i) {
                const auto& c = rows[i];
                if (c.size() < 8 || c[0] != std::to_string(i)) {
                    ok = false;
                    msg = "row " + std::to_string(i) + " short/bad id";
                    break;
                }
                const bool nonMorph = c[3] == "non_morph";
                const int selector = nonMorph ? -1 : std::stoi(c[4]);
                const int control = std::stoi(c[5]);
                const int page = sliders[i]->page_slot;
                const bool labelOk = nonMorph ? c[6] == sliders[i]->label
                                              : c[6].empty();
                const bool kindOk =
                    (nonMorph && selector == -1 && control == -1) ||
                    (c[3] == "shape" && selector == 0) ||
                    (c[3] == "tone" && selector == 1);
                bool paneSlotOk = false;
                if (page >= 0 && page < RaceSexPanel::PAGE_COUNT) {
                    char paneSlot[8];
                    std::snprintf(paneSlot, sizeof(paneSlot), "0x%02x",
                                  0x40 + page * 4);
                    paneSlotOk = c[1] == paneSlot;
                }
                if (bindings[i].selector != selector ||
                    bindings[i].controlIndex != control || !labelOk ||
                    !kindOk || !paneSlotOk || page < 0 ||
                    page >= RaceSexPanel::PAGE_COUNT ||
                    c[2] != kPaneName[page]) {
                    ok = false;
                    msg = "row " + std::to_string(i) + " mismatch";
                }
            }
        }
        record("facegen_sliders.tsv matches 90 slider bindings/panes/labels",
               ok, msg);
    }

    std::printf("[AppRefConsistencyTests] %d/%d passed\n", getPassCount(),
                static_cast<int>(results.size()));
    return getFailCount() == 0;
}

#include "race_sex_panel_tests.h"

#include "../ui/race_sex_panel.h"
#include "../ui/ui_slider.h"
#include "../ui/ui_toggle.h"
#include "../game/chargen_commit.h"
#include "../game/chargen_live_apply.h"
#include "../game/player.h"
#include "../game/npc_manager.h"
#include "../assets/esm_reader.h"

#include <android/log.h>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

#define LOG_TAG "RaceSexPanelTests"
#define TEST_LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define TEST_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace {

using Page = RaceSexPanel::Page;
using ElemType = RaceSexPanel::ElemType;

// Minimal single-RACE ESM (TES4 + GRUP RACE + one playable RACE carrying ATTR)
// for the chargen::commit re-apply test. ATTR is male 1..8 / female 11..18, all
// distinct so a wrong row is visible.
//
// CANONICAL LAYOUT: tools/host_tests/make_fixture_esm.py. This is a third copy
// of the same record/GRUP/sub builder (race_decode_tests.cpp has the second);
// if the ESM record layout changes, update all of them. Extracting a shared
// header is deliberately out of scope for this unit.
std::vector<uint8_t> buildAttrRaceEsm(uint32_t formID,
                                      float maleHeight = 0.0f,
                                      float femaleHeight = 0.0f,
                                      float maleWeight = 0.0f,
                                      float femaleWeight = 0.0f) {
    auto u32 = [](std::vector<uint8_t>& v, uint32_t x) {
        v.push_back(static_cast<uint8_t>(x & 0xFF));
        v.push_back(static_cast<uint8_t>((x >> 8) & 0xFF));
        v.push_back(static_cast<uint8_t>((x >> 16) & 0xFF));
        v.push_back(static_cast<uint8_t>((x >> 24) & 0xFF));
    };
    auto sub = [&](std::vector<uint8_t>& v, const char* tag, const std::vector<uint8_t>& p) {
        v.insert(v.end(), tag, tag + 4);
        v.push_back(static_cast<uint8_t>(p.size() & 0xFF));
        v.push_back(static_cast<uint8_t>((p.size() >> 8) & 0xFF));
        v.insert(v.end(), p.begin(), p.end());
    };

    std::vector<uint8_t> payload;
    sub(payload, "EDID", {'A', 't', 't', 'r', 'R', 'a', 'c', 'e', 0});
    {
        std::vector<uint8_t> attr;
        for (int i = 1; i <= 8; ++i) attr.push_back(static_cast<uint8_t>(i));
        for (int i = 11; i <= 18; ++i) attr.push_back(static_cast<uint8_t>(i));
        sub(payload, "ATTR", attr);
    }
    {
        std::vector<uint8_t> data(36, 0);
        data[32] = 0x01;  // DATA flags bit0 = playable
        // DATA +16..+31: male/female height/weight (RACE physique 4 floats).
        const float physique[4] = {maleHeight, femaleHeight, maleWeight, femaleWeight};
        for (int i = 0; i < 4; ++i) {
            uint32_t bits = 0;
            std::memcpy(&bits, &physique[i], sizeof(bits));
            data[16 + i * 4 + 0] = static_cast<uint8_t>(bits & 0xFF);
            data[16 + i * 4 + 1] = static_cast<uint8_t>((bits >> 8) & 0xFF);
            data[16 + i * 4 + 2] = static_cast<uint8_t>((bits >> 16) & 0xFF);
            data[16 + i * 4 + 3] = static_cast<uint8_t>((bits >> 24) & 0xFF);
        }
        sub(payload, "DATA", data);
    }

    std::vector<uint8_t> rec{'R', 'A', 'C', 'E'};
    u32(rec, static_cast<uint32_t>(payload.size()));
    u32(rec, 0);
    u32(rec, formID);
    u32(rec, 0);
    rec.insert(rec.end(), payload.begin(), payload.end());

    std::vector<uint8_t> grup{'G', 'R', 'U', 'P'};
    u32(grup, static_cast<uint32_t>(rec.size() + 20));
    grup.insert(grup.end(), {'R', 'A', 'C', 'E'});
    u32(grup, 0);  // groupType 0 = top level
    grup.push_back(0); grup.push_back(0); grup.push_back(0); grup.push_back(0);
    grup.insert(grup.end(), rec.begin(), rec.end());

    std::vector<uint8_t> esm{'T', 'E', 'S', '4'};
    u32(esm, 0); u32(esm, 0); u32(esm, 0); u32(esm, 0);  // empty TES4 header record
    esm.insert(esm.end(), grup.begin(), grup.end());
    return esm;
}

// spec §2: pane id per slot (+0x40 array), in build order.
constexpr std::array<int, RaceSexPanel::PAGE_COUNT> kPaneId = {
    0, 209, 213, 224, 229, 239, 246, 257, 264, 275, 290,
    299, 306, 315, 336, 365, 376, 389, 402, 417, 424,
};

// spec §2: item count per page.
constexpr std::array<int, RaceSexPanel::PAGE_COUNT> kCount = {
    6, 3, 6, 4, 9, 6, 5, 3, 5, 7, 4, 3, 4, 10, 14, 5, 6, 6, 7, 3, 2,
};

// spec §2: {button, toggle, text, slider} per page.
constexpr std::array<std::array<int, 4>, RaceSexPanel::PAGE_COUNT> kTypeCount = {{
    {{3, 1, 0, 2}},  // Main
    {{0, 2, 1, 0}},  // Race
    {{0, 2, 0, 4}},  // Hair
    {{4, 0, 0, 0}},  // Face
    {{9, 0, 0, 0}},  // Shape
    {{6, 0, 0, 0}},  // Tone
    {{0, 0, 0, 5}},  // General(Face)
    {{0, 0, 0, 3}},  // Brow
    {{0, 0, 0, 5}},  // Cheeks
    {{0, 0, 0, 7}},  // Chin
    {{0, 0, 0, 4}},  // Eyes
    {{0, 0, 0, 3}},  // Forehead
    {{0, 0, 0, 4}},  // Jaw
    {{0, 0, 0, 10}}, // Mouth
    {{0, 0, 0, 14}}, // Nose
    {{0, 0, 0, 5}},  // General(Skin)
    {{0, 0, 0, 6}},  // Beard
    {{0, 0, 0, 6}},  // Eye shades
    {{0, 0, 0, 7}},  // Eyebrows
    {{0, 0, 0, 3}},  // Mouth(Lips)
    {{0, 0, 0, 2}},  // Nose shades
}};

// spec §2 #1: Main item labels, in build order.
constexpr const char* kMainLabels[] = {"Race", "Face", "Hair", "Eyes", "Age", "Complexion"};

// Distinctive labels pinned across the 20 non-Main pages (transcription guard).
constexpr const char* kSpotLabels[] = {
    "Gender", "Race Description", "Hair Color",
    "General(Face)", "Nose shades", "Eye shades",
    "Mouth-Chin distance short/long", "Nose sellion lower shallow/deep",
    "Naso labial lines light/dark", "Nares small/large",
    "Lipstick dark blue/light red",
};

int typeIndex(ElemType t) {
    switch (t) {
        case ElemType::Button: return 0;
        case ElemType::Toggle: return 1;
        case ElemType::Text:   return 2;
        case ElemType::Slider: return 3;
    }
    return -1;
}

}  // namespace

void RaceSexPanelTests::record(const std::string& name, bool passed,
                               const std::string& message) {
    results.push_back({name, passed, message});
    if (passed) {
        TEST_LOGI("[PASS] %s", name.c_str());
    } else {
        TEST_LOGE("[FAIL] %s: %s", name.c_str(), message.c_str());
    }
}

int RaceSexPanelTests::getPassCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (r.passed) ++count;
    }
    return count;
}

int RaceSexPanelTests::getFailCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (!r.passed) ++count;
    }
    return count;
}

std::string RaceSexPanelTests::getSummary() const {
    return "RaceSexPanel Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool RaceSexPanelTests::runAllTests() {
    results.clear();

    RaceSexPanel panel;
    const bool built = panel.init();
    const std::vector<RaceSexPanel::Element>& elements = panel.elements();

    record("init() succeeds", built);

    // 21 pages / 118 items (spec §2).
    record("118 items built", elements.size() == 118,
           "got " + std::to_string(elements.size()));

    // 21 pane ids (+0x40) are an external contract: RE notes and
    // docs/chargen_ui_spec.md §2 reference these values, so a refactor that
    // shifts one must fail here (#198: the old v629 table was +1 for every
    // non-Main pane because it assumed Main consumed the counter).
    bool paneOk = true;
    std::string paneMsg;
    for (int s = 0; s < RaceSexPanel::PAGE_COUNT; ++s) {
        if (panel.page_id(s) != kPaneId[s]) {
            paneOk = false;
            paneMsg = "slot " + std::to_string(s) + ": got " +
                      std::to_string(panel.page_id(s)) + " want " +
                      std::to_string(kPaneId[s]);
            break;
        }
    }
    record("21 pane ids match spec §2", paneOk, paneMsg);

    // Per-page item counts and type mix.
    std::array<int, RaceSexPanel::PAGE_COUNT> counts{};
    std::array<std::array<int, 4>, RaceSexPanel::PAGE_COUNT> typeCounts{};
    for (int s = 0; s < RaceSexPanel::PAGE_COUNT; ++s) {
        typeCounts[s] = {{0, 0, 0, 0}};
    }
    for (const auto& e : elements) {
        if (e.page_slot < 0 || e.page_slot >= RaceSexPanel::PAGE_COUNT) continue;
        counts[e.page_slot]++;
        const int ti = typeIndex(e.type);
        if (ti >= 0) typeCounts[e.page_slot][ti]++;
    }
    bool countOk = true;
    std::string countMsg;
    for (int s = 0; s < RaceSexPanel::PAGE_COUNT; ++s) {
        if (counts[s] != kCount[s]) {
            countOk = false;
            countMsg = "slot " + std::to_string(s) + " count " +
                       std::to_string(counts[s]) + " want " + std::to_string(kCount[s]);
            break;
        }
        for (int t = 0; t < 4; ++t) {
            if (typeCounts[s][t] != kTypeCount[s][t]) {
                countOk = false;
                countMsg = "slot " + std::to_string(s) + " type " + std::to_string(t) +
                           " = " + std::to_string(typeCounts[s][t]) + " want " +
                           std::to_string(kTypeCount[s][t]);
                break;
            }
        }
        if (!countOk) break;
    }
    record("per-page counts and type mix match spec §2", countOk, countMsg);

    // Every item has an id, a non-empty label, a valid page, and slider
    // user0 invariants. Ids strictly increase in build order.
    bool elemOk = true;
    std::string elemMsg;
    int prevId = 0;
    for (const auto& e : elements) {
        if (e.id <= 0 || e.label.empty() ||
            e.page_slot < 0 || e.page_slot >= RaceSexPanel::PAGE_COUNT) {
            elemOk = false;
            elemMsg = "bad element id=" + std::to_string(e.id) + " label='" + e.label + "'";
            break;
        }
        if (e.type == ElemType::Slider) {
            if (e.user0_id != e.id + 1) {
                elemOk = false;
                elemMsg = "slider id=" + std::to_string(e.id) + " user0=" +
                          std::to_string(e.user0_id) + " want " + std::to_string(e.id + 1);
                break;
            }
        } else if (e.user0_id != -1) {
            elemOk = false;
            elemMsg = "non-slider id=" + std::to_string(e.id) + " has user0";
            break;
        }
        if (e.id <= prevId) {
            elemOk = false;
            elemMsg = "ids not increasing at " + std::to_string(e.id);
            break;
        }
        prevId = e.id;
    }
    record("every item has id + label; slider user0 = id+1", elemOk, elemMsg);

    // +0x94 lookup: ids and slider user0 slots resolve; empty slots are null.
    bool lookupOk = true;
    std::string lookupMsg;
    for (const auto& e : elements) {
        const RaceSexPanel::Element* a = panel.find_element(e.id);
        if (a == nullptr || a->id != e.id) {
            lookupOk = false;
            lookupMsg = "find_element(" + std::to_string(e.id) + ") failed";
            break;
        }
        if (e.user0_id >= 0) {
            const RaceSexPanel::Element* b = panel.find_element(e.user0_id);
            if (b == nullptr || b->id != e.id) {
                lookupOk = false;
                lookupMsg = "user0 lookup " + std::to_string(e.user0_id) + " failed";
                break;
            }
        }
    }
    if (lookupOk && (panel.find_element(100) != nullptr || panel.find_element(429) != nullptr)) {
        lookupOk = false;
        lookupMsg = "unused slot is not null";
    }
    record("+0x94 lookup resolves ids and user0 slots", lookupOk, lookupMsg);

    // Main labels in build order.
    bool mainOk = (elements.size() >= 6);
    std::string mainMsg;
    if (mainOk) {
        for (int i = 0; i < 6; ++i) {
            if (elements[i].label != kMainLabels[i]) {
                mainOk = false;
                mainMsg = "Main[" + std::to_string(i) + "]='" + elements[i].label +
                          "' want '" + kMainLabels[i] + "'";
                break;
            }
        }
        // Main item ids: 201..208 with sliders at 205/207 (user0 206/208).
        const int expectIds[6] = {201, 202, 203, 204, 205, 207};
        for (int i = 0; i < 6 && mainOk; ++i) {
            if (elements[i].id != expectIds[i]) {
                mainOk = false;
                mainMsg = "Main[" + std::to_string(i) + "] id " +
                          std::to_string(elements[i].id) + " want " +
                          std::to_string(expectIds[i]);
            }
        }
    }
    record("Main six items (id 201-208) match spec §2 #1", mainOk, mainMsg);

    // Distinctive labels are present somewhere.
    bool spotOk = true;
    std::string spotMsg;
    for (const char* want : kSpotLabels) {
        bool found = false;
        for (const auto& e : elements) {
            if (e.label == want) { found = true; break; }
        }
        if (!found) {
            spotOk = false;
            spotMsg = std::string("missing label '") + want + "'";
            break;
        }
    }
    record("distinctive labels present", spotOk, spotMsg);

    // Element descriptor state (spec §5 template defaults) and the widget slot
    // stays null until instantiate() (device-only) runs.
    bool stateOk = true;
    std::string stateMsg;
    for (const auto& e : elements) {
        if (e.widget != nullptr) {
            stateOk = false;
            stateMsg = "widget not null before instantiate()";
            break;
        }
        if (e.type == ElemType::Slider) {
            if (e.min != 0.0f || e.max != 1.0f || e.step != 0.04f || e.jump != 0.1f) {
                stateOk = false;
                stateMsg = "slider id " + std::to_string(e.id) + " range/step/jump mismatch";
                break;
            }
        } else if (e.type == ElemType::Toggle) {
            if (e.checked) {
                stateOk = false;
                stateMsg = "toggle id " + std::to_string(e.id) + " starts checked";
                break;
            }
        }
    }
    record("descriptor state (spec §5) + widget null pre-instantiate", stateOk, stateMsg);

    // #234 item 3: widgetForId() is the accessor the renderer uses to route a
    // chargen tap to a row's widget (UIButton), so the widget it returns must be
    // the one whose runtime id was hit. Production widgets are created by
    // instantiate() (device-only, host never runs it), so inject a probe widget
    // directly to exercise the mapping, then clear it so the "null pre-instantiate
    // state" above stays true for the rest of the suite. The element is found via
    // find_element() and cast away from const only to install the probe (the
    // panel and its elements_ vector are non-const).
    // TODO: test hook - replace the const_cast probe with a real seam once the
    // host suite can build the widgets.
    {
        RaceSexPanel::Element* known =
            const_cast<RaceSexPanel::Element*>(panel.find_element(201));
        if (known != nullptr) {
            auto probe = std::make_shared<UIComponent>("wf-probe");
            known->widget = probe;
            record("widgetForId(known id) returns that element's widget",
                   panel.widgetForId(201) == probe.get() &&
                       panel.widgetForId(202) != probe.get(),
                   "201 must map to its widget; a different id must not");
            known->widget.reset();
        } else {
            record("widgetForId(known id) returns that element's widget", false,
                   "find_element(201) is null");
        }
    }
    record("widgetForId(unknown id) == nullptr", panel.widgetForId(999999) == nullptr,
           "an unknown id must not resolve");
    // widgetForId(DONE_ID) must agree with hitTest: a tap on the Done rect hits
    // DONE_ID(90), and widgetForId resolves that id to the pane-external Done
    // widget (created by the device-only instantiate(), so null pre-instantiate).
    {
        const int doneHit = panel.hitTest(RaceSexPanel::DONE_X + 1, RaceSexPanel::DONE_Y + 1);
        record("hitTest(Done rect)==DONE_ID and widgetForId(DONE_ID) is the Done widget",
               doneHit == RaceSexPanel::DONE_ID &&
                   panel.widgetForId(RaceSexPanel::DONE_ID) == nullptr,
               "done rect must map to DONE_ID; done_widget_ is null pre-instantiate");
    }

    // --- transition tables (spec §6) ---
    // chain: 19 rows, pane in range, next is -1 or a valid page. Exactly one -1
    // (Main). Hub/leaf counts: 2 -> Face, 10 -> Shape (Brow appears twice), 6 -> Tone.
    bool chainOk = (RaceSexPanel::CHAIN.size() == 19);
    std::string chainMsg;
    int toFace = 0, toShape = 0, toTone = 0, chainMinus1 = 0;
    for (const auto& r : RaceSexPanel::CHAIN) {
        if (r.pane < 0 || r.pane >= RaceSexPanel::PAGE_COUNT) {
            chainOk = false; chainMsg = "chain pane out of range"; break;
        }
        if (r.next == -1) {
            ++chainMinus1;
        } else if (r.next < 0 || r.next >= RaceSexPanel::PAGE_COUNT) {
            chainOk = false; chainMsg = "chain next out of range"; break;
        } else if (r.next == Page::PAGE_FACE) {
            ++toFace;
        } else if (r.next == Page::PAGE_SHAPE) {
            ++toShape;
        } else if (r.next == Page::PAGE_TONE) {
            ++toTone;
        }
    }
    if (chainOk && (chainMinus1 != 1 || toFace != 2 || toShape != 10 || toTone != 6)) {
        chainOk = false;
        chainMsg = "chain shape: -1=" + std::to_string(chainMinus1) +
                   " Face=" + std::to_string(toFace) +
                   " Shape=" + std::to_string(toShape) +
                   " Tone=" + std::to_string(toTone);
    }
    record("chain table walks to hub/leaf (spec §6.2)", chainOk, chainMsg);

    // family: 28 rows. Random/Reset use the sentinel pane values PAGE_RANDOM /
    // PAGE_RESET (no dedicated pane slot), so accept those alongside real pages.
    // Target is -1 or a valid page; exactly 8 are -1 (the finalize-only sites:
    // Random/Reset/Main-Age/Hair x4/Race-Gender).
    auto paneInRange = [](int pane) {
        return (pane >= 0 && pane < RaceSexPanel::PAGE_COUNT) ||
               pane == RaceSexPanel::PAGE_RANDOM || pane == RaceSexPanel::PAGE_RESET;
    };
    bool familyOk = (RaceSexPanel::FAMILY.size() == 28);
    std::string familyMsg;
    int famMinus1 = 0;
    for (const auto& r : RaceSexPanel::FAMILY) {
        if (!paneInRange(r.pane)) {
            familyOk = false; familyMsg = "family pane out of range"; break;
        }
        if (r.target == -1) {
            ++famMinus1;
        } else if (r.target < 0 || r.target >= RaceSexPanel::PAGE_COUNT) {
            familyOk = false; familyMsg = "family target out of range"; break;
        }
    }
    if (familyOk && famMinus1 != 8) {
        familyOk = false;
        familyMsg = "family -1 count " + std::to_string(famMinus1) + " want 8";
    }
    record("family table walks 28 tab transitions (spec §6.3)", familyOk, familyMsg);

    // --- widget behaviour (UISlider / UIToggle) ---
    // These widgets are compiled into the suite (run_host_tests.sh SOURCES);
    // RaceSexPanel::instantiate() itself is device-only and not exercised here.
    {
        UISlider slider("test");
        slider.setRange(0.0f, 1.0f, 0.04f, 0.1f);
        slider.setValue(5.0f);
        const bool clampHi = (slider.getValue() == 1.0f);
        slider.setValue(-3.0f);
        const bool clampLo = (slider.getValue() == 0.0f);
        record("UISlider clamps setValue to [min,max]", clampHi && clampLo,
               "hi=" + std::to_string(clampHi) + " lo=" + std::to_string(clampLo));

        slider.setValue(0.0f);
        slider.stepValue(+1);
        const bool stepUp = std::fabs(slider.getValue() - 0.04f) < 1e-6f;
        slider.setValue(1.0f);
        slider.stepValue(+1);
        const bool stepClamp = (slider.getValue() == 1.0f);
        record("UISlider stepValue moves by step (0.04) and clamps",
               stepUp && stepClamp, "v=" + std::to_string(slider.getValue()));
    }
    {
        UIToggle toggle("test");
        const bool start = !toggle.isChecked();
        toggle.toggleChecked();
        const bool on = toggle.isChecked();
        toggle.toggleChecked();
        const bool off = !toggle.isChecked();
        record("UIToggle flips checked on operation", start && on && off);
    }

    // --- #8 stage 3: the Toggle value text (race_template_toggle_value, user6) ---
    // The value string comes from the ESM FULL name (Race), Male/Female (Gender); the
    // other toggles have no supply yet and return "".
    {
        RaceSexPanel panel;
        panel.setAvailableRaces({{0x100, "Imperial", "desc"}, {0x200, "Nord", "desc"}});
        panel.setSelectedRaceIndex(1);
        const bool raceVal = (panel.toggleValueText(RaceSexPanel::RACE_TOGGLE_ID) == "Nord");
        panel.setGenderFemale(false);
        const bool male = (panel.toggleValueText(RaceSexPanel::GENDER_TOGGLE_ID) == "Male");
        panel.setGenderFemale(true);
        const bool female = (panel.toggleValueText(RaceSexPanel::GENDER_TOGGLE_ID) == "Female");
        const bool eyesEmpty = panel.toggleValueText(RaceSexPanel::EYES_TOGGLE_ID).empty();
        record("toggleValueText: Race=name, Gender=Male/Female, Eyes empty",
               raceVal && male && female && eyesEmpty,
               "race=" + std::to_string(raceVal) + " male=" + std::to_string(male) +
                   " female=" + std::to_string(female) + " eyesEmpty=" +
                   std::to_string(eyesEmpty));
    }
    // --- #8 stage 3b: ESM name lists behind the counts (Eyes/Style/Hair Color) ---
    {
        RaceSexPanel panel;
        panel.init();  // builds the elements (204 Eyes / 214 Style / 215 Hair Color)
        RaceSexPanel::RaceEntry e;
        e.form_id = 0x100;
        e.name = "Imperial";
        e.description = "d";
        e.eyeCount = 2;
        e.maleHairCount = 1;
        e.femaleHairCount = 2;
        e.eyeNames = {"Blue", "Green"};
        e.maleHairNames = {"Short"};
        e.femaleHairNames = {"Long", "Ponytail"};
        panel.setAvailableRaces({e});
        panel.setHairColorNames({"Bright Grey", "Charcoal", "Black"});
        panel.setSelectedRaceIndex(0);
        panel.setToggleRange(RaceSexPanel::EYES_TOGGLE_ID, 0, 1);
        panel.setToggleRange(RaceSexPanel::STYLE_TOGGLE_ID, 0, 0);
        panel.setToggleRange(RaceSexPanel::HAIR_COLOR_TOGGLE_ID, 0, 2);
        // Eyes at index 1
        RaceSexPanel::Element* eye = panel.find_element_mutable(RaceSexPanel::EYES_TOGGLE_ID);
        if (eye) eye->index = 1;
        RaceSexPanel::Element* style = panel.find_element_mutable(RaceSexPanel::STYLE_TOGGLE_ID);
        if (style) style->index = 0;
        RaceSexPanel::Element* hc = panel.find_element_mutable(RaceSexPanel::HAIR_COLOR_TOGGLE_ID);
        if (hc) hc->index = 2;
        panel.setGenderFemale(false);
        const bool eyeOk = panel.toggleValueText(RaceSexPanel::EYES_TOGGLE_ID) == "Green";
        const bool styleMale = panel.toggleValueText(RaceSexPanel::STYLE_TOGGLE_ID) == "Short";
        const bool hcOk = panel.toggleValueText(RaceSexPanel::HAIR_COLOR_TOGGLE_ID) == "Black";
        panel.setGenderFemale(true);
        if (style) style->index = 1;
        panel.refreshIndexRanges();
        const bool styleFemale = panel.toggleValueText(RaceSexPanel::STYLE_TOGGLE_ID) == "Ponytail";
        record("toggleValueText: Eyes/Style/HairColor from ESM name lists",
               eyeOk && styleMale && styleFemale && hcOk,
               "eye=" + std::to_string(eyeOk) + " styleMale=" + std::to_string(styleMale) +
                   " styleFemale=" + std::to_string(styleFemale) + " hc=" + std::to_string(hcOk));
    }
    // --- #8 stage 3c: Hair Color blanked by the current hair's DATA bit3 (v677 §4)
    // and the EyeDefault fallback for an empty eyes list (v677 §5, rendered by
    // seedChargenRaces as eyeNames={"Blue"}; the panel indexes it). ---
    {
        RaceSexPanel panel;
        panel.init();
        RaceSexPanel::RaceEntry e;
        e.form_id = 0x101;
        e.name = "Khajiit";
        e.description = "d";
        e.eyeCount = 0;
        e.eyeNames = {"Blue"};  // EyeDefault fallback supplied by seedChargenRaces
        e.maleHairCount = 2;
        e.femaleHairCount = 2;
        e.maleHairNames = {"Wisps", "Topknot"};
        e.maleHairBit3 = {1, 0};  // KhajiitWisps has DATA bit3 (0x8)
        e.femaleHairNames = {"Wisps", "Topknot"};
        e.femaleHairBit3 = {1, 0};
        panel.setAvailableRaces({e});
        panel.setHairColorNames({"Bright Grey", "Charcoal"});
        panel.setSelectedRaceIndex(0);
        panel.setGenderFemale(false);
        auto setIdx = [&](int id, int v) {
            if (auto* el = panel.find_element_mutable(id)) el->index = v;
        };
        panel.setToggleRange(RaceSexPanel::HAIR_COLOR_TOGGLE_ID, 0, 1);
        setIdx(RaceSexPanel::EYES_TOGGLE_ID, 0);
        setIdx(RaceSexPanel::STYLE_TOGGLE_ID, 0);
        setIdx(RaceSexPanel::HAIR_COLOR_TOGGLE_ID, 1);
        const bool eyedef = panel.toggleValueText(RaceSexPanel::EYES_TOGGLE_ID) == "Blue";
        const bool hcBlanked =
            panel.toggleValueText(RaceSexPanel::HAIR_COLOR_TOGGLE_ID).empty();
        setIdx(RaceSexPanel::STYLE_TOGGLE_ID, 1);  // bit3 clear -> colour name shows
        const bool hcShown = panel.toggleValueText(RaceSexPanel::HAIR_COLOR_TOGGLE_ID) ==
                             "Charcoal";
        record("toggleValueText: EyeDefault fallback and hair bit3 blanking",
               eyedef && hcBlanked && hcShown,
               "eyedef=" + std::to_string(eyedef) + " blanked=" + std::to_string(hcBlanked) +
                   " shown=" + std::to_string(hcShown));
    }
    // --- #8 stage 3c: a race whose hairs ALL carry DATA bit3 (Argonian, Khajiit)
    // keeps the Hair Color text empty at every index. The mixed case above pins
    // one blanked and one shown index only, so a regression that blanks index 0
    // alone would still pass it.
    {
        RaceSexPanel panel;
        panel.init();
        RaceSexPanel::RaceEntry e;
        e.form_id = 0x102;
        e.name = "Argonian";
        e.description = "d";
        e.eyeCount = 1;
        e.eyeNames = {"Argonian"};
        e.maleHairCount = 2;
        e.femaleHairCount = 2;
        e.maleHairNames = {"Fins", "Spikes"};
        e.maleHairBit3 = {1, 1};
        e.femaleHairNames = {"Fins", "Spikes"};
        e.femaleHairBit3 = {1, 1};
        panel.setAvailableRaces({e});
        panel.setHairColorNames({"Bright Grey", "Charcoal"});
        panel.setSelectedRaceIndex(0);
        panel.setGenderFemale(false);
        auto setIdx = [&](int id, int v) {
            if (auto* el = panel.find_element_mutable(id)) el->index = v;
        };
        panel.setToggleRange(RaceSexPanel::HAIR_COLOR_TOGGLE_ID, 0, 1);
        setIdx(RaceSexPanel::EYES_TOGGLE_ID, 0);
        setIdx(RaceSexPanel::STYLE_TOGGLE_ID, 0);
        setIdx(RaceSexPanel::HAIR_COLOR_TOGGLE_ID, 1);
        const bool blankAt0 =
            panel.toggleValueText(RaceSexPanel::HAIR_COLOR_TOGGLE_ID).empty();
        setIdx(RaceSexPanel::STYLE_TOGGLE_ID, 1);
        const bool blankAt1 =
            panel.toggleValueText(RaceSexPanel::HAIR_COLOR_TOGGLE_ID).empty();
        record("toggleValueText: all-bit3 hair keeps HairColor blank at every index",
               blankAt0 && blankAt1,
               "at0=" + std::to_string(blankAt0) + " at1=" + std::to_string(blankAt1));
    }

    // --- V-631-1b: only Gender flips; the rest are index cyclers (#199) ---
    // claims.md splits the five toggles: one bool flip (210 Gender) vs four index
    // cyclers (204 Eyes, 211 Race, 214 Style, 215 Hair Color). Eyes is an index
    // cycler (#199): FUN_005c7ba0 gives it a min/max range and its [+0x87C] is an
    // array index, so flipping it would write a bool where an index is expected.
    {
        RaceSexPanel panel3;
        panel3.init();
        const bool before = panel3.toggleChecked(RaceSexPanel::GENDER_TOGGLE_ID);
        panel3.handleClick(RaceSexPanel::GENDER_TOGGLE_ID);
        const bool after = panel3.toggleChecked(RaceSexPanel::GENDER_TOGGLE_ID);
        record("toggle: Gender (210) flips on tap (V-631-1b)", !before && after);

        // 204 is consumed (handleClick returns true) but changes nothing: the
        // renderer routes it to stepToggleFromTap, so neither checked nor index
        // may move here.
        RaceSexPanel eyes;
        eyes.init();
        eyes.setToggleRange(RaceSexPanel::EYES_TOGGLE_ID, 0, 2);
        eyes.stepToggleFromTap(RaceSexPanel::EYES_TOGGLE_ID, 499.0f, 500.0f);  // 0 -> 1
        const bool consumed = eyes.handleClick(RaceSexPanel::EYES_TOGGLE_ID);
        record("toggle: Eyes (204) is consumed, checked/index unchanged",
               consumed && !eyes.toggleChecked(RaceSexPanel::EYES_TOGGLE_ID) &&
                   eyes.toggleIndex(RaceSexPanel::EYES_TOGGLE_ID) == 1);

        const int cyclerToggles[] = {RaceSexPanel::EYES_TOGGLE_ID,
                                     RaceSexPanel::RACE_TOGGLE_ID,
                                     RaceSexPanel::STYLE_TOGGLE_ID,
                                     RaceSexPanel::HAIR_COLOR_TOGGLE_ID};
        bool cyclersClean = true;
        std::string cyclerMsg;
        for (int id : cyclerToggles) {
            panel3.handleClick(id);
            if (panel3.toggleChecked(id)) {
                cyclersClean = false;
                cyclerMsg += " id=" + std::to_string(id);
            }
        }
        record("toggle: index cyclers (204/211/214/215) do not flip (claims.md)",
               cyclersClean, cyclerMsg);
    }
    {
        // Gender: the flip is carried as the panel's value (OFF = Male).
        RaceSexPanel g;
        g.init();
        const bool maleStart = !g.genderFemale();
        g.handleClick(RaceSexPanel::GENDER_TOGGLE_ID);
        const bool female = g.genderFemale();
        g.handleClick(RaceSexPanel::GENDER_TOGGLE_ID);
        const bool backToMale = !g.genderFemale();
        record("toggle: Gender flips the panel value (OFF=Male, ON=Female)",
               maleStart && female && backToMale);
    }
    {
        // The commit consumes the Gender value. Player::gender is 0=Male/1=Female
        // (player.h:69); npcMgr is null so the race path is skipped and no ESM is
        // needed.
        Player player;
        chargen::CommitInput in;
        in.gender = 1;
        const chargen::CommitResult r = chargen::commit(nullptr, player, in);
        record("chargen::commit writes Player::gender (V-631-1b)",
               r.genderApplied && player.gender == 1,
               "applied=" + std::to_string(r.genderApplied) +
                   " gender=" + std::to_string(player.gender));
        const chargen::CommitResult r2 = chargen::commit(nullptr, player, in);
        record("chargen::commit leaves gender alone when unchanged", !r2.genderApplied);
    }
    {
        // #016 stage 1: class field scaffold. Default is iClassCharactergenClass
        // (0x230E6, v752); commit carries the input value. No behavior change yet.
        Player classed;
        record("Player defaults to CharactergenClass 0x230E6",
               classed.classFormID == 0x230E6);
        chargen::CommitInput in;
        in.classFormID = 0x00012345;
        in.name = "Classed";
        const chargen::CommitResult r = chargen::commit(nullptr, classed, in);
        record("chargen::commit carries classFormID",
               classed.classFormID == 0x00012345 && r.nameApplied);
    }    {
        // #003 [推測]: Age slider value [0,1] maps to 15..65 (V-660-A2).
        // The original draws no number; this is the port touch substitute.
        record("age value 0 shows 15", RaceSexPanel::ageNumber(0.0f) == 15);
        record("age value 1 shows 65", RaceSexPanel::ageNumber(1.0f) == 65);
        record("age value 0.5 shows 40", RaceSexPanel::ageNumber(0.5f) == 40);
        record("age clamps out-of-range input",
               RaceSexPanel::ageNumber(-1.0f) == 15 && RaceSexPanel::ageNumber(2.0f) == 65);
    }
    {
        // V-664-2: a gender-only change (race unchanged) must re-apply the race so
        // the ATTR row follows the sex. Before the fix, commit ran
        // applyRaceToPlayer() only when raceChanged, so flipping Gender left the
        // previous (male) row while only the gender byte changed.
        oblivion::ESMManager esm;
        std::vector<uint8_t> bytes = buildAttrRaceEsm(0x00000010);
        esm.loadPluginFromMemory("attr.esm", bytes.data(), bytes.size());

        NpcManager npcMgr;
        npcMgr.setESMManager(&esm);

        Player p;
        // #016: the panel applies the default race live when it opens, so the
        // player already has the male row before the commit runs.
        const bool initialMale = chargen::applyInitialRaceOnOpen(
            &npcMgr, p, 0x00000010);
        const bool maleRow = initialMale && p.attributes.Strength == 1 &&
                             p.attributes.Luck == 8;

        chargen::CommitInput inSex;
        inSex.raceChanged = false;  // race unchanged: only Gender flips
        inSex.gender = 1;           // Female
        chargen::commit(&npcMgr, p, inSex);
        const bool femaleRow = p.attributes.Strength == 11 && p.attributes.Luck == 18;

        record("chargen::commit: gender-only change re-applies the ATTR row",
               maleRow && femaleRow && p.gender == 1,
               "maleRow=" + std::to_string(maleRow) +
                   " femaleRow=" + std::to_string(femaleRow));
    }
    {
        // #016 stage 2a: RACE DATA +16..+31 4 floats (male/female height and
        // weight) are selected by sex in applyRaceToPlayer. All four values are
        // distinct so a swap or a missing field is visible.
        oblivion::ESMManager esm;
        std::vector<uint8_t> bytes =
            buildAttrRaceEsm(0x00000011, 1.10f, 0.95f, 1.20f, 0.80f);
        esm.loadPluginFromMemory("physique.esm", bytes.data(), bytes.size());

        NpcManager npcMgr;
        npcMgr.setESMManager(&esm);

        Player p;
        // #016: the panel opens on the default race and applies it live.
        const bool initialMale = chargen::applyInitialRaceOnOpen(
            &npcMgr, p, 0x00000011);
        const bool maleOk = initialMale &&
                            std::fabs(p.raceHeight - 1.10f) < 1e-5f &&
                            std::fabs(p.raceWeight - 1.20f) < 1e-5f;

        chargen::CommitInput inFemale;
        inFemale.raceChanged = false;  // gender-only change must re-pick the rows
        inFemale.gender = 1;           // Female -> femaleHeight / femaleWeight
        chargen::commit(&npcMgr, p, inFemale);
        const bool femaleOk = std::fabs(p.raceHeight - 0.95f) < 1e-5f &&
                              std::fabs(p.raceWeight - 0.80f) < 1e-5f;
        record("race physique: 4 floats applied by sex (M 1.10/1.20, F 0.95/0.80)",
               maleOk && femaleOk,
               "M=" + std::to_string(maleOk) + " F=" + std::to_string(femaleOk) +
                   " now=" + std::to_string(p.raceHeight) + "/" +
                   std::to_string(p.raceWeight));

        // Re-applying the same race must not accumulate, and a zero value is
        // "unset": fall back to 1.0 rather than collapsing the body scale.
        Player z;
        Player::RaceBonus zero;
        zero.height = 0.0f;
        zero.weight = 0.0f;
        z.applyRace(zero);
        record("race physique: zero/negative falls back to 1.0",
               z.raceHeight == 1.0f && z.raceWeight == 1.0f,
               "h=" + std::to_string(z.raceHeight) + " w=" + std::to_string(z.raceWeight));

        Player::RaceBonus neg;
        neg.height = -0.5f;
        neg.weight = -2.0f;
        z.applyRace(neg);
        const bool negFallback = z.raceHeight == 1.0f && z.raceWeight == 1.0f;

        Player::RaceBonus phys;
        phys.height = 1.25f;
        phys.weight = 0.75f;
        z.applyRace(phys);
        const bool applied = z.raceHeight == 1.25f && z.raceWeight == 0.75f;
        z.applyRace(Player::RaceBonus{});  // no race -> revert to neutral 1.0
        const bool reverted = z.raceHeight == 1.0f && z.raceWeight == 1.0f;
        record("race physique: negative fallback / apply / base revert",
               negFallback && applied && reverted,
               "neg=" + std::to_string(negFallback) + " applied=" +
                   std::to_string(applied) + " reverted=" + std::to_string(reverted));
    }

    // --- #016 stage 2b: Race toggle live apply (renderer callback helper) ---
    {
        // v714: RACE ATTR is the sex's attribute base and level-1 HP is
        // 2 x Endurance; v719/v752: the commit skip means the race was already
        // live-applied. So a real selection change applies the full race.
        oblivion::ESMManager esm;
        std::vector<uint8_t> bytes =
            buildAttrRaceEsm(0x00000011, 1.10f, 0.95f, 1.20f, 0.80f);
        esm.loadPluginFromMemory("live.esm", bytes.data(), bytes.size());
        NpcManager npcMgr;
        npcMgr.setESMManager(&esm);

        Player p;
        p.gender = 0;  // Male
        p.attributes.Strength = 99;
        p.health = 1.0f;
        p.maxHealth = 1.0f;
        const bool applied = chargen::applyRaceLiveOnChange(
            &npcMgr, p, 0x00000010, 0x00000011);
        const bool appliedOk =
            applied && p.raceFormID == 0x00000011 &&
            p.attributes.Strength == 1 && p.attributes.Endurance == 6 &&
            p.maxHealth == 12.0f && p.health == 12.0f &&
            std::fabs(p.raceHeight - 1.10f) < 1e-5f &&
            std::fabs(p.raceWeight - 1.20f) < 1e-5f;
        record("race live: changed race applies full race (base attrs/HP/physique)",
               appliedOk,
               "applied=" + std::to_string(applied) +
                   " str=" + std::to_string(p.attributes.Strength) +
                   " hp=" + std::to_string(static_cast<int>(p.maxHealth)));

        // Unchanged selection must NOT re-apply (would wipe the base attrs).
        p.attributes.Strength = 77;
        const bool sameSkipped =
            !chargen::applyRaceLiveOnChange(&npcMgr, p, 0x00000011, 0x00000011) &&
            p.attributes.Strength == 77 && p.raceFormID == 0x00000011;
        const bool zeroSkipped =
            !chargen::applyRaceLiveOnChange(&npcMgr, p, 0x00000011, 0) &&
            p.attributes.Strength == 77;
        record("race live: same race / zero selection does not re-apply",
               sameSkipped && zeroSkipped,
               "same=" + std::to_string(sameSkipped) + " zero=" +
                   std::to_string(zeroSkipped));

        // An actual race change overwrites the previous base (v714), not adds.
        const bool changed = chargen::applyRaceLiveOnChange(
            &npcMgr, p, 0x00000010, 0x00000011);
        record("race live: race change overwrites prior attribute edit",
               changed && p.attributes.Strength == 1 && p.raceFormID == 0x00000011,
               "changed=" + std::to_string(changed) +
                   " str=" + std::to_string(p.attributes.Strength));

        // The toggle must not touch the FaceGen slider values (panel state).
        RaceSexPanel panel;
        panel.init();
        panel.setAvailableRaces({{0x100, "Imperial", "d"}, {0x101, "Orc", "d"}});
        panel.setSeed(2026);
        panel.setCurrentPage(Page::PAGE_FACE);
        std::function<void(bool)> pending;
        panel.setOnConfirm([&pending](const std::string&,
                                      std::function<void(bool)> done) {
            pending = std::move(done);
        });
        panel.handleClick(RaceSexPanel::RANDOM_BUTTON_ID);
        if (pending) pending(true);
        auto snapshotSliders = [](const RaceSexPanel& rp) {
            std::vector<float> v;
            for (const auto& e : rp.elements()) {
                if (e.type == ElemType::Slider) v.push_back(e.value);
            }
            return v;
        };
        const auto before = snapshotSliders(panel);
        const uint32_t raceBefore = panel.selectedRaceFormID();
        panel.cycleRaceFromTap(400.0f, 500.0f);  // right half -> next race
        const auto after = snapshotSliders(panel);
        bool anyNonZero = false;
        for (float v : before) if (v != 0.0f) anyNonZero = true;
        record("race live: race toggle keeps slider values unchanged",
               raceBefore == 0x100 && panel.selectedRaceFormID() == 0x101 &&
                   before == after && anyNonZero && before.size() == 90,
               "race=" + std::to_string(raceBefore) + "->" +
                   std::to_string(panel.selectedRaceFormID()) +
                   " n=" + std::to_string(before.size()));
    }

    // --- #016 stage 3: commit class guard (v731/v752) ---
    {
        oblivion::ESMManager esm;
        std::vector<uint8_t> bytes = buildAttrRaceEsm(0x00000010);
        esm.loadPluginFromMemory("classguard.esm", bytes.data(), bytes.size());
        NpcManager npcMgr;
        npcMgr.setESMManager(&esm);

        // Stage 2b live apply already put the race on the player; the commit
        // guard (class == iClassCharactergenClass 0x230E6) must skip a second
        // apply so a slider/attribute edit survives the commit.
        Player p;
        p.gender = 0;
        const bool live = chargen::applyRaceLiveOnChange(&npcMgr, p, 0, 0x00000010);
        p.attributes.Strength = 77;
        chargen::CommitInput in;
        in.raceChanged = true;
        in.raceFormID = 0x00000010;
        in.name = "Guarded";
        const chargen::CommitResult r = chargen::commit(&npcMgr, p, in);
        record("commit class guard: class==0x230E6 skips re-apply of live-applied race",
               live && !r.raceApplied && p.attributes.Strength == 77 &&
                   p.raceFormID == 0x00000010 && p.name == "Guarded",
               "live=" + std::to_string(live) + " applied=" +
                   std::to_string(r.raceApplied) + " str=" +
                   std::to_string(p.attributes.Strength));

        // Any class other than the chargen base keeps the heavy re-apply.
        chargen::CommitInput inClass = in;
        inClass.classFormID = 0x00012345;
        const chargen::CommitResult rc = chargen::commit(&npcMgr, p, inClass);
        record("commit class guard: class != 0x230E6 re-applies the race",
               rc.raceApplied && p.attributes.Strength == 1 &&
                   p.classFormID == 0x00012345,
               "applied=" + std::to_string(rc.raceApplied) + " str=" +
                   std::to_string(p.attributes.Strength));

        // The class guard compares only the class, never the race: a fresh
        // player whose race was never applied still skips the commit re-apply
        // while class == 0x230E6 (the panel's initial apply puts the race on
        // the player; commit does not do a first apply).
        Player fresh;
        fresh.gender = 0;
        chargen::CommitInput inFirst;
        inFirst.raceChanged = true;
        inFirst.raceFormID = 0x00000010;
        const chargen::CommitResult rf = chargen::commit(&npcMgr, fresh, inFirst);
        record("commit class guard: class==0x230E6 skips without race look",
               !rf.raceApplied && fresh.raceFormID == 0x00000010 &&
                   fresh.attributes.Strength == 40 && fresh.maxHealth == 80.0f,
               "applied=" + std::to_string(rf.raceApplied) + " str=" +
                   std::to_string(fresh.attributes.Strength));

        // #016 initial apply: panel open applies the default race once; a
        // reopen (player already has a race) must not re-apply and wipe edits.
        Player opened;
        opened.gender = 0;
        const bool once =
            chargen::applyInitialRaceOnOpen(&npcMgr, opened, 0x00000010);
        opened.attributes.Strength = 77;
        const bool again =
            chargen::applyInitialRaceOnOpen(&npcMgr, opened, 0x00000010);
        record("race initial: panel open applies default race once",
               once && !again && opened.raceFormID == 0x00000010 &&
                   opened.attributes.Strength == 77 &&
                   opened.maxHealth == 12.0f,
               "once=" + std::to_string(once) + " again=" +
                   std::to_string(again) + " str=" +
                   std::to_string(opened.attributes.Strength));
    }

    // --- handleClick transition engine (spec §6; pure logic) ---
    {
        RaceSexPanel panel2;
        panel2.init();

        // leaf (Nose) Done -> up one level to Shape.
        panel2.setCurrentPage(Page::PAGE_NOSE);
        const bool consumed = panel2.handleClick(90);
        record("handleClick: leaf Done -> Shape",
               consumed && panel2.currentPage() == Page::PAGE_SHAPE);

        // Main Done -> the commit flow (spec §10.3), not a bare close.
        panel2.setCurrentPage(Page::PAGE_MAIN);
        int confirms = 0;
        panel2.setCurrentName("Bendu Olo");
        panel2.setPlayerName("Martin");
        panel2.setOnConfirm([&confirms](const std::string&, std::function<void(bool)> done) {
            ++confirms;
            done(true);
        });
        panel2.handleClick(90);
        record("handleClick: Main Done runs the commit flow",
               confirms == 1 && panel2.isConfirmed() && panel2.currentPage() == Page::PAGE_MAIN,
               "confirms=" + std::to_string(confirms));

        // family row with target == -1 (Age, id 205) -> consumed, page unchanged.
        panel2.setCurrentPage(Page::PAGE_MAIN);
        const bool ageConsumed = panel2.handleClick(205);
        record("handleClick: family target -1 keeps page",
               ageConsumed && panel2.currentPage() == Page::PAGE_MAIN);

        // Done with no chain row (Race) -> fall through to Main.
        panel2.setCurrentPage(Page::PAGE_RACE);
        panel2.handleClick(90);
        record("handleClick: unmatched Done -> Main",
               panel2.currentPage() == Page::PAGE_MAIN);

        // Main "Complexion" slider (207) is NOT in FAMILY and has no click handler
        // in the original (v662): the click is not consumed and the page stays
        // Main (family no-match -> return, not the chain tail's Main return).
        // "Eyes" (204) is different now: it is an index cycler (#199) that the
        // renderer routes to stepToggleFromTap like 211, so handleClick consumes
        // it (and changes nothing — the renderer owns the value change).
        panel2.setCurrentPage(Page::PAGE_MAIN);
        const bool eyesConsumed = panel2.handleClick(204);
        const bool compConsumed = panel2.handleClick(207);
        record("handleClick(204 consumes / 207 unconsumed), page stays Main",
               eyesConsumed && !compConsumed && panel2.currentPage() == Page::PAGE_MAIN);
    }

    // --- name / confirm / commit + race toggle (spec §10.2/§10.3/§10.4) ---
    {
        // Helper: a panel with two races and callbacks that record what happened.
        auto makePanel = [](RaceSexPanel& p, int& notifies, int& confirms, bool& lastYes,
                            int& commits, std::string* lastMessage = nullptr) {
            p.init();
            p.setAvailableRaces({{0x100, "Imperial", "The Imperial race."},
                                 {0x101, "Orc", "The Orc race."}});
            p.setCurrentRaceFormID(0x100);
            p.setCurrentName("Bendu Olo");
            p.setPlayerName("Bendu Olo");
            p.setOnNotify([&notifies, lastMessage](const std::string& body) {
                ++notifies;
                if (lastMessage) *lastMessage = body;
            });
            p.setOnConfirm([&confirms, &lastYes](const std::string& body,
                                                 std::function<void(bool)> done) {
                ++confirms;
                lastYes = body.find("?") != std::string::npos;  // a confirm prompt
                done(true);
            });
            p.setOnCommit([&commits]() { ++commits; });
        };

        // (a) #255 D3: the sEnterName placeholder is rejected (one reject text).
        {
            RaceSexPanel p;
            int notifies = 0, confirms = 0, commits = 0;
            bool lastYes = false;
            std::string message;
            makePanel(p, notifies, confirms, lastYes, commits, &message);
            p.setPlayerName(RaceSexPanel::kEnterNamePlaceholder);
            const auto action = p.handleDone();
            record("done: placeholder name -> notify, no commit",
                   action == RaceSexPanel::DoneAction::Notify && notifies == 1 &&
                       confirms == 0 && commits == 0 && !p.isConfirmed() &&
                       message == "You must first enter a valid name.",
                   "notify=" + std::to_string(notifies) + " message=" + message);
        }

        // (b) #255 D1: internal spaces are allowed; only an all-space name is
        // rejected. D2: a name equal to the player's current name is allowed.
        {
            RaceSexPanel p;
            int notifies = 0, confirms = 0, commits = 0;
            bool lastYes = false;
            std::string message;
            makePanel(p, notifies, confirms, lastYes, commits, &message);
            p.setPlayerName("Bendu Olo Jr");
            const auto action = p.handleDone();
            record("done: name with an internal space -> confirm, no reject",
                   action == RaceSexPanel::DoneAction::Confirm && notifies == 0 &&
                       confirms == 1 && commits == 1,
                   "notify=" + std::to_string(notifies) + " confirm=" +
                       std::to_string(confirms));

            RaceSexPanel q;
            int qnotifies = 0, qconfirms = 0, qcommits = 0;
            bool qlastYes = false;
            std::string qmessage;
            makePanel(q, qnotifies, qconfirms, qlastYes, qcommits, &qmessage);
            q.setPlayerName("   ");
            const auto spaces_action = q.handleDone();
            record("done: all-space name -> notify, no commit",
                   spaces_action == RaceSexPanel::DoneAction::Notify && qnotifies == 1 &&
                       qcommits == 0 && qmessage == "You must first enter a valid name.",
                   "notify=" + std::to_string(qnotifies) + " message=" + qmessage);

            // D2: matching current_name_ ("Bendu Olo") is not a rejection.
            RaceSexPanel r;
            int rnotifies = 0, rconfirms = 0, rcommits = 0;
            bool rlastYes = false;
            std::string rmessage;
            makePanel(r, rnotifies, rconfirms, rlastYes, rcommits, &rmessage);
            const auto same_action = r.handleDone();
            record("done: name equal to current name -> confirm (no unchanged reject)",
                   same_action == RaceSexPanel::DoneAction::Confirm && rnotifies == 0 &&
                       rconfirms == 1 && rcommits == 1,
                   "notify=" + std::to_string(rnotifies) + " confirm=" +
                       std::to_string(rconfirms));
        }

        // (c) empty name -> notify only.
        {
            RaceSexPanel p;
            int notifies = 0, confirms = 0, commits = 0;
            bool lastYes = false;
            std::string message;
            makePanel(p, notifies, confirms, lastYes, commits, &message);
            p.setPlayerName("");
            const auto action = p.handleDone();
            record("done: empty name -> notify, no commit",
                   action == RaceSexPanel::DoneAction::Notify && notifies == 1 && commits == 0 &&
                       message == "You must first enter a valid name.",
                   "notify=" + std::to_string(notifies) + " message=" + message);
        }

        // (d) valid new name -> confirm; Yes -> commit.
        {
            RaceSexPanel p;
            int notifies = 0, confirms = 0, commits = 0;
            bool lastYes = false;
            makePanel(p, notifies, confirms, lastYes, commits);
            p.setPlayerName("Martin");
            const auto action = p.handleDone();
            record("done: valid name -> confirm -> Yes commits",
                   action == RaceSexPanel::DoneAction::Confirm && lastYes && confirms == 1 &&
                       commits == 1 && p.isConfirmed(),
                   "confirm=" + std::to_string(confirms) + " commit=" + std::to_string(commits));
        }

        // (e) valid new name -> confirm; No -> no commit.
        {
            RaceSexPanel p;
            int notifies = 0, confirms = 0, commits = 0;
            bool lastYes = false;
            p.init();
            p.setAvailableRaces({{0x100, "Imperial", "d"}, {0x101, "Orc", "d"}});
            p.setCurrentRaceFormID(0x100);
            p.setCurrentName("Bendu Olo");
            p.setPlayerName("Martin");
            p.setOnConfirm([&confirms](const std::string&, std::function<void(bool)> done) {
                ++confirms;
                done(false);  // No
            });
            p.setOnCommit([&commits]() { ++commits; });
            const auto action = p.handleDone();
            record("done: confirm No -> no commit",
                   action == RaceSexPanel::DoneAction::Confirm && confirms == 1 && commits == 0 &&
                       !p.isConfirmed(),
                   "confirm=" + std::to_string(confirms) + " commit=" + std::to_string(commits));
        }

        // (f) article heuristic (V-654-2).
        record("articleFor: vowel -> an, consonant -> a",
               std::string(RaceSexPanel::articleFor("Orc")) == "an" &&
                   std::string(RaceSexPanel::articleFor("Martin")) == "a" &&
                   std::string(RaceSexPanel::articleFor("")) == "a");

        // #255 D5 / v1044 §2: the confirm prompt's subject is the selected
        // race and the wording is the canon static strings + "%s %s?".
        {
            RaceSexPanel p;
            std::string body;
            p.init();
            p.setAvailableRaces({{0x100, "Argonian", "d"}, {0x101, "Breton", "d"}});
            std::function<void(const std::string&, std::function<void(bool)>)> cb =
                [&body](const std::string& b, std::function<void(bool)> done) {
                    body = b;
                    done(false);
                };
            p.setOnConfirm(cb);
            p.setPlayerName("Martin");
            p.setSelectedRaceIndex(0);
            const auto argAction = p.handleDone();
            const std::string argon = body;
            p.setSelectedRaceIndex(1);
            const auto bretonAction = p.handleDone();
            record("done: confirm prompt uses race name with canon a/an wording",
                   argAction == RaceSexPanel::DoneAction::Confirm &&
                       argon == "Are you sure you want to be an Argonian?" &&
                       bretonAction == RaceSexPanel::DoneAction::Confirm &&
                       body == "Are you sure you want to be a Breton?",
                   "argon='" + argon + "' breton='" + body + "'");
        }

        // (g) race toggle: the ends wrap (V-654-3), no-op when unchanged.
        {
            RaceSexPanel p;
            int notifies = 0, confirms = 0, commits = 0;
            bool lastYes = false;
            makePanel(p, notifies, confirms, lastYes, commits);
            p.setSelectedRaceIndex(0);
            p.cycleRace(-1);  // left end wraps to the last race
            const bool wrapLo = (p.selectedRaceIndex() == p.raceCount() - 1);
            p.setSelectedRaceIndex(p.raceCount() - 1);
            p.cycleRace(+1);  // right end wraps to the first
            const bool wrapHi = (p.selectedRaceIndex() == 0);
            record("race toggle: -1/+1 wrap at the ends", wrapLo && wrapHi,
                   "lo=" + std::to_string(wrapLo) + " hi=" + std::to_string(wrapHi));

            p.setSelectedRaceIndex(0);
            const bool sameNoop = !p.raceChanged();  // 0x100 == current 0x100
            p.setSelectedRaceIndex(1);
            const bool changed = p.raceChanged();     // 0x101 != current
            record("race: same as current -> no-op, different -> changed",
                   sameNoop && changed && p.selectedRaceFormID() == 0x101 &&
                       p.selectedRaceName() == "Orc");
        }

        // (h) tap halves: left -> -1, right -> +1, wrapping at the ends.
        {
            RaceSexPanel p;
            int notifies = 0, confirms = 0, commits = 0;
            bool lastYes = false;
            makePanel(p, notifies, confirms, lastYes, commits);
            const float w = 500.0f;  // 2 races -> index [0,1]
            p.setSelectedRaceIndex(1);
            p.cycleRaceFromTap(10.0f, w);       // left half -> -1
            const bool leftDown = (p.selectedRaceIndex() == 0);
            p.cycleRaceFromTap(10.0f, w);       // left end wraps to the last
            const bool leftWrap = (p.selectedRaceIndex() == 1);
            p.cycleRaceFromTap(w - 1.0f, w);    // right half -> +1
            const bool rightUp = (p.selectedRaceIndex() == 0);
            p.cycleRaceFromTap(w - 1.0f, w);    // right end wraps to the first
            const bool rightWrap = (p.selectedRaceIndex() == 1);
            p.setSelectedRaceIndex(0);
            p.cycleRaceFromTap(w * 0.5f, w);    // midpoint = right half
            const bool midRight = (p.selectedRaceIndex() == 1);
            record("race tap: left -1 / right +1, wrapping",
                   leftDown && leftWrap && rightUp && rightWrap && midRight,
                   "L=" + std::to_string(leftDown) + " R=" + std::to_string(rightUp));
        }

        // (i) handleClick(211) is consumed and does nothing (spec §10.4).
        {
            RaceSexPanel p;
            int notifies = 0, confirms = 0, commits = 0;
            bool lastYes = false;
            makePanel(p, notifies, confirms, lastYes, commits);
            p.setSelectedRaceIndex(0);
            p.setCurrentPage(Page::PAGE_RACE);
            const bool consumed = p.handleClick(RaceSexPanel::RACE_TOGGLE_ID);
            record("handleClick(211): consumed, no page change, no cycle",
                   consumed && p.currentPage() == Page::PAGE_RACE &&
                       p.selectedRaceIndex() == 0);
        }

        // (j) index cyclers (204 Eyes / 214 Style / 215 Hair Color, spec §10.9):
        // the tapped half steps the descriptor index and the ends wrap; checked
        // never changes. Widen 0..2 so a mid step is distinguishable from a wrap.
        {
            RaceSexPanel p;
            p.init();
            const int cyclers[] = {RaceSexPanel::EYES_TOGGLE_ID,
                                   RaceSexPanel::STYLE_TOGGLE_ID,
                                   RaceSexPanel::HAIR_COLOR_TOGGLE_ID};
            const float w = 500.0f;
            bool ok = true;
            std::string msg;
            for (int id : cyclers) {
                p.setToggleRange(id, 0, 2);
                p.stepToggleFromTap(id, w - 1.0f, w);  // mid: 0 -> 1
                if (p.toggleIndex(id) != 1) { ok = false; msg += " midUp=" + std::to_string(id); }
                p.stepToggleFromTap(id, 10.0f, w);     // mid: 1 -> 0
                if (p.toggleIndex(id) != 0) { ok = false; msg += " midDown=" + std::to_string(id); }
                p.stepToggleFromTap(id, 10.0f, w);     // min + left wraps to max
                if (p.toggleIndex(id) != 2) { ok = false; msg += " wrapLo=" + std::to_string(id); }
                p.stepToggleFromTap(id, w - 1.0f, w);  // max + right wraps to min
                if (p.toggleIndex(id) != 0) { ok = false; msg += " wrapHi=" + std::to_string(id); }
                if (p.toggleChecked(id)) { ok = false; msg += " checked=" + std::to_string(id); }
            }
            record("index cyclers (204/214/215): left/right step and wrap, checked unchanged",
                   ok, msg);
        }

        // (k) index cycler display value (#195): 211 reads the race state
        // (selectedRaceIndex/raceCount), 214 reads the descriptor index/span.
        {
            RaceSexPanel p;
            p.init();
            p.setAvailableRaces({{0x100, "Imperial", "d"}, {0x101, "Orc", "d"}});
            const RaceSexPanel::Element* race = nullptr;
            const RaceSexPanel::Element* style = nullptr;
            for (const auto& e : p.elements()) {
                if (e.id == RaceSexPanel::RACE_TOGGLE_ID) race = &e;
                if (e.id == RaceSexPanel::STYLE_TOGGLE_ID) style = &e;
            }
            bool ok = race != nullptr && style != nullptr;
            std::string msg;
            if (ok) {
                p.setSelectedRaceIndex(0);
                ok = ok && p.toggleDisplayIndex(*race) == 0 &&
                     p.toggleDisplayCount(*race) == p.raceCount();
                p.setSelectedRaceIndex(p.raceCount() - 1);  // 211 follows the race
                ok = ok && p.toggleDisplayIndex(*race) == p.raceCount() - 1;
                p.setToggleRange(RaceSexPanel::STYLE_TOGGLE_ID, 0, 2);
                ok = ok && p.toggleDisplayIndex(*style) ==
                               p.toggleIndex(RaceSexPanel::STYLE_TOGGLE_ID) &&
                     p.toggleDisplayCount(*style) == 3;
            } else {
                msg = "211/214 elements not found";
            }
            record("index cycler display: 211 follows the race state, 214 the descriptor",
                   ok, msg);
        }

        // (l) built-in range (#210): the builder supplies the index range itself
        // (FUN_005c7ba0), overriding the XML default. 215 Hair Color = 0..15 (a
        // constant, the 16-entry iHairColor00..15 palette); 214 Style / 204 Eyes
        // are set by refreshIndexRanges() from the race counts, so with no race
        // seeded they are 0..0 (a single cell).
        {
            RaceSexPanel p;
            p.init();
            const RaceSexPanel::Element* style = nullptr;
            const RaceSexPanel::Element* hairColor = nullptr;
            for (const auto& e : p.elements()) {
                if (e.id == RaceSexPanel::STYLE_TOGGLE_ID) style = &e;
                if (e.id == RaceSexPanel::HAIR_COLOR_TOGGLE_ID) hairColor = &e;
            }
            bool ok = style != nullptr && hairColor != nullptr;
            std::string msg;
            if (ok) {
                ok = ok && p.toggleDisplayCount(*hairColor) == 16;  // 0..15
                ok = ok && p.toggleDisplayCount(*style) == 1;       // 0..0 (no race)
                const float w = 500.0f;
                const int hc = RaceSexPanel::HAIR_COLOR_TOGGLE_ID;
                p.stepToggleFromTap(hc, w - 1.0f, w);               // 0 -> 1
                if (p.toggleIndex(hc) != 1) {
                    ok = false;
                    msg += " up=" + std::to_string(p.toggleIndex(hc));
                }
                for (int i = 0; i < 14; ++i) {                      // 1 -> 15
                    p.stepToggleFromTap(hc, w - 1.0f, w);
                }
                if (p.toggleIndex(hc) != 15) {
                    ok = false;
                    msg += " max=" + std::to_string(p.toggleIndex(hc));
                }
                p.stepToggleFromTap(hc, w - 1.0f, w);               // 15 + right -> 0
                if (p.toggleIndex(hc) != 0) {
                    ok = false;
                    msg += " wrap=" + std::to_string(p.toggleIndex(hc));
                }
            } else {
                msg = "214/215 elements not found";
            }
            record("range (#210): 215 Hair Color 0..15 wraps 15->0; 214 Style 0..0 with no race",
                   ok, msg);
        }
    }

    // --- #210: race/gender-driven index ranges (Eyes 204 / Style 214) ---
    {
        // A race's counts drive the ranges: Style follows the Gender toggle,
        // Eyes does not. refreshIndexRanges() runs on seed / race change /
        // gender flip, and setToggleRange clamps an index that no longer fits.
        auto countOf = [](const RaceSexPanel& panel, int id) {
            for (const auto& e : panel.elements()) {
                if (e.id == id) return panel.toggleDisplayCount(e);
            }
            return 0;
        };
        const int kStyle = RaceSexPanel::STYLE_TOGGLE_ID;
        const int kEyes = RaceSexPanel::EYES_TOGGLE_ID;

        RaceSexPanel p;
        p.init();
        // Race 0: male 3 / female 2 / eyes 5.  Race 1: male 1 / female 1 / eyes 2.
        p.setAvailableRaces({{0x100, "Imperial", "d", 3, 2, 5},
                             {0x101, "Orc", "d", 1, 1, 2}});

        // Initial: after setAvailableRaces the ranges are set (race 0, male).
        {
            const bool ok = countOf(p, kStyle) == 3 && countOf(p, kEyes) == 5;
            record("range initial: setAvailableRaces seeds Style 0..2 / Eyes 0..4 (male)",
                   ok, "style=" + std::to_string(countOf(p, kStyle)) +
                       " eyes=" + std::to_string(countOf(p, kEyes)));
        }

        // Gender flip swaps the Style range (3 -> 2), Eyes is unchanged.
        {
            const int before = countOf(p, kStyle);
            p.handleClick(RaceSexPanel::GENDER_TOGGLE_ID);  // Male -> Female
            const int after = countOf(p, kStyle);
            const bool ok = before == 3 && after == 2 && countOf(p, kEyes) == 5;
            record("range gender flip: Style 3 -> 2 (female), Eyes stays 5", ok,
                   "style " + std::to_string(before) + "->" + std::to_string(after));
        }

        // Race change swaps both, and an out-of-range index is clamped.
        {
            p.handleClick(RaceSexPanel::GENDER_TOGGLE_ID);  // back to Male
            // Park the Eyes index at 4 (race 0's max) so race 1 (max 1) clamps it.
            p.setToggleRange(kEyes, 0, 4);
            for (int i = 0; i < 4; ++i) {
                p.stepToggleFromTap(kEyes, 999.0f, 500.0f);
            }
            const int eyesBefore = p.toggleIndex(kEyes);
            p.setSelectedRaceIndex(1);
            // Race 1 has one male Style entry, so its range is 0..0 (max = count-1).
            const bool ok = eyesBefore == 4 && countOf(p, kStyle) == 1 &&
                            countOf(p, kEyes) == 2 && p.toggleIndex(kEyes) == 1;
            record("range race change: Style/Eyes follow the race, index clamps 4 -> 1", ok,
                   "eyesBefore=" + std::to_string(eyesBefore) +
                       " style=" + std::to_string(countOf(p, kStyle)) +
                       " eyes=" + std::to_string(countOf(p, kEyes)) +
                       " idx=" + std::to_string(p.toggleIndex(kEyes)));
        }

        // A one-entry Style list is a 0..0 range: stepping must not move it.
        {
            p.stepToggleFromTap(kStyle, 999.0f, 500.0f);  // tap right
            p.stepToggleFromTap(kStyle, 1.0f, 1.0f);      // tap left
            record("range single-entry: Style 0..0 stays at index 0",
                   p.toggleIndex(kStyle) == 0,
                   "idx=" + std::to_string(p.toggleIndex(kStyle)));
        }

        // cycleRace routes through setSelectedRaceIndex, so the ranges follow.
        {
            RaceSexPanel q;
            q.init();
            q.setAvailableRaces({{0x100, "Imperial", "d", 3, 3, 5},
                                 {0x101, "Orc", "d", 1, 1, 2}});
            q.cycleRace(+1);  // -> race 1
            const bool ok = q.selectedRaceIndex() == 1 && countOf(q, kStyle) == 1 &&
                            countOf(q, kEyes) == 2;
            record("range cycleRace: the ranges follow the cycled race", ok,
                   "idx=" + std::to_string(q.selectedRaceIndex()) +
                       " style=" + std::to_string(countOf(q, kStyle)));
        }
    }

    // --- Random / Reset (spec §10.7; pure logic) ---
    {
        // The 90 slider values, in builder order.
        auto sliderValues = [](const RaceSexPanel& p) {
            std::vector<float> v;
            for (const auto& e : p.elements()) {
                if (e.type == ElemType::Slider) v.push_back(e.value);
            }
            return v;
        };

        // sliderCount == 90 (spec §2: 90 sliders over the 21 pages).
        {
            RaceSexPanel p;
            p.init();
            record("random/reset: sliderCount == 90", p.sliderCount() == 90,
                   std::to_string(p.sliderCount()));
        }

        // (a) Random: first click asks once and leaves values alone; Yes changes
        // them; the flag stays set, so the second click runs with no dialog.
        {
            RaceSexPanel p;
            p.init();
            p.setSeed(12345);
            p.setCurrentPage(Page::PAGE_FACE);
            int confirms = 0;
            std::function<void(bool)> pending;
            p.setOnConfirm([&confirms, &pending](const std::string&,
                                                 std::function<void(bool)> done) {
                ++confirms;
                pending = std::move(done);
            });
            const auto before = sliderValues(p);
            const bool consumed = p.handleClick(RaceSexPanel::RANDOM_BUTTON_ID);
            record("random: first click -> confirm once, values unchanged",
                   consumed && confirms == 1 && sliderValues(p) == before &&
                       p.randomArmed() && p.currentPage() == Page::PAGE_FACE,
                   "confirms=" + std::to_string(confirms));

            if (pending) pending(true);
            const auto afterYes = sliderValues(p);
            record("random: Yes -> values change, page stays Face",
                   afterYes != before && p.currentPage() == Page::PAGE_FACE);

            const int confirmsBefore = confirms;
            p.handleClick(RaceSexPanel::RANDOM_BUTTON_ID);
            record("random: second click -> no dialog, immediate change",
                   confirms == confirmsBefore && sliderValues(p) != afterYes,
                   "confirms=" + std::to_string(confirms));
        }

        // (a2) the flag is set BEFORE the dialog is shown: a click that arrives
        // while the first dialog is still open runs the body directly (no second
        // confirm). This pins the "armed=true -> on_confirm_" order.
        {
            RaceSexPanel p;
            p.init();
            p.setSeed(4242);
            p.setCurrentPage(Page::PAGE_FACE);
            int confirms = 0;
            std::function<void(bool)> pending;
            p.setOnConfirm([&confirms, &pending](const std::string&,
                                                 std::function<void(bool)> done) {
                ++confirms;
                pending = std::move(done);
            });
            const auto before = sliderValues(p);
            p.handleClick(RaceSexPanel::RANDOM_BUTTON_ID);  // dialog 1 (left open)
            const bool armedAfterFirst = p.randomArmed();
            p.handleClick(RaceSexPanel::RANDOM_BUTTON_ID);  // flag already set -> body
            record("random: flag set before the dialog (2nd click skips it)",
                   confirms == 1 && armedAfterFirst && sliderValues(p) != before,
                   "confirms=" + std::to_string(confirms));
        }

        // (b) Random: No leaves values alone and clears the flag (the original's
        // cb clears [0xB3B4C8] on a non-Yes answer), so the next click asks again.
        {
            RaceSexPanel p;
            p.init();
            p.setSeed(777);
            p.setCurrentPage(Page::PAGE_FACE);
            int confirms = 0;
            std::function<void(bool)> pending;
            p.setOnConfirm([&confirms, &pending](const std::string&,
                                                 std::function<void(bool)> done) {
                ++confirms;
                pending = std::move(done);
            });
            const auto before = sliderValues(p);
            p.handleClick(RaceSexPanel::RANDOM_BUTTON_ID);
            if (pending) pending(false);  // No
            record("random: No -> values unchanged, flag cleared",
                   confirms == 1 && sliderValues(p) == before && !p.randomArmed());
            p.handleClick(RaceSexPanel::RANDOM_BUTTON_ID);
            record("random: after No the next click asks again",
                   confirms == 2 && p.randomArmed(),
                   "confirms=" + std::to_string(confirms));
        }

        // (c) Random: fixed seed reproduces the draw; all values in [0,1].
        {
            auto draw = [&sliderValues](uint32_t seed) {
                RaceSexPanel p;
                p.init();
                p.setSeed(seed);
                p.setCurrentPage(Page::PAGE_FACE);
                std::function<void(bool)> pending;
                p.setOnConfirm([&pending](const std::string&,
                                          std::function<void(bool)> done) {
                    pending = std::move(done);
                });
                p.handleClick(RaceSexPanel::RANDOM_BUTTON_ID);
                if (pending) pending(true);
                return sliderValues(p);
            };
            const auto a = draw(2026);
            const auto b = draw(2026);
            const auto c = draw(2027);
            bool inRange = (a.size() == 90);
            for (float v : a) {
                if (!(v >= 0.0f && v <= 1.0f)) inRange = false;
            }
            record("random: 90 values in [0,1], fixed seed reproducible",
                   inRange && a == b && a != c, "n=" + std::to_string(a.size()));
        }

        // (d) user3 (0xFB1) 3-writes land only on (Main, Age)/(Main, Complexion).
        {
            RaceSexPanel p;
            p.init();
            p.setSeed(5);
            p.setCurrentPage(Page::PAGE_FACE);
            std::function<void(bool)> pending;
            p.setOnConfirm([&pending](const std::string&,
                                      std::function<void(bool)> done) {
                pending = std::move(done);
            });
            p.handleClick(RaceSexPanel::RANDOM_BUTTON_ID);
            if (pending) pending(true);
            int touched = 0;
            bool onlyTwo = true;
            for (const auto& e : p.elements()) {
                if (e.user3_writes == 0) continue;
                ++touched;
                const bool isMainAge =
                    (e.page_slot == Page::PAGE_MAIN && e.label == "Age");
                const bool isMainComp =
                    (e.page_slot == Page::PAGE_MAIN && e.label == "Complexion");
                if (!(isMainAge || isMainComp) || e.user3_writes != 3 ||
                    e.user3 != 0.0f) {
                    onlyTwo = false;
                }
            }
            record("random: user3 3-writes only on (Main,Age)/(Main,Complexion)",
                   touched == 2 && onlyTwo, "touched=" + std::to_string(touched));
        }

        // (e) Reset: Yes zeroes every slider and keeps the page on Face.
        {
            RaceSexPanel p;
            p.init();
            p.setSeed(99);
            p.setCurrentPage(Page::PAGE_FACE);
            int confirms = 0;
            std::function<void(bool)> pending;
            p.setOnConfirm([&confirms, &pending](const std::string&,
                                                 std::function<void(bool)> done) {
                ++confirms;
                pending = std::move(done);
            });
            // Randomize first so the sliders are non-zero.
            p.handleClick(RaceSexPanel::RANDOM_BUTTON_ID);
            if (pending) pending(true);
            bool anyNonZero = false;
            for (float v : sliderValues(p)) {
                if (v != 0.0f) anyNonZero = true;
            }
            // Reset: first click asks, Yes zeroes.
            p.handleClick(RaceSexPanel::RESET_BUTTON_ID);
            if (pending) pending(true);
            const auto resetVals = sliderValues(p);
            bool allZero = (resetVals.size() == 90);
            for (float v : resetVals) {
                if (v != 0.0f) allZero = false;
            }
            record("reset: Yes -> all 90 sliders 0.0, page stays Face",
                   anyNonZero && allZero && p.currentPage() == Page::PAGE_FACE,
                   "n=" + std::to_string(resetVals.size()));
        }
        // Reset also returns the Eyes index cycler to 0 (#199): the original
        // writes [+0x87C] = 0 in three places (the revert).
        {
            RaceSexPanel p;
            p.init();
            p.setCurrentPage(Page::PAGE_FACE);
            std::function<void(bool)> pending;
            p.setOnConfirm([&pending](const std::string&,
                                      std::function<void(bool)> done) {
                pending = std::move(done);
            });
            p.setToggleRange(RaceSexPanel::EYES_TOGGLE_ID, 0, 3);
            p.stepToggleFromTap(RaceSexPanel::EYES_TOGGLE_ID, 499.0f, 500.0f);  // 0 -> 1
            const bool moved = (p.toggleIndex(RaceSexPanel::EYES_TOGGLE_ID) == 1);
            p.handleClick(RaceSexPanel::RESET_BUTTON_ID);
            if (pending) pending(true);
            record("reset: Yes returns the Eyes index cycler to 0 (#199)",
                   moved && p.toggleIndex(RaceSexPanel::EYES_TOGGLE_ID) == 0);
        }
    }

    // --- race application to the Player (spec §10.8; pure logic) ---
    {
        // AV 0x0E = Blade, 0x12 = Heavy Armor, 0x0C = Armorer (canonical order).
        Player p;  // struct defaults = the chargen base (10 skills / 40 attrs)
        Player::RaceBonus a;
        a.skillBonuses = {{0x0E, 10}, {0x12, 5}};  // Blade +10, Heavy Armor +5
        a.spells = {0xAAA, 0xBBB};
        p.applyRace(a);
        record("race: skill bonuses applied on the base",
               p.skills.Blade == 20 && p.skills.HeavyArmor == 15 &&
                   p.skills.Armorer == 10 && p.knownSpells.size() == 2,
               "Blade=" + std::to_string(p.skills.Blade) +
                   " HA=" + std::to_string(p.skills.HeavyArmor) +
                   " known=" + std::to_string(p.knownSpells.size()));

        // Re-applying the SAME race must not double the bonus or the spells.
        p.applyRace(a);
        record("race: same race re-apply -> no double bonus / no dup spells",
               p.skills.Blade == 20 && p.skills.HeavyArmor == 15 &&
                   p.knownSpells.size() == 2,
               "Blade=" + std::to_string(p.skills.Blade) +
                   " known=" + std::to_string(p.knownSpells.size()));

        // Switching race drops the previous bonus and spells.
        Player::RaceBonus b;
        b.skillBonuses = {{0x0C, 7}};  // Armorer +7
        b.spells = {0xCCC};
        p.applyRace(b);
        record("race: switch -> previous bonus/spells gone, new applied",
               p.skills.Blade == 10 && p.skills.HeavyArmor == 10 &&
                   p.skills.Armorer == 17 && p.knownSpells.size() == 1 &&
                   p.knownSpells[0] == 0xCCC,
               "Armorer=" + std::to_string(p.skills.Armorer) +
                   " known=" + std::to_string(p.knownSpells.size()));

        // An unused slot (0xFF) or an out-of-window AV is ignored.
        Player q;
        Player::RaceBonus c;
        c.skillBonuses = {{0xFF, 50}, {0x00, 50}, {0x21, 50}};
        q.applyRace(c);
        record("race: 0xFF / out-of-window AV ignored",
               q.skills.Armorer == 10 && q.skills.Blade == 10 &&
                   q.skills.Speechcraft == 10,
               "Armorer=" + std::to_string(q.skills.Armorer));

        // Attributes and vitals revert to the chargen base.
        Player r;
        r.attributes.Strength = 99;
        r.maxHealth = 5.0f;
        r.applyRace({});
        record("race: attributes/vitals revert to the base",
               r.attributes.Strength == Player::BASE_ATTRIBUTE &&
                   r.maxHealth == Player::BASE_MAX_HEALTH &&
                   r.health == r.maxHealth && r.skills.Blade == Player::BASE_SKILL,
               "Str=" + std::to_string(r.attributes.Strength) +
                   " HP=" + std::to_string(static_cast<int>(r.maxHealth)));

        // V-664-2: a race WITH ATTR assigns the base (not adds). All 8 values
        // differ, so a swap or an offset in the field table shows up here.
        Player s;
        Player::RaceBonus d;
        d.hasAttr = true;
        d.attrs = {1, 2, 3, 4, 5, 6, 7, 8};
        s.applyRace(d);
        record("race: ATTR present -> 8 attributes assigned (not added)",
               s.attributes.Strength == 1 && s.attributes.Intelligence == 2 &&
                   s.attributes.Willpower == 3 && s.attributes.Agility == 4 &&
                   s.attributes.Speed == 5 && s.attributes.Endurance == 6 &&
                   s.attributes.Personality == 7 && s.attributes.Luck == 8,
               "Str=" + std::to_string(s.attributes.Strength) +
                   " Luck=" + std::to_string(s.attributes.Luck));

        // Re-applying must NOT double them (the += regression guard).
        s.applyRace(d);
        record("race: ATTR re-apply -> still 1..8 (no accumulation)",
               s.attributes.Strength == 1 && s.attributes.Luck == 8,
               "Str=" + std::to_string(s.attributes.Strength) +
                   " Luck=" + std::to_string(s.attributes.Luck));

        // A race WITHOUT ATTR (hasAttr=false) keeps the BASE_ATTRIBUTE fallback.
        Player::RaceBonus e;  // hasAttr = false
        s.applyRace(e);
        record("race: ATTR absent -> falls back to BASE_ATTRIBUTE",
               s.attributes.Strength == Player::BASE_ATTRIBUTE &&
                   s.attributes.Luck == Player::BASE_ATTRIBUTE,
               "Str=" + std::to_string(s.attributes.Strength));

        // Switching to a different ATTR race leaves none of the old values.
        Player t;
        Player::RaceBonus f;
        f.hasAttr = true;
        f.attrs = {11, 12, 13, 14, 15, 16, 17, 18};
        t.applyRace(f);
        t.applyRace(d);  // 11..18 -> 1..8
        record("race: ATTR switch -> previous values gone (11..18 -> 1..8)",
               t.attributes.Strength == 1 && t.attributes.Luck == 8,
               "Str=" + std::to_string(t.attributes.Strength) +
                   " Luck=" + std::to_string(t.attributes.Luck));

        // v636/#197: maxHealth = 2 × Endurance; health clamps down to it.
        {
            Player h;  // base Endurance 40 -> 80
            record("health: base Endurance 40 -> maxHealth 80",
                   h.maxHealth == 80.0f && h.maxHealth == Player::BASE_MAX_HEALTH,
                   "maxHealth=" + std::to_string(static_cast<int>(h.maxHealth)));

            Player::RaceBonus r2;
            r2.hasAttr = true;
            r2.attrs = {1, 2, 3, 4, 5, 6, 7, 8};  // Endurance (index 5) = 6
            Player h2;
            h2.applyRace(r2);
            record("health: race ATTR Endurance 6 -> maxHealth 12",
                   h2.maxHealth == 12.0f && h2.health == 12.0f,
                   "maxHealth=" + std::to_string(static_cast<int>(h2.maxHealth)));

            Player h3;
            Player::RaceBonus r3;  // hasAttr=false -> Endurance stays 40
            h3.applyRace(r3);
            record("health: no ATTR -> maxHealth 80 (BASE_MAX_HEALTH)",
                   h3.maxHealth == 80.0f,
                   "maxHealth=" + std::to_string(static_cast<int>(h3.maxHealth)));

            // Endurance falls (Nord 50 -> Argonian 30): health clamps to the new max.
            Player h4;
            Player::RaceBonus nord;
            nord.hasAttr = true;
            nord.attrs = {40, 40, 40, 40, 40, 50, 40, 40};  // Endurance 50 -> 100
            h4.applyRace(nord);
            const bool nord100 = (h4.maxHealth == 100.0f && h4.health == 100.0f);
            Player::RaceBonus arg;
            arg.hasAttr = true;
            arg.attrs = {40, 40, 40, 40, 40, 30, 40, 40};  // Endurance 30 -> 60
            h4.applyRace(arg);
            const bool refilled = (h4.maxHealth == 60.0f && h4.health == 60.0f);
            record("health: Endurance 50 -> 30 refills health to the new max", nord100 && refilled,
                   "max=" + std::to_string(static_cast<int>(h4.maxHealth)) +
                       " hp=" + std::to_string(static_cast<int>(h4.health)));

            // Re-applying the same race does not grow maxHealth.
            Player h5;
            h5.applyRace(r2);
            h5.applyRace(r2);
            record("health: re-apply -> maxHealth stays 12 (no growth)",
                   h5.maxHealth == 12.0f,
                   "maxHealth=" + std::to_string(static_cast<int>(h5.maxHealth)));

            // #197 increase direction: the same path must follow maxHealth UP,
            // not only clamp it down. arg (Endurance 30 -> 60) then nord
            // (Endurance 50 -> 100); health tracks the new maximum each step.
            Player h6;
            Player::RaceBonus arg30;
            arg30.hasAttr = true;
            arg30.attrs = {40, 40, 40, 40, 40, 30, 40, 40};  // Endurance 30 -> 60
            h6.applyRace(arg30);
            const bool up1 = (h6.maxHealth == 60.0f && h6.health == 60.0f);
            Player::RaceBonus nord50;
            nord50.hasAttr = true;
            nord50.attrs = {40, 40, 40, 40, 40, 50, 40, 40};  // Endurance 50 -> 100
            h6.applyRace(nord50);
            const bool up2 = (h6.maxHealth == 100.0f && h6.health == 100.0f);
            record("health: Endurance 30 -> 50 raises maxHealth and health (60 -> 100)",
                   up1 && up2,
                   "max=" + std::to_string(static_cast<int>(h6.maxHealth)) +
                       " hp=" + std::to_string(static_cast<int>(h6.health)));

            // #197 clamp path (refill=false): a caller that must not heal only
            // clamps a current health that exceeds the new maximum.
            Player h7;
            h7.attributes.Endurance = 40;  // maxHealth 80
            h7.health = 80.0f;
            h7.attributes.Endurance = 20;  // new maxHealth 40
            h7.recomputeMaxHealth(false);
            record("health: refill=false clamps health to the new max (80 -> 40)",
                   h7.maxHealth == 40.0f && h7.health == 40.0f,
                   "max=" + std::to_string(static_cast<int>(h7.maxHealth)) +
                       " hp=" + std::to_string(static_cast<int>(h7.health)));

            // #197 boundary: Endurance 0 yields maxHealth 0 and health 0. This is
            // NOT a death transition (takeDamage logs death only when health
            // crosses from >=1.0 to 0), so no death fires here. A corrupt save
            // can carry a negative Endurance; it is floored at 0, same result.
            Player h8;
            h8.attributes.Endurance = 0;
            h8.recomputeMaxHealth(true);
            const bool zero = (h8.maxHealth == 0.0f && h8.health == 0.0f);
            Player h9;
            h9.attributes.Endurance = -5;
            h9.recomputeMaxHealth(true);
            const bool negative = (h9.maxHealth == 0.0f && h9.health == 0.0f);
            record("health: Endurance 0 and negative floor to maxHealth 0 / health 0",
                   zero && negative,
                   "zero=" + std::to_string(static_cast<int>(h8.maxHealth)) +
                       " neg=" + std::to_string(static_cast<int>(h9.maxHealth)));
        }

        // Player::isFemale() is the single 0/1 test (V-631-1b inversion guard).
        Player g2;
        g2.gender = 0;
        const bool maleNotFemale = !g2.isFemale();
        g2.gender = 1;
        record("Player::isFemale maps gender 0/1", maleNotFemale && g2.isFemale(),
               "gender=" + std::to_string(g2.gender));
    }

    // --- geometry + hitTest (spec §9; pure logic) ---
    {
        RaceSexPanel g;
        g.init();
        g.setVisible(true);

        // §9.2: the gutter is a constant 40px, only when >6 items.
        const int mainW = g.paneWidth(Page::PAGE_MAIN);    // 6 items
        const int shapeW = g.paneWidth(Page::PAGE_SHAPE);  // 9 items
        const int noseW = g.paneWidth(Page::PAGE_NOSE);    // 14 items
        record("paneWidth: 500 without gutter, 460 with (Main/Shape/Nose)",
               mainW == 500 && shapeW == 460 && noseW == 460,
               "main=" + std::to_string(mainW) + " shape=" + std::to_string(shapeW) +
                   " nose=" + std::to_string(noseW));

        // §9.4: listindex -> id, in build order.
        record("elementIdAt: Main row 0/5",
               g.elementIdAt(Page::PAGE_MAIN, 0) == 201 &&
                   g.elementIdAt(Page::PAGE_MAIN, 5) == 207 &&
                   g.elementIdAt(Page::PAGE_MAIN, 6) == -1);

        // §9.1 row 0 -> first item id.
        g.setCurrentPage(Page::PAGE_MAIN);
        record("hitTest: row 0 -> first item id", g.hitTest(10, 0) == 201,
               "got " + std::to_string(g.hitTest(10, 0)));

        // row == count -> -1 (6 items * 93).
        record("hitTest: row == count -> -1", g.hitTest(10, 6 * 93) == -1);

        // §9.4 scroll rows 2: the same y lands two rows lower. Main has only 6
        // items (max scroll 0), so use Shape (9 items, max scroll 3).
        g.setCurrentPage(Page::PAGE_SHAPE);
        g.setScrollRows(2);
        record("hitTest: scroll_rows 2 -> row 2", g.hitTest(10, 0) == 232,
               "got " + std::to_string(g.hitTest(10, 0)));
        // Above the scrolled viewport -> -1.
        record("hitTest: y above scrolled viewport -> -1", g.hitTest(10, -200) == -1);
        g.setScrollRows(0);
        g.setCurrentPage(Page::PAGE_MAIN);

        // §9.2 right gutter (scroll bar side) -> -1; the same x is live on a
        // 6-item page (no gutter) so the difference is the gutter itself.
        const bool gutterMain = (g.hitTest(499, 0) == 201);
        g.setCurrentPage(Page::PAGE_SHAPE);
        const bool gutterShape = (g.hitTest(470, 0) == -1) && (g.hitTest(455, 0) == 230);
        record("hitTest: x >= pane_w -> -1 (gutter only with >6 items)",
               gutterMain && gutterShape);

        // §9.3 Done (id 90) rect, checked before the pane.
        g.setCurrentPage(Page::PAGE_MAIN);
        record("hitTest: Done rect -> 90",
               g.hitTest(RaceSexPanel::DONE_X, RaceSexPanel::DONE_Y) == 90 &&
                   g.hitTest(RaceSexPanel::DONE_X + RaceSexPanel::DONE_WIDTH - 1,
                             RaceSexPanel::DONE_Y + RaceSexPanel::DONE_HEIGHT - 1) == 90);
        record("hitTest: outside Done rect -> not 90",
               g.hitTest(RaceSexPanel::DONE_X - 1, RaceSexPanel::DONE_Y) != 90 &&
                   g.hitTest(RaceSexPanel::DONE_X,
                             RaceSexPanel::DONE_Y + RaceSexPanel::DONE_HEIGHT) != 90);

        // Hidden panel ignores everything.
        g.setVisible(false);
        record("hitTest: hidden panel -> -1", g.hitTest(10, 0) == -1 &&
                                                  g.hitTest(RaceSexPanel::DONE_X,
                                                            RaceSexPanel::DONE_Y) == -1);
        g.setVisible(true);

        // Canvas -> device conversion: 4:3 1280x960 is scale 1, no offset.
        RaceSexPanel s;
        s.setScreenSize(1280, 960);
        s.init();
        s.setVisible(true);
        s.setCurrentPage(Page::PAGE_MAIN);
        record("hitTestScreen: 1280x960 scale 1, origin (100,195)",
               s.hitTestScreen(110.0f, 195.0f) == 201 &&
                   s.hitTestScreen(100.0f, 195.0f) == 201 &&
                   s.hitTestScreen(99.0f, 195.0f) == -1);
        // 1920x1080: scale 1.125. #237 (v675): the canvas origin x is 0 (the original
        // left-anchors an absolute x at ui*s), so there is no horizontal centering;
        // the panel origin is (112.5, 219.375).
        s.setScreenSize(1920, 1080);
        record("hitTestScreen: 1920x1080 no x offset, origin (112.5,219.375)",
               std::fabs(s.layoutScale() - 1.125f) < 1e-6f &&
                   std::fabs(s.panelOriginX() - 112.5f) < 1e-3f &&
                   std::fabs(s.panelOriginY() - 219.375f) < 1e-3f &&
                   s.hitTestScreen(123.75f, 219.375f) == 201);

        // #237 (v675): canvasOriginX is 0 at every surface — the original
        // left-anchors an absolute x at ui*s. 4:3 1280x960 had dx=0 before the
        // change too (the no-regression case); 16:9 1920x1080 lost the port's
        // 240px centering.
        {
            RaceSexPanel c;
            c.setScreenSize(1280, 960);
            const bool x43 = std::fabs(c.canvasOriginX() - 0.0f) < 1e-6f;
            c.setScreenSize(1920, 1080);
            const bool x169 = std::fabs(c.canvasOriginX() - 0.0f) < 1e-6f;
            record("canvasOriginX: 0 at 4:3 (1280x960) and 16:9 (1920x1080) (#237)",
                   x43 && x169,
                   "4:3=" + std::to_string(x43) + " 16:9=" + std::to_string(x169));
        }
    }

    // --- layout / draw rects + row culling (spec §9.5; pure logic) ---
    {
        const auto close = [](float a, float b) { return std::fabs(a - b) < 1e-3f; };

        RaceSexPanel p;
        p.setScreenSize(1280, 960);  // scale 1, origin (100,195)
        p.init();
        p.setVisible(true);
        p.setCurrentPage(Page::PAGE_MAIN);

        // Canvas rect (spec §9.1): y = row*93 - scroll*93. Shape (9 items) can
        // scroll; Main (6 items) is clamped to 0.
        const auto c0 = p.itemRectCanvas(Page::PAGE_MAIN, 0);
        const auto c5 = p.itemRectCanvas(Page::PAGE_MAIN, 5);
        record("itemRectCanvas: item 0 y=0, item 5 y=465",
               close(c0.y, 0.0f) && close(c5.y, 465.0f),
               "y0=" + std::to_string(c0.y) + " y5=" + std::to_string(c5.y));
        p.setCurrentPage(Page::PAGE_SHAPE);
        p.setScrollRows(2);
        const auto cs = p.itemRectCanvas(Page::PAGE_SHAPE, 0);
        record("itemRectCanvas: scroll=2 -> item 0 y=-186", close(cs.y, -186.0f),
               "y=" + std::to_string(cs.y));
        p.setScrollRows(0);
        p.setCurrentPage(Page::PAGE_MAIN);

        // Device rect: canvas -> layoutScale + panelOrigin. 1280x960 is 1:1.
        const auto d0 = p.itemRectDevice(Page::PAGE_MAIN, 0);
        const auto d5 = p.itemRectDevice(Page::PAGE_MAIN, 5);
        record("itemRectDevice: 1280x960 item 0 (100,195,500,93), item 5 y=660",
               close(d0.x, 100.0f) && close(d0.y, 195.0f) && close(d0.w, 500.0f) &&
                   close(d0.h, 93.0f) && close(d5.y, 660.0f),
               "d0=(" + std::to_string(d0.x) + "," + std::to_string(d0.y) + "," +
                   std::to_string(d0.w) + "," + std::to_string(d0.h) + ") d5y=" +
                   std::to_string(d5.y));
        p.setCurrentPage(Page::PAGE_SHAPE);
        p.setScrollRows(2);
        const auto ds = p.itemRectDevice(Page::PAGE_SHAPE, 0);
        record("itemRectDevice: scroll=2 -> device y=9", close(ds.y, 9.0f),
               "y=" + std::to_string(ds.y));
        p.setScrollRows(0);
        p.setCurrentPage(Page::PAGE_MAIN);

        // 1920x1080: everything scales by 1.125 and starts at the panel origin
        // (112.5, 219.375) — #237 removed the horizontal centering.
        p.setScreenSize(1920, 1080);
        const auto h0 = p.itemRectDevice(Page::PAGE_MAIN, 0);
        record("itemRectDevice: 1920x1080 item 0 (112.5,219.375,562.5,104.625)",
               close(h0.x, 112.5f) && close(h0.y, 219.375f) && close(h0.w, 562.5f) &&
                   close(h0.h, 104.625f),
               "(" + std::to_string(h0.x) + "," + std::to_string(h0.y) + "," +
                   std::to_string(h0.w) + "," + std::to_string(h0.h) + ")");
        p.setScreenSize(1280, 960);

        // Pane width reaches the item width (500 without gutter / 460 with).
        record("item width reflects paneWidth (500 Main / 460 Shape)",
               close(p.itemRectCanvas(Page::PAGE_MAIN, 0).w, 500.0f) &&
                   close(p.itemRectCanvas(Page::PAGE_SHAPE, 0).w, 460.0f));

        // §9.5 culling: visibleRows = race_scroll_bar.user8 = 6 = 558/93.
        record("visibleRows = 6 (558/93 == race_scroll_bar.user8)",
               p.visibleRows() == 6, std::to_string(p.visibleRows()));
        p.setCurrentPage(Page::PAGE_SHAPE);  // 9 items
        record("culling: scroll=0 keeps rows 0..5, hides row 6",
               p.isElementVisible(Page::PAGE_SHAPE, 0) &&
                   p.isElementVisible(Page::PAGE_SHAPE, 5) &&
                   !p.isElementVisible(Page::PAGE_SHAPE, 6) &&
                   !p.isElementVisible(Page::PAGE_SHAPE, 8));
        p.setScrollRows(2);
        record("culling: scroll=2 hides rows 0/1, keeps 2..7, hides 8",
               !p.isElementVisible(Page::PAGE_SHAPE, 0) &&
                   !p.isElementVisible(Page::PAGE_SHAPE, 1) &&
                   p.isElementVisible(Page::PAGE_SHAPE, 2) &&
                   p.isElementVisible(Page::PAGE_SHAPE, 7) &&
                   !p.isElementVisible(Page::PAGE_SHAPE, 8));
        p.setScrollRows(0);

        // Non-current pages are never draw targets.
        record("culling: non-current page is hidden",
               !p.isElementVisible(Page::PAGE_MAIN, 0) &&
                   !p.isElementVisible(Page::PAGE_NOSE, 0) &&
                   p.isElementVisible(Page::PAGE_SHAPE, 0));

        // rowOfElement == build order within the page.
        record("rowOfElement: Main Race=0, Complexion=5",
               p.rowOfElement(201) == 0 && p.rowOfElement(207) == 5 &&
                   p.rowOfElement(99999) == -1);

        // Done / scroll bar rects are the same transform hitTestScreen() uses.
        p.setCurrentPage(Page::PAGE_MAIN);
        const auto done = p.doneRectDevice();
        const int doneHit = p.hitTestScreen(done.x + done.w * 0.5f, done.y + done.h * 0.5f);
        record("doneRectDevice center -> hitTestScreen == 90", doneHit == 90,
               "hit=" + std::to_string(doneHit));
        p.setCurrentPage(Page::PAGE_SHAPE);  // 9 items -> 460 pane, scroll gutter
        const auto bar = p.scrollBarRectDevice();
        const int barHit = p.hitTestScreen(bar.x + bar.w * 0.5f, bar.y + bar.h * 0.5f);
        record("scrollBarRectDevice center -> hitTestScreen == -1 (gutter)", barHit == -1,
               "hit=" + std::to_string(barHit));
    }

    // --- scroll input (spec §9.7; pure logic) ---
    {
        const auto close = [](float a, float b) { return std::fabs(a - b) < 1e-3f; };
        (void)close;

        RaceSexPanel p;
        p.setScreenSize(1280, 960);  // scale 1
        p.init();
        p.setVisible(true);

        // clamp: [0, count - visibleRows].
        p.setCurrentPage(Page::PAGE_MAIN);  // 6 items -> max 0
        p.setScrollRows(-1);
        const bool mainLo = (p.scrollRows() == 0);
        p.setScrollRows(999);
        record("setScrollRows: count<=6 stays 0", mainLo && p.scrollRows() == 0,
               "v=" + std::to_string(p.scrollRows()));

        p.setCurrentPage(Page::PAGE_SHAPE);  // 9 items -> max 3
        p.setScrollRows(999);
        const bool shapeHi = (p.scrollRows() == 3);
        p.setScrollRows(-1);
        const bool shapeLo = (p.scrollRows() == 0);
        record("setScrollRows: Shape clamps to [0,3]", shapeHi && shapeLo,
               "hi=" + std::to_string(shapeHi) + " lo=" + std::to_string(shapeLo));

        // The layout hook fires only on an actual change.
        int layouts = 0;
        p.setOnLayoutChanged([&layouts]() { ++layouts; });
        p.setScrollRows(0);  // no change
        const bool noChange = (layouts == 0);
        p.setScrollRows(1);  // change
        const bool oneChange = (layouts == 1);
        p.setScrollRows(1);  // no change
        record("setScrollRows: re-layout only on change",
               noChange && oneChange && layouts == 1, "layouts=" + std::to_string(layouts));

        // Bar hit-testing.
        p.setCurrentPage(Page::PAGE_SHAPE);
        p.setScrollRows(0);
        const auto bar = p.scrollBarRectDevice();
        const float bx = bar.x + bar.w * 0.5f;
        const float by = bar.y + 10.0f;
        record("isScrollBarHit: bar centre captured", p.isScrollBarHit(bx, by));
        record("isScrollBarHit: a pane row is not the bar",
               !p.isScrollBarHit(100.0f, 300.0f));
        p.setCurrentPage(Page::PAGE_MAIN);
        const bool noBar6 = !p.isScrollBarHit(bx, by);
        p.setCurrentPage(Page::PAGE_SHAPE);
        record("isScrollBarHit: 6-item page has no bar", noBar6);

        // +93px drag = +1 row (scale 1), and back.
        p.setScrollRows(0);
        const bool captured = p.beginScrollDrag(bx, by);
        p.updateScrollDrag(by + 93.0f);
        const bool dragDown = (p.scrollRows() == 1);
        p.updateScrollDrag(by);
        const bool dragBack = (p.scrollRows() == 0);
        p.endScrollDrag();
        record("drag: +93px -> +1 row, back -> 0", captured && dragDown && dragBack,
               "down=" + std::to_string(dragDown) + " back=" + std::to_string(dragBack));

        // -93px -> -1 row (from scroll 2).
        p.setScrollRows(2);
        p.beginScrollDrag(bx, by);
        p.updateScrollDrag(by - 93.0f);
        const bool dragUp = (p.scrollRows() == 1);
        p.endScrollDrag();
        record("drag: -93px -> -1 row", dragUp, "v=" + std::to_string(p.scrollRows()));

        // A drag that does not start on the bar is not captured.
        record("beginScrollDrag: off-bar -> false",
               !p.beginScrollDrag(100.0f, 300.0f) && !p.isScrollDragging());

        // scale 1.125: the row pitch scales with layoutScale.
        p.setScreenSize(1920, 1080);
        p.setCurrentPage(Page::PAGE_SHAPE);
        p.setScrollRows(0);
        const auto bar2 = p.scrollBarRectDevice();
        const float bx2 = bar2.x + bar2.w * 0.5f;
        const float by2 = bar2.y + 10.0f;
        p.beginScrollDrag(bx2, by2);
        p.updateScrollDrag(by2 + 104.625f);  // exactly one row at 1.125
        const bool dragHi = (p.scrollRows() == 1);
        p.updateScrollDrag(by2 + 93.0f);     // 93px < one row -> still rounds to 1
        const bool drag93 = (p.scrollRows() == 1);
        p.endScrollDrag();
        record("drag: 1.125 scale (104.625px / 93px) -> +1", dragHi && drag93,
               "hi=" + std::to_string(dragHi) + " 93=" + std::to_string(drag93));
        p.setScreenSize(1280, 960);

        // Rounding rule (spec §9.7): half a row rounds away from zero.
        p.setCurrentPage(Page::PAGE_SHAPE);
        const auto bar3 = p.scrollBarRectDevice();
        const float bx3 = bar3.x + bar3.w * 0.5f;
        const float by3 = bar3.y + 10.0f;
        p.setScrollRows(1);
        p.beginScrollDrag(bx3, by3);
        p.updateScrollDrag(by3 + 46.5f);  // exactly half a row -> +1
        const bool halfUp = (p.scrollRows() == 2);
        p.endScrollDrag();
        p.setScrollRows(1);
        p.beginScrollDrag(bx3, by3);
        p.updateScrollDrag(by3 - 46.5f);  // half a row up -> -1
        const bool halfDown = (p.scrollRows() == 0);
        p.endScrollDrag();
        record("drag: half a row rounds away from zero (+1/-1)", halfUp && halfDown,
               "up=" + std::to_string(halfUp) + " down=" + std::to_string(halfDown));

        // The drag updates the culling.
        p.setCurrentPage(Page::PAGE_SHAPE);
        p.setScrollRows(0);
        const bool row0Before = p.isElementVisible(Page::PAGE_SHAPE, 0);
        p.setScrollRows(2);
        const bool rowsAfter = !p.isElementVisible(Page::PAGE_SHAPE, 0) &&
                               p.isElementVisible(Page::PAGE_SHAPE, 2);
        record("drag re-culls rows", row0Before && rowsAfter);

        // A page switch resets the scroll (user7 is shared).
        p.setScrollRows(2);
        p.handleClick(90);  // Shape Done -> Face
        record("page switch resets scroll to 0",
               p.currentPage() == Page::PAGE_FACE && p.scrollRows() == 0,
               "page=" + std::to_string(p.currentPage()) +
                   " scroll=" + std::to_string(p.scrollRows()));

        // A tap on the bar is captured, so Done(90) must not fire (the renderer's
        // fall-through only runs when beginScrollDrag returns false).
        RaceSexPanel q;
        q.setScreenSize(1280, 960);
        q.init();
        q.setVisible(true);
        int done = 0;
        q.setOnDone([&done]() { ++done; });
        q.setCurrentPage(Page::PAGE_SHAPE);
        const auto qbar = q.scrollBarRectDevice();
        const float qbx = qbar.x + qbar.w * 0.5f;
        const float qby = qbar.y + qbar.h * 0.5f;
        const bool qCaptured = q.beginScrollDrag(qbx, qby);
        if (!qCaptured) {
            const int id = q.hitTestScreen(qbx, qby);
            if (id >= 0) q.handleClick(id);
        }
        q.endScrollDrag();
        record("bar tap: captured, Done(90) not fired",
               qCaptured && done == 0 && q.currentPage() == Page::PAGE_SHAPE,
               "captured=" + std::to_string(qCaptured) + " done=" + std::to_string(done));
    }

    // --- name label + visibleRows source (spec §10.1 / §9.5b) ---
    {
        const auto close = [](float a, float b) { return std::fabs(a - b) < 1e-3f; };

        RaceSexPanel p;
        p.setScreenSize(1280, 960);  // scale 1, origin (100,195)
        p.init();
        p.setVisible(true);

        // §10.1: the name shown on race_name comes from the player.
        p.setPlayerName("Bendu Olo");
        record("setPlayerName stores the name", p.playerName() == "Bendu Olo");

        // race_name is centre-justified: pane-local centre (250,-65), so the
        // rect is 250 ± 425/2 = [37.5, 462.5]. At 1:1 (origin 100,195) the
        // device rect is (137.5, 130, 425, 30).
        const auto nr = p.nameRectDevice();
        record("nameRectDevice: 1280x960 (137.5,130,425,30)",
               close(nr.x, 137.5f) && close(nr.y, 130.0f) && close(nr.w, 425.0f) &&
                   close(nr.h, 30.0f),
               "(" + std::to_string(nr.x) + "," + std::to_string(nr.y) + "," +
                   std::to_string(nr.w) + "," + std::to_string(nr.h) + ")");

        // hitTest() and nameRectDevice() share one rect (nameRectCanvas), so a tap
        // at the rect's centre arms the name and one just outside does not.
        const auto hr = p.nameRectCanvas();
        const int hcx = static_cast<int>(hr.x + hr.w * 0.5f);
        const int hcy = static_cast<int>(hr.y + hr.h * 0.5f);
        record("hitTest: race_name centre -> id 10",
               p.hitTest(hcx, hcy) == RaceSexPanel::NAME_INPUT_ID,
               "(" + std::to_string(hcx) + "," + std::to_string(hcy) + ")");
        record("hitTest: just left of the race_name rect -> not the name",
               p.hitTest(static_cast<int>(hr.x) - 1, hcy) != RaceSexPanel::NAME_INPUT_ID);

        // #229: race_background (generic_background.xml) is authored on the canvas:
        // x 70, y (960-740)/2 = 110, w 560, h 740 (user0/user1 = width/height). At
        // 1280x960 the canvas is 1:1 so the device rect equals the canvas rect; the
        // panel's own rect is the full screen (a container) and is NOT used here.
        const auto br = p.backgroundRectDevice();
        record("backgroundRectDevice: 1280x960 (70,110,560,740)",
               close(br.x, 70.0f) && close(br.y, 110.0f) && close(br.w, 560.0f) &&
                   close(br.h, 740.0f),
               "(" + std::to_string(br.x) + "," + std::to_string(br.y) + "," +
                   std::to_string(br.w) + "," + std::to_string(br.h) + ")");
        {
            // 1920x1080 -> scale 1.125, canvas origin (0,0): #237 dropped the port's
            // horizontal centering (v675: the original left-anchors an absolute x).
            RaceSexPanel q;
            q.setScreenSize(1920, 1080);
            const auto qb = q.backgroundRectDevice();
            record("backgroundRectDevice: 1920x1080 (78.75,123.75,630,832.5)",
                   close(qb.x, 78.75f) && close(qb.y, 123.75f) && close(qb.w, 630.0f) &&
                       close(qb.h, 832.5f),
                   "(" + std::to_string(qb.x) + "," + std::to_string(qb.y) + "," +
                       std::to_string(qb.w) + "," + std::to_string(qb.h) + ")");
        }
        {
            // #237: the emulator surface (Pixel_API34, 1920x1200) -> scale 1.25,
            // canvas origin (0,0): race_background x = 70*1.25 = 87.5, y = 110*1.25
            // = 137.5 — the values confirmed on device.
            RaceSexPanel r;
            r.setScreenSize(1920, 1200);
            const auto rb = r.backgroundRectDevice();
            record("backgroundRectDevice: 1920x1200 (87.5,137.5,700,925)",
                   close(rb.x, 87.5f) && close(rb.y, 137.5f) && close(rb.w, 700.0f) &&
                       close(rb.h, 925.0f),
                   "(" + std::to_string(rb.x) + "," + std::to_string(rb.y) + "," +
                       std::to_string(rb.w) + "," + std::to_string(rb.h) + ")");
        }

        // #229 fallback guard: the background draws only when EVERY slice id is
        // non-zero. An all-zero set (the default, and the host build) means "no
        // texture" and the panel keeps its solid fill - the on-device fallback.
        {
            RaceSexPanel bg;
            record("hasBackgroundSlices: default is false", !bg.hasBackgroundSlices());
            bg.setBackgroundSlices({1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u, 9u});
            record("hasBackgroundSlices: all non-zero -> true", bg.hasBackgroundSlices());
            bg.setBackgroundSlices({1u, 2u, 3u, 4u, 5u, 6u, 7u, 8u, 0u});
            record("hasBackgroundSlices: one zero -> false (fallback)",
                   !bg.hasBackgroundSlices());
        }

        // §9.5b: visibleRows defaults to race_scroll_bar.user8 = 6 and can be set.
        record("visibleRows defaults to 6 (user8)", p.visibleRows() == 6,
               std::to_string(p.visibleRows()));
        p.setCurrentPage(Page::PAGE_NOSE);  // 14 items
        p.setVisibleRows(4);
        record("setVisibleRows drives the culling",
               p.visibleRows() == 4 && p.isElementVisible(Page::PAGE_NOSE, 3) &&
                   !p.isElementVisible(Page::PAGE_NOSE, 4));
    }

    // --- #181: race_name (id 10) text-input arming (spec §10.1) ---
    {
        // A tap on race_name (id 10) arms the text edit and clears it (the
        // original's 0x5C2730 clears the editor); any other click disarms it.
        // The renderer routes the index cyclers to
        // stepToggleFromTap/cycleRaceFromTap (not handleClick), so those must
        // disarm too, or a tap on a toggle would leave the IME up.
        RaceSexPanel p;
        p.setScreenSize(1280, 960);
        p.init();
        record("name input: a hidden panel is not active", !p.isNameInputActive());

        p.setVisible(true);
        p.setCurrentPage(Page::PAGE_MAIN);
        p.setPlayerName("Adventurer");
        const bool armed = p.handleClick(RaceSexPanel::NAME_INPUT_ID);
        record("handleClick(10): consumes, arms, and clears the name (0x5C2730)",
               armed && p.isNameInputActive() && p.playerName().empty(),
               "name=" + p.playerName());

        // A re-tap while armed deactivates without clearing: 0x5CC25D falls
        // through to 0x5CC277, so 0x5C2730 never runs — nothing is cleared and
        // the saved name is not restored either.
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);
        record("handleClick(10) while armed and empty: inactive, still empty",
               !p.isNameInputActive() && p.playerName().empty(),
               "active=" + std::to_string(p.isNameInputActive()) +
                   " name=" + p.playerName());

        // Re-arm for the typed-name case below.
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);
        record("handleClick(10) re-arm after an empty re-tap: arms and clears",
               p.isNameInputActive() && p.playerName().empty(),
               "name=" + p.playerName());

        // A second tap while the field is already armed disarms it without
        // clearing (the original deactivates instead of re-running 0x5C2730).
        p.setPlayerName("Martin");
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);
        record("handleClick(10) while armed: disarms, keeps the typed name",
               !p.isNameInputActive() && p.playerName() == "Martin",
               "active=" + std::to_string(p.isNameInputActive()) + " name=" + p.playerName());

        // A third tap re-arms and clears.
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);
        record("handleClick(10) after disarming: re-arms and clears",
               p.isNameInputActive() && p.playerName().empty(),
               "name=" + p.playerName());

        // Any other element's click disarms it first (here: Main Age, a family
        // row with target -1, so the page stays).
        p.handleClick(205);
        record("handleClick(other): disarms the name field", !p.isNameInputActive());

        // The index cyclers bypass handleClick in the renderer, so they disarm on
        // their own (otherwise the renderer's toggle path would never clear it).
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);
        p.stepToggleFromTap(RaceSexPanel::EYES_TOGGLE_ID, 0.0f, 100.0f);
        record("stepToggleFromTap: disarms the name field", !p.isNameInputActive());

        p.handleClick(RaceSexPanel::NAME_INPUT_ID);
        p.cycleRaceFromTap(0.0f, 100.0f);
        record("cycleRaceFromTap: disarms the name field", !p.isNameInputActive());

        // setPlayerName is the IME sink: the live write lands in playerName().
        p.setPlayerName("Martin");
        record("setPlayerName updates playerName()", p.playerName() == "Martin");

        // A hidden panel must not hold the keyboard even if armed.
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);
        p.setVisible(false);
        record("hidden panel: isNameInputActive() false even when armed",
               !p.isNameInputActive());
    }

    // --- #255 D6 (v769/v990): armed name edit writes before id dispatch ---
    {
        RaceSexPanel p;
        p.init();
        p.setScreenSize(1280, 960);
        p.setVisible(true);
        std::vector<std::string> writes;
        p.setOnNameWrite([&writes](const std::string& name) {
            writes.push_back(name);
        });
        p.handleClick(RaceSexPanel::GENDER_TOGGLE_ID);  // inactive: no write
        const size_t inactiveWrites = writes.size();
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);  // arm + clear
        p.setPlayerName("Bendu Olo");
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);  // armed re-tap: disarm + write
        record("name write: armed click writes before dispatch, inactive does not",
               inactiveWrites == 0 && writes.size() == 1 &&
                   writes[0] == "Bendu Olo" && !p.isNameInputActive(),
               "inactive=" + std::to_string(inactiveWrites) +
                   " writes=" + std::to_string(writes.size()) +
                   (writes.empty() ? "" : " last=" + writes[0]));
        // The index cyclers bypass handleClick, but they are still clicks at
        // the FUN_005CC200 head: disarm + write must happen there too.
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);
        p.setPlayerName("Race Olo");
        p.cycleRaceFromTap(0.0f, 100.0f);
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);
        p.setPlayerName("Eyes Olo");
        p.stepToggleFromTap(RaceSexPanel::EYES_TOGGLE_ID, 0.0f, 100.0f);
        record("name write: cycler paths disarming race_name also write",
               writes.size() == 3 && writes[1] == "Race Olo" &&
                   writes[2] == "Eyes Olo" && !p.isNameInputActive(),
               "writes=" + std::to_string(writes.size()) +
                   (writes.size() > 2 ? " last=" + writes[2] : ""));
    }

    // --- #181: the name width clamp (spec §10.1) ---
    {
        // The original drops a keystroke whose rendered text would exceed
        // race_name's wrapwidth (425) - 5 = 420 px (FUN_0057de00 measures the
        // width; FUN_00583dd0 sets the limit). The renderer measures with the
        // label's font and hands the width in, so the host feeds widths directly.
        RaceSexPanel p;
        p.setScreenSize(1280, 960);
        p.init();
        p.setVisible(true);
        p.setCurrentPage(Page::PAGE_MAIN);
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);  // arm (clears the field)

        const std::string atLimit(419, 'a');
        record("width clamp: 419 is accepted",
               p.trySetPlayerName(atLimit, 419.0f) && p.playerName() == atLimit,
               "len=" + std::to_string(atLimit.size()));

        const std::string atLimit420(420, 'b');
        record("width clamp: exactly 420 is accepted (the limit is inclusive)",
               p.trySetPlayerName(atLimit420, 420.0f) && p.playerName() == atLimit420,
               "len=" + std::to_string(atLimit420.size()));

        const std::string overLimit(421, 'c');
        const std::string kept = p.playerName();
        record("width clamp: 421 is rejected, previous kept",
               !p.trySetPlayerName(overLimit, 421.0f) && p.playerName() == kept,
               "len=" + std::to_string(overLimit.size()));

        // A rejected keystroke must not close the field: the user keeps typing.
        record("width clamp: a rejected name keeps the field armed",
               p.isNameInputActive(),
               "active=" + std::to_string(p.isNameInputActive()));

        // 0 means the font metrics are not loaded yet: accept, never reject.
        RaceSexPanel q;
        q.setScreenSize(1280, 960);
        q.init();
        q.setVisible(true);
        const std::string longName(500, 'a');
        record("width clamp: width 0 (font not loaded) accepts a non-empty name",
               q.trySetPlayerName(longName, 0.0f) && q.playerName() == longName);
    }

    // --- #181: the race_name caret is display-only (spec §10.1) ---
    {
        record("caret: a disarmed field paints the name alone",
               RaceSexPanel::nameDisplayText("Martin", false) == "Martin");
        record("caret: an armed field appends one caret at the end",
               RaceSexPanel::nameDisplayText("Martin", true) == "Martin_");
        record("caret: an armed empty field paints only the caret",
               RaceSexPanel::nameDisplayText("", true) == "_");

        // The clamp measures `name`, not the painted string, so a name at the
        // limit still fits while its label carries one character more.
        RaceSexPanel p;
        p.setScreenSize(1280, 960);
        p.init();
        p.setVisible(true);
        const std::string atLimit(419, 'a');
        const std::string painted =
            RaceSexPanel::nameDisplayText(atLimit, true);
        record("caret: the caret is not part of the measured string",
               p.trySetPlayerName(atLimit, 419.0f) && painted.size() == atLimit.size() + 1,
               "painted=" + std::to_string(painted.size()));
    }

    // --- #217 A: a <text> row is non-interactive (the original has no click handler) ---
    {
        RaceSexPanel t;
        t.setScreenSize(1280, 960);
        t.init();
        t.setVisible(true);
        t.setCurrentPage(Page::PAGE_RACE);
        // Race page rows: 0 Gender (toggle), 1 Race (toggle), 2 Race Description (text).
        record("hitTest: a Text row returns -1 (non-interactive)",
               t.hitTest(10, 2 * 93) == -1,
               "got " + std::to_string(t.hitTest(10, 2 * 93)));
        record("hitTest: the Toggle rows on the same page still hit",
               t.hitTest(10, 0) == 210 && t.hitTest(10, 93) == 211,
               "got " + std::to_string(t.hitTest(10, 0)) + "," +
                   std::to_string(t.hitTest(10, 93)));
    }

    // --- #225: toggle index-cycler arrow geometry (default vs XML override) ---
    {
        // Default (no override) must keep the historical formula for every other screen:
        // 0.8*row high, vertically centred, 0.6*height wide. Row height 93 -> h=74.4,
        // y=(93-74.4)/2=9.3, w=74.4*0.6=44.64.
        auto def = std::make_shared<UIToggle>("toggleDefault");
        def->setSize(500.0f, 93.0f);
        const auto gd = def->arrowGeometry();
        record("toggle arrows: default stays 0.8*row / centred / 0.6*h",
               !def->hasArrowGeometry() && std::fabs(gd.height - 74.4f) < 0.01f &&
                   std::fabs(gd.y - 9.3f) < 0.01f && std::fabs(gd.leftW - 44.64f) < 0.01f &&
                   std::fabs(gd.rightW - 44.64f) < 0.01f,
               "h=" + std::to_string(gd.height) + " y=" + std::to_string(gd.y) +
                   " wL=" + std::to_string(gd.leftW));

        // Override (the chargen instantiator passes the XML values, scaled): exactly what
        // was set, so the left arrow sits at y=35/h=36 and no longer covers the label.
        auto ov = std::make_shared<UIToggle>("toggleOverride");
        ov->setSize(578.0f, 107.5f);
        ov->setArrowGeometry(143.4f, 139.9f, 41.6f, 40.5f);
        const auto go = ov->arrowGeometry();
        record("toggle arrows: setArrowGeometry overrides exactly",
               ov->hasArrowGeometry() && std::fabs(go.leftW - 143.4f) < 0.01f &&
                   std::fabs(go.rightW - 139.9f) < 0.01f &&
                   std::fabs(go.height - 41.6f) < 0.01f && std::fabs(go.y - 40.5f) < 0.01f,
               "h=" + std::to_string(go.height) + " y=" + std::to_string(go.y) +
                   " wL=" + std::to_string(go.leftW) + " wR=" + std::to_string(go.rightW));
    }

    // #235: the arrows use textures only when BOTH ids are non-zero; otherwise
    // renderIndex() keeps the coloured-quad fallback (the on-device negative
    // control hides the PNGs and expects the quads back).
    {
        UIToggle t;
        record("arrow textures: default false", !t.hasArrowTextures());
        t.setArrowTextures(1u, 2u);
        record("arrow textures: both set -> true", t.hasArrowTextures());
        t.setArrowTextures(1u, 0u);
        record("arrow textures: one zero -> false (quad fallback)", !t.hasArrowTextures());
    }

    // #8 stage 4: the canon row marker (dialog_selection_full / _cut) is gated
    // on mouseover (v676 section 4); touch has no hover, so the port draws it
    // only while the row is pressed: alpha 255 when held and 0 otherwise.
    {
        UIToggle t;
        const int idle = t.markerAlpha();
        t.setPressed(true);
        const int pressed = t.markerAlpha();
        t.setPressed(false);
        const int released = t.markerAlpha();
        record("toggle marker: pressed alpha 255, non-pressed 0",
               idle == 0 && pressed == 255 && released == 0,
               "idle=" + std::to_string(idle) + " pressed=" + std::to_string(pressed) +
                   " released=" + std::to_string(released));
    }

    // #8 stage 4: the renderer clears the pressed toggle on TOUCH_UP / CANCEL
    // (and on panel hide); the panel-side clear must reset the stored id so no
    // marker survives a cancelled gesture.
    {
        RaceSexPanel panel;
        panel.init();
        panel.setPressedToggle(RaceSexPanel::STYLE_TOGGLE_ID);
        const int held = panel.pressedToggleId();
        panel.clearPressedToggle();
        const int cleared = panel.pressedToggleId();
        record("pressed toggle: CANCEL clear resets to -1",
               held == RaceSexPanel::STYLE_TOGGLE_ID && cleared == -1,
               "held=" + std::to_string(held) + " cleared=" + std::to_string(cleared));
    }

    // #229: toggle rows change their value on the UP edge only when the release
    // is a real UP on the same row pressed on DOWN; drag-away / different row /
    // CANCEL never commit.
    {
        const int style = RaceSexPanel::STYLE_TOGGLE_ID;
        const bool sameRowUp =
            RaceSexPanel::toggleTapCommits(style, style, true);
        const bool otherRowUp =
            RaceSexPanel::toggleTapCommits(style, RaceSexPanel::EYES_TOGGLE_ID,
                                           true);
        const bool cancelSameRow =
            RaceSexPanel::toggleTapCommits(style, style, false);
        const bool noPending =
            RaceSexPanel::toggleTapCommits(-1, -1, true);
        record("#229 toggle tap commits only on UP released on the pressed row",
               sameRowUp && !otherRowUp && !cancelSameRow && !noPending,
               std::string("same=") + (sameRowUp ? "true" : "false") +
                   " other=" + (otherRowUp ? "true" : "false") +
                   " cancel=" + (cancelSameRow ? "true" : "false") +
                   " none=" + (noPending ? "true" : "false"));
    }

    // #275: chargen re-open must reset per-open UI state. setChargenUi(Panel)
    // now calls init() on every open; init() resets the page, scroll offset,
    // name edit and held toggle instead of carrying them into the next run.
    {
        RaceSexPanel p;
        p.init();
        p.setVisibleRows(2);
        p.setCurrentPage(RaceSexPanel::PAGE_MAIN);
        p.setScrollRows(3);
        p.setCurrentPage(RaceSexPanel::PAGE_NOSE);  // non-Main: page reset is observable
        p.handleClick(RaceSexPanel::NAME_INPUT_ID);  // arm the name edit
        p.setPressedToggle(RaceSexPanel::STYLE_TOGGLE_ID);
        const int page_before = p.currentPage();
        const int scroll_before = p.scrollRows();
        const bool name_before = p.isNameInputActive();
        const int toggle_before = p.pressedToggleId();
        p.init();
        record("#275 reopen: init() resets page/scroll/name/pressed toggle",
               page_before == RaceSexPanel::PAGE_NOSE && scroll_before == 3 &&
                   name_before && toggle_before == RaceSexPanel::STYLE_TOGGLE_ID &&
                   p.currentPage() == RaceSexPanel::PAGE_MAIN && p.scrollRows() == 0 &&
                   !p.isNameInputActive() && p.pressedToggleId() == -1,
               "before page=" + std::to_string(page_before) + " scroll=" +
                   std::to_string(scroll_before) + " name=" +
                   std::to_string(name_before) + " toggle=" +
                   std::to_string(toggle_before) + " | after page=" +
                   std::to_string(p.currentPage()) + " scroll=" +
                   std::to_string(p.scrollRows()) + " name=" +
                   std::to_string(p.isNameInputActive()) + " toggle=" +
                   std::to_string(p.pressedToggleId()));
    }

    // --- #222: a child added after the parent's setScreenSize() inherits the size ---
    // UIDrawHelper::drawColoredQuad builds its ortho projection from the size it is handed,
    // so a child that kept UIComponent's 1920x1080 default would draw every quad at the
    // wrong scale (#217). addChild must copy the parent's current size down.
    {
        // The parent must be owned by a shared_ptr: addChild calls shared_from_this().
        auto parent = std::make_shared<UIComponent>("parent");
        parent->setScreenSize(960, 421);
        auto child = std::make_shared<UIComponent>("child");
        parent->addChild(child);
        record("addChild: a child added after setScreenSize inherits the size",
               child->getScreenWidth() == 960 && child->getScreenHeight() == 421,
               "got " + std::to_string(child->getScreenWidth()) + "x" +
                   std::to_string(child->getScreenHeight()));

        // A resize after the child is attached must still reach it.
        parent->onScreenResize(1280, 960);
        record("onScreenResize: an attached child follows a later resize",
               child->getScreenWidth() == 1280 && child->getScreenHeight() == 960,
               "got " + std::to_string(child->getScreenWidth()) + "x" +
                   std::to_string(child->getScreenHeight()));

        // The copy recurses, so a grandchild added to the child is covered too.
        auto grandchild = std::make_shared<UIComponent>("grandchild");
        child->addChild(grandchild);
        record("addChild: a grandchild inherits through the subtree",
               grandchild->getScreenWidth() == 1280 && grandchild->getScreenHeight() == 960,
               "got " + std::to_string(grandchild->getScreenWidth()) + "x" +
                   std::to_string(grandchild->getScreenHeight()));
    }

    return getFailCount() == 0;
}

#include "race_sex_panel.h"

#include "ui_draw_helper.h"
#include "ui_slider.h"
#include "ui_toggle.h"

#include <algorithm>
#include <cmath>
#include <ctime>
#include <stdexcept>

// Skeleton for the RaceSexMenu (chargen) 21-page wizard.
// Canon: docs/chargen_ui_spec.md. Every build_* body is intentionally empty;
// this commit adds structure only (no logic, no assets, no wiring).

RaceSexPanel::RaceSexPanel() : UIPanel("RaceSexPanel") {}

const RaceSexPanel::Element* RaceSexPanel::find_element(int id) const {
    if (id < 0 || id >= static_cast<int>(id_to_index_.size())) return nullptr;
    const int slot = id_to_index_[id];
    return slot == 0 ? nullptr : &elements_[slot - 1];
}

RaceSexPanel::Element* RaceSexPanel::find_element_mutable(int id) {
    if (id < 0 || id >= static_cast<int>(id_to_index_.size())) return nullptr;
    const int slot = id_to_index_[id];
    return slot == 0 ? nullptr : &elements_[slot - 1];
}

UIComponent* RaceSexPanel::widgetForId(int id) const {
    if (const Element* e = find_element(id)) return e->widget.get();
    // The pane-external Done button (spec §9.3) is not one of elements_; hitTest
    // reports it as DONE_ID, so return its widget for that id.
    if (id == DONE_ID) return done_widget_.get();
    return nullptr;
}

bool RaceSexPanel::toggleChecked(int id) const {
    const Element* e = find_element(id);
    return e != nullptr && e->type == ElemType::Toggle && e->checked;
}

std::string RaceSexPanel::toggleValueText(int id) const {
    // #8 stage 3 (v677): the value slot (user6) of a Toggle row. Race shows the
    // selected race's FULL name; Gender shows Male/Female. Stage 3b adds the ESM
    // name lists: Eyes (204) indexes the race's playable eyeNames, Style (214) the
    // gender's hair names, Hair Color (215) the GMST colour names.
    if (id == RACE_TOGGLE_ID) return selectedRaceName();
    if (id == GENDER_TOGGLE_ID) return gender_female_ ? "Female" : "Male";
    const Element* e = find_element(id);
    if (!e || e->type != ElemType::Toggle) return std::string();
    const int idx = e->index < 0 ? 0 : e->index;
    if (id == HAIR_COLOR_TOGGLE_ID) {
        // v677 §4: FUN_005c5f00 writes an empty value text when the current
        // hair's DATA bit3 (0x8) is set. The panel's current hair is the Style
        // index (same filtered list order); no race -> the colour name stands.
        if (selected_race_index_ >= 0 &&
            selected_race_index_ < static_cast<int>(races_.size())) {
            const Element* style = find_element(STYLE_TOGGLE_ID);
            const int si = (style && style->index > 0) ? style->index : 0;
            const RaceEntry& race = races_[static_cast<size_t>(selected_race_index_)];
            const std::vector<uint8_t>& bits =
                gender_female_ ? race.femaleHairBit3 : race.maleHairBit3;
            if (si < static_cast<int>(bits.size()) && bits[static_cast<size_t>(si)] != 0) {
                return std::string();
            }
        }
        return idx < static_cast<int>(hair_color_names_.size())
                   ? hair_color_names_[static_cast<size_t>(idx)]
                   : std::string();
    }
    if (selected_race_index_ < 0 ||
        selected_race_index_ >= static_cast<int>(races_.size())) {
        return std::string();
    }
    const RaceEntry& race = races_[static_cast<size_t>(selected_race_index_)];
    if (id == EYES_TOGGLE_ID) {
        return idx < static_cast<int>(race.eyeNames.size())
                   ? race.eyeNames[static_cast<size_t>(idx)]
                   : std::string();
    }
    if (id == STYLE_TOGGLE_ID) {
        const std::vector<std::string>& names =
            gender_female_ ? race.femaleHairNames : race.maleHairNames;
        return idx < static_cast<int>(names.size()) ? names[static_cast<size_t>(idx)]
                                                     : std::string();
    }
    return std::string();
}

int RaceSexPanel::add_element(int page_slot, ElemType type, const std::string& label) {
    Element e;
    e.id = alloc_id();
    e.type = type;
    e.label = label;
    e.page_slot = page_slot;
    if (type == ElemType::Slider) {
        e.user0_id = alloc_id();  // slider consumes a second id (user0 slot)
    }
    elements_.push_back(e);
    const int idx = static_cast<int>(elements_.size());  // 1-based (0 = empty)
    id_to_index_[e.id] = idx;
    if (e.user0_id >= 0) id_to_index_[e.user0_id] = idx;
    return e.id;
}

bool RaceSexPanel::init() {
    // NOTE: do not call initialize() here. UIComponent::initialize() runs
    // UIDrawHelper::initialize() (GL) and the host suite calls init() many times
    // (race_sex_panel_tests.cpp:119 and others), so the GL side belongs to the
    // device-only path. The renderer calls initialize() before init() in
    // setChargenUi().

    // #275: init() now runs on every open (setChargenUi(Panel)), not only when
    // the panel is created. Detach the widgets owned by the previous element
    // vector first, otherwise clearing elements_ would orphan them as live
    // children and instantiate() would add a second set.
    for (Element& e : elements_) {
        if (e.widget) {
            removeChild(e.widget);
            e.widget.reset();
        }
    }

    // spec §3: clear the 21 pane slots and the id table on open. The original's
    // Init only clears +0x94; clearing +0x40 too is the safe-side deviation the
    // spec requires.
    pane_ids_.fill(-1);
    id_to_index_.fill(0);
    elements_.clear();
    counter_ = 200;
    current_page_ = PAGE_MAIN;
    // #275: per-open UI state must not carry into the next chargen. The page
    // knock-ons (scroll offset, scroll drag, name edit, held toggle) are
    // cleared here so a second New Game starts on Main / top / disarmed.
    scroll_rows_ = 0;
    scroll_dragging_ = false;
    scroll_drag_last_y_ = 0.0f;
    scroll_drag_accum_px_ = 0.0f;
    scroll_drag_start_rows_ = 0;
    name_input_active_ = false;
    pressed_toggle_id_ = -1;
    // spec §10.7: seed the RNG from the clock on open (the original's arg==0
    // path through 0x47DF80, which calls _srand(__time64())). setSeed()
    // overrides it for tests. The two "dialog shown" flags are NOT reset here:
    // the original's [0xB3B4C8]/[0xB3B4C9] are global and outlive a rebuild.
    rng_seed_ = static_cast<uint32_t>(std::time(nullptr));
    for (int i = 0; i < PAGE_COUNT; ++i) {
        build_page(i);
    }
    return true;
}

void RaceSexPanel::build_page(int page_index) {
    switch (page_index) {
        case PAGE_MAIN:         build_main();         break;
        case PAGE_RACE:         build_race();         break;
        case PAGE_HAIR:         build_hair();         break;
        case PAGE_FACE:         build_face();         break;
        case PAGE_SHAPE:        build_shape();        break;
        case PAGE_TONE:         build_tone();         break;
        case PAGE_GENERAL_FACE: build_general_face(); break;
        case PAGE_BROW:         build_brow();         break;
        case PAGE_CHEEKS:       build_cheeks();       break;
        case PAGE_CHIN:         build_chin();         break;
        case PAGE_EYES:         build_eyes();         break;
        case PAGE_FOREHEAD:     build_forehead();     break;
        case PAGE_JAW:          build_jaw();          break;
        case PAGE_MOUTH:        build_mouth();        break;
        case PAGE_NOSE:         build_nose();         break;
        case PAGE_GENERAL_SKIN: build_general_skin(); break;
        case PAGE_BEARD:        build_beard();        break;
        case PAGE_EYES_TEX:     build_eyes_tex();     break;
        case PAGE_EYEBROWS:     build_eyebrows();     break;
        case PAGE_MOUTH_LIPS:   build_mouth_lips();   break;
        case PAGE_NOSE_TEX:     build_nose_tex();     break;
        default:
            // An unknown page must never be silently skipped.
            throw std::out_of_range("RaceSexPanel::build_page: unknown page index");
    }
}

// ---------------------------------------------------------------------------
// Page builders.
//
// Items are listed in build order with their runtime id (spec §0: id is the
// identity; names are display-only). Sliders consume two ids (id and user0),
// which is why some ids are skipped. Slider range is the template default
// (spec §5): range 0..1, step 0.04, jump 0.1. The pane id is the ++counter
// value at the start of the page (Main is the exception, id 0).
// ---------------------------------------------------------------------------

void RaceSexPanel::build_main() {
    // Main (spec §2 #1, slot +0x40, page id 0). Items in build order:
    //   id=201 button  "Race"                  -> FAMILY const 0x12, target Race
    //   id=202 button  "Face"                  -> FAMILY const 0xa,  target Face
    //   id=203 button  "Hair"                  -> FAMILY const 0x10, target Hair
    //   id=204 toggle  "Eyes"                  -> NOT in FAMILY: no menu handler (v662);
    //                                             the toggle's own value flip is widget-side
    //   id=205 slider  "Age"        range 0..1 step 0.04 jump 0.1
    //                                          -> FAMILY const TBD, no page switch
    //   id=207 slider  "Complexion" range 0..1 step 0.04 jump 0.1
    //                                          -> NOT in FAMILY: no menu handler (v662);
    //                                             a slider changes on drag, not on click
    // ids 206/208 are the user0 slots of the two sliders; the next page (Race)
    // starts at id 209.
    pane_ids_[PAGE_MAIN] = 0;  // spec §2: Main id 0 (arg4=0) -> counter not consumed
    add_button(PAGE_MAIN, "Race");        // id 201
    add_button(PAGE_MAIN, "Face");        // id 202
    add_button(PAGE_MAIN, "Hair");        // id 203
    add_toggle(PAGE_MAIN, "Eyes");        // id 204
    // #210: Eyes is an index cycler; FUN_005c7ba0 sets max = (the race's ENAM
    // eye count passing the EYES flag bit1) - 1 (RE v638). refreshIndexRanges()
    // sets the real range; 0..0 is the pre-seed default (no race yet).
    setToggleRange(EYES_TOGGLE_ID, 0, 0);
    add_slider(PAGE_MAIN, "Age");         // id 205 (+206 user0)
    add_slider(PAGE_MAIN, "Complexion");  // id 207 (+208 user0)
}

void RaceSexPanel::build_race() {
    // Race (slot +0x44, page id 209).
    pane_ids_[PAGE_RACE] = alloc_id();          // 209
    add_toggle(PAGE_RACE, "Gender");            // 210 (FAMILY target -1)
    add_toggle(PAGE_RACE, "Race");              // 211
    add_text(PAGE_RACE, "Race Description");    // 212
}

void RaceSexPanel::build_hair() {
    // Hair (slot +0x48, page id 213).
    pane_ids_[PAGE_HAIR] = alloc_id();          // 213
    add_toggle(PAGE_HAIR, "Style");             // 214
    // #210: FUN_005c7ba0 supplies the index range via Tile::UpdateFloat(0xFB2=
    // user4, min) / (0xFB3=user5, max), overriding the XML default. Style: max =
    // (the race's HNAM hair count for the current gender) - 1, filtered by the
    // HAIR flags (bit0 usable, bit1 not male, bit2 not female; RE v670/v666,
    // 2026-12-02: FUN_0051fe80 = [+0x48]&1, FUN_0051ffd0 tests bit1 for male /
    // bit2 for female).
    // refreshIndexRanges() sets the real range; 0..0 is the pre-seed default.
    setToggleRange(STYLE_TOGGLE_ID, 0, 0);
    add_toggle(PAGE_HAIR, "Hair Color");        // 215
    // Hair Color: max = 15, a constant (the 16-entry iHairColor00..15 palette;
    // RE v638: FUN_005ca010 copies the 16 iHairColor settings straight into
    // [actor+0x8F0+i*4]). The range only moves the marker over 16 cells; the
    // colour is applied by ticket #211, so the visual does not change yet.
    setToggleRange(HAIR_COLOR_TOGGLE_ID, 0, 15);
    add_slider(PAGE_HAIR, "Red");               // 216 (+217)
    add_slider(PAGE_HAIR, "Green");             // 218 (+219)
    add_slider(PAGE_HAIR, "Blue");              // 220 (+221)
    add_slider(PAGE_HAIR, "Length");            // 222 (+223)
}

void RaceSexPanel::build_face() {
    // Face (slot +0x4c, page id 224).
    pane_ids_[PAGE_FACE] = alloc_id();          // 224
    add_button(PAGE_FACE, "Shape");             // 225 (FAMILY target Shape)
    add_button(PAGE_FACE, "Tone");              // 226 (FAMILY target Tone)
    add_button(PAGE_FACE, "Random");            // 227 (FAMILY target -1)
    add_button(PAGE_FACE, "Reset");             // 228 (FAMILY target -1)
}

void RaceSexPanel::build_shape() {
    // Shape (slot +0x50, page id 229).
    pane_ids_[PAGE_SHAPE] = alloc_id();         // 229
    add_button(PAGE_SHAPE, "General(Face)");    // 230
    add_button(PAGE_SHAPE, "Brow");             // 231
    add_button(PAGE_SHAPE, "Cheeks");           // 232
    add_button(PAGE_SHAPE, "Chin");             // 233
    add_button(PAGE_SHAPE, "Eyes");             // 234
    add_button(PAGE_SHAPE, "Forehead");         // 235
    add_button(PAGE_SHAPE, "Jaw");              // 236
    add_button(PAGE_SHAPE, "Mouth");            // 237
    add_button(PAGE_SHAPE, "Nose");             // 238
}

void RaceSexPanel::build_tone() {
    // Tone (slot +0x54, page id 239).
    pane_ids_[PAGE_TONE] = alloc_id();          // 239
    add_button(PAGE_TONE, "General(Skin)");     // 240
    add_button(PAGE_TONE, "Beard");             // 241
    add_button(PAGE_TONE, "Eye shades");        // 242
    add_button(PAGE_TONE, "Eyebrows");          // 243
    add_button(PAGE_TONE, "Mouth(Lips)");       // 244
    add_button(PAGE_TONE, "Nose shades");       // 245
}

void RaceSexPanel::build_general_face() {
    // General(Face) (slot +0x58, page id 246). 5 sliders.
    pane_ids_[PAGE_GENERAL_FACE] = alloc_id();  // 246
    add_slider(PAGE_GENERAL_FACE, "Face brow/nose/chin ratio");           // 247 (+248)
    add_slider(PAGE_GENERAL_FACE, "Face forehead/sellion/nose ratio");    // 249 (+250)
    add_slider(PAGE_GENERAL_FACE, "Face heavy/light");                    // 251 (+252)
    add_slider(PAGE_GENERAL_FACE, "Face round/gaunt");                    // 253 (+254)
    add_slider(PAGE_GENERAL_FACE, "Face thin/wide");                      // 255 (+256)
}

void RaceSexPanel::build_brow() {
    // Brow (slot +0x5c, page id 257). 3 sliders.
    pane_ids_[PAGE_BROW] = alloc_id();          // 257
    add_slider(PAGE_BROW, "Brow Ridge high/low");          // 258 (+259)
    add_slider(PAGE_BROW, "Brow Ridge Inner up/down");     // 260 (+261)
    add_slider(PAGE_BROW, "Brow Ridge Outer up/down");     // 262 (+263)
}

void RaceSexPanel::build_cheeks() {
    // Cheeks (slot +0x60, page id 264). 5 sliders.
    pane_ids_[PAGE_CHEEKS] = alloc_id();        // 264
    add_slider(PAGE_CHEEKS, "Cheekbones low/high");                 // 265 (+266)
    add_slider(PAGE_CHEEKS, "Cheekbones shallow/pronounced");       // 267 (+268)
    add_slider(PAGE_CHEEKS, "Cheekbones thin/wide");                // 269 (+270)
    add_slider(PAGE_CHEEKS, "Cheeks concave/convex");               // 271 (+272)
    add_slider(PAGE_CHEEKS, "Cheeks round/gaunt");                  // 273 (+274)
}

void RaceSexPanel::build_chin() {
    // Chin (slot +0x64, page id 275). 7 sliders.
    pane_ids_[PAGE_CHIN] = alloc_id();          // 275
    add_slider(PAGE_CHIN, "Chin forward/backward");       // 276 (+277)
    add_slider(PAGE_CHIN, "Chin pronounced/recessed");    // 278 (+279)
    add_slider(PAGE_CHIN, "Chin retracted/jutting");      // 280 (+281)
    add_slider(PAGE_CHIN, "Chin shallow/deep");           // 282 (+283)
    add_slider(PAGE_CHIN, "Chin small/large");            // 284 (+285)
    add_slider(PAGE_CHIN, "Chin tall/short");             // 286 (+287)
    add_slider(PAGE_CHIN, "Chin wide/thin");              // 288 (+289)
}

void RaceSexPanel::build_eyes() {
    // Eyes (slot +0x68, page id 290). 4 sliders.
    pane_ids_[PAGE_EYES] = alloc_id();          // 290
    add_slider(PAGE_EYES, "Eyes down/up");                  // 291 (+292)
    add_slider(PAGE_EYES, "Eyes small/large");              // 293 (+294)
    add_slider(PAGE_EYES, "Eyes tilt inward/outward");      // 295 (+296)
    add_slider(PAGE_EYES, "Eyes together/apart");           // 297 (+298)
}

void RaceSexPanel::build_forehead() {
    // Forehead (slot +0x6c, page id 299). 3 sliders.
    pane_ids_[PAGE_FOREHEAD] = alloc_id();      // 299
    add_slider(PAGE_FOREHEAD, "Forehead small/large");           // 300 (+301)
    add_slider(PAGE_FOREHEAD, "Forehead tall/short");            // 302 (+303)
    add_slider(PAGE_FOREHEAD, "Forehead tilt forward/back");     // 304 (+305)
}

void RaceSexPanel::build_jaw() {
    // Jaw (slot +0x70, page id 306). 4 sliders.
    pane_ids_[PAGE_JAW] = alloc_id();           // 306
    add_slider(PAGE_JAW, "Jaw retracted/jutting");      // 307 (+308)
    add_slider(PAGE_JAW, "Jaw wide/thin");              // 309 (+310)
    add_slider(PAGE_JAW, "Jaw-Neck slope high/low");    // 311 (+312)
    add_slider(PAGE_JAW, "Jawline concave/convex");     // 313 (+314)
}

void RaceSexPanel::build_mouth() {
    // Mouth (slot +0x74, page id 315). 10 sliders.
    pane_ids_[PAGE_MOUTH] = alloc_id();         // 315
    add_slider(PAGE_MOUTH, "Mouth drawn/pursed");                  // 316 (+317)
    add_slider(PAGE_MOUTH, "Mouth happy/sad");                     // 318 (+319)
    add_slider(PAGE_MOUTH, "Mouth high/low");                      // 320 (+321)
    add_slider(PAGE_MOUTH, "Mouth lips deflated/inflated");        // 322 (+323)
    add_slider(PAGE_MOUTH, "Mouth lips large/small");              // 324 (+325)
    add_slider(PAGE_MOUTH, "Mouth lips puckered/retracted");       // 326 (+327)
    add_slider(PAGE_MOUTH, "Mouth protruding/retracted");          // 328 (+329)
    add_slider(PAGE_MOUTH, "Mouth tilt up/down");                  // 330 (+331)
    add_slider(PAGE_MOUTH, "Mouth underbite/overbite");            // 332 (+333)
    add_slider(PAGE_MOUTH, "Mouth-Chin distance short/long");      // 334 (+335)
}

void RaceSexPanel::build_nose() {
    // Nose (slot +0x78, page id 336). 14 sliders.
    pane_ids_[PAGE_NOSE] = alloc_id();          // 336
    add_slider(PAGE_NOSE, "Nose bridge shallow/deep");           // 337 (+338)
    add_slider(PAGE_NOSE, "Nose bridge short/long");             // 339 (+340)
    add_slider(PAGE_NOSE, "Nose down/up");                       // 341 (+342)
    add_slider(PAGE_NOSE, "Nose flat/pointed");                  // 343 (+344)
    add_slider(PAGE_NOSE, "Nose nostril tilt down/up");          // 345 (+346)
    add_slider(PAGE_NOSE, "Nose nostrils small/large");          // 347 (+348)
    add_slider(PAGE_NOSE, "Nose nostrils wide/thin");            // 349 (+350)
    add_slider(PAGE_NOSE, "Nose region concave/convex");         // 351 (+352)
    add_slider(PAGE_NOSE, "Nose sellion down/up");               // 353 (+354)
    add_slider(PAGE_NOSE, "Nose sellion shallow/deep");          // 355 (+356)
    add_slider(PAGE_NOSE, "Nose sellion lower shallow/deep");    // 357 (+358)
    add_slider(PAGE_NOSE, "Nose sellion thin/wide");             // 359 (+360)
    add_slider(PAGE_NOSE, "Nose short/long");                    // 361 (+362)
    add_slider(PAGE_NOSE, "Nose tilt down/up");                  // 363 (+364)
}

void RaceSexPanel::build_general_skin() {
    // General(Skin) (slot +0x7c, page id 365). 5 sliders.
    pane_ids_[PAGE_GENERAL_SKIN] = alloc_id();  // 365
    add_slider(PAGE_GENERAL_SKIN, "Skin flushed/pale");          // 366 (+367)
    add_slider(PAGE_GENERAL_SKIN, "Skin shade dark/light");      // 368 (+369)
    add_slider(PAGE_GENERAL_SKIN, "Skin tint orange/blue");      // 370 (+371)
    add_slider(PAGE_GENERAL_SKIN, "Skin tint purple/yellow");    // 372 (+373)
    add_slider(PAGE_GENERAL_SKIN, "Cheek blush light/red");      // 374 (+375)
}

void RaceSexPanel::build_beard() {
    // Beard (slot +0x80, page id 376). 6 sliders.
    pane_ids_[PAGE_BEARD] = alloc_id();         // 376
    add_slider(PAGE_BEARD, "Beard flushed/pale");             // 377 (+378)
    add_slider(PAGE_BEARD, "Beard light/dark");               // 379 (+380)
    add_slider(PAGE_BEARD, "Beard cheeks light/dark");        // 381 (+382)
    add_slider(PAGE_BEARD, "Beard circle light/dark");        // 383 (+384)
    add_slider(PAGE_BEARD, "Beard goatee light/dark");        // 385 (+386)
    add_slider(PAGE_BEARD, "Beard moustache light/dark");     // 387 (+388)
}

void RaceSexPanel::build_eyes_tex() {
    // Eye shades (slot +0x84, page id 389). 6 sliders.
    pane_ids_[PAGE_EYES_TEX] = alloc_id();      // 389
    add_slider(PAGE_EYES_TEX, "Eye sockets bruised/bright");     // 390 (+391)
    add_slider(PAGE_EYES_TEX, "Eye sockets dark/light");         // 392 (+393)
    add_slider(PAGE_EYES_TEX, "Eyelids light/dark");             // 394 (+395)
    add_slider(PAGE_EYES_TEX, "Eyelids pale/red");               // 396 (+397)
    add_slider(PAGE_EYES_TEX, "Eyeliner light/dark");            // 398 (+399)
    add_slider(PAGE_EYES_TEX, "Eyeshadow light/dark");           // 400 (+401)
}

void RaceSexPanel::build_eyebrows() {
    // Eyebrows (slot +0x88, page id 402). 7 sliders.
    pane_ids_[PAGE_EYEBROWS] = alloc_id();      // 402
    add_slider(PAGE_EYEBROWS, "Eyebrows dark/light");            // 403 (+404)
    add_slider(PAGE_EYEBROWS, "Eyebrows low/high");              // 405 (+406)
    add_slider(PAGE_EYEBROWS, "Eyebrows thick/thin");            // 407 (+408)
    add_slider(PAGE_EYEBROWS, "Eyebrows very thin/thick");       // 409 (+410)
    add_slider(PAGE_EYEBROWS, "Eyebrows lower light/dark");      // 411 (+412)
    add_slider(PAGE_EYEBROWS, "Eyebrows outer light/dark");      // 413 (+414)
    add_slider(PAGE_EYEBROWS, "Eyebrows upper dark/light");      // 415 (+416)
}

void RaceSexPanel::build_mouth_lips() {
    // Mouth(Lips) (slot +0x8c, page id 417). 3 sliders.
    pane_ids_[PAGE_MOUTH_LIPS] = alloc_id();    // 417
    add_slider(PAGE_MOUTH_LIPS, "Lips flushed/pale");                // 418 (+419)
    add_slider(PAGE_MOUTH_LIPS, "Lipstick dark red/light blue");     // 420 (+421)
    add_slider(PAGE_MOUTH_LIPS, "Lipstick dark blue/light red");     // 422 (+423)
}

void RaceSexPanel::build_nose_tex() {
    // Nose shades (slot +0x90, page id 424). 2 sliders.
    pane_ids_[PAGE_NOSE_TEX] = alloc_id();      // 424
    add_slider(PAGE_NOSE_TEX, "Naso labial lines light/dark");   // 425 (+426)
    add_slider(PAGE_NOSE_TEX, "Nares small/large");              // 427 (+428)
}

// ---------------------------------------------------------------------------
// Interaction (spec §6). Pure logic, host-testable.
// ---------------------------------------------------------------------------

const RaceSexPanel::Element* RaceSexPanel::find_on_page(int slot, const char* label) const {
    for (const auto& e : elements_) {
        if (e.page_slot == slot && e.label == label) return &e;
    }
    return nullptr;
}

const char* RaceSexPanel::tileLabel(int tile) {
    switch (tile) {
        case TILE_AGE: return "Age";
        case TILE_FACE: return "Face";
        case TILE_HAIR: return "Hair";
        case TILE_RACE: return "Race";
        case TILE_GENDER: return "Gender";
        case TILE_RED: return "Red";
        case TILE_GREEN: return "Green";
        case TILE_BLUE: return "Blue";
        case TILE_LENGTH: return "Length";
        case TILE_SHAPE: return "Shape";
        case TILE_TONE: return "Tone";
        case TILE_GENERAL_FACE: return "General(Face)";
        case TILE_BROW: return "Brow";
        case TILE_CHEEKS: return "Cheeks";
        case TILE_CHIN: return "Chin";
        case TILE_EYES: return "Eyes";
        case TILE_FOREHEAD: return "Forehead";
        case TILE_JAW: return "Jaw";
        case TILE_MOUTH: return "Mouth";
        case TILE_NOSE: return "Nose";
        case TILE_GENERAL_SKIN: return "General(Skin)";
        case TILE_BEARD: return "Beard";
        case TILE_EYES_TEX: return "Eye shades";
        case TILE_EYEBROWS: return "Eyebrows";
        case TILE_MOUTH_LIPS: return "Mouth(Lips)";
        case TILE_NOSE_TEX: return "Nose shades";
    }
    return "";
}

bool RaceSexPanel::handleClick(int arg1) {
    // spec §10.1: FUN_005CC200 disarms race_name (id 10) first, then dispatches
    // on arg1. While the editor is armed its head deactivates it (0x5CC263 ->
    // FUN_0057dd90(editor, 0)) and the arg1==10 branch is skipped, so a second
    // tap deactivates without clearing; while it is disarmed the branch runs
    // 0x5C2730, which clears the editor before arming it.
    const bool was_name_active = name_input_active_;
    disarmNameForClick();
    if (arg1 == NAME_INPUT_ID) {
        // spec §10.1: 0x5CC8AE -> 0x5C2730 -> FUN_0057ff20(editor, "") clears
        // +0x18/+0x20, then FUN_0057dd90(editor, 1) arms with the cursor at the
        // end. A tap while armed stops at the head's deactivate, so the buffer
        // survives; the next tap clears it again.
        if (!was_name_active) {
            setNameInputActive(true);
            setPlayerName(std::string());
        }
        return true;
    }

    // The index cyclers (211 Race, 214 Style, 215 Hair Color, 204 Eyes) are not
    // page transitions: their value change is driven by the tapped half
    // (cycleRaceFromTap / stepToggleFromTap), so handleClick consumes them and
    // does nothing (spec §10.4/§10.9). The renderer routes them before calling
    // handleClick. 204 is an index cycler too (#199): FUN_005c7ba0 gives it a
    // min/max range and its [+0x87C] is an array index, not a bool.
    if (arg1 == RACE_TOGGLE_ID || arg1 == EYES_TOGGLE_ID) return true;

    // V-631-1b: spec §10.6 calls a toggle's value flip "the widget's own
    // responsibility", but nothing called UIToggle::toggleChecked(), so a tap on
    // a toggle did nothing at all. Only 210 Gender flips now — the other four
    // toggles are index cyclers with their own left/right handling, and flipping
    // one would write a bool where an index is expected (the two paths would
    // fight).
    if (arg1 == GENDER_TOGGLE_ID) {
        if (Element* toggle = find_element_mutable(arg1)) {
            toggle->checked = !toggle->checked;
            if (auto* widget = dynamic_cast<UIToggle*>(toggle->widget.get())) {
                widget->setChecked(toggle->checked);
            }
            gender_female_ = toggle->checked;
            // #210: Style is per gender, so the range follows the flip.
            refreshIndexRanges();
        }
    }

    // Random (227) / Reset (228): never a page transition (spec §10.7). The
    // first click shows the confirm dialog and arms; an armed click runs the
    // body directly. The page stays on Face.
    if (arg1 == RANDOM_BUTTON_ID) {
        handleRandom();
        return true;
    }
    if (arg1 == RESET_BUTTON_ID) {
        handleReset();
        return true;
    }

    // Layer 1: chain (spec §6.2). arg1 == 90 is Done/Return; the row whose pane
    // is the current page decides. Main's row (next == -1) is the chargen exit;
    // no match falls through to Main.
    if (arg1 == 90) {
        for (const auto& row : CHAIN) {
            if (row.pane == current_page_) {
                if (row.next == -1) {
                    // Main: the commit path (spec §10.3) — validate the name,
                    // notify-only on failure, otherwise ask for confirmation.
                    handleDone();
                } else {
                    // §9.7: user7 is shared by every page, so a page switch starts
                    // at the top rather than inheriting the previous offset.
                    current_page_ = row.next;
                    scroll_rows_ = 0;
                    if (on_layout_changed_) on_layout_changed_();
                }
                return true;
            }
        }
        current_page_ = PAGE_MAIN;
        scroll_rows_ = 0;
        if (on_layout_changed_) on_layout_changed_();
        return true;
    }

    // Layer 2: family (spec §6.3). arg1 is a tab button id; the row whose
    // (pane, tile) element carries that id decides. target == -1 = finalize
    // only (Random/Reset/Age/Hair/Race-Gender): no page change.
    for (const auto& row : FAMILY) {
        const Element* e = find_on_page(row.pane, tileLabel(row.tile));
        if (e && e->id == arg1) {
            if (row.target != -1) {
                current_page_ = row.target;
                scroll_rows_ = 0;
                if (on_layout_changed_) on_layout_changed_();
            }
            return true;
        }
    }
    // Elements absent from FAMILY (Main "Eyes" toggle id 204, "Complexion"
    // slider id 207) have no menu handler (v662): this returns false and the
    // page does not change. A toggle's value flip and a slider's drag are the
    // widget's own responsibility, independent of this handler.
    return false;
}

// ---------------------------------------------------------------------------
// Geometry (spec §9). Pure logic, host-testable.
// ---------------------------------------------------------------------------

int RaceSexPanel::itemCount(int slot) const {
    int n = 0;
    for (const auto& e : elements_) {
        if (e.page_slot == slot) ++n;
    }
    return n;
}

int RaceSexPanel::paneWidth(int slot) const {
    // spec §9.2. The shipped template reads:
    //   parent().width - ( childcount > 6 ? ... )
    // where the `>` result is the engine boolean (&true;=2, &false;=1 — the
    // canonical XML spells this out: "<user5> &false; </user5> <!-- 1 (false)
    // ... 2 (true) -->"), so `<sub> 1 </sub>` maps 2/1 to 1/0 and `<mul> 40
    // </mul>` makes the shrink a CONSTANT 40px scroll-bar gutter, not 40 per
    // item. Reading it as (childcount-1)*40 drives Nose (14 items) to -20 and
    // makes the page untappable, which the shipped menu does not do.
    return WINDOW_WIDTH - (itemCount(slot) > SCROLL_VISIBLE ? SCROLL_GUTTER : 0);
}

int RaceSexPanel::elementIdAt(int slot, int row) const {
    if (row < 0) return -1;
    int i = 0;
    for (const auto& e : elements_) {
        if (e.page_slot != slot) continue;
        if (i == row) return e.id;
        ++i;
    }
    return -1;
}

int RaceSexPanel::hitTest(int x, int y) const {
    if (!isVisible()) return -1;

    // §9.3 Done first: race_button_done is a sibling of race_window (outside
    // the pane/scroll gutter) and its XML id is 90, i.e. the chain argument.
    if (x >= DONE_X && x < DONE_X + DONE_WIDTH && y >= DONE_Y &&
        y < DONE_Y + DONE_HEIGHT) {
        return DONE_ID;
    }

    // §10.1 race_name (id 10) sits above the pane (canvas y=-65), so the row
    // math below would never reach it: hit it explicitly, the way the original's
    // arg1==10 branch arms the text edit. Same rect as nameRectDevice().
    const RectF name = nameRectCanvas();
    if (static_cast<float>(x) >= name.x && static_cast<float>(x) < name.x + name.w &&
        static_cast<float>(y) >= name.y && static_cast<float>(y) < name.y + name.h) {
        return NAME_INPUT_ID;
    }

    // §9.2 the right gutter holds the scroll bar, so it is not part of the pane.
    const int pane_w = paneWidth(current_page_);
    if (x < 0 || x >= pane_w) return -1;

    // §9.1 inverse of y = listindex*93 - scroll_rows*93 (floor, so a negative
    // value never truncates up to row 0).
    const int ey = static_cast<int>(
        std::floor(static_cast<float>(y) + scroll_rows_ * static_cast<float>(ROW_HEIGHT)));
    if (ey < 0) return -1;
    const int row = ey / ROW_HEIGHT;
    if (row >= itemCount(current_page_)) return -1;
    const int id = elementIdAt(current_page_, row);
    // #217 A: the <text> template (id 104) is non-interactive - the original has no click
    // handler for it - so a tap on a Text row must not return its id. find_element() is
    // the same 0x94 lookup the rest of the class uses.
    if (const Element* el = find_element(id)) {
        if (el->type == ElemType::Text) return -1;
    }
    return id;
}

float RaceSexPanel::layoutScale() const {
    return UIDrawHelper::canvasScale(screenWidth, screenHeight);
}

float RaceSexPanel::canvasOriginX() const {
    // 正典（v675）は原点 (0,0) の可変キャンバスで、絶対 x を持つ要素は device x =
    // ui·s（左アンカーのまま）。port が加えていた (screenW − 1280·s)/2 の水平中央寄せは
    // port 独自の divergence（v675 の dx 表）。dx を使わない（= 0）。
    return 0.0f;
}

float RaceSexPanel::canvasOriginY() const {
    const float s = layoutScale();
    return (static_cast<float>(screenHeight) - CANVAS_HEIGHT * s) * 0.5f;
}

float RaceSexPanel::panelOriginX() const {
    // Centred canvas + race_window's canvas x (race_background 70 + window 30).
    return canvasOriginX() + PANEL_CANVAS_X * layoutScale();
}

float RaceSexPanel::panelOriginY() const {
    return canvasOriginY() + PANEL_CANVAS_Y * layoutScale();
}

int RaceSexPanel::hitTestScreen(float screen_x, float screen_y) const {
    const float s = layoutScale();
    const float px = (screen_x - panelOriginX()) / s;
    const float py = (screen_y - panelOriginY()) / s;
    return hitTest(static_cast<int>(std::floor(px)), static_cast<int>(std::floor(py)));
}

// ---------------------------------------------------------------------------
// Layout / draw (spec §9.5). Pure logic: the host suite pins the rects and the
// visibility set; the device-only applyLayout() consumes them.
// ---------------------------------------------------------------------------

RaceSexPanel::RectF RaceSexPanel::itemRectCanvas(int slot, int row) const {
    RectF r;
    r.x = 0.0f;
    r.y = static_cast<float>(row * ROW_HEIGHT) - scroll_rows_ * static_cast<float>(ROW_HEIGHT);
    r.w = static_cast<float>(paneWidth(slot));
    r.h = static_cast<float>(ROW_HEIGHT);
    return r;
}

RaceSexPanel::RectF RaceSexPanel::itemRectDevice(int slot, int row) const {
    const RectF c = itemRectCanvas(slot, row);
    const float s = layoutScale();
    RectF r;
    r.x = panelOriginX() + c.x * s;
    r.y = panelOriginY() + c.y * s;
    r.w = c.w * s;
    r.h = c.h * s;
    return r;
}

RaceSexPanel::RectF RaceSexPanel::doneRectDevice() const {
    const float s = layoutScale();
    RectF r;
    r.x = panelOriginX() + static_cast<float>(DONE_X) * s;
    r.y = panelOriginY() + static_cast<float>(DONE_Y) * s;
    r.w = static_cast<float>(DONE_WIDTH) * s;
    r.h = static_cast<float>(DONE_HEIGHT) * s;
    return r;
}

RaceSexPanel::RectF RaceSexPanel::scrollBarRectDevice() const {
    // race_scroll_bar (spec §9.3): x = parent.w-20, y = 25, w = 20, h = parent.h-50
    // with parent = race_window (500x558).
    const float s = layoutScale();
    RectF r;
    r.x = panelOriginX() + static_cast<float>(WINDOW_WIDTH - 20) * s;
    r.y = panelOriginY() + 25.0f * s;
    r.w = 20.0f * s;
    r.h = static_cast<float>(WINDOW_HEIGHT - 50) * s;
    return r;
}

RaceSexPanel::RectF RaceSexPanel::nameRectCanvas() const {
    // §10.1 race_name (id 10) is centre-justified, so its rect is centred on
    // NAME_CX (canvas 350). y=130 canvas is the rect's top.
    RectF r;
    r.x = static_cast<float>(NAME_CX) - static_cast<float>(NAME_WIDTH) * 0.5f;
    r.y = static_cast<float>(NAME_Y);
    r.w = static_cast<float>(NAME_WIDTH);
    r.h = static_cast<float>(NAME_HEIGHT);
    return r;
}

RaceSexPanel::RectF RaceSexPanel::nameRectDevice() const {
    // §10.1 race_name (id 10): justify centre at canvas x=350, y=130, wrapwidth
    // 425. Relative to the race_window origin (100,195) the rect is centred on
    // pane-local (250,-65).
    const RectF c = nameRectCanvas();
    const float s = layoutScale();
    RectF r;
    r.x = panelOriginX() + c.x * s;
    r.y = panelOriginY() + c.y * s;
    r.w = c.w * s;
    r.h = c.h * s;
    return r;
}

RaceSexPanel::RectF RaceSexPanel::backgroundRectDevice() const {
    // §9 race_background is authored on the canvas, so convert from canvasOrigin
    // (NOT panelOrigin, which is the race_window origin). The 9-slice border is
    // drawn OUTSIDE this rect by drawGenericBackground(), matching
    // generic_background.xml (edges sit at x = -_border_thickness).
    const float s = layoutScale();
    RectF r;
    r.x = canvasOriginX() + BG_CANVAS_X * s;
    r.y = canvasOriginY() + BG_CANVAS_Y * s;
    r.w = BG_CANVAS_W * s;
    r.h = BG_CANVAS_H * s;
    return r;
}

void RaceSexPanel::setBackgroundSlices(const std::array<unsigned int, 9>& slices) {
    bg_slices_ = slices;
    bg_ready_ = true;
    for (unsigned int id : bg_slices_) {
        if (id == 0) {
            bg_ready_ = false;
            break;
        }
    }
}

bool RaceSexPanel::isRowVisible(int row) const {
    if (row < 0) return false;
    return row >= scroll_rows_ && row < scroll_rows_ + visibleRows();
}

bool RaceSexPanel::isElementVisible(int slot, int row) const {
    return slot == current_page_ && isRowVisible(row);
}

int RaceSexPanel::rowOfElement(int element_id) const {
    const Element* e = find_element(element_id);
    if (!e) return -1;
    int row = 0;
    for (const Element& x : elements_) {
        if (x.page_slot != e->page_slot) continue;
        if (x.id == e->id) return row;
        ++row;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// Scroll input (spec §9.7). Pure logic: the drag math and the clamp are
// host-testable; only the re-layout behind setScrollRows is device-only.
// ---------------------------------------------------------------------------

void RaceSexPanel::setScrollRows(int rows) {
    const int max_rows = std::max(0, itemCount(current_page_) - visibleRows());
    if (rows < 0) rows = 0;
    if (rows > max_rows) rows = max_rows;
    if (rows == scroll_rows_) return;  // re-layout only on an actual change
    scroll_rows_ = rows;
    if (on_layout_changed_) on_layout_changed_();
}

bool RaceSexPanel::isScrollBarHit(float screen_x, float screen_y) const {
    if (!isVisible()) return false;
    // §9.2: the bar only exists when the page overflows the window.
    if (itemCount(current_page_) <= SCROLL_VISIBLE) return false;
    const RectF r = scrollBarRectDevice();
    return screen_x >= r.x && screen_x < r.x + r.w && screen_y >= r.y &&
           screen_y < r.y + r.h;
}

bool RaceSexPanel::beginScrollDrag(float screen_x, float screen_y) {
    if (!isScrollBarHit(screen_x, screen_y)) return false;
    scroll_dragging_ = true;
    scroll_drag_last_y_ = screen_y;
    scroll_drag_accum_px_ = 0.0f;
    scroll_drag_start_rows_ = scroll_rows_;
    return true;
}

void RaceSexPanel::updateScrollDrag(float screen_y) {
    if (!scroll_dragging_) return;
    scroll_drag_accum_px_ += screen_y - scroll_drag_last_y_;
    scroll_drag_last_y_ = screen_y;
    // One row is 93 canvas px; on screen that is ROW_HEIGHT * layoutScale().
    const float row_px = static_cast<float>(ROW_HEIGHT) * layoutScale();
    if (row_px <= 0.0f) return;
    // Round half away from zero (std::llround): a drag of half a row or more
    // moves one row, and the sign is symmetric. llround avoids lround's
    // long-range edge case.
    const float rows = scroll_drag_accum_px_ / row_px;
    setScrollRows(scroll_drag_start_rows_ + static_cast<int>(std::llround(rows)));
}

void RaceSexPanel::endScrollDrag() { scroll_dragging_ = false; }

// ---------------------------------------------------------------------------
// Race selection (spec §10.4). Pure logic: the index, the clamp and the name
// are host-testable; the widgets are refreshed by applyLayout().
// ---------------------------------------------------------------------------

void RaceSexPanel::setAvailableRaces(std::vector<RaceEntry> races) {
    races_ = std::move(races);
    selected_race_index_ = 0;
    // #210: the newly seeded race's counts drive the Eyes/Style ranges.
    refreshIndexRanges();
}

void RaceSexPanel::setSelectedRaceIndex(int index) {
    const int count = raceCount();
    if (count <= 0) {
        selected_race_index_ = 0;
        refreshIndexRanges();  // #210: no race -> 0..0
        return;
    }
    if (index < 0) index = 0;
    if (index >= count) index = count - 1;
    selected_race_index_ = index;
    // #210: the selected race's HNAM/ENAM counts drive the Eyes/Style ranges.
    refreshIndexRanges();
}

void RaceSexPanel::cycleRace(int delta) {
    // The ends wrap, not clamp: the original's race_template_toggle user0 is
    // ((...) - user4) mod (user5 - user4 + 1) + user4 (V-654-3, XML <mod>).
    const int count = raceCount();
    if (count <= 0) {
        selected_race_index_ = 0;
        return;
    }
    int i = (selected_race_index_ + delta) % count;
    if (i < 0) i += count;
    // #210: route through setSelectedRaceIndex so the Eyes/Style ranges follow
    // the new race (i is already in [0, count), so the clamp is a no-op).
    setSelectedRaceIndex(i);
}

void RaceSexPanel::disarmNameForClick() {
    const bool was_active = name_input_active_;
    setNameInputActive(false);
    // #255 D6 / v769/v990: when the editor was active, 0x5CC200 disarms it and
    // unconditionally writes the field to the player's name (0x5CC272 ->
    // 0x5C30C0) before validating/dispatching the clicked id. Every click
    // path that disarms race_name must go through here.
    if (was_active && on_name_write_) on_name_write_(player_name_);
}

void RaceSexPanel::cycleRaceFromTap(float pane_local_x, float row_width) {
    // spec §10.1: the renderer routes the index cyclers here instead of
    // handleClick, so this must disarm race_name itself — the original disarms on
    // every click (FUN_005CC200 head).
    disarmNameForClick();
    // spec §10.4: the left half steps back, the right half steps forward.
    cycleRace(pane_local_x >= row_width * 0.5f ? +1 : -1);
}

void RaceSexPanel::stepToggleFromTap(int id, float pane_local_x, float row_width) {
    // spec §10.1: as with cycleRaceFromTap, the renderer bypasses handleClick for
    // the index cyclers, so disarm race_name here too.
    disarmNameForClick();
    // spec §10.9: the tapped half of the row steps the index; the ends wrap
    // (same <mod> as the race toggle, V-654-3).
    Element* e = find_element_mutable(id);
    if (e == nullptr || e->type != ElemType::Toggle) return;
    const int span = e->index_max - e->index_min + 1;
    if (span <= 0) return;
    const int dir = (pane_local_x >= row_width * 0.5f) ? +1 : -1;
    int i = (e->index + dir - e->index_min) % span;
    if (i < 0) i += span;
    e->index = i + e->index_min;
}

bool RaceSexPanel::toggleTapCommits(int pressed_toggle_id, int release_row_id,
                                    bool is_real_up) {
    return is_real_up && pressed_toggle_id >= 0 &&
           release_row_id == pressed_toggle_id;
}

int RaceSexPanel::toggleIndex(int id) const {
    const Element* e = find_element(id);
    return (e != nullptr && e->type == ElemType::Toggle) ? e->index : 0;
}

void RaceSexPanel::setToggleRange(int id, int index_min, int index_max) {
    Element* e = find_element_mutable(id);
    if (e == nullptr || e->type != ElemType::Toggle) return;
    if (index_max < index_min) index_max = index_min;
    e->index_min = index_min;
    e->index_max = index_max;
    if (e->index < index_min) e->index = index_min;
    if (e->index > index_max) e->index = index_max;
}

void RaceSexPanel::refreshIndexRanges() {
    // #210 / RE v638: Style's max is the selected race's HNAM count for the
    // current gender; Eyes' max is the race's ENAM count. Both are count-1 (0
    // for an absent list). Hair Color (215) stays 0..15 (a constant palette).
    // setToggleRange clamps an index that no longer fits.
    int maleHair = 0;
    int femaleHair = 0;
    int eyes = 0;
    if (selected_race_index_ >= 0 &&
        selected_race_index_ < static_cast<int>(races_.size())) {
        const RaceEntry& race = races_[selected_race_index_];
        maleHair = race.maleHairCount;
        femaleHair = race.femaleHairCount;
        eyes = race.eyeCount;
    }
    const int hair = gender_female_ ? femaleHair : maleHair;
    setToggleRange(STYLE_TOGGLE_ID, 0, hair > 0 ? hair - 1 : 0);
    setToggleRange(EYES_TOGGLE_ID, 0, eyes > 0 ? eyes - 1 : 0);
}

uint32_t RaceSexPanel::selectedRaceFormID() const {
    if (selected_race_index_ < 0 || selected_race_index_ >= raceCount()) return 0;
    return races_[selected_race_index_].form_id;
}

const std::string& RaceSexPanel::selectedRaceName() const {
    static const std::string kEmpty;
    if (selected_race_index_ < 0 || selected_race_index_ >= raceCount()) return kEmpty;
    return races_[selected_race_index_].name;
}

const std::string& RaceSexPanel::selectedRaceDescription() const {
    static const std::string kEmpty;
    if (selected_race_index_ < 0 || selected_race_index_ >= raceCount()) return kEmpty;
    return races_[selected_race_index_].description;
}

bool RaceSexPanel::raceChanged() const {
    const uint32_t id = selectedRaceFormID();
    return id != 0 && id != current_race_form_id_;
}

// ---------------------------------------------------------------------------
// Draw (spec §9.5 / §10.9). The index cyclers read their value from the
// descriptor, so the widget needs no index copy (#195).
// ---------------------------------------------------------------------------

void RaceSexPanel::render() {
    // #229: the parchment race_background sits behind every child. Draw it first;
    // UIPanel::render() then draws the (transparent, once the texture loaded)
    // panel and the children on top. With no slices loaded the panel keeps its
    // solid fill and this is skipped, so the fallback is the old look.
    if (bg_ready_) {
        const RectF bg = backgroundRectDevice();
        UIDrawHelper::drawGenericBackground(bg_slices_.data(), bg.x, bg.y, bg.w, bg.h,
                                            screenWidth, screenHeight);
    }
    // Generic pass: the panel background and every child widget. Then the
    // index cyclers draw their pressed marker / arrows on top from the Element
    // descriptor (211 Race, 214 Style, 215 Hair Color, 204 Eyes; #8 stage 4
    // replaced the invented checkbox, blue cell and value-less row with the
    // canon markers, arrows and value text).
    UIPanel::render();
    for (const Element& e : elements_) {
        if (e.type != ElemType::Toggle) continue;
        if (e.id != RACE_TOGGLE_ID && e.id != STYLE_TOGGLE_ID &&
            e.id != HAIR_COLOR_TOGGLE_ID && e.id != EYES_TOGGLE_ID) {
            continue;
        }
        if (!e.widget || !e.widget->isVisible()) continue;
        if (auto* toggle = dynamic_cast<UIToggle*>(e.widget.get())) {
            toggle->setPressed(e.id == pressed_toggle_id_);
            toggle->renderIndex(toggleDisplayIndex(e), toggleDisplayCount(e));
        }
    }
    // #217 A: the Toggle/Slider row labels are drawn here, after the arrows/marker, so
    // they are not hidden by the left arrow that shares the row origin (see instantiate()).
    // They are deliberately not children, so this is the only place they render.
    for (const Element& e : elements_) {
        if (!e.label_widget || !e.label_widget->isVisible()) continue;
        e.label_widget->render();
    }
    // #8 stage 3: the Toggle value text (race_template_toggle_value, user6) is drawn after
    // the labels, for the same reason (it sits at the row centre, over the arrows' track).
    for (const Element& e : elements_) {
        if (!e.value_widget || !e.value_widget->isVisible()) continue;
        e.value_widget->render();
    }
    // #003 [推測]: Age numeric label drawn last (same reason as the row labels).
    if (age_value_widget_ && age_value_widget_->isVisible()) {
        age_value_widget_->render();
    }
}

int RaceSexPanel::toggleDisplayIndex(const Element& e) const {
    // 211 Race keeps its index in selected_race_index_ (the toggle steps the race
    // list); 214/215 keep it in the descriptor.
    return e.id == RACE_TOGGLE_ID ? selected_race_index_ : e.index;
}

int RaceSexPanel::toggleDisplayCount(const Element& e) const {
    if (e.id == RACE_TOGGLE_ID) {
        const int n = raceCount();
        return n > 0 ? n : 1;
    }
    return e.index_max - e.index_min + 1;
}

// ---------------------------------------------------------------------------
// Name + confirm + commit (spec §10.3).
// ---------------------------------------------------------------------------

void RaceSexPanel::setPlayerName(const std::string& name) {
    player_name_ = name;
    // race_name paints player_name_ in applyLayout(), so refresh the layout when
    // the IME writes a new name. The host leaves the hook empty (no widgets), so
    // this is a no-op there.
    if (on_layout_changed_) on_layout_changed_();
}

bool RaceSexPanel::isNameInputActive() const {
    // The IME belongs to race_name only while the panel is on screen: a hidden
    // panel must not hold the keyboard (mirrors UICharacterCreation).
    return isVisible() && name_input_active_;
}

void RaceSexPanel::setNameInputActive(bool active) {
    if (name_input_active_ == active) return;
    name_input_active_ = active;
    // The label carries the caret, so the paint has to follow the state change
    // (the original refreshes race_name right after FUN_0057dd90).
    if (on_layout_changed_) on_layout_changed_();
}

bool RaceSexPanel::trySetPlayerName(const std::string& name, float measured_width) {
    // spec §10.1: the original's input handler (FUN_0057ff50 -> FUN_0057de00)
    // compares the candidate's rendered width against the editor's limit and
    // drops the keystroke when it would overflow, so the field keeps its previous
    // value. measured_width is the renderer's getTextWidth of `name` (the caret is
    // display-only); 0 means the font metrics are not loaded yet, which must
    // accept rather than reject everything.
    if (measured_width > NAME_MAX_WIDTH) return false;
    setPlayerName(name);
    return true;
}

std::string RaceSexPanel::nameDisplayText(const std::string& name, bool active) {
    // The original draws a caret glyph at the editor cursor (FUN_00580120 inserts
    // 0x7F/0x7C); 0x7F has no glyph in the port's font, so use '_'. Display-only:
    // the width clamp measures `name` without it.
    return active ? name + "_" : name;
}

RaceSexPanel::NameCheck RaceSexPanel::validateName(const std::string& name) const {
    // Canon: 0x5CCAA0..0x5CCADD compares each byte against 0x20 only and rejects
    // when no non-space byte exists; 0x5CCADF strcmp's the field against the
    // placeholder sEnterName. TAB/control/high bytes count as non-space.
    if (name.empty()) return NameCheck::Empty;
    if (name == kEnterNamePlaceholder) return NameCheck::Placeholder;
    bool any_non_space = false;
    for (char c : name) {
        if (c != ' ') {
            any_non_space = true;
            break;
        }
    }
    if (!any_non_space) return NameCheck::SpacesOnly;
    return NameCheck::Ok;
}

const char* RaceSexPanel::articleFor(const std::string& name) {
    // V-654-2: the original's rule ([0xB38660]/[0xB38668]) is not measured; use
    // the vowel heuristic.
    if (name.empty()) return "a";
    switch (name[0]) {
        case 'a': case 'e': case 'i': case 'o': case 'u':
        case 'A': case 'E': case 'I': case 'O': case 'U':
            return "an";
        default:
            return "a";
    }
}

RaceSexPanel::DoneAction RaceSexPanel::handleDone() {
    const NameCheck check = validateName(player_name_);
    if (check != NameCheck::Ok) {
        // Notify only; no commit (spec §10.3). Canon uses the single
        // sNoNameCharacter string for every rejection (0x5CCBB7).
        if (on_notify_) on_notify_(kNoNameMessage);
        return DoneAction::Notify;
    }
    if (on_confirm_) {
        // #255 D5 / v1044 §2: the confirm prompt's subject is the selected
        // race (0x5CCB26 -> race TESFullName), with the static strings
        // "Are you sure you want to be a/an" and the "%s %s?" format.
        const std::string& race_name = selectedRaceName();
        const std::string body = std::string("Are you sure you want to be ") +
                                 articleFor(race_name) + " " + race_name + "?";
        on_confirm_(body, [this](bool yes) {
            if (yes) commit();
        });
        return DoneAction::Confirm;
    }
    return DoneAction::None;
}

void RaceSexPanel::commit() {
    confirmed_ = true;
    // The owner applies the race (only when changed) and the name, then closes.
    if (on_commit_) on_commit_();
}

// ---------------------------------------------------------------------------
// Random / Reset (spec §10.7). Pure logic, host-testable: the RNG, the slider
// writes and the two confirm flags are all descriptor state. Only the re-layout
// behind the layout hook is device-only.
// ---------------------------------------------------------------------------

namespace {
// The original's 0xFB1 (user3) 3-write stores [0xa6d2d8] = 0x80000000 first,
// which read as a float is -0.0 (the trait's "unset" sentinel); the middle write
// is the computed value, the last is 0.0. Only the final value and the count are
// observable, so the port records those.
constexpr float kUser3Sentinel = -0.0f;
}  // namespace

int RaceSexPanel::sliderCount() const {
    int n = 0;
    for (const Element& e : elements_) {
        if (e.type == ElemType::Slider) ++n;
    }
    return n;
}

// ---------------------------------------------------------------------------
// #288 LT-3a S2: slider value change supply (FUN_005c9ab0 tick).
// ---------------------------------------------------------------------------

void RaceSexPanel::update(float deltaTime) {
    // The original's tick detects a changed slider value (user0 0xFAE !=
    // stored 0xFB8) and calls FUN_005c6390 before the frame's UI update.
    flushSliderChanges();
    UIPanel::update(deltaTime);
}

bool RaceSexPanel::setSliderValue(int id, float value) {
    Element* e = find_element_mutable(id);
    if (!e || e->type != ElemType::Slider) return false;
    // Slider value range is the existing template range [min,max] = [0,1].
    const float clamped = std::max(e->min, std::min(e->max, value));
    e->value = clamped;
    if (auto* slider = dynamic_cast<UISlider*>(e->widget.get())) {
        slider->setValue(clamped);
    }
    return true;
}

int RaceSexPanel::sliderOrdinalForId(int id) const {
    int ordinal = 0;
    for (const Element& e : elements_) {
        if (e.type != ElemType::Slider) continue;
        if (e.id == id || e.user0_id == id) return ordinal;
        ++ordinal;
    }
    return -1;
}

void RaceSexPanel::flushSliderChanges() {
    int ordinal = 0;
    for (Element& e : elements_) {
        if (e.type != ElemType::Slider) continue;
        if (e.value != e.slider_applied_value) {
            e.slider_applied_value = e.value;
            if (on_slider_changed_) on_slider_changed_(ordinal, e.value);
        }
        ++ordinal;
    }
}

int RaceSexPanel::rngNext() {
    // MSVC CRT rand() ported verbatim (0x9859DD): the LCG state wraps in 32 bits.
    //   seed = seed * 214013 + 2531011; return (seed >> 16) & 0x7FFF
    // so the caller draws [0, 32767].
    rng_seed_ = rng_seed_ * 214013u + 2531011u;
    return static_cast<int>((rng_seed_ >> 16) & 0x7FFFu);
}

void RaceSexPanel::doRandom() {
    // spec §10.7: all sliders, in builder order. The original maps
    //   raw = rand()/32767*50 + 15   (clamped to [15,65] in 0x5273A0)
    //   value = (raw - 15)/50
    // which is exactly rand()/32767 in [0,1]. The morph->slider pairing is a
    // 1:1 builder-order approximation (V-654-4).
    for (Element& e : elements_) {
        if (e.type != ElemType::Slider) continue;
        e.value = static_cast<float>(rngNext()) / 32767.0f;
        if (auto* slider = dynamic_cast<UISlider*>(e.widget.get())) {
            slider->setValue(e.value);
        }
    }
    // user3 (0xFB1) 3-write on (Main, Age)/(Main, Complexion) only: the original
    // writes 2 tiles x 3 (sentinel -> value -> 0.0). The port records the final
    // value and the count so the host suite can pin "only these two".
    for (Element& e : elements_) {
        if (e.page_slot != PAGE_MAIN) continue;
        if (e.label != "Age" && e.label != "Complexion") continue;
        e.user3 = kUser3Sentinel; ++e.user3_writes;  // [0xa6d2d8]
        e.user3 = e.value;        ++e.user3_writes;  // computed value
        e.user3 = 0.0f;           ++e.user3_writes;  // final
    }
    if (on_layout_changed_) on_layout_changed_();
}

void RaceSexPanel::doReset() {
    // spec §10.7 / V-660-A1: the original resets the actor's whole morph array to
    // 0.0 (page-independent, 3 groups of 50/30/50), so every slider goes to 0.0.
    for (Element& e : elements_) {
        if (e.type != ElemType::Slider) continue;
        e.value = 0.0f;
        if (auto* slider = dynamic_cast<UISlider*>(e.widget.get())) {
            slider->setValue(0.0f);
        }
    }
    // Reset also returns the Eyes index cycler to 0: FUN_005c7ba0 writes
    // [+0x87C] = 0 in three places (the revert), so the selection returns to the
    // first entry (#199).
    if (Element* eyes = find_element_mutable(EYES_TOGGLE_ID)) {
        eyes->index = 0;
    }
    if (on_layout_changed_) on_layout_changed_();
}

void RaceSexPanel::handleRandom() {
    // The original's flag [0xB3B4C8]: 0 -> show the dialog and set it (0x5CC966);
    // set -> run the body directly (0x5CCBE5 -> 0x5C9CD0). The dialog text is the
    // GameSetting sRandomizeFace's default "Randomize face?" ([0xB39450] is the
    // GameSetting object, built by the init thunk 0x9f7b70 / ctor 0x419a70; v664).
    if (random_armed_) {
        doRandom();
        return;
    }
    random_armed_ = true;
    if (on_confirm_) {
        // cb 0x5C9FC0: Yes (0x578D70()==2) runs the body; any other answer
        // clears the flag and returns (no body).
        on_confirm_("Randomize face?", [this](bool yes) {
            if (yes) {
                doRandom();
            } else {
                random_armed_ = false;
            }
        });
    }
}

void RaceSexPanel::handleReset() {
    // The original's flag [0xB3B4C9]: 0 -> show the dialog and set it; set -> run
    // the body directly (0x5CCCC8 -> 0x5C9C70). The dialog text is the
    // GameSetting sResetFace's default "Reset face?" ([0xB39448], init thunk
    // 0x9f7b50 / ctor 0x419a70; v664).
    if (reset_armed_) {
        doReset();
        return;
    }
    reset_armed_ = true;
    if (on_confirm_) {
        // cb 0x5C9F70: Yes runs the body; any other answer clears the flag.
        on_confirm_("Reset face?", [this](bool yes) {
            if (yes) {
                doReset();
            } else {
                reset_armed_ = false;
            }
        });
    }
}


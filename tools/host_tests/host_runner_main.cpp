#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include "tests/script_vm_tests.h"
#include "tests/phase30_integration_test.h"
#include "tests/animation_u1_tests.h"
#include "tests/animation_s234_tests.h"
#include "tests/animation_s7810_tests.h"
#include "tests/phase45_unit_tests.h"
#include "tests/phase48_stress_test.h"
#include "tests/phase48_integration_test.h"
#include "tests/watr_decode_tests.h"
#include "tests/xtel_decode_tests.h"
#include "tests/clas_decode_tests.h"
#include "tests/value_s32_decode_tests.h"
#include "tests/race_decode_tests.h"
#include "tests/weather_transition_tests.h"
#include "tests/weather_water_v1023_tests.h"
#include "tests/interior_cell_tests.h"
#include "tests/gamestate_report_tests.h"
#include "tests/asset_path_tests.h"
#include "tests/archive_list_tests.h"
#include "tests/asset_extension_tests.h"
#include "tests/book_image_token_tests.h"
#include "tests/dds_decode_tests.h"
#include "tests/book_image_cache_tests.h"
#include "tests/facegen_sidecar_tests.h"
#include "tests/armor_biped_tests.h"
#include "tests/app_ref_consistency_tests.h"
#include "tests/armo_subrecords_tests.h"
#include "tests/asset_priority_bsa_tests.h"
#include "tests/mesh_builder_tests.h"
#include "tests/menu_xml_tests.h"
#include "tests/menu_fade_tests.h"
#include "tests/fatigue_system_tests.h"
#include "tests/combat_formulas_tests.h"
#include "tests/msvc_lcg_tests.h"
#include "tests/phase69_persistence_tests.h"
#include "tests/plugin_list_tests.h"
#include "tests/formid_index_tests.h"
#include "tests/lod_block_tests.h"
#include "tests/object_lod_tests.h"
#include "tests/enchanting_system_tests.h"
#include "tests/oblivion_ini_tests.h"
#include "tests/settings_manager_tests.h"
#include "tests/merchant_tests.h"
#include "tests/merchant_persistence_tests.h"
#include "tests/condition_tests.h"
#include "tests/ai_package_tests.h"
#include "tests/pack_state_machine_tests.h"
#include "tests/dialogue_ai_tests.h"
#include "tests/barter_price_tests.h"
#include "tests/blend_settings_tests.h"
#include "tests/gmst_string_tests.h"
#include "tests/script_fn_tests.h"
#include "tests/topic_resolve_tests.h"
#include "tests/player_character_state_tests.h"
#include "tests/dds_upload_tests.h"
#include "tests/esm_integrity_tests.h"
#include "tests/esm_layout_tests.h"
#include "tests/esm_behavior_tests.h"
#include "tests/ui_button_tests.h"
#include "tests/ui_component_tests.h"
#include "tests/ui_widget_tests.h"
#include "tests/fader_slot_array_tests.h"
#include "tests/input_router_tests.h"
#include "tests/race_sex_panel_tests.h"
#include "tests/skills_menu_rows_tests.h"
#include "tests/skills_menu_layout_tests.h"
#include "tests/class_menu_rows_tests.h"
#include "tests/class_menu_wizard_tests.h"
#include "tests/menu_controller_tests.h"
#include "tests/skills_menu_panel_tests.h"
#include "tests/surface_rebuild_tests.h"

// Ruling 22: a suite that skipped its real-data work is not green evidence.
// Without an explicit opt-in it is FAILED; OBLIVION_ALLOW_NO_REAL_DATA=1
// permits the skip and reports it as INCONCLUSIVE in the result and tally.
static bool allowNoRealData() {
    const char* v = std::getenv("OBLIVION_ALLOW_NO_REAL_DATA");
    return v != nullptr && std::strcmp(v, "1") == 0;
}

static int g_inconclusiveSuites = 0;

static void runSuite(const char* name, bool ok, const std::string& summary, int& failed,
                     bool suiteSkipped = false) {
    std::printf("\n--- SUITE: %s ---\n", name);
    std::printf("%s\n", summary.c_str());
    if (suiteSkipped) {
        if (allowNoRealData()) {
            g_inconclusiveSuites++;
            std::printf("--- SUITE RESULT: %s INCONCLUSIVE ---\n", name);
        } else {
            failed++;
            std::printf("--- SUITE RESULT: %s FAILED (real data missing / skipped; "
                        "set OBLIVION_ALLOW_NO_REAL_DATA=1 to mark INCONCLUSIVE) ---\n",
                        name);
        }
        return;
    }
    if (!ok) {
        failed++;
        std::printf("--- SUITE RESULT: %s FAILED ---\n", name);
    } else {
        std::printf("--- SUITE RESULT: %s PASSED ---\n", name);
    }
}

int main() {
    int failed = 0;
    {
        ScriptVMTests t;
        const bool ok = t.runAllTests();
        runSuite("ScriptVMTests", ok, t.getSummary(), failed);
    }
    {
        Phase45UnitTests t;
        const bool ok = t.runAllTests();
        runSuite("Phase45UnitTests", ok, t.getSummary(), failed);
    }
    {
        Phase48StressTest t;
        const bool ok = t.runAllTests();
        runSuite("Phase48StressTest", ok, t.getSummary(), failed);
    }
    {
        Phase48IntegrationTest t;
        const bool ok = t.runAllTests();
        runSuite("Phase48IntegrationTest", ok, t.getSummary(), failed);
    }
    {
        WatrDecodeTests t;
        const bool ok = t.runAllTests();
        runSuite("WatrDecodeTests", ok, t.getSummary(), failed);
    }
    {
        XtelDecodeTests t;
        const bool ok = t.runAllTests();
        runSuite("XtelDecodeTests", ok, t.getSummary(), failed);
    }
    {
        ClasDecodeTests t;
        const bool ok = t.runAllTests();
        runSuite("ClasDecodeTests", ok, t.getSummary(), failed);
    }
    {
        ValueS32DecodeTests t;
        const bool ok = t.runAllTests();
        runSuite("ValueS32DecodeTests", ok, t.getSummary(), failed);
    }
    {
        RaceDecodeTests t;
        const bool ok = t.runAllTests();
        runSuite("RaceDecodeTests", ok, t.getSummary(), failed);
    }
    {
        WeatherTransitionTests t;
        const bool ok = t.runAllTests();
        runSuite("WeatherTransitionTests", ok, t.getSummary(), failed);
    }
    {
        WeatherWaterV1023Tests t;
        const bool ok = t.runAllTests();
        runSuite("WeatherWaterV1023Tests", ok, t.getSummary(), failed);
    }
    {
        InteriorCellTests t;
        const bool ok = t.runAllTests();
        runSuite("InteriorCellTests", ok, t.getSummary(), failed);
    }
    {
        GameStateReportTests t;
        const bool ok = t.runAllTests();
        runSuite("GameStateReportTests", ok, t.getSummary(), failed);
    }
    {
        AssetPathTests t;
        const bool ok = t.runAllTests();
        runSuite("AssetPathTests", ok, t.getSummary(), failed);
    }
    {
        ArchiveListTests t;
        const bool ok = t.runAllTests();
        runSuite("ArchiveListTests", ok, t.getSummary(), failed);
    }    {
        AssetExtensionTests t;
        const bool ok = t.runAllTests();
        runSuite("AssetExtensionTests", ok, t.getSummary(), failed);
    }
    {
        AnimationU1Tests t;
        const bool ok = t.runAllTests();
        runSuite("AnimationU1Tests", ok, t.getSummary(), failed, t.wasSkipped());
    }
    {
        AnimationS234Tests t;
        const bool ok = t.runAllTests();
        runSuite("AnimationS234Tests", ok, t.getSummary(), failed, t.wasSkipped());
    }
    {
        AnimationS7810Tests t;
        const bool ok = t.runAllTests();
        runSuite("AnimationS7810Tests", ok, t.getSummary(), failed);
    }
    {
        BookImageTokenTests t;
        const bool ok = t.runAllTests();
        runSuite("BookImageTokenTests", ok, t.getSummary(), failed);
    }
    {
        DdsDecodeTests t;
        const bool ok = t.runAllTests();
        runSuite("DdsDecodeTests", ok, t.getSummary(), failed);
    }
    {
        BookImageCacheTests t;
        const bool ok = t.runAllTests();
        runSuite("BookImageCacheTests", ok, t.getSummary(), failed);
    }
    {
        ArmoSubrecordTests t;
        const bool ok = t.runAllTests();
        runSuite("ArmoSubrecordTests", ok, t.getSummary(), failed, t.wasSkipped());
    }
    {
        AssetPriorityBsaTests t;
        const bool ok = t.runAllTests();
        runSuite("AssetPriorityBsaTests", ok, t.getSummary(), failed, t.wasSkipped());
    }
    {
        MeshBuilderTests t;
        const bool ok = t.runAllTests();
        runSuite("MeshBuilderTests", ok, t.getSummary(), failed);
    }
    {
        MenuXmlTests t;
        const bool ok = t.runAllTests();
        runSuite("MenuXmlTests", ok, t.getSummary(), failed);
    }
    {
        MenuFadeTests t;
        const bool ok = t.runAllTests();
        runSuite("MenuFadeTests", ok, t.getSummary(), failed);
    }
    {
        FaderSlotArrayTests t;
        const bool ok = t.runAllTests();
        runSuite("FaderSlotArrayTests", ok, t.getSummary(), failed);
    }
    {
        InputRouterTests t;
        const bool ok = t.runAllTests();
        runSuite("InputRouterTests", ok, t.getSummary(), failed);
    }
    {
        FatigueSystemTests t;
        const bool ok = t.runAllTests();
        runSuite("FatigueSystemTests", ok, t.getSummary(), failed);
    }
    {
        CombatFormulasTests t;
        const bool ok = t.runAllTests();
        runSuite("CombatFormulasTests", ok, t.getSummary(), failed);
    }
    {
        MsvcLcgTests t;
        const bool ok = t.runAllTests();
        runSuite("MsvcLcgTests", ok, t.getSummary(), failed);
    }
    {
        Phase69PersistenceTests t;
        const bool ok = t.runAllTests();
        runSuite("Phase69PersistenceTests", ok, t.getSummary(), failed);
    }
    {
        PluginListTests t;
        const bool ok = t.runAllTests();
        runSuite("PluginListTests", ok, t.getSummary(), failed);
    }
    {
        FormIDIndexTests t;
        const bool ok = t.runAllTests();
        runSuite("FormIDIndexTests", ok, t.getSummary(), failed);
    }
    {
        EnchantingSystemTests t;
        const bool ok = t.runAllTests();
        runSuite("EnchantingSystemTests", ok, t.getSummary(), failed);
    }
    {
        // Pure string parsing against the compiled-in Oblivion.ini defaults; no
        // game assets or device state are needed.
        OblivionIniTests t;
        const bool ok = t.runAllTests();
        runSuite("OblivionIniTests", ok, t.getSummary(), failed);
    }
    {
        // Layering of settings.txt (owned keys) over Oblivion.ini over shipped
        // defaults. Writes only into the gitignored tmp/ scratch tree, and removes
        // it again when every check passes.
        SettingsManagerTests t;
        const bool ok = t.runAllTests();
        runSuite("SettingsManagerTests", ok, t.getSummary(), failed);
    }
    {
        // Merchant layer: item catalog, ESM CNTO stock, barter arithmetic and the
        // player inventory helpers. Everything runs against a small synthetic ESM
        // built in memory, so no Oblivion assets are needed.
        MerchantTests t;
        const bool ok = t.runAllTests();
        runSuite("MerchantTests", ok, t.getSummary(), failed);
    }
    {
        // MERC save section: a shopkeeper's purse and stock survive a save/load
        // round trip instead of resetting to the plugin defaults. Uses two
        // scratch slots (92/93) and no Oblivion assets.
        MerchantPersistenceTests t;
        const bool ok = t.runAllTests();
        runSuite("MerchantPersistenceTests", ok, t.getSummary(), failed);
    }
    {
        // Real Oblivion assets are not redistributable; the suite skips itself when
        // OBLIVION_ASSET_BASE does not point at an asset tree containing the test NIFs.
        const char* assetBase = std::getenv("OBLIVION_ASSET_BASE");
        Phase30IntegrationTest t;
        const bool ok = t.runAllTests(assetBase != nullptr ? assetBase : "");
        runSuite("Phase30IntegrationTest", ok, t.getSummary(), failed);
    }
    {
        // Needs the extracted meshes\landscape\lod blocks; without them (see
        // OBLIVION_LOD_NIF_DIR) the suite records a SKIP entry and passes.
        const char* assetBase = std::getenv("OBLIVION_ASSET_BASE");
        LodBlockTests t;
        const bool ok = t.runAllTests(assetBase != nullptr ? assetBase : "");
        runSuite("LodBlockTests", ok, t.getSummary(), failed);
    }
    {
        // Synthetic .lod parser invariants (v255 layout, EOF-walk rules); no
        // extracted assets needed.
        ObjectLodTests t;
        const bool ok = t.runAllTests();
        runSuite("ObjectLodTests", ok, t.getSummary(), failed);
    }
    {
        // CTDA condition evaluator (v258 port): comparison matrix, OR-group
        // state machine, operand routing, table metadata.
        ConditionTests t;
        const bool ok = t.runAllTests();
        runSuite("ConditionTests", ok, t.getSummary(), failed);
    }
    {
        // AI package first-match selection chain (RE canon 0x569020 port):
        // schedule windows, day mask, CTDA acceptance rules.
        AiPackageTests t;
        const bool ok = t.runAllTests();
        runSuite("AiPackageTests", ok, t.getSummary(), failed);
    }
    {
        // PACK PKDT type 0..11 classification, action rows and +0x11D state
        // machine (v1015 §5).
        ai::PackStateMachineTests t;
        const bool ok = t.runAllTests();
        runSuite("PackStateMachineTests", ok, t.getSummary(), failed);
    }
    {
        // DIAL/INFO condition evaluation, four conversation start paths,
        // Topic_Resolve candidates, response chain and DialogMenu (v1015).
        oblivion::dialogue::DialogueAiTests t;
        const bool ok = t.runAllTests();
        runSuite("DialogueAiTests", ok, t.getSummary(), failed);
    }

        {
        // Canonical RE-based barter pricing known-values (barter_price_tests.cpp).
        BarterPriceTests t;
        const bool ok = t.runAllTests();
        runSuite("BarterPriceTests", ok, t.getSummary(), failed);
        }

        {
        // Vanilla BSBlendSettings default table, 62 entries (blend_settings_tests.cpp).
        oblivion::blend_settings::BlendSettingsTests t;
        const bool ok = t.runAllTests();
        runSuite("BlendSettingsTests", ok, t.getSummary(), failed);
        }

        {
        // GMST loader parity: string layer + EXE-unregistered key checks (gmst_string_tests.cpp).
        oblivion::gmst_string::GmstStringTests t;
        const bool ok = t.runAllTests();
        runSuite("GmstStringTests", ok, t.getSummary(), failed);
        }

        {
        // Phase 68 script handlers: Evp/PlaySound/CrimeGold/Kill/Resurrect (script_fn_tests.cpp).
        oblivion::script_fn::ScriptFnTests t;
        const bool ok = t.runAllTests();
        runSuite("ScriptFnTests", ok, t.getSummary(), failed);
        }

        {
        // Topic_Resolve parity: scan/lottery/priority-stop/recursion branch (topic_resolve_tests.cpp).
        oblivion::dialogue::TopicResolveTests t;
        const bool ok = t.runAllTests();
        runSuite("TopicResolveTests", ok, t.getSummary(), failed);
        }

        {
        // V72 global-state DAT_00B333C4 parity: layout/ctor-init/band accessors (player_character_state_tests.cpp).
        game::PlayerCharacterStateTests t;
        const bool ok = t.runAllTests();
        runSuite("PlayerCharacterStateTests", ok, t.getSummary(), failed);
        }
        {
            // Synthetic DXT1 fixture: parser payload parity and the host fallback
            // when no S3TC extension is advertised by the GL stub.
            DdsUploadTests t;
            const bool ok = t.runAllTests();
            runSuite("DdsUploadTests", ok, t.getSummary(), failed);
        }

        {
            // Loose-plugin structural completeness (#18): the settle time gate
            // and the record/GRUP walk that rejects a truncated tail.
            EsmIntegrityTests t;
            const bool ok = t.runAllTests();
            runSuite("EsmIntegrityTests", ok, t.getSummary(), failed);
        }

        {
            EsmLayoutTests t;
            const bool ok = t.runAllTests();
            runSuite("EsmLayoutTests", ok, t.getSummary(), failed, t.wasSkipped());
        }

        {
            // Real-ESM behavior checks: LVLO resolution/draw, FactionManager
            // rank/relations, QUST conditions, INFO DATA/TRDT split, CLMT sums.
            EsmBehaviorTests t;
            const bool ok = t.runAllTests();
            runSuite("EsmBehaviorTests", ok, t.getSummary(), failed, t.wasSkipped());
        }

        {
            // UIButton press pipeline (#224.1): ui_button.cpp is linked with the
            // five TextRenderer symbols stubbed; DOWN sets pressed, UP clears it.
            UIButtonTests t;
            const bool ok = t.runAllTests();
            runSuite("UIButtonTests", ok, t.getSummary(), failed);
        }

        {
            // UIComponent base behaviour: visibility, parent link, rect test,
            // child absolute position. ui_component.cpp is already linked.
            UIComponentTests t;
            const bool ok = t.runAllTests();
            runSuite("UIComponentTests", ok, t.getSummary(), failed);
        }

        {
            // #288 FaceGen fixed arrays + EGM/EGT/TRI lookup and apply.
            FaceGenSidecarTests t;
            const bool ok = t.runAllTests();
            runSuite("FaceGenSidecarTests", ok, t.getSummary(), failed, t.wasSkipped());
        }

        {
            // BMDT biped bits -> EquipSlot: table index == bit index (#289).
            ArmorBipedTests t;
            const bool ok = t.runAllTests();
            runSuite("ArmorBipedTests", ok, t.getSummary(), failed);
        }
        {
            // #308 §2b: app enums/tables vs docs/data canonical TSVs.
            AppRefConsistencyTests t;
            const bool ok = t.runAllTests();
            runSuite("AppRefConsistencyTests", ok, t.getSummary(), failed);
        }

        {
            // UISlider value algebra: clamping, stepping, normalized().
            UISliderTests t;
            const bool ok = t.runAllTests();
            runSuite("UISliderTests", ok, t.getSummary(), failed);
        }

        {
            // UIToggle checked flag: setChecked round-trip, toggleChecked flips.
            UIToggleTests t;
            const bool ok = t.runAllTests();
            runSuite("UIToggleTests", ok, t.getSummary(), failed);
        }

        {
            // RaceSexMenu chargen wizard (docs/chargen_ui_spec.md): 21 pages /
            // 118 items with runtime ids, plus a full walk of both transition
            // tables. No assets or device state needed.
            RaceSexPanelTests t;
            const bool ok = t.runAllTests();
            runSuite("RaceSexPanelTests", ok, t.getSummary(), failed);
        }

        {
            // #9 stage 1: pure-logic SkillsMenu row model (row sets, AV
            // indices, row-template name resolution). Header-only, no GL.
            SkillsMenuRowsTests t;
            const bool ok = t.runAllTests();
            runSuite("SkillsMenuRowsTests", ok, t.getSummary(), failed);
        }

        {
            // #9 stage 4: pure-logic SkillsMenu list layout (row geometry,
            // row y formula, row hit-test). Header-only, no GL.
            SkillsMenuLayoutTests t;
            const bool ok = t.runAllTests();
            runSuite("SkillsMenuLayoutTests", ok, t.getSummary(), failed);
        }

        {
            // #9 stage 3: pure-logic ClassMenu row model (playable filter,
            // name sort, rect geometry, traits) and single-selection model.
            // Header-only, no GL.
            ClassMenuRowsTests t;
            const bool ok = t.runAllTests();
            runSuite("ClassMenuRowsTests", ok, t.getSummary(), failed);
        }

        {
            // #9 stage 5: pure-logic ClassMenu create-wizard state machine
            // (step transitions, name-entry branch, per-step row mode).
            // Header-only, no GL.
            ClassMenuWizardTests t;
            const bool ok = t.runAllTests();
            runSuite("ClassMenuWizardTests", ok, t.getSummary(), failed);
        }

        {
            // #9 stage 6: pure-logic SkillsMenu / ClassMenu tap -> model
            // controllers composing the stage 1-5 pieces (row hit-test ->
            // selection toggle / single selection). Header-only, no GL.
            MenuControllerTests t;
            const bool ok = t.runAllTests();
            runSuite("MenuControllerTests", ok, t.getSummary(), failed);
        }

        {
            // #9 stage 7a: SkillsMenu panel component (ui/skills_menu_panel).
            // GL-free parts only: row-model delegation to the stage 6
            // controller, caller-supplied label provider, pane-local tap routing
            // and the stage-4 row hit-test. render() is not called (no GL on the
            // host).
            SkillsMenuPanelTests t;
            const bool ok = t.runAllTests();
            runSuite("SkillsMenuPanelTests", ok, t.getSummary(), failed);
        }

        {
            // #313: deferred surface-rebuild scheduler state transitions and the
            // two negative controls (deferral disabled -> sync work stretches;
            // glIs* guard removed -> fake GL logs the 0x501 equivalent).
            SurfaceRebuildTests t;
            const bool ok = t.runAllTests();
            runSuite("SurfaceRebuildTests", ok, t.getSummary(), failed);
        }

        std::printf("\n=== HOST RUNNER: %s (%d suite(s) failed, %d suite(s) inconclusive) ===\n",
                    failed ? "FAILED" : "ALL GREEN", failed, g_inconclusiveSuites);
    return failed != 0 ? 1 : 0;
}

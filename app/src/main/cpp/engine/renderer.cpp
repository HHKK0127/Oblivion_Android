#include "renderer.h"
#include "profiler_dashboard.h"
#include "skinning_shader.h"
#include "texture_loader.h"
#include "imperial_weave.h"
#include "gl_check.h"
#include "gl_safe_delete.h"
#include "../ui/ui_draw_helper.h"
#include "../ui/placeholder_assets.h"
#include "../ui/debug_draw.h"
#include "../ui/loading_screen.h"
#include "../assets/bsa_reader.h"
#include "../inventory/item_factory.h"
#include "../physics/physics_manager.h"
#include "../world/game_state_report.h"
#include "../system/display_modes.h"
#include "../system/oblivion_ini_defaults.h"
#include "../system/oblivion_ini.h"
#include "../assets/dds_header.h"
#include "../ui/book_image_path.h"
#include "../ui/book_image_texture.h"
#include "../dialogue/dialogue_ai_canon.h"
#include "../world/door.h"
#include "../game/container.h"
#include "../game/encumbrance.h"
#include "../game/merchant_factory.h"
#include "../game/player_character_state.h"
#include "../character/facegen_sidecar.h"
#include "../character/facegen_head.h"
#include "../character/facegen_chargen.h"
#include "../animation/npc_animation.h"
#include "../game/gmst_defaults.h"
#include "../world/distant_lod/distant_lod_manager.h"
#include "../world/distant_lod/original_lod_provider.h"
#include "../world/distant_lod/original_object_lod_provider.h"
#include "../util/msvc_lcg.h"
#include "../game/chargen_commit.h"
#include "../game/chargen_live_apply.h"
// #include "../jni_audio_bridge.h"  // Deferred - requires Java MainActivity

#include <glm/glm.hpp>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include <thread>
#include <chrono>
#include <fstream>

// Maximum distance (game units) from the player at which NPC meshes are
// streamed in and placeholder entities are drawn. One exterior cell spans
// 4096 units, so this keeps roughly the 3x3 neighbourhood plus margin.
static const float NPC_MESH_STREAM_RADIUS = 6000.0f;

// Phase 65: far plane of the distant LOD pass, shared by the LOD projection
// matrix and the coverage radius of the original landscape LOD blocks so the
// blocks always reach the far plane instead of leaving a gap at the horizon.
static const float kDistantLodFarPlane = 20000.0f;

// RE 48: MenuFadeSystem node id for the pause menu (original PauseMenu 0x3f5).
static const char* const kPauseMenuFadeKey = "pause";

// Character sheet (#127): fixed panel size, centred on the game view. The tab strip
// needs 338 px (3 x 110 + gaps) and every row header is 320 px wide, so the panel is
// 400 px; the Skills tab is the tallest content (21 skill rows at a 22 px pitch plus
// its header), so 580 px keeps every row on the panel at 1920x1110.
static const float kCharacterSheetWidth = 400.0f;
static const float kCharacterSheetHeight = 580.0f;

namespace {

// Spawned merchants the player could trade with, nearest first, each paired
// with the squared distance to the player. Both the in-game activate action
// and the console listing read this, so they cannot disagree about which NPCs
// count as merchants.
//
// Merchants are live actors, so they are looked up among the spawned NPCs
// instead of the ESM REFR list: the spawned position is the one the player
// actually sees rather than the raw placement record.
std::vector<std::pair<std::shared_ptr<NPC>, float>> collectSpawnedMerchants(
    WorldManager* worldManager, AssetManager* assetManager,
    const glm::vec3& playerPos) {
    std::vector<std::pair<std::shared_ptr<NPC>, float>> found;
    if (!worldManager || !assetManager) return found;
    NpcManager* npcMgr = worldManager->getNpcManager();
    if (!npcMgr) return found;
    const auto& esmMgr = assetManager->getEsmManager();

    for (const auto& npc : npcMgr->getAllNPCs()) {
        if (!npc || npc->formID == 0) continue;  // procedural NPC, no NPC_ record
        if (npc->isDeadState()) continue;
        if (!game::npcIsMerchant(esmMgr, npc->formID)) continue;
        const glm::vec3 delta = npc->position - playerPos;
        found.emplace_back(npc, glm::dot(delta, delta));
    }

    std::sort(found.begin(), found.end(),
              [](const std::pair<std::shared_ptr<NPC>, float>& a,
                 const std::pair<std::shared_ptr<NPC>, float>& b) {
                  return a.second < b.second;
              });
    return found;
}

}  // namespace

Renderer::Renderer()
    : showLauncher(true), showTitleScreen(false), shouldExit(false),
      screenWidth(1080), screenHeight(1920),
      targetFPS(60), frameTimeThreshold(1000.0f / 60.0f) {
    LOGD("Renderer created with target FPS: %d", targetFPS);
    lastFrameTime = std::chrono::high_resolution_clock::now();
}

Renderer::~Renderer() {
    if (!destructorCleanupSuppressed_) {
        cleanup();
    }
    LOGD("Renderer destroyed");
}

bool Renderer::init(unsigned int width, unsigned int height) {
    // Compatibility synchronous entry (native_activity.cpp): run the same two
    // phases back to back and drain the deferred queue before returning.
    if (!initSync(width, height)) {
        return false;
    }
    while (deferredInitNext_ < deferredInitJobs_.size()) {
        if (!runNextDeferredInitJob()) {
            initialized = false;
            return false;
        }
    }
    initialized = true;
    LOGI("Renderer initialized successfully (synchronous drain)");
    return true;
}

bool Renderer::initSync(unsigned int width, unsigned int height) {
    const auto syncStart = std::chrono::steady_clock::now();
    LOGI("===== Renderer::initSync() START with %ux%u =====", width, height);
    initialized = false;
    syncInitialized_ = false;
    deferredInitFailed_ = false;
    deferredInitJobs_.clear();
    deferredInitNext_ = 0;
    deferredInitFrames_ = 0;
    deferredInitFirstFrameSkipped_ = false;
    cjkFontsLoadedSync_ = false;
    startupLauncherAutoSkipChecked_ = false;
    startupLauncherPathHasEsm_ = false;
    screenWidth = width;
    screenHeight = height;

    try {
        initLocalizationCore();

        if (!initGameSystemsSync()) {
            LOGE("initSync: initGameSystemsSync() failed");
            return false;
        }

        // Synchronous essentials: RetroFilter FBO/RBO only. Its shaders/quad are
        // queued as a deferred startup job (title/launcher rendering does not
        // use RetroFilter).
        LOGI("Step 3: Initializing RetroFilter FBO/RBO (sync)");
        retroFilter = std::make_unique<RetroFilter>();
        if (!retroFilter->initializeFramebuffers(screenWidth, screenHeight)) {
            LOGE("initSync: RetroFilter framebuffer initialization failed");
            return false;
        }

        // World draw shader programs are compiled one per frame through the
        // surface rebuild scheduler (initNextDeferredShader) during startup, and
        // an uninitialized shader is initialized inline by its draw pass if hit.

        // Apply only the registered path string; BSA/ESM loading is deferred.
        if (assetManager && !g_pendingDataPath.empty()) {
            assetManager->setDataPath(g_pendingDataPath);
        }

        syncInitialized_ = true;
        queueStartupDeferredJobs();
        const double syncMs = std::chrono::duration<double, std::milli>(
            std::chrono::steady_clock::now() - syncStart).count();
        LOGI("InitSync completed sync essentials in %.1f ms; deferred jobs=%zu "
             "(FBO/RBO + essential shaders ready; cap=1 job/frame)",
             syncMs, deferredInitJobs_.size());
        return true;
    } catch (const std::exception& e) {
        LOGE("initSync exception: %s", e.what());
        syncInitialized_ = false;
        return false;
    } catch (...) {
        LOGE("initSync unknown exception");
        syncInitialized_ = false;
        return false;
    }
}

void Renderer::resize(unsigned int width, unsigned int height) {
    const auto resizeStart = std::chrono::steady_clock::now();
    LOGI("===== Renderer::resize() called with %ux%u =====", width, height);
    screenWidth = width;
    screenHeight = height;
    LOGI("Renderer resized to: %ux%u", screenWidth, screenHeight);

    // Update responsive UI manager
    if (responsiveUIManager) {
        SafeAreaManager::SafeAreaInsets defaultInsets = {0.0f, 0.0f, 0.0f, 0.0f};
        responsiveUIManager->UpdateForScreenChange(
            glm::vec2(static_cast<float>(width), static_cast<float>(height)),
            defaultInsets
        );
        uiScale = responsiveUIManager->GetFontScaler().GetCurrentScale();
        LOGI("ResponsiveUIManager updated, UI Scale: %.2f", uiScale);
    } else {
        // Fallback calculation
        float aspectRatio = static_cast<float>(width) / static_cast<float>(height);
        float referenceRatio = 16.0f / 9.0f;
        uiScale = std::max(0.5f, std::min(1.5f, referenceRatio / aspectRatio));
    }
    LOGI("UI Scale factor: %.2f", uiScale);

    // Update TextRenderer with new dimensions - CRITICAL for correct projection
    if (textRenderer) {
        LOGI("TextRenderer exists, calling setScreenSize(%u, %u)", screenWidth, screenHeight);
        textRenderer->setScreenSize(screenWidth, screenHeight);
        LOGI("TextRenderer screen size updated to: %ux%u", screenWidth, screenHeight);
    } else {
        LOGW("WARNING: TextRenderer is NULL in resize()! Dimensions not updated!");
    }
    PlaceholderAssets::setScreenSize(static_cast<int>(screenWidth),
                                     static_cast<int>(screenHeight));

    // Update RetroFilter resolution
    if (retroFilter) {
        retroFilter->setNativeResolution(screenWidth, screenHeight);
        LOGI("RetroFilter resolution updated to: %ux%u", screenWidth, screenHeight);
    }

    // #313: the remaining UI layout/button updates are staged for the next
    // frame (always pending on resize, including same-context resizes) so the
    // synchronous callback only does viewport/FBO/RBO + text projection.
    deferredUiLayoutPending_ = true;
    deferredUiLayoutWidth_ = width;
    deferredUiLayoutHeight_ = height;

    // #313: sync essentials above (viewport is set by GameRenderer.onSurfaceChanged,
    // FBO/RBO are recreated synchronously by retroFilter->setNativeResolution above).
    // Queue the remaining GL cache rebuild for one capped slice per render frame.
    queueDeferredSurfaceWork();
    const double resizeMs = std::chrono::duration<double, std::milli>(
        std::chrono::steady_clock::now() - resizeStart).count();
    LOGI("surfaceChanged native sync completed: %ux%u in %.1f ms (target < 2000 ms) "
         "deferred pending shaders=%d textures=%d terrainCells=%d layoutUpdates=%d",
         width, height, resizeMs,
         surfaceRebuild_.pendingShaders(), surfaceRebuild_.pendingTextures(),
         surfaceRebuild_.pendingTerrainCells(), surfaceRebuild_.pendingLayoutUpdates());
}

void Renderer::applyDeferredUiLayoutResize(unsigned int width, unsigned int height) {
    // #313: deferred half of resize(): UI panels, HUD and uiSystem/button layout.
    // width/height are the latest surface size; screenWidth/screenHeight were
    // already updated synchronously by resize().
    (void)width;
    (void)height;
    // Update DebugMenu screen size
    if (debugMenu) {
        debugMenu->setScreenSize(screenWidth, screenHeight);
        LOGI("DebugMenu screen size updated to: %ux%u", screenWidth, screenHeight);
    }

    // Update Virtual Controller screen size
    if (virtualController) {
        virtualController->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("Virtual Controller screen size updated to: %ux%u", screenWidth, screenHeight);
    }

    // Update HUD System screen size
    if (hudRenderer) {
        hudRenderer->onScreenResize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("HUDRenderer screen size updated to: %ux%u", screenWidth, screenHeight);
    }
    if (hudCompass) {
        hudCompass->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UIHudCompass screen size updated to: %ux%u", screenWidth, screenHeight);
    }
    if (hudStatusDisplay) {
        hudStatusDisplay->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UIHudStatusDisplay screen size updated to: %ux%u", screenWidth, screenHeight);
    }
    if (crosshair) {
        crosshair->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("Crosshair screen size updated to: %ux%u", screenWidth, screenHeight);
    }
    if (targetInfo) {
        targetInfo->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UITargetInfo screen size updated to: %ux%u", screenWidth, screenHeight);
    }
    if (activeEffects) {
        activeEffects->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UIActiveEffects screen size updated to: %ux%u", screenWidth, screenHeight);
    }
    if (dialogueUI) {
        dialogueUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (bookReaderUI) {
        bookReaderUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }

    if (containerMenuUI) {
        containerMenuUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (shopUI) {
        shopUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (sleepWaitMenuUI) {
        sleepWaitMenuUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (levelUpMenuUI) {
        levelUpMenuUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (quickKeysMenuUI) {
        quickKeysMenuUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (characterSheetUI) {
        characterSheetUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        characterSheetUI->setPosition((screenWidth - kCharacterSheetWidth) * 0.5f,
                                      (screenHeight - kCharacterSheetHeight) * 0.5f);
    }

    // Update Phase 9 UI Framework screen size
    if (uiSystem) {
        uiSystem->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UISystem screen size updated to: %ux%u", screenWidth, screenHeight);

        // Get safe area adjusted positions
        float joystickRadius = 150.0f * uiScale;
        float joystickX = 200.0f * uiScale;
        float joystickY = screenHeight - 200.0f * uiScale;

        // Apply safe area adjustments if available
        if (responsiveUIManager) {
            auto safeInsets = responsiveUIManager->GetSafeAreaInsets();
            joystickX += safeInsets.left;
            joystickY -= safeInsets.bottom;
        }

        if (!joystick) {
            joystick = std::make_shared<UIJoystick>(joystickX, joystickY, joystickRadius);
            joystick->setVisible(false);
            uiSystem->registerComponent(joystick, 100);
        } else {
            joystick->setPosition(joystickX, joystickY);
        }

        // Setup combat buttons on right side of screen (bottom-right)
        float btnSize = 120.0f * uiScale;
        float btnMargin = 20.0f * uiScale;
        float btnX = screenWidth - btnSize - btnMargin;

        // Apply safe area adjustments
        if (responsiveUIManager) {
            auto safeInsets = responsiveUIManager->GetSafeAreaInsets();
            btnX -= safeInsets.right;
        }

        // Attack button (bottom-right)
        if (!attackButton) {
            attackButton = std::make_shared<UIButton>("AttackButton");
            attackButton->setPosition(btnX, screenHeight - btnSize - btnMargin);
            attackButton->setSize(btnSize, btnSize);
            attackButton->setLabel("ATK");
            attackButton->setLabelScale(0.8f * uiScale);
            attackButton->setNormalColor(glm::vec4(0.8f, 0.2f, 0.2f, 0.7f));
            attackButton->setPressedColor(glm::vec4(1.0f, 0.1f, 0.1f, 0.9f));
            attackButton->setTextRenderer(textRenderer.get());
            attackButton->setOnClick([this]() {
                LOGD("ATK button callback fired! playerController=%p combatManager=%p worldManager=%p",
                     playerController.get(), combatManager.get(), worldManager.get());
                if (playerController) {
                    playerController->attack();
                }
                // Find nearest enemy and attack
                if (combatManager && worldManager) {
                    glm::vec3 playerPos = worldManager->getPlayerPosition();
                    auto nearestEnemy = combatManager->findNearestEnemyToPlayer(playerPos, 30.0f);
                    if (nearestEnemy) {
                        // Attack the nearest enemy (player ID = 1, weapon ID = 0 for unarmed)
                        combatManager->playerAttack(1, nearestEnemy->npcId, 0);
                        LOGD("Attacking nearest enemy: %s", nearestEnemy->name.c_str());
                    } else {
                        LOGD("No enemy in range");
                    }
                }
            });
            attackButton->setVisible(false); // Hidden until game starts
            uiSystem->registerComponent(attackButton, 100);
        }

        // Block button (above attack)
        if (!blockButton) {
            blockButton = std::make_shared<UIButton>("BlockButton");
            blockButton->setPosition(btnX, screenHeight - btnSize * 2 - btnMargin * 2);
            blockButton->setSize(btnSize, btnSize);
            blockButton->setLabel("BLK");
            blockButton->setLabelScale(0.8f * uiScale);
            blockButton->setNormalColor(glm::vec4(0.2f, 0.4f, 0.8f, 0.7f));
            blockButton->setPressedColor(glm::vec4(0.3f, 0.5f, 1.0f, 0.9f));
            blockButton->setTextRenderer(textRenderer.get());
            blockButton->setOnClick([this]() {
                LOGD("BLK button callback fired! playerController=%p combatManager=%p",
                     playerController.get(), combatManager.get());
                if (playerController && combatManager) {
                    // Toggle combat stance for blocking
                    playerController->toggleCombatStance();
                }
            });
            blockButton->setVisible(false); // Hidden until game starts
            uiSystem->registerComponent(blockButton, 100);
        }

        // Cast spell button (above block)
        if (!castSpellButton) {
            castSpellButton = std::make_shared<UIButton>("CastSpellButton");
            castSpellButton->setPosition(btnX, screenHeight - btnSize * 3 - btnMargin * 3);
            castSpellButton->setSize(btnSize, btnSize);
            castSpellButton->setLabel("MAG");
            castSpellButton->setLabelScale(0.8f * uiScale);
            castSpellButton->setNormalColor(glm::vec4(0.6f, 0.2f, 0.8f, 0.7f));
            castSpellButton->setPressedColor(glm::vec4(0.8f, 0.3f, 1.0f, 0.9f));
            castSpellButton->setTextRenderer(textRenderer.get());
            castSpellButton->setOnClick([this]() {
                // Cast spell using SpellManager
                if (spellManager && combatManager && playerController && playerController->getPlayer()) {
                    LOGD("Cast spell button pressed");
                    auto& player = *playerController->getPlayer();

                    // Always show spell selection panel when MAG is pressed
                    if (true) {
                        // Get player's known spells from Player struct
                        std::vector<std::shared_ptr<Spell>> playerSpells;
                        LOGD("Player equippedSpells count: %zu, knownSpells count: %zu",
                             player.equippedSpells.size(), player.knownSpells.size());
                        for (uint32_t sid : player.equippedSpells) {
                            auto sp = spellManager->getSpell(sid);
                            LOGD("  equippedSpell ID=%u -> %s", sid, sp ? sp->name.c_str() : "NOT FOUND");
                            if (sp) playerSpells.push_back(sp);
                        }
                        if (playerSpells.empty()) {
                            for (uint32_t sid : player.knownSpells) {
                                auto sp = spellManager->getSpell(sid);
                                LOGD("  knownSpell ID=%u -> %s", sid, sp ? sp->name.c_str() : "NOT FOUND");
                                if (sp) playerSpells.push_back(sp);
                            }
                        }

                        if (spellSelectionPanel) {
                            spellSelectionPanel->setSpells(playerSpells);
                            spellSelectionPanel->setVisible(true);
                            LOGD("Opened spell selection panel with %zu spells", playerSpells.size());
                        }
                        return;
                    }

                    // Find nearest enemy target
                    auto enemy = combatManager->findNearestEnemyToPlayer(worldManager->getPlayerPosition());
                    uint32_t targetId = enemy ? enemy->npcId : 0;

                    // Cast selected spell using player-direct path
                    bool success = spellManager->castPlayerSpell(&player, selectedSpell->spellId, targetId);
                    LOGD("Cast spell %s: %s", selectedSpell->name.c_str(), success ? "success" : "failed");

                    // Play magic sound effect
                    if (audioManager && success) {
                        audioManager->playSound("magic/spell_equip", worldManager->getPlayerPosition());
                    }
                } else {
                    LOGD("Cast spell button pressed - SpellManager not available");
                }
            });
            castSpellButton->setVisible(false); // Hidden until game starts
            uiSystem->registerComponent(castSpellButton, 100);
        }

        // Quick-slot buttons (top-right area, above combat buttons)
        // Place in top-right corner to avoid joystick and DebugHUD overlap
        float slotSize = 70.0f * uiScale;
        float slotMargin = 6.0f * uiScale;
        float slotStartX = screenWidth - (slotSize * 4 + slotMargin * 3) - 20.0f * uiScale;
        float slotY = 20.0f * uiScale; // Top-right, away from DebugHUD (top-left)

        for (int i = 0; i < QUICK_SLOT_COUNT; i++) {
            if (!quickSlotButtons[i]) {
                float slotX = slotStartX + i * (slotSize + slotMargin);
                std::string slotName = "QuickSlot" + std::to_string(i + 1);
                auto btn = std::make_shared<UIButton>(slotName);
                btn->setPosition(slotX, slotY);
                btn->setSize(slotSize, slotSize);
                btn->setLabel("F" + std::to_string(i + 1));
                btn->setLabelScale(0.6f * uiScale);
                btn->setNormalColor(glm::vec4(0.2f, 0.2f, 0.3f, 0.6f));
                btn->setPressedColor(glm::vec4(0.4f, 0.4f, 0.6f, 0.9f));
                btn->setTextRenderer(textRenderer.get());

                // Capture slot index
                btn->setOnClick([this, i]() {
                    if (!playerController || !playerController->getPlayer()) return;
                    auto& player = *playerController->getPlayer();
                    auto spell = player.quickSlotSpells[i];
                    if (!spell) {
                        // Open spell panel to assign to this slot
                        pendingAssignSlot = i;
                        if (spellSelectionPanel && spellManager) {
                            std::vector<std::shared_ptr<Spell>> playerSpells;
                            for (uint32_t sid : player.equippedSpells) {
                                auto sp = spellManager->getSpell(sid);
                                if (sp) playerSpells.push_back(sp);
                            }
                            if (playerSpells.empty()) {
                                for (uint32_t sid : player.knownSpells) {
                                    auto sp = spellManager->getSpell(sid);
                                    if (sp) playerSpells.push_back(sp);
                                }
                            }
                            spellSelectionPanel->setSpells(playerSpells);
                            spellSelectionPanel->setVisible(true);
                        }
                    } else {
                        // Cast spell in this slot
                        selectedSpell = spell;
                        auto enemies = npcManager ? npcManager->getNPCsInArea(
                            playerController->getPlayer()->position, 20.0f) : std::vector<std::shared_ptr<NPC>>{};
                        uint32_t targetId = 0;
                        for (auto& e : enemies) {
                            if (e && e->npcId != 1) { targetId = e->npcId; break; }
                        }
                        if (spellManager) {
                            spellManager->castPlayerSpell(&player, spell->spellId, targetId);
                        }
                        if (audioManager) {
                            audioManager->playSound("magic/spell_equip");
                        }
                    }
                });

                btn->setVisible(false);
                uiSystem->registerComponent(btn, 90);
                quickSlotButtons[i] = btn;
            }
        }
    }

    // Update LauncherScreen layout
    if (launcherScreen) {
        launcherScreen->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("LauncherScreen screen size updated to: %ux%u", screenWidth, screenHeight);
    }

    // Update TitleScreen layout
    if (titleScreen) {
        titleScreen->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("TitleScreen screen size updated to: %ux%u", screenWidth, screenHeight);
    }

        // Update LoadingScreen layout
        if (loadingScreen) {
            loadingScreen->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        }

    // Update QuestUI layout
    if (questUI) {
        questUI->setScreenSize(screenWidth, screenHeight);
    }
    if (questLogUI) {
        questLogUI->setScreenSize(static_cast<int>(screenWidth),
                                  static_cast<int>(screenHeight));
    }
    if (uiToast) {
        uiToast->setScreenSize(static_cast<int>(screenWidth),
                               static_cast<int>(screenHeight));
    }

    // Update SettingsUI layout
    if (settingsUI) {
        settingsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("SettingsUI screen size updated to: %ux%u", screenWidth, screenHeight);
    }

    // Update SaveLoadUI layout
    if (saveLoadUI) {
        saveLoadUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("SaveLoadUI screen size updated to: %ux%u", screenWidth, screenHeight);
    }

    if (optionsUI) {
        optionsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (gameplayOptionsUI) {
        gameplayOptionsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (videoOptionsUI) {
        videoOptionsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (videoDisplayUI) {
        videoDisplayUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (controlsOptionsUI) {
        controlsOptionsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (audioOptionsUI) {
        audioOptionsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (uiPauseMenu) {
        uiPauseMenu->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }
    if (uiMessageBox) {
        uiMessageBox->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }


    deferredUiLayoutPending_ = false;
    LOGI("Deferred UI layout resize applied: %ux%u", screenWidth, screenHeight);
}

void Renderer::setTargetFPS(int fps) {
    if (fps <= 0) {
        LOGW("Invalid FPS value: %d, using 60 fps", fps);
        fps = 60;
    }

    targetFPS = fps;
    frameTimeThreshold = 1000.0f / fps;

    LOGI("Target FPS changed to: %d (%.2f ms per frame)", targetFPS, frameTimeThreshold);
}

void Renderer::initLocalizationCore() {
    localizationManager = std::make_unique<LocalizationManager>();
    if (!localizationManager->initializeCore()) {
        LOGE("Failed to initialize LocalizationManager core");
        return;
    }
    LOGI("LocalizationManager core initialized (JPWiki TSV deferred)");
}

// TES FormIDs are conventionally shown in hex; the console output would be
// unreadable otherwise.
static std::string formIDToHex(uint32_t formID) {
    char buffer[16];
    std::snprintf(buffer, sizeof(buffer), "0x%08X", formID);
    return std::string(buffer);
}

// #313: synchronous startup essentials. On a new EGL context the renderer must
// get to its first visible frame inside 2 s: this covers settings, the text
// renderer core, the UI framework, the managers the title/launcher screens need,
// the sky instance and the title/launcher/loading screens. Heavy UI panels,
// options panels, audio/script/physics, map/inventory UI, late integrations,
// the JPWiki TSV, CJK font faces and BSA/ESM loading are queued as deferred
// jobs (see queueStartupDeferredJobs()) and advanced with a per-frame cap.
bool Renderer::initGameSystemsSync() {
    LOGI("=== initGameSystemsSync() called ===");

    // CRITICAL: Get actual viewport dimensions from OpenGL (not JNI parameters)
    // This handles timing issues where render thread starts before onSurfaceChanged
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    unsigned int actualWidth = viewport[2];
    unsigned int actualHeight = viewport[3];
    LOGI("Actual OpenGL viewport: %ux%u", actualWidth, actualHeight);

    if (actualWidth > 0 && actualHeight > 0) {
        screenWidth = actualWidth;
        screenHeight = actualHeight;
        LOGI("Using actual viewport dimensions: %ux%u (instead of init %ux%u)",
             screenWidth, screenHeight,
             ((int)1920), ((int)1080));  // These are hardcoded init values for comparison
    }

    // Initialize Settings Manager
    LOGI("Creating SettingsManager...");
    settingsManager = std::make_unique<SettingsManager>();
    // Oblivion.ini lives next to the game data, the same way plugins.txt does.
    // The path is already known here (the runtime hands it over before init).
    if (!g_pendingDataPath.empty()) {
        settingsManager->setDataPath(g_pendingDataPath);
    }
    if (!settingsManager->initialize()) {
        LOGE("Failed to initialize SettingsManager");
        return false;
    }
    LOGI("SettingsManager initialized successfully");

    // SettingsManager owns the persisted language preference, so mirror it into
    // LocalizationManager now that both exist.
    if (localizationManager) {
        const std::string lang = settingsManager->getLanguage();
        localizationManager->setLanguage(lang == "ja" ? Language::JAPANESE
                                                      : Language::ENGLISH);
        LOGI("LocalizationManager language synced from settings: %s", lang.c_str());
    }

    // Apply the persisted frame rate cap (defaults to 60 fps).
    setTargetFPS(settingsManager->getFpsCap());
    LOGI("Frame rate cap applied from settings: %d fps", getTargetFPS());

    // Initialize Text Renderer (for debug HUD and settings UI)
    LOGI("Creating TextRenderer...");
    textRenderer = std::make_unique<TextRenderer>();
    if (!g_assetManager) {
        LOGE("g_assetManager is null, cannot initialize TextRenderer");
        return false;
    }
    // #313: initialize() now loads only the Latin atlas/shader; the CJK faces
    // are deferred unless the session language is Japanese.
    if (!textRenderer->initialize(g_assetManager)) {
        LOGE("Failed to initialize TextRenderer");
        return false;
    }
    textRenderer->setScreenSize(screenWidth, screenHeight);
    if (localizationManager && localizationManager->getLanguage() == Language::JAPANESE) {
        textRenderer->loadCjkFonts();
        cjkFontsLoadedSync_ = true;
    }
    LOGI("TextRenderer initialized successfully with size %ux%u (CJK sync=%d)",
         screenWidth, screenHeight, cjkFontsLoadedSync_ ? 1 : 0);

    // Initialize Phase 9 UI Framework System
    LOGI("Creating UISystem...");
    uiSystem = std::make_unique<UISystem>();
    if (!uiSystem->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UISystem");
    } else {
        uiSystem->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UISystem initialized successfully (Phase 9 UI Framework ready)");
    }

    // Initialize Responsive UI Manager
    LOGI("Creating ResponsiveUIManager...");
    responsiveUIManager = std::make_unique<ResponsiveUIManager>();
    responsiveUIManager->Initialize();
    SafeAreaManager::SafeAreaInsets defaultInsets = {0.0f, 0.0f, 0.0f, 0.0f};
    responsiveUIManager->UpdateForScreenChange(
        glm::vec2(static_cast<float>(screenWidth), static_cast<float>(screenHeight)),
        defaultInsets
    );
    LOGI("ResponsiveUIManager initialized successfully");

    // Initialize Floating Combat Text
    LOGI("Creating UIFloatingText...");
    floatingText = std::make_unique<UIFloatingText>();
    if (!floatingText->initialize(textRenderer.get(), static_cast<int>(screenWidth), static_cast<int>(screenHeight))) {
        LOGE("Failed to initialize UIFloatingText");
    } else {
        LOGI("UIFloatingText initialized successfully");
    }

    // Initialize spoken-dialogue subtitles (HUDSubtitleMenu)
    subtitles = std::make_unique<SubtitleSystem>();
    LOGI("SubtitleSystem initialized successfully");

    // Initialize Animation Subscriber
    LOGI("Creating AnimationSubscriber...");
    animSubscriber = std::make_unique<animation::AnimationSubscriber>();
    LOGI("AnimationSubscriber created successfully");

    // Initialize Audio Subscriber
    LOGI("Creating AudioSubscriber...");
    audioSubscriber = std::make_unique<audio::AudioSubscriber>();
    LOGI("AudioSubscriber created successfully");

    // Initialize Asset Manager (before WorldManager)
    LOGI("Creating AssetManager...");
    assetManager = std::make_unique<AssetManager>();
    if (!assetManager->initialize()) {
        LOGE("Failed to initialize AssetManager");
        return false;
    }
    LOGI("AssetManager initialized successfully");

    // BSA archives will be loaded after dataPath is set (via loadBSAArchives())

    // Phase 47: Sky & Weather System (sync: needed by the sky shader compile).
    initSkyWeatherSync();

    // #313: with a usable data path startup goes straight to the title screen
    // (matching launcher auto-skip), so the heavy LauncherScreen menu build is
    // a deferred job. Without usable data the launcher is the first screen and
    // is built synchronously.
    const bool hasUsableDataPath =
        !g_pendingDataPath.empty() &&
        std::ifstream(g_pendingDataPath + "/Oblivion.esm").good();
    if (hasUsableDataPath) {
        showLauncher = false;
        showTitleScreen = true;
        LOGI("InitSync: usable data path; launcher deferred, title screen sync");
    } else {
        initDeferredLauncherScreen();
        LOGI("InitSync: no usable data path; launcher screen built sync");
    }

        // Initialize Loading Screen (used during game data / world transitions)
        loadingScreen = std::make_unique<LoadingScreen>();
        loadingScreen->initialize(localizationManager.get(), textRenderer.get());
        loadingScreen->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("LoadingScreen initialized");

        // Initialize Title Screen
    titleScreen = std::make_unique<TitleScreen>();
    titleScreen->initialize(localizationManager.get(), textRenderer.get());
    // Auto-load Oblivion fonts for title screen
    loadUiFonts();
    LOGI("Oblivion fonts loaded for title screen");
#ifdef AUDIO_SYSTEM_ENABLED
    if (audioManager) {
        titleScreen->setAudioManager(audioManager.get());
    }
#endif

    LOGI("All game systems initialized");

    LOGI("initGameSystemsSync() completed");
    return true;
}

bool Renderer::initDeferredCoreManagers() {
    LOGI("InitDeferred core.gameManagers start");
    // Initialize NPC Manager (before WorldManager)
    LOGI("Creating NpcManager...");
    npcManager = std::make_unique<NpcManager>();
    if (!npcManager->initialize()) {
        LOGE("Failed to initialize NpcManager");
        return false;
    }
    LOGI("NpcManager initialized successfully");
    // Inject AssetManager so resolveNpcMeshPath can verify mesh existence and
    // fall back to a deployed head mesh instead of a permanent unresolved cache.
    npcManager->setAssetManager(assetManager.get());

    // Initialize World Manager
    LOGI("Creating WorldManager...");
    worldManager = std::make_unique<WorldManager>();
    LOGI("Calling WorldManager::initialize() with managers...");
    if (!worldManager->initialize(npcManager.get(), assetManager.get())) {
        LOGE("Failed to initialize WorldManager");
        return false;
    }
    LOGI("WorldManager initialized successfully");

    // Phase 66 P20: interior REFR -> WorldObject resolver
    LOGI("Creating ObjectPlacer...");
    objectPlacer = std::make_unique<ObjectPlacer>();
    if (!objectPlacer->initialize(assetManager.get())) {
        LOGE("Failed to initialize ObjectPlacer");
        return false;
    }
    LOGI("ObjectPlacer initialized successfully");

    // Connect WorldManager to DebugMenu's WorldViewer (deferred injection)
    if (debugMenu) {
        debugMenu->setWorldManager(worldManager.get());
    }

    // Initialize Quest Manager
    questManager = std::make_unique<QuestManager>();
    if (!questManager->initialize(worldManager->getNpcManager())) {
        LOGE("Failed to initialize QuestManager");
        return false;
    }

    // Initialize Spell Manager (before CombatManager)
    spellManager = std::make_unique<SpellManager>();
    if (!spellManager->initialize(worldManager->getNpcManager())) {
        LOGE("Failed to initialize SpellManager");
        return false;
    }

    // Initialize NavMesh Manager
    navMeshManager = std::make_unique<oblivion::NavMeshManager>();

    // Initialize AI Scheduler (Phase 35: Radiant AI)
    aiScheduler = std::make_unique<ai::AIScheduler>();

    // Initialize Combat Manager (with SpellManager)
    combatManager = std::make_unique<CombatManager>();
    if (!combatManager->initialize(worldManager.get(), worldManager->getNpcManager(),
                                   spellManager.get())) {
        LOGE("Failed to initialize CombatManager");
        return false;
    }

    // Initialize PlayerController (Phase 3+)
    playerController = std::make_unique<PlayerController>();
    if (!playerController->initialize(worldManager.get())) {
        LOGE("Failed to initialize PlayerController");
        return false;
    }
    LOGI("PlayerController initialized successfully");
    // CombatManager needs the Player for the NPC -> player damage path; it is
    // created inside the PlayerController constructor above.
    combatManager->setPlayer(playerController->getPlayer().get());

    // Phase 31: Initialize WorldLoader
    LOGI("Creating WorldLoader...");
    worldLoader = std::make_unique<WorldLoader>();
    worldLoader->init(assetManager.get(), nullptr);  // CollisionWorld will be set later if needed
    LOGI("WorldLoader initialized successfully");

    // Initialize Camera
    camera = std::make_unique<Camera>();
    LOGI("Camera initialized");

    // Initialize InventoryManager (Phase 3+)
    inventoryManager = std::make_unique<InventoryManager>();
    if (!inventoryManager->initialize()) {
        LOGE("Failed to initialize InventoryManager");
        return false;
    }
    LOGI("InventoryManager initialized successfully");

    // Initialize DialogueManager
    dialogueManager = std::make_unique<DialogueManager>();
    dialogueManager->setLocalizationManager(localizationManager.get());
    alchemySystem = std::make_unique<oblivion::AlchemySystem>();
    enchantingSystem = std::make_unique<game::EnchantingSystem>();
    LOGI("DialogueManager initialized successfully");

    // Initialize BookReader (JPWiki book bodies)
    bookReader = std::make_unique<oblivion::BookReader>();
    bookReader->setLocalizationManager(localizationManager.get());
    LOGI("BookReader initialized successfully");

    // Initialize QuestFlowController (JPWiki quest names)
    questFlowController = std::make_unique<QuestFlowController>();
    questFlowController->setLocalizationManager(localizationManager.get());
    LOGI("QuestFlowController initialized successfully");


    // Initialize AlchemySystem
    alchemySystem->initialize(nullptr);  // ESMManager will be set later
    LOGI("AlchemySystem initialized successfully");

    // Initialize EnchantingSystem
    enchantingSystem->initialize();
    LOGI("EnchantingSystem initialized successfully");

    // Initialize InventoryUI (Phase 3+)
    inventoryUI = std::make_unique<InventoryUI>();
    if (!inventoryUI->initialize(inventoryManager->getPlayerInventory(), textRenderer.get())) {
        LOGE("Failed to initialize InventoryUI");
        return false;
    }
    LOGI("InventoryUI initialized successfully");

    // Initialize Performance Monitor
    performanceMonitor = std::make_unique<PerformanceMonitor>();
    performanceMonitor->initialize();
    LOGI("PerformanceMonitor initialized");

    // Initialize Save Manager
    saveManager = std::make_unique<SaveManager>();
    if (!saveManager->initialize()) {
        LOGE("Failed to initialize SaveManager");
    } else {
        LOGI("SaveManager initialized");
        // List available saves
        auto saves = saveManager->getSaveSlots();
        LOGI("Found %zu save slots", saves.size());
        // Register system pointers for binary save
        if (playerController) saveManager->setPlayerController(playerController.get());
        if (inventoryManager) saveManager->setInventoryManager(inventoryManager.get());
        if (spellManager) saveManager->setSpellManager(spellManager.get());
        if (questManager) saveManager->setQuestManager(questManager.get());
        if (worldManager) saveManager->setWorldManager(worldManager.get());
        // Merchants are materialised lazily, so the save system needs the cache
        // to restore purses and stock into merchants created after a load.
        saveManager->setMerchantRegistry(&merchantCache);
    }

    // Autosave on cell transition (RE_EXE_REPORT §47.4). The original fires one
    // save when a door moves the player, gated on bSaveOnTravel, plus
    // bSaveOnInteriorExteriorSwitch when the move also crosses the
    // interior/exterior boundary.
    if (saveManager && worldManager) {
        if (DoorManager* doors = worldManager->getDoorManager()) {
            doors->setCellTransitionCallback(
                [this](bool interiorExteriorSwitch) {
                    if (!settingsManager) return;
                    const GameplaySettings& opts = settingsManager->gameplaySettings();
                    if (!opts.saveOnTravel) return;
                    if (interiorExteriorSwitch && !opts.saveOnInteriorExteriorSwitch) return;
                    saveManager->getAutoSave().triggerEventSave("travel");
                });
        }
    }

    return true;
}

bool Renderer::initDeferredUiPanelsA() {
    LOGI("InitDeferred ui.panelsA start");
    // Initialize Spell Selection Panel
    LOGI("Creating SpellSelectionPanel...");
    spellSelectionPanel = std::make_shared<SpellSelectionPanel>();
    if (!spellSelectionPanel->initialize()) {
        LOGE("Failed to initialize SpellSelectionPanel");
    } else {
        float panelW = screenWidth * 0.45f;
        float panelH = screenHeight * 0.60f;
        spellSelectionPanel->setPosition((screenWidth - panelW) * 0.5f, (screenHeight - panelH) * 0.5f);
        spellSelectionPanel->setSize(panelW, panelH);
        spellSelectionPanel->setTextRenderer(textRenderer.get());
        spellSelectionPanel->setVisible(false);
        spellSelectionPanel->setOnSpellSelected([this](std::shared_ptr<Spell> spell) {
            if (pendingAssignSlot >= 0 && pendingAssignSlot < QUICK_SLOT_COUNT) {
                // Assign to quick slot
                if (playerController && playerController->getPlayer()) {
                    playerController->getPlayer()->quickSlotSpells[pendingAssignSlot] = spell;
                }
                // Update button label to spell name
                if (quickSlotButtons[pendingAssignSlot]) {
                    std::string shortName = spell->nameJa.empty() ? spell->name : spell->nameJa;
                    if (shortName.size() > 4) shortName = shortName.substr(0, 4);
                    std::string btnLabel = "F" + std::to_string(pendingAssignSlot + 1) + "\n" + shortName;
                    quickSlotButtons[pendingAssignSlot]->setLabel(btnLabel);
                    // Color by school
                    glm::vec4 col = glm::vec4(0.4f, 0.2f, 0.6f, 0.8f); // default
                    switch (spell->school) {
                        case MagicSchool::DESTRUCTION:  col = glm::vec4(0.7f, 0.15f, 0.1f, 0.8f); break;
                        case MagicSchool::RESTORATION:  col = glm::vec4(0.1f, 0.6f, 0.25f, 0.8f); break;
                        case MagicSchool::CONJURATION:  col = glm::vec4(0.4f, 0.15f, 0.6f, 0.8f); break;
                        case MagicSchool::ALTERATION:   col = glm::vec4(0.1f, 0.5f, 0.7f, 0.8f); break;
                        case MagicSchool::ILLUSION:     col = glm::vec4(0.1f, 0.6f, 0.45f, 0.8f); break;
                        case MagicSchool::MYSTICISM:    col = glm::vec4(0.6f, 0.5f, 0.1f, 0.8f); break;
                        default: break;
                    }
                    quickSlotButtons[pendingAssignSlot]->setNormalColor(col);
                }
                LOGI("Assigned spell '%s' to quick slot %d", spell->name.c_str(), pendingAssignSlot + 1);
                pendingAssignSlot = -1;
            } else {
                selectedSpell = spell;
                LOGI("Spell selected: %s", spell->name.c_str());
            }
        });
        uiSystem->registerComponent(spellSelectionPanel, 200);
        LOGI("SpellSelectionPanel initialized successfully");
    }

    // Initialize Virtual Controller
    LOGI("Creating VirtualController...");
    virtualController = std::make_shared<VirtualController>();
    virtualController->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    if (!virtualController->initialize()) {
        LOGE("Failed to initialize VirtualController");
    } else {
        LOGI("VirtualController initialized successfully");
    }

    // Initialize HUD System
    LOGI("Creating HUD System...");
    hudRenderer = std::make_unique<HUDRenderer>();
    if (!hudRenderer->initialize(textRenderer.get(), uiSystem.get(),
                                  static_cast<int>(screenWidth), static_cast<int>(screenHeight))) {
        LOGE("Failed to initialize HUDRenderer");
    } else {
        LOGI("HUDRenderer initialized successfully");
    }

    hudCompass = std::make_unique<UIHudCompass>();
    if (!hudCompass->initialize(textRenderer.get(),
                                static_cast<int>(screenWidth), static_cast<int>(screenHeight))) {
        LOGE("Failed to initialize UIHudCompass");
    } else {
        LOGI("UIHudCompass initialized successfully");
    }

    hudStatusDisplay = std::make_unique<UIHudStatusDisplay>();
    if (!hudStatusDisplay->initialize(textRenderer.get(),
                                      static_cast<int>(screenWidth), static_cast<int>(screenHeight))) {
        LOGE("Failed to initialize UIHudStatusDisplay");
    } else {
        LOGI("UIHudStatusDisplay initialized successfully");
    }

    crosshair = std::make_unique<Crosshair>();
    crosshair->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    if (!crosshair->initialize()) {
        LOGE("Failed to initialize Crosshair");
    } else {
        LOGI("Crosshair initialized successfully");
    }

    targetInfo = std::make_unique<UITargetInfo>();
    if (!targetInfo->initialize(textRenderer.get(),
                                static_cast<int>(screenWidth), static_cast<int>(screenHeight))) {
        LOGE("Failed to initialize UITargetInfo");
    } else {
        LOGI("UITargetInfo initialized successfully");
    }

    activeEffects = std::make_unique<UIActiveEffects>();
    if (!activeEffects->initialize(textRenderer.get(),
                                   static_cast<int>(screenWidth), static_cast<int>(screenHeight))) {
        LOGE("Failed to initialize UIActiveEffects");
    } else {
        LOGI("UIActiveEffects initialized successfully");
    }

    dialogueUI = std::make_unique<UIDialogue>();
    if (!dialogueUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UIDialogue");
    } else {
        dialogueUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UIDialogue initialized successfully");
    }

    bookReaderUI = std::make_unique<UIBookReader>();
    if (!bookReaderUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UIBookReader");
    } else {
        bookReaderUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        // <IMG> width from the DDS header only, no decode (#271). The resolver
        // runs when a book opens; a missing texture falls back to the token
        // placeholder width and reports the per-book count inside UIBookReader.
        bookReaderUI->setImageSizeResolver(
            [this](const std::string& src, uint32_t& width, uint32_t& height) {
                if (!assetManager) return false;
                // Vanilla srcs are Book/-relative; the archives store them under
                // textures/menus80/book/ (#273). Try the mapping first, then the
                // raw spelling for mods that already use a full path.
                std::vector<uint8_t> data;
                const std::string mapped = oblivion::bookImageArchivePath(src);
                if (!mapped.empty()) {
                    data = assetManager->loadFileData(mapped);
                }
                if (data.empty() && mapped != src) {
                    data = assetManager->loadFileData(src);
                }
                oblivion::DdsDimensions dims;
                if (!oblivion::readDdsDimensions(data.data(), data.size(), dims)) {
                    return false;
                }
                width = dims.width;
                height = dims.height;
                return true;
            });
        bookReaderUI->setImageTextureResolver(oblivion::makeBookImageTextureResolver(
            [this] { return assetManager.get(); }));
        // #261 1b: wrapwidth and base font are evaluated from the shipped
        // menus/book_menu.xml (loose or BSA) through the menu XML evaluator.
        bookReaderUI->setMenuXmlLoader([this](std::string& xmlOut) {
            if (!assetManager) return false;
            const std::vector<uint8_t> data =
                assetManager->loadFileData("menus/book_menu.xml");
            if (data.empty()) return false;
            xmlOut.assign(reinterpret_cast<const char*>(data.data()), data.size());
            return true;
        });
        LOGI("UIBookReader initialized successfully");
    }

    return true;
}

bool Renderer::initDeferredUiPanelsB() {
    LOGI("InitDeferred ui.panelsB start");
    // Initialize Container Menu (Phase 9 / p68)
    LOGI("Creating ContainerMenu...");
    containerMenuUI = std::make_unique<UIContainerMenu>();
    if (!containerMenuUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UIContainerMenu");
    } else {
        containerMenuUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UIContainerMenu initialized successfully");
    }

    // Initialize Shop Menu (Phase 11 / p68)
    LOGI("Creating ShopMenu...");
    shopUI = std::make_unique<UIShop>();
    if (!shopUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UIShop");
    } else {
        shopUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UIShop initialized successfully");
    }

    // Initialize Sleep/Wait Menu (Phase 9)
    LOGI("Creating SleepWaitMenu...");
    sleepWaitMenuUI = std::make_unique<UISleepWaitMenu>();
    if (!sleepWaitMenuUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UISleepWaitMenu");
    } else {
        sleepWaitMenuUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
            // Wire autosave on sleep/wait confirm, gated on bSaveOnRest / bSaveOnWait
            // (RE §47.4: original autosave fires on SleepWaitMenu confirm).
            sleepWaitMenuUI->setOnConfirmCallback(
                [this]() {
                    if (!saveManager || !settingsManager) return;
                    const GameplaySettings& opts = settingsManager->gameplaySettings();
                    if (sleepWaitMenuUI->isSleepMode()) {
                        if (!opts.saveOnRest) return;
                        saveManager->getAutoSave().triggerEventSave("rest");
                    } else {
                        if (!opts.saveOnWait) return;
                        saveManager->getAutoSave().triggerEventSave("wait");
                    }
                });
            LOGI("UISleepWaitMenu initialized successfully");
        }

    // Initialize Level Up Menu (Phase 9)
    LOGI("Creating LevelUpMenu...");
    levelUpMenuUI = std::make_unique<UILevelUpMenu>();
    if (!levelUpMenuUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UILevelUpMenu");
    } else {
        levelUpMenuUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UILevelUpMenu initialized successfully");
    }

    // Initialize Quick Keys Menu (Phase 9)
    LOGI("Creating QuickKeysMenu...");
    quickKeysMenuUI = std::make_unique<UIQuickKeysMenu>();
    if (!quickKeysMenuUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UIQuickKeysMenu");
    } else {
        quickKeysMenuUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        LOGI("UIQuickKeysMenu initialized successfully");
    }

    // Initialize Fast Travel Controller (Phase 9)
    LOGI("Creating FastTravelController...");
    fastTravelController = std::make_unique<FastTravelController>();
    LOGI("FastTravelController created");

    // Initialize Character Creation UI (wired after title screen init)
    LOGI("Creating CharacterCreation...");
    characterCreationUI = std::make_unique<UICharacterCreation>();
    if (!characterCreationUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UICharacterCreation");
    } else {
        characterCreationUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        if (assetManager) {
            characterCreationUI->setESMManager(&assetManager->getEsmManager());
        } else {
            LOGW("CharacterCreation: AssetManager is not ready; ESM will be wired before New Game");
        }
        characterCreationUI->setOnConfirm([this](const CharacterStatus& character) {
            chargenUi_ = ChargenUi::None;
            // Rename player, apply stats
            if (playerController && playerController->getPlayer()) {
                Player* player = playerController->getPlayer().get();
                player->name = character.name.empty() ? "Adventurer" : character.name;
                LOGI("Character creation applied: name='%s'", player->name.c_str());
                player->raceFormID = character.raceFormID;
                LOGI("Character creation applied: race formID=0x%08X",
                     player->raceFormID);
                player->maxHealth = character.maxHealth;
                player->health = character.currentHealth;
                player->maxMagicka = character.maxMana;
                player->magicka = character.currentMana;
                player->maxStamina = character.maxStamina;
                player->stamina = character.stamina;
                player->playerLevel = 1;
                // Apply attributes
                for (const auto& [key, val] : character.attributes) {
                    if (key == "Strength") player->attributes.Strength = static_cast<int>(val);
                    else if (key == "Intelligence") player->attributes.Intelligence = static_cast<int>(val);
                    else if (key == "Willpower") player->attributes.Willpower = static_cast<int>(val);
                    else if (key == "Agility") player->attributes.Agility = static_cast<int>(val);
                    else if (key == "Speed") player->attributes.Speed = static_cast<int>(val);
                    else if (key == "Endurance") player->attributes.Endurance = static_cast<int>(val);
                    else if (key == "Personality") player->attributes.Personality = static_cast<int>(val);
                    else if (key == "Luck") player->attributes.Luck = static_cast<int>(val);
                }
                // Apply skills. Player::Skills carries one int per canonical
                // skill (AV indices 0x0c..0x20, RE_EXE_REPORT 46.1); each
                // creation-screen name binds explicitly to its field below.
                struct SkillBinding { const char* name; int Player::Skills::* field; };
                static constexpr SkillBinding kSkillBindings[] = {
                    {"Armorer", &Player::Skills::Armorer},
                    {"Athletics", &Player::Skills::Athletics},
                    {"Blade", &Player::Skills::Blade},
                    {"Block", &Player::Skills::Block},
                    {"Blunt", &Player::Skills::Blunt},
                    {"Hand-to-Hand", &Player::Skills::HandToHand},
                    {"Heavy Armor", &Player::Skills::HeavyArmor},
                    {"Alchemy", &Player::Skills::Alchemy},
                    {"Alteration", &Player::Skills::Alteration},
                    {"Conjuration", &Player::Skills::Conjuration},
                    {"Destruction", &Player::Skills::Destruction},
                    {"Illusion", &Player::Skills::Illusion},
                    {"Mysticism", &Player::Skills::Mysticism},
                    {"Restoration", &Player::Skills::Restoration},
                    {"Acrobatics", &Player::Skills::Acrobatics},
                    {"Light Armor", &Player::Skills::LightArmor},
                    {"Marksman", &Player::Skills::Marksman},
                    {"Mercantile", &Player::Skills::Mercantile},
                    {"Security", &Player::Skills::Security},
                    {"Sneak", &Player::Skills::Sneak},
                    {"Speechcraft", &Player::Skills::Speechcraft},
                };
                int skillsBound = 0;
                for (const auto& binding : kSkillBindings) {
                    auto it = character.skills.find(binding.name);
                    if (it != character.skills.end()) {
                        player->skills.*(binding.field) = static_cast<int>(it->second);
                        ++skillsBound;
                    }
                }
                LOGI("Character creation applied: skills -> player (%d/21, Blade=%d Speechcraft=%d)",
                     skillsBound, player->skills.Blade, player->skills.Speechcraft);
            }
            // Start game
            startGame();
        });
        characterCreationUI->setOnNameRejected([this]() {
            // RE v370: the original's Done band notifies sNoNameCharacter
            // and returns without the success tail, so the panel stays open
            // behind the message box.
            const char* body =
                oblivion::gmst::getStringLive("sNoNameCharacter");
            const std::string ok = localizationManager
                ? localizationManager->getGameSetting("sOk", "Ok")
                : std::string("Ok");
            showMessage(body[0] != '\0' ? body
                                        : "You must first enter a valid name.",
                        {ok}, nullptr);
        });
        LOGI("UICharacterCreation initialized successfully");
    }

    return true;
}

bool Renderer::initDeferredDebugUi() {
    LOGI("InitDeferred ui.debug start");
    // Initialize Debug HUD
    LOGI("Creating DebugHUD...");
    debugHUD = std::make_unique<DebugHUD>();
    if (!debugHUD->initialize(textRenderer.get(), nullptr, this)) {
        LOGE("Failed to initialize DebugHUD");
        return false;
    }
    LOGI("DebugHUD initialized successfully");

    // Initialize Game Console
    LOGI("Creating GameConsole...");
    gameConsole = std::make_unique<GameConsole>();
    if (!gameConsole->initialize(textRenderer.get())) {
        LOGE("Failed to initialize GameConsole");
        return false;
    }
    LOGI("GameConsole initialized successfully");

    // Initialize DebugMenu
    debugMenu = std::make_unique<DebugMenu>();
    if (!debugMenu->initialize(textRenderer.get(), gameConsole.get())) {
        LOGE("Failed to initialize DebugMenu");
        return false;
    }
    debugMenu->setScreenSize(screenWidth, screenHeight);
    debugMenu->setOnStartGame([this]() { startGame(); });
    if (worldManager) debugMenu->setWorldManager(worldManager.get());
    LOGI("DebugMenu initialized successfully");

    // Initialize unified DebugSystem (gesture-based toggling)
    DebugSystem::getInstance().initialize(debugHUD.get(), debugMenu.get(), gameConsole.get());
    LOGI("DebugSystem initialized successfully");

    return true;
}

bool Renderer::initDeferredConsoleRefsAndDebugTools() {
    LOGI("InitDeferred console.refs.debugTools start");
    // Connect GameConsole to game systems via GameSystemRefs
    GameConsole::GameSystemRefs refs;
    refs.getPlayerPos = [this]() -> glm::vec3 {
        if (playerController && playerController->getPlayer()) return playerController->getPlayer()->position;
        return glm::vec3(0.0f, 0.0f, 0.0f);
    };
    refs.setPlayerPos = [this](float x, float y, float z) {
        if (playerController) playerController->setPosition(glm::vec3(x, y, z));
    };
    refs.setHealth = [this](float h) {
        if (playerController && playerController->getPlayer()) playerController->getPlayer()->health = h;
    };
    refs.setMaxHealth = [this](float h) {
        if (playerController && playerController->getPlayer()) playerController->getPlayer()->maxHealth = h;
    };
    refs.setMana = [](float m) {
        (void)m;
        // Magicka not implemented in Player struct yet
    };
    refs.setStamina = [this](float s) {
        if (playerController && playerController->getPlayer()) playerController->getPlayer()->stamina = s;
    };
    refs.setLevel = [this](int l) {
        if (playerController && playerController->getPlayer()) playerController->getPlayer()->setLevel(static_cast<uint32_t>(l));
    };
    refs.addExperience = [this](float xp) {
        if (playerController && playerController->getPlayer()) playerController->getPlayer()->addExperience(xp);
    };
    refs.setSkill = [this](const std::string& name, int level) {
        if (playerController && playerController->getPlayer()) {
            auto& skills = playerController->getPlayer()->skills;
            // All 21 skills of the canonical actor-value table (RE_EXE_REPORT §46).
            if (name == "Armorer") skills.Armorer = level;
            else if (name == "Athletics") skills.Athletics = level;
            else if (name == "Blade") skills.Blade = level;
            else if (name == "Block") skills.Block = level;
            else if (name == "Blunt") skills.Blunt = level;
            else if (name == "HandToHand") skills.HandToHand = level;
            else if (name == "HeavyArmor") skills.HeavyArmor = level;
            else if (name == "Alchemy") skills.Alchemy = level;
            else if (name == "Alteration") skills.Alteration = level;
            else if (name == "Conjuration") skills.Conjuration = level;
            else if (name == "Destruction") skills.Destruction = level;
            else if (name == "Illusion") skills.Illusion = level;
            else if (name == "Mysticism") skills.Mysticism = level;
            else if (name == "Restoration") skills.Restoration = level;
            else if (name == "Acrobatics") skills.Acrobatics = level;
            else if (name == "LightArmor") skills.LightArmor = level;
            else if (name == "Marksman") skills.Marksman = level;
            else if (name == "Mercantile") skills.Mercantile = level;
            else if (name == "Security") skills.Security = level;
            else if (name == "Sneak") skills.Sneak = level;
            else if (name == "Speechcraft") skills.Speechcraft = level;
        }
    };
    refs.setAttribute = [this](const std::string& name, int val) {
        if (playerController && playerController->getPlayer()) {
            auto& attrs = playerController->getPlayer()->attributes;
            if (name == "Strength") attrs.Strength = val;
            else if (name == "Intelligence") attrs.Intelligence = val;
            else if (name == "Willpower") attrs.Willpower = val;
            else if (name == "Agility") attrs.Agility = val;
            else if (name == "Speed") attrs.Speed = val;
            else if (name == "Endurance") attrs.Endurance = val;
            else if (name == "Personality") attrs.Personality = val;
            else if (name == "Luck") attrs.Luck = val;
        }
    };
    refs.maxAllSkills = [this]() {
        if (playerController && playerController->getPlayer()) playerController->getPlayer()->maxOutAllSkills();
    };
    refs.resetPlayerStats = [this]() {
        if (playerController && playerController->getPlayer()) playerController->getPlayer()->resetSkills();
    };
    refs.getPlayerStats = [this]() -> std::string {
        if (playerController && playerController->getPlayer()) {
            auto p = playerController->getPlayer();
            return "HP:" + std::to_string(static_cast<int>(p->health)) + "/" + std::to_string(static_cast<int>(p->maxHealth))
                + " STA:" + std::to_string(static_cast<int>(p->stamina))
                + " LV:" + std::to_string(p->playerLevel);
        }
        return "No player";
    };
    refs.attackNearest = [this]() {
        if (combatManager && playerController && playerController->getPlayer()) {
            auto enemy = combatManager->findNearestEnemyToPlayer(playerController->getPlayer()->position);
            if (enemy) {
                combatManager->playerAttack(1, enemy->npcId, 0);
            }
        }
    };
    refs.blockAction = []() {
        // Block handled by combat system
    };
    refs.dodgeAction = []() {
        // Dodge handled by combat system
    };
    refs.applyDamageToNpc = [this](uint32_t npcId, float dmg) {
        if (combatManager) {
            auto npc = npcManager ? npcManager->getNPC(npcId) : nullptr;
            if (npc) combatManager->applyDamage(npc, dmg);
        }
    };
    refs.killNpc = [this](uint32_t npcId) {
        if (combatManager && npcManager) {
            auto npc = npcManager->getNPC(npcId);
            if (npc) combatManager->applyDamage(npc, npc->status.currentHealth);
        }
    };
    refs.resurrectNpc = [this](uint32_t npcId) {
        if (npcManager) {
            auto npc = npcManager->getNPC(npcId);
            if (npc) npc->status.currentHealth = npc->status.maxHealth;
        }
    };
    refs.killAllNpcs = [this]() {
        if (combatManager && playerController && playerController->getPlayer()) {
            for (int i = 0; i < 100; ++i) {
                auto enemy = combatManager->findNearestEnemyToPlayer(playerController->getPlayer()->position, 1000.0f);
                if (enemy) {
                    combatManager->applyDamage(enemy, enemy->status.currentHealth);
                } else {
                    break;
                }
            }
        }
    };
    refs.toggleCombatDebug = []() {
        // Combat debug not implemented yet
    };
    // #304: the console additem/equip/unequip path feeds the same
    // InventoryGrid/ItemFactory/EquipmentManager stack as UIInventoryPanel,
    // unlike the legacy InventoryManager path used by the other console
    // inventory commands. ESM ARMO records are registered in ItemFactory by
    // loadArmorsFromESM, so equip resolves the item there and adds it to the
    // grid when absent before running the equip core routine.
    refs.addItem = [this](uint32_t id, uint32_t qty) {
        if (inventoryManager) {
            Item item;
            item.itemId = id;
            item.name = "DebugItem_" + std::to_string(id);
            inventoryManager->playerAddItem(item, qty);
        }
        if (inventoryGrid) {
            const inventory::Item resolved =
                inventory::ItemFactory::getInstance().createItem(id, qty);
            if (resolved.id != 0) {
                inventoryGrid->addItem(resolved, qty);
                if (uiInventoryPanel) uiInventoryPanel->invalidateRows();
            }
        }
    };
    refs.removeItem = [this](uint32_t id, uint32_t qty) {
        if (inventoryManager) inventoryManager->playerRemoveItem(id, qty);
    };
    refs.equipItem = [this](uint32_t id) -> bool {
        if (!equipmentManager || !inventoryGrid) return false;
        inventory::Item item =
            inventory::ItemFactory::getInstance().createItem(id, 1);
        int existing = -1;
        if (item.id != 0) {
            existing = inventoryGrid->findFirstSlot(id);
            if (existing >= 0) {
                item = inventoryGrid->getSlot(static_cast<uint32_t>(existing)).item;
            }
        }
        const char* reason = nullptr;
        const bool ok = inventory::consoleEquipItem(
            item, existing >= 0,
            [this](const inventory::Item& itemToAdd) {
                return inventoryGrid->addItem(itemToAdd, 1);
            },
            *equipmentManager, &reason);
        if (!ok) {
            LOGI("console equip failed: id=%u reason=%s", id,
                 reason ? reason : "unknown item");
            return false;
        }
        if (uiInventoryPanel) uiInventoryPanel->invalidateRows();
        return true;
    };
    refs.unequipItem = [this](uint32_t slotIndex) -> bool {
        if (!equipmentManager) return false;
        if (slotIndex >= inventory::EquipmentManager::SLOT_COUNT) return false;
        // Console unequip takes a raw slot index; map it explicitly to the
        // global biped EquipSlot (slot == bit index, v926/v1008).
        return equipmentManager->unequip(
            static_cast<inventory::EquipSlot>(slotIndex));
    };
    refs.listInventory = []() -> std::string {
        return "Inventory items";
    };
    refs.clearInventory = []() {
        // Clear inventory not implemented yet
    };
    refs.setCarryWeight = [](float w) {
        (void)w;
        // Set carry weight not implemented yet
    };
    refs.learnSpell = [](uint32_t id) {
        (void)id;
        // Learn spell not directly available
    };
    refs.castSpellOnTarget = [this](uint32_t spellId, uint32_t targetId) {
        // Route through the player path: castSpell() resolves casterId 1 as an
        // NpcManager id (1000-based) and always failed. targetId 0 self-casts.
        if (!spellManager || !playerController) return;
        auto player = playerController->getPlayer();
        if (!player) return;
        bool ok = spellManager->castPlayerSpell(player.get(), spellId, targetId);
        LOGI("console castspell %u -> %u: %s", spellId, targetId, ok ? "ok" : "failed");
    };
    refs.equipSpell = [this](uint32_t id) {
        // Same dead path as castSpellOnTarget: npc id 1 does not exist.
        // Equip on the player instead (same pattern as quest teaching above).
        if (!playerController) return;
        auto player = playerController->getPlayer();
        if (!player) return;
        if (std::find(player->knownSpells.begin(), player->knownSpells.end(), id) ==
            player->knownSpells.end()) {
            player->knownSpells.push_back(id);
        }
        if (std::find(player->equippedSpells.begin(), player->equippedSpells.end(), id) ==
            player->equippedSpells.end()) {
            player->equippedSpells.push_back(id);
        }
        LOGI("console equipspell %u on player (known=%zu equipped=%zu)", id,
             player->knownSpells.size(), player->equippedSpells.size());
    };
    refs.listSpells = []() -> std::string {
        return "Spells available";
    };
    refs.clearSpells = [this]() { if (playerController && playerController->getPlayer()) { auto& p = *playerController->getPlayer(); LOGI("console clearspells: known=%zu equipped=%zu", p.knownSpells.size(), p.equippedSpells.size()); p.knownSpells.clear(); p.equippedSpells.clear(); } };
    refs.resolveAsset = [this](const std::string& path) -> std::string {
        return assetManager ? assetManager->describeAsset(path) : std::string("AssetManager not available");
    };
    refs.createSpell = [this](const std::string& name, float dmg, float cost) {
        if (spellManager) spellManager->createSpell(name, name, MagicSchool::DESTRUCTION, cost, dmg);
    };
    refs.acceptQuest = [this](uint32_t id) {
        if (questManager) questManager->acceptQuest(id);
    };
    refs.completeQuest = [this](uint32_t id) {
        if (questManager) questManager->completeQuest(id);
    };
    refs.failQuest = [this](uint32_t id) {
        if (questManager) questManager->failQuest(id);
    };
    refs.listQuests = [this]() -> std::string {
        if (questManager) {
            auto quests = questManager->getActiveQuests();
            return "Active quests: " + std::to_string(quests.size());
        }
        return "No quests";
    };
    refs.updateObjective = [this](uint32_t qid, uint32_t obj, uint32_t prog) {
        if (questManager) questManager->updateObjectiveProgress(qid, obj, prog);
    };
    refs.spawnNpcAt = [this](const std::string& name, float x, float y, float z) -> uint32_t {
        if (npcManager) {
            auto npc = npcManager->createNPC(name, glm::vec3(x, y, z));
            if (npc) return npc->npcId;
        }
        return 0;
    };
    refs.setNpcAiState = [this](uint32_t id, const std::string& state) -> bool {
        if (!npcManager) return false;
        auto npc = npcManager->getNPC(id);
        if (!npc) return false;
        return npc->setAIStateByName(state);
    };
    refs.setNpcAggression = [this](uint32_t id, float val) {
        if (!npcManager) return;
        auto npc = npcManager->getNPC(id);
        if (!npc) return;
        // Aggression >= 50 marks the NPC hostile to the player; the combat
        // loop in CombatManager::update() then runs its attacks (slice: no
        // approach yet, ESM AIDT wiring is future work).
        npc->hostileToPlayer = val >= 50.0f;
        LOGI("NPC %u hostileToPlayer=%d (aggression %.0f)",
             id, npc->hostileToPlayer ? 1 : 0, val);
    };
    refs.calmNpc = [this](uint32_t id) {
        if (!npcManager) return;
        auto npc = npcManager->getNPC(id);
        if (npc) npc->hostileToPlayer = false;
    };
    refs.listNpcs = [this]() -> std::string {
        if (npcManager) return "NPCs: " + std::to_string(npcManager->getNPCCount());
        return "No NPCs";
    };
    refs.listNearbyNpcs = [this]() -> std::string {
        if (npcManager && playerController && playerController->getPlayer()) {
            auto npcs = npcManager->getNPCsInArea(playerController->getPlayer()->position, 30.0f);
            return "Nearby: " + std::to_string(npcs.size());
        }
        return "No nearby NPCs";
    };
    refs.startDialogueWith = [this](uint32_t id) {
            return openDialogueWithNpc(id);
        };
        refs.startDialogueWithNearest = [this]() {
            return openDialogueWithNearestNpc();
        };
        refs.runVoiceTest = [this]() -> std::string {
            return runVoiceTest();
        };
        refs.selectDialogueTopic = [this](int t) {
            if (dialogueUI) {
                dialogueUI->selectTopic(t);
            }
        };
        refs.selectDialogueChoice = [](int c) {
            (void)c;
            // Choice selection is handled through the UIDialogue touch path.
        };
        refs.endDialogue = [this]() {
            closeDialogue();
        };
        // Verification-only v1015 console command; the original console has
        // no dialogueai command (port addition, documented in the commit).
        refs.dialogueAiCommand = [](const std::string& cmd) -> std::string {
            return oblivion::dialogue::runDialogueAiVerificationConsole(cmd);
        };
    refs.openBook = [this](uint32_t formID) -> bool {
        return openBook(formID);
    };
    refs.closeBook = [this]() {
        closeBook();
    };
    refs.listBooks = [this]() -> std::string {
        if (!assetManager) return "AssetManager not available";
        const auto& books = assetManager->getEsmManager().getAllBooks();
        if (books.empty()) return "No books loaded";
        std::string out = "Books: " + std::to_string(books.size()) + "\n";
        const size_t limit = std::min<size_t>(books.size(), 20);
        for (size_t i = 0; i < limit; ++i) {
            char id[9];
            std::snprintf(id, sizeof(id), "%08x", books[i].formID);
            out += "  0x" + std::string(id) + " '" + books[i].fullName + "'\n";
        }
        if (books.size() > limit) {
            out += "  ... " + std::to_string(books.size() - limit) + " more\n";
        }
        return out;
    };
    refs.setWeather = [this](const std::string& w) {
        // Phase 66 P19: this was also a no-op stub, so "setweather storm" did
        // nothing at all. Apply it instantly rather than ramping, so a debug
        // A/B screenshot shows the new sky on the next frame.
        if (!skyWeatherSystem) return;
        const engine::WeatherType type = engine::SkyWeatherSystem::weatherTypeFromName(w);
        if (type == engine::WeatherType::COUNT) return;
        skyWeatherSystem->setWeatherImmediate(type);
    };
    refs.setTimeScale = [this](float s) {
        // Phase 66 P19: this was a no-op stub, so the console's "settimescale"
        // reported success while the 30x clock kept running unchanged.
        // Drive the sky clock and the AI scheduler clock together so the
        // AI day/night packages stay in sync with the rendered sky.
        if (skyWeatherSystem) skyWeatherSystem->setTimeScale(s);
        if (aiScheduler) aiScheduler->setTimeScale(s);
    };
    refs.setTimeOfDay = [this](float h) {
        // Phase 66 P19: "settime" was also a no-op stub, which left every
        // day/night measurement waiting for the clock to drift into place and made
        // P19 impossible to verify. Drive the sky clock and the world clock
        // together so the gamestate report and the rendered sky agree.
        if (skyWeatherSystem) skyWeatherSystem->setGameTime(h);
        if (worldManager) worldManager->setTimeOfDay(h);
    };
    refs.loadCell = [this](int32_t x, int32_t y) {
        if (worldManager) worldManager->loadCell(x, y);
    };
    refs.getWorldInfo = [this]() -> std::string {
        // Phase 66 P16: one line that answers "where is the game right now?".
        // Every device-verification mistake so far (P15 especially) came from
        // not knowing whether the world was even being drawn, so this is the
        // first thing any measurement should read. The format itself lives in
        // GameStateReport so a host test can pin it without a device.
        GameStateReport::Snapshot snapshot;
        snapshot.phase = showLauncher ? GameStateReport::Phase::Launcher
                                      : (showTitleScreen ? GameStateReport::Phase::Title
                                                         : GameStateReport::Phase::Playing);
        if (!worldManager) return GameStateReport::format(snapshot);
        snapshot.worldAvailable = true;

        const bool indoors = worldManager->isPlayerIndoors();
        snapshot.space = indoors ? GameStateReport::Space::Interior
                                 : GameStateReport::Space::Exterior;

        if (auto cell = worldManager->getCurrentCell()) {
            snapshot.hasCell = true;
            snapshot.cellName = cell->cellName;
            snapshot.editorID = cell->editorID;
            snapshot.cellFormID = cell->tesFormID;
            snapshot.gridX = cell->cellX;
            snapshot.gridY = cell->cellY;
        }

        snapshot.activeCells = worldManager->getActiveCells().size();
        snapshot.cachedCells = worldManager->getCacheSize();
        snapshot.terrainCells = worldManager->countExteriorCellsWithTerrain();
        // Report the clock that actually drives the sun. The sky system owns it
        // (it is the only one with a time scale and a sunrise/sunset curve);
        // WorldManager's separate counter ran at a different rate, so the report
        // disagreed with the sky the player was looking at.
        snapshot.timeOfDay = skyWeatherSystem ? skyWeatherSystem->getGameTime()
                                              : worldManager->getTimeOfDay();
        snapshot.day = skyWeatherSystem ? skyWeatherSystem->getDayCount()
                                        : worldManager->getDayCount();

        if (playerController) {
            const glm::vec3 pos = playerController->getPlayerPosition();
            snapshot.hasPlayerPosition = true;
            snapshot.playerX = pos.x;
            snapshot.playerY = pos.y;
            snapshot.playerZ = pos.z;
        }

        return GameStateReport::format(snapshot);
    };
    // Phase 66: Map debug callbacks
    refs.teleportTo = [this](float x, float y, float z) {
        if (playerController) {
            playerController->setPosition(glm::vec3(x, y, z));
            LOGI("Teleported to (%.1f, %.1f, %.1f)", x, y, z);
        }
    };
    refs.getPlayerPosition = [this]() -> std::string {
        if (!playerController) return "Player controller not available";
        glm::vec3 pos = playerController->getPlayerPosition();
        return "Player Pos: X=" + std::to_string((int)pos.x) +
               " Y=" + std::to_string((int)pos.y) +
               " Z=" + std::to_string((int)pos.z);
    };
    refs.movePlayerRelative = [this](float dx, float dz) {
        if (playerController) {
            glm::vec3 pos = playerController->getPlayerPosition();
            playerController->setPosition(glm::vec3(pos.x + dx, pos.y, pos.z + dz));
        }
    };
    refs.listNearbyCells = [this]() -> std::string {
        if (!playerController) return "Player controller not available";
        glm::vec3 pos = playerController->getPlayerPosition();
        int cx = (int)(pos.x / 4096.0f);
        int cz = (int)(pos.z / 4096.0f);
        std::string result = "=== Nearby Cells ===\n";
        result += "Current: (" + std::to_string(cx) + ", " + std::to_string(cz) + ")\n";
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                result += "  (" + std::to_string(cx+dx) + ", " + std::to_string(cz+dy) + ")";
                if (dx == 0 && dy == 0) result += " [CURRENT]";
                result += "\n";
            }
        }
        return result;
    };
    refs.teleportToCell = [this](int32_t cx, int32_t cz) {
        float x = cx * 4096.0f + 2048.0f;
        float z = cz * 4096.0f + 2048.0f;
        if (playerController) {
            playerController->setPosition(glm::vec3(x, 0.0f, z));
            LOGI("Teleported to cell (%d, %d)", cx, cz);
        }
        if (worldManager) worldManager->loadCell(cx, cz);
    };
    refs.teleportToInterior = [this](const std::string& query) -> std::string {
        if (!worldManager) return "World manager not available";
        const oblivion::ESMManager* esm = assetManager ? &assetManager->getEsmManager() : nullptr;
        if (!esm) return "ESM manager not available";

        // Pick the first interior cell whose editorID or full name contains the
        // query (case-insensitive). An empty query takes the first interior cell
        // in the ESM, which is enough to exercise the interior render paths.
        std::string needle = query;
        for (char& c : needle) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));

        const oblivion::CellData* chosen = nullptr;
        for (const auto& cell : esm->getAllCells()) {
            if (cell.isExterior) continue;
            if (needle.empty()) { chosen = &cell; break; }
            std::string hay = cell.editorID + " " + cell.fullName;
            for (char& c : hay) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            if (hay.find(needle) != std::string::npos) { chosen = &cell; break; }
        }
        if (!chosen) {
            return query.empty() ? "No interior cells in the ESM"
                                 : "No interior cell matching '" + query + "'";
        }

        // Park the player at the cell origin. REFR positions are cell relative,
        // but the origin is not necessarily inside the room, so this is only a
        // provisional anchor: ensureInteriorObjectsPlaced() moves the player onto
        // the placed geometry as soon as it exists. Set the position before
        // entering so the exterior cell at world (0,0) never becomes current.
        if (playerController) playerController->setPosition(glm::vec3(0.0f, 0.0f, 0.0f));
        worldManager->setPlayerPosition(glm::vec3(0.0f, 0.0f, 0.0f));

        auto cell = worldManager->enterInteriorCell(chosen->formID, chosen->editorID,
                                                    chosen->fullName);
        if (!cell) return "Failed to enter interior cell";

        const size_t placed = ensureInteriorObjectsPlaced();

        return "Entered interior: " + cell->cellName + " (0x" +
               std::to_string(chosen->formID) + ", " + std::to_string(placed) +
               " objects)";
    };
    refs.teleportToExterior = [this]() -> std::string {
        if (!worldManager) return "World manager not available";
        if (!worldManager->isPlayerIndoors()) return "Not inside an interior cell";
        const std::string left = worldManager->getCurrentCell()
                                     ? worldManager->getCurrentCell()->cellName
                                     : std::string("interior");
        if (!worldManager->leaveInteriorCell()) return "Failed to leave interior cell";
        return "Left interior: " + left;
    };

    // Phase 67: Performance monitoring callbacks
    refs.getPerformanceStats = [this]() -> std::string {
        if (!performanceMonitor) return "Performance monitor not available";
        auto metrics = performanceMonitor->getMetrics();
        std::string result = "=== Performance Stats ===\n";
        result += "FPS: " + std::to_string((int)metrics.frameMetrics.fps) + "\n";
        result += "Frame Time: " + std::to_string(metrics.frameMetrics.frameTime) + " ms\n";
        result += "CPU Time: " + std::to_string(metrics.frameMetrics.cpuTime) + " ms\n";
        result += "Render Time: " + std::to_string(metrics.frameMetrics.renderTime) + " ms\n";
        result += "Update Time: " + std::to_string(metrics.frameMetrics.updateTime) + " ms\n";
        result += "Dropped Frames: " + std::to_string(metrics.frameMetrics.droppedFrames) + "\n";
        result += "Total Frames: " + std::to_string(metrics.totalFrames) + "\n";
        return result;
    };
    refs.getDetailedPerformance = [this]() -> std::string {
        if (!performanceMonitor) return "Performance monitor not available";
        auto metrics = performanceMonitor->getMetrics();
        std::string result = "=== Detailed Performance ===\n";
        result += "Current FPS: " + std::to_string((int)metrics.frameMetrics.fps) + "\n";
        result += "Avg Frame Time: " + std::to_string(metrics.avgFrameTime) + " ms\n";
        result += "Min Frame Time: " + std::to_string(metrics.minFrameTime) + " ms\n";
        result += "Max Frame Time: " + std::to_string(metrics.maxFrameTime) + " ms\n";
        result += "CPU Usage: " + std::to_string(metrics.cpuUsagePercent) + "%\n";
        result += "\n--- Memory ---\n";
        result += "Heap Size: " + std::to_string(metrics.memoryMetrics.heapSize / 1024 / 1024) + " MB\n";
        result += "Heap Used: " + std::to_string(metrics.memoryMetrics.heapUsed / 1024 / 1024) + " MB\n";
        result += "Heap Free: " + std::to_string(metrics.memoryMetrics.heapFree / 1024 / 1024) + " MB\n";
        result += "Usage: " + std::to_string(metrics.memoryMetrics.heapPercentage) + "%\n";
        result += "Peak Memory: " + std::to_string(metrics.memoryMetrics.peakMemory / 1024 / 1024) + " MB\n";
        return result;
    };
    refs.resetPerformanceStats = []() {
        // Performance stats reset not implemented yet
        LOGI("Performance stats reset requested");
    };
    refs.getMemoryStats = [this]() -> std::string {
        if (!performanceMonitor) return "Performance monitor not available";
        auto metrics = performanceMonitor->getMetrics();
        std::string result = "=== Memory Stats ===\n";
        result += "Heap Size: " + std::to_string(metrics.memoryMetrics.heapSize / 1024 / 1024) + " MB\n";
        result += "Heap Used: " + std::to_string(metrics.memoryMetrics.heapUsed / 1024 / 1024) + " MB\n";
        result += "Heap Free: " + std::to_string(metrics.memoryMetrics.heapFree / 1024 / 1024) + " MB\n";
        result += "Usage: " + std::to_string(metrics.memoryMetrics.heapPercentage) + "%\n";
        result += "Peak Memory: " + std::to_string(metrics.memoryMetrics.peakMemory / 1024 / 1024) + " MB\n";
        result += "Allocations: " + std::to_string(metrics.memoryMetrics.allocationCount) + "\n";
        return result;
    };
    refs.getDrawCallStats = []() -> std::string {
        // Draw call stats would need renderer integration
        return "Draw Call Stats:\n  (Not implemented yet)";
    };

    // Phase 68: NPC debug callbacks
    refs.listAllNpcs = [this]() -> std::string {
        if (!npcManager) return "NPC Manager not available";
        auto npcs = npcManager->getAllNPCs();
        std::string result = "=== NPCs (" + std::to_string(npcs.size()) + ") ===\n";
        for (const auto& npc : npcs) {
            result += "[" + std::to_string(npc->npcId) + "] " + npc->name;
            result += " HP:" + std::to_string((int)npc->status.currentHealth);
            result += " Pos:(" + std::to_string((int)npc->position.x) + "," + std::to_string((int)npc->position.y) + "," + std::to_string((int)npc->position.z) + ")";
            result += " AI:" + std::to_string((int)npc->aiState) + "\n";
        }
        return result;
    };
    refs.getNpcInfo = [this](uint32_t npcId) -> std::string {
        if (!npcManager) return "NPC Manager not available";
        auto npc = npcManager->getNPC(npcId);
        if (!npc) return "NPC not found: " + std::to_string(npcId);
        std::string result = "=== NPC Info ===\n";
        result += "ID: " + std::to_string(npc->npcId) + "\n";
        result += "Name: " + npc->name + "\n";
        result += "Race: " + npc->race + "\n";
        result += "Class: " + npc->class_ + "\n";
        result += "HP: " + std::to_string((int)npc->status.currentHealth) + "/" + std::to_string((int)npc->status.maxHealth) + "\n";
        result += "Mana: " + std::to_string((int)npc->status.currentMana) + "/" + std::to_string((int)npc->status.maxMana) + "\n";
        result += "Stamina: " + std::to_string((int)npc->status.stamina) + "/" + std::to_string((int)npc->status.maxStamina) + "\n";
        result += "Position: (" + std::to_string(npc->position.x) + ", " + std::to_string(npc->position.y) + ", " + std::to_string(npc->position.z) + ")\n";
        result += "AI State: " + std::to_string((int)npc->aiState) + "\n";
        result += "In Combat: " + std::string(npc->inCombat ? "Yes" : "No") + "\n";
        result += "Move Speed: " + std::to_string(npc->moveSpeed) + "\n";
        return result;
    };
    refs.spawnNpc = [this](const std::string& name, float x, float y, float z) {
        if (!npcManager) return;
        auto npc = npcManager->createNPC(name, glm::vec3(x, y, z));
        if (npc) {
            LOGI("Spawned NPC '%s' at (%f, %f, %f)", name.c_str(), x, y, z);
        }
    };
    refs.killAllNpcs = [this]() {
        if (!npcManager) return;
        auto npcs = npcManager->getAllNPCs();
        for (auto& npc : npcs) {
            npc->status.currentHealth = 0;
        }
        LOGI("Killed all NPCs");
    };
    refs.toggleNpcAi = [](bool enabled) {
        // Toggle NPC AI updates
        LOGI("NPC AI %s", enabled ? "enabled" : "disabled");
    };
    refs.getNpcCount = [this]() -> std::string {
        if (!npcManager) return "NPC Manager not available";
        return "NPC Count: " + std::to_string(npcManager->getNPCCount());
    };
    refs.setNpcSpeed = [this](float speed) {
        if (!npcManager) return;
        auto npcs = npcManager->getAllNPCs();
        for (auto& npc : npcs) {
            npc->moveSpeed = speed;
        }
        LOGI("Set all NPC speed to %f", speed);
    };

    // Phase 69: Combat debug callbacks
    refs.getCombatStats = [this]() -> std::string {
        if (!combatManager) return "Combat Manager not available";
        std::string result = "=== Combat Stats ===\n";
        result += "Active Combats: " + std::to_string(combatManager->getActiveCombatCount()) + "\n";
        return result;
    };
    refs.getActiveCombats = [this]() -> std::string {
        if (!combatManager) return "Combat Manager not available";
        auto combats = combatManager->getActiveCombatsList();
        std::string result = "=== Active Combats ===\n";
        for (const auto& combat : combats) {
            result += combat + "\n";
        }
        if (combats.empty()) result += "No active combats\n";
        return result;
    };
    refs.attackNearestEnemy = [this]() {
        if (!combatManager || !npcManager || !playerController) return;
        auto enemy = combatManager->findNearestEnemyToPlayer(playerController->getPlayerPosition());
        if (enemy) {
            combatManager->playerAttack(0, enemy->npcId, 0);
            LOGI("Attacking nearest enemy: %s", enemy->name.c_str());
        }
    };
    refs.toggleCombatOverlay = [](bool enabled) {
        LOGI("Combat overlay %s", enabled ? "enabled" : "disabled");
    };
    refs.setDamageMultiplier = [](float multiplier) {
        LOGI("Damage multiplier set to %f", multiplier);
    };
    refs.toggleInvincibility = [](bool enabled) {
        LOGI("Invincibility %s", enabled ? "enabled" : "disabled");
    };
    refs.setPlayerDamage = [](float minDmg, float maxDmg) {
        LOGI("Player damage range set to %f - %f", minDmg, maxDmg);
    };

    // Phase 70: Magic debug callbacks
    refs.listAllSpells = [this]() -> std::string {
        if (!spellManager) return "Spell Manager not available";
        // SpellManager doesn't have a getAllSpells method, so we'll return a placeholder
        return "=== Spells ===\n  (Use spell IDs to query specific spells)";
    };
    refs.getSpellInfo = [this](uint32_t spellId) -> std::string {
        if (!spellManager) return "Spell Manager not available";
        auto spell = spellManager->getSpell(spellId);
        if (!spell) return "Spell not found: " + std::to_string(spellId);
        std::string result = "=== Spell Info ===\n";
        result += "ID: " + std::to_string(spell->spellId) + "\n";
        result += "Name: " + spell->name + "\n";
        result += "Name (JP): " + spell->nameJa + "\n";
        result += "School: " + std::to_string((int)spell->school) + "\n";
        result += "Mana Cost: " + std::to_string(spell->manaCost) + "\n";
        result += "Base Damage: " + std::to_string(spell->baseDamage) + "\n";
        result += "Effects: " + std::to_string(spell->effects.size()) + "\n";
        return result;
    };
    refs.castSpellAtNearest = [this](uint32_t spellId) {
        if (!spellManager || !combatManager || !playerController) return;
        auto player = playerController->getPlayer();
        if (!player) return;
        auto enemy = combatManager->findNearestEnemyToPlayer(playerController->getPlayerPosition());
        if (enemy) {
            bool success = spellManager->castPlayerSpell(player.get(), spellId, enemy->npcId);
            LOGI("Cast spell %d at %s: %s", spellId, enemy->name.c_str(),
                 success ? "success" : "failed");
        }
    };
    refs.setSpellDamageMultiplier = [](float multiplier) {
        LOGI("Spell damage multiplier set to %f", multiplier);
    };
    refs.toggleInfiniteMana = [](bool enabled) {
        LOGI("Infinite mana %s", enabled ? "enabled" : "disabled");
    };
    refs.getPlayerSpells = [this]() -> std::string {
        if (!spellManager || !playerController) return "Spell Manager not available";
        auto player = playerController->getPlayer();
        if (!player) return "Player not available";
        auto spells = spellManager->getNpcSpells(player->playerId);
        std::string result = "=== Player Spells (" + std::to_string(spells.size()) + ") ===\n";
        for (const auto& spell : spells) {
            result += "[" + std::to_string(spell->spellId) + "] " + spell->name;
            result += " Cost:" + std::to_string((int)spell->manaCost);
            result += " Dmg:" + std::to_string((int)spell->baseDamage) + "\n";
        }
        return result;
    };
    refs.teachSpellToPlayer = [this](uint32_t spellId) {
        if (!spellManager || !playerController) return;
        auto player = playerController->getPlayer();
        if (!player) return;
        spellManager->teachSpellToNpc(player->playerId, spellId);
        LOGI("Taught spell %d to player", spellId);
    };

    // Phase 71: Inventory debug callbacks
    refs.listPlayerInventory = [this]() -> std::string {
        if (!inventoryManager) return "Inventory Manager not available";
        auto inventory = inventoryManager->getPlayerInventory();
        if (!inventory) return "Player inventory not available";
        std::string result = "=== Player Inventory ===\n";
        result += "Weight: " + std::to_string((int)inventory->getTotalWeight()) + "/" + std::to_string((int)inventory->MAX_WEIGHT) + " kg\n";
        uint32_t usedSlots = 0;
        for (uint32_t i = 0; i < inventory->MAX_SLOTS; ++i) {
            const auto& slot = inventory->getSlot(i);
            if (!slot.isEmpty()) usedSlots++;
        }
        result += "Slots: " + std::to_string(usedSlots) + "/" + std::to_string(inventory->MAX_SLOTS) + "\n\n";
        for (uint32_t i = 0; i < inventory->MAX_SLOTS; ++i) {
            const auto& slot = inventory->getSlot(i);
            if (!slot.isEmpty()) {
                result += "[" + std::to_string(i) + "] " + slot.item.name;
                result += " x" + std::to_string(slot.quantity);
                result += " (" + std::to_string(slot.item.weight) + " kg)\n";
            }
        }
        return result;
    };
    refs.getItemInfo = [this](uint32_t itemId) -> std::string {
        if (!inventoryManager) return "Inventory Manager not available";
        auto item = inventoryManager->getItemTemplate(itemId);
        if (!item) return "Item not found: " + std::to_string(itemId);
        std::string result = "=== Item Info ===\n";
        result += "ID: " + std::to_string(item->itemId) + "\n";
        result += "Name: " + item->name + "\n";
        result += "Type: " + std::to_string((int)item->type) + "\n";
        result += "Weight: " + std::to_string(item->weight) + " kg\n";
        result += "Value: " + std::to_string(item->value) + " gold\n";
        return result;
    };
    refs.addItemToPlayer = [this](uint32_t itemId, uint32_t quantity) {
        if (!inventoryManager) return;
        auto item = inventoryManager->getItemTemplate(itemId);
        if (!item) return;
        for (uint32_t i = 0; i < quantity; ++i) {
            inventoryManager->playerAddItem(*item, 1);
        }
        LOGI("Added %d of item %d to player", quantity, itemId);
    };
    refs.removeItemFromPlayer = [this](uint32_t itemId, uint32_t quantity) {
        if (!inventoryManager) return;
        inventoryManager->playerRemoveItem(itemId, quantity);
        LOGI("Removed %d of item %d from player", quantity, itemId);
    };
    refs.clearInventory = [this]() {
        if (!inventoryManager) return;
        auto inventory = inventoryManager->getPlayerInventory();
        if (inventory) {
            inventory->clear();
            LOGI("Inventory cleared");
        }
    };
    refs.getInventoryWeight = [this]() -> std::string {
        if (!inventoryManager) return "Inventory Manager not available";
        auto inventory = inventoryManager->getPlayerInventory();
        if (!inventory) return "Player inventory not available";
        return "Weight: " + std::to_string((int)inventory->getTotalWeight()) + "/" + std::to_string((int)inventory->MAX_WEIGHT) + " kg";
    };
    refs.setCarryCapacity = [](float capacity) {
        LOGI("Carry capacity set to %f kg", capacity);
    };

    // Phase 72: Quest debug enhanced callbacks
    refs.getActiveQuestList = [this]() -> std::string {
        if (!questManager) return "Quest Manager not available";
        auto activeQuests = questManager->getActiveQuests();
        if (activeQuests.empty()) return "No active quests";
        std::string result = "=== Active Quests (" + std::to_string(activeQuests.size()) + ") ===\n";
        for (const auto& quest : activeQuests) {
            result += "[" + std::to_string(quest->questId) + "] " + quest->title + "\n";
            result += "  State: " + std::to_string((int)quest->state) + "\n";
            result += "  Objectives: " + std::to_string(quest->getCompletedObjectiveCount()) + "/" + std::to_string(quest->objectives.size()) + "\n";
        }
        return result;
    };
    refs.getQuestDetails = [this](uint32_t questId) -> std::string {
        if (!questManager) return "Quest Manager not available";
        auto quest = questManager->getQuest(questId);
        if (!quest) return "Quest not found: " + std::to_string(questId);
        std::string result = "=== Quest Details ===\n";
        result += "ID: " + std::to_string(quest->questId) + "\n";
        result += "Title: " + quest->title + "\n";
        result += "Description: " + quest->description + "\n";
        result += "State: " + std::to_string((int)quest->state) + "\n";
        result += "Giver NPC: " + std::to_string(quest->giverNpcId) + "\n";
        result += "\nObjectives:\n";
        for (const auto& obj : quest->objectives) {
            result += "  [" + std::to_string(obj.objectiveId) + "] " + obj.description;
            result += " (" + std::to_string(obj.currentProgress) + "/" + std::to_string(obj.targetProgress) + ")";
            if (obj.isCompleted()) result += " [DONE]";
            result += "\n";
        }
        return result;
    };
    refs.resetQuest = [this](uint32_t questId) {
        if (!questManager) return;
        auto quest = questManager->getQuest(questId);
        if (!quest) return;
        quest->state = QuestState::PENDING;
        for (auto& obj : quest->objectives) {
            obj.currentProgress = 0;
            obj.state = QuestObjectiveState::PENDING;
        }
        LOGI("Quest %d reset to PENDING", questId);
    };
    refs.getQuestRewardInfo = [this](uint32_t questId) -> std::string {
        if (!questManager) return "Quest Manager not available";
        auto quest = questManager->getQuest(questId);
        if (!quest) return "Quest not found: " + std::to_string(questId);
        std::string result = "=== Quest Reward ===\n";
        result += "Gold: " + std::to_string(quest->reward.goldAmount) + "\n";
        result += "XP: " + std::to_string(quest->reward.experiencePoints) + "\n";
        if (!quest->reward.itemRewards.empty()) {
            result += "Items:\n";
            for (const auto& item : quest->reward.itemRewards) {
                result += "  - " + item + "\n";
            }
        }
        return result;
    };
    refs.completeAllObjectives = [this](uint32_t questId) {
        if (!questManager) return;
        auto quest = questManager->getQuest(questId);
        if (!quest) return;
        for (auto& obj : quest->objectives) {
            obj.currentProgress = obj.targetProgress;
            obj.state = QuestObjectiveState::COMPLETED;
        }
        LOGI("All objectives completed for quest %d", questId);
    };

    // Phase 73: Dialogue debug enhanced callbacks
    refs.getDialogueState = []() -> std::string {
        return "=== Dialogue State ===\nDialogue system: Available\nUse 'talk <npcId>' to start dialogue";
    };
    refs.getDialogueTopics = []() -> std::string {
        return "=== Available Topics ===\nUse 'dialoguetopics' after starting dialogue";
    };
    refs.getDialogueChoices = []() -> std::string {
        return "=== Current Choices ===\nUse 'dialoguechoices' after starting dialogue";
    };
    refs.getDialogueHistory = []() -> std::string {
        return "=== Dialogue History ===\nNo dialogue history available";
    };
    refs.resetDialogue = []() {
        // DialogueRunner not connected - placeholder
        LOGI("Dialogue reset requested");
    };

    // Phase 74: World debug enhanced callbacks
    refs.getWorldInfoDetailed = [this]() -> std::string {
        if (!worldManager) return "World Manager not available";
        std::string result = "=== World Info (Detailed) ===\n";
        auto& state = worldManager->getWorldState();
        result += "Time: " + std::to_string(state.timeOfDay) + "h\n";
        result += "Day: " + std::to_string(state.dayCount) + "\n";
        result += "Player Pos: (" + std::to_string(state.playerPosition.x) + ", " + std::to_string(state.playerPosition.y) + ", " + std::to_string(state.playerPosition.z) + ")\n";
        result += "Active Cells: " + std::to_string(worldManager->getActiveCells().size()) + "\n";
        result += "Total Cells: " + std::to_string(worldManager->getAllCellsMap().size()) + "\n";
        result += "World Items: " + std::to_string(worldManager->getWorldItems().size()) + "\n";
        result += "Load Radius: " + std::to_string(worldManager->getCellLoadRadius()) + "\n";
        result += "Unload Radius: " + std::to_string(worldManager->getCellUnloadRadius()) + "\n";
        return result;
    };
    refs.getCellDetails = [this](int32_t cellX, int32_t cellY) -> std::string {
        if (!worldManager) return "World Manager not available";
        auto cell = worldManager->getCellByCoord(cellX, cellY);
        if (!cell) return "Cell not found: " + std::to_string(cellX) + "," + std::to_string(cellY);
        std::string result = "=== Cell Details ===\n";
        result += "ID: " + std::to_string(cell->cellId) + "\n";
        result += "Coord: (" + std::to_string(cellX) + ", " + std::to_string(cellY) + ")\n";
        result += "Name: " + cell->cellName + "\n";
        result += "Type: " + std::to_string((int)cell->cellType) + "\n";
        return result;
    };
    refs.getActiveCellsList = [this]() -> std::string {
        if (!worldManager) return "World Manager not available";
        auto& activeCells = worldManager->getActiveCells();
        if (activeCells.empty()) return "No active cells";
        std::string result = "=== Active Cells (" + std::to_string(activeCells.size()) + ") ===\n";
        for (const auto& cell : activeCells) {
            result += "[" + std::to_string(cell->cellId) + "] " + cell->cellName + "\n";
        }
        return result;
    };
    refs.getWorldItemsList = [this]() -> std::string {
        if (!worldManager) return "World Manager not available";
        auto& items = worldManager->getWorldItems();
        if (items.empty()) return "No world items";
        std::string result = "=== World Items (" + std::to_string(items.size()) + ") ===\n";
        for (const auto& item : items) {
            result += "[" + std::to_string(item->itemId) + "] " + item->itemName + "\n";
        }
        return result;
    };
    refs.getDoorInfo = [this]() -> std::string {
        if (!worldManager) return "World Manager not available";
        auto* doorMgr = worldManager->getDoorManager();
        if (!doorMgr) return "Door Manager not available";

        auto currentCell = worldManager->getCurrentCell();
        const uint32_t hereFormID = currentCell ? currentCell->tesFormID : 0;
        const std::string hereName =
            currentCell ? (currentCell->cellName.empty() ? currentCell->editorID
                                                         : currentCell->cellName)
                        : std::string("(none)");

        std::string result = "=== Doors (" + std::to_string(doorMgr->getDoorCount()) +
                             " registered) ===\n";
        result += "Current cell: " + hereName + " (" + formIDToHex(hereFormID) + ")\n";

        const auto inCell = doorMgr->getDoorsInCell(hereFormID);
        result += "Doors in this cell: " + std::to_string(inCell.size()) + "\n";
        size_t shown = 0;
        for (const Door* door : inCell) {
            if (!door || shown >= 12) break;
            result += "  [" + std::to_string(door->doorId) + "] " + door->name +
                      " -> " + (door->destinationCellName.empty()
                                    ? formIDToHex(door->destinationCell)
                                    : door->destinationCellName) +
                      (door->destinationIsInterior ? " (interior)" : " (exterior)") + "\n";
            ++shown;
        }
        if (inCell.size() > shown) {
            result += "  ... " + std::to_string(inCell.size() - shown) + " more\n";
        }
        return result;
    };

    // Phase 65: walk through the door nearest to the player, i.e. the in-game
    // "activate" action. This is what makes the registered XTEL pairs reachable
    // without a UI: `usedoor` in the console.
    refs.useNearestDoor = [this]() -> std::string {
        std::string message;
        activateNearestDoor(0.0f, message);
        return message;
    };

    // Phase 68: the trade screen behind console commands. `merchants` lists
    // the NPCs the renderer counts as merchants and `useshop` opens the trade
    // screen for the nearest one from any distance, so the UI can be checked
    // without first walking to a shop.
    refs.listMerchants = [this]() -> std::string {
        if (!worldManager || !assetManager) return "World Manager not available";
        if (!shopUI) return "Shop menu not available";
        const auto merchants = collectSpawnedMerchants(
            worldManager.get(), assetManager.get(), worldManager->getPlayerPosition());
        std::string result = "=== Merchants (" + std::to_string(merchants.size()) +
                             " spawned) ===\n";
        size_t shown = 0;
        for (const auto& entry : merchants) {
            if (shown >= 12) break;
            const NPC* npc = entry.first.get();
            const std::string name = (npc && !npc->name.empty()) ? npc->name
                                                                 : std::string("(unnamed)");
            result += "  " + name + " (" +
                      formIDToHex(npc ? npc->formID : 0) + ") at " +
                      std::to_string(static_cast<int>(std::sqrt(entry.second))) +
                      " units\n";
            ++shown;
        }
        if (merchants.size() > shown) {
            result += "  ... " + std::to_string(merchants.size() - shown) + " more\n";
        }
        return result;
    };
    refs.useNearestMerchant = [this]() -> std::string {
        std::string message;
        activateNearestMerchant(0.0f, message);
        return message;
    };

    // Virtual controller overlay on/off, driven by the console `vc` command.
    // -1 toggles, 0 disables, 1 enables.
    refs.setVirtualControllerState = [this](int state) -> std::string {
        if (!virtualController) return "Virtual controller not available";
        setVirtualControllerEnabled(state < 0 ? !virtualControllerEnabled : state != 0);
        return std::string("Virtual controller ") +
               (virtualControllerEnabled ? "enabled" : "disabled");
    };

    refs.saveGameSlot = [this](uint32_t slot) {
        if (saveManager) saveManager->saveGame(slot);
    };
    refs.loadGameSlot = [this](uint32_t slot) {
        if (saveManager) saveManager->loadGame(slot);
    };
    refs.quickSave = [this]() {
        if (saveManager) saveManager->quickSave();
    };
    refs.quickLoad = [this]() {
        if (saveManager) saveManager->quickLoad();
    };
    refs.listSaveSlots = [this]() -> std::string {
        if (saveManager) {
            auto slots = saveManager->getSaveSlots();
            return "Save slots: " + std::to_string(slots.size());
        }
        return "No saves";
    };
    refs.openMenu = [this](const std::string& menu) {
        LOGI("Menu open requested: %s", menu.c_str());
            if (menu == "inventory") {
                toggleInventory();
            } else if (menu == "stats") {
                // Character sheet (#127): the port has no retail stats-menu id
                // wired, so this follows the same console/debug-menu route the
                // inventory panel already uses.
                toggleCharacterSheet();
            } else if (menu == "journal" || menu == "quests" || menu == "questlog") {
                if (questLogUI) {
                    if (!questLogUI->isVisible()) {
                        questLogUI->refreshQuests();
                    }
                    questLogUI->setVisible(!questLogUI->isVisible());
                }
            }
        };
    refs.closeMenu = []() {
        LOGI("Menu close requested");
    };
    refs.toggleDebugMenu = [this]() {
        if (debugMenu) debugMenu->toggle();
    };
    refs.toggleChargenPanel = [this]() {
        // Dev switch for the chargen UI (default Legacy). Panel creates and
        // instantiates RaceSexPanel on first use.
        setChargenUi(chargenUi_ == ChargenUi::Panel ? ChargenUi::Legacy : ChargenUi::Panel);
    };
    refs.setTitlePlainStyle = [this](bool plain) {
        if (titleScreen) titleScreen->setPlainStyleDisabled(plain);
    };
    refs.getTitlePlainStyle = [this]() -> bool {
        return titleScreen ? titleScreen->isPlainStyleDisabled() : false;
    };
    refs.showMessage = [this](const std::string& text, const std::vector<std::string>& options) {
        showMessage(text, options, nullptr);
    };

    // Display / frame pacing
    refs.setTargetFPS = [this](int fps) {
        setTargetFPS(fps);
        if (settingsManager) {
            settingsManager->setFpsCap(fps);
        }
    };
    refs.getTargetFPS = [this]() -> int {
        return getTargetFPS();
    };

    // RE 48: menu open/close fade duration (menufade trait, 0.25 s default).
    refs.setMenuFade = [this](float seconds) {
        menuFade.setDefaultDuration(seconds);
    };
    refs.getMenuFade = [this]() -> float {
        return menuFade.defaultDuration();
    };

    // RE 70.5: Show1stPerson/Show3rdPerson view mode toggle. The Win32 handler
    // at 0x50A050 writes 0/1 to DAT_00B333C4 -> +0x588; 1 = first person,
    // 0 = third person (default). The flag lives in PlayerCharacterGlobal.
    refs.setViewMode = [](int mode) {
        game::PlayerCharacterState* pcs = game::PlayerCharacterGlobal::create();
        if (pcs) {
            pcs->viewStateFlag588 = static_cast<uint8_t>(mode != 0 ? 1 : 0);
        }
    };
    refs.getViewMode = []() -> int {
        if (!game::PlayerCharacterGlobal::isValid()) {
            return 0;
        }
        return static_cast<int>(game::PlayerCharacterGlobal::get()->viewStateFlag588);
    };

    // Phase 65: Extended Debug callbacks
    refs.toggleWireframe = [this]() {
        wireframeMode = !wireframeMode;
        LOGI("Wireframe mode: %s", wireframeMode ? "ON" : "OFF");
    };
    refs.toggleAabb = [this]() {
        aabbVisualization = !aabbVisualization;
        LOGI("AABB visualization: %s", aabbVisualization ? "ON" : "OFF");
    };
    refs.toggleNpcOverlay = [this]() {
        npcOverlay = !npcOverlay;
        LOGI("NPC overlay: %s", npcOverlay ? "ON" : "OFF");
    };
    refs.toggleTouchTrail = [this]() {
        touchTrail = !touchTrail;
        LOGI("Touch trail: %s", touchTrail ? "ON" : "OFF");
    };
    refs.debugHudNextPage = [this]() {
        if (debugHUD) debugHUD->nextPage();
    };
    refs.debugHudPrevPage = [this]() {
        if (debugHUD) debugHUD->prevPage();
    };
    refs.resetFrameTimePercentiles = [this]() {
        if (debugHUD) debugHUD->resetPercentiles();
    };
    refs.toggleDebugLog = [this]() {
        if (debugHUD) {
            debugHUD->setLogVisible(!debugHUD->isLogVisible());
        }
    };

    // Sound callbacks
    refs.playBgm = [this]() {
        if (audioManager) audioManager->playMusic("default");
    };
    refs.stopBgm = [this]() {
        if (audioManager) audioManager->stopBGM();
    };
    refs.playSe = [this]() {
        if (audioManager) audioManager->playSound("ui/click");
    };
    refs.stopAllSe = [this]() {
        if (audioManager) audioManager->stopAllSE();
    };
    refs.setMasterVolume = [this](float vol) {
        if (audioManager) audioManager->setMasterVolume(vol);
    };
    refs.muteAll = [this]() {
        if (audioManager) audioManager->setMasterVolume(0.0f);
    };
    refs.unmuteAll = [this]() {
        if (audioManager) audioManager->setMasterVolume(1.0f);
    };
    refs.listAudio = [this]() -> std::string {
        if (audioManager) return audioManager->getLoadedAudioList();
        return "Audio manager not available";
    };
    refs.getAudioStats = [this]() -> std::string {
        if (audioManager) return audioManager->getAudioStats();
        return "Audio stats not available";
    };
    // Phase 66: BGM browsing callbacks
    refs.listBgmTracks = [this]() -> std::string {
        if (!audioManager) return "Audio manager not available";
        std::string result = "=== BGM Tracks ===\n";
        const auto& defs = audioManager->getSoundDefs();
        int count = 0;
        for (const auto& pair : defs) {
            if (pair.second.type == 0) { // 0=BGM
                result += "  [" + std::to_string(count) + "] " + pair.first + "\n";
                result += "       File: " + pair.second.file + "\n";
                result += "       Vol: " + std::to_string(pair.second.volume) + "\n";
                count++;
            }
        }
        if (count == 0) {
            result += "  (No BGM tracks in sound definitions)\n";
            result += "  Use 'playbgm' to play default BGM\n";
        }
        result += "Total: " + std::to_string(count) + " tracks\n";
        return result;
    };
    refs.playBgmTrack = [this](const std::string& key) {
        if (audioManager) audioManager->playMusic(key);
    };
    refs.setBgmVolume = [this](float vol) {
        if (audioManager) audioManager->setBGMVolume(vol);
    };
    refs.getCurrentBgmInfo = [this]() -> std::string {
        if (!audioManager) return "Audio manager not available";
        return "Current BGM: playing\nVolume: " + std::to_string(audioManager->getBGMVolume());
    };

    // Asset callbacks
    refs.listTextures = [this]() -> std::string {
        if (assetManager) return assetManager->getLoadedTextureList();
        return "Asset manager not available";
    };
    refs.listModels = [this]() -> std::string {
        if (assetManager) return assetManager->getLoadedModelList();
        return "Asset manager not available";
    };
    refs.getTextureInfo = [this]() -> std::string {
        if (assetManager) return assetManager->getTextureCacheStats();
        return "Texture info not available";
    };
    refs.getModelInfo = [this]() -> std::string {
        if (assetManager) return assetManager->getModelCacheStats();
        return "Model info not available";
    };
    refs.getCacheStats = [this]() -> std::string {
        if (assetManager) return assetManager->getCacheStats();
        return "Cache stats not available";
    };
    refs.clearCache = [this]() {
        if (assetManager) assetManager->clearCache();
    };
    refs.reloadAssets = [this]() {
        if (assetManager) assetManager->reloadAllAssets();
    };
    refs.getMemoryUsage = [this]() -> std::string {
        if (assetManager) return assetManager->getMemoryUsage();
        return "Memory usage not available";
    };
    refs.getAssetStats = [this]() -> std::string {
        if (assetManager) return assetManager->getAssetStats();
        return "Asset stats not available";
    };
    // Phase 66: Texture browsing callbacks
    refs.listTexturesDetailed = [this]() -> std::string {
        if (!assetManager) return "Asset manager not available";
        return assetManager->getLoadedTextureList();
    };
    refs.getTextureDetail = [this](const std::string& name) -> std::string {
        (void)name;
        if (!assetManager) return "Asset manager not available";
        return assetManager->getTextureCacheStats();
    };

    // Log callbacks
    refs.setLogLevel = [this](const std::string& level) {
        if (debugHUD) debugHUD->setLogLevel(level);
    };
    refs.clearLogs = [this]() {
        if (debugHUD) debugHUD->clearLogs();
    };
    refs.exportLogs = [this]() {
        if (debugHUD) debugHUD->exportLogs();
    };
    refs.getLogStats = [this]() -> std::string {
        if (debugHUD) return debugHUD->getLogStats();
        return "Log stats not available";
    };
    refs.searchLogs = [this](const std::string& pattern) {
        if (debugHUD) debugHUD->searchLogs(pattern);
    };
    refs.toggleLogAutoScroll = [this]() {
        if (debugHUD) debugHUD->toggleLogAutoScroll();
    };

    // Script debugger callbacks (DBG_SCRIPT tab). scriptManager is created
    // later in initialize(), so every callback resolves it at call time.
    refs.scriptList = [this]() -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugListScripts();
    };
    refs.scriptShow = [this](int index) -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugScriptInfo(index);
    };
    refs.scriptDisasm = [this](int index, uint32_t start, int count) -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugDisasm(index, start, count);
    };
    refs.scriptStep = [this](int index) -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugStepScript(index);
    };
    refs.scriptResume = [this](int index) -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugResumeScript(index);
    };
    refs.scriptBreakList = [this]() -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugListBreakpoints();
    };
    refs.scriptBreakClear = [this]() -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugClearBreakpoints();
    };
    refs.scriptBreakToggle = [this](int index, uint32_t offset) -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugToggleBreakpoint(index, offset);
    };
    refs.scriptVars = [this](int index) -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugScriptVariables(index);
    };
    refs.scriptRun = [this](uint32_t formID, uint32_t selfRef) -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugRunScript(formID, selfRef);
    };
    refs.scriptGlobals = [this]() -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugListGlobals();
    };
    refs.scriptGetGlobal = [this](uint32_t formID) -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugGetGlobal(formID);
    };
    refs.scriptSetGlobal = [this](uint32_t formID, const std::string& value) -> std::string {
        if (!scriptManager) return "ScriptManager not available";
        return scriptManager->debugSetGlobal(formID, value);
    };

    gameConsole->setGameSystemRefs(refs);
    LOGI("GameSystemRefs connected to game systems");

    // Initialize NPC Debug Visualizer
    LOGI("Creating NpcDebugVisualizer...");
    npcDebugVisualizer = std::make_unique<NpcDebugVisualizer>();
    if (!npcDebugVisualizer->initialize(textRenderer.get(), npcManager.get())) {
        LOGE("Failed to initialize NpcDebugVisualizer");
        return false;
    }
    LOGI("NpcDebugVisualizer initialized successfully");

    // Initialize World Debug Info
    LOGI("Creating WorldDebugInfo...");
    worldDebugInfo = std::make_unique<WorldDebugInfo>();
    if (!worldDebugInfo->initialize(textRenderer.get(), worldManager.get())) {
        LOGE("Failed to initialize WorldDebugInfo");
        return false;
    }
    LOGI("WorldDebugInfo initialized successfully");

    // Initialize Performance Graph
    LOGI("Creating PerformanceGraph...");
    performanceGraph = std::make_unique<PerformanceGraph>();
    if (!performanceGraph->initialize(textRenderer.get())) {
        LOGE("Failed to initialize PerformanceGraph");
        return false;
    }
    LOGI("PerformanceGraph initialized successfully");

    // Initialize DebugDraw
    LOGI("Creating DebugDraw...");
    debugDraw = std::make_unique<DebugDraw>();
    if (!debugDraw->initialize()) {
        LOGE("Failed to initialize DebugDraw");
        return false;
    }
    LOGI("DebugDraw initialized successfully");

    // Let the NPC visualizer draw world-space markers through DebugDraw
    npcDebugVisualizer->setDebugDraw(debugDraw.get());

    // Initialize Settings UI
    LOGI("Creating SettingsUI...");
    settingsUI = std::make_unique<SettingsUI>();
    if (!settingsUI->initialize(textRenderer.get(), settingsManager.get(), this,
                                localizationManager.get())) {
        LOGE("Failed to initialize SettingsUI");
        return false;
    }
    LOGI("SettingsUI initialized successfully");

    // Initialize SaveLoadUI (Phase 5+)
    LOGI("Creating SaveLoadUI...");
    saveLoadUI = std::make_unique<SaveLoadUI>();
    // Initialize SaveLoadUI after SaveManager is created
    // (will be fully initialized after SaveManager setup)
    LOGI("SaveLoadUI created (full initialization deferred)");

    return true;
}

bool Renderer::initDeferredOptionsA() {
    LOGI("InitDeferred optionsA start");
    // OptionsUI: layout follows the original OptionsMenu XML (PC values)
    optionsUI = std::make_unique<OptionsUI>();
    if (!optionsUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize OptionsUI");
    } else {
        optionsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }

    // AudioOptionsUI: Options > Audio sub-screen (900x500, original audio_menu.xml layout)
    audioOptionsUI = std::make_unique<AudioOptionsUI>();
    if (!audioOptionsUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize AudioOptionsUI");
    } else {
        audioOptionsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }

    // GameplayOptionsUI: Options > Gameplay sub-screen (790x528, original gameplay_menu.xml layout)
    gameplayOptionsUI = std::make_unique<GameplayOptionsUI>();
    if (!gameplayOptionsUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize GameplayOptionsUI");
    } else {
        gameplayOptionsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        // Seed the panel and the live consumers from the persisted options.
        if (settingsManager) {
            const GameplaySettings& saved = settingsManager->gameplaySettings();
            GameplayOptionsUI::Settings initial;
            initial.difficulty = saved.difficulty;
            initial.generalSubtitles = saved.generalSubtitles;
            initial.dialogueSubtitles = saved.dialogueSubtitles;
            initial.crosshair = saved.crosshair;
            initial.saveOnRest = saved.saveOnRest;
            initial.saveOnWait = saved.saveOnWait;
            initial.saveOnTravel = saved.saveOnTravel;
            gameplayOptionsUI->setSettings(initial);
            applyGameplaySettings(saved);
        }
    }

    return true;
}

bool Renderer::initDeferredOptionsB() {
    LOGI("InitDeferred optionsB start");
    // VideoOptionsUI: Options > Video sub-screen (900x600, original video_menu.xml layout)
    videoOptionsUI = std::make_unique<VideoOptionsUI>();
    if (!videoOptionsUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize VideoOptionsUI");
    } else {
        videoOptionsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        // Seed the resolution row from the persisted choice so the panel shows the
        // mode the next start will use (RE §36.5 keeps it across runs).
        if (settingsManager) {
            VideoOptionsUI::Settings initial = videoOptionsUI->settings();
            initial.resolution_index = settingsManager->videoSettings().resolution_index;
            videoOptionsUI->setSettings(initial);
        }
    }

    // VideoDisplayUI: resolution list panel shown when the resolution changes
    // (520x680, original video_display_menu.xml layout)
    videoDisplayUI = std::make_unique<VideoDisplayUI>();
    if (!videoDisplayUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize VideoDisplayUI");
    } else {
        videoDisplayUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }

    // ControlsOptionsUI: Options > Controls sub-screen (666x580, original
    // controls_menu.xml layout, two pages + scrollable binding list)
    controlsOptionsUI = std::make_unique<ControlsOptionsUI>();
    if (!controlsOptionsUI->initialize(textRenderer.get())) {
        LOGE("Failed to initialize ControlsOptionsUI");
    } else {
        controlsOptionsUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }

    // UIPauseMenu: PauseMenu (0x3f5) laid out from the original pause_menu.xml
    // (240x400 body + 5 buttons, PC values)
    uiPauseMenu = std::make_unique<UIPauseMenu>();
    if (!uiPauseMenu->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UIPauseMenu");
    } else {
        uiPauseMenu->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }

    // UIMessageBox: MessageMenu (0x3e9) laid out from the original message_menu.xml
    // (700 wide body, wrapping text, stacked buttons, generic_background border)
    uiMessageBox = std::make_unique<UIMessageBox>();
    if (!uiMessageBox->initialize(textRenderer.get())) {
        LOGE("Failed to initialize UIMessageBox");
    } else {
        uiMessageBox->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
    }

    return true;
}

bool Renderer::initDeferredSaveLoadUi() {
    LOGI("InitDeferred saveLoadUi start");
    // Complete SaveLoadUI initialization (now that SaveManager is ready)
    if (saveLoadUI && saveManager) {
        if (!saveLoadUI->initialize(textRenderer.get(), saveManager.get(), this)) {
            LOGE("Failed to initialize SaveLoadUI");
        } else {
            saveLoadUI->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
            LOGI("SaveLoadUI initialized successfully (screen %ux%u)", screenWidth, screenHeight);
        }
    }

    return true;
}

bool Renderer::initDeferredAudioScriptPhysics() {
    LOGI("InitDeferred audio.script.physics start");
    // Initialize Audio Manager (Phase 8+)
#ifdef AUDIO_SYSTEM_ENABLED
    LOGI("Initializing AudioManager...");
    audioManager = std::make_unique<AudioManager>();
    if (!audioManager->initialize()) {
        LOGE("Failed to initialize AudioManager");
    } else {
        LOGI("AudioManager initialized successfully");
        if (titleScreen) titleScreen->setAudioManager(audioManager.get());
        audioManager->setListenerPosition(glm::vec3(0.0f, 1.7f, 0.0f));
        audioManager->setAssetManager(assetManager.get());
        LOGD("Audio listener positioned at world center");

        // Load sound definitions from JSON
        LOGI("Loading sound definitions...");
        if (audioManager->loadSoundDefinitions("audio/sound_definitions.json")) {
            LOGI("Sound definitions loaded successfully");
        } else {
            LOGW("Failed to load sound definitions - audio will use manual clip loading");
        }

        if (debugHUD) {
            debugHUD->setAudioManager(audioManager.get());
        }

        // Apply the persisted AudioMenu volumes (RE §30.2.2 defaults).
        if (settingsManager) {
            const AudioVolumeSettings& saved = settingsManager->audioVolumes();
            audioManager->setMasterVolume(saved.master);
            audioManager->setBGMVolume(saved.music);
            audioManager->setSEVolume(saved.effect);
            audioManager->setVoiceVolume(saved.voice);
            audioManager->setFootVolume(saved.foot);
            LOGI("Audio volumes applied from settings: master=%.2f music=%.2f effect=%.2f voice=%.2f foot=%.2f",
                 saved.master, saved.music, saved.effect, saved.voice, saved.foot);
        }
    }
#endif

    // Initialize ScriptManager
    LOGI("Initializing ScriptManager...");
    scriptManager = std::make_unique<oblivion::script::ScriptManager>();
    // questFlowController is created above (with the JPWiki localization manager)
    // and fully initialized in the Imperial Weave section below. Re-creating it
    // here would drop the localization binding and double-subscribe the quest
    // EventBus handlers, so it is only handed to the ScriptManager.
    scriptManager->init(
        questManager.get(),
        worldManager.get(),
        npcManager.get(),
        inventoryManager.get(),
        questFlowController.get(),
        assetManager ? &assetManager->getEsmManager() : nullptr);
    // #354: INFO result scripts run through ScriptManager on topic selection.
    if (dialogueManager) {
        dialogueManager->setScriptManager(scriptManager.get());
    }
    // v1022 §4.1: SCPT records must be in ScriptManager for QUST SCRI to
    // resolve. The world/ESM job can run before this deferred job, so load
    // here when the ESM is already available (loadQuestsFromESM covers the
    // opposite order).
    if (assetManager && assetManager->getEsmManager().getPluginCount() > 0 &&
        scriptManager->getLoadedScriptCount() == 0) {
        scriptManager->loadScripts(assetManager->getEsmManager().getAllScripts());
        LOGI("ScriptManager loaded %zu SCPT scripts from ESM",
             assetManager->getEsmManager().getAllScripts().size());
    }
    LOGI("ScriptManager initialized successfully");

        // Initialize Phase 36 Jolt Physics
    LOGI("Initializing Jolt Physics...");
    {
        auto& physics = oblivion::PhysicsManager::getInstance();
        if (physics.init()) {
            LOGI("Jolt Physics initialized successfully");

            // Create player physics character
            if (playerController && playerController->getPlayer()) {
                glm::vec3 playerPos = playerController->getPlayerPosition();
                auto* physicsChar = physics.createCharacter(playerPos, 1.8f, 0.3f);
                if (physicsChar) {
                    playerController->initPhysics(physicsChar);
                    LOGI("Player physics character created at (%.2f, %.2f, %.2f)",
                         playerPos.x, playerPos.y, playerPos.z);
                } else {
                    LOGE("Failed to create player physics character");
                }
            }
        } else {
            LOGE("Failed to initialize Jolt Physics");
        }
    }

    return true;
}

void Renderer::initSkyWeatherSync() {
    // Phase 47: Sky & Weather System
    LOGI("Creating SkyWeatherSystem...");
    skyWeatherSystem = &engine::SkyWeatherSystem::instance();
    skyWeatherSystem->init();
    LOGI("SkyWeatherSystem initialized");

}

bool Renderer::initDeferredMapAndInventoryUi() {
    LOGI("InitDeferred map.inventory start");
    // Initialize Phase 9.1 Map System
    LOGI("Creating MapSystem...");
    mapSystem = std::make_unique<map::MapSystem>();
    mapSystem->setWorldBounds(-81920.0f, 81920.0f, -81920.0f, 81920.0f);
    LOGI("MapSystem initialized");

    // Create Map UI (fullscreen map)
    if (uiSystem) {
        auto fullMap = std::make_shared<ui::MapUI>("World Map");
        fullMap->setMapSystem(mapSystem.get());
        fullMap->setSize(static_cast<float>(screenWidth) * 0.8f, static_cast<float>(screenHeight) * 0.8f);
        fullMap->setPosition(static_cast<float>(screenWidth) * 0.1f, static_cast<float>(screenHeight) * 0.1f);
        fullMap->setVisible(false);
        fullMap->setDraggable(false); // Full-screen map doesn't need dragging

        // Apply background texture if available
        GLuint mapBgTex = TextureLoader::loadTextureFromAsset("textures/ui/loading_background.png");
        if (mapBgTex != 0) {
            fullMap->setTexture(mapBgTex);
            fullMap->setTextureScaleMode(TextureScaleMode::STRETCH);
        }

        uiSystem->registerComponent(fullMap, 10);
        mapUI = fullMap.get();
        LOGI("MapUI created and registered in UISystem");

        // Create Mini-Map UI
        auto miniMap = std::make_shared<ui::MapUI>("MiniMap");
        miniMap->setMapSystem(mapSystem.get());
        miniMap->setMiniMapMode(true);
        miniMap->setSize(200.0f, 200.0f);
        miniMap->setPosition(static_cast<float>(screenWidth) - 220.0f, 20.0f);
        miniMap->setVisible(true);
        miniMap->onMiniMapTapped = [this]() {
            LOGI("Mini-map tapped - opening world map");
            toggleMap();
        };
        uiSystem->registerComponent(miniMap, 5);
        LOGI("MiniMap created and registered in UISystem");
    }

    // Initialize Phase 9.2 Inventory System
    LOGI("Creating InventoryGrid...");
    inventoryGrid = std::make_unique<inventory::InventoryGrid>(game::MAX_CARRY_WEIGHT_KG);
    LOGI("InventoryGrid initialized (max weight %.1f kg)", game::MAX_CARRY_WEIGHT_KG);

    equipmentManager = std::make_unique<inventory::EquipmentManager>();
    LOGI("EquipmentManager initialized");

    // Phase 48: Equipment Effect System
    equipmentEffectSystem = std::make_unique<EquipmentEffectSystem>();
    // Note: Player doesn't have CharacterStatus yet, so we initialize without it
    // equipmentEffectSystem->initialize(equipmentManager, playerStatus);
    LOGI("EquipmentEffectSystem created (pending Player CharacterStatus integration)");

    // Phase 50: Crime & Reputation System
    game::CrimeReputationSystem::getInstance().initialize();
    LOGI("CrimeReputationSystem initialized");

    // Create test items
    {
        inventory::Item sword;
        sword.id = 1;
        sword.name = "Iron Sword";
        sword.description = "A basic iron sword.";
        sword.category = inventory::ItemCategory::Weapon;
        sword.subcategory = inventory::ItemSubcategory::Weapon;
        sword.rarity = inventory::ItemRarity::Common;
        sword.equipSlot = inventory::EquipSlot::Weapon;
        sword.weight = 3.5f;
        sword.value = 50;
        sword.iconId = 1;
        sword.stats.damage = 10;
        sword.stats.maxHealth = 100;
        inventoryGrid->addItem(sword, 1);

        inventory::Item helm;
        helm.id = 2;
        helm.name = "Leather Helm";
        helm.category = inventory::ItemCategory::Armor;
        helm.subcategory = inventory::ItemSubcategory::Armor;
        helm.equipSlot = inventory::EquipSlot::Head;
        helm.weight = 1.2f;
        helm.value = 30;
        helm.iconId = 2;
        helm.stats.defense = 5;
        helm.stats.maxHealth = 60;
        inventoryGrid->addItem(helm, 1);

        inventory::Item potion;
        potion.id = 3;
        potion.name = "Health Potion";
        potion.category = inventory::ItemCategory::Consumable;
        potion.subcategory = inventory::ItemSubcategory::Potion;
        potion.weight = 0.3f;
        potion.value = 15;
        potion.maxStack = 20;
        potion.iconId = 3;
        potion.healAmount = 25;
        inventoryGrid->addItem(potion, 5);

        inventory::Item questItem;
        questItem.id = 4;
        questItem.name = "Ancient Key";
        questItem.category = inventory::ItemCategory::Quest;
        questItem.subcategory = inventory::ItemSubcategory::Key;
        questItem.weight = 0.1f;
        questItem.value = 0;
        questItem.iconId = 0;
        inventoryGrid->addItem(questItem, 1);

        LOGI("Test items added to inventory");
    }

    // Create Inventory UI
    if (uiSystem) {
        auto invPanel = std::make_shared<ui::UIInventoryPanel>("Inventory");
        invPanel->setInventory(inventoryGrid.get());
        invPanel->setEquipment(equipmentManager.get());
        invPanel->setTextRenderer(textRenderer.get());
        // No setSize/setPosition: inventory_menu.xml lays the sheet out against
        // the full screen, so the panel derives its own scale and origin from the
        // screen size it receives through onScreenResize(). This panel is built
        // after the initial deferred layout resize, so registerComponent() does not
        // deliver it; hand it the current screen size here (otherwise it keeps
        // UIComponent's 1920x1080 default at every resolution).
        invPanel->setScreenSize(static_cast<int>(screenWidth),
                                static_cast<int>(screenHeight));
        invPanel->setVisible(false);
        uiSystem->registerComponent(invPanel, 15);
        uiInventoryPanel = invPanel.get();
        LOGI("UIInventoryPanel created and registered in UISystem");
    }

    // Create the character sheet (#127). Same registration path as the inventory
    // panel; it stays hidden until `openmenu stats` (console / debug menu) opens it,
    // at which point the snapshot it renders is refreshed from the Player.
    if (uiSystem) {
        auto sheet = std::make_shared<UICharacterSheet>("Character");
        if (!sheet->initialize(&characterSheetStatus_, textRenderer.get())) {
            LOGE("UICharacterSheet failed to initialize");
        }
        sheet->setSize(kCharacterSheetWidth, kCharacterSheetHeight);
        sheet->setPosition((screenWidth - kCharacterSheetWidth) * 0.5f,
                           (screenHeight - kCharacterSheetHeight) * 0.5f);
        sheet->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
        sheet->setVisible(false);
        uiSystem->registerComponent(sheet, 16);
        characterSheetUI = sheet.get();
        LOGI("UICharacterSheet created and registered in UISystem");
    }

    // Initialize Quest UI
    questUI = std::make_unique<QuestUI>();
    questUI->initialize(questManager.get(), worldManager->getNpcManager(),
                        localizationManager.get());
    questUI->setTextRenderer(textRenderer.get());
    questUI->setScreenSize(screenWidth, screenHeight);

    // v1022: wire the journal UI (UIQuestLog) to QuestFlowController's
    // 0x52A8A0 list / 0x52AF40 CNAM body, and show 0x6697A0 notifications
    // through UIToast (0x57ADD0 HUD notification equivalent).
    if (uiSystem && textRenderer) {
        questLogUI = std::make_shared<UIQuestLog>("Quest Log");
        if (questLogUI->initialize(questManager.get(), textRenderer.get())) {
            questLogUI->setQuestFlowController(questFlowController.get());
            questLogUI->setScreenSize(static_cast<int>(screenWidth),
                                      static_cast<int>(screenHeight));
            questLogUI->setPosition(screenWidth * 0.1f, screenHeight * 0.1f);
            questLogUI->setSize(screenWidth * 0.8f, screenHeight * 0.8f);
            questLogUI->setVisible(false);
            uiSystem->registerComponent(questLogUI, 17);
            LOGI("UIQuestLog connected to QuestFlowController journal");
        } else {
            questLogUI.reset();
        }

        uiToast = std::make_unique<UIToast>();
        if (uiToast->initialize(textRenderer.get(),
                                static_cast<int>(screenWidth),
                                static_cast<int>(screenHeight))) {
            LOGI("UIToast initialized for quest journal notifications");
        } else {
            uiToast.reset();
        }
    }
    if (questFlowController) {
        questFlowController->setJournalUpdateCallback([this](const QuestJournalEntry& entry) {
            LOGI("Quest journal update: type=%d quest=0x%08X name=%s date=%s icon=%s body=%s",
                 static_cast<int>(entry.updateType), entry.questFormID,
                 entry.questName.c_str(), entry.dateText.c_str(),
                 entry.iconFullPath.c_str(), entry.logText.c_str());
            if (questLogUI) {
                questLogUI->refreshQuests();
            }
            if (uiToast) {
                const char* prefix = "Quest Updated: ";
                if (entry.updateType == QuestJournalUpdateType::NEW_QUEST) {
                    prefix = "New Quest: ";
                } else if (entry.updateType == QuestJournalUpdateType::COMPLETED) {
                    prefix = "Quest Completed: ";
                }
                uiToast->showToast(UIToast::Toast(
                    std::string(prefix) + entry.questName,
                    UIToast::QUEST_UPDATED, 10.0f));
            }
        });
    }

    return true;
}

bool Renderer::initDeferredLateIntegration() {
    LOGI("InitDeferred lateIntegration start");
    // DistantLOD: the manager is a singleton, so the renderer hands the weave its
    // address instead of leaving the member null. The weave's RenderSubmit phase
    // gates on that member, so while it was null the entire LOD path - including
    // the horizon ring, the only part of it that is implemented - never ran.
    // initialize() needs the GL context, which is current here: init() is reached
    // from nativeInitEngine() inside onSurfaceCreated().
    DistantLodManager& distantLod = DistantLodManager::instance();
    if (distantLod.initialize(worldManager.get(), nullptr)) {
        LOGI("DistantLodManager initialized for the render path");
    } else {
        LOGW("DistantLodManager initialization failed; distant LOD stays off");
    }

    // Imperial Weave: initialize thin integration layer
        LOGI("Initializing Imperial Weave...");
        weave::ImperialWeave::instance().init(
            this,
            worldManager.get(),
            npcManager.get(),
            combatManager.get(),
            questManager.get(),
            nullptr,  // CollisionWorld - will be set when physics is integrated
            nullptr,  // AnimationPlayer - will be set when animation is integrated
            playerController.get(),
            inventoryManager.get(),
            spellManager.get(),
            audioManager.get(),
            &oblivion::PhysicsManager::getInstance(),
            scriptManager.get(),  // ScriptManager integration
            &distantLod  // DistantLodManager (singleton)
                    );
        imperialWeaveInitialized = true;

        // Initialize QuestFlowController now that the EventBus and all game
        // systems exist. Quest names come from the JPWiki data when Japanese.
        if (questFlowController) {
            Player* player = (playerController && playerController->getPlayer())
                ? playerController->getPlayer().get() : nullptr;
            if (questFlowController->initialize(
                    questManager.get(),
                    &weave::ImperialWeave::instance().getEventBus(),
                    scriptManager.get(),
                    player,
                    playerController.get(),
                    inventoryManager.get(),
                    npcManager.get(),
                    worldManager.get(),
                    skyWeatherSystem)) {
                LOGI("QuestFlowController initialized successfully");
            } else {
                LOGE("Failed to initialize QuestFlowController");
            }
        }

        // Connect CombatManager to Imperial Weave EventBus
        if (combatManager) {
            combatManager->setEventBus(&weave::ImperialWeave::instance().getEventBus());
            LOGI("CombatManager connected to Imperial Weave EventBus");
        }

        // Connect PlayerController to Imperial Weave EventBus for animation events
        if (playerController) {
            playerController->setEventBus(&weave::ImperialWeave::instance().getEventBus());
            playerController->subscribeToCombatEvents();
            LOGI("PlayerController connected to Imperial Weave EventBus");
        }

        // Connect WorldLoader to Imperial Weave EventBus for animation events
        if (worldLoader) {
            worldLoader->setEventBus(&weave::ImperialWeave::instance().getEventBus());
            LOGI("WorldLoader connected to Imperial Weave EventBus");
        }

        // Connect UIFloatingText to Imperial Weave EventBus for combat feedback
        if (floatingText) {
            auto& bus = weave::ImperialWeave::instance().getEventBus();
            bus.subscribe("COMBAT_ATTACK_HIT", [this](const weave::Event& e) {
                (void)e;
                floatingText->addText("Hit!", screenWidth * 0.5f, screenHeight * 0.4f,
                                     UIFloatingText::DAMAGE, 1.5f);
            });
            bus.subscribe("COMBAT_CRITICAL_HIT", [this](const weave::Event& e) {
                (void)e;
                floatingText->addText("CRITICAL!", screenWidth * 0.5f, screenHeight * 0.35f,
                                     UIFloatingText::CRITICAL, 2.0f);
            });
            bus.subscribe("COMBAT_BLOCK", [this](const weave::Event& e) {
                (void)e;
                floatingText->addText("Blocked!", screenWidth * 0.5f, screenHeight * 0.4f,
                                     UIFloatingText::BLOCK, 1.5f);
            });
            bus.subscribe("COMBAT_PARRY", [this](const weave::Event& e) {
                (void)e;
                floatingText->addText("Parry!", screenWidth * 0.5f, screenHeight * 0.4f,
                                     UIFloatingText::BUFF, 1.5f);
            });
            bus.subscribe("COMBAT_DODGE", [this](const weave::Event& e) {
                (void)e;
                floatingText->addText("Dodge!", screenWidth * 0.5f, screenHeight * 0.4f,
                                     UIFloatingText::MISS, 1.5f);
            });
            LOGI("UIFloatingText connected to Imperial Weave EventBus");
        }

        // Connect AnimationSubscriber to Imperial Weave EventBus
        if (animSubscriber && worldLoader) {
            animSubscriber->init(&weave::ImperialWeave::instance().getEventBus(), worldLoader.get());
            animSubscriber->subscribeToEvents();
            LOGI("AnimationSubscriber connected to Imperial Weave EventBus");
        }

        // Connect AudioSubscriber to Imperial Weave EventBus
        if (audioSubscriber && audioManager) {
            audioSubscriber->init(&weave::ImperialWeave::instance().getEventBus(), audioManager.get());
            audioSubscriber->subscribeToEvents();

            // Connect NPC position callback for 3D spatial audio
            if (npcManager) {
                audioSubscriber->setNpcPositionCallback([this](uint32_t npcId) -> glm::vec3 {
                    auto npc = npcManager->getNPC(npcId);
                    if (npc) return npc->position;
                    return glm::vec3(0.0f, 0.0f, 0.0f);
                });
            }
            LOGI("AudioSubscriber connected to Imperial Weave EventBus");
        }

        LOGI("Imperial Weave initialized successfully");

    return true;
    return true;
}

// GL objects cached in function-local statics survive across EGL context
// recreation (Activity/display resize). Names from the old context are invalid
// in the new one, and a cached old id can silently bind a new empty object
// (black) even without a GL error. Keep them at file scope so cleanup can clear
// every one (#303).
static ShaderProgram skinningShader;
static bool shaderInitialized = false;
static GLuint waterShader = 0;
static bool waterShaderInit = false;
static GLuint skyProgram = 0;
static GLuint skyVao = 0, skyVbo = 0, skyIbo = 0;
static GLsizei skyIndexCount = 0;
static bool skyInit = false;
static GLuint interiorShader = 0;
static bool interiorShaderInit = false;
static GLuint staticShader = 0;
static bool staticShaderInit = false;
static GLuint npcShader = 0;
static bool npcShaderInit = false;
// #288 LT-3b S6: fallback EGT texture and every uploaded per-part EGT texture
// id, tracked at file scope so context cleanup can release them (#303/#313).
static facegen::FaceGenTexture facegenDefaultTexture;
static std::vector<GLuint> facegenEgtTextureIds;
static GLuint objLodShader = 0;
static bool objLodShaderInit = false;
static std::unordered_map<std::string, std::shared_ptr<Mesh>> meshCache;
static std::unordered_set<std::string> unresolvedObjLodMeshes;
static GLuint terrainShader = 0;
static bool terrainShaderInit = false;
static std::unordered_map<uint32_t, GLuint> landscapeTextureCache;
static std::unordered_map<uint32_t, uint64_t> landscapeTextureUse;
static std::unordered_set<uint32_t> landscapeTextureFailures;
static uint64_t landscapeTextureFrame = 0;
static size_t landscapeTexturesLoaded = 0;
static GLuint phShader = 0;
static bool phShaderInit = false;
static GLuint phVAO = 0, phVBO = 0, phIBO = 0;
static int phIndexCount = 0;
static std::unordered_set<std::string> unresolvedNpcMeshes;
static std::unordered_set<std::string> unresolvedStaticMeshes;

        // ============================================================
        // Phase 65: Terrain rendering from TES4 LAND heightmaps
        // ============================================================
        //
        // Every exterior cell carries a 33x33 heightmap in game units (filled by
        // ESMFile::decodeTerrain and assigned in loadBSAArchives). The grid's local
        // X maps to world X and its local Y maps to world Z because the engine is
        // Y-up; this matches Cell::getTerrainHeightAt() and DistantLodManager.
        //
        // The constants live here (before loadBSAArchives) so the terrain-assign loop
        // that runs during scenario build can reference them; renderTerrainMeshes()
        // uses the same values when it builds the actual meshes.
        static const int TERRAIN_MESH_GRID = 33;
        static const float TERRAIN_MESH_CELL_SIZE = 4096.0f;
        // Landscape textures are authored to tile across the world, so UVs come from world
        // position divided by this scale rather than from 0..1 across the cell.
        static const float TERRAIN_TEXTURE_SCALE = 512.0f;
        // Bound on distinct LTEX textures kept in GPU memory. The emulator is memory
        // constrained (720 MB total PSS measured), so this is deliberately modest.
        static const size_t MAX_LANDSCAPE_TEXTURES = 48;
        // Landscape texture cache capacity. It must stay above the working set of a
        // 3x3 cell neighbourhood (9 cells x 4 base + 4 overlay bindings = 72) so
        // ordinary roaming does not evict and re-acquire every frame.
        static const size_t LANDSCAPE_TEXTURE_CACHE_LIMIT = MAX_LANDSCAPE_TEXTURES * 4;
        // pos(3) + normal(3) + uv(2) + quadrant blend weights(4) + additive layer weights(4)
        static const int TERRAIN_VERTEX_FLOATS = 16;
        // ATXT/VTXT additive layers are blended texture-by-texture; at most this many
        // distinct LTEX layers are carried per vertex. 4 keeps the vertex at 64 bytes
        // and matches the shader's uTex4..uTex7 blend slots.
        static const int TERRAIN_MAX_ADD_LAYERS = 4;

        // ATXT/VTXT paint positions are packed per quadrant as a 17x17 row-major grid
        // (position 0..288). Expand them into the dense 33x33 cell-local heightmap
        // index used by the terrain mesh vertex builder: the quadrant's 16-unit offset
        // lands the sub-grid inside the cell at the corresponding corner.
        static int quadrantPositionToCellIndex(uint16_t position, uint8_t quadrant) {
            const int quadX = static_cast<int>(position) % 17;
            const int quadY = static_cast<int>(position) / 17;
            const int cellX = quadX + ((quadrant == 1 || quadrant == 3) ? 16 : 0);
            const int cellY = quadY + ((quadrant == 2 || quadrant == 3) ? 16 : 0);
            return cellX + cellY * TERRAIN_MESH_GRID;
        }

        // Dense terrain is a cache, not the source of truth: the compact LAND
        // record stays in the ESM and the 33x33 grids are rebuilt on demand. The
        // LRU keeps residency proportional to the drawn neighbourhood instead of
        // holding every visited cell for the rest of the session.
        static std::vector<std::shared_ptr<Cell>> g_denseTerrainLru;  // front = least recently drawn
        static const size_t DENSE_TERRAIN_BUDGET = MAX_ACTIVE_CELLS + 8;

        static void touchDenseTerrain(const std::shared_ptr<Cell>& cell) {
            auto it = std::find(g_denseTerrainLru.begin(), g_denseTerrainLru.end(), cell);
            if (it != g_denseTerrainLru.end()) g_denseTerrainLru.erase(it);
            g_denseTerrainLru.push_back(cell);
        }

        // Materialise a cell's dense terrain from its compact LAND record.
        static bool expandCellTerrain(Cell& cell, const oblivion::ESMManager& esmMgr) {
            if (cell.hasDenseTerrain()) {
                cell.terrainExpanded = true;
                return true;
            }
            if (!cell.hasTerrain || cell.tesFormID == 0) return false;

            const oblivion::TerrainData* terrain = nullptr;
            for (const auto& candidate : esmMgr.getAllTerrains()) {
                if (candidate.formID == cell.tesFormID) {
                    if (!candidate.hasHeights()) return false;
                    terrain = &candidate;
                    break;
                }
            }
            if (!terrain) return false;

            cell.heightData = terrain->expandHeights();
            cell.additiveLayers.clear();
            cell.additiveLayers.reserve(terrain->addedLayers.size());
            for (const auto& layer : terrain->addedLayers) {
                TerrainAdditiveLayer dense;
                dense.textureFormID = layer.textureFormID;
                dense.quadrant = layer.quadrant;
                dense.layer = layer.layer;
                dense.opacityGrid.assign(
                    static_cast<size_t>(TERRAIN_MESH_GRID) * TERRAIN_MESH_GRID, 0.0f);
                for (size_t i = 0; i < layer.positions.size() && i < layer.opacities.size(); ++i) {
                    const size_t idx = static_cast<size_t>(
                        quadrantPositionToCellIndex(layer.positions[i], layer.quadrant));
                    dense.opacityGrid[idx] = std::max(dense.opacityGrid[idx], layer.opacities[i]);
                }
                cell.additiveLayers.push_back(std::move(dense));
            }
            cell.terrainExpanded = true;
            return true;
        }

// Shared by the synchronous and asynchronous ESM load paths so both report the
// same summary in logcat.
static void logEsmRecordCounts(AssetManager* am) {
    if (!am) {
        return;
    }
    auto& esm = am->getEsmManager();
    LOGI("Record count: %zu", esm.getRecordCount());
    LOGI("Plugin count: %zu", esm.getPluginCount());
    LOGI("CELL records: %zu", esm.findRecordsByType("CELL"));
    LOGI("NPC_ records: %zu", esm.findRecordsByType("NPC_"));
    LOGI("WEAP records: %zu", esm.findRecordsByType("WEAP"));
}

// #313: load one LTEX DDS into the landscape cache (cache-miss path). Shared by
// the deferred rebuild stepper and renderTerrainMeshes' acquire lambda so both
// keep the same failure/eviction behavior.
static GLuint loadLandscapeTextureIntoCache(AssetManager* am,
                                             const oblivion::ESMManager* esmMgr,
                                             uint32_t ltexFormID) {
    if (ltexFormID == 0 || !am || !esmMgr) return 0;
    auto cached = landscapeTextureCache.find(ltexFormID);
    if (cached != landscapeTextureCache.end()) return cached->second;
    if (landscapeTextureFailures.count(ltexFormID)) return 0;

    const oblivion::LandscapeTextureData* ltex = esmMgr->findLandscapeTexture(ltexFormID);
    GLuint textureId = 0;
    if (ltex && !ltex->iconPath.empty()) {
        auto material = am->loadDDSTexture(ltex->iconPath);
        if (material && material->hasTexture()) {
            textureId = material->getTextureId();
        }
    }
    if (textureId == 0) {
        landscapeTextureFailures.insert(ltexFormID);
        LOGW("Landscape texture unresolved for LTEX %08X (%s)",
             ltexFormID, ltex ? ltex->iconPath.c_str() : "no LTEX record");
        return 0;
    }

    if (landscapeTextureCache.size() >= LANDSCAPE_TEXTURE_CACHE_LIMIT) {
        auto victim = landscapeTextureUse.begin();
        for (auto it = landscapeTextureUse.begin(); it != landscapeTextureUse.end(); ++it) {
            if (it->second < victim->second) victim = it;
        }
        if (victim != landscapeTextureUse.end()) {
            landscapeTextureCache.erase(victim->first);
            landscapeTextureUse.erase(victim);
        }
    }
    landscapeTextureCache.emplace(ltexFormID, textureId);
    landscapeTextureUse[ltexFormID] = landscapeTextureFrame;
    ++landscapeTexturesLoaded;
    return textureId;
}

int Renderer::countPendingDeferredShaders() const {
    int n = 0;
    if (!shaderInitialized) ++n;
    if (!waterShaderInit) ++n;
    if (!skyInit) ++n;
    if (!interiorShaderInit) ++n;
    if (!staticShaderInit) ++n;
    if (!npcShaderInit) ++n;
    if (!objLodShaderInit) ++n;
    if (!terrainShaderInit) ++n;
    if (!phShaderInit) ++n;
    return n;
}

bool Renderer::initNextDeferredShader() {
    if (!shaderInitialized) { initSkinningShaderCache(); return true; }
    if (!waterShaderInit) { initWaterShaderCache(); return true; }
    if (!skyInit) { initSkyShaderCache(); return true; }
    if (!interiorShaderInit) { initInteriorShaderCache(); return true; }
    if (!staticShaderInit) { initStaticShaderCache(); return true; }
    if (!npcShaderInit) { initNpcShaderCache(); return true; }
    if (!objLodShaderInit) { initObjLodShaderCache(); return true; }
    if (!terrainShaderInit) { initTerrainShaderCache(); return true; }
    if (!phShaderInit) { initPhShaderCache(); return true; }
    return false;
}

void Renderer::queueDeferredSurfaceWork() {
    deferredLandscapeTextureIds_.clear();
    deferredTerrainCells_.clear();
    std::unordered_set<uint32_t> seenTextures;
    std::unordered_set<uint32_t> seenTerrainCells;

    auto queueTexture = [&](uint32_t ltexFormID) {
        if (ltexFormID == 0) return;
        if (landscapeTextureCache.count(ltexFormID)) return;
        if (landscapeTextureFailures.count(ltexFormID)) return;
        if (!seenTextures.insert(ltexFormID).second) return;
        deferredLandscapeTextureIds_.push_back(ltexFormID);
    };
    auto queueCell = [&](const std::shared_ptr<Cell>& cell) {
        if (!cell) return;
        if (cell->cellType != CellType::EXTERIOR) return;
        if (cell->hasTerrain && !cell->hasDenseTerrain()) {
            if (seenTerrainCells.insert(cell->cellId).second) {
                deferredTerrainCells_.push_back(cell);
            }
        }
        for (int q = 0; q < 4; ++q) queueTexture(cell->landscapeTextures[q]);
    };

    if (worldManager) {
        const auto& cells = worldManager->getActiveCells();
        for (const auto& cell : cells) queueCell(cell);
        if (auto playerCell = worldManager->getCellAt(worldManager->getPlayerPosition())) {
            queueCell(playerCell);
        }
    }

    const int pendingShaders = countPendingDeferredShaders();
    const int pendingTextures = static_cast<int>(deferredLandscapeTextureIds_.size());
    const int pendingTerrain = static_cast<int>(deferredTerrainCells_.size());
    const int pendingLayout = deferredUiLayoutPending_ ? 1 : 0;
    surfaceRebuild_.begin(pendingShaders, pendingTextures, pendingTerrain, pendingLayout);
    LOGI("SurfaceRebuild queued: shaders=%d textures=%d terrainCells=%d layoutUpdates=%d caps=%d/%d/%d/%d",
         pendingShaders, pendingTextures, pendingTerrain, pendingLayout,
         surfaceRebuild_.limits().maxShadersPerFrame,
         surfaceRebuild_.limits().maxTexturesPerFrame,
         surfaceRebuild_.limits().maxTerrainCellsPerFrame,
         surfaceRebuild_.limits().maxLayoutUpdatesPerFrame);
}

void Renderer::advanceSurfaceRebuild() {
    if (!surfaceRebuild_.beginFrame()) return;
    const int frame = surfaceRebuild_.framesElapsed();
    bool didWork = false;
    int shadersThisFrame = 0;
    int texturesThisFrame = 0;
    int terrainThisFrame = 0;

    const int shaderBudget = surfaceRebuild_.shaderBudget();
    for (int i = 0; i < shaderBudget; ++i) {
        const bool hadJob = initNextDeferredShader();
        surfaceRebuild_.consumeShader();
        ++shadersThisFrame;
        didWork = true;
        if (!hadJob) break;
    }

    if (surfaceRebuild_.layoutUpdateBudget() > 0) {
        if (deferredUiLayoutPending_) {
            applyDeferredUiLayoutResize(deferredUiLayoutWidth_, deferredUiLayoutHeight_);
        }
        surfaceRebuild_.consumeLayoutUpdate();
        didWork = true;
    }

    const oblivion::ESMManager* esmMgr = assetManager ? &assetManager->getEsmManager() : nullptr;
    while (surfaceRebuild_.textureBudget() > 0 && !deferredLandscapeTextureIds_.empty()) {
        const uint32_t ltexFormID = deferredLandscapeTextureIds_.back();
        deferredLandscapeTextureIds_.pop_back();
        loadLandscapeTextureIntoCache(assetManager.get(), esmMgr, ltexFormID);
        surfaceRebuild_.consumeTexture();
        ++texturesThisFrame;
        didWork = true;
    }

    while (surfaceRebuild_.terrainBudget() > 0 && !deferredTerrainCells_.empty()) {
        auto cell = deferredTerrainCells_.back();
        deferredTerrainCells_.pop_back();
        if (cell && esmMgr) {
            if (!cell->hasDenseTerrain()) expandCellTerrain(*cell, *esmMgr);
            touchDenseTerrain(cell);
        }
        surfaceRebuild_.consumeTerrainCell();
        ++terrainThisFrame;
        didWork = true;
    }

    if (didWork) {
        LOGI("SurfaceRebuild frame=%d consumed shaders=%d textures=%d terrainCells=%d "
             "pending=%d/%d/%d",
             frame, shadersThisFrame, texturesThisFrame, terrainThisFrame,
             surfaceRebuild_.pendingShaders(), surfaceRebuild_.pendingTextures(),
             surfaceRebuild_.pendingTerrainCells());
    }
    if (!surfaceRebuild_.isRebuilding()) {
        LOGI("SurfaceRebuild complete after %d frame(s)", surfaceRebuild_.framesElapsed());
    }
}

// #313: deferred startup job queue. Each job runs on the GL thread with the
// context current, at most one job per rendered frame. The first frame after
// initSync() is reserved for the fast startup draw so onWindowResize returns.
void Renderer::enqueueDeferredInitJob(const char* name, std::function<bool()> job) {
    deferredInitJobs_.push_back({name ? std::string(name) : std::string("job"), std::move(job)});
}

void Renderer::queueStartupDeferredJobs() {
    enqueueDeferredInitJob("localization.jpwiki", [this]() {
        if (localizationManager) localizationManager->loadJpwikiDataDeferred();
        return true;
    });
    if (!cjkFontsLoadedSync_) {
        enqueueDeferredInitJob("text.cjkFonts", [this]() {
            if (textRenderer) textRenderer->loadCjkFonts();
            return true;
        });
    }
    enqueueDeferredInitJob("ui.launcher", [this]() { return initDeferredLauncherScreen(); });
    enqueueDeferredInitJob("retro.filterShaders", [this]() {
        return retroFilter ? retroFilter->initializeShadersAndQuad() : false;
    });
    enqueueDeferredInitJob("ui.fontsA", [this]() {
        loadRemainingUiFontsA();
        return true;
    });
    enqueueDeferredInitJob("ui.fontsB", [this]() {
        loadRemainingUiFontsB();
        return true;
    });
    enqueueDeferredInitJob("core.gameManagers", [this]() {
        return initDeferredCoreManagers();
    });
    enqueueDeferredInitJob("gameData.bsaAndScenario", [this]() {
        loadBSAArchives();
        ensureScenarioBuilt();
        return true;
    });
    enqueueDeferredInitJob("ui.panelsA", [this]() { return initDeferredUiPanelsA(); });
    enqueueDeferredInitJob("ui.panelsB", [this]() { return initDeferredUiPanelsB(); });
    enqueueDeferredInitJob("ui.debug", [this]() { return initDeferredDebugUi(); });
    enqueueDeferredInitJob("console.refs.debugTools", [this]() {
        return initDeferredConsoleRefsAndDebugTools();
    });
    enqueueDeferredInitJob("options.A", [this]() { return initDeferredOptionsA(); });
    enqueueDeferredInitJob("options.B", [this]() { return initDeferredOptionsB(); });
    enqueueDeferredInitJob("saveLoadUI", [this]() { return initDeferredSaveLoadUi(); });
    enqueueDeferredInitJob("audio.script.physics", [this]() {
        return initDeferredAudioScriptPhysics();
    });
    enqueueDeferredInitJob("map.inventory", [this]() { return initDeferredMapAndInventoryUi(); });
    enqueueDeferredInitJob("lateIntegration", [this]() { return initDeferredLateIntegration(); });
    LOGI("StartupDeferred queued %zu job(s); cap=1 job/frame firstFrameSkipped=1",
         deferredInitJobs_.size());
}

bool Renderer::runNextDeferredInitJob() {
    if (deferredInitNext_ >= deferredInitJobs_.size()) return true;
    DeferredInitJob& job = deferredInitJobs_[deferredInitNext_];
    const auto jobStart = std::chrono::steady_clock::now();
    bool ok = false;
    try {
        ok = job.run ? job.run() : true;
    } catch (const std::exception& e) {
        LOGE("InitDeferred job '%s' threw: %s", job.name.c_str(), e.what());
        ok = false;
    } catch (...) {
        LOGE("InitDeferred job '%s' threw unknown", job.name.c_str());
        ok = false;
    }
    const double jobMs = std::chrono::duration<double, std::milli>(
        std::chrono::steady_clock::now() - jobStart).count();
    const size_t index = deferredInitNext_;
    ++deferredInitNext_;
    if (!ok) {
        deferredInitFailed_ = true;
        LOGE("InitDeferred job %zu/%zu '%s' FAILED in %.1f ms",
             index + 1, deferredInitJobs_.size(), job.name.c_str(), jobMs);
        return false;
    }
    LOGI("InitDeferred job %zu/%zu '%s' took %.1f ms",
         index + 1, deferredInitJobs_.size(), job.name.c_str(), jobMs);
    return true;
}

void Renderer::advanceDeferredInit() {
    if (initialized || deferredInitFailed_ || !syncInitialized_) return;
    if (!deferredInitFirstFrameSkipped_) {
        // Frame 1 after initSync() only draws the startup screen; the UI thread
        // is waiting for that first swap, so do not start a deferred job here.
        deferredInitFirstFrameSkipped_ = true;
        return;
    }
    if (deferredInitNext_ >= deferredInitJobs_.size()) {
        initialized = true;
        LOGI("InitDeferred complete: %zu job(s) in %d frame(s)",
             deferredInitJobs_.size(), deferredInitFrames_);
        return;
    }
    ++deferredInitFrames_;
    const bool ok = runNextDeferredInitJob();
    if (ok && deferredInitNext_ >= deferredInitJobs_.size()) {
        initialized = true;
        LOGI("InitDeferred complete: %zu job(s) in %d frame(s)",
             deferredInitJobs_.size(), deferredInitFrames_);
    }
}

// First-frame startup renderer: draws the synchronous launcher/loading/title
// screens while deferred startup jobs finish, so the surface is never blank and
// no world pass is skipped. World passes resume once initialized is true.
void Renderer::renderStartupOnly(float deltaTime) {
    glViewport(0, 0, static_cast<GLsizei>(screenWidth), static_cast<GLsizei>(screenHeight));
    glClearColor(0.05f, 0.05f, 0.06f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    if (!syncInitialized_) return;

    if (textRenderer) {
        textRenderer->processPendingFontRequest();
    }

    if (showLauncher && launcherScreen) {
        if (!startupLauncherAutoSkipChecked_) {
            startupLauncherAutoSkipChecked_ = true;
            const std::string dataPathNow =
                assetManager ? assetManager->getDataPath() : std::string();
            startupLauncherPathHasEsm_ =
                !dataPathNow.empty() &&
                std::ifstream(dataPathNow + "/Oblivion.esm").good();
            if (startupLauncherPathHasEsm_) {
                LOGI("Startup frame: auto-skipping launcher (data path valid)");
                showLauncher = false;
                showTitleScreen = true;
                if (titleScreen) {
                    titleScreen->initialize(localizationManager.get(), textRenderer.get());
                    loadUiFonts();
                    titleScreen->setScreenSize(static_cast<int>(screenWidth),
                                              static_cast<int>(screenHeight));
                    if (audioManager) titleScreen->setAudioManager(audioManager.get());
                }
            }
        }
        if (showLauncher) {
            launcherScreen->update(deltaTime);
            launcherScreen->render();
            return;
        }
    }

    if (loadingScreen && loadingScreen->isVisible()) {
        loadingScreen->update(deltaTime);
        loadingScreen->render();
        return;
    }

    if (showTitleScreen && titleScreen) {
        titleScreen->update(deltaTime);
        titleScreen->render();
        return;
    }
}

bool Renderer::initDeferredLauncherScreen() {
    if (launcherScreen) return true;
    // Initialize Launcher Screen (displayed before title screen)
    launcherScreen = std::make_unique<LauncherScreen>();
    launcherScreen->initialize(localizationManager.get(), textRenderer.get(),
                                   settingsManager.get(), this, assetManager.get());
    launcherScreen->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));

    // Launcher callbacks
    launcherScreen->setOnPlayCallback([this]() {
        LOGI("Launcher Play clicked - transitioning to title screen");

            // Load enabled plugins from the launcher's Data Files list
            if (assetManager && launcherScreen) {
                std::vector<std::string> enabledPlugins;
                const auto& plugins = launcherScreen->getPlugins();
                for (const auto& p : plugins) {
                    if (p.enabled) {
                        enabledPlugins.push_back(p.name);
                    }
                }
                if (!enabledPlugins.empty()) {
                    LOGI("Loading %zu enabled plugins from launcher...", enabledPlugins.size());
                    assetManager->loadPluginsFromList(enabledPlugins);

                                    // Reorder BSA archives so that later-loaded plugins' BSAs
                                    // are searched first (higher priority for asset resolution).
                                    const auto& loadOrder = assetManager->getEsmManager().getPluginLoadOrder();
                                    if (!loadOrder.empty()) {
                                        assetManager->reorderArchivesByPluginOrder(loadOrder);
                                    }
                                }
            }

            showLauncher = false;
            showTitleScreen = true;
        // Initialize title screen
        if (titleScreen) {
            titleScreen->initialize(localizationManager.get(), textRenderer.get());
            titleScreen->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
#ifdef AUDIO_SYSTEM_ENABLED
            if (audioManager) {
                titleScreen->setAudioManager(audioManager.get());
            }
#endif
        }
    });

    launcherScreen->setOnExitCallback([this]() {
        LOGI("Launcher Exit clicked - requesting app exit");
        shouldExit = true;
    });

    LOGI("LauncherScreen initialized");

    return true;
}

void Renderer::loadBSAArchives() {
    if (!assetManager) {
        LOGE("loadBSAArchives: AssetManager not initialized");
        return;
    }

    if (gameDataLoaded_) {
        LOGI("loadBSAArchives: game data already loaded, skipping");
        return;
    }
    if (esmParseInFlight_.load(std::memory_order_acquire)) {
        LOGI("loadBSAArchives: an ESM parse is in flight, skipping");
        return;
    }
    // NOTE: gameDataLoaded_ is set only after the ESM has actually been read. A
    // fresh install (`pm clear`) leaves files/data empty, and the Java side can
    // reach this before extraction finishes; marking the load complete up front
    // made that early call permanent and every later one a no-op (#161).
    //
    // init() and nativeSetDataPath() both run on the GL thread (onSurfaceCreated),
    // so this is not concurrent in practice; archivesLoading_ is cheap insurance
    // against a future caller from another thread. gameDataLoaded_ means "the ESM
    // is in"; archivesLoading_ means "a load is running right now".
    bool expected = false;
    if (!archivesLoading_.compare_exchange_strong(expected, true)) {
        LOGI("loadBSAArchives: a load is already in progress, skipping");
        return;
    }
    // Clear the in-progress flag on every exit (there are several early returns
    // below), while leaving gameDataLoaded_ false on failure so a later call retries.
    struct LoadingGuard {
        std::atomic<bool>* flag;
        ~LoadingGuard() { flag->store(false, std::memory_order_release); }
    } loadingGuard{&archivesLoading_};

    // Retail DLC installers append their archives to sArchiveList. The port has
    // no launcher, so the shipped DLC archives are appended here when they exist
    // and the INI does not list them (the default sArchiveList covers only the
    // six base archives). Order is kept: base archives, then DLC (#266).
    static const char* const kDlcArchives[] = {
        "DLCShiveringIsles - Meshes.bsa",
        "DLCShiveringIsles - Textures.bsa",
        "DLCShiveringIsles - Textures - Compressed.bsa",
        "DLCShiveringIsles - Sounds.bsa",
        "DLCShiveringIsles - Voices.bsa",
        "DLCShiveringIsles - Misc.bsa",
        "Knights.bsa",
        "DLCBattlehornCastle.bsa",
        "DLCFrostcrag.bsa",
        "DLCHorseArmor.bsa",
        "DLCMehrunesRazor.bsa",
        "DLCOrrery.bsa",
        "DLCSpellTomes.bsa",
        "DLCThievesDen.bsa",
        "DLCVileLair.bsa"
    };

    // Scan the archives only once: a retry (ESM not here yet) must not re-open
    // all 22 BSAs every second. `archivesLoaded` means "the scan ran" (true even
    // when it found none); gameDataLoaded_ means "the ESM is in".
    if (!archivesLoaded) {
        // [Archive] bInvalidateOlderFiles (default 1). With 1 a loose file wins
        // only when strictly newer than the archive; 0 keeps the archive (#264).
        if (const auto* entry = oblivion::ini_defaults::find("Archive", "bInvalidateOlderFiles")) {
            const bool enabled = std::atoi(entry->value) != 0;
            assetManager->setInvalidateOlderFiles(enabled);
            LOGI("bInvalidateOlderFiles=%d (loose vs BSA priority)", enabled ? 1 : 0);
        }
        // [Archive] sArchiveList: the INI file wins, the merged default table
        // (six base archives) answers when the file or key is missing. A
        // missing archive is skipped with one warning - DLC that is not
        // installed is the normal case, not a startup failure (#266).
        oblivion::OblivionIni ini;
        const std::string iniPath = assetManager->getDataPath() + "/Oblivion.ini";
        const bool iniFromFile = ini.load_file(iniPath);
        const oblivion::ArchiveList listed =
            oblivion::parseArchiveList(ini.get_string("Archive", "sArchiveList"));
        if (listed.truncated) {
            LOGW("sArchiveList exceeds %zu chars - truncated",
                 oblivion::kArchiveListMaxChars);
        }
        std::vector<std::string> archiveNames = listed.names;
        auto toLower = [](std::string text) {
            std::transform(text.begin(), text.end(), text.begin(),
                           [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            return text;
        };
        for (const char* dlc : kDlcArchives) {
            const std::string wanted = toLower(dlc);
            const bool alreadyListed =
                std::any_of(archiveNames.begin(), archiveNames.end(),
                            [&](const std::string& n) { return toLower(n) == wanted; });
            if (alreadyListed) {
                continue;
            }
            std::ifstream dlcFile(assetManager->getDataPath() + "/" + dlc, std::ios::binary);
            if (dlcFile.good()) {
                archiveNames.emplace_back(dlc);
            }
        }
        LOGI("Loading BSA archives (dataPath: %s, sArchiveList: %s)...",
             assetManager->getDataPath().c_str(),
             iniFromFile ? iniPath.c_str() : "built-in defaults");
        int loadedCount = 0;
        for (const auto& bsa : archiveNames) {
            if (assetManager->loadArchive(bsa)) {
                loadedCount++;
                LOGI("  [OK] Loaded BSA: %s", bsa.c_str());
            } else {
                LOGW("  [--] BSA listed but not found (skipped): %s", bsa.c_str());
            }
        }
        LOGI("Loaded %d / %zu BSA archives", loadedCount, archiveNames.size());
        // One INFO line per extension with no reader (#269). Derived from the
        // scanned entry lists, so a second scan would report the same counts.
        assetManager->logUnsupportedExtensions();
        archivesLoaded = true;
    } else {
        LOGI("loadBSAArchives: BSA scan already done, retrying the ESM load");
    }

    // BSAs are optional: the data that matters is Oblivion.esm, and a data dir
    // holding only the ESM (the emulator's layout) must still load. The load is
    // therefore NOT gated on loadedCount; the ESM extraction below decides
    // success and sets gameDataLoaded_. When it fails, gameDataLoaded_ stays
    // false so maybeRetryGameDataLoad() retries once the data arrives (#161).

        // Try loading plugins from plugins.txt for proper mod load order.
        // When plugins.txt exists, it defines the full plugin list including Oblivion.esm
        // and all active mods. Fall back to Oblivion.esm-only from BSA if not found.
        {
            const std::string pluginsTxtPath = assetManager->getDataPath() + "/plugins.txt";
            std::ifstream testFile(pluginsTxtPath);
            if (testFile.good()) {
                testFile.close();
                LOGI("plugins.txt found, loading plugins from list...");
                const int loaded = assetManager->loadPluginsFile(pluginsTxtPath);
                if (loaded > 0) {
                    LOGI("Loaded %d plugins from plugins.txt", loaded);
                }
                gameDataLoaded_ = true;
                gameDataRetryCount_ = 0;
                gameDataLoadAttempted.store(true, std::memory_order_release);
                                onGameDataLoaded();
                                ensureScenarioBuilt();
                                return;
            }
        }

        // Fall back: load Oblivion.esm from BSA archive (no plugins.txt available).
        // Extracting the plugin bytes stays on this thread because BSArchive owns a
        // single stream and is not thread safe, but the parse itself is CPU bound
        // (several seconds for Oblivion.esm), so it runs on a worker thread while the
        // launcher/title screen is already drawing. render() re-checks
        // ensureScenarioBuilt() every frame, so the world is built from real game data
        // as soon as the worker flips gameDataLoadAttempted.
        LOGI("Loading ESM game data (fallback, no plugins.txt)...");
    std::vector<uint8_t> esmBytes;
    if (!assetManager->extractEsmFromArchive("Oblivion.esm", esmBytes)) {
        if (assetManager->isLooseEsmPending()) {
            // The plugin exists but its copy has not settled (or it was rejected
            // and is unchanged). Not "missing": keep retrying without flipping the
            // missing-data state, so a copy in progress does not flash the dialog
            // or lock in the fallback world (#186).
            LOGI("Oblivion.esm is present but not ready yet (copy in progress) - retrying");
            return;
        }
        // No ESM: the data dir is empty or still being populated. Fall back and
        // keep going rather than blocking the GL thread; gameDataLoaded_ stays
        // false so maybeRetryGameDataLoad() retries once the ESM arrives (#161).
        LOGE("Oblivion.esm not found - chargen will have NO races");
        gameDataMissing_ = true;
        gameDataLoadAttempted.store(true, std::memory_order_release);
                onGameDataLoaded();
                ensureScenarioBuilt();
        return;
    }
    if (gameDataMissing_) {
        // The world was built from the fallback before the real data arrived.
        // Re-arm the defer gate so the render thread rebuilds the world - and
        // onGameDataLoaded() refills the panel's race list - only once the ESM
        // parse below has actually completed (it sets gameDataLoadAttempted).
        gameDataMissing_ = false;
        scenarioBuilt = false;
        gameDataLoadAttempted.store(false, std::memory_order_release);
    }

    LOGI("  [OK] Extracted Oblivion.esm (%zu bytes)", esmBytes.size());

        // Show loading screen during the async ESM parse
        if (loadingScreen) {
            loadingScreen->show("Loading game data...");
            loadingScreen->setProgress(0.1f);
        }

        // initialize() is idempotent, and calling it here also covers
    // nativeSetDataPath() arriving before init(), so the pool is always live by the
    // time a parse is submitted.
    if (!asyncTaskMgr_.initialize(2)) {
        LOGW("  [--] Async worker pool unavailable, parsing on the render thread");
        const bool parsed = assetManager->parseEsmFromMemory("Oblivion.esm", esmBytes);
        if (parsed) {
            gameDataLoaded_.store(true, std::memory_order_release);
            LOGI("  [OK] Loaded Oblivion.esm (accepted esm size=%zu)", esmBytes.size());
            logEsmRecordCounts(assetManager.get());
        } else {
            // Truncated or invalid: do not mark the load complete, so the retry
            // loop keeps going until the file changes (#186).
            gameDataMissing_ = true;
            LOGW("  [--] Oblivion.esm rejected (truncated or invalid); will retry");
        }
        gameDataLoadAttempted.store(true, std::memory_order_release);
                onGameDataLoaded();
                ensureScenarioBuilt();
        return;
    }
    asyncTasksReady = true;

    LOGI("Parsing Oblivion.esm on a worker thread...");
    auto esmBuffer = std::make_shared<std::vector<uint8_t>>(std::move(esmBytes));
    esmParseInFlight_.store(true, std::memory_order_release);
    asyncTaskMgr_.submitESMParse([this, esmBuffer]() {
        const size_t acceptedSize = esmBuffer->size();
        const bool ok = assetManager->parseEsmFromMemory("Oblivion.esm", *esmBuffer);
        // Release the plugin buffer as soon as the parse is done: the world build
        // only reads the parsed records.
        esmBuffer->clear();
        esmBuffer->shrink_to_fit();

        if (ok) {
            // gameDataLoaded_ means "the ESM is in", so it is only set once the
            // parse succeeded: a truncated plugin parses without error in the
            // walk, and the tail check inside the parser is what rejects it.
            gameDataLoaded_.store(true, std::memory_order_release);
            LOGI("  [OK] Loaded Oblivion.esm (async, accepted esm size=%zu)", acceptedSize);
            logEsmRecordCounts(assetManager.get());
        } else {
            gameDataMissing_.store(true, std::memory_order_release);
            LOGW("  [--] Oblivion.esm rejected (truncated or invalid); will retry");
        }
        // Release: the render thread sees the records and builds the world next frame.
        gameDataLoadAttempted.store(true, std::memory_order_release);
        esmParseInFlight_.store(false, std::memory_order_release);

                // Hide loading screen on the render thread next frame
                // (loadingScreen is not thread-safe, so we defer the hide)
            });

            // Game data load is still in flight, so this only records the intent to build.
            ensureScenarioBuilt();
        }

void Renderer::maybeRetryGameDataLoad() {
    // render() calls this every frame. A data path can be registered before the
    // background extraction (MainActivity) has populated files/data, and nothing
    // re-calls nativeSetDataPath afterwards, so without this the first (empty)
    // attempt would be final. Retry at most once a second, on the render thread,
    // so the BSA reader (not thread safe) is only ever touched from one thread.
    if (gameDataLoaded_ || g_pendingDataPath.empty()) {
        return;
    }
    if (esmParseInFlight_.load(std::memory_order_acquire)) {
        return;
    }
    // Bounded: a machine that never gets game data must not retry forever.
    constexpr int kMaxGameDataRetries = 300;   // ~5 min at 1 Hz
    if (gameDataRetryCount_ >= kMaxGameDataRetries) {
        return;
    }
    const auto now = std::chrono::steady_clock::now();
    if (now - lastGameDataRetry_ < std::chrono::milliseconds(1000)) {
        return;
    }
    lastGameDataRetry_ = now;
    ++gameDataRetryCount_;
    LOGI("Retrying game data load (%d/%d; data path present, archives not loaded)",
         gameDataRetryCount_, kMaxGameDataRetries);
    loadBSAArchives();
}

void Renderer::seedChargenRaces() {
    // spec §10.4: the panel's race selector lists the playable races. Shared by
    // setChargenUi(Panel) and the late game-data load so a fallback (empty) list
    // is replaced once the real ESM arrives.
    if (!assetManager || !raceSexPanel) {
        return;
    }
    const auto& esm = assetManager->getEsmManager();
    const auto& all = esm.getAllRaces();
    std::vector<RaceSexPanel::RaceEntry> playable;
    playable.reserve(all.size());
    for (const auto& race : all) {
        // Playable bit, the same test the original's race list walk uses
        // (DATA byte32 bit0, RE v369).
        if ((race.flags & 1u) == 0) continue;
        if (race.fullName.empty() && race.editorID.empty()) continue;
        RaceSexPanel::RaceEntry entry;
        entry.form_id = race.formID;
        entry.name = race.fullName.empty() ? race.editorID : race.fullName;
        entry.description = race.description;
        entry.maleHairCount = static_cast<int>(race.maleHairCount);
        entry.femaleHairCount = static_cast<int>(race.femaleHairCount);
        entry.eyeCount = static_cast<int>(race.eyeCount);
        // #8 stage 3b (v677): the FULL names behind the counts, in the same
        // playable-filtered order the ESM counts use (EYES flags&1; HAIR flags&1
        // and, per gender, not-male 0x02 / not-female 0x04). The value text
        // (user6) of Eyes (204) / Style (214) indexes these lists.
        for (uint32_t id : race.eyeFormIDs) {
            const auto* eye = esm.findEyes(id);
            if (!eye || (eye->flags & 1u) == 0) continue;
            entry.eyeNames.push_back(eye->fullName);
        }
        if (entry.eyeNames.empty()) {
            // #8 stage 3c (v677 §5): empty eyes list -> the global EyeDefault
            // fallback (EYES 0x27308, FULL "Blue"). No EyeDefault -> stays empty.
            if (const auto* eyeDefault = esm.findEyes(0x27308u)) {
                entry.eyeNames.push_back(eyeDefault->fullName);
            }
        }
        for (uint32_t id : race.hairFormIDs) {
            const auto* hair = esm.findHair(id);
            if (!hair || (hair->flags & 1u) == 0) continue;
            // #8 stage 3c (v677 §4): HAIR DATA bit3 (0x8) blanks the Hair Color
            // value text for that hair (KhajiitWisps etc., v666 §8).
            const uint8_t bit3 = (hair->flags & 0x08u) != 0 ? 1 : 0;
            if ((hair->flags & 0x02u) == 0) {
                entry.maleHairNames.push_back(hair->fullName);
                entry.maleHairBit3.push_back(bit3);
            }
            if ((hair->flags & 0x04u) == 0) {
                entry.femaleHairNames.push_back(hair->fullName);
                entry.femaleHairBit3.push_back(bit3);
            }
        }
        playable.push_back(std::move(entry));
    }
    if (playable.empty()) {
        LOGE("chargen: 0 playable races seeded (ESM missing or unparsed) - "
             "commit would write raceFormID=0 (#161)");
        if (gameDataMissing_) {
            showMessage("Game data was not found. Character creation has no "
                        "races to choose from.",
                        {"OK"}, nullptr);
        }
    }
    // NOTE: setAvailableRaces() resets selected_race_index_ to 0, so a re-seed
    // (game data arriving while the panel is open) drops the current selection.
    // Acceptable: the list was empty before the re-seed, so nothing is lost.
    raceSexPanel->setAvailableRaces(std::move(playable));
    // #8 stage 3b (v677 §4): Hair Color (215) value text = the GMST colour names
    // sHairColor0..15, which the ESM overrides (the EXE defaults are placeholders).
    std::vector<std::string> hairColors;
    hairColors.reserve(16);
    for (int i = 0; i < 16; ++i) {
        const auto* gs = esm.findGameSetting("sHairColor" + std::to_string(i));
        hairColors.push_back(gs ? gs->stringValue : std::string());
    }
    raceSexPanel->setHairColorNames(std::move(hairColors));
}

// #016: the original applies the initially displayed race live when the chargen
// panel opens. Apply the panel's default race once (player with no race yet) so
// the commit class guard (class == CharactergenClass 0x230E6) can skip the
// commit re-apply without inspecting the race.
void Renderer::applyInitialChargenRace() {
    if (!raceSexPanel || !npcManager || !playerController) return;
    if (!playerController->getPlayer()) return;
    Player* player = playerController->getPlayer().get();
    const uint32_t raceID = raceSexPanel->selectedRaceFormID();
    if (!chargen::applyInitialRaceOnOpen(npcManager.get(), *player, raceID)) {
        return;
    }
    raceSexPanel->setCurrentRaceFormID(player->raceFormID);
    LOGI("chargen race initial apply: race=0x%08X str=%d end=%d "
         "hp=%.0f/%.0f height=%.3f weight=%.3f",
         player->raceFormID, player->attributes.Strength,
         player->attributes.Endurance, player->health, player->maxHealth,
         player->raceHeight, player->raceWeight);
}

// #288 LT-3a S2: chargen slider -> FaceGen coefficient input (v1012 §3).
// The initial block is the selected RACE's FGGS/FGGA/FGTS (the chargen actor
// has no NPC_ arrays yet); PNAM/UNAM (RACE+0xa0/+0xa4) are the Shape clamps.
void Renderer::ensureChargenFaceGenInput() {
    if (!raceSexPanel || !assetManager) return;
    const uint32_t raceID = raceSexPanel->selectedRaceFormID();
    if (raceID == 0) return;
    if (chargenFaceGenReady_ && chargenFaceGenRaceID_ == raceID) return;
    if (chargenSiCtl_.groups[0].empty()) {
        if (!facegen::loadSiCtl(*assetManager, chargenSiCtl_)) return;
    }
    const oblivion::RaceData* race =
        assetManager->getEsmManager().findRace(raceID);
    if (!race) return;
    facegen::FaceGenCoefficients base;
    base.geometrySymmetric = race->fggs;
    base.geometryAsymmetric = race->fgga;
    base.textureSymmetric = race->fgts;
    chargenFaceGenReady_ = chargenFaceGenInput_.initialize(
        chargenSiCtl_, base, race->facegenMainClamp, race->facegenFaceClamp);
    chargenFaceGenRaceID_ = raceID;
    if (chargenFaceGenReady_) {
        LOGI("facegen chargen input: race=0x%08X clamp=%.3f/%.3f groups=%zu/%zu/%zu",
             raceID, race->facegenMainClamp, race->facegenFaceClamp,
             chargenSiCtl_.groups[0].size(), chargenSiCtl_.groups[1].size(),
             chargenSiCtl_.groups[2].size());
    }
}

void Renderer::onChargenSliderChanged(int sliderOrdinal, float uiValue) {
    ensureChargenFaceGenInput();
    if (!chargenFaceGenReady_) return;
    const facegen::ChargenSliderUpdate update =
        chargenFaceGenInput_.onSliderChanged(sliderOrdinal, uiValue);
    if (update.kind == facegen::ChargenSliderKind::None) return;
    const char* kind = update.kind == facegen::ChargenSliderKind::Shape
                           ? "shape"
                           : "tone";
    LOGI("facegen chargen slider: ordinal=%d kind=%s selector=%d control=%d "
         "u=%.4f target=%.4f delta0=%.6f/%.6f/%.6f",
         sliderOrdinal, kind, update.selector, update.controlIndex, uiValue,
         update.target, update.delta.geometrySymmetric[0],
         update.delta.geometryAsymmetric[0], update.delta.textureSymmetric[0]);
}

void Renderer::onGameDataLoaded() {
    // Load game systems from ESM data (called after ESM parse completes)
    if (inventoryManager && assetManager) {
        inventoryManager->loadItemsFromESM(assetManager->getEsmManager());
    }
    if (combatManager && assetManager) {
        combatManager->loadWeaponsFromESM(assetManager->getEsmManager());
    }
    if (enchantingSystem && assetManager) {
        enchantingSystem->loadEnchantmentsFromESM(assetManager->getEsmManager());
    }
    // Load faction data for crime/reputation system
        if (assetManager) {
            game::CrimeReputationSystem::getInstance().loadFactionsFromESM(
                &assetManager->getEsmManager());
        }
    // If the panel is already open (a late game-data load), refill its race list
    // now that the ESM has been parsed; it was empty when the panel opened. Skip
    // while the data is still missing: this runs on every 1 Hz retry, and
    // seedChargenRaces() opens a modal when the list is empty, which would
    // re-open the dialog every second (soft-lock). setChargenUi() shows it once
    // when the panel opens instead.
    if (isPanelChargenActive() && !gameDataMissing_) {
        seedChargenRaces();
        applyInitialChargenRace();
    }
}

void Renderer::ensureScenarioBuilt() {
    if (scenarioBuilt) {
        return;
    }

    // The Java side registers the data path before init(). While that load is
    // still pending, wait so the world is built from real game data instead of
    // the hardcoded fallback scenario. The async ESM parse also lands here.
    const bool dataExpected = !g_pendingDataPath.empty() || gameDataLoadAttempted;
    if (dataExpected && !gameDataLoadAttempted) {
        // render() re-runs this every frame while the parse is in flight, so only
        // report the deferral once.
        if (!scenarioBuildDeferred) {
            scenarioBuildDeferred = true;
            LOGI("Scenario build deferred until game data load completes");
        }
        return;
    }
    scenarioBuildDeferred = false;

    scenarioBuilt = true;

        // Load game systems from ESM data (render thread, after ESM parse completes)
        if (gameDataLoadAttempted) {
            onGameDataLoaded();
        }
        // Reset the retry budget on the render thread (the worker that parsed must
        // not write it): a rejected plugin keeps its retries, an accepted one
        // starts from zero (#186).
        if (gameDataLoaded_) {
            gameDataRetryCount_ = 0;
        }

        createTestScenario();
}

    // ============================================================================
    // ESM to runtime AI package conversion (Phase 65: AI package wiring).
    //
    // The retail ESM's PACK records describe authored daily schedules (sleep at
    // night, eat at noon, wander the market square, ...). These helpers translate
    // an actor base record's AIPackageData list into the runtime ai::AIPackage
    // form consumed by AIScheduler, so placed actors follow their true schedules
    // instead of the generic default.
    //
    // Known limitations handled here:
    //  * Bare PKID placeholders (resolved == false) are skipped.
    //  * PLDT type 0 (REFR) locations resolve only through exterior references:
    //    interior cells are never registered in the world manager and their
    //    reference positions are cell-relative rather than absolute.
    //  * Package types that ship no dedicated executor (Find/Ambush/...) degrade
    //    to SAND_BOX so the NPC idles instead of behaving oddly.
    // ============================================================================
    namespace {

    constexpr uint32_t kPlayerFormID = 0x14;            // Oblivion's player actor FormID
    constexpr float kPackageRadiusFallback = 300.0f;    // market-square scale

    ai::PackageType ToRuntimePackageType(uint8_t esmType) {
        switch (esmType) {
            case 1: return ai::PackageType::FOLLOW;
            case 2: return ai::PackageType::ESCORT;
            case 3: return ai::PackageType::EAT;
            case 4: return ai::PackageType::SLEEP;
            case 5: return ai::PackageType::WANDER;
            case 6: return ai::PackageType::TRAVEL;
            case 7: return ai::PackageType::ACCOMPANY;
            case 8: return ai::PackageType::USE_ITEM;
            default: return ai::PackageType::SAND_BOX;
        }
    }

    // Priority ladder for the authored schedule types. A package with an explicit
    // time window outranks its unconstrained sibling so the NPC actually leaves
    // for the tavern at midday rather than idling.
    uint8_t RuntimePriorityFor(ai::PackageType type, bool timeConstrained) {
        uint8_t priority = 20;
        switch (type) {
            case ai::PackageType::SLEEP:            priority = 60; break;
            case ai::PackageType::EAT:              priority = 55; break;
            case ai::PackageType::FOLLOW:
            case ai::PackageType::ESCORT:
            case ai::PackageType::ACCOMPANY:        priority = 50; break;
            case ai::PackageType::TRAVEL:           priority = 40; break;
            case ai::PackageType::WANDER:           priority = 30; break;
            default:                                priority = 20; break;
        }
        if (timeConstrained) {
            priority = static_cast<uint8_t>(std::min<int>(100, priority + 10));
        }
        return priority;
    }

    // Map placed actor reference FormID -> base NPC_/CREA FormID for PTDT
    // type 0 (Specific reference). Only ACHR/ACRE refs (3,663) are needed.
    std::unordered_map<uint32_t, uint32_t> BuildActorReferenceBaseMap(
        const oblivion::ESMManager& esmMgr) {
        std::unordered_map<uint32_t, uint32_t> map;
        const auto& refs = esmMgr.getAllReferences();
        for (const auto& ref : refs) {
            if (ref.refType != 0 && ref.formID != 0) {
                map.emplace(ref.formID, ref.baseFormID);
            }
        }
        return map;
    }

    // Resolve a PLDT location to engine world space. Type 1 targets a CELL (grid
    // origin becomes a world coordinate), type 0 a REFR which is only usable when
    // its FormID is present in the exterior reference position map (absolute world
    // space). Returns false when no usable position can be derived.
    bool TryResolvePackageLocation(const oblivion::ESMManager& esmMgr,
                                   const oblivion::AIPackageData& src,
                                   const std::unordered_map<uint32_t, glm::vec3>& refPositions,
                                   glm::vec3& outPos) {
        if (src.locationType == 1) {
            const oblivion::CellData* cell = esmMgr.findCell(src.locationFormID);
            if (cell && cell->isExterior) {
                // Grid origin plus half a cell, matching WorldManager cell centers.
                outPos = glm::vec3(static_cast<float>(cell->gridX) * 4096.0f + 2048.0f,
                                   0.0f,
                                   static_cast<float>(cell->gridY) * 4096.0f + 2048.0f);
                return true;
            }
            return false;
        }
        if (src.locationType == 0) {
            const auto it = refPositions.find(src.locationFormID);
            if (it != refPositions.end()) {
                outPos = it->second;
                return true;
            }
        }
        return false;
    }

    // Build the runtime schedule for an actor base record. An empty result means
    // "no authored schedule" and the caller keeps AIScheduler's default schedule.
    std::vector<ai::AIPackage> BuildPackagesFromESM(
        const oblivion::ESMManager& esmMgr,
        uint32_t baseFormID,
        const std::unordered_map<uint32_t, glm::vec3>& refPositions,
        const std::unordered_map<uint32_t, uint32_t>& actorRefBases,
        const NpcManager& npcMgr) {
        std::vector<ai::AIPackage> result;

        // NPC_ records are the common case; CREA creatures fall back to their own
        // package list. Only records that actually reference packages apply.
        const std::vector<oblivion::AIPackageData>* src = nullptr;
        if (const oblivion::NPCData* npc = esmMgr.findNPC(baseFormID)) {
            if (!npc->aiPackages.empty()) src = &npc->aiPackages;
        }
        if (!src) {
            if (const oblivion::CreatureData* crea = esmMgr.findCreature(baseFormID)) {
                if (!crea->aiPackages.empty()) src = &crea->aiPackages;
            }
        }
        if (!src) return result;

        result.reserve(src->size());
        uint32_t nextId = 1;
        for (const oblivion::AIPackageData& entry : *src) {
            if (!entry.resolved) continue;  // bare PKID placeholder, no PACK record

            const bool timeConstrained = (entry.startHour != 0xFF);
            const bool scheduleConstrained =
                timeConstrained || entry.scheduleDayOfWeek != 0xFF ||
                entry.scheduleMonth != 0xFF || entry.scheduleDate != 0;
            const ai::PackageType type = ToRuntimePackageType(entry.packageType);
            const uint8_t priority = RuntimePriorityFor(type, timeConstrained);

            ai::AIPackage pkg;
            pkg.packageId = nextId++;
            pkg.type = type;
            pkg.priority = priority;
            pkg.flags = entry.packageFlags;

            // PSDT: month / dow pattern / date / time window (v932/v944).
            // 0x568EB0 runs only when PSDT time != 0xFF; a raw duration 0 is a
            // point window at that hour, not all-day. An any-time schedule is
            // encoded as [0, 24) so the calendar checks still apply.
            if (scheduleConstrained) {
                pkg.schedule.enabled = true;
                pkg.schedule.startHour =
                    timeConstrained ? static_cast<float>(entry.startHour) : 0.0f;
                pkg.schedule.durationHours =
                    timeConstrained ? static_cast<float>(entry.scheduleDuration) : 24.0f;
                pkg.schedule.dayMask = 0x7F;
                pkg.schedule.month = entry.scheduleMonth;
                pkg.schedule.dayOfWeekPattern = entry.scheduleDayOfWeek;
                pkg.schedule.date = entry.scheduleDate;
            }

            // PLDT location type/radius (v932): type 2/3 are actor-relative and
            // resolved at execution time from the NPC's current/editor location.
            pkg.data.locationType = entry.locationType;
            pkg.data.locationRadius =
                entry.locationRadius > 0 ? static_cast<float>(entry.locationRadius)
                                         : kPackageRadiusFallback;
            glm::vec3 place;
            const bool hasPlace = TryResolvePackageLocation(esmMgr, entry, refPositions, place);
            const bool runtimeAnchor =
                entry.locationType == 2 || entry.locationType == 3;
            if (hasPlace || runtimeAnchor) pkg.data.hasLocationAnchor = true;

            // PTDT target kind (0 Specific reference, 1 Object ID, 2 Object type).
            pkg.data.targetKind = entry.targetKind;
            pkg.data.targetCount = entry.targetCount;
            uint32_t targetId = 0;
            if (entry.targetKind == 0 && entry.targetFormID != 0) {
                pkg.data.targetRefFormID = entry.targetFormID;
                auto it = actorRefBases.find(entry.targetFormID);
                if (it != actorRefBases.end()) {
                    pkg.data.targetBaseFormID = it->second;
                    if (it->second != kPlayerFormID) {
                        if (auto target = npcMgr.getNpcByFormID(it->second)) {
                            targetId = target->npcId;
                        }
                    }
                }
                pkg.conditionTargetFormID = entry.targetFormID;
            } else if (entry.targetKind == 1 && entry.targetFormID != 0) {
                pkg.data.targetBaseFormID = entry.targetFormID;
                if (entry.targetFormID != kPlayerFormID) {
                    if (auto target = npcMgr.getNpcByFormID(entry.targetFormID)) {
                        targetId = target->npcId;
                    }
                }
                // 0x569E60 returns a target FormID only for PTDT type 0.
            } else if (entry.targetKind == 2) {
                pkg.data.targetBaseFormID = 0;  // numeric object type, not a FormID
            }

            switch (type) {
                case ai::PackageType::TRAVEL:
                    if (!hasPlace && !runtimeAnchor) continue;
                    if (hasPlace) pkg.data.destination = place;
                    break;
                case ai::PackageType::EAT:
                case ai::PackageType::SLEEP: {
                    if (!hasPlace && !runtimeAnchor) continue;
                    if (hasPlace) {
                        if (type == ai::PackageType::SLEEP) {
                            pkg.data.bedPosition = place;
                        } else {
                            pkg.data.destination = place;
                        }
                        pkg.conditions.location.enabled = true;
                        pkg.conditions.location.position = place;
                        pkg.conditions.location.radius = pkg.data.locationRadius;
                    }
                    if (type == ai::PackageType::SLEEP) {
                        pkg.data.sleepDuration =
                            entry.scheduleDuration > 0 ? static_cast<float>(entry.scheduleDuration) : 8.0f;
                    } else {
                        pkg.data.eatDuration =
                            entry.scheduleDuration > 0 ? static_cast<float>(entry.scheduleDuration) : 1.0f;
                    }
                    break;
                }
                case ai::PackageType::FOLLOW:
                case ai::PackageType::ESCORT:
                case ai::PackageType::ACCOMPANY:
                    if (type == ai::PackageType::ESCORT && !hasPlace && !runtimeAnchor) continue;
                    pkg.data.targetId = targetId;  // 0 resolves to the player
                    if (type == ai::PackageType::ESCORT && hasPlace) {
                        pkg.data.destination = place;
                    }
                    break;
                case ai::PackageType::WANDER:
                    pkg.data.wanderRadius = pkg.data.locationRadius;
                    if (hasPlace) pkg.data.destination = place;
                    break;
                case ai::PackageType::USE_ITEM:
                case ai::PackageType::SAND_BOX:
                default:
                    // No executor for these yet; sandbox keeps the actor idling.
                    pkg.data.sandboxRadius = 15.0f;
                    break;
            }

            result.push_back(pkg);
        }
        return result;
    }

    }  // namespace

    void Renderer::createTestScenario() {
        LOGI("=== createTestScenario() START ===");

    // Safety checks
    if (!worldManager) {
        LOGE("ERROR: worldManager is null in createTestScenario()");
        return;
    }

    if (!questManager) {
        LOGE("ERROR: questManager is null in createTestScenario()");
        return;
    }

    if (!combatManager) {
        LOGE("ERROR: combatManager is null in createTestScenario()");
        return;
    }

    if (!spellManager) {
        LOGE("ERROR: spellManager is null in createTestScenario()");
        return;
    }

    NpcManager* npcMgr = worldManager->getNpcManager();
    if (!npcMgr) {
        LOGE("ERROR: getNpcManager() returned null");
        return;
    }

    // Check if we have real ESM data loaded
    const auto& esmMgr = assetManager->getEsmManager();
    bool hasEsmData = (esmMgr.getPluginCount() > 0);

    if (hasEsmData) {
        LOGI("=== Building world from ESM data ===");

        // Phase 66: Drive the sky/weather presets from the real WTHR records so
        // the sky dome uses Oblivion's authored colours instead of the
        // hardcoded fallbacks.
        if (skyWeatherSystem) {
            const int wthrApplied = skyWeatherSystem->loadFromESM(esmMgr.getAllWeathers());
            skyWeatherSystem->loadClimatesFromESM(esmMgr.getAllClimates());
            LOGI("SkyWeatherSystem: %d WTHR records applied from ESM (%zu CLMT)",
                 wthrApplied, esmMgr.getAllClimates().size());
        }

        // Wire the ESM manager into the NPC manager so actors can be created
        // from ACHR/ACRE records (NPC_ and CREA base records).
        npcMgr->setESMManager(&esmMgr);

        // 1. Load CELL records into WorldManager. Start from a clean world so
        // the procedural test cells cannot collide with real ESM coordinates.
        worldManager->clearAllCells();

        const auto& esmCells = esmMgr.getAllCells();

        // Pick the worldspace that owns the most cells. That is the main
        // continent (Tamriel); the remainder are test/utility worldspaces whose
        // coordinates would overlap the continent grid.
        std::unordered_map<uint32_t, size_t> worldspaceCellCounts;
        for (const auto& cell : esmCells) {
            if (cell.isExterior) {
                worldspaceCellCounts[cell.worldspaceID]++;
            }
        }
        uint32_t mainWorldspace = 0;
        size_t mainWorldspaceCells = 0;
        for (const auto& entry : worldspaceCellCounts) {
            if (entry.second > mainWorldspaceCells) {
                mainWorldspaceCells = entry.second;
                mainWorldspace = entry.first;
            }
        }
        worldManager->setCurrentWorldspace(mainWorldspace);
        LOGI("Loading %zu cells from ESM data (%zu worldspaces, main=0x%08X with %zu cells)",
             esmCells.size(), worldspaceCellCounts.size(), mainWorldspace, mainWorldspaceCells);

        // v1023: select the main worldspace's climate (0 / absent -> engine
        // DefaultClimate 0x0000015F) so the CLMT WLST transition drives the sky,
        // and resolve the decoded WTHR MODL / CLMT MODL / CLMT GNAM assets.
        if (skyWeatherSystem) {
            uint32_t climateFormID = 0;
            if (const auto* ws = esmMgr.findWorld(mainWorldspace)) {
                climateFormID = ws->climateFormID;
            }
            if (climateFormID == 0) {
                climateFormID = engine::SkyWeatherSystem::kDefaultClimateFormID;
            }
            const bool climateOk = skyWeatherSystem->setClimate(climateFormID);
            size_t wthrModlPaths = 0, wthrModlFound = 0;
            size_t clmtModlPaths = 0, clmtModlFound = 0;
            size_t clmtGnamPaths = 0, clmtGnamFound = 0;
            if (assetManager) {
                for (const auto& w : esmMgr.getAllWeathers()) {
                    if (w.precipitationModelPath.empty()) continue;
                    ++wthrModlPaths;
                    if (assetManager->fileExists(w.precipitationModelPath)) ++wthrModlFound;
                }
                for (const auto& c : esmMgr.getAllClimates()) {
                    if (!c.starsModelPath.empty()) {
                        ++clmtModlPaths;
                        if (assetManager->fileExists(c.starsModelPath)) ++clmtModlFound;
                    }
                    if (!c.glareTexturePath.empty()) {
                        ++clmtGnamPaths;
                        if (assetManager->fileExists(c.glareTexturePath)) ++clmtGnamFound;
                    }
                }
            }
            LOGI("SkyWeatherSystem: climate 0x%08X %s weather=0x%08X MODB=%.2f "
                 "WTHR_MODL=%zu/%zu CLMT_MODL=%zu/%zu CLMT_GNAM=%zu/%zu",
                 climateFormID, climateOk ? "applied" : "missing",
                 skyWeatherSystem->getWeatherFormID(),
                 skyWeatherSystem->getCurrentPrecipitationBoundRadius(),
                 wthrModlFound, wthrModlPaths, clmtModlFound, clmtModlPaths,
                 clmtGnamFound, clmtGnamPaths);
        }

        size_t interiorCells = 0;
        size_t otherWorldspaceCells = 0;
        size_t registeredCells = 0;

        // LAND data is keyed by its owning cell. Build the lookup before the cell
        // pass so that when two cells claim the same grid square we can keep the
        // one that actually carries terrain. Oblivion contains such a pseudo-cell
        // at (0,0) (0x00023777, no LAND) next to the real Wilderness02 (0x0000808B).
        std::unordered_map<uint32_t, const oblivion::TerrainData*> terrainByCell;
        for (const auto& terrain : esmMgr.getAllTerrains()) {
            if (terrain.hasHeights()) {
                terrainByCell[terrain.formID] = &terrain;
            }
        }

        size_t duplicateCoords = 0;
        std::unordered_map<uint64_t, const oblivion::CellData*> cellByCoord;
        for (const auto& cell : esmCells) {
            if (!cell.isExterior) {
                ++interiorCells;
                continue;
            }
            if (mainWorldspace != 0 && cell.worldspaceID != mainWorldspace) {
                ++otherWorldspaceCells;
                continue;
            }

            uint64_t key = (static_cast<uint64_t>(static_cast<uint32_t>(cell.gridX)) << 32) |
                           static_cast<uint32_t>(cell.gridY);
            auto it = cellByCoord.find(key);
            if (it == cellByCoord.end()) {
                cellByCoord[key] = &cell;
                continue;
            }
            ++duplicateCoords;
            const bool newHasTerrain = terrainByCell.count(cell.formID) != 0;
            const bool currentHasTerrain = terrainByCell.count(it->second->formID) != 0;
            if (newHasTerrain && !currentHasTerrain) {
                it->second = &cell;
            }
        }

                    // Water is strictly per-cell from the XCLW subrecord. ESM analysis proved
        // Oblivion keeps no WRLD-level water plane: WNAM is the parent worldspace
        // reference (not a WATR color) and no WHGT exists, so there is no
        // default-water fallback for the root worldspace.
        LOGI("Main worldspace 0x%08X: per-cell XCLW water only (no WRLD default)",
             mainWorldspace);

        for (const auto& entry : cellByCoord) {
            const oblivion::CellData* cell = entry.second;
            if (registeredCells < 8) {
                LOGI("  Cell: 0x%08X '%s' (%s) grid=[%d,%d]",
                     cell->formID, cell->editorID.c_str(),
                     cell->fullName.c_str(), cell->gridX, cell->gridY);
            }
            if (auto worldCell = worldManager->addCellFromESM(
                                     cell->gridX, cell->gridY,
                                     cell->editorID, cell->fullName,
                                     cell->formID, cell->isExterior, cell->worldspaceID)) {
                // Water is strictly per-cell from the XCLW subrecord; only a positive
                // height means a drawable surface (negative sentinels were
                // mapped to NaN during decodeCell).
                if (cell->hasWaterLevel && !std::isnan(cell->waterLevel)) {
                    worldCell->waterLevel = cell->waterLevel;
                    worldCell->hasWater = true;
                    worldCell->waterTypeFormID = cell->waterTypeFormID;
                } else {
                    worldCell->hasWater = false;
                }
                ++registeredCells;
            }
        }
        LOGI("Registered %zu exterior cells (%zu interior skipped, %zu other worldspaces skipped, %zu duplicate grid squares)",
             registeredCells, interiorCells, otherWorldspaceCells, duplicateCoords);

        // 2. Build lookup: baseFormID → NPCData for reference resolution
        std::unordered_map<uint32_t, const oblivion::NPCData*> npcLookup;
        const auto& esmNpcs = esmMgr.getAllNPCs();
        for (const auto& npc : esmNpcs) {
            npcLookup[npc.formID] = &npc;
        }

        // 2b. Index exterior reference positions so PACK location targets
                // (PLDT type 0) can be resolved without repeated linear scans.
                const auto& refs = esmMgr.getAllReferences();
                std::unordered_map<uint32_t, glm::vec3> exteriorRefPositions;
                const auto actorRefBases = BuildActorReferenceBaseMap(esmMgr);
                {
                    exteriorRefPositions.reserve(refs.size());
                    for (const auto& ref : refs) {
                        // Same exterior-only rule as the placement loop below:
                        // registered main-worldspace cells, plus actor refs in the
                        // main worldspace whose owning cell is the world-persistent
                        // pseudo-cell that has no LAND and is not registered.
                        const bool mainWorldActor =
                            ref.refType != 0 && ref.worldspaceFormID != 0 &&
                            ref.worldspaceFormID == mainWorldspace;
                        if (!worldManager->getCellByFormID(ref.cellFormID) && !mainWorldActor) continue;
                        exteriorRefPositions.emplace(
                            ref.formID,
                            glm::vec3(ref.position.x, ref.position.z, ref.position.y));
                    }
                    LOGI("Indexed %zu exterior reference positions for AI package locations",
                         exteriorRefPositions.size());
                }

                // 3. Process REFR/ACHR/ACRE references to place actors and objects
        LOGI("Processing %zu references from ESM data (ACHR=%zu, ACRE=%zu, REFR=%zu)",
             refs.size(), esmMgr.getNpcReferenceCount(), esmMgr.getCreatureReferenceCount(),
             refs.size() - esmMgr.getNpcReferenceCount() - esmMgr.getCreatureReferenceCount());
        size_t placedActors = 0;
        size_t placedObjects = 0;
        // Phase 65 (a) static-object census: how many exterior REFR references
        // resolve to a real NIF path through the base record.
        size_t resolvedObjectRefs = 0;   // model path non-empty
        size_t resolvedStatics = 0;      // of those, base type is STAT
        size_t unresolvedObjectRefs = 0; // no base record / no model / UNKNOWN
        size_t skippedInteriorRefs = 0;
        size_t skippedForeignRefs = 0;
        for (const auto& ref : refs) {
            // Exterior references are the only ones we can place: their DATA
            // position is absolute world space, whereas interior references are
            // relative to their cell origin. A reference is exterior exactly when
            // its owning cell is one of the registered (main worldspace) cells.
            auto worldCell = worldManager->getCellByFormID(ref.cellFormID);
            if (!worldCell) {
                // Main-worldspace actor refs can live under the world-persistent
                // pseudo-cell 0x00023777 (CellChild group at grid 0,0 with no
                // LAND): the cell registry drops that cell in favour of the real
                // (0,0) cell, but their DATA positions are absolute world
                // coordinates and the refs are placed world-wide. Keep them.
                const bool mainWorldActor =
                    ref.refType != 0 && ref.worldspaceFormID != 0 &&
                    ref.worldspaceFormID == mainWorldspace;
                if (!mainWorldActor) {
                    // Interior cells are never registered; other worldspaces were
                    // filtered out during cell registration.
                    if (ref.cellFormID != 0) { ++skippedInteriorRefs; }
                    else { ++skippedForeignRefs; }
                    continue;
                }
            }
            // XESP / initially-disabled refs are not placed while disabled (v943).
            if (!ref.isEnabled()) continue;

            // The ESM stores positions Z-up (X = east, Y = north, Z = height);
            // the engine renders Y-up, so the height axis is swapped here.
            const glm::vec3 worldPos(ref.position.x, ref.position.z, ref.position.y);
            const glm::vec3 worldRot(ref.rotation.x, ref.rotation.z, ref.rotation.y);

            if (ref.refType != 0) {
                // ACHR (NPC) / ACRE (creature) placed actor
                auto npcPtr = npcMgr->createNPCFromESM(ref.baseFormID, worldPos);
                if (npcPtr) {
                    npcPtr->rotation = worldRot;
                    npcPtr->updateModelMatrix();
                    if (aiScheduler) {
                                        // Phase 65 wires the authored PACK schedule where present.
                                        auto pkgs = BuildPackagesFromESM(esmMgr, ref.baseFormID,
                                                                         exteriorRefPositions, actorRefBases, *npcMgr);
                                        if (pkgs.empty()) {
                                            aiScheduler->registerNPC(npcPtr->npcId);
                                        } else {
                                            aiScheduler->registerNPC(npcPtr->npcId, pkgs);
                                        }
                                    }
                                    placedActors++;
                                        if (placedActors <= 8) {
                                            LOGI("  Placed %s: 0x%08X '%s' at (%.1f, %.1f, %.1f)",
                             ref.refType == 1 ? "NPC" : "Creature",
                             ref.formID, npcPtr->name.c_str(),
                             worldPos.x, worldPos.y, worldPos.z);
                    }
                }
                continue;
            }

            auto it = npcLookup.find(ref.baseFormID);
            if (it != npcLookup.end()) {
                const oblivion::NPCData* npcData = it->second;
                auto npcPtr = npcMgr->createNPC(
                    npcData->fullName.empty() ? npcData->editorID : npcData->fullName,
                    worldPos);
                if (npcPtr) {
                    npcPtr->status.initialize(
                        static_cast<float>(npcData->health),
                        static_cast<float>(npcData->magicka),
                        npcData->level);
                    npcPtr->rotation = worldRot;
                    npcPtr->meshAssetPath = npcMgr->resolveNpcMeshPath(*npcData);
                    npcPtr->updateModelMatrix();

                                        // Register ESM NPC with AI Scheduler (Phase 35: Radiant AI);
                                        // Phase 65 supplies the authored PACK schedule where one exists.
                                        if (aiScheduler) {
                                            auto pkgs = BuildPackagesFromESM(esmMgr, ref.baseFormID,
                                                                             exteriorRefPositions, actorRefBases, *npcMgr);
                                            if (pkgs.empty()) {
                                                aiScheduler->registerNPC(npcPtr->npcId);
                                            } else {
                                                aiScheduler->registerNPC(npcPtr->npcId, pkgs);
                                            }
                                        }
                                        placedActors++;
                                        if (placedActors <= 8) {
                                            LOGI("  Placed NPC: 0x%08X '%s' at (%.1f, %.1f, %.1f)",
                             ref.formID, npcData->fullName.c_str(),
                             worldPos.x, worldPos.y, worldPos.z);
                    }
                }
            } else {
                // Phase 65 (a): resolve this exterior REFR into a WorldObject so
                // the engine can actually draw it. The base record (STAT/DOOR/...)
                // carries the NIF path; all model resolution is deferred, only the
                // path is captured here.
                ++placedObjects;
                const auto objType = objectPlacer->resolveObjectType(ref.baseFormID, esmMgr);
                auto obj = std::make_shared<WorldObject>();
                obj->objectId = ref.formID;
                obj->modelPath = objectPlacer->resolveModelPath(ref.baseFormID, objType, esmMgr);
                if (!obj->modelPath.empty()) {
                    ++resolvedObjectRefs;
                    if (objType == ObjectPlacer::ObjectType::STATIC) {
                        ++resolvedStatics;
                    }
                    obj->objectName =
                        objectPlacer->resolveObjectName(ref.baseFormID, objType, esmMgr);
                } else {
                    // A record exists but the base has no NIF path (e.g. an
                    // unmapped type) or no base was found at all.
                    ++unresolvedObjectRefs;
                    obj->objectName = "Unknown";
                }

                // ESM exterior coordinates are Z-up world space; the engine is
                // Y-up, so the height axis is swapped before placing, exactly as
                // the actor placement above does.
                obj->position = worldPos;
                obj->rotation = worldRot;
                obj->scale = ref.scale > 0.0f ? ref.scale : 1.0f;
                obj->isStatic = true;
                obj->isInteractable = false;
                worldCell->staticObjects.push_back(obj);
            }
        }
        LOGI("Placed %zu actors and %zu object references (%zu resolved to a model, %zu STAT, %zu unresolvable; %zu interior refs skipped, %zu unowned refs skipped)",
             placedActors, placedObjects, resolvedObjectRefs, resolvedStatics,
             unresolvedObjectRefs, skippedInteriorRefs, skippedForeignRefs);

        // 3b. Wire door transitions. This must run here, not during cell
        // registration: XTEL resolution needs the full reference *and* cell
        // lists, and doors live in interior cells that the world build skips.
        registerEsmDoors();

        // Load DIAL/INFO dialogue trees now that the actors exist, so faction
        // memberships can be resolved for topic filtering.
        loadDialoguesFromESM();

        // Wire the book reader and quest flow controller to the same ESM data.
        if (bookReader) {
            bookReader->initialize(&esmMgr);
            LOGI("BookReader bound to ESMManager (%zu books available)",
                 esmMgr.getAllBooks().size());
        }
        loadQuestsFromESM();

        // 4. Load LAND terrain data and assign to cells
        const auto& terrains = esmMgr.getAllTerrains();
        LOGI("Loading %zu terrain records from ESM data", terrains.size());
        size_t assignedTerrains = 0;
        size_t orphanTerrains = 0;
        size_t compactAdditiveLayers = 0;
        for (const auto& terrain : terrains) {
            if (!terrain.hasHeights()) continue;

            auto cell = worldManager->getCellByFormID(terrain.formID);
            if (cell) {
                // Only the compact facts are recorded here. Expanding all 14,686
                // Tamriel cells up front cost ~64 MB of heights plus ~1.3 GB of
                // ATXT/VTXT opacity grids while a handful are ever drawn, so
                // renderTerrainMeshes() materialises the dense form on demand.
                cell->hasTerrain = true;
                cell->terrainExpanded = false;
                for (int quadrant = 0; quadrant < 4; ++quadrant) {
                    cell->landscapeTextures[quadrant] = terrain.baseTextures[quadrant];
                }
                                // The sparse ATXT/VTXT weights stay in the ESM record;
                                // the dense per-vertex opacity grids are built on demand
                                // by expandCellTerrain(). Layers without painted weights
                                // were already dropped by the loader.
                                cell->additiveLayers.clear();
                                compactAdditiveLayers += terrain.addedLayers.size();
                                cell->isDirty = true;
                                ++assignedTerrains;
            } else {
                ++orphanTerrains;
            }
        }
        LOGI("Terrain assigned to %zu cells (%zu records had no matching cell, %zu ATXT/VTXT layers kept compact)",
             assignedTerrains, orphanTerrains, compactAdditiveLayers);

        // 4b. Place the player on real terrain so the first frame renders the
        // world instead of empty space above it.
        const size_t terrainCells = worldManager->countExteriorCellsWithTerrain();
        LOGI("Exterior cells with terrain: %zu", terrainCells);
        if (worldManager->spawnPlayerAtNearestTerrainCell()) {
            if (playerController) {
                playerController->setPosition(worldManager->getPlayerPosition());
            }
        }

        // 5. Load WEAP records for reference
        const auto& weapons = esmMgr.getAllWeapons();
                LOGI("Loaded %zu weapons from ESM data", weapons.size());

                // 6. Log worldspace definitions with bounds
                const auto& worlds = esmMgr.getAllWorlds();
                LOGI("Found %zu worldspaces", worlds.size());

                // 7. Import armor records from ESM into ItemFactory
                inventory::ItemFactory::getInstance().loadArmorsFromESM(esmMgr);

                // 8. Import spell records from ESM into SpellManager
                if (spellManager) {
                    spellManager->loadSpellsFromESM(esmMgr);
                }

                // 9. Process leveled lists (LVLI/LVLC/LVSP)
                const auto& leveledLists = esmMgr.getAllLeveledLists();
                LOGI("Found %zu leveled lists", leveledLists.size());
                size_t lvliCount = 0, lvlcCount = 0, lvspCount = 0;
                for (const auto& ll : leveledLists) {
                    // Count by type based on editorID prefix or entries
                    if (ll.editorID.find("LL") != std::string::npos) lvliCount++;
                                        else if (ll.editorID.find("LC") != std::string::npos) lvlcCount++;
                                        else lvspCount++;
                                    }
                LOGI("  LVLI=%zu LVLC=%zu LVSP=%zu", lvliCount, lvlcCount, lvspCount);

                // 10. Resolve LVLC lists to spawn creatures at player level 5 (test)
                uint32_t testPlayerLevel = 5;
                size_t spawnedFromLists = 0;
                for (const auto& ll : leveledLists) {
                    // Only process creature lists (those with NPC_ references)
                    if (ll.entries.empty()) continue;
                    auto resolved = esmMgr.resolveLeveledList(ll.formID, testPlayerLevel);
                    for (const auto& [refFormID, count] : resolved) {
                        const auto* npcData = esmMgr.findNPC(refFormID);
                        if (npcData) {
                            // Spawn creature from leveled list at origin
                            glm::vec3 spawnPos(spawnedFromLists * 3.0f, 0.0f, -10.0f);
                            auto npc = npcMgr->createNPC(
                                npcData->fullName.empty() ? npcData->editorID : npcData->fullName,
                                spawnPos);
                            if (npc) {
                                npc->status.initialize(
                                    static_cast<float>(npcData->health),
                                    static_cast<float>(npcData->magicka),
                                    npcData->level);
                                npc->meshAssetPath = npcMgr->resolveNpcMeshPath(*npcData);
                                npc->updateModelMatrix();

                                                                // Register spawned creature with AI Scheduler; Phase 65
                                                                // wires the creature base record's authored schedule.
                                                                if (aiScheduler) {
                                                                    auto pkgs = BuildPackagesFromESM(esmMgr, refFormID,
                                                                                                     exteriorRefPositions, actorRefBases, *npcMgr);
                                                                    if (pkgs.empty()) {
                                                                        aiScheduler->registerNPC(npc->npcId);
                                                                    } else {
                                                                        aiScheduler->registerNPC(npc->npcId, pkgs);
                                                                    }
                                                                }

                                spawnedFromLists++;
                                LOGD("  Spawned from LVLC '%s': NPC '%s' (0x%08X) level=%u",
                                     ll.editorID.c_str(), npcData->fullName.c_str(),
                                     refFormID, npcData->level);
                            }
                        }
                    }
                }
                LOGI("Spawned %zu NPCs from leveled creature lists", spawnedFromLists);

                // 11. Load NavMesh data for AI pathfinding
                const auto& navMeshes = esmMgr.getAllNavMeshes();
                LOGI("Found %zu NavMesh records", navMeshes.size());
                size_t totalVertices = 0, totalTriangles = 0;
                for (const auto& nm : navMeshes) {
                                    totalVertices += nm.vertices.size();
                                    totalTriangles += nm.triangles.size();
                                }
                LOGI("  Total: %zu vertices, %zu triangles", totalVertices, totalTriangles);

                // Load NavMesh data into NavMeshManager
                if (navMeshManager) {
                    navMeshManager->loadFromESM(esmMgr);
                }

                // Initialize AI Scheduler with game systems
                if (aiScheduler && npcManager && worldManager) {
                    aiScheduler->init(npcManager.get(), worldManager.get(), navMeshManager.get());
                    LOGI("AI Scheduler initialized with %zu registered NPCs", aiScheduler->getRegisteredNPCCount());
                }

                // 12. Log race and class data for character creation
                const auto& races = esmMgr.getAllRaces();
                LOGI("Found %zu races", races.size());
                const auto& classes = esmMgr.getAllClasses();
                                LOGI("Found %zu classes", classes.size());

                // 13. Log book data (skill books)
                const auto& books = esmMgr.getAllBooks();
                LOGI("Found %zu books", books.size());
                size_t skillBookCount = 0;
                                for (const auto& book : books) {
                                    if (book.teaches >= 0) skillBookCount++;
                                }
                LOGI("  Skill books: %zu", skillBookCount);

                // 14. Log remaining item types
                const auto& clothing = esmMgr.getAllClothing();
                                LOGI("Found %zu clothing items", clothing.size());

                                const auto& ingredients = esmMgr.getAllIngredients();
                                LOGI("Found %zu ingredients", ingredients.size());

                                const auto& alchemy = esmMgr.getAllAlchemy();
                                LOGI("Found %zu alchemy items", alchemy.size());

                                const auto& miscItems = esmMgr.getAllMiscItems();
                                LOGI("Found %zu misc items", miscItems.size());

                LOGI("ESM-based world generation complete");

                // Phase 31: Load NIF files as WorldEntities
                if (worldLoader) {
                    LOGI("=== Phase 31: Loading WorldEntities from NIF files ===");

                    // Test NIF paths (all present in the Oblivion Meshes.bsa catalog)
                    const char* testNifs[] = {
                        "meshes/characters/imperial/headhuman.nif",
                        "meshes/creatures/horse/horse.nif",
                        "meshes/architecture/farmhouse/farmhousedoor01.nif",
                        "meshes/furniture/middleclass/middlechair01.nif",
                        "meshes/architecture/castle/kvatch/kvatchcastledoor03.nif"
                    };

                    for (size_t i = 0; i < sizeof(testNifs)/sizeof(testNifs[0]); ++i) {
                        glm::vec3 pos(static_cast<float>(i) * 5.0f, 0.0f, -15.0f);
                        WorldEntity entity;

                        // Try loading as actor first (has skeleton/animation), then static
                        entity = worldLoader->loadActor(testNifs[i], pos);
                        if (entity.mesh || entity.skinnedMesh) {
                            entity.entityId = worldLoader->getNextEntityId();
                            worldEntities.push_back(std::move(entity));
                            LOGI("  [OK] Loaded actor: %s (id=%u)", testNifs[i], worldEntities.back().entityId);
                        } else {
                            entity = worldLoader->loadStatic(testNifs[i], pos);
                            if (entity.mesh || entity.skinnedMesh) {
                                entity.entityId = worldLoader->getNextEntityId();
                                worldEntities.push_back(std::move(entity));
                                LOGI("  [OK] Loaded static: %s (id=%u)", testNifs[i], worldEntities.back().entityId);
                            } else {
                                LOGW("  [--] Failed to load: %s", testNifs[i]);
                            }
                        }
                    }

                    // Wire player skeleton/animation if we loaded an actor entity
                    for (auto& ent : worldEntities) {
                        if (ent.type == WorldEntityType::ACTOR && ent.skeleton && ent.animator) {
                            playerController->setSkeleton(ent.skeleton.get());
                            playerController->setAnimator(ent.animator.get());
                            LOGI("  PlayerController wired to entity %u skeleton/animation", ent.entityId);
                            break;  // Use first actor for player
                        }
                    }

                    LOGI("Phase 31: Loaded %zu WorldEntities (cache size=%zu)",
                         worldEntities.size(), worldLoader->getCacheSize());
                }
    } else {
        LOGI("=== No ESM data available, using hardcoded test scenario ===");
        // Fall back to hardcoded test (existing code below)
    }

    // The hardcoded demo scenario below (Izar/Hellas, their quests and spells) is
    // a fallback for when no ESM data is available. It used to run
    // unconditionally, so a late ESM load (empty data dir -> retry succeeds ->
    // the world is rebuilt) created Izar/Hellas and the two quests a second
    // time: clearAllCells() only drops cells, not actors or quests. With real
    // ESM data the world above already has its actors, so skip the fallback and
    // just report what loaded (#161).
    if (hasEsmData) {
        npcMgr->logNpcStatus();
        questManager->logQuestStatus();
        combatManager->logCombatStatus();
        if (spellManager) {
            spellManager->logSpellStatus();
        }
        return;
    }
    LOGI("createTestScenario: fallback NPCs/quests created");

    // Declare spell variables at function scope so they're available for spell casting
    uint32_t fireball = 0;
    uint32_t heal = 0;
    uint32_t restoreMana = 0;

    // Create test NPCs (always create at least basic test NPCs)
    NpcManager* npcMgr2 = npcMgr;  // reuse pointer

    // Create NPCs using available data
    // Place enemy (Izar) in front of player, ally (Hellas) to the side
    auto izar = npcMgr2->createNPC("Izar", glm::vec3(10.0f, 0.0f, -5.0f));
    auto hellas = npcMgr2->createNPC("Hellas", glm::vec3(-5.0f, 0.0f, 0.0f));

    if (!izar) { LOGE("ERROR: Failed to create NPC 'Izar'"); return; }
    if (!hellas) { LOGE("ERROR: Failed to create NPC 'Hellas'"); return; }

    if (izar && hellas) {
        izar->status.initialize(150.0f, 100.0f, 5);
        hellas->status.initialize(120.0f, 80.0f, 4);

        // Register NPCs with AI Scheduler (Phase 35: Radiant AI)
        if (aiScheduler) {
            aiScheduler->registerNPC(izar->npcId);
            aiScheduler->registerNPC(hellas->npcId);
            LOGI("Registered test NPCs with AI Scheduler: Izar=%u, Hellas=%u",
                 izar->npcId, hellas->npcId);
        }

        // Set mesh asset paths (real NIFs present on device; the original
        // "meshes/creatures/imp.nif" and "meshes/characters/imperial_male.nif"
        // do not exist anywhere on device)
        izar->meshAssetPath = "meshes/creatures/horse/horse.nif";  // Real creature mesh
        hellas->meshAssetPath = "meshes/characters/imperial/headhuman.nif";  // Real NPC mesh
        LOGI("NPC mesh paths set: Izar=%s, Hellas=%s",
             izar->meshAssetPath.c_str(), hellas->meshAssetPath.c_str());

        // Create test quests
        uint32_t quest1 = questManager->createQuest(izar->npcId, "Kill the Monster",
                                                    "Slay the beast terrorizing the area");
        uint32_t quest2 = questManager->createQuest(hellas->npcId, "Collect Items",
                                                    "Gather 5 crystals for the mage");

        if (quest1 != 0) {
            questManager->addObjective(quest1, "Defeat the monster", 1);
            QuestReward reward1;
            reward1.goldAmount = 100;
            reward1.experiencePoints = 150.0f;
            questManager->setQuestReward(quest1, reward1);
            izar->addQuestToOffer(quest1);
        }

        if (quest2 != 0) {
            questManager->addObjective(quest2, "Find crystals", 5);
            QuestReward reward2;
            reward2.goldAmount = 75;
            reward2.experiencePoints = 100.0f;
            questManager->setQuestReward(quest2, reward2);
            hellas->addQuestToOffer(quest2);
        }

        LOGI("Test quests created: Quest1=%u from Izar, Quest2=%u from Hellas",
             quest1, quest2);

        // Create test spells (fallback: hardcoded, because there is no ESM data)
        if (spellManager) {
            // Destruction magic: Fireball
            fireball = spellManager->createSpell(
                "Fireball", "Fireball",
                MagicSchool::DESTRUCTION, 50.0f, 30.0f);
            if (fireball != 0) {
                spellManager->addEffectToSpell(fireball,
                    SpellEffect(SpellEffectType::DAMAGE, 30.0f, 0.0f));
                spellManager->teachSpellToNpc(izar->npcId, fireball);
                spellManager->equipSpellToNpc(izar->npcId, fireball);
            }

            // Restoration magic: Heal
            heal = spellManager->createSpell(
                "Heal", "Heal",
                MagicSchool::RESTORATION, 40.0f, 0.0f);
            if (heal != 0) {
                spellManager->addEffectToSpell(heal,
                    SpellEffect(SpellEffectType::HEAL, 50.0f, 0.0f));
                spellManager->teachSpellToNpc(hellas->npcId, heal);
                spellManager->teachSpellToNpc(izar->npcId, heal);
                spellManager->equipSpellToNpc(hellas->npcId, heal);
                spellManager->equipSpellToNpc(izar->npcId, heal);
            }

            // Mysticism magic: Restore Mana
            restoreMana = spellManager->createSpell(
                "Restore Mana", "Restore Mana",
                MagicSchool::MYSTICISM, 30.0f, 0.0f);
            if (restoreMana != 0) {
                spellManager->addEffectToSpell(restoreMana,
                    SpellEffect(SpellEffectType::RESTORE_MANA, 40.0f, 0.0f));
                spellManager->teachSpellToNpc(izar->npcId, restoreMana);
                spellManager->equipSpellToNpc(izar->npcId, restoreMana);
            }

            LOGI("Test spells created: Fireball=%u, Heal=%u, RestoreMana=%u",
                 fireball, heal, restoreMana);
        }

        // Teach spells to the PLAYER directly (Player is not in NpcManager)
        if (playerController && playerController->getPlayer()) {
            auto& player = *playerController->getPlayer();
            LOGI("Player ID=%u, knownSpells.size()=%zu, equippedSpells.size()=%zu BEFORE teaching",
                 player.playerId, player.knownSpells.size(), player.equippedSpells.size());
            if (fireball != 0) {
                player.knownSpells.push_back(fireball);
                player.equippedSpells.push_back(fireball);
                LOGI("Taught Fireball to player (direct), spellId=%u", fireball);
            }
            if (heal != 0) {
                player.knownSpells.push_back(heal);
                player.equippedSpells.push_back(heal);
                LOGI("Taught Heal to player (direct), spellId=%u", heal);
            }
            if (restoreMana != 0) {
                player.knownSpells.push_back(restoreMana);
                LOGI("Taught RestoreMana to player (direct), spellId=%u", restoreMana);
            }
            LOGI("Player knownSpells.size()=%zu, equippedSpells.size()=%zu AFTER teaching",
                 player.knownSpells.size(), player.equippedSpells.size());
        }

        // Initiate test combat
        if (combatManager) {
            combatManager->initiateCombat(izar, hellas);
            LOGI("Combat initiated: Izar vs Hellas");
        }

        // Test spell casting - FIX: Use correct spell IDs instead of hardcoded values
        LOGI("Testing spell casting...");
        if (fireball != 0) {
            LOGI("Casting Fireball (ID=%u) from Izar to Hellas", fireball);
            spellManager->castSpell(izar->npcId, fireball, hellas->npcId);
        }
        if (heal != 0) {
            LOGI("Casting Heal (ID=%u) from Hellas to self", heal);
            spellManager->castSpell(hellas->npcId, heal, hellas->npcId);
        }
        if (restoreMana != 0) {
            LOGI("Casting Restore Mana (ID=%u) from Izar to self", restoreMana);
            spellManager->castSpell(izar->npcId, restoreMana, izar->npcId);
        }
    }

    npcMgr->logNpcStatus();
    questManager->logQuestStatus();
    combatManager->logCombatStatus();
    if (spellManager) {
        spellManager->logSpellStatus();
    }
}

void Renderer::loadDialoguesFromESM() {
    if (!dialogueManager) {
        LOGW("loadDialoguesFromESM: DialogueManager not available");
        return;
    }
    if (!assetManager) {
        LOGW("loadDialoguesFromESM: AssetManager not available");
        return;
    }

    const auto& esmMgr = assetManager->getEsmManager();
    if (esmMgr.getPluginCount() == 0) {
        LOGW("loadDialoguesFromESM: no plugins loaded");
        return;
    }

    // Build the in-game voice line index from the BSA archives so dialogue
    // topics can resolve their sound files. Missing voice archives are not
    // fatal: dialogue text still works, audio is skipped gracefully.
    if (!voiceSoundDatabase) {
        voiceSoundDatabase = std::make_unique<VoiceSoundDatabase>();
    }
    voiceSoundDatabase->initialize(assetManager.get());

    // Faction memberships are resolved from the NPC manager so faction-gated
    // topics can be filtered per actor.
    std::function<std::vector<uint32_t>(uint32_t)> factionLookup;
    if (npcManager) {
        factionLookup = [this](uint32_t npcFormID) {
            std::vector<uint32_t> factions;
            auto npc = npcManager->getNpcByFormID(npcFormID);
            if (npc) {
                factions = npc->factionFormIDs;
            }
            return factions;
        };
    }

    // #342: the resolver reads ESMManager DIAL/INFO records and quest states.
    dialogueManager->setQuestFlowController(questFlowController.get());
    dialogueManager->setScriptManager(scriptManager.get());
    dialogueManager->loadDialoguesFromESM(esmMgr, factionLookup,
                                          localizationManager.get());
    LOGI("DialogueManager: %zu dialogue trees loaded from ESM",
         dialogueManager->getDialogueCount());
}

bool Renderer::openDialogueWithNpc(uint32_t npcFormID) {
    if (!dialogueManager || !dialogueUI) {
        LOGW("openDialogueWithNpc: dialogue system not available");
        return false;
    }

    const auto npc = npcManager ? npcManager->getNpcByFormID(npcFormID)
                                : std::shared_ptr<NPC>();
    auto dialogue = dialogueManager->resolveDialogueForNpc(
        npcFormID, npc ? npc->name : std::string());
    if (!dialogue) {
        LOGW("openDialogueWithNpc: no dialogue for NPC 0x%08X", npcFormID);
        return false;
    }

    // Make this the manager's active conversation too. Without it
    // getCurrentDialogue() stays null and the voice-resolution callback (which
    // reads the selected topic from the manager) can never find a topic.
    dialogueManager->setCurrentDialogue(dialogue);

    dialogueUI->openDialogue(dialogue);

        // Wire voice playback: resolving a topic's sound and playing it through the
        // audio manager. Missing voices degrade to silent dialogue (log only).
        dialogueUI->setOnTopicSelected([this, npcFormID](const std::string& topicId) {
            // #354: selected INFO result script -> quest flag/stage -> journal,
            // in v1015/v1022 order. Runs even without voice assets.
            if (dialogueManager) {
                dialogueManager->applySelectedTopicResult(
                    npcFormID, 0x00000014u);
            }
            if (!voiceSoundDatabase || !dialogueManager) {
                return;
            }
            auto dlg = dialogueManager->getCurrentDialogue();
            if (!dlg) {
                return;
            }
            auto topic = dlg->getSelectedTopic();
            if (!topic) {
                return;
            }

            // HUDSubtitleMenu: the spoken line is mirrored as a subtitle. The original
            // emits this from the response-line path (0x0057ACC0), gated by
            // bGeneralSubtitles (emission, RE_EXE_REPORT 47.4); the dialogue/menu
            // element presence is gated by bDialogueSubtitles (47.3). The port
            // emits it on topic selection, which is the point where the same line
            // is played here, so both flags gate the single path.
            if (subtitles && subtitlesEnabled_ && dialogueSubtitlesEnabled_ &&
                !topic->responseText.empty()) {
                subtitles->show(topic->responseText);
            }

            const std::string voicePath =
                voiceSoundDatabase->resolveVoicePath(topic->infoFormID,
                                                     topic->soundResponseNumber);
            if (voicePath.empty()) {
                LOGD("No voice for topic '%s' (formID 0x%08X, resp %u)",
                     topicId.c_str(), topic->infoFormID, topic->soundResponseNumber);
                return;
            }
            LOGI("Voice resolved for topic '%s': %s", topicId.c_str(), voicePath.c_str());
    #ifdef AUDIO_SYSTEM_ENABLED
            if (audioManager) {
                audioManager->playVoice(voicePath);
            }
    #endif

                        // Phase 65: drive lip-sync from the matching .lip file. Oblivion
                        // stores each voice line's phoneme timeline as a .lip next to the
                        // .mp3; derive it by replacing the extension. Missing lips degrade
                        // to speech without mouth animation (log only).
                        if (assetManager) {
                            const std::string lipPath =
                                voicePath.size() > 4 ? voicePath.substr(0, voicePath.size() - 4) + ".lip"
                                                     : std::string();
                            if (auto data = assetManager->loadFileData(lipPath); !data.empty()) {
                                facegen::LipTimeline timeline;
                                if (facegen::DecodeLipFile(data.data(), data.size(), &timeline) &&
                                    !timeline.Empty()) {
                                    // Remember the speaker so the per-frame update logs morph
                                    // weights against the correct NPC formID.
                                    lipSpeakerNpcFormID_ = npcFormID;
                                    faceExpressionSystem_.StopLipTimeline();
                                    faceExpressionSystem_.PlayLipTimeline(
                                        std::make_shared<facegen::LipTimeline>(std::move(timeline)));
                                    LOGI("Lip-sync started for topic '%s' (%d frames, %zu bytes)",
                                         topicId.c_str(), timeline.GetFrameCount(), data.size());
                                } else {
                                    LOGD("Lip-sync disabled for topic '%s': unreadable/empty .lip",
                                         topicId.c_str());
                                }
                            } else {
                                LOGD("No .lip for topic '%s' at '%s'", topicId.c_str(), lipPath.c_str());
                            }
                        }
                    });

        LOGI("Dialogue opened with NPC 0x%08X '%s' (%zu topics)",
             npcFormID, dialogue->npcName.c_str(), dialogue->topics.size());
        return true;
    }

bool Renderer::openDialogueWithNearestNpc() {
    if (!npcManager || !playerController) {
        LOGW("openDialogueWithNearestNpc: NPC or player system not available");
        return false;
    }

    const glm::vec3 playerPos = playerController->getPlayerPosition();

    // Oblivion's activation range is roughly 150 units; use a slightly wider
    // radius so the touch target is forgiving on a phone screen.
    constexpr float kActivationRange = 200.0f;

    uint32_t nearestFormID = 0;
    float nearestDistSq = kActivationRange * kActivationRange;

    for (const auto& npc : npcManager->getAllNPCs()) {
        if (!npc || npc->formID == 0) continue;
        const glm::vec3 delta = npc->position - playerPos;
        const float distSq = glm::dot(delta, delta);
        if (distSq < nearestDistSq) {
            nearestDistSq = distSq;
            nearestFormID = npc->formID;
        }
    }

    if (nearestFormID == 0) {
        LOGI("openDialogueWithNearestNpc: no NPC within %.0f units", kActivationRange);
        // #342: do not fall back to an arbitrary spawn or the first DIAL when
        // no actor is in range; talk reports failure instead.
        return false;
    }

    return openDialogueWithNpc(nearestFormID);
}

bool Renderer::openDialogueWithAnyNpc() {
    if (!dialogueManager || !npcManager) {
        LOGW("openDialogueWithAnyNpc: dialogue or NPC system not available");
        return false;
    }

    // Prefer a spawned NPC that resolves at least one matching DIAL for its
    // own NPC/race/faction/quest conditions.
    for (const auto& npc : npcManager->getAllNPCs()) {
        if (!npc || npc->formID == 0) continue;
        if (openDialogueWithNpc(npc->formID)) {
            LOGI("openDialogueWithAnyNpc: using spawned NPC 0x%08X '%s'",
                 npc->formID, npc->name.c_str());
            return true;
        }
    }

    // #342: never fall back to the first loaded DIAL (the old Wine 0x18D923
    // mis-open). No matching candidate means no dialogue.
    LOGW("openDialogueWithAnyNpc: no spawned NPC has matching dialogue");
    return false;
}

bool Renderer::isDialogueOpen() const {
    return dialogueUI && dialogueUI->isVisible() && dialogueUI->hasDialogue();
}

std::string Renderer::runVoiceTest() {
    if (!voiceSoundDatabase) {
        LOGW("runVoiceTest: VoiceSoundDatabase not initialized");
        return "Voice test: VoiceSoundDatabase not initialized";
    }
    if (!dialogueManager || !dialogueUI) {
        LOGW("runVoiceTest: dialogue system not available (manager=%d ui=%d)",
             dialogueManager ? 1 : 0, dialogueUI ? 1 : 0);
        return "Voice test: dialogue system not available";
    }

    if (!isDialogueOpen() && !openDialogueWithAnyNpc()) {
        LOGW("runVoiceTest: could not open a dialogue");
        return "Voice test: could not open a dialogue";
    }

    auto dlg = dialogueManager->getCurrentDialogue();
    if (!dlg) {
        LOGW("runVoiceTest: no current dialogue");
        return "Voice test: no current dialogue";
    }
    if (dlg->topics.empty()) {
        LOGW("runVoiceTest: dialogue 0x%08X '%s' has no topics",
             dlg->npcId, dlg->npcName.c_str());
        return "Voice test: dialogue has no topics";
    }

    size_t resolvable = 0;
    for (size_t i = 0; i < dlg->topics.size(); ++i) {
        const auto& topic = dlg->topics[i];
        const std::string path =
            voiceSoundDatabase->resolveVoicePath(topic.infoFormID, topic.soundResponseNumber);
        if (path.empty()) {
            continue;
        }
        ++resolvable;
        if (resolvable > 1) {
            continue;  // count the rest, only play the first hit
        }
        // Selecting the topic runs the same callback the touch path uses, so
        // this exercises resolution plus playVoice end to end.
        dialogueUI->selectTopic(static_cast<int>(i));
        char buf[320];
        snprintf(buf, sizeof(buf),
                 "Voice test: '%s' (NPC 0x%08X '%s', topic %zu/%zu, formID 0x%08X, resp %u)",
                 path.c_str(), dlg->npcId, dlg->npcName.c_str(), i,
                 dlg->topics.size(), topic.infoFormID, topic.soundResponseNumber);
        LOGI("%s", buf);
        return std::string(buf);
    }

    LOGW("runVoiceTest: %zu topics in dialogue 0x%08X '%s', none resolved a voice line",
         dlg->topics.size(), dlg->npcId, dlg->npcName.c_str());
    return "Voice test: no topic has a resolvable voice line (" +
           std::to_string(dlg->topics.size()) + " topics)";
}

void Renderer::closeDialogue() {
    // Phase 65: stop mouth animation with the dialogue.
    faceExpressionSystem_.StopLipTimeline();
    lipSpeakerNpcFormID_ = 0;
    if (dialogueUI) {
        dialogueUI->closeDialogue();
    }
    if (dialogueManager) {
        dialogueManager->endCurrentDialogue();
    }
}

bool Renderer::openBook(uint32_t bookFormID) {
    if (!bookReader || !bookReaderUI) {
        LOGW("openBook: book system not available");
        return false;
    }
    if (!assetManager) {
        LOGW("openBook: AssetManager not available");
        return false;
    }

    const auto& esmMgr = assetManager->getEsmManager();
    const oblivion::BookData* book = esmMgr.findBook(bookFormID);
    if (!book) {
        LOGW("openBook: book 0x%08X not found", bookFormID);
        return false;
    }

    const std::string title = localizationManager
        ? localizationManager->getFullText("BOOK", bookFormID, book->fullName)
        : book->fullName;
    const std::string body = bookReader->getBookDescription(bookFormID);
    // An empty DESC is legal: 0x00001101 (MG05FingersBook) is the one empty
    // book in the retail master, and the original opens it with pagecount 0.
    // The port's page model already yields pages=1 (one empty spread, num 1/2),
    // so pass it through instead of refusing to open. This also covers a
    // start-up readbook before the worker publishes DESC; the caller still
    // logs "Book opened ... (0 chars)".
    if (body.empty()) {
        LOGW("openBook: 0x%08X has empty DESC; opening a blank book", bookFormID);
    }

    bookReaderUI->openBook(title, body, book->flags);
    LOGI("Book opened: 0x%08X '%s' (%zu chars)", bookFormID, title.c_str(), body.size());
    return true;
}

bool Renderer::isBookOpen() const {
    return bookReaderUI && bookReaderUI->isVisible();
}

void Renderer::closeBook() {
    if (bookReaderUI) {
        bookReaderUI->closeBook();
    }
}

void Renderer::loadQuestsFromESM() {
    if (!questFlowController) {
        LOGW("loadQuestsFromESM: QuestFlowController not available");
        return;
    }
    if (!assetManager) {
        LOGW("loadQuestsFromESM: AssetManager not available");
        return;
    }

    const auto& esmMgr = assetManager->getEsmManager();
    if (esmMgr.getPluginCount() == 0) {
        LOGW("loadQuestsFromESM: no plugins loaded");
        return;
    }

    // v1022 §4.1: load SCPT scripts so QuestRecord::scriptFormID (SCRI) can
    // resolve to a Script* and run for running quests (0x529860/0x529AA0).
    if (scriptManager && scriptManager->getLoadedScriptCount() == 0) {
        scriptManager->loadScripts(esmMgr.getAllScripts());
        LOGI("ScriptManager loaded %zu SCPT scripts from ESM",
             esmMgr.getAllScripts().size());
    }

    const auto& quests = esmMgr.getAllQuests();
    std::vector<QuestRecord> records;
    records.reserve(quests.size());

    for (const auto& quest : quests) {
        QuestRecord record;
        record.formID = quest.formID;
        record.editorID = quest.editorID;
        record.fullName = localizationManager
            ? localizationManager->getQuestText(quest.formID, quest.fullName)
            : quest.fullName;
        record.questFlags = quest.flags;
        record.priority = quest.priority;
        records.push_back(std::move(record));
    }

    questFlowController->registerQuests(records);
    LOGI("QuestFlowController: %zu quests registered from ESM",
         questFlowController->getRegisteredQuestCount());
}

void Renderer::render(float deltaTime) {
    // #313: until every deferred startup job is done, draw the sync launcher /
    // title screens and advance at most one deferred job per frame. The first
    // frame after initSync() skips deferred work so the UI thread unblocks fast.
    if (!initialized) {
        if (syncInitialized_ && !deferredInitFailed_) {
            advanceDeferredInit();
        }
        advanceSurfaceRebuild();
        renderStartupOnly(deltaTime);
        return;
    }

    // The background extraction can finish after the first (empty) load attempt,
    // and nothing re-calls nativeSetDataPath afterwards, so retry here.
    maybeRetryGameDataLoad();

    // Safety net: the world must exist before anything is drawn. Normally the
    // scenario is built from game data at the end of loadBSAArchives().
    ensureScenarioBuilt();

    // #313: advance one capped slice of the deferred surface-rebuild jobs
    // (shaders, landscape textures, dense terrain LRU) before world draws.
    advanceSurfaceRebuild();

        // Auto-hide loading screen once the world scenario is built
        if (loadingScreen && loadingScreen->isVisible() && scenarioBuilt) {
            loadingScreen->setProgress(1.0f);
            loadingScreen->hide();
            LOGI("LoadingScreen auto-hidden (scenario built)");
        }

        // Phase 65: advance face-lip animation each frame. When a dialogue lip is
            // playing, Update() produces per-frame morph weights consumed later by the
            // (deferred) face render path and exposed to the debug HUD.
            {
                const facegen::MorphWeights& weights = faceExpressionSystem_.Update(deltaTime);
                if (lipSpeakerNpcFormID_ != 0 && faceExpressionSystem_.IsLipPlaying()) {
                    // Log a compact weight summary so the wiring is verifiable without
                    // a debug overlay; mouth/jaw visemes first.
                    static int lipLogCounter = 0;
                    if ((lipLogCounter++ % 60) == 0) {
                        LOGD("Lip weights (NPC 0x%08X): M0=%.2f M1=%.2f M2=%.2f",
                             lipSpeakerNpcFormID_, weights[0], weights[1], weights[2]);
                    }
                }
            }

            // Font switches arrive from the input thread, which has no GL context; the atlas
            // upload happens here, where the context is current.
            if (textRenderer) {
                textRenderer->processPendingFontRequest();
            }

    // RE 48: advance the menu fade nodes. A completed close hides its menu and
    // runs the pending action (for example the pause menu's Quit) from here.
    menuFade.update(deltaTime);

    // Bring the pause menu back once a sub-menu opened from it has closed. Done
    // once per frame so every close path (touch, back key, key press) is covered.
    syncPauseMenuLifetime();

    // Pause menu Quit: leave the game exactly like the in-game back key used to.
    if (quitFromPauseMenu) {
        quitFromPauseMenu = false;
        LOGI("Pause menu: leaving game for launcher");
        returnToLauncherFromGame();
    }

    // Launcher takes priority - render and return early
    // When launched from IntroVideoActivity, skip launcher and go directly to title screen
    if (showLauncher && launcherScreen) {
        // Auto-skip launcher since IntroVideoActivity already played the intro
        static bool launcherAutoSkipped = false;
        // #223: only skip when the registered data path actually holds the game
        // data. The launcher is the only place the player can pick that path, so
        // skipping it with no usable path stranded them on the title screen with
        // "Game data was not found" plus the 1 Hz retry. Renderer::init() applies
        // g_pendingDataPath to assetManager (L156-159) before the first render(),
        // so this reads the path that is really in effect.
        static bool launcherKeepLogged = false;
        // Review fix: the keep branch runs every frame; opening the ESM file at
        // 60 fps is needless I/O on /data, so re-check the path at most every
        // 200 ms. The first evaluation happens on the first frame.
        static float launcherPathCheckTimer = 0.0f;
        static bool launcherPathChecked = false;
        static bool launcherPathHasEsm = false;
        if (!launcherAutoSkipped) {
            launcherPathCheckTimer += deltaTime;
            if (!launcherPathChecked || launcherPathCheckTimer >= 0.2f) {
                launcherPathChecked = true;
                launcherPathCheckTimer = 0.0f;
                const std::string dataPathNow =
                    assetManager ? assetManager->getDataPath() : std::string();
                launcherPathHasEsm =
                    !dataPathNow.empty() && std::ifstream(dataPathNow + "/Oblivion.esm").good();
                if (!launcherPathHasEsm) {
                    if (!launcherKeepLogged) {
                        launcherKeepLogged = true;
                        LOGI("Launcher kept: no usable game data path (dataPath='%s')",
                             dataPathNow.c_str());
                    }
                } else {
                    launcherKeepLogged = false;
                }
            }
        }
        if (!launcherAutoSkipped && !launcherPathHasEsm) {
            // Launcher stays reachable so the player can pick a data path.
        } else if (!launcherAutoSkipped) {
            launcherKeepLogged = false;
            LOGI("Auto-skipping launcher (IntroVideoActivity already played; data path valid)");
            showLauncher = false;
            showTitleScreen = true;
            if (titleScreen) {
                titleScreen->initialize(localizationManager.get(), textRenderer.get());
                // Auto-load Oblivion fonts for title screen. Menu layout is measured from
                // the active face, so the screen size has to be applied after the font is
                // in place; doing it earlier measures Roboto and misplaces every hit box.
                loadUiFonts();
                LOGI("Oblivion fonts loaded for title screen (auto-skip)");
                titleScreen->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
#ifdef AUDIO_SYSTEM_ENABLED
                if (audioManager) {
                    titleScreen->setAudioManager(audioManager.get());
                }
#endif
            }
            launcherAutoSkipped = true;
        }
        launcherScreen->update(deltaTime);
        launcherScreen->render();

        if (launcherScreen->isTransitioning()) {
                // Check if fade is complete (displayTimer > 0.67s for fade=1.0 at 1.5x speed)
                if (launcherScreen->getDisplayTimer() > 0.7f) {
                    LOGI("Launcher fade complete - transitioning to title screen");
                    showLauncher = false;
                    showTitleScreen = true;
                }
            }
        // BUG FIX: Render DebugMenu/GameConsole overlays on top of Launcher too
        // Previously these were only rendered after the early-return, so the
        // DebugMenu was invisible while the launcher was on screen. This meant
        // tapping the "Menu" button on the launcher did nothing visible.
        if (debugMenu) {
            debugMenu->update(deltaTime);
            if (debugMenu->isVisible()) {
                debugMenu->render();
            }
        }
        if (gameConsole && gameConsole->isVisible()) {
            gameConsole->render();
        }
        if (performanceMonitor) performanceMonitor->endFrame();
        return;
    }

            // Loading screen: render during game data / world transitions
            if (loadingScreen && loadingScreen->isVisible()) {
                loadingScreen->update(deltaTime);
                loadingScreen->render();
                if (debugMenu) {
                    debugMenu->update(deltaTime);
                    if (debugMenu->isVisible()) {
                        debugMenu->render();
                    }
                }
                if (gameConsole && gameConsole->isVisible()) {
                    gameConsole->render();
                }
                if (performanceMonitor) performanceMonitor->endFrame();
                return;
            }

            // Feed the player's movement / look input once per frame before the
    // Imperial Weave update. RE §30.1 path (3): while a menu owns the screen
    // (or the title screen is up) no world input reaches the player, so a
    // neutral stick is fed instead - and the virtual controller has any
    // latched touch cancelled, because the matching UP event will never be
    // delivered through the gated touch path and the stick would otherwise
    // keep the player moving after the menu closes.
    if (playerController) {
        if (anyMenuOpen() || showTitleScreen) {
            playerController->setJoystickInput(0.0f, 0.0f);
            playerController->setLookInput(0.0f, 0.0f);
            playerController->setSprinting(false);
            if (virtualController) {
                virtualController->cancelTouches();
                vcPrevButtons.reset();
            }
        } else if (virtualController && virtualControllerEnabled) {
            // The Phase 36 overlay is the active touch control scheme: read its
            // latched state here, once per frame, instead of only on touch
            // events. The old event-time feed lost to the legacy UIJoystick,
            // which overwrites setJoystickInput() on every frame it exists.
            const VirtualControllerState vcState = virtualController->getState();

            // Continuous axes.
            playerController->setJoystickInput(vcState.left_stick.x, vcState.left_stick.y);
            // Camera look: right stick, with the D-pad as a digital nudge.
            playerController->setLookInput(vcState.right_stick.x + vcState.dpad.x,
                                           vcState.right_stick.y + vcState.dpad.y);
            // L is a held trigger: sprint while it is down.
            playerController->setSprinting(
                vcState.is_button_pressed(VirtualControllerButton::L));

            // One-shot buttons, edge-triggered so a held button does not repeat.
            const auto pressed_edge = [this, &vcState](VirtualControllerButton btn) {
                const int idx = static_cast<int>(btn);
                return vcState.buttons[idx] && !vcPrevButtons[idx];
            };
            if (pressed_edge(VirtualControllerButton::A)) {
                playerController->requestJump();          // A - jump
            }
            if (pressed_edge(VirtualControllerButton::B) ||
                pressed_edge(VirtualControllerButton::R)) {
                playerController->attack();               // B / R - attack
            }
            if (pressed_edge(VirtualControllerButton::Y)) {
                playerController->toggleCombatStance();   // Y - combat stance
            }
            if (pressed_edge(VirtualControllerButton::X)) {
                // X - activate: nearest door within reach, then nearest
                // container, then a merchant shopkeeper, else pick up an item.
                std::string doorMessage;
                std::string containerMessage;
                std::string merchantMessage;
                if (activateNearestDoor(3.5f, doorMessage)) {
                    LOGI("VC X: %s", doorMessage.c_str());
                } else if (activateNearestContainer(3.5f, containerMessage)) {
                    LOGI("VC X: %s", containerMessage.c_str());
                } else if (activateNearestMerchant(3.5f, merchantMessage)) {
                    LOGI("VC X: %s", merchantMessage.c_str());
                } else if (!playerController->tryPickup()) {
                    LOGD("VC X: nothing to activate (%s; %s; %s)",
                         doorMessage.c_str(), containerMessage.c_str(),
                         merchantMessage.c_str());
                }
            }
            if (pressed_edge(VirtualControllerButton::START)) {
                openPauseMenu();                          // Start - pause menu
            }
            if (pressed_edge(VirtualControllerButton::SELECT)) {
                toggleMap();                              // Select - map
            }
            vcPrevButtons = vcState.buttons;
        } else if (joystick) {
            // Legacy on-screen stick (Touch Screen control scheme).
            glm::vec2 input = joystick->getInputValue();
            playerController->setJoystickInput(input.x, input.y);
            playerController->setLookInput(0.0f, 0.0f);
        }
    }

    // Update audio listener position before Imperial Weave update
#ifdef AUDIO_SYSTEM_ENABLED
    if (audioManager && worldManager) {
        const glm::vec3& cameraPos = worldManager->getCameraPosition();
        const glm::vec3& cameraForward = worldManager->getCameraForward();
        const glm::vec3& cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
        audioManager->setListenerPosition(cameraPos);
        audioManager->setListenerOrientation(cameraForward, cameraUp);

        // Update AudioSubscriber player position for 3D combat sounds
        if (audioSubscriber) {
            audioSubscriber->setPlayerPosition(cameraPos);
        }

        // Area/combat-driven BGM switching (Phase 66).
        // Suppressed while the title screen owns BGM playback (tes4title).
        if (!showTitleScreen) {
            updateAreaBgm();
        }
    }
#endif

    // Imperial Weave: process game logic updates (events, world, AI, animation, physics)
    if (imperialWeaveInitialized) {
        // Publish the menu gate so physics/AI phases match the original's
        // 0x00b3a6d4 / active-menu-count suspension (RE §30.1).
        weave::ImperialWeave::instance().setMenuOpen(anyMenuOpen());
        // RE §30.1.9: only the PauseMenu (0x3f5) stops the world entirely
        // (FUN_0040fda0 true). Exploration menus (Options etc.) keep dt running.
        weave::ImperialWeave::instance().setPaused(uiPauseMenu && uiPauseMenu->isVisible());
        weave::ImperialWeave::instance().update(deltaTime);
    }

    // Phase 35: Radiant AI — update AI scheduler after ImperialWeave
    if (aiScheduler) {
        aiScheduler->update(deltaTime);
    }

    // Phase 39: Quest flow (stage transitions, objective tracking, rewards)
    if (questFlowController) {
        questFlowController->update(deltaTime);
    }

    // Phase 47: the weather/sky clock is stepped once per frame further down, in
    // the main render path. Stepping it here as well advanced game time at double
    // rate whenever the title screen was not up.

    // Begin performance monitoring
    if (performanceMonitor) {
        performanceMonitor->beginFrame();
    }

    // Update Title Screen
    if (showTitleScreen) {
            static int titleFrameCount = 0;
            titleFrameCount++;
            if (titleFrameCount % 120 == 0) {
                LOGI("Title screen active (frame %d), titleStarted=%d",
                     titleFrameCount, titleScreen ? (titleScreen->isGameStarted() ? 1 : 0) : -1);
            }
        // BUG FIX: Null check titleScreen before access - it may not be created if init() failed early
        if (!titleScreen) {
            LOGE("titleScreen is null but showTitleScreen is true - skipping render");
            if (performanceMonitor) {
                performanceMonitor->endFrame();
            }
            return;
        }

        // Video background is optional - no wait needed
        // If video is not ready, title screen will show static background

        titleScreen->update(deltaTime);
        titleScreen->render();

        // Check if Load Game was requested (Phase 5+)
        if (titleScreen->isLoadGameRequested()) {
            titleScreen->resetLoadGameRequest();
            if (saveLoadUI) {
                saveLoadUI->open(SaveLoadUI::Mode::LOAD);  // Open load UI
                LOGI("SaveLoadUI opened in LOAD mode from title screen menu");
            }
        }

        // Check if Settings was requested
        if (titleScreen->isSettingsRequested()) {
            titleScreen->resetSettingsRequest();
            if (optionsUI) {
                optionsUI->open(false);  // Title entry: no pause banner
                LOGI("Options UI opened from title screen menu");
            }
        }

        // Check if Credits was requested
        if (titleScreen->isCreditsRequested()) {
            titleScreen->resetCreditsRequest();
            // Credits screen overlay - displays scrolling text
            LOGI("Credits requested from title screen");
        }

        // Check if Quit was requested (return to launcher)
        if (titleScreen->isQuitRequested()) {
            titleScreen->resetQuitRequest();
            showTitleScreen = false;
            showLauncher = true;
            if (launcherScreen) {
                launcherScreen->initialize(localizationManager.get(), textRenderer.get(),
                                settingsManager.get(), this, assetManager.get());
                launcherScreen->setScreenSize(static_cast<int>(screenWidth), static_cast<int>(screenHeight));
            }
            LOGI("Title screen Quit - returning to launcher");
        }

        if (titleScreen->isGameStarted()) {
            // ESM parsing may still be running while the title screen is
            // already visible. Character creation reads the parsed records,
            // so do not enter it until the worker has published a complete
            // data set on the render thread.
            //
            // #221: keep the request instead of dropping it. resetGameStarted()
            // threw the first tap away, so only a second New Game tap ever found
            // the gate open - the async ESM parse (submitESMParse below) leaves
            // gameDataLoadAttempted false for its whole duration. gameStarted now
            // stays set, and chargen opens on the first frame the gate is open.
            // Logged once: this branch runs every frame until the data lands.
            // There is no early return either - it skipped the overlay pass below
            // (drawModalOverlays, debug menu, perf endFrame) on every frame.
            static bool newGameDeferredLogged = false;
            if (!assetManager ||
                !gameDataLoadAttempted.load(std::memory_order_acquire)) {
                if (!newGameDeferredLogged) {
                    newGameDeferredLogged = true;
                    LOGI("New Game deferred until asset and ESM loading completes "
                         "(tap kept; chargen opens when the data lands)");
                }
            } else {
                newGameDeferredLogged = false;
                showTitleScreen = false;
                if (characterCreationUI) {
                    characterCreationUI->setESMManager(&assetManager->getEsmManager());
                }
                // Default chargen UI is the RaceSexPanel (21-page wizard). It is
                // EXPERIMENTAL: the race is carried as Player::raceFormID only —
                // bonus/HP/spell/mesh are not applied (V-654-4). The console
                // `chargenpanel` switches back to the Legacy UI.
                setChargenUi(ChargenUi::Panel);
                LOGI("Game started! Opening character creation (Panel, experimental).");
            }
        }
        // Render DebugMenu/GameConsole overlays on top of title screen too
        if (debugMenu) {
            debugMenu->update(deltaTime);
            if (debugMenu->isVisible()) {
                debugMenu->render();
            }
        }
        if (gameConsole && gameConsole->isVisible()) {
            gameConsole->render();
        }
        // Continue / Load / Options open these screens on top of the still-active
        // title screen. They must be drawn here as well: the early return below
        // skips the game-frame overlay pass, which used to leave them invisible
        // while they still consumed every touch (menu looked frozen).
        if (saveLoadUI && saveLoadUI->isVisible()) {
            saveLoadUI->render();
        }
        if (optionsUI && optionsUI->isVisible()) {
            optionsUI->render();
        }
        if (audioOptionsUI && audioOptionsUI->isVisible()) {
            audioOptionsUI->render();
        }
        if (gameplayOptionsUI && gameplayOptionsUI->isVisible()) {
            gameplayOptionsUI->render();
        }
        if (videoOptionsUI && videoOptionsUI->isVisible()) {
            videoOptionsUI->render();
        }
        if (videoDisplayUI && videoDisplayUI->isVisible()) {
            videoDisplayUI->render();
        }
        if (controlsOptionsUI && controlsOptionsUI->isVisible()) {
            controlsOptionsUI->render();
        }
        if (settingsUI && settingsUI->isVisible()) {
            settingsUI->render();
        }
        if (uiPauseMenu && uiPauseMenu->isVisible()) {
            // RE 48: steady state is fully opaque; a running fade overrides it.
            uiPauseMenu->setFadeAlpha(menuFade.getAlpha(kPauseMenuFadeKey, true));
            uiPauseMenu->render();
        }
        // Character creation overlay on top of title screen
        if (isLegacyChargenActive()) {
            characterCreationUI->update(deltaTime);
            characterCreationUI->render();
        }
        if (isPanelChargenActive()) {
            raceSexPanel->update(deltaTime);
            raceSexPanel->render();
        }

        // Modal overlays last, from the shared tail (#194).
        drawModalOverlays();

        // Skip frame rate control for quick return
        if (performanceMonitor) {
            performanceMonitor->endFrame();
        }
        return;  // Skip game rendering while title screen is active
    }

    // Update Phase 9 UI Framework
    if (uiSystem) {
        uiSystem->update(deltaTime);
    }
    if (uiToast) {
        uiToast->update(deltaTime);
    }

    // Update Floating Combat Text
    if (floatingText) {
        floatingText->update(deltaTime);
    }

    // Update spoken-dialogue subtitles
    if (subtitles) {
        subtitles->update(deltaTime);
    }

    // Update Animation Subscriber
    if (animSubscriber) {
        animSubscriber->updateNpcAnimations(deltaTime);
    }

    // Update map system with player position and cell discovery
    if (mapSystem && worldManager) {
        glm::vec3 playerPos3D = worldManager->getPlayerPosition();
        glm::vec2 playerPos2D(playerPos3D.x, playerPos3D.z);
        mapSystem->setPlayerPosition(playerPos2D);

        // Auto-discover cells around player
        float cellSize = mapSystem->getCellSize();
        glm::vec2 cellCoord = map::MapSystem::worldToCell(playerPos2D, cellSize);
        int pcx = static_cast<int>(cellCoord.x);
        int pcy = static_cast<int>(cellCoord.y);

        for (int dy = -2; dy <= 2; ++dy) {
            for (int dx = -2; dx <= 2; ++dx) {
                int cx = pcx + dx;
                int cy = pcy + dy;
                if (!mapSystem->isCellDiscovered(cx, cy)) {
                    mapSystem->discoverCell(cx, cy);

                    // Set procedural cell info with terrain color
                    map::CellInfo info;
                    info.x = cx;
                    info.y = cy;
                    info.discovered = true;

                    // Procedural terrain color based on coordinates
                    uint32_t hash = static_cast<uint32_t>(cx * 374761393u + cy * 668265263u);
                    int terrainType = hash % 10;
                    if (terrainType < 5) {
                        info.terrainColor = 0xFF4A8C4A; // Grass green
                        info.name = "Wilderness";
                    } else if (terrainType < 7) {
                        info.terrainColor = 0xFF8C8C4A; // Hills brown-yellow
                        info.name = "Hills";
                    } else if (terrainType < 8) {
                        info.terrainColor = 0xFF4A6A8C; // Water blue
                        info.name = "Lake";
                    } else {
                        info.terrainColor = 0xFF7A7A7A; // Mountains gray
                        info.name = "Mountains";
                    }
                    mapSystem->setCellInfo(cx, cy, info);
                }
            }
        }

        // Update quest markers from active quests
        if (questManager && npcManager) {
            auto activeQuests = questManager->getActiveQuests();
            // Clear old quest markers
            mapSystem->clearMarkersByType(map::MarkerType::QuestMain);
            mapSystem->clearMarkersByType(map::MarkerType::QuestSide);
            // Add markers for active quests
            for (const auto& quest : activeQuests) {
                if (!quest) continue;

                map::MapMarker marker;
                marker.questId = quest->questId;
                marker.label = quest->title;

                // Use quest location if set, otherwise use giver NPC position
                if (quest->hasLocation) {
                    marker.type = map::MarkerType::QuestMain;
                    marker.worldPos = glm::vec2(quest->locationX, quest->locationZ);
                    marker.color = 0xFFFF0000; // Red for quest destination
                } else {
                    auto npc = npcManager->getNPC(quest->giverNpcId);
                    if (!npc) continue;
                    marker.type = map::MarkerType::QuestSide;
                    marker.worldPos = glm::vec2(npc->position.x, npc->position.z);
                    marker.color = 0xFFFFD700; // Gold for quest giver
                }

                mapSystem->addMarker(marker);
            }
        }
    }

    // Update game systems
    // NOTE: worldManager->update() is now handled by ImperialWeave (phaseWorldUpdate)
    // if (worldManager) {
    //     worldManager->update(deltaTime);
    // }

    // NOTE: playerController->update() is now handled by ImperialWeave (phasePlayerUpdate)
    // Joystick input is set before update - this needs to be moved to playerController's update method
    // if (playerController) {
    //     if (joystick) {
    //         glm::vec2 input = joystick->getInputValue();
    //         playerController->setJoystickInput(input.x, input.y);
    //     }
    //     playerController->update(deltaTime);
    // }

    // NOTE: inventoryManager->update() is now handled by ImperialWeave (phaseInventoryUpdate)
    // if (inventoryManager) {
    //     inventoryManager->update(deltaTime);
    // }

    // NOTE: questManager->update() is now handled by ImperialWeave (phaseQuestUpdate)
        // if (questManager) {
        //     questManager->update(deltaTime);
        // }

    // NOTE: combatManager->update() is now handled by ImperialWeave (phaseCombatUpdate)
        // if (combatManager) {
        //     combatManager->update(deltaTime);
        // }

    // NOTE: spellManager->update() is now handled by ImperialWeave (phaseSpellUpdate)
    // if (spellManager) {
    //     spellManager->update(deltaTime);
    // }

    // NOTE: audioManager->update() is now handled by ImperialWeave (phaseAudioUpdate)
    // #ifdef AUDIO_SYSTEM_ENABLED
    // if (audioManager && worldManager) {
    //     // Get camera position from world manager and set as audio listener position
    //     const glm::vec3& cameraPos = worldManager->getCameraPosition();
    //     const glm::vec3& cameraForward = worldManager->getCameraForward();
    //     const glm::vec3& cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);  // Standard up vector
    //
    //     audioManager->setListenerPosition(cameraPos);
    //     audioManager->setListenerOrientation(cameraForward, cameraUp);
    //     audioManager->update(deltaTime);
    // }
    // #endif

    // ===== RETRO FILTER: Bind scene framebuffer for rendering =====
    if (retroFilter) {
        retroFilter->bindSceneFramebuffer();
    }

        // Ensure viewport is set for the full screen (Retro filter framebuffer may have changed it)
        glViewport(0, 0, static_cast<GLsizei>(screenWidth), static_cast<GLsizei>(screenHeight));

        // Render World (main game scene) - Clear with weather-based horizon color
        // for exteriors, or a dark neutral tone for interiors (which have no sky).
        bool playerIndoors = false;
        if (worldManager) {
            // Interior cells have no grid coordinate, so getCellAt() cannot
            // find them; ask the manager directly (P15).
            playerIndoors = worldManager->isPlayerIndoors();
        }
        if (skyWeatherSystem && !playerIndoors) {
            float skyR, skyG, skyB;
            skyWeatherSystem->getFogColor(skyR, skyG, skyB);
            glClearColor(skyR, skyG, skyB, 1.0f);
        } else {
            glClearColor(0.05f, 0.05f, 0.06f, 1.0f);  // Interior / fallback dark tone
        }
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        GLCHECK_MSG("game-clear");

    // Enable depth testing for proper face rendering
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    // Load and bind NPC meshes via AssetManager
    if (assetManager && worldManager) {
        NpcManager* npcMgr = worldManager->getNpcManager();
        if (npcMgr) {
            auto allNpcs = npcMgr->getAllNPCs();
            glm::vec3 playerPos(0.0f, 0.0f, 0.0f);
            if (playerController) {
                playerPos = playerController->getPlayerPosition();
            }
            size_t loadedCount = 0;
            size_t failedCount = 0;
            for (const auto& npc : allNpcs) {
                if (!npc) continue;

                // Only stream meshes for NPCs near the player. Iterating the whole
                // world every frame is prohibitively expensive with thousands of NPCs.
                const glm::vec3 npcDelta = npc->position - playerPos;
                if (glm::length(npcDelta) > NPC_MESH_STREAM_RADIUS) {
                    continue;
                }

                // #288 S3/S4/S5/head[1..8]: RACE headParts[0..8] bind-pose
                // meshes with their own slot sidecars, EGM applied to the
                // mesh vertex prefix. Loaded independently so the body 5-part
                // path is unchanged; the S4 container side is preserved.
                if (!npc->facegenHeadParts.empty()) {
                    // #288 LT-3a S7: per-frame BSFaceGenAnimationData update
                    // (v1004 0x55d4c0 -> 0x54c090) publishes the external
                    // weights into the getter arrays before 0x55d1b0 applies
                    // TRI Md/Ms. No external weights = zero defaults.
                    npc->facegenAnimData.updatePerFrame(
                        deltaTime, &npc->facegenAnimWeights);
                    for (auto& part : npc->facegenHeadParts) {
                        if (!part.spec.active || part.spec.modelPath.empty()) {
                            continue;
                        }
                        if (!part.loaded) {
                            part.loaded = true;
                            if (facegen::loadNpcHeadPart(
                                    *assetManager, part.spec,
                                    npc->facegenCoefficients, part)) {
                                loadedCount++;
                                if (part.spec.slot == 0) {
                                    npc->facegenHeadLoaded = true;
                                    npc->facegenHeadMesh = part.mesh;
                                }
                                // #288 LT-3b S6: upload the slot's EGT sidecar
                                // through S3 applyEgt (v1012 §4 face path,
                                // 30-mode clamp, width x height RGBA8) as a
                                // GL texture. Missing/failed upload leaves
                                // egtTexture unloaded so renderNpcMeshes binds
                                // the default fallback texture for this part.
                                if (part.sidecars.hasEgt) {
                                    if (facegen::uploadEgtTexture(
                                            part.sidecars.egt,
                                            npc->facegenCoefficients
                                                .textureSymmetric,
                                            part.egtTexture)) {
                                        facegenEgtTextureIds.push_back(
                                            part.egtTexture.glTextureId);
                                        LOGI("facegen texture: egt=%ux%u id=%u "
                                             "bytes=%zu path=%s",
                                             part.egtTexture.width,
                                             part.egtTexture.height,
                                             part.egtTexture.glTextureId,
                                             part.egtTexture.rgba.size(),
                                             part.spec.modelPath.c_str());
                                    } else {
                                        LOGW("facegen texture: egt upload "
                                             "failed path=%s (fallback default)",
                                             part.spec.modelPath.c_str());
                                    }
                                } else {
                                    LOGI("facegen texture: no egt path=%s "
                                         "(fallback default)",
                                         part.spec.modelPath.c_str());
                                }
                                const size_t meshVerts =
                                    part.basePositions.size();
                                const facegen::EgmApplyStats& stats =
                                    part.egmStats;
                                if (part.spec.slot == 0) {
                                    LOGI("facegen head: mesh=%zu egm=%u modes=%u "
                                         "applied_verts=%u changed_verts=%u max_delta=%.6f path=%s",
                                         meshVerts,
                                         part.sidecars.hasEgm
                                             ? part.sidecars.egm.vertexCount
                                             : 0u,
                                         stats.modesApplied,
                                         stats.appliedVertices,
                                         stats.verticesChanged, stats.maxDelta,
                                         part.spec.modelPath.c_str());
                                } else {
                                    LOGI("facegen head part: slot=%d mesh=%zu "
                                         "egm=%u modes=%u applied_verts=%u "
                                         "changed_verts=%u max_delta=%.6f path=%s",
                                         part.spec.slot, meshVerts,
                                         part.sidecars.hasEgm
                                             ? part.sidecars.egm.vertexCount
                                             : 0u,
                                         stats.modesApplied,
                                         stats.appliedVertices,
                                         stats.verticesChanged, stats.maxDelta,
                                         part.spec.modelPath.c_str());
                                }
                            } else {
                                failedCount++;
                            }
                        }
                        // #288 S7: per-frame TRI Md/Ms application on the
                        // slot's own TRI (never reads EGM/EGT). Weights come
                        // from the animData getter arrays (v1004 0x54c090
                        // path above); shipped static faces have all-zero
                        // weights, which leaves the base mesh untouched
                        // (v1004 §2.6).
                        if (part.loaded && part.mesh &&
                            part.sidecars.hasTri &&
                            !part.basePositions.empty()) {
                            std::vector<std::array<float, 3>> morphed;
                            if (facegen::applyTriMorphs(
                                    part.sidecars.tri,
                                    npc->facegenAnimData.getterWeights(),
                                    part.basePositions, morphed) &&
                                morphed.size() == part.basePositions.size()) {
                                bool differs = false;
                                const auto current =
                                    part.mesh->getVertexPositions();
                                if (current.size() != morphed.size()) {
                                    differs = true;
                                } else {
                                    for (size_t i = 0;
                                         i < morphed.size(); ++i) {
                                        if (current[i].x != morphed[i][0] ||
                                            current[i].y != morphed[i][1] ||
                                            current[i].z != morphed[i][2]) {
                                            differs = true;
                                            break;
                                        }
                                    }
                                }
                                if (differs) {
                                    std::vector<glm::vec3> updated;
                                    updated.reserve(morphed.size());
                                    for (const auto& p : morphed) {
                                        updated.emplace_back(p[0], p[1],
                                                             p[2]);
                                    }
                                    part.mesh->setVertexPositions(updated);
                                }
                            }
                        }
                    }
                } else if (!npc->facegenHeadPath.empty() &&
                           !npc->facegenHeadLoaded) {
                    // Legacy path for NPCs created before head[1..8] specs.
                    npc->facegenHeadLoaded = true;
                    if (auto cachedHead =
                            assetManager->loadNifBindPoseMesh(
                                npc->facegenHeadPath)) {
                        npc->facegenHeadMesh = cachedHead->clone();
                    }
                    if (npc->facegenHeadMesh) {
                        loadedCount++;
                        facegen::FaceGenSidecars sidecars;
                        facegen::loadSidecars(*assetManager, npc->facegenHeadPath,
                                              sidecars);
                        std::vector<glm::vec3> basePositions =
                            npc->facegenHeadMesh->getVertexPositions();
                        std::vector<std::array<float, 3>> positions;
                        positions.reserve(basePositions.size());
                        for (const glm::vec3& p : basePositions) {
                            positions.push_back({p.x, p.y, p.z});
                        }
                        facegen::EgmApplyStats stats;
                        const bool egmApplied =
                            sidecars.hasEgm &&
                            facegen::applyEgm(
                                sidecars.egm,
                                npc->facegenCoefficients.geometrySymmetric,
                                npc->facegenCoefficients.geometryAsymmetric,
                                positions, &stats);
                        if (egmApplied) {
                            std::vector<glm::vec3> morphed;
                            morphed.reserve(positions.size());
                            for (const auto& p : positions) {
                                morphed.emplace_back(p[0], p[1], p[2]);
                            }
                            npc->facegenHeadMesh->setVertexPositions(morphed);
                        }
                        LOGI("facegen head: mesh=%zu egm=%u modes=%u "
                             "applied_verts=%u changed_verts=%u max_delta=%.6f path=%s",
                             basePositions.size(),
                             sidecars.hasEgm ? sidecars.egm.vertexCount : 0u,
                             stats.modesApplied, stats.appliedVertices,
                             stats.verticesChanged, stats.maxDelta,
                             npc->facegenHeadPath.c_str());
                    } else {
                        failedCount++;
                    }
                }

                // Load mesh if not already loaded and asset path is set.
                // A failed NIF lookup re-scans the BSA archives, so remember paths that
                // already failed instead of retrying them on every frame.
                if (!npc->bodyMeshPaths.empty()) {
                    if (!npc->bodyMeshesLoaded) {
                        npc->bodyMeshesLoaded = true;
                        npc->bodyMeshes.clear();
                        std::vector<std::string> loadedPartPaths;
                        std::vector<std::shared_ptr<Mesh>> loadedPartMeshes;
                        // #343: the facegen head parts (owned per-NPC meshes)
                        // are skinned by the same idle skeleton. They were
                        // loaded above in this stream pass.
                        for (auto& headPart : npc->facegenHeadParts) {
                            if (!headPart.spec.active || !headPart.loaded ||
                                !headPart.mesh || headPart.spec.modelPath.empty()) {
                                continue;
                            }
                            loadedPartPaths.push_back(headPart.spec.modelPath);
                            loadedPartMeshes.push_back(headPart.mesh);
                        }
                        for (const std::string& partPath : npc->bodyMeshPaths) {
                            if (auto part = assetManager->loadNifBindPoseMesh(partPath)) {
                                // Each NPC needs its own vertex buffer because
                                // the idle skinning writes posed positions.
                                auto ownedPart = part->clone();
                                npc->bodyMeshes.push_back(ownedPart);
                                loadedPartPaths.push_back(partPath);
                                loadedPartMeshes.push_back(ownedPart);
                                loadedCount++;
                            } else {
                                failedCount++;
                            }
                        }
                        if (!npc->bodyMeshes.empty()) {
                            LOGI("NPC %u bind-pose parts: %zu/%zu loaded from %zu paths",
                                 npc->npcId, npc->bodyMeshes.size(),
                                 npc->bodyMeshPaths.size(), npc->bodyMeshPaths.size());
                            // #343: connect the spawned NPC to the idle KF and
                            // its skeleton so waiting animates instead of
                            // staying in bind pose.
                            auto runtime = std::make_shared<animation::NpcAnimationRuntime>();
                            if (runtime->initialize(*assetManager, npc->npcId,
                                                    npc->meshAssetPath,
                                                    loadedPartPaths,
                                                    loadedPartMeshes)) {
                                npc->npcAnimation = runtime;
                                LOGI("NPC %u idle animation runtime attached parts=%zu slot=%d",
                                     npc->npcId, loadedPartMeshes.size(),
                                     runtime->idleSlot());
                            } else {
                                LOGW("NPC %u idle animation runtime unavailable",
                                     npc->npcId);
                            }
                        }
                    }
                    if (npc->npcAnimation) {
                        npc->npcAnimation->update(deltaTime,
                                                  npc->aiState == AIState::IDLE);
                    }
                } else if (!npc->mesh && !npc->meshAssetPath.empty() &&
                    unresolvedNpcMeshes.find(npc->meshAssetPath) == unresolvedNpcMeshes.end()) {
                    npc->mesh = assetManager->loadNifMesh(npc->meshAssetPath);
                    if (npc->mesh) {
                        loadedCount++;
                    } else {
                        unresolvedNpcMeshes.insert(npc->meshAssetPath);
                        failedCount++;
                    }
                }

                // Update model matrix every frame
                npc->updateModelMatrix();
            }
            if (loadedCount > 0 || failedCount > 0) {
                LOGD("NPC mesh streaming: %zu loaded, %zu unresolved (radius %.0f)",
                     loadedCount, failedCount, NPC_MESH_STREAM_RADIUS);
            }
        }
    }

    // Safety check: if initialization failed, don't try to render
    if (!initialized) {
        static int nullRenderCount = 0;
        if (nullRenderCount % 60 == 0) {  // Log every 60 frames (~1 second at 60 FPS)
            LOGE("CRITICAL: render() called but Renderer is not initialized! worldManager=%p debugHUD=%p",
                 worldManager.get(), debugHUD.get());
        }
        nullRenderCount++;
        // Just clear the screen and return to prevent crash
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        GLCHECK_MSG("clear");
        return;
    }

    // Phase 47: Sky & Weather rendering
    if (skyWeatherSystem) {
        skyWeatherSystem->update(deltaTime);
    }

    // Render world objects
    if (worldManager) {
        // P15: exterior cell objects stay resident inside an interior cell but
        // must not be drawn over the interior view.
        if (!worldManager->isPlayerIndoors()) worldManager->render();
    } else {
        LOGW("worldManager is null!");
    }

    // Phase 66 P20: interior cell geometry (REFR resolved NIFs)
    renderInteriorObjects();

        // Phase 65: exterior static-object world (REFR -> MODL -> NIF). Draws after
        // the placeholder entities so real geometry can stand in before they are
        // removed, and before terrain so objects ground themselves on the heightmap.
        renderStaticObjects();

        // NPC bind-pose body/tail parts (RACE/GMST) for #293/#300.
        renderNpcMeshes();

        // Phase 65: Render exterior terrain from LAND heightmaps
        renderTerrainMeshes();

    // Phase 65: Render water surfaces from CELL XCLW levels on top of terrain
    renderWater();

    // Phase 50: distant LOD backdrop (horizon ring). Drawn after the near terrain
    // and before the sky dome, which sits at the far plane either way.
    renderDistantLod();

    // Phase 66: Render the weather-driven sky dome as the far background.
    renderSkyDome();

    // Phase XX: Render placeholder primitives for entities with missing meshes
    // (e.g., imperial_male.nif or imp.nif not present in APK assets)
    renderPlaceholderEntities();

    // Phase 31: Render WorldEntities (skinned meshes with bone matrices)
    if (!worldEntities.empty()) {
        // Create skinning shader if not exists (static for reuse)
        if (!shaderInitialized) {
            initSkinningShaderCache();
        }

        for (auto& entity : worldEntities) {
            if (!entity.isActive || !entity.isVisible) continue;

            // Update skeleton animation if entity has one
            if (entity.skeleton && entity.animator) {
                // Animation is already updated by PlayerController for player entity
                // For other entities, update here
                if (entity.type != WorldEntityType::ACTOR || !playerController) {
                    entity.animator->update(deltaTime);
                    entity.skeleton->update();
                }
            }

            // Compute model matrix
            glm::mat4 modelMatrix = entity.getModelMatrix();

            // Render skinned mesh
            if (entity.skinnedMesh && entity.skeleton) {
                const auto& boneMatrices = entity.skeleton->getSkinningMatrices();
                if (!boneMatrices.empty()) {
                    entity.skinnedMesh->updateBoneMatrices(boneMatrices);
                    entity.skinnedMesh->render(skinningShader, modelMatrix);
                }
            }
            // Render static mesh
            else if (entity.mesh) {
                entity.mesh->render(skinningShader, modelMatrix);
            }
        }
    }

    // ===== RETRO FILTER: Apply post-processing effects and render to screen =====
    if (retroFilter) {
        retroFilter->apply(retroSettings);
        retroFilter->renderToScreen();
    } else {
        LOGE("CRITICAL: retroFilter is NULL!");
    }

    // ===== NATIVE UI & HUD: Render directly on top of the screen at crisp, 100% full native resolution =====
    // Render 2D UI and HUD AFTER applying retro filter to completely prevent text corruption and layout distortion.

    // Update Debug HUD (DeltaTime is in milliseconds from the JNI layer)
    if (debugHUD) {
        debugHUD->update(deltaTime);
    }

    // Update new debug systems
    if (gameConsole) {
        gameConsole->update(deltaTime);
    }
    if (npcDebugVisualizer) {
        npcDebugVisualizer->setPlayerPosition(worldManager ? worldManager->getPlayerPosition() : glm::vec3(0.0f, 0.0f, 0.0f));
        npcDebugVisualizer->update(deltaTime);
    }
    if (worldDebugInfo) {
        worldDebugInfo->update(deltaTime);
    }
    if (performanceGraph) {
        performanceGraph->update(deltaTime);
    }

    // Render UI
    if (questUI) {
        questUI->render();
    }
    if (uiToast) {
        uiToast->render();
    }

    // Render Inventory UI
    if (inventoryUI && inventoryUI->isVisible()) {
        inventoryUI->render();
    }

    // Render Debug HUD. The character creation panel is a modal that owns the
    // screen, and the overlay's text was landing on top of the Name tab and the
    // field labels (#158), so it is dropped while that panel is up. The rest of
    // the time it behaves exactly as before; what belongs on the top left during
    // normal play is #156's call, not this one.
    if (debugHUD && !isChargenUiActive()) {
        debugHUD->render();
    }

    // Render new debug systems
    if (gameConsole) {
        gameConsole->render();
    }
    if (npcDebugVisualizer) {
        npcDebugVisualizer->render();
    }
    if (worldDebugInfo) {
        worldDebugInfo->render();
    }
    if (performanceGraph) {
        performanceGraph->render();
    }
    if (debugDraw) {
        // Use the camera for view/proj matrices.
        glm::mat4 viewMatrix;
        glm::mat4 projMatrix;
        const float aspect = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
        if (camera) {
            viewMatrix = camera->getViewMatrix();
            projMatrix = camera->getProjectionMatrix(aspect);
        }
        debugDraw->render(viewMatrix, projMatrix, screenWidth, screenHeight);
    }

    // Pause menu sits below its own sub-menus (Save/Load/Options) but above the world.
    if (uiPauseMenu && uiPauseMenu->isVisible()) {
        // RE 48: steady state is fully opaque; a running fade overrides it.
        uiPauseMenu->setFadeAlpha(menuFade.getAlpha(kPauseMenuFadeKey, true));
        uiPauseMenu->render();
    }

    // Render SaveLoadUI if visible (higher priority than SettingsUI)
    if (saveLoadUI && saveLoadUI->isVisible()) {
        saveLoadUI->render();
    }

    if (optionsUI && optionsUI->isVisible()) {
        optionsUI->render();
    }
    if (audioOptionsUI && audioOptionsUI->isVisible()) {
        audioOptionsUI->render();
    }
    if (gameplayOptionsUI && gameplayOptionsUI->isVisible()) {
        gameplayOptionsUI->render();
    }
    if (videoOptionsUI && videoOptionsUI->isVisible()) {
        videoOptionsUI->render();
    }
    if (videoDisplayUI && videoDisplayUI->isVisible()) {
        videoDisplayUI->render();
    }
    if (controlsOptionsUI && controlsOptionsUI->isVisible()) {
        controlsOptionsUI->render();
    }

    // Render Settings UI if visible
    if (settingsUI && settingsUI->isVisible()) {
        settingsUI->render();
    }

    // Hidden while SaveLoadUI is open: these overlays would otherwise draw over the dimmed menu
    const bool saveLoadOpen = (saveLoadUI && saveLoadUI->isVisible()) ||
                              (uiPauseMenu && uiPauseMenu->isVisible()) ||
                              (optionsUI && optionsUI->isVisible()) ||
                              (audioOptionsUI && audioOptionsUI->isVisible()) ||
                              (gameplayOptionsUI && gameplayOptionsUI->isVisible()) ||
                              (videoOptionsUI && videoOptionsUI->isVisible()) ||
                              (videoDisplayUI && videoDisplayUI->isVisible()) ||
                              (controlsOptionsUI && controlsOptionsUI->isVisible()) ||
                              isChargenUiActive();

    // Render Phase 9 UI Framework components (overlays on top of existing UI)
    if (uiSystem && !saveLoadOpen) {
        uiSystem->render();
    }

    // Render Virtual Controller (game overlay). Hidden while any menu owns the
    // screen - the same gate that neutralizes its input. While it is the active
    // scheme the legacy Phase 9 stick is kept hidden so the two do not stack
    // on the same screen corner.
    if (virtualController && virtualControllerEnabled && !showLauncher && !showTitleScreen &&
        !saveLoadOpen && !anyMenuOpen()) {
        if (joystick) joystick->setVisible(false);
        virtualController->update(deltaTime);
        virtualController->render();
    }

    // Render HUD System (health/mana/stamina bars, compass, status)
    if (hudVisible && !showLauncher && !showTitleScreen && !saveLoadOpen) {
        // Update HUD with player status
        if (playerController && hudRenderer) {
            auto player = playerController->getPlayer();
            if (player) {
                hudRenderer->setPlayerHealth(player->health, player->maxHealth);
                hudRenderer->setPlayerMana(player->magicka, player->maxMagicka);
                hudRenderer->setPlayerStamina(player->stamina, player->maxStamina);
                hudRenderer->setPlayerLevel(static_cast<int>(player->playerLevel));
                hudRenderer->setPlayerPosition(player->position);
            }
        }

        // Update compass with player rotation (yaw is the second component of rotation)
        if (playerController && hudCompass) {
            const glm::vec3& rotation = playerController->getPlayerRotation();
            hudCompass->setPlayerRotation(rotation.y);  // yaw component
        }

        // Render HUD components
        if (hudStatusDisplay) {
            hudStatusDisplay->update(deltaTime);
            hudStatusDisplay->render();
        }
        if (hudCompass) {
            hudCompass->update(deltaTime);
            hudCompass->render();
        }
        if (hudRenderer) {
            hudRenderer->update(deltaTime);
            hudRenderer->render();
        }
        // Crosshair spread driver (approximation pending RE of the retail
        // dynamic-crosshair trait 0xFAF consumer; see session memory followup).
        // Piecewise map of horizontal speed onto spread 0..1
        // (idle=0, walk/run 5.0 m/s=0.5, sprint 8.0 m/s=1.0; WALK_SPEED/
        // SPRINT_SPEED live in player_controller.cpp). Bow-draw input does not
        // exist in the port yet and is a future driver input.
        if (crosshair && playerController) {
            auto player = playerController->getPlayer();
            if (player) {
                const float hSpeed = std::hypot(player->velocity.x, player->velocity.z);
                float target = 0.0f;
                if (hSpeed > 0.3f) {
                    if (hSpeed < 5.0f) {
                        target = 0.5f * (hSpeed - 0.3f) / (5.0f - 0.3f);
                    } else if (hSpeed < 8.0f) {
                        target = 0.5f + 0.5f * (hSpeed - 5.0f) / 3.0f;
                    } else {
                        target = 1.0f;
                    }
                }
                const float prev = crosshair->getSpread();
                const float alpha = std::min(1.0f, deltaTime * 8.0f);
                crosshair->setSpread(prev + (target - prev) * alpha);
            }
        }
        if (crosshair && crosshairEnabled && !anyMenuOpen()) {
            crosshair->render();
        }
        if (targetInfo) {
            targetInfo->update(deltaTime);
            targetInfo->render();
        }
        if (activeEffects) {
            activeEffects->update(deltaTime);
            activeEffects->render();
        }
        if (dialogueUI && dialogueUI->isVisible()) {
            dialogueUI->update(deltaTime);
            dialogueUI->render();
        }
        if (bookReaderUI && bookReaderUI->isVisible()) {
            bookReaderUI->update(deltaTime);
            bookReaderUI->render();
        }
        if (containerMenuUI && containerMenuUI->isVisible()) {
            containerMenuUI->update(deltaTime);
            containerMenuUI->render();
        }
        if (shopUI && shopUI->isVisible()) {
            shopUI->update(deltaTime);
            shopUI->render();
        }
        if (sleepWaitMenuUI && sleepWaitMenuUI->isVisible()) {
            sleepWaitMenuUI->update(deltaTime);
            sleepWaitMenuUI->render();
        }
        if (levelUpMenuUI && levelUpMenuUI->isVisible()) {
            levelUpMenuUI->update(deltaTime);
            levelUpMenuUI->render();
        }
        if (quickKeysMenuUI && quickKeysMenuUI->isVisible()) {
            quickKeysMenuUI->update(deltaTime);
            quickKeysMenuUI->render();
        }
        if (fastTravelController && fastTravelController->isTravelInProgress()) {
            fastTravelController->update(deltaTime);
        }
    }

    // Render Floating Combat Text
    if (floatingText) {
        floatingText->render();
    }

    // Render spoken-dialogue subtitles (HUDSubtitleMenu; not gated behind menus,
    // matching the original which draws it over the HUD)
    if (subtitles) {
        subtitles->render(textRenderer.get(), static_cast<int>(screenWidth),
                          static_cast<int>(screenHeight));
    }

    // Character creation is opened after the world is initialized, so it must
    // be rendered in the gameplay pass rather than only in the title-screen
    // pass. Keep it as the front-most modal overlay while it owns input.
    if (isLegacyChargenActive()) {
        characterCreationUI->update(deltaTime);
        characterCreationUI->render();
    }
    if (isPanelChargenActive()) {
        raceSexPanel->update(deltaTime);
        raceSexPanel->render();
    }

    // Frame rate control - enforce target FPS
    // Note: native_activity.cpp also has frame timing, but this provides more precise control
    auto currentFrameTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float, std::milli> frameElapsed = currentFrameTime - lastFrameTime;
    float elapsedMs = frameElapsed.count();

    if (elapsedMs < frameTimeThreshold) {
        // Sleep to maintain target FPS (with microsecond precision)
        float sleepTimeMs = frameTimeThreshold - elapsedMs;
        auto sleepDuration = std::chrono::microseconds(static_cast<long long>(sleepTimeMs * 1000.0f));
        std::this_thread::sleep_for(sleepDuration);
        lastFrameTime = std::chrono::high_resolution_clock::now();
    } else {
        lastFrameTime = currentFrameTime;
    }

    // End performance monitoring (after frame limiting)
    if (performanceMonitor) {
        performanceMonitor->endFrame();

        // Log performance metrics every 300 frames (5 seconds at 60fps)
        static int frameCounter = 0;
        frameCounter++;
        if (frameCounter >= 300) {
            performanceMonitor->logPerformanceReport();
            frameCounter = 0;
        }
    }

    // DebugMenu/Console overlay - render last so it's always on top
    if (debugMenu) {
        debugMenu->update(deltaTime);
        if (debugMenu->isVisible()) {
            debugMenu->render();
        }
    }
    if (gameConsole && gameConsole->isVisible()) {
        gameConsole->render();
    }

    // Modal overlays last, from the shared tail (#194).
    drawModalOverlays();
}

void Renderer::drawModalOverlays() {
    // MessageMenu (0x3e9) is modal, so it is drawn after everything else. Both
    // render() paths (title and game) call this as their last draw, so the order
    // cannot drift between them: drawing it inside the title branch put the
    // dialog UNDER the chargen panel for the one frame that runs that branch
    // after New Game (#194). Future modal overlays belong here too.
    if (uiMessageBox && uiMessageBox->isVisible()) {
        uiMessageBox->render();
    }
}

// ============================================================
// Placeholder rendering for entities whose NIF meshes failed to load
// ============================================================

// We position the camera above and behind the world's centre so that
// the placeholder spheres are visible regardless of where the actual
// NPCs spawn. This is a debug visualisation, not a proper player camera.
static const float PH_CAMERA_HEIGHT = 60.0f;
static const float PH_CAMERA_DIST = -120.0f;

// Show1stPerson / Show3rdPerson camera mode (RE_EXE_REPORT.md §70.5).
// The console command writes PlayerCharacterState::viewStateFlag588
// (EXE offset 0x588 of the DAT_00B333C4 block); non-zero selects the
// first-person eye rig. Rotation components are in degrees (see
// ui_hud_compass.h setPlayerRotation), so the forward vector wraps
// yaw/pitch through radians() before the trig calls.
static bool playerFirstPersonView() {
    return game::PlayerCharacterGlobal::isValid() &&
           game::PlayerCharacterGlobal::get()->viewStateFlag588 != 0;
}

static glm::vec3 playerCameraEye(const glm::vec3& playerPos) {
    if (playerFirstPersonView()) {
        // Eye at head height, no third-person offset.
        return glm::vec3(playerPos.x, playerPos.y + PH_CAMERA_HEIGHT, playerPos.z);
    }
    return playerPos + glm::vec3(0.0f, PH_CAMERA_HEIGHT, PH_CAMERA_DIST);
}

static glm::mat4 playerCameraView(const glm::vec3& playerPos, const glm::vec3& playerRot) {
    const glm::vec3 eye = playerCameraEye(playerPos);
    const glm::vec3 up(0.0f, 1.0f, 0.0f);
    if (playerFirstPersonView()) {
        const float a = glm::radians(playerRot.y);
        const float p = glm::radians(playerRot.x);
        const glm::vec3 forward(std::sin(a) * std::cos(p), -std::sin(p),
                                -std::cos(a) * std::cos(p));
        return glm::lookAt(eye, eye + forward * 1000.0f, up);
    }
    return glm::lookAt(eye, playerPos, up);
}

// Simple icosphere vertices for placeholder sphere rendering
static const float ICOSAHEDRON_VERTS[] = {
    // 12 vertices of an icosahedron
     0.000f,  1.000f,  0.000f,
     0.894f,  0.447f,  0.000f,
     0.276f,  0.447f,  0.851f,
    -0.724f,  0.447f,  0.526f,
    -0.724f,  0.447f, -0.526f,
     0.276f,  0.447f, -0.851f,
     0.724f, -0.447f,  0.526f,
    -0.276f, -0.447f,  0.851f,
    -0.894f, -0.447f,  0.000f,
    -0.276f, -0.447f, -0.851f,
     0.724f, -0.447f, -0.526f,
     0.000f, -1.000f,  0.000f
};

static const unsigned short ICOSAHEDRON_INDICES[] = {
    0,1,2,  0,2,3,  0,3,4,  0,4,5,  0,5,1,
    1,6,2,  2,7,3,  3,8,4,  4,9,5,  5,10,1,
    6,7,2,  7,8,3,  8,9,4,  9,10,5, 10,6,1,
    11,6,10, 11,7,6, 11,8,7, 11,9,8, 11,10,9
};

// Simple color-only vertex shader for placeholder spheres
static const char* placeholderVertexSrc =
"#version 300 es\n"
"uniform mat4 uMVP;\n"
"in vec3 aPosition;\n"
"in vec3 aNormal;\n"
"out vec3 vNormal;\n"
"out vec3 vWorldPos;\n"
"void main() {\n"
"    vec4 worldPos = vec4(aPosition, 1.0);\n"
"    gl_Position = uMVP * worldPos;\n"
"    vNormal = aNormal;\n"
"    vWorldPos = aPosition;\n"
"}\n";

static const char* placeholderFragmentSrc =
"#version 300 es\n"
"precision mediump float;\n"
"uniform vec4 uColor;\n"
"uniform vec3 uLightDir;\n"
"in vec3 vNormal;\n"
"in vec3 vWorldPos;\n"
"out vec4 fragColor;\n"
"void main() {\n"
"    vec3 n = normalize(vNormal);\n"
"    float NdotL = max(dot(n, normalize(uLightDir)), 0.0);\n"
"    float ambient = 0.3;\n"
"    float diff = 0.7 * NdotL;\n"
"    fragColor = vec4(uColor.rgb * (ambient + diff), uColor.a);\n"
"}\n";

// ============================================================
// Phase 65: Terrain rendering from TES4 LAND heightmaps
// ============================================================
// Terrain shader. Blends the four LAND BTXT quadrant textures by per-vertex weights
// computed on the CPU, and falls back to a flat colour when no texture resolved.
static const char* terrainVertexSrc =
"#version 300 es\n"
"uniform mat4 uMVP;\n"
"in vec3 aPosition;\n"
"in vec3 aNormal;\n"
"in vec2 aUv;\n"
"in vec4 aBlend;\n"
"in vec4 aAddBlend;\n"
"out vec3 vNormal;\n"
"out vec2 vUv;\n"
"out vec4 vBlend;\n"
"out vec4 vAddBlend;\n"
"out vec3 vWorldPos;\n"
"void main() {\n"
"    gl_Position = uMVP * vec4(aPosition, 1.0);\n"
"    vNormal = aNormal;\n"
"    vUv = aUv;\n"
"    vBlend = aBlend;\n"
"    vAddBlend = aAddBlend;\n"
"    vWorldPos = aPosition;\n"
"}\n";

static const char* terrainFragmentSrc =
"#version 300 es\n"
"precision mediump float;\n"
"uniform sampler2D uTex0;\n"
"uniform sampler2D uTex1;\n"
"uniform sampler2D uTex2;\n"
"uniform sampler2D uTex3;\n"
"uniform sampler2D uTex4;\n"
"uniform sampler2D uTex5;\n"
"uniform sampler2D uTex6;\n"
"uniform sampler2D uTex7;\n"
"uniform vec4 uHasTex;\n"
"uniform vec4 uHasAddTex;\n"
"uniform vec4 uColor;\n"
"uniform vec3 uLightDir;\n"
"uniform vec3 uAmbientColor;\n"
"uniform vec3 uFogColor;\n"
"uniform vec2 uFogRange;\n"
"uniform vec3 uCameraPos;\n"
"in vec3 vNormal;\n"
"in vec2 vUv;\n"
"in vec4 vBlend;\n"
"in vec4 vAddBlend;\n"
"in vec3 vWorldPos;\n"
"out vec4 fragColor;\n"
"void main() {\n"
"    vec3 accum = vec3(0.0);\n"
"    float weightSum = 0.0;\n"
"    if (uHasTex.x > 0.5) { accum += texture(uTex0, vUv).rgb * vBlend.x; weightSum += vBlend.x; }\n"
"    if (uHasTex.y > 0.5) { accum += texture(uTex1, vUv).rgb * vBlend.y; weightSum += vBlend.y; }\n"
"    if (uHasTex.z > 0.5) { accum += texture(uTex2, vUv).rgb * vBlend.z; weightSum += vBlend.z; }\n"
"    if (uHasTex.w > 0.5) { accum += texture(uTex3, vUv).rgb * vBlend.w; weightSum += vBlend.w; }\n"
"    vec3 base = (weightSum > 0.001) ? (accum / weightSum) : uColor.rgb;\n"
"    // ATXT/VTXT layers are painted on top of the BTXT base. Each slot holds the\n"
"    // weight of one distinct LTEX drawn over a quadrant; the largest weight wins\n"
"    // so multiple slots do not accumulate a sun-bleached blend.\n"
"    float addWeight = 0.0;\n"
"    vec3 addAccum = vec3(0.0);\n"
"    if (uHasAddTex.x > 0.5) { addAccum += texture(uTex4, vUv).rgb * vAddBlend.x; addWeight += vAddBlend.x; }\n"
"    if (uHasAddTex.y > 0.5) { addAccum += texture(uTex5, vUv).rgb * vAddBlend.y; addWeight += vAddBlend.y; }\n"
"    if (uHasAddTex.z > 0.5) { addAccum += texture(uTex6, vUv).rgb * vAddBlend.z; addWeight += vAddBlend.z; }\n"
"    if (uHasAddTex.w > 0.5) { addAccum += texture(uTex7, vUv).rgb * vAddBlend.w; addWeight += vAddBlend.w; }\n"
"    vec3 color = base;\n"
"    if (addWeight > 0.001) {\n"
"        // Bilinear fade between the base ground and the painted layer.\n"
"        color = mix(base, addAccum / addWeight, min(addWeight, 1.0));\n"
"    }\n"
"    vec3 n = normalize(vNormal);\n"
"    float NdotL = max(dot(n, normalize(uLightDir)), 0.0);\n"
"    vec3 lit = color * (uAmbientColor + (1.0 - uAmbientColor) * NdotL);\n"
"    float fogDist = length(vWorldPos - uCameraPos);\n"
"    float fogFactor = clamp((fogDist - uFogRange.x) / max(uFogRange.y - uFogRange.x, 1.0), 0.0, 1.0);\n"
"    fragColor = vec4(mix(lit, uFogColor, fogFactor), 1.0);\n"
"}\n";

#ifdef AUDIO_SYSTEM_ENABLED
void Renderer::updateAreaBgm() {
    if (!audioManager || !worldManager || !combatManager) return;
    if (!audioManager->hasSoundDefinitions()) return;

    // Determine combat state (any active combat instance)
    const bool inCombat = combatManager->getActiveCombatCount() > 0;

    // Determine area category
    std::string category;
    auto cell = worldManager->getCurrentCell();
    if (inCombat) {
        category = "battle";
    } else if (cell && cell->cellType == CellType::INTERIOR) {
        category = "dungeon";
    } else {
        // Exterior: town vs explore based on cell name keywords
        const std::string& cellName = cell ? cell->cellName : std::string();
        static const char* townKeywords[] = {
            "Imperial City", "Chorrol", "Skingrad", "Anvil", "Bravil",
            "Bruma", "Cheydinhal", "Kvatch", "Leyawiin", "Weye",
            "Hackdirt", "Aleswell", "Water's Edge", "Border Watch",
            "Bleaker's Way", "Sardavar Leed", "Weatherleah", "Drakelowe"
        };
        bool isTown = false;
        for (const char* kw : townKeywords) {
            if (cellName.find(kw) != std::string::npos) {
                isTown = true;
                break;
            }
        }
        category = isTown ? "town" : "explore";
    }

    const std::string cellName = cell ? cell->cellName : std::string();

    // Detect state change
    const bool combatChanged = (inCombat != wasInCombat);
    const bool cellChanged = (cellName != lastBgmCellName);
    const bool categoryChanged = (category != currentBgmCategory);

    wasInCombat = inCombat;
    lastBgmCellName = cellName;

    if (!combatChanged && !cellChanged && !categoryChanged) {
        return;  // No state change
    }

    // Pick a random track from the category
    std::string key = pickRandomBgmTrack(category);
    if (key.empty()) {
        LOGW("No BGM tracks for category: %s", category.c_str());
        return;
    }

    LOGI("BGM switch: category=%s key=%s (combatChanged=%d cellChanged=%d)",
         category.c_str(), key.c_str(), combatChanged ? 1 : 0, cellChanged ? 1 : 0);
    audioManager->playMusic(key);
    currentBgmCategory = category;
}

std::string Renderer::pickRandomBgmTrack(const std::string& category) {
    if (!audioManager) return "";
    std::vector<std::string> candidates;
    const std::string prefix = "music/" + category + "_";
    const auto& defs = audioManager->getSoundDefs();
    for (const auto& pair : defs) {
        if (pair.second.type == 0 && pair.first.rfind(prefix, 0) == 0) {
            candidates.push_back(pair.first);
        }
    }
    if (candidates.empty()) return "";
    const int idx = oblivion::rng::rand_range(0, static_cast<int>(candidates.size()) - 1);
    return candidates[idx];
}
#endif

void Renderer::releaseTerrainMeshes() {
    for (auto& entry : terrainMeshes) {
        if (entry.second.vao) glDeleteVertexArrays(1, &entry.second.vao);
        if (entry.second.vbo) glDeleteBuffers(1, &entry.second.vbo);
        if (entry.second.ibo) glDeleteBuffers(1, &entry.second.ibo);
    }
    terrainMeshes.clear();

    // Water planes live as long as the terrain do; release them together so
    // nothing touches stale GL handles after cleanup or an EGL context swap.
    for (auto& entry : waterMeshes_) {
        if (entry.second.vao) glDeleteVertexArrays(1, &entry.second.vao);
        if (entry.second.vbo) glDeleteBuffers(1, &entry.second.vbo);
        if (entry.second.ibo) glDeleteBuffers(1, &entry.second.ibo);
    }
    waterMeshes_.clear();
}

// ============================================================
// Phase 65: Water rendering from CELL XCLW / WRLD WNAM-WHGT
// ============================================================
// Flat translucent planes at each cell's water level. The fragment shader applies
// a single-pass fresnel tint and fades by distance so the far water does not wash
// out the underlying terrain. Depth writes stay on so the water hides geometry
// underneath and later passes (entities, UI) sort above it correctly.
static const char* waterVertexSrc =
"#version 300 es\n"
"uniform mat4 uMVP;\n"
"in vec3 aPosition;\n"
"in vec3 aNormal;\n"
"out vec3 vNormal;\n"
"out vec3 vWorldPos;\n"
"void main() {\n"
"    vWorldPos = aPosition;\n"
"    vNormal = aNormal;\n"
"    gl_Position = uMVP * vec4(aPosition, 1.0);\n"
"}\n";

static const char* waterFragmentSrc =
"#version 300 es\n"
"precision mediump float;\n"
"uniform vec4 uColor;\n"
"uniform vec3 uReflectionColor;\n"
"uniform vec3 uCameraPos;\n"
"uniform vec3 uLightDir;\n"
"uniform vec3 uAmbientColor;\n"
"uniform vec3 uFogColor;\n"
"uniform vec2 uFogRange;\n"
"in vec3 vNormal;\n"
"in vec3 vWorldPos;\n"
"out vec4 fragColor;\n"
"void main() {\n"
"    vec3 N = normalize(vNormal);\n"
"    vec3 V = normalize(uCameraPos - vWorldPos);\n"
"    float fresnel = pow(1.0 - max(dot(N, V), 0.0), 3.0);\n"
"    // Blend the base water colour toward the WATR reflection colour at grazing\n"
"    // angles. The reflection colour is the game's own DATA byte 52 entry, so the\n"
"    // sheen matches the original material instead of a hardcoded sky tint.\n"
"    vec3 color = mix(uColor.rgb, uReflectionColor, fresnel * 0.45);\n"
"    // Weather-driven lighting, identical to the terrain pass: the flat plane's\n"
"    // normal is +Y so sun height modulates brightness while the ambient term\n"
"    // keeps the surface readable at night.\n"
"    float NdotL = max(dot(N, normalize(uLightDir)), 0.0);\n"
"    color *= uAmbientColor + (1.0 - uAmbientColor) * NdotL;\n"
"    float dist = length(uCameraPos - vWorldPos);\n"
"    float alpha = uColor.a * clamp(1.0 - dist / 14000.0, 0.2, 1.0);\n"
"    // Distance fog so the far water blends into the horizon like the terrain.\n"
"    color = mix(color, uFogColor, clamp((dist - uFogRange.x) / max(uFogRange.y - uFogRange.x, 1.0), 0.0, 1.0));\n"
"    fragColor = vec4(color, alpha);\n"
"}\n";

void Renderer::renderWater() {
    if (!worldManager) return;
    // P15: water planes are an exterior-only feature. Inside an interior cell the
    // exterior CELLs stay resident for fast re-entry, so suppress them here.
    if (worldManager->isPlayerIndoors()) return;

    const auto& cells = worldManager->getActiveCells();
    if (cells.empty()) return;

    // Compile the water shader once (flat translucent surface).
    if (!waterShaderInit) {
        initWaterShaderCache();
    }
    if (!waterShader) return;

    glm::mat4 viewMatrix;
    glm::mat4 projMatrix;
    const float aspect = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
    if (playerController) {
        viewMatrix = playerCameraView(playerController->getPlayerPosition(),
                                      playerController->getPlayerRotation());
        projMatrix = glm::perspective(glm::radians(60.0f), aspect, 10.0f, 20000.0f);
    } else if (camera) {
        viewMatrix = camera->getViewMatrix();
        projMatrix = camera->getProjectionMatrix(aspect);
    } else {
        return;
    }

    const glm::mat4 viewProj = projMatrix * viewMatrix;
    const glm::vec3 cameraPos = playerController
        ? playerCameraEye(playerController->getPlayerPosition())
        : glm::vec3(0.0f, 0.0f, 0.0f);

    // Water planes are built lazily per cell and evicted with the terrain mesh.
    // A 1x1 cell plane uses 4 vertices / 6 indices and is always the same shape,
    // so the only per-cell state is the plane's vertical offset.
    const float cellSize = 4096.0f;
    const float half = cellSize * 0.5f;

    // NOTE: there is no app-side frustum culling here. 'drawn' counts cells
    // whose plane was sent to glDrawElements; whether it is actually visible
    // is decided by GLES clipping against the viewport, which app-side code
    // cannot observe. 'waterCells' is the count of active exterior cells with
    // a drawable surface before any visibility filtering.
    size_t drawn = 0;
    size_t waterCells = 0;
    float minLevel = std::numeric_limits<float>::max();
    float maxLevel = -std::numeric_limits<float>::max();
    std::string waterCellNames;
    std::string waterCellCoords;
    for (const auto& cell : cells) {
        if (!cell) continue;
        if (cell->cellType != CellType::EXTERIOR) continue;
        if (!cell->hasWater) continue;
        // Only paint water over real ground so cells that never had LAND data
        // (and thus never render terrain) do not flash a lone blue plane.
        if (!cell->hasTerrain) continue;

        waterCells++;
        if (waterCells <= 8) {
            const char* name = cell->editorID.empty() ? "-" : cell->editorID.c_str();
            waterCellNames += std::string(name) + "; ";
            waterCellCoords += "[" + std::to_string(cell->cellX) + "," +
                               std::to_string(cell->cellY) + "@" +
                               std::to_string((int)cell->waterLevel) + "] ";
        }
        if (cell->waterLevel < minLevel) minLevel = cell->waterLevel;
        if (cell->waterLevel > maxLevel) maxLevel = cell->waterLevel;

        auto it = waterMeshes_.find(cell->cellId);
        if (it == waterMeshes_.end()) {
            WaterGpuMesh mesh;
            const float baseX = static_cast<float>(cell->cellX) * cellSize;
            const float baseZ = static_cast<float>(cell->cellY) * cellSize;
            const float y = cell->waterLevel;
            // A single plane at the cell's water level. Normal is +Y so the
            // fresnel term in the shader sees the viewer from above.
            const float vertices[6 * 4] = {
                baseX - half, y, baseZ - half, 0.0f, 1.0f, 0.0f,
                baseX + half, y, baseZ - half, 0.0f, 1.0f, 0.0f,
                baseX + half, y, baseZ + half, 0.0f, 1.0f, 0.0f,
                baseX - half, y, baseZ + half, 0.0f, 1.0f, 0.0f,
            };
            const uint16_t indices[6] = {0, 1, 2, 0, 2, 3};

            glGenVertexArrays(1, &mesh.vao);
            glGenBuffers(1, &mesh.vbo);
            glGenBuffers(1, &mesh.ibo);
            glBindVertexArray(mesh.vao);
            glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
            glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ibo);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
            glEnableVertexAttribArray(1);
            glBindVertexArray(0);
            mesh.indexCount = 6;

            waterMeshes_.emplace(cell->cellId, mesh);
            it = waterMeshes_.find(cell->cellId);
        }
        if (it == waterMeshes_.end()) continue;

        // Water is translucent: enable blending for this pass and restore it after.
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glUseProgram(waterShader);
        glUniformMatrix4fv(glGetUniformLocation(waterShader, "uMVP"),
                           1, GL_FALSE, viewProj.value_ptr());
        glUniform3fv(glGetUniformLocation(waterShader, "uCameraPos"), 1,
                     &cameraPos.x);
                // Weather-driven lighting and fog, identical to the terrain pass so the
                // water surface shares the current sun/ambient/fog with the ground.
                float sunX = 0.5f, sunY = 1.0f, sunZ = 0.3f;
                float ambR = 0.3f, ambG = 0.3f, ambB = 0.3f;
                float fogR = 0.2f, fogG = 0.2f, fogB = 0.2f;
                float fogFar = 20000.0f;
                if (skyWeatherSystem) {
                    skyWeatherSystem->getSunDirection(sunX, sunY, sunZ);
                    skyWeatherSystem->getAmbientColor(ambR, ambG, ambB);
                    skyWeatherSystem->getFogColor(fogR, fogG, fogB);
                    fogFar = skyWeatherSystem->getFogDistance();
                }
                glUniform3f(glGetUniformLocation(waterShader, "uLightDir"), sunX, sunY, sunZ);
                glUniform3f(glGetUniformLocation(waterShader, "uAmbientColor"), ambR, ambG, ambB);
                glUniform3f(glGetUniformLocation(waterShader, "uFogColor"), fogR, fogG, fogB);
                glUniform2f(glGetUniformLocation(waterShader, "uFogRange"), fogFar * 0.35f, fogFar);
        // Water colour comes from the cell's WATR record when present, so the
        // surface matches the game's original water material (deep blue/teal
        // for Tamriel's lakes and rivers) instead of a hardcoded placeholder.
        // In Oblivion's WATR DATA block the colour block is three RGBA (u8)
        // entries at byte offsets 44 (shallow), 48 (deep) and 52 (reflection);
        // the decoder normalises them to 0..1. Opacity (ANAM) is a 0..255 byte
        // scaled to 0..1. A fallback is used when the cell has no resolvable
        // WATR type or the record is too short.
        float waterColor[4] = {0.15f, 0.35f, 0.40f, 0.55f};
        float reflectionColor[3] = {0.55f, 0.67f, 0.78f};
        if (assetManager) {
            const auto& esmMgr = assetManager->getEsmManager();
            // v1023: cells without XCWT use the engine's DefaultWater record
            // (formID 0x00000018, created in 0x44AC20). Resolve it through the
            // same WATR lookup instead of keeping the hardcoded placeholder.
            const oblivion::WaterData* watr = cell->waterTypeFormID != 0
                ? esmMgr.findWater(cell->waterTypeFormID)
                : nullptr;
            if (!watr) watr = esmMgr.findWater(0x00000018);
            if (watr) {
                waterColor[0] = watr->deepColor[0];
                waterColor[1] = watr->deepColor[1];
                waterColor[2] = watr->deepColor[2];
                waterColor[3] = watr->opacity > 0
                    ? watr->opacity / 255.0f
                    : 0.55f;
                reflectionColor[0] = watr->reflectionColor[0];
                reflectionColor[1] = watr->reflectionColor[1];
                reflectionColor[2] = watr->reflectionColor[2];
            }
        }
        glUniform4fv(glGetUniformLocation(waterShader, "uColor"), 1, waterColor);
        glUniform3fv(glGetUniformLocation(waterShader, "uReflectionColor"), 1, reflectionColor);

        glBindVertexArray(it->second.vao);
        glDrawElements(GL_TRIANGLES, it->second.indexCount, GL_UNSIGNED_SHORT, nullptr);
        drawn++;
    }
    glBindVertexArray(0);
    glDisable(GL_BLEND);
    glUseProgram(0);

    // Drop water meshes for cells that have left the active set so the GPU buffer
    // does not linger for the rest of the session.
    for (auto meshIt = waterMeshes_.begin(); meshIt != waterMeshes_.end();) {
        bool active = false;
        for (const auto& c : cells) {
            if (c && c->cellId == meshIt->first) { active = true; break; }
        }
        if (!active) {
            if (meshIt->second.vao) glDeleteVertexArrays(1, &meshIt->second.vao);
            if (meshIt->second.vbo) glDeleteBuffers(1, &meshIt->second.vbo);
            if (meshIt->second.ibo) glDeleteBuffers(1, &meshIt->second.ibo);
            meshIt = waterMeshes_.erase(meshIt);
        } else {
            ++meshIt;
        }
    }

    static int waterLogFrame = 0;
    if (++waterLogFrame % 120 == 1) {
        LOGI("Water: %zu active cells with water, %zu drawn (no app-side culling), "
             "cache=%zu, level range=%.1f..%.1f%s%s",
             waterCells, drawn, waterMeshes_.size(),
             minLevel <= maxLevel ? minLevel : 0.0f,
             minLevel <= maxLevel ? maxLevel : 0.0f,
             waterCellNames.empty() ? "" : (" | cells=" + waterCellNames).c_str(),
             waterCellCoords.empty() ? "" : (" | coords=" + waterCellCoords).c_str());
    }
}

// Sky dome vertex shader: transforms a unit hemisphere centred on the camera.
static const char* kSkyVertexSrc = R"(#version 300 es
precision highp float;
layout(location = 0) in vec3 aPosition;
uniform mat4 uVP;
out vec3 vDirection;
void main() {
    vec4 p = uVP * vec4(aPosition, 1.0);
    gl_Position = p.xyww; // push depth to the far plane so the dome stays as backdrop
    vDirection = aPosition;
}
)";

// Phase 50: distant LOD. The horizon ring is generated at initialize() time,
// and updateDistantLodMeshes() (Phase 65) keeps a ring of low-detail terrain
// meshes registered for the cells between the active 3x3 block and the fade
// distance. The view-projection is built here, from the same camera the terrain
// and water passes use, because the manager needs a real matrix to derive its
// frustum planes from - the weave phase used to hand it an uninitialised one.
void Renderer::renderDistantLod() {
    DistantLodManager& lod = DistantLodManager::instance();
    if (!lod.isInitialized()) return;

    // Interiors have no worldspace, and their ceilings must not be pierced by an
    // outdoor horizon ring.
    if (worldManager && worldManager->isPlayerIndoors()) return;

    // Phase 65: keep the LOD mesh ring around the player populated. Runs before
    // the draw so newly registered meshes are visible this frame.
    updateDistantLodMeshes();

    // Phase 65: give the LOD pass the same linear weather fog the terrain, water
    // and static-object passes use. The Phase 50 default was an exponential curve
    // in its own colour that saturated long before the far plane, which hid the
    // original LOD textures behind a fog wall of a different tint.
    float fogR = 0.2f, fogG = 0.2f, fogB = 0.2f;
    float fogFar = kDistantLodFarPlane;
    if (skyWeatherSystem) {
        skyWeatherSystem->getFogColor(fogR, fogG, fogB);
        fogFar = std::max(1.0f, skyWeatherSystem->getFogDistance());
    }
    lod.setFog(fogR, fogG, fogB, fogFar * 0.35f, fogFar);

    glm::mat4 viewMatrix;
    glm::mat4 projMatrix;
    const float aspect = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
    if (playerController) {
        viewMatrix = playerCameraView(playerController->getPlayerPosition(),
                                      playerController->getPlayerRotation());
        projMatrix = glm::perspective(glm::radians(60.0f), aspect, 10.0f,
                                      kDistantLodFarPlane);
    } else if (camera) {
        viewMatrix = camera->getViewMatrix();
        projMatrix = camera->getProjectionMatrix(aspect);
    } else {
        return;
    }

    const glm::mat4 viewProj = projMatrix * viewMatrix;
    lod.render(this, viewProj);
    renderDistantObjectLod(viewProj);
}

    // Phase 65: keep the distant LOD populated.
    //
    // Preferred source: the landscape LOD shipped with the game - one pre-baked
    // mesh per 32-cell block covering the entire worldspace, textured with the
    // matching 1024x1024 DXT1 page. This is what OriginalLodProvider streams.
    //
    // Fallback (worldspaces without shipped LOD): the active 3x3 block is drawn in
    // full detail by renderTerrainMeshes(), and the cells one and two rings further
    // out (Chebyshev distance 2..3) get a low-detail mesh generated from the same
    // ESM LAND heightmap, downsampled by the manager. The default
    // DistantLodConfig (maxDistance=2048) predates cell-based terrain and is
    // smaller than one cell, so it is widened here to reach the outer ring.
void Renderer::updateDistantLodMeshes() {
    if (!worldManager || !assetManager) return;

    DistantLodManager& lod = DistantLodManager::instance();
    if (!lod.isInitialized()) return;

    // Phase 65: prefer the shipped landscape LOD. 'meshes\landscape\lod' holds one
    // pre-baked mesh per 32-cell block and 'textures\landscapelod\generated' the
    // matching 1024x1024 texture, which is what the original engine draws there.
    // Coverage reaches the LOD far plane rather than the (much smaller) mesh-ring
    // distance so no gap is left open at the horizon.
    OriginalLodProvider& original = OriginalLodProvider::instance();
    const glm::vec3 playerPos = worldManager->getPlayerPosition();
    const int originalBlocks = original.update(assetManager.get(),
                                               worldManager->getCurrentWorldspace(),
                                               playerPos, kDistantLodFarPlane);

    // Shipped object LOD (.lod files next to the landscape blocks): statics
    // referenced by RE-parsed FORM records, streamed per cell around the
    // player. Drawing is deferred (instances exposed via activeCells()), so
    // this only builds the cell index and must not affect the landscape
    // fallback decision below.
    OriginalObjectLodProvider::instance().update(
        assetManager.get(),
        assetManager ? &assetManager->getEsmManager() : nullptr,
        worldManager->getCurrentWorldspace(),
        playerPos, kDistantLodFarPlane);

    // Cells of the fallback ring, tracked so that switching between the two
    // sources unregisters the meshes of the one that is no longer used.
    static std::unordered_set<uint64_t> lodCellKeys;
    static std::unordered_set<uint64_t> lodCellKeysThisFrame;

    const auto fallbackMeshId = [](uint64_t key) {
        return "lod_" + std::to_string(static_cast<int>(key >> 32)) + "_" +
               std::to_string(static_cast<int>(key & 0xFFFFFFFFu));
    };

    if (originalBlocks > 0) {
        // Original LOD available: drop any generated LAND meshes. Both describe
        // the same landscape at different detail levels, so keeping both would
        // z-fight one against the other.
        for (const uint64_t key : lodCellKeys) {
            lod.unregisterLodMesh(fallbackMeshId(key));
        }
        lodCellKeys.clear();
        lodCellKeysThisFrame.clear();

        // The placeholder horizon ring sits inside the radius the original
        // blocks now cover, so it would be drawn as a grey band across them.
        lod.setHorizonRingEnabled(false);
        return;
    }

    // No original LOD for this worldspace: fall back to low-detail meshes
    // generated from the ESM LAND heightmap, and to the placeholder horizon ring
    // for the void beyond them.
    lod.setHorizonRingEnabled(true);

    // Widen the Phase 50 defaults to cell-scale distances. One cell spans
    // CELL_SIZE units; the outer LOD ring sits ~2-3 cells from the player.
    const DistantLodConfig& cfg = lod.getConfig();
    if (cfg.maxDistance < static_cast<float>(CELL_SIZE) * 3.0f) {
        DistantLodConfig scaled = cfg;
        scaled.maxDistance = static_cast<float>(CELL_SIZE) * 3.0f;
        scaled.fadeStartDistance = static_cast<float>(CELL_SIZE) * 2.0f;
        scaled.fadeEndDistance = static_cast<float>(CELL_SIZE) * 3.0f;
        scaled.lodThresholdNear = static_cast<float>(CELL_SIZE);
        scaled.lodThresholdFar = static_cast<float>(CELL_SIZE) * 2.0f;
        lod.setConfig(scaled);
    }

    const int playerCellX = static_cast<int>(std::floor(playerPos.x / static_cast<float>(CELL_SIZE)));
    const int playerCellY = static_cast<int>(std::floor(playerPos.z / static_cast<float>(CELL_SIZE)));

    lodCellKeysThisFrame.clear();

    const oblivion::ESMManager* esmMgrPtr = &assetManager->getEsmManager();
    const int maxLodMeshes = lod.getConfig().maxLodMeshes;

    // Chebyshev distance 2..3 around the player cell. Distance 0..1 is the
    // active 3x3 block drawn in full detail; anything further is beyond the
    // widened maxDistance and gets unregistered below.
    for (int dy = -3; dy <= 3; ++dy) {
        for (int dx = -3; dx <= 3; ++dx) {
            const int cheb = std::max(std::abs(dx), std::abs(dy));
            if (cheb < 2 || cheb > 3) continue;

            const int cellX = playerCellX + dx;
            const int cellY = playerCellY + dy;
            const uint64_t key = (static_cast<uint64_t>(cellX) << 32) |
                                 (static_cast<uint64_t>(cellY) & 0xFFFFFFFFu);
            lodCellKeysThisFrame.insert(key);

            if (lodCellKeys.count(key)) continue;  // already generated
            if (static_cast<int>(lodCellKeys.size()) >= maxLodMeshes) continue;

            const std::shared_ptr<Cell> cell = worldManager->getCellByCoord(cellX, cellY);
            if (!cell || cell->cellType != CellType::EXTERIOR || !cell->hasTerrain) continue;
            if (!cell->hasDenseTerrain() && !expandCellTerrain(*cell, *esmMgrPtr)) continue;

            LodMeshData mesh = lod.generateLodFromLand(cell->heightData, cellX, cellY, 0);
            lod.registerLodMesh(fallbackMeshId(key), mesh);
            lodCellKeys.insert(key);
        }
    }

    // Unregister meshes for cells that left the ring (player moved on).
    for (const uint64_t key : lodCellKeys) {
        if (lodCellKeysThisFrame.count(key)) continue;
        lod.unregisterLodMesh(fallbackMeshId(key));
    }
    lodCellKeys = std::move(lodCellKeysThisFrame);
}

// Phase 66: Render the weather-driven sky dome. The shader source comes from
// SkyWeatherSystem::generateSkyShader(), and every uniform (zenith/horizon
// colour, sun direction/colour/intensity, time) is fed from the live weather
// state so the sky reflects the current time of day and weather conditions.
void Renderer::renderSkyDome() {
    if (!skyWeatherSystem) return;

    // Phase 66: The sky dome is an exterior-only backdrop. Interior cells
    // (houses, caves, ruins) have their own ceiling geometry and must not show
    // the outdoor sky, so skip the dome whenever the player is indoors.
    if (worldManager) {
        // Interior cells have no grid coordinate, so getCellAt() cannot find
        // them; ask the manager directly (P15).
        if (worldManager->isPlayerIndoors()) {
            return;
        }
    }

    if (!skyInit) {
        initSkyShaderCache();
    }
    if (!skyProgram || !skyVao || skyIndexCount == 0) return;

    // Camera matrices; strip translation so the dome stays centred on the viewer.
    glm::mat4 viewMatrix;
    glm::mat4 projMatrix;
    const float aspect = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
    if (playerController) {
        viewMatrix = playerCameraView(playerController->getPlayerPosition(),
                                      playerController->getPlayerRotation());
        projMatrix = glm::perspective(glm::radians(60.0f), aspect, 10.0f, 20000.0f);
    } else if (camera) {
        viewMatrix = camera->getViewMatrix();
        projMatrix = camera->getProjectionMatrix(aspect);
    } else {
        return;
    }
    // Strip translation so the dome stays centred on the viewer.
    glm::mat4 viewRot = viewMatrix;
    float* vp = viewRot.value_ptr();
    vp[12] = 0.0f; vp[13] = 0.0f; vp[14] = 0.0f; vp[15] = 1.0f;
    const glm::mat4 viewProj = projMatrix * viewRot;

    const auto& weather = skyWeatherSystem->getCurrentWeather();
    float fogR, fogG, fogB;
    skyWeatherSystem->getFogColor(fogR, fogG, fogB);
    float sunX, sunY, sunZ;
    skyWeatherSystem->getSunDirection(sunX, sunY, sunZ);

    glUseProgram(skyProgram);
    glUniformMatrix4fv(glGetUniformLocation(skyProgram, "uVP"), 1, GL_FALSE, viewProj.value_ptr());
    glUniform3f(glGetUniformLocation(skyProgram, "uZenithColor"),
                weather.sky.zenith[0], weather.sky.zenith[1], weather.sky.zenith[2]);
    glUniform3f(glGetUniformLocation(skyProgram, "uHorizonColor"), fogR, fogG, fogB);
    glUniform3f(glGetUniformLocation(skyProgram, "uSunDir"), sunX, sunY, sunZ);
    glUniform3f(glGetUniformLocation(skyProgram, "uSunColor"),
                weather.sun.color[0], weather.sun.color[1], weather.sun.color[2]);
    glUniform1f(glGetUniformLocation(skyProgram, "uSunIntensity"), weather.sun.intensity);
    glUniform1f(glGetUniformLocation(skyProgram, "uTime"), skyWeatherSystem->getGameTime());

    // Draw with depth writes disabled so the dome remains the far backdrop and
    // does not occlude any subsequent geometry.
    glDepthMask(GL_FALSE);
    glBindVertexArray(skyVao);
    glDrawElements(GL_TRIANGLES, skyIndexCount, GL_UNSIGNED_SHORT, nullptr);
    glBindVertexArray(0);
    glDepthMask(GL_TRUE);
    glUseProgram(0);
}

// ============================================================
// Phase 66 P20: interior cell geometry
// ============================================================
// Interior statics differ from the placeholder spheres in two ways that need
// their own shader: the player stands *inside* them (so back faces must be lit,
// not black) and they carry rotations (so normals must follow the model matrix).
static const char* interiorVertexSrc =
"#version 300 es\n"
"uniform mat4 uMVP;\n"
"uniform mat4 uModel;\n"
"in vec3 aPosition;\n"
"in vec3 aNormal;\n"
"out vec3 vNormal;\n"
"out vec3 vWorldPos;\n"
"void main() {\n"
"    gl_Position = uMVP * vec4(aPosition, 1.0);\n"
"    vNormal = mat3(uModel) * aNormal;\n"
"    vWorldPos = (uModel * vec4(aPosition, 1.0)).xyz;\n"
"}\n";

static const char* interiorFragmentSrc =
"#version 300 es\n"
"precision mediump float;\n"
"uniform vec4 uColor;\n"
"uniform vec3 uLightDir;\n"
"uniform vec3 uFogColor;\n"
"uniform vec2 uFogRange;\n"
"uniform vec3 uCameraPos;\n"
"uniform float uFogEnabled;\n"
"in vec3 vNormal;\n"
"in vec3 vWorldPos;\n"
"out vec4 fragColor;\n"
"void main() {\n"
"    vec3 n = normalize(vNormal);\n"
"    float NdotL = abs(dot(n, normalize(uLightDir)));\n"
"    vec3 color = uColor.rgb * (0.35 + 0.65 * NdotL);\n"
"    if (uFogEnabled > 0.5) {\n"
"        float fogDist = length(vWorldPos - uCameraPos);\n"
"        float fogFactor = clamp((fogDist - uFogRange.x) / max(uFogRange.y - uFogRange.x, 1.0), 0.0, 1.0);\n"
"        color = mix(color, uFogColor, fogFactor);\n"
"    }\n"
"    fragColor = vec4(color, uColor.a);\n"
"}\n";

// #288 LT-3b S6: NPC shader adds the EGT face texture sampler. renderNpcMeshes
// binds either the part's uploaded EGT RGBA8 texture or the default white
// fallback, so the sampler always references a valid 2D texture. aTexCoord is
// Mesh attribute 2 (geometry/mesh.cpp setupVertexAttributes).
static const char* npcVertexSrc =
"#version 300 es\n"
"layout(location = 0) in vec3 aPosition;\n"
"layout(location = 1) in vec3 aNormal;\n"
"layout(location = 2) in vec2 aTexCoord;\n"
"uniform mat4 uMVP;\n"
"uniform mat4 uModel;\n"
"out vec3 vNormal;\n"
"out vec3 vWorldPos;\n"
"out vec2 vTexCoord;\n"
"void main() {\n"
"    gl_Position = uMVP * vec4(aPosition, 1.0);\n"
"    vNormal = mat3(uModel) * aNormal;\n"
"    vWorldPos = (uModel * vec4(aPosition, 1.0)).xyz;\n"
"    vTexCoord = aTexCoord;\n"
"}\n";

static const char* npcFragmentSrc =
"#version 300 es\n"
"precision mediump float;\n"
"uniform vec4 uColor;\n"
"uniform vec3 uLightDir;\n"
"uniform vec3 uFogColor;\n"
"uniform vec2 uFogRange;\n"
"uniform vec3 uCameraPos;\n"
"uniform float uFogEnabled;\n"
"uniform sampler2D uFaceTexture;\n"
"uniform float uUseFaceTexture;\n"
"in vec3 vNormal;\n"
"in vec3 vWorldPos;\n"
"in vec2 vTexCoord;\n"
"out vec4 fragColor;\n"
"void main() {\n"
"    vec3 n = normalize(vNormal);\n"
"    float NdotL = abs(dot(n, normalize(uLightDir)));\n"
"    vec3 baseColor = uColor.rgb;\n"
"    if (uUseFaceTexture > 0.5) {\n"
"        baseColor *= texture(uFaceTexture, vTexCoord).rgb;\n"
"    }\n"
"    vec3 color = baseColor * (0.35 + 0.65 * NdotL);\n"
"    if (uFogEnabled > 0.5) {\n"
"        float fogDist = length(vWorldPos - uCameraPos);\n"
"        float fogFactor = clamp((fogDist - uFogRange.x) / max(uFogRange.y - uFogRange.x, 1.0), 0.0, 1.0);\n"
"        color = mix(color, uFogColor, fogFactor);\n"
"    }\n"
"    fragColor = vec4(color, uColor.a);\n"
"}\n";

// Interior statics are authored Z-up, the engine renders Y-up. Rotating -90
// degrees about X maps the authored +Z to the engine's +Y.
static glm::mat4 interiorAxisFix() {
    return glm::rotate(glm::mat4(), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
}

// Phase 65: register every ESM door REFR with DoorManager.
//
// A door REFR's XTEL subrecord names the *target door reference*, not the
// destination cell, so each link needs one hop: target REFR -> its cellFormID
// -> CellData. That hop needs the whole reference and cell list at once, which
// only exists here, after the ESM has been parsed. Both lists are indexed into
// hash maps first so the walk stays linear instead of O(doors * refs).
//
// Links are one-way in this corpus, so every door is registered with its own
// resolved destination and the pair is never assumed symmetric.
size_t Renderer::registerEsmDoors() {
    if (!worldManager || !assetManager) return 0;

    DoorManager* doorMgr = worldManager->getDoorManager();
    if (!doorMgr) return 0;

    const auto& esmMgr = assetManager->getEsmManager();
    const auto& refs = esmMgr.getAllReferences();
    const auto& cells = esmMgr.getAllCells();
    if (refs.empty() || cells.empty()) return 0;

    std::unordered_map<uint32_t, const oblivion::ReferenceData*> refByFormID;
    refByFormID.reserve(refs.size());
    for (const auto& ref : refs) {
        if (ref.formID != 0) refByFormID.emplace(ref.formID, &ref);
    }

    std::unordered_map<uint32_t, const oblivion::CellData*> cellByFormID;
    cellByFormID.reserve(cells.size());
    for (const auto& cell : cells) {
        if (cell.formID != 0) cellByFormID.emplace(cell.formID, &cell);
    }

    // The world build registers only exterior cells, so a door in an interior
    // has no Cell to look up; formID-keyed lookups above cover both cases.
    doorMgr->clearDoors();

    size_t registered = 0;
    size_t doorRefs = 0;
    size_t noXtel = 0;
    size_t unresolvedTarget = 0;
    size_t unresolvedCell = 0;
    for (const auto& ref : refs) {
        if (ref.refType != 0) continue;
        if (!ref.isEnabled()) continue;  // XESP / initially disabled (v943)
        if (!esmMgr.findDoor(ref.baseFormID)) continue;
        ++doorRefs;

        if (!ref.hasXtel || ref.doorTargetFormID == 0) {
            ++noXtel;
            continue;
        }

        auto targetIt = refByFormID.find(ref.doorTargetFormID);
        if (targetIt == refByFormID.end()) {
            ++unresolvedTarget;
            continue;
        }
        const oblivion::ReferenceData& targetRef = *targetIt->second;

        auto destCellIt = cellByFormID.find(targetRef.cellFormID);
        if (destCellIt == cellByFormID.end()) {
            ++unresolvedCell;
            continue;
        }
        const oblivion::CellData& destCell = *destCellIt->second;

        const oblivion::DoorData* doorData = esmMgr.findDoor(ref.baseFormID);

        Door door;
        door.doorId = ref.formID;
        // ESM coordinates are Z-up; the engine is Y-up.
        door.position = glm::vec3(ref.position.x, ref.position.z, ref.position.y);
        door.rotation = glm::vec3(ref.rotation.x, ref.rotation.z, ref.rotation.y);
        door.sourceCellFormID = ref.cellFormID;
        door.destinationCell = destCell.formID;
        // A destination in a non-main worldspace (e.g. Realm of Sheogorath) is
        // an exterior cell the world build skips, so it is unreachable by grid
        // coordinate. Treat it as an interior so enterInteriorCell() registers
        // it and the player can still travel there.
        const uint32_t mainWorldspace = worldManager->getCurrentWorldspace();
        door.destinationIsInterior =
            !destCell.isExterior ||
            (mainWorldspace != 0 && destCell.worldspaceID != mainWorldspace);
        door.destinationCellName = destCell.fullName.empty() ? destCell.editorID
                                                             : destCell.fullName;
        door.destinationEditorID = destCell.editorID;
        // Spawn on the *target* door so the player lands where the matching door
        // stands. XTEL carries the same transform, but the target reference is
        // authoritative when the two disagree.
        door.destinationPos =
            glm::vec3(targetRef.position.x, targetRef.position.z, targetRef.position.y);
        door.destinationRotation =
            glm::vec3(0.0f, targetRef.rotation.z, 0.0f);
        door.interactionRadius = 2.0f;
        if (doorData) {
            door.modelPath = doorData->modelPath;
            door.name = doorData->fullName.empty() ? doorData->editorID : doorData->fullName;
        }
        if (door.name.empty()) {
            door.name = "Door " + formIDToHex(ref.formID);
        }
        door.nameJa = door.name;

        doorMgr->registerDoor(door);
        ++registered;
    }

    LOGI("Door transitions: %zu doors registered (%zu door REFRs, %zu without XTEL, "
         "%zu target ref unresolved, %zu target cell unresolved)",
         registered, doorRefs, noXtel, unresolvedTarget, unresolvedCell);
    return registered;
}

// A placement this close to the player counts as "the player is already in the
// room": a door destination sits a few tens of units from the door REFR it
// targets, while the origin of a displaced cell is thousands of units away.
static constexpr float INTERIOR_SPAWN_NEARBY = 512.0f;

// Put the player where the interior geometry is.
//
// REFR positions are cell relative, but a cell's origin is not necessarily
// inside the room: the first interior cell in this corpus spans
// lo=(-1309,-3392,-67) / hi=(5472,7104,2287) in authored units, so a player
// parked at (0,0,0) sees nothing but the clear colour (measured: 97.4% of the
// frame was clear, and every sampled placement projected outside the frustum).
// The anchor therefore has to come from the placements themselves: their
// component-wise centroid, converted from authored Z-up to engine Y-up the same
// way interiorAxisFix() converts the draw matrices.
//
// A player that is already near a placement is left alone, so a door
// destination - a legitimate spawn - is never overridden.
void Renderer::anchorPlayerToInteriorCell(const std::vector<InteriorObjectPlacement>& placements) {
    if (!playerController || !worldManager) return;

    // A single unset float would poison the centroid, so skip those placements.
    const auto finite = [](const glm::vec3& v) {
        return v.x > -1.0e30f && v.x < 1.0e30f && v.y > -1.0e30f && v.y < 1.0e30f &&
               v.z > -1.0e30f && v.z < 1.0e30f;
    };

    const glm::vec3 player = playerController->getPlayerPosition();
    glm::vec3 sum(0.0f, 0.0f, 0.0f);
    size_t count = 0;
    float nearest = 1.0e30f;
    for (const auto& p : placements) {
        const glm::vec3 e(p.position.x, p.position.z, -p.position.y);
        if (!finite(e)) continue;
        sum += e;
        ++count;
        const float d = glm::length(e - player);
        if (d < nearest) nearest = d;
    }
    if (count == 0 || nearest <= INTERIOR_SPAWN_NEARBY) return;

    const glm::vec3 anchor = sum / static_cast<float>(count);
    LOGI("Interior spawn: player (%.0f,%.0f,%.0f) is %.0f units from the nearest of "
         "%zu placements; anchored to their centroid (%.0f,%.0f,%.0f)",
         player.x, player.y, player.z, nearest, count, anchor.x, anchor.y, anchor.z);
    playerController->setPosition(anchor);
    worldManager->setPlayerPosition(anchor);
}

// Resolve the current interior cell's REFR records into WorldObjects, once.
// Safe to call every frame: WorldManager::placeInteriorObjects refuses to add a
// second copy, so this returns 0 on all but the first call for a given cell.
size_t Renderer::ensureInteriorObjectsPlaced() {
    if (!worldManager || !objectPlacer || !assetManager) return 0;
    if (!worldManager->isPlayerIndoors()) return 0;

    auto cell = worldManager->getCurrentCell();
    if (!cell) return 0;
    if (!cell->staticObjects.empty() || !cell->dynamicObjects.empty()) return 0;

    const auto placements =
        objectPlacer->collectInteriorPlacements(cell->tesFormID, assetManager->getEsmManager());
    const size_t placed = worldManager->placeInteriorObjects(cell->tesFormID, placements);
    if (placed > 0) {
        anchorPlayerToInteriorCell(placements);
    }
    return placed;
}

// Place ACHR/ACRE actors for the current interior cell, once per cell.
size_t Renderer::ensureInteriorActorsPlaced() {
    if (!worldManager || !assetManager) return 0;
    if (!worldManager->isPlayerIndoors()) return 0;

    auto cell = worldManager->getCurrentCell();
    if (!cell) return 0;
    if (interiorActorsPlacedCells_.count(cell->tesFormID)) return 0;

    NpcManager* npcMgr = worldManager->getNpcManager();
    if (!npcMgr || !aiScheduler) return 0;

    const auto& esmMgr = assetManager->getEsmManager();
    const auto& refs = esmMgr.getAllReferences();

    size_t placed = 0;
    // Interior reference positions are cell-relative; pre-index every placed
    // object/actor so PLDT type0 resolves regardless of REFR order.
    std::unordered_map<uint32_t, glm::vec3> interiorRefPositions;
    for (const auto& ref : refs) {
        if (ref.cellFormID == cell->tesFormID) {
            interiorRefPositions.emplace(
                ref.formID,
                glm::vec3(ref.position.x, ref.position.z, ref.position.y));
        }
    }
    const auto actorRefBases = BuildActorReferenceBaseMap(esmMgr);
    for (const auto& ref : refs) {
        if (ref.cellFormID != cell->tesFormID) continue;
        if (ref.refType == 0) continue;  // skip object REFRs
        if (!ref.isEnabled()) continue;  // XESP / initially disabled (v943)

        // Interior positions are Z-up cell-relative. Swap Y/Z for engine Y-up.
        const glm::vec3 pos(ref.position.x, ref.position.z, ref.position.y);
        const glm::vec3 rot(ref.rotation.x, ref.rotation.z, ref.rotation.y);

        auto npcPtr = npcMgr->createNPCFromESM(ref.baseFormID, pos);
        if (!npcPtr) continue;

        npcPtr->rotation = rot;
        npcPtr->updateModelMatrix();

        if (aiScheduler) {
            auto pkgs = BuildPackagesFromESM(esmMgr, ref.baseFormID,
                                             interiorRefPositions, actorRefBases, *npcMgr);
            if (pkgs.empty()) {
                aiScheduler->registerNPC(npcPtr->npcId);
            } else {
                aiScheduler->registerNPC(npcPtr->npcId, pkgs);
            }
        }
        ++placed;
    }

    interiorActorsPlacedCells_.insert(cell->tesFormID);
    LOGI("Interior cell 0x%08X '%s': placed %zu ACHR/ACRE actors",
         cell->tesFormID, cell->cellName.c_str(), placed);
    return placed;
}

void Renderer::renderInteriorObjects() {
    if (!worldManager || !assetManager) return;
    // P15/P20: exterior geometry must not draw inside an interior cell, and this
    // path is the interior counterpart of renderTerrainMeshes/renderSkyDome.
    if (!worldManager->isPlayerIndoors()) return;

    ensureInteriorObjectsPlaced();
    ensureInteriorActorsPlaced();

    auto cell = worldManager->getCurrentCell();
    if (!cell) return;
    if (cell->staticObjects.empty() && cell->dynamicObjects.empty()) return;

    // Compile the interior shader once.
    if (!interiorShaderInit) {
        initInteriorShaderCache();
    }
    if (!interiorShader) return;

    // Same camera as the exterior placeholder pass so interiors and exteriors are
    // framed identically while the interior view is still under development.
    glm::mat4 viewMatrix = glm::mat4();
    glm::mat4 projMatrix = glm::mat4();
    const float aspect = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
    glm::vec3 cameraTarget(0.0f, 0.0f, 0.0f);
    if (playerController) {
        glm::vec3 target = playerController->getPlayerPosition();
        cameraTarget = target;
        viewMatrix = playerCameraView(target, playerController->getPlayerRotation());
        projMatrix = glm::perspective(glm::radians(60.0f), aspect, 10.0f, 20000.0f);
    } else if (camera) {
        viewMatrix = camera->getViewMatrix();
        projMatrix = camera->getProjectionMatrix(aspect);
    } else {
        return;
    }

    const glm::mat4 axisFix = interiorAxisFix();

    glUseProgram(interiorShader);
    const GLint locMVP = glGetUniformLocation(interiorShader, "uMVP");
    const GLint locModel = glGetUniformLocation(interiorShader, "uModel");
    const GLint locColor = glGetUniformLocation(interiorShader, "uColor");
    const GLint locLight = glGetUniformLocation(interiorShader, "uLightDir");
    // Light from above and slightly to the side, as an interior equivalent of the
    // placeholder pass's directional light.
    glUniform3f(locLight, 0.4f, 0.8f, 0.3f);
        // Interiors have no distance fog: the room is bounded and fog would wash out
        // the walls. The uniform stays wired so the shared shader compiles once.
        glUniform1f(glGetUniformLocation(interiorShader, "uFogEnabled"), 0.0f);

    size_t drawn = 0;
    size_t pending = 0;

    auto drawObjectList = [&](const std::vector<std::shared_ptr<WorldObject>>& objects) {
        for (const auto& obj : objects) {
            if (!obj || obj->modelPath.empty()) continue;

            // Lazily upload the NIF. AssetManager caches both hits and misses, so
            // a missing NIF is only searched for once per path.
            if (!obj->mesh) {
                obj->mesh = assetManager->loadNifMesh(obj->modelPath);
            }
            if (!obj->mesh || !obj->mesh->isReady()) {
                ++pending;
                continue;
            }

            // REFR positions are authored Z-up and cell relative; the engine is
            // Y-up, and interiorAxisFix() performs that conversion for the whole
            // placement, so the raw ESM coordinates go in here. The cell origin
            // is not necessarily inside the room - see
            // anchorPlayerToInteriorCell() for how the player gets there.
            glm::mat4 model = glm::translate(glm::mat4(), obj->position);

            // ESM applies rotations X, then Y, then Z. Post-multiplying builds
            // Rz * Ry * Rx, which rotates a vertex in exactly that order.
            if (obj->rotation.x != 0.0f) {
                model = glm::rotate(model, obj->rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
            }
            if (obj->rotation.y != 0.0f) {
                model = glm::rotate(model, obj->rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
            }
            if (obj->rotation.z != 0.0f) {
                model = glm::rotate(model, obj->rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
            }

            model = axisFix * model;

            const float s = obj->scale > 0.0f ? obj->scale : 1.0f;
            if (s != 1.0f) {
                for (int c = 0; c < 3; c++) {
                    for (int row = 0; row < 3; row++) {
                        model.data[c][row] *= s;
                    }
                }
            }

            const glm::mat4 mvp = projMatrix * viewMatrix * model;
            glUniformMatrix4fv(locMVP, 1, GL_FALSE, mvp.value_ptr());
            glUniformMatrix4fv(locModel, 1, GL_FALSE, model.value_ptr());
            glUniform4f(locColor, 0.62f, 0.60f, 0.55f, 1.0f);

            glBindVertexArray(obj->mesh->getVAO());
            glDrawElements(GL_TRIANGLES, obj->mesh->getIndexCount(), GL_UNSIGNED_INT, nullptr);
            glBindVertexArray(0);
            ++drawn;
        }
    };

    drawObjectList(cell->staticObjects);
    drawObjectList(cell->dynamicObjects);

    glUseProgram(0);

    // This runs every frame, so keep the diagnostic to a periodic summary.
    static int interiorLogCounter = 0;
    if ((interiorLogCounter++ % 300) == 0) {
        LOGI("renderInteriorObjects: cell '%s' drew %zu meshes (%zu still loading), camera (%.0f,%.0f,%.0f)",
             cell->cellName.c_str(), drawn, pending, cameraTarget.x, cameraTarget.y, cameraTarget.z);
    }
}

// ============================================================
// Phase 65: exterior static-object world (REFR -> MODL -> NIF)
// ============================================================
// Exterior REFR placements resolve to real MODL paths during world build
// (WorldObject.modelPath). This pass streams the NIF geometry for the player's
// neighbourhood and draws it with a weather-driven lit shader. The shader is
// shared with the interior pass: the player is outside, so the back faces are
// secondary, but the same normal-following model matrix is required for rotated
// placements. Interior geometry must not draw through the interior path, so this
// pass returns early indoors just like renderTerrainMeshes.
void Renderer::renderStaticObjects() {
    if (!worldManager || !assetManager) return;
    if (worldManager->isPlayerIndoors()) return;

    const auto& cells = worldManager->getActiveCells();
    if (cells.empty()) return;

    // Compile once, mirroring renderInteriorObjects.
    if (!staticShaderInit) {
        initStaticShaderCache();
    }
    if (!staticShader) return;

    glm::mat4 viewMatrix = glm::mat4();
    glm::mat4 projMatrix = glm::mat4();
    const float aspect = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
    if (playerController) {
        viewMatrix = playerCameraView(playerController->getPlayerPosition(),
                                      playerController->getPlayerRotation());
        projMatrix = glm::perspective(glm::radians(60.0f), aspect, 10.0f, 20000.0f);
    } else if (camera) {
        viewMatrix = camera->getViewMatrix();
        projMatrix = camera->getProjectionMatrix(aspect);
    } else {
        return;
    }
    const glm::mat4 viewProj = projMatrix * viewMatrix;

    // Weather-driven lighting, identical to the terrain pass so statics and the
    // ground share one sun/fog.
    float sunX = 0.5f, sunY = 1.0f, sunZ = 0.3f;
    float ambR = 0.3f, ambG = 0.3f, ambB = 0.3f;
    float fogR = 0.2f, fogG = 0.2f, fogB = 0.2f;
    float fogFar = 20000.0f;
    if (skyWeatherSystem) {
        skyWeatherSystem->getSunDirection(sunX, sunY, sunZ);
        skyWeatherSystem->getAmbientColor(ambR, ambG, ambB);
        skyWeatherSystem->getFogColor(fogR, fogG, fogB);
        fogFar = skyWeatherSystem->getFogDistance();
    }

    glm::vec3 playerPos(0.0f, 0.0f, 0.0f);
    if (playerController) playerPos = playerController->getPlayerPosition();

    size_t placed = 0;
    size_t meshes = 0;
    size_t drawn = 0;
    size_t cache = 0;
    size_t pending = 0;
    size_t missing = 0;

    glUseProgram(staticShader);
    const GLint locMVP = glGetUniformLocation(staticShader, "uMVP");
    const GLint locModel = glGetUniformLocation(staticShader, "uModel");
    const GLint locColor = glGetUniformLocation(staticShader, "uColor");
    const GLint locLight = glGetUniformLocation(staticShader, "uLightDir");
    glUniform3f(locLight, sunX, sunY, sunZ);
        // Exterior statics share the interior shader; enable distance fog so far
        // objects blend into the horizon like the terrain and water passes.
        glUniform1f(glGetUniformLocation(staticShader, "uFogEnabled"), 1.0f);
        glUniform3f(glGetUniformLocation(staticShader, "uFogColor"), fogR, fogG, fogB);
        glUniform2f(glGetUniformLocation(staticShader, "uFogRange"), fogFar * 0.35f, fogFar);
        const glm::vec3 staticCamEye = playerCameraEye(playerPos);
        glUniform3f(glGetUniformLocation(staticShader, "uCameraPos"),
                    staticCamEye.x, staticCamEye.y, staticCamEye.z);


    for (const auto& cell : cells) {
        if (!cell) continue;
        for (const auto& obj : cell->staticObjects) {
            if (!obj || obj->modelPath.empty()) continue;
            ++placed;

            const glm::vec3 delta = obj->position - playerPos;
            if (glm::length(delta) > NPC_MESH_STREAM_RADIUS) continue;

            if (!obj->mesh && !unresolvedStaticMeshes.count(obj->modelPath) &&
                !assetManager->isMeshKnownMissing(obj->modelPath)) {
                obj->mesh = assetManager->loadNifMesh(obj->modelPath);
                if (obj->mesh) {
                    ++meshes;
                } else {
                    unresolvedStaticMeshes.insert(obj->modelPath);
                    ++missing;
                }
            }
            if (!obj->mesh || !obj->mesh->isReady()) {
                ++pending;
                continue;
            }
            if (obj->mesh->getVAO() == 0) {
                ++pending;
                continue;
            }
            ++cache;

            // Exterior positions are already Y-up swapped absolute world
            // coordinates, so no axis fix is applied here (unlike interiors,
            // which fix the whole Z-up placement once).
            glm::mat4 model = glm::translate(glm::mat4(), obj->position);
            if (obj->rotation.x != 0.0f) {
                model = glm::rotate(model, obj->rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
            }
            if (obj->rotation.y != 0.0f) {
                model = glm::rotate(model, obj->rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
            }
            if (obj->rotation.z != 0.0f) {
                model = glm::rotate(model, obj->rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
            }
            const float s = obj->scale > 0.0f ? obj->scale : 1.0f;
            if (s != 1.0f) {
                for (int c = 0; c < 3; c++) {
                    for (int row = 0; row < 3; row++) {
                        model.data[c][row] *= s;
                    }
                }
            }

            const glm::mat4 mvp = viewProj * model;
            glUniformMatrix4fv(locMVP, 1, GL_FALSE, mvp.value_ptr());
            glUniformMatrix4fv(locModel, 1, GL_FALSE, model.value_ptr());
            const float color[4] = {ambR * 0.62f, ambG * 0.62f, ambB * 0.62f, 1.0f};
            glUniform4fv(locColor, 1, color);

            glBindVertexArray(obj->mesh->getVAO());
            glDrawElements(GL_TRIANGLES, obj->mesh->getIndexCount(), GL_UNSIGNED_INT, nullptr);
            glBindVertexArray(0);
            ++drawn;
        }
    }

    glUseProgram(0);

    static int staticLogCounter = 0;
    if ((staticLogCounter++ % 300) == 0) {
        LOGI("Static: placed=%zu, meshes=%zu, drawn=%zu, cache=%zu (pending=%zu, missing=%zu, radius=%.0f)",
             placed, meshes, drawn, cache, pending, missing, NPC_MESH_STREAM_RADIUS);
    }
}

void Renderer::renderNpcMeshes() {
    if (!worldManager) return;
    NpcManager* npcMgr = worldManager->getNpcManager();
    if (!npcMgr) return;

    if (!npcShaderInit) {
        initNpcShaderCache();
    }
    if (!npcShader) return;

    glm::mat4 viewMatrix = glm::mat4();
    glm::mat4 projMatrix = glm::mat4();
    const float aspect = static_cast<float>(screenWidth) /
                         static_cast<float>(screenHeight > 0 ? screenHeight : 1);
    glm::vec3 playerPos(0.0f, 0.0f, 0.0f);
    if (playerController) {
        playerPos = playerController->getPlayerPosition();
        viewMatrix = playerCameraView(playerPos, playerController->getPlayerRotation());
        projMatrix = glm::perspective(glm::radians(60.0f), aspect, 10.0f, 20000.0f);
    } else if (camera) {
        viewMatrix = camera->getViewMatrix();
        projMatrix = camera->getProjectionMatrix(aspect);
    } else {
        return;
    }
    const glm::mat4 viewProj = projMatrix * viewMatrix;

    float sunX = 0.5f, sunY = 1.0f, sunZ = 0.3f;
    if (skyWeatherSystem) skyWeatherSystem->getSunDirection(sunX, sunY, sunZ);

    if (!facegenDefaultTexture.isUploaded()) {
        if (facegen::uploadDefaultFaceTexture(facegenDefaultTexture)) {
            LOGI("facegen texture: default fallback id=%u 1x1 RGBA8 white",
                 facegenDefaultTexture.glTextureId);
        } else {
            LOGW("facegen texture: default fallback upload failed");
        }
    }

    glUseProgram(npcShader);
    const GLint locMVP = glGetUniformLocation(npcShader, "uMVP");
    const GLint locModel = glGetUniformLocation(npcShader, "uModel");
    const GLint locColor = glGetUniformLocation(npcShader, "uColor");
    const GLint locLight = glGetUniformLocation(npcShader, "uLightDir");
    glUniform3f(locLight, sunX, sunY, sunZ);
    glUniform1f(glGetUniformLocation(npcShader, "uFogEnabled"), 0.0f);
    const GLint locFaceTexture =
        glGetUniformLocation(npcShader, facegen::kFaceTextureUniform);
    const GLint locUseFaceTexture =
        glGetUniformLocation(npcShader, facegen::kUseFaceTextureUniform);
    glUniform1i(locFaceTexture, facegen::kFaceTextureUnit);
    const facegen::FaceGenGlApi& faceGenGl = facegen::defaultFaceGenGl();
    auto bindNpcFaceTexture =
        [&](const facegen::FaceGenTexture& egtTexture,
            bool* usedFallback) -> uint32_t {
        const uint32_t id = facegen::bindFaceTexture(
            egtTexture, facegenDefaultTexture, faceGenGl, usedFallback);
        glUniform1f(locUseFaceTexture, id != 0 ? 1.0f : 0.0f);
        return id;
    };

    size_t drawnActors = 0;
    size_t drawnParts = 0;
    size_t candidates = 0;
    size_t egtTexturedParts = 0;
    size_t fallbackTexturedParts = 0;
    for (const auto& npc : npcMgr->getAllNPCs()) {
        if (!npc) continue;
        const bool hasBody = !npc->bodyMeshes.empty();
        bool hasHead = false;
        for (const auto& part : npc->facegenHeadParts) {
            if (part.spec.active && part.mesh && part.mesh->isReady() &&
                part.mesh->getVAO() != 0) {
                hasHead = true;
                break;
            }
        }
        const bool legacyHead = npc->facegenHeadParts.empty() &&
                                npc->facegenHeadMesh &&
                                npc->facegenHeadMesh->isReady() &&
                                npc->facegenHeadMesh->getVAO() != 0;
        if (legacyHead) hasHead = true;
        if (!hasBody && !hasHead && npc->bodyMeshPaths.empty() &&
            npc->facegenHeadPath.empty() &&
            npc->facegenHeadParts.empty()) continue;
        ++candidates;
        if (!hasBody && !hasHead) continue;
        const glm::vec3 delta = npc->position - playerPos;
        if (glm::length(delta) > NPC_MESH_STREAM_RADIUS) continue;
        npc->updateModelMatrix();
        const glm::mat4 model = npc->modelMatrix;
        const glm::mat4 mvp = viewProj * model;
        glUniformMatrix4fv(locMVP, 1, GL_FALSE, mvp.value_ptr());
        glUniformMatrix4fv(locModel, 1, GL_FALSE, model.value_ptr());
        glUniform4f(locColor, 0.62f, 0.58f, 0.52f, 1.0f);
        // #288 LT-3b S6: body and legacy draws use the neutral default
        // fallback so the sampler always references a valid 2D texture.
        bindNpcFaceTexture(facegen::FaceGenTexture{}, nullptr);
        for (const auto& part : npc->bodyMeshes) {
            if (!part || !part->isReady() || part->getVAO() == 0) continue;
            glBindVertexArray(part->getVAO());
            glDrawElements(GL_TRIANGLES, part->getIndexCount(), GL_UNSIGNED_INT, nullptr);
            glBindVertexArray(0);
            ++drawnParts;
        }
        for (const auto& part : npc->facegenHeadParts) {
            if (!part.spec.active || !part.mesh || !part.mesh->isReady() ||
                part.mesh->getVAO() == 0) {
                continue;
            }
            bool usedFallback = false;
            bindNpcFaceTexture(part.egtTexture, &usedFallback);
            if (usedFallback) {
                ++fallbackTexturedParts;
            } else if (part.egtTexture.isUploaded()) {
                ++egtTexturedParts;
            }
            glBindVertexArray(part.mesh->getVAO());
            glDrawElements(GL_TRIANGLES, part.mesh->getIndexCount(),
                           GL_UNSIGNED_INT, nullptr);
            glBindVertexArray(0);
            ++drawnParts;
        }
        if (legacyHead) {
            bindNpcFaceTexture(facegen::FaceGenTexture{}, nullptr);
            glBindVertexArray(npc->facegenHeadMesh->getVAO());
            glDrawElements(GL_TRIANGLES, npc->facegenHeadMesh->getIndexCount(),
                           GL_UNSIGNED_INT, nullptr);
            glBindVertexArray(0);
            ++drawnParts;
        }
        ++drawnActors;
    }
    glUseProgram(0);
    glBindTexture(GL_TEXTURE_2D, 0);

    // Log on change instead of only every 300 frames so distance culling is
    // observable: a far cell reports candidates=N drawn=0 (#303).
    static size_t lastCandidates = static_cast<size_t>(-1);
    static size_t lastDrawnActors = static_cast<size_t>(-1);
    static size_t lastDrawnParts = static_cast<size_t>(-1);
    static size_t lastEgtTexturedParts = static_cast<size_t>(-1);
    static size_t lastFallbackTexturedParts = static_cast<size_t>(-1);
    if (candidates != lastCandidates || drawnActors != lastDrawnActors ||
        drawnParts != lastDrawnParts ||
        egtTexturedParts != lastEgtTexturedParts ||
        fallbackTexturedParts != lastFallbackTexturedParts) {
        LOGI("renderNpcMeshes: candidates=%zu drawn=%zu parts=%zu "
             "egt_tex_parts=%zu fallback_tex_parts=%zu",
             candidates, drawnActors, drawnParts, egtTexturedParts,
             fallbackTexturedParts);
        lastCandidates = candidates;
        lastDrawnActors = drawnActors;
        lastDrawnParts = drawnParts;
        lastEgtTexturedParts = egtTexturedParts;
        lastFallbackTexturedParts = fallbackTexturedParts;
    }
}

// Phase 65: draw pass for the object-LOD provider's replicated statics.
// Mirrors renderStaticObjects(), but the instances come from
// OriginalObjectLodProvider (.lod cells) and carry raw Z-up world-absolute
// transforms, so the interior axis fix is applied to the whole placement.
// v260 §4 [確定]: the shipping engine composes M = T(pos)·S(scale) only —
// the .lod rotation slot is load/save metadata that the draw pass never
// consumes, so yaw is intentionally ignored here for engine fidelity.
void Renderer::renderDistantObjectLod(const glm::mat4& viewProj) {
    auto& provider = OriginalObjectLodProvider::instance();
    const auto& cells = provider.activeCells();
    if (cells.empty() || !assetManager) {
        return;
    }

    if (!objLodShaderInit) {
        initObjLodShaderCache();
    }
    if (!objLodShader) {
        return;
    }

    // Lighting and fog come from the sky weather system, same as the other
    // exterior passes.
    float sunX = 0.5f, sunY = 1.0f, sunZ = 0.3f;
    float ambR = 0.3f, ambG = 0.3f, ambB = 0.3f;
    float fogR = 0.2f, fogG = 0.2f, fogB = 0.2f;
    float fogFar = 20000.0f;
    if (skyWeatherSystem) {
        skyWeatherSystem->getSunDirection(sunX, sunY, sunZ);
        skyWeatherSystem->getAmbientColor(ambR, ambG, ambB);
        skyWeatherSystem->getFogColor(fogR, fogG, fogB);
        fogFar = skyWeatherSystem->getFogDistance();
    }

    glm::vec3 playerPos(0.0f, 0.0f, 0.0f);
    if (playerController) {
        playerPos = playerController->getPlayerPosition();
    }

    size_t drawn = 0;
    size_t pending = 0;
    size_t missing = 0;

    glUseProgram(objLodShader);
    const GLint locMVP = glGetUniformLocation(objLodShader, "uMVP");
    const GLint locModel = glGetUniformLocation(objLodShader, "uModel");
    const GLint locColor = glGetUniformLocation(objLodShader, "uColor");
    const GLint locLight = glGetUniformLocation(objLodShader, "uLightDir");
    glUniform3f(locLight, sunX, sunY, sunZ);
    glUniform1f(glGetUniformLocation(objLodShader, "uFogEnabled"), 1.0f);
    glUniform3f(glGetUniformLocation(objLodShader, "uFogColor"), fogR, fogG, fogB);
    glUniform2f(glGetUniformLocation(objLodShader, "uFogRange"), fogFar * 0.35f, fogFar);
    const glm::vec3 objLodCamEye = playerCameraEye(playerPos);
    glUniform3f(glGetUniformLocation(objLodShader, "uCameraPos"),
                objLodCamEye.x, objLodCamEye.y, objLodCamEye.z);

    // The provider exposes model paths only, so resolve and cache the meshes
    // here. Paths that cannot be loaded are memoised to avoid hammering the
    // BSA lookup every frame.

    for (const auto& cellEntry : cells) {
        for (const auto& inst : cellEntry.second) {
            if (inst.modelPath.empty()) {
                continue;
            }
            auto it = meshCache.find(inst.modelPath);
            if (it == meshCache.end() &&
                unresolvedObjLodMeshes.count(inst.modelPath) == 0 &&
                !assetManager->isMeshKnownMissing(inst.modelPath)) {
                std::shared_ptr<Mesh> mesh = assetManager->loadNifMesh(inst.modelPath);
                if (mesh) {
                    it = meshCache.emplace(inst.modelPath, mesh).first;
                } else {
                    unresolvedObjLodMeshes.insert(inst.modelPath);
                    ++missing;
                    continue;
                }
            }
            if (it == meshCache.end()) {
                ++pending;
                continue;
            }
            const std::shared_ptr<Mesh>& mesh = it->second;
            if (!mesh || !mesh->isReady() || mesh->getVAO() == 0) {
                ++pending;
                continue;
            }

            // .lod records carry raw Z-up world-absolute placement (unlike
            // REFR statics, which are pre-converted), so fix the axis on the
            // whole transform. The engine applies position and uniform scale
            // only (v260 §4 確定): the rot slot is never consumed at draw
            // time, so inst.yaw is deliberately not applied here.
            glm::mat4 model = glm::translate(glm::mat4(), inst.position);
            model = interiorAxisFix() * model;
            const float s = inst.scale > 0.0f ? inst.scale : 1.0f;
            if (s != 1.0f) {
                // Uniform scale commutes with the axis fix, so scaling the
                // 3x3 block after composition is safe.
                for (int c = 0; c < 3; c++) {
                    for (int row = 0; row < 3; row++) {
                        model.data[c][row] *= s;
                    }
                }
            }

            const glm::mat4 mvp = viewProj * model;
            glUniformMatrix4fv(locMVP, 1, GL_FALSE, mvp.value_ptr());
            glUniformMatrix4fv(locModel, 1, GL_FALSE, model.value_ptr());
            const float color[4] = {ambR * 0.62f, ambG * 0.62f, ambB * 0.62f, 1.0f};
            glUniform4fv(locColor, 1, color);
            glBindVertexArray(mesh->getVAO());
            glDrawElements(GL_TRIANGLES, mesh->getIndexCount(), GL_UNSIGNED_INT, nullptr);
            glBindVertexArray(0);
            ++drawn;
        }
    }

    glUseProgram(0);

    static int objLodLogCounter = 0;
    if ((objLodLogCounter++ % 300) == 0) {
        LOGI("ObjLod: drawn=%zu, pending=%zu, missing=%zu, cells=%zu",
             drawn, pending, missing, cells.size());
    }
}

void Renderer::renderTerrainMeshes() {
    if (!worldManager) return;
    // P15: exterior LAND terrain must not draw inside an interior cell.
    if (worldManager->isPlayerIndoors()) return;

    const auto& cells = worldManager->getActiveCells();
    if (cells.empty()) return;

    // Compile the terrain shader once. Unlike the placeholder shader it samples the
    // cell's LAND BTXT quadrant textures instead of drawing a flat colour.
    if (!terrainShaderInit) {
        initTerrainShaderCache();
    }
    if (!terrainShader) return;

    const oblivion::ESMManager* esmMgrPtr = assetManager ? &assetManager->getEsmManager() : nullptr;

    // LTEX formID -> GL texture id (0 when the record or its .dds could not be
    // resolved). Resolved lazily so a cell pays for its quadrant textures once.
    // The map is LRU-bounded: the earlier fixed "first 48 loads win" gate left
    // every cell visited afterwards permanently untextured. Eviction only drops
    // the map entry because the GL texture is owned by AssetManager's texture
    // cache, so deleting it here would leave AssetManager handing out a stale
    // texture name on the next loadDDSTexture() of the same path.
    ++landscapeTextureFrame;

    auto acquireLandscapeTexture = [&](uint32_t ltexFormID) -> GLuint {
        auto cached = landscapeTextureCache.find(ltexFormID);
        if (cached != landscapeTextureCache.end()) {
            landscapeTextureUse[ltexFormID] = landscapeTextureFrame;
            return cached->second;
        }
        // A record that failed once is retried only after it is evicted from the
        // failure set, so the warning below is logged once instead of every frame.
        if (!esmMgrPtr || landscapeTextureFailures.count(ltexFormID)) return 0;
        // #313: draws never skip or fall back to untextured because of the
        // deferred warmup; a missing cache entry is materialized here inline.
        return loadLandscapeTextureIntoCache(assetManager.get(), esmMgrPtr, ltexFormID);
    };

    const size_t expectedHeights = static_cast<size_t>(TERRAIN_MESH_GRID * TERRAIN_MESH_GRID);
    std::vector<std::shared_ptr<Cell>> renderable;
    renderable.reserve(cells.size());

    size_t skippedNonExterior = 0;
    size_t skippedNoHeights = 0;

    // The player's own cell needs dense heights for ground collision even when it
    // is not part of the drawn set.
    if (auto playerCell = worldManager->getCellAt(worldManager->getPlayerPosition())) {
        if (playerCell->cellType == CellType::EXTERIOR && playerCell->hasTerrain &&
            (playerCell->hasDenseTerrain() ||
             (esmMgrPtr && expandCellTerrain(*playerCell, *esmMgrPtr)))) {
            touchDenseTerrain(playerCell);
        }
    }

    for (const auto& cell : cells) {
        if (!cell) continue;
        if (cell->cellType != CellType::EXTERIOR) {
            skippedNonExterior++;
            continue;
        }
        if (!cell->hasDenseTerrain() && (!esmMgrPtr || !expandCellTerrain(*cell, *esmMgrPtr))) {
            skippedNoHeights++;
            continue;
        }
        touchDenseTerrain(cell);
        renderable.push_back(cell);

        if (terrainMeshes.find(cell->cellId) != terrainMeshes.end()) continue;

        const float step = TERRAIN_MESH_CELL_SIZE / static_cast<float>(TERRAIN_MESH_GRID - 1);
        const float baseX = static_cast<float>(cell->cellX) * TERRAIN_MESH_CELL_SIZE;
        const float baseZ = static_cast<float>(cell->cellY) * TERRAIN_MESH_CELL_SIZE;

        std::vector<float> vertices;
        vertices.reserve(expectedHeights * TERRAIN_VERTEX_FLOATS);
        float minHeight = cell->heightData[0];
        float maxHeight = cell->heightData[0];

        // BTXT quadrant centres in cell-local UV space, indexed 0=SW, 1=SE, 2=NW, 3=NE.
        // Per-vertex weights fade each quadrant out over its own quarter so the four
        // base textures cross-fade instead of meeting at a hard seam.
        static const float quadrantCenters[4][2] = {
            {0.25f, 0.25f}, {0.75f, 0.25f}, {0.25f, 0.75f}, {0.75f, 0.75f}
        };

        for (int y = 0; y < TERRAIN_MESH_GRID; ++y) {
            for (int x = 0; x < TERRAIN_MESH_GRID; ++x) {
                const size_t idx = static_cast<size_t>(y * TERRAIN_MESH_GRID + x);
                const float height = cell->heightData[idx];
                if (height < minHeight) minHeight = height;
                if (height > maxHeight) maxHeight = height;

                const float worldX = baseX + static_cast<float>(x) * step;
                const float worldZ = baseZ + static_cast<float>(y) * step;

                const float localU = static_cast<float>(x) / static_cast<float>(TERRAIN_MESH_GRID - 1);
                const float localV = static_cast<float>(y) / static_cast<float>(TERRAIN_MESH_GRID - 1);

                float weights[4];
                float weightSum = 0.0f;
                for (int quadrant = 0; quadrant < 4; ++quadrant) {
                    const float du = localU - quadrantCenters[quadrant][0];
                    const float dv = localV - quadrantCenters[quadrant][1];
                    const float distanceSq = du * du + dv * dv;
                    weights[quadrant] = std::max(0.0f, 1.0f - distanceSq / (0.75f * 0.75f));
                    weightSum += weights[quadrant];
                }
                if (weightSum <= 0.0001f) {
                    weights[0] = weights[1] = weights[2] = weights[3] = 0.25f;
                } else {
                    for (int quadrant = 0; quadrant < 4; ++quadrant) weights[quadrant] /= weightSum;
                }

                vertices.push_back(worldX);
                vertices.push_back(height);
                vertices.push_back(worldZ);
                vertices.push_back(0.0f);
                vertices.push_back(1.0f);
                vertices.push_back(0.0f);
                vertices.push_back(worldX / TERRAIN_TEXTURE_SCALE);
                vertices.push_back(worldZ / TERRAIN_TEXTURE_SCALE);
                vertices.push_back(weights[0]);
                                vertices.push_back(weights[1]);
                                vertices.push_back(weights[2]);
                                vertices.push_back(weights[3]);

                                // ATXT/VTXT additive weights. Slot i always belongs to
                                // cell->additiveLayers[i] so the draw pass can bind the matching
                                // LTEX to uTex(4+i); a zero weight simply paints nothing. Zero
                                // when the cell carries no painted layers.
                                float addWeights[TERRAIN_MAX_ADD_LAYERS] = {};
                                for (int slot = 0; slot < TERRAIN_MAX_ADD_LAYERS &&
                                                     slot < static_cast<int>(cell->additiveLayers.size());
                                     ++slot) {
                                    addWeights[slot] = cell->additiveLayers[slot].opacityGrid[idx];
                                }
                                vertices.push_back(addWeights[0]);
                                vertices.push_back(addWeights[1]);
                                vertices.push_back(addWeights[2]);
                                vertices.push_back(addWeights[3]);
                            }
                        }

        // Smooth normals from central differences on the heightmap.
        for (int y = 0; y < TERRAIN_MESH_GRID; ++y) {
            for (int x = 0; x < TERRAIN_MESH_GRID; ++x) {
                const size_t idx = static_cast<size_t>(y * TERRAIN_MESH_GRID + x);
                const int xm = (x > 0) ? x - 1 : x;
                const int xp = (x < TERRAIN_MESH_GRID - 1) ? x + 1 : x;
                const int ym = (y > 0) ? y - 1 : y;
                const int yp = (y < TERRAIN_MESH_GRID - 1) ? y + 1 : y;

                const float hL = cell->heightData[static_cast<size_t>(y * TERRAIN_MESH_GRID + xm)];
                const float hR = cell->heightData[static_cast<size_t>(y * TERRAIN_MESH_GRID + xp)];
                const float hD = cell->heightData[static_cast<size_t>(ym * TERRAIN_MESH_GRID + x)];
                const float hU = cell->heightData[static_cast<size_t>(yp * TERRAIN_MESH_GRID + x)];

                glm::vec3 normal((hL - hR) / (2.0f * step), 1.0f, (hD - hU) / (2.0f * step));
                const float len = glm::length(normal);
                if (len > 0.0001f) normal /= len;

                vertices[idx * TERRAIN_VERTEX_FLOATS + 3] = normal.x;
                vertices[idx * TERRAIN_VERTEX_FLOATS + 4] = normal.y;
                vertices[idx * TERRAIN_VERTEX_FLOATS + 5] = normal.z;
            }
        }

        std::vector<uint16_t> indices;
        indices.reserve(static_cast<size_t>((TERRAIN_MESH_GRID - 1) * (TERRAIN_MESH_GRID - 1) * 6));
        for (int y = 0; y < TERRAIN_MESH_GRID - 1; ++y) {
            for (int x = 0; x < TERRAIN_MESH_GRID - 1; ++x) {
                const uint16_t i0 = static_cast<uint16_t>(y * TERRAIN_MESH_GRID + x);
                const uint16_t i1 = static_cast<uint16_t>(i0 + 1);
                const uint16_t i2 = static_cast<uint16_t>((y + 1) * TERRAIN_MESH_GRID + x);
                const uint16_t i3 = static_cast<uint16_t>(i2 + 1);
                // Counter-clockwise when seen from above, so the face normal is +Y.
                indices.push_back(i0);
                indices.push_back(i2);
                indices.push_back(i1);
                indices.push_back(i1);
                indices.push_back(i2);
                indices.push_back(i3);
            }
        }

        TerrainGpuMesh mesh;
        glGenVertexArrays(1, &mesh.vao);
        glGenBuffers(1, &mesh.vbo);
        glGenBuffers(1, &mesh.ibo);
        glBindVertexArray(mesh.vao);
        glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
                     vertices.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(uint16_t),
                     indices.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, TERRAIN_VERTEX_FLOATS * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, TERRAIN_VERTEX_FLOATS * sizeof(float),
                             (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, TERRAIN_VERTEX_FLOATS * sizeof(float),
                             (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, TERRAIN_VERTEX_FLOATS * sizeof(float),
                             (void*)(8 * sizeof(float)));
        glEnableVertexAttribArray(3);
                glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, TERRAIN_VERTEX_FLOATS * sizeof(float),
                                             (void*)(12 * sizeof(float)));
                        glEnableVertexAttribArray(4);
        glBindVertexArray(0);
        mesh.indexCount = static_cast<GLuint>(indices.size());

        terrainMeshes.emplace(cell->cellId, mesh);
        LOGI("Terrain mesh built for cell %u grid=(%d,%d) heights %.1f..%.1f",
             cell->cellId, cell->cellX, cell->cellY, minHeight, maxHeight);
    }

    // Drop dense terrain for cells that have left the drawn set. The player's cell
    // and every drawn cell were just touched to the back of the list, so evicting
    // from the front can only hit something off screen.
    while (g_denseTerrainLru.size() > DENSE_TERRAIN_BUDGET) {
        const std::shared_ptr<Cell> victim = g_denseTerrainLru.front();
        if (!victim) {
            g_denseTerrainLru.erase(g_denseTerrainLru.begin());
            continue;
        }
        bool stillDrawn = false;
        for (const auto& drawn : cells) {
            if (drawn == victim) {
                stillDrawn = true;
                break;
            }
        }
        if (stillDrawn) break;
        g_denseTerrainLru.erase(g_denseTerrainLru.begin());
        victim->releaseTerrainExpansion();
        // The cell left the active set, so its GPU mesh would otherwise linger for
        // the rest of the session. It is rebuilt from the LAND record on re-entry.
        auto meshIt = terrainMeshes.find(victim->cellId);
        if (meshIt != terrainMeshes.end()) {
            if (meshIt->second.vao) glDeleteVertexArrays(1, &meshIt->second.vao);
            if (meshIt->second.vbo) glDeleteBuffers(1, &meshIt->second.vbo);
            if (meshIt->second.ibo) glDeleteBuffers(1, &meshIt->second.ibo);
            terrainMeshes.erase(meshIt);
        }
    }

    if (renderable.empty()) {
        static int terrainSkipLogFrame = 0;
        if (++terrainSkipLogFrame % 300 == 1) {
            LOGI("Terrain: no renderable cells (active=%zu, nonExterior=%zu, noHeights=%zu)",
                 cells.size(), skippedNonExterior, skippedNoHeights);
        }
        return;
    }

    glm::mat4 viewMatrix;
    glm::mat4 projMatrix;
    const float aspect = static_cast<float>(screenWidth) / static_cast<float>(screenHeight);
    if (playerController) {
        // Same framing as the placeholder pass so terrain and entities agree.
        viewMatrix = playerCameraView(playerController->getPlayerPosition(),
                                      playerController->getPlayerRotation());
        projMatrix = glm::perspective(glm::radians(60.0f), aspect, 10.0f, 20000.0f);
    } else if (camera) {
        viewMatrix = camera->getViewMatrix();
        projMatrix = camera->getProjectionMatrix(aspect);
    } else {
        return;
    }

    const glm::mat4 viewProj = projMatrix * viewMatrix;

    glUseProgram(terrainShader);
    // Phase 66: drive terrain lighting and fog from the current weather so the
    // ground matches the sky dome instead of a fixed studio light.
    float sunX = 0.5f, sunY = 1.0f, sunZ = 0.3f;
    float ambR = 0.3f, ambG = 0.3f, ambB = 0.3f;
    float fogR = 0.2f, fogG = 0.2f, fogB = 0.2f;
    float fogFar = 20000.0f;
    if (skyWeatherSystem) {
        skyWeatherSystem->getSunDirection(sunX, sunY, sunZ);
        skyWeatherSystem->getAmbientColor(ambR, ambG, ambB);
        skyWeatherSystem->getFogColor(fogR, fogG, fogB);
        fogFar = skyWeatherSystem->getFogDistance();
    }
    glUniform3f(glGetUniformLocation(terrainShader, "uLightDir"), sunX, sunY, sunZ);
    glUniform3f(glGetUniformLocation(terrainShader, "uAmbientColor"), ambR, ambG, ambB);
    glUniform3f(glGetUniformLocation(terrainShader, "uFogColor"), fogR, fogG, fogB);
    glUniform2f(glGetUniformLocation(terrainShader, "uFogRange"), fogFar * 0.35f, fogFar);
    const glm::vec3 terrainEye = playerController
        ? playerCameraEye(playerController->getPlayerPosition())
        : glm::vec3(0.0f, 0.0f, 0.0f);
    glUniform3f(glGetUniformLocation(terrainShader, "uCameraPos"), terrainEye.x, terrainEye.y, terrainEye.z);
    glUniformMatrix4fv(glGetUniformLocation(terrainShader, "uMVP"),
                       1, GL_FALSE, viewProj.value_ptr());
    const float terrainColor[4] = {0.32f, 0.42f, 0.22f, 1.0f};
    glUniform4fv(glGetUniformLocation(terrainShader, "uColor"), 1, terrainColor);

    const GLint texUniforms[4] = {
        glGetUniformLocation(terrainShader, "uTex0"),
        glGetUniformLocation(terrainShader, "uTex1"),
        glGetUniformLocation(terrainShader, "uTex2"),
        glGetUniformLocation(terrainShader, "uTex3")
    };
    for (int slot = 0; slot < 4; ++slot) glUniform1i(texUniforms[slot], slot);
        const GLint addTexUniforms[4] = {
                glGetUniformLocation(terrainShader, "uTex4"),
                glGetUniformLocation(terrainShader, "uTex5"),
                glGetUniformLocation(terrainShader, "uTex6"),
                glGetUniformLocation(terrainShader, "uTex7")
            };
            for (int slot = 0; slot < 4; ++slot) glUniform1i(addTexUniforms[slot], slot + 4);
            const GLint hasTexUniform = glGetUniformLocation(terrainShader, "uHasTex");
            const GLint hasAddTexUniform = glGetUniformLocation(terrainShader, "uHasAddTex");

    size_t drawn = 0;
    size_t texturedCells = 0;
    size_t boundTextures = 0;
    size_t overlayCells = 0;
    size_t boundOverlayTextures = 0;
    for (const auto& cell : renderable) {
        auto it = terrainMeshes.find(cell->cellId);
        if (it == terrainMeshes.end() || it->second.vao == 0) continue;

        float hasTex[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        int cellTextures = 0;
        for (int quadrant = 0; quadrant < 4; ++quadrant) {
            const uint32_t ltexFormID = cell->landscapeTextures[quadrant];
            if (ltexFormID == 0) continue;

            const GLuint textureId = acquireLandscapeTexture(ltexFormID);
            if (textureId == 0) continue;

            glActiveTexture(GL_TEXTURE0 + quadrant);
            glBindTexture(GL_TEXTURE_2D, textureId);
            hasTex[quadrant] = 1.0f;
            cellTextures++;
        }
        glUniform4fv(hasTexUniform, 1, hasTex);

                // Bind the cell's ATXT/VTXT overlay textures to slots 4..7. Slot i
                // matches vertex attribute 4 component i (additiveLayers[i]).
                float hasAddTex[4] = {0.0f, 0.0f, 0.0f, 0.0f};
                for (int addSlot = 0;
                     addSlot < TERRAIN_MAX_ADD_LAYERS &&
                     addSlot < static_cast<int>(cell->additiveLayers.size());
                     ++addSlot) {
                    const uint32_t ltexFormID = cell->additiveLayers[addSlot].textureFormID;
                    if (ltexFormID == 0) continue;

                    const GLuint textureId = acquireLandscapeTexture(ltexFormID);
                    if (textureId == 0) continue;

                    glActiveTexture(GL_TEXTURE4 + addSlot);
                    glBindTexture(GL_TEXTURE_2D, textureId);
                    hasAddTex[addSlot] = 1.0f;
                }
                glUniform4fv(hasAddTexUniform, 1, hasAddTex);

                for (int addSlot = 0; addSlot < 4; ++addSlot) {
                    if (hasAddTex[addSlot] > 0.0f) {
                        ++boundOverlayTextures;
                    }
                }

                if (cellTextures > 0) {
                    texturedCells++;
                    boundTextures += static_cast<size_t>(cellTextures);
                }
                if (cell->additiveLayers.size() > 0) {
                    overlayCells++;
                }

        glBindVertexArray(it->second.vao);
        glDrawElements(GL_TRIANGLES, it->second.indexCount, GL_UNSIGNED_SHORT, nullptr);
        drawn++;
    }
    glBindVertexArray(0);
    for (int slot = 0; slot < 4; ++slot) {
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, 0);
    }
    glActiveTexture(GL_TEXTURE0);
    glUseProgram(0);

    static int terrainLogFrame = 0;
    if (++terrainLogFrame % 120 == 1) {
        LOGI("Terrain textured: %zu of %zu drawn cells, %zu texture bindings, %zu LTEX loaded",
             texturedCells, drawn, boundTextures, landscapeTexturesLoaded);
        LOGI("Terrain overlay: %zu cells with ATXT/VTXT layers, %zu overlay texture bindings",
             overlayCells, boundOverlayTextures);
        LOGI("Terrain rendered: %zu exterior cells with heightmap, %zu drawn, cache=%zu",
             renderable.size(), drawn, terrainMeshes.size());
    }
}

void Renderer::renderPlaceholderEntities() {
    if (!worldManager) return;

    NpcManager* npcMgr = worldManager->getNpcManager();
    if (!npcMgr) return;

    auto allNpcs = npcMgr->getAllNPCs();

    // Collect NPCs with no mesh loaded
    struct PlaceholderInfo {
        glm::vec3 position;
        float radius;
        glm::vec4 color;
        uint32_t npcId;
        std::string name;
    };
    std::vector<PlaceholderInfo> placeholders;

    glm::vec3 playerPos(0.0f, 0.0f, 0.0f);
    if (playerController) {
        playerPos = playerController->getPlayerPosition();
    }

    for (const auto& npc : allNpcs) {
        if (!npc) continue;
        if (npc->mesh) continue;  // has real mesh, skip
        if (!npc->bodyMeshPaths.empty() || !npc->bodyMeshes.empty()) continue;
        if (npc->meshAssetPath.empty()) continue;  // no path assigned, skip
        const glm::vec3 npcDelta = npc->position - playerPos;
        if (glm::length(npcDelta) > NPC_MESH_STREAM_RADIUS) continue;

        float radius = 40.0f;
        glm::vec4 color(0.3f, 0.8f, 0.3f, 1.0f);  // Green for NPCs

        // Player (ID 1) gets a distinct color
        if (npc->npcId == 1) {
            color = glm::vec4(0.2f, 0.5f, 1.0f, 1.0f);  // Blue for player
            radius = 45.0f;
        } else if (npc->npcId == 1000) {
            // Imp
            color = glm::vec4(1.0f, 0.4f, 0.1f, 1.0f);  // Orange for imp
            radius = 30.0f;
        }

        placeholders.push_back({npc->position, radius, color, npc->npcId, npc->name});
    }

    if (placeholders.empty()) return;

    // Compile placeholder shader once
    if (!phShaderInit) {
        initPhShaderCache();
    }

    if (!phShader) return;

    // Diagnostic logging is throttled: this function runs every frame.
    static int phLogCounter = 0;
    const bool phVerbose = (phLogCounter++ % 300) == 0;

            // Log player and camera state for diagnostics
            if (phVerbose && playerController) {
                auto& pp = playerController->getPlayerPosition();
                const glm::vec3 phCamEye = playerCameraEye(pp);
                LOGI("renderPlaceholderEntities: playerPos=(%.1f, %.1f, %.1f), phCamEye=(%.1f, %.1f, %.1f), phCamTarget=(%.1f, %.1f, %.1f)",
                     pp.x, pp.y, pp.z,
                     phCamEye.x, phCamEye.y, phCamEye.z,
                     pp.x, pp.y, pp.z);
            }

    // Create VBO/IBO for icosphere once
    if (!phVAO) {
        // Build expanded vertex data: position + normal (same for sphere)
        std::vector<float> verts;
        for (int i = 0; i < 12; i++) {
            float x = ICOSAHEDRON_VERTS[i * 3];
            float y = ICOSAHEDRON_VERTS[i * 3 + 1];
            float z = ICOSAHEDRON_VERTS[i * 3 + 2];
            // Position
            verts.push_back(x); verts.push_back(y); verts.push_back(z);
            // Normal (same as position for unit sphere)
            verts.push_back(x); verts.push_back(y); verts.push_back(z);
        }

        glGenVertexArrays(1, &phVAO);
        glGenBuffers(1, &phVBO);
        glGenBuffers(1, &phIBO);

        glBindVertexArray(phVAO);

        glBindBuffer(GL_ARRAY_BUFFER, phVBO);
        glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, phIBO);
        phIndexCount = sizeof(ICOSAHEDRON_INDICES) / sizeof(unsigned short);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, phIndexCount * sizeof(unsigned short),
                     ICOSAHEDRON_INDICES, GL_STATIC_DRAW);

        // Position attribute
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // Normal attribute
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                             (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);
        LOGI("Placeholder entity VAO created");
    }

    // Get camera matrices from camera controller
        glm::mat4 viewMatrix = glm::mat4();
        glm::mat4 projMatrix = glm::mat4();

        if (playerController) {
            // Use the player as the look-at target so the placeholders are framed
            // around the player regardless of the underlying camera state.
            viewMatrix = playerCameraView(playerController->getPlayerPosition(),
                                          playerController->getPlayerRotation());
            projMatrix = glm::perspective(glm::radians(60.0f),
                static_cast<float>(screenWidth) / static_cast<float>(screenHeight),
                10.0f, 20000.0f);
        } else if (camera) {
            viewMatrix = camera->getViewMatrix();
            projMatrix = camera->getProjectionMatrix(
                static_cast<float>(screenWidth) / static_cast<float>(screenHeight));
        } else {
            // Last-resort top-down view so the placeholders remain visible.
            glm::vec3 target(0.0f, 0.0f, 0.0f);
            glm::vec3 eye(0.0f, PH_CAMERA_HEIGHT, PH_CAMERA_DIST);
            viewMatrix = glm::lookAt(eye, target, glm::vec3(0.0f, 1.0f, 0.0f));
            projMatrix = glm::perspective(glm::radians(60.0f),
                static_cast<float>(screenWidth) / static_cast<float>(screenHeight),
                10.0f, 20000.0f);
        }

    // Render all placeholders
    glUseProgram(phShader);
    GLCHECK_MSG("phShader-use");
    glUniform3f(glGetUniformLocation(phShader, "uLightDir"), 0.5f, 1.0f, 0.3f);

    glBindVertexArray(phVAO);

        GLenum err = glGetError();
        if (err != GL_NO_ERROR) {
            LOGE("renderPlaceholderEntities pre-draw GL error: 0x%x", err);
        }
        if (phVerbose) {
            LOGI("renderPlaceholderEntities: drawing %zu placeholders, shader=%u vao=%u idx=%u",
                 placeholders.size(), phShader, phVAO, phIndexCount);
        }

    for (const auto& ph : placeholders) {
            // Build model matrix manually: translate + scale (uniform)
            glm::mat4 model = glm::translate(glm::mat4(), ph.position);
            // Apply uniform scale by scaling basis vectors (rows 0-2, cols 0-2)
            for (int c = 0; c < 3; c++) {
                for (int row = 0; row < 3; row++) {
                    model.data[c][row] *= ph.radius;
                }
            }
            glm::mat4 mvp = projMatrix * viewMatrix * model;

            glUniformMatrix4fv(glGetUniformLocation(phShader, "uMVP"),
                              1, GL_FALSE, mvp.value_ptr());
            const float colorArr[4] = {ph.color.x, ph.color.y, ph.color.z, ph.color.w};
            glUniform4fv(glGetUniformLocation(phShader, "uColor"),
                        1, colorArr);

            glDrawElements(GL_TRIANGLES, phIndexCount, GL_UNSIGNED_SHORT, nullptr);
            GLCHECK_MSG("ph-draw");
        }

        glBindVertexArray(0);
        glUseProgram(0);
    }

// #234 item 3: the chargen button row (UIButton) that received the last
// TOUCH_DOWN, so the matching TOUCH_UP reaches the same widget. UIButton draws
// its press marker from isPressed(), which this down/up pair drives (the chargen
// branch previously never called onTouchDown/onTouchUp). Reset on every DOWN so
// no press survives into a new gesture. The widget is owned by raceSexPanel and
// outlives the gesture; there is a single Renderer.
static UIButton* chargenPressedButton = nullptr;
// #225: the id pressed on DOWN, so the page change can fire on UP (the
// original's clicked edge) only when the release stays inside the button.
static int chargenPressedId = -1;
// #229: the toggle row (index cycler or Gender) pressed on DOWN. DOWN only
// latches the marker; the value change runs on UP when the release stays on
// this same row. Separate from chargenPressedId (button / name paths).
static int chargenPressedToggleId = -1;

// #229: toggle rows whose value change fires on the UP edge. 204/211/214/215
// are the index cyclers; 210 Gender flips a bool through handleClick.
static bool isChargenToggleRowId(int id) {
    return id == RaceSexPanel::EYES_TOGGLE_ID ||
           id == RaceSexPanel::RACE_TOGGLE_ID ||
           id == RaceSexPanel::STYLE_TOGGLE_ID ||
           id == RaceSexPanel::HAIR_COLOR_TOGGLE_ID ||
           id == RaceSexPanel::GENDER_TOGGLE_ID;
}

// t#235: while the title screen is up the chargen panel can still be drawn on
// top of it (see the render gate above). A gesture belongs to exactly one of the
// two surfaces: the panel when DOWN lands in its device rect, the title menu
// otherwise. The owner is latched on DOWN and held for MOVE/UP/CANCEL so a drag
// that leaves the surface it started on never jumps to the other mid-gesture.
enum class TitleChargenOwner { None, Title, ChargenPanel };
static TitleChargenOwner titleChargenOwner = TitleChargenOwner::None;

void Renderer::onScrollWheel(float delta) {
    if (!initialized) return;  // #313 deferred startup; partial UI not interactive
    // Wheel events only reach the book reader (scroll books, #261.008). Other
    // panels have no wheel handling yet.
    if (bookReaderUI && bookReaderUI->isVisible()) {
        bookReaderUI->onScrollWheel(delta);
    }
}

void Renderer::onTouchEvent(int pointerId, float x, float y, int action) {
    LOGI("=== Touch event detected === ID: %d, Action: %d, Coords: (%.1f, %.1f)", pointerId, action, x, y);
    // #313 deferred startup creates the UI panels over several capped frames;
    // ignore input until every system exists so callbacks never hit nulls.
    if (!initialized) return;

    // Convert physical touch coordinates to GL viewport coordinates.
    // Physical screen (e.g., 1080x1920) differs from GL viewport (e.g., 1920x1017).
    if (viewWidth > 0.0f && viewHeight > 0.0f) {
        float viewW = static_cast<float>(screenWidth);
        float viewH = static_cast<float>(screenHeight);
        float scaleX = viewW / viewWidth;
        float scaleY = viewH / viewHeight;
        // Uniform scale with letterboxing
        float scale = std::min(scaleX, scaleY);
        x = x * scale;
        y = y * scale;
        LOGI("Touch converted: (%.1f, %.1f) -> (%.1f, %.1f) scale=%.3f view=(%.0f,%.0f) gl=(%u,%u)",
             x/scale, y/scale, x, y, scale, viewWidth, viewHeight, screenWidth, screenHeight);
    }

    // DebugSystem gesture detection (3-finger tap -> menu, 2-finger double-tap -> HUD)
    int pointerCount = static_cast<int>(touchStates.size()) + 1;
    DebugSystem::getInstance().onTouch(action, pointerCount, x, y,
                                       static_cast<int64_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
                                           std::chrono::steady_clock::now().time_since_epoch()).count()));

    float dx = 0.0f;
    float dy = 0.0f;

    if (action == 0 || action == 5) { // DOWN
        touchStates[pointerId] = {x, y, true};
    } else if (action == 2) { // MOVE
        auto it = touchStates.find(pointerId);
        if (it != touchStates.end() && it->second.active) {
            dx = x - it->second.lastX;
            dy = y - it->second.lastY;
            it->second.lastX = x;
            it->second.lastY = y;
        }
    } else if (action == 1 || action == 6 || action == 3) { // UP or CANCEL
        // Erase entry to prevent unbounded map growth (memory leak fix)
        touchStates.erase(pointerId);
    }

    // MessageMenu (0x3e9) is modal and drawn above every other overlay, so it has to
    // consume touch before the DebugMenu / GameConsole that are drawn underneath.
    if (uiMessageBox && uiMessageBox->isVisible()) {
        if (action == 0 || action == 5) { // DOWN
            uiMessageBox->onTouchEvent(x, y);
            pumpMessageBox();
        }
        return;
    }

    // DebugMenu handles touch when visible (highest priority - must be before UISystem)
    if (debugMenu && debugMenu->isVisible()) {
        if (action == 0 || action == 5) { // DOWN
            debugMenu->onTouchDown(x, y);
        } else if (action == 1 || action == 6) { // UP
            debugMenu->onTouchUp(x, y);
        } else if (action == 2) { // MOVE
            debugMenu->onTouchMove(x, y);
        } else if (action == 3) { // CANCEL
            debugMenu->onTouchCancel();
        }
        return;
    }

    // GameConsole handles touch when visible
    if (gameConsole && gameConsole->isVisible()) {
        gameConsole->onTouchEvent(x, y, action);
        return;
    }

    // The book reader is a modal overlay. It was rendered directly but never
    // received touches, so Prev/Next and the close button did nothing. Route
    // the gesture to it while visible (it consumes everything, like a menu).
    if (bookReaderUI && bookReaderUI->isVisible()) {
        if (action == 0 || action == 5) {          // DOWN
            bookReaderUI->onTouchDown(x, y, pointerId);
        } else if (action == 1 || action == 6) {   // UP
            bookReaderUI->onTouchUp(x, y, pointerId);
        } else if (action == 2) {                  // MOVE: scrollbar drag (#261.008)
            bookReaderUI->onTouchMove(x, y, dx, dy, pointerId);
        }
        return;
    }

    // The title screen owns the full surface while it is active. Route it before
    // the legacy gameplay panels below; several panels are visible by default and
    // would otherwise consume a title-menu tap without rendering any visible UI.
    // The exception is a dialog the title menu itself opened (Load/Options and the
    // Options sub-panels): it is drawn on top of the title, so it has to see the tap
    // first (#160 - otherwise the LOAD GAME dialog could only be closed with BACK and
    // the title menu behind it never registered a press).
    // t#235: the chargen panel is drawn on top of the title as well (see the
    // render gate above), so a tap there must reach it instead of the title menu.
    // On DOWN the panel's device rect decides the gesture owner (panel / title)
    // and the choice is latched for the whole gesture, so MOVE/UP go to the same
    // surface. A DOWN outside the panel keeps the title-first behaviour above.
    // Acceptance (t#235):
    //   1. a DOWN on a panel row shows its press marker (the panel owns it);
    //   2. a DOWN outside the panel still reaches the title menu;
    //   3. DOWN -> MOVE/UP keeps one owner (the latched surface), and the
    //      release (UP/CANCEL) clears the latch.
    bool chargenPanelOwnsTouch = false;
    if (showTitleScreen && titleScreen) {
        if (dispatchTitleDialogTouch(x, y, action)) {
            return;
        }
        if (isPanelChargenActive()) {
            if (action == 0 || action == 5) { // DOWN: latch the gesture owner
                // Real panel rect from the panel's own transform (panelOriginX/Y
                // plus layoutScale) - the SAME transform hitTestScreen() uses, so
                // the rect and the hit test cannot drift; no screen constants are
                // baked in. The span covers race_name (above the window) through
                // the Done button (below it), i.e. every interactive panel pixel.
                const float s = raceSexPanel->layoutScale();
                const float panel_left = raceSexPanel->panelOriginX();
                const float panel_right =
                    panel_left + static_cast<float>(RaceSexPanel::WINDOW_WIDTH) * s;
                const float panel_top =
                    raceSexPanel->panelOriginY() +
                    static_cast<float>(RaceSexPanel::NAME_Y) * s;
                const float panel_bottom =
                    raceSexPanel->panelOriginY() +
                    static_cast<float>(RaceSexPanel::DONE_Y + RaceSexPanel::DONE_HEIGHT) * s;
                const bool insidePanel =
                    x >= panel_left && x < panel_right &&
                    y >= panel_top && y < panel_bottom;
                titleChargenOwner = insidePanel
                                        ? TitleChargenOwner::ChargenPanel
                                        : TitleChargenOwner::Title;
            }
            chargenPanelOwnsTouch =
                (titleChargenOwner == TitleChargenOwner::ChargenPanel);
        }
        if (!chargenPanelOwnsTouch) {
            titleScreen->onTouchEvent(x, y, action);
            if (action == 1 || action == 6 || action == 3) { // UP or CANCEL: release
                titleChargenOwner = TitleChargenOwner::None;
            }
            return;
        }
        // The panel owns this gesture: fall through to the chargen gate below so
        // the panel row shows its press marker and navigates as usual.
    }

    // Mirror the render gate so the panel cannot swallow touches while the
    // character creation flow is not active.
    if (isLegacyChargenActive()) {
        if (action == 0 || action == 5) {
            characterCreationUI->onTouchDown(x, y, pointerId);
        }
        return;
    }
    if (isPanelChargenActive()) {
        // spec §9.7: the scroll bar owns the touch first, so a drag on it never
        // falls through to a Done/pane hit. The pane hit uses hitTestScreen,
        // which shares the bar's transform.
        if (action == 0 || action == 5) {
            // #234 item 3: no press survives into a new gesture (also covers the
            // scroll-drag case, so no marker lingers while the list is dragged).
            chargenPressedButton = nullptr;
            chargenPressedId = -1;
            chargenPressedToggleId = -1;
            raceSexPanel->clearPressedToggle();  // #8 stage 4: no press survives a gesture
            if (!raceSexPanel->beginScrollDrag(x, y)) {
                const int id = raceSexPanel->hitTestScreen(x, y);
                if (isChargenToggleRowId(id)) {
                    // #229: the original fires its click (and the toggle's value
                    // change) on the UP edge (v701). DOWN only latches the row
                    // and shows the pressed marker (#8 stage 4: touch substitute
                    // for the canon hover marker; alpha 255 while held). The
                    // value change runs on UP below only when the release stays
                    // on this same row.
                    raceSexPanel->setPressedToggle(id);
                    chargenPressedToggleId = id;
                } else if (id == RaceSexPanel::NAME_INPUT_ID) {
                    // #255 4-0 (v1044 §1): race_name (id 10) is armed by the
                    // UP click, not DOWN, and has no registered widget. Keep its
                    // press id so the UP handler below can dispatch handleClick(10).
                    chargenPressedId = id;
                } else if (id >= 0) {
                    // #225: the original fires its menu click (clicked = 0xfe1)
                    // on the mouse-UP edge (FUN_004031E0 mode=2; v701), so a tab
                    // must NOT navigate on DOWN - that hid the row before its
                    // press marker could show. Press the button here (marker shows
                    // while held) and run handleClick on UP below, which also
                    // matches the original: a press that leaves the row does not
                    // navigate. Toggles also commit on UP (#229); sliders keep
                    // their own drag path (#008/#227).
                    if (UIComponent* hit = raceSexPanel->widgetForId(id)) {
                        if (auto* button = dynamic_cast<UIButton*>(hit)) {
                            if (button->onTouchDown(x, y, pointerId)) {
                                chargenPressedButton = button;
                                chargenPressedId = id;
                            }
                        }
                    }
                }
            }
        } else if (action == 2) {
            raceSexPanel->updateScrollDrag(y);
            if (!raceSexPanel->isScrollDragging()) {
                if (chargenPressedButton) {
                    // #230: while a button row (tab / Done) is held, MOVE
                    // updates its visual from the pointer position: leaving the
                    // rect clears the marker / hover overlay, re-entering
                    // restores it, without firing (UP still decides the click).
                    chargenPressedButton->onTouchMove(x, y, 0.0f, 0.0f, pointerId);
                } else if (chargenPressedToggleId >= 0) {
                    // #230: while a toggle row is held, MOVE moves the pressed
                    // marker to the toggle row under the pointer (hidden when
                    // off any toggle row). The commit target stays the id
                    // latched on DOWN, so a hover on another row never becomes
                    // the click target.
                    const int hoverId = raceSexPanel->hitTestScreen(x, y);
                    if (isChargenToggleRowId(hoverId)) {
                        raceSexPanel->setPressedToggle(hoverId);
                    } else {
                        raceSexPanel->clearPressedToggle();
                    }
                }
            }
        } else if (action == 1 || action == 3 || action == 6) {
            // #234 item 3: release the button pressed on DOWN (its marker/overlay
            // goes off). #225: the original navigates on the UP edge, so run the
            // page change here - only on a real UP (action 1) released inside the
            // button (onTouchUp returns true), which excludes a release-outside
            // drag and a CANCEL.
            if (chargenPressedButton) {
                const bool releasedInside = chargenPressedButton->onTouchUp(x, y, pointerId);
                if (action == 1 && releasedInside && chargenPressedId >= 0) {
                    raceSexPanel->handleClick(chargenPressedId);
                }
                chargenPressedButton = nullptr;
                chargenPressedId = -1;
            } else if (chargenPressedToggleId >= 0) {
                // #229: a toggle commits only on a real UP released on the SAME
                // row pressed on DOWN (drag-away, release on another row and
                // CANCEL do not change the value). The renderer owns the
                // gesture's pending id because the touch state lives here; the
                // panel provides toggleTapCommits() and the value-change
                // helpers. Compute the tapped half at the UP point.
                const int pendingToggleId = chargenPressedToggleId;
                chargenPressedToggleId = -1;
                const int releaseId =
                    action == 1 ? raceSexPanel->hitTestScreen(x, y) : -1;
                if (RaceSexPanel::toggleTapCommits(pendingToggleId, releaseId,
                                                   action == 1)) {
                    const float s = raceSexPanel->layoutScale();
                    const float pane_x = (x - raceSexPanel->panelOriginX()) / s;
                    const float pane_w = static_cast<float>(
                        raceSexPanel->paneWidth(raceSexPanel->currentPage()));
                    if (pendingToggleId == RaceSexPanel::RACE_TOGGLE_ID) {
                        // #016 stage 2b: live-apply the race when (and only
                        // when) the Race toggle actually changes the selection.
                        // Not on frame ticks or slider edits: a re-apply resets
                        // the Player's race-derived base attributes/skills/HP
                        // and physique (v714/v719).
                        const uint32_t raceBefore =
                            raceSexPanel->selectedRaceFormID();
                        raceSexPanel->cycleRaceFromTap(pane_x, pane_w);
                        const uint32_t raceAfter =
                            raceSexPanel->selectedRaceFormID();
                        if (raceAfter != raceBefore &&
                            npcManager && playerController &&
                            playerController->getPlayer()) {
                            Player* player = playerController->getPlayer().get();
                            if (chargen::applyRaceLiveOnChange(
                                    npcManager.get(), *player, raceBefore,
                                    raceAfter)) {
                                LOGI("chargen race live apply: race=0x%08X "
                                     "str=%d end=%d hp=%.0f/%.0f "
                                     "height=%.3f weight=%.3f",
                                     raceAfter, player->attributes.Strength,
                                     player->attributes.Endurance,
                                     player->health, player->maxHealth,
                                     player->raceHeight, player->raceWeight);
                            }
                        }
                    } else if (pendingToggleId ==
                               RaceSexPanel::GENDER_TOGGLE_ID) {
                        // #229: Gender is a bool UIToggle (widgetForId returns
                        // a UIToggle, not a UIButton), so route the UP tap to
                        // handleClick, which flips checked/gender_female_ and
                        // refreshes the Style index range.
                        raceSexPanel->handleClick(RaceSexPanel::GENDER_TOGGLE_ID);
                    } else {
                        // spec §10.9: 204 Eyes / 214 Style / 215 Hair Color
                        // step their index cycler by the tapped half.
                        raceSexPanel->stepToggleFromTap(pendingToggleId, pane_x,
                                                        pane_w);
                    }
                    raceSexPanel->applyLayout();
                }
            } else if (action == 1 &&
                       chargenPressedId == RaceSexPanel::NAME_INPUT_ID &&
                       raceSexPanel->hitTestScreen(x, y) ==
                           RaceSexPanel::NAME_INPUT_ID) {
                // #255 4-0: released inside race_name -> UP click arms/disarms.
                raceSexPanel->handleClick(RaceSexPanel::NAME_INPUT_ID);
                chargenPressedId = -1;
            } else if (chargenPressedId == RaceSexPanel::NAME_INPUT_ID) {
                chargenPressedId = -1;
            }
            raceSexPanel->endScrollDrag();
            // #8 stage 4: release the toggle press marker on UP/CANCEL.
            raceSexPanel->clearPressedToggle();
            // t#235: the gesture is finished - drop the owner latch.
            titleChargenOwner = TitleChargenOwner::None;
        }
        return;
    }

    // Modal panels: ContainerMenu, Shop, SleepWaitMenu, LevelUpMenu, QuickKeysMenu,
    // FastTravel, Dialogue — ordered by general-to-specific.
    if (containerMenuUI && containerMenuUI->isVisible()) {
        if (action == 0 || action == 5) {
            containerMenuUI->onTouchEvent(x, y);
        }
        return;
    }
    if (shopUI && shopUI->isVisible()) {
        if (action == 0 || action == 5) {
            shopUI->onTouchDown(x, y, pointerId);
        }
        return;
    }
    if (sleepWaitMenuUI && sleepWaitMenuUI->isVisible()) {
        if (action == 0 || action == 5) {
            sleepWaitMenuUI->onTouchEvent(x, y);
        }
        return;
    }
    if (levelUpMenuUI && levelUpMenuUI->isVisible()) {
        if (action == 0 || action == 5) {
            levelUpMenuUI->onTouchEvent(x, y);
        }
        return;
    }
    if (quickKeysMenuUI && quickKeysMenuUI->isVisible()) {
        if (action == 0 || action == 5) {
            quickKeysMenuUI->onTouchEvent(x, y);
        }
        return;
    }

    // Dialogue is modal while open. The panel is not part of UISystem, so its
    // touches have to be routed here or topic rows and the close button would be
    // unreachable.
    if (dialogueUI && dialogueUI->isVisible() && dialogueUI->hasDialogue()) {
        if (action == 0 || action == 5) { // DOWN
            dialogueUI->onTouchDown(x, y, pointerId);
            // The panel's own close button ends the conversation on the UI side;
            // keep the manager's active dialogue in sync with it.
            if (!dialogueUI->hasDialogue() && dialogueManager) {
                dialogueManager->endCurrentDialogue();
            }
        }
        return;
    }

    // #250 (rule shared with #249): a visible UI rectangle wins over a
    // virtual-stick circle. Dispatch UISystem first and let only an unhandled
    // touch reach the stick; the reverse order let the right stick swallow the
    // left half of the MAG button. Modal panels and the console/dialogue
    // branches above already returned, so this only reorders the in-game pair.
    if (uiSystem) {
        LOGI("Renderer: dispatching to UISystem: action=%d, x=%.1f, y=%.1f", action, x, y);
        bool uiHandled = false;
        if (action == 0 || action == 5) {
            uiHandled = uiSystem->onTouchDown(x, y, pointerId);
        } else if (action == 1 || action == 6) {
            uiHandled = uiSystem->onTouchUp(x, y, pointerId);
        } else if (action == 2) {
            uiHandled = uiSystem->onTouchMove(x, y, dx, dy, pointerId);
        }

        if (uiHandled) {
            LOGI("Touch consumed by UISystem");
            return;
        }
        LOGI("UISystem did not handle touch");
    }

    // Virtual Controller: the on-screen gamepad owns its hit areas during
    // normal gameplay. Modal panels are excluded by the anyMenuOpen() gate, and
    // the MessageMenu / DebugMenu / GameConsole / dialogue branches above
    // return before this point, so their touches are never stolen. No input is
    // applied here - the per-frame feed in the update path latches it once per
    // frame; this block only tracks the pointers and consumes the touches.
    if (virtualController && virtualControllerEnabled && !showLauncher && !showTitleScreen &&
        !anyMenuOpen()) {
        bool vcHandled = false;
        if (action == 0 || action == 5) { // DOWN
            vcHandled = virtualController->onTouchDown(x, y, pointerId);
        } else if (action == 1 || action == 6) { // UP
            vcHandled = virtualController->onTouchUp(x, y, pointerId);
        } else if (action == 2) { // MOVE
            vcHandled = virtualController->onTouchMove(x, y, dx, dy, pointerId);
        }
        if (vcHandled) {
            return;
        }
    }

    // Options sub-panels that own a slider need ACTION_MOVE and ACTION_UP as
    // well as ACTION_DOWN. They used to sit behind a DOWN-only guard, which
    // made every drag handler unreachable, so they are dispatched first.
    const bool is_touch_down = (action == 0 || action == 5);
    const bool is_touch_move = (action == 2);
    const bool is_touch_up = (action == 1 || action == 3 || action == 6);

    if (is_touch_down || is_touch_move || is_touch_up) {
        // VideoDisplayMenu (the resolution list) is opened on top of VideoOptionsUI,
        // so it has to see the touch before the panel underneath it.
        if (videoDisplayUI && videoDisplayUI->isVisible()) {
            if (is_touch_down) {
                videoDisplayUI->onTouchDown(x, y);
                pumpVideoDisplay();
            }
            return;
        }

        if (gameplayOptionsUI && gameplayOptionsUI->isVisible()) {
            if (is_touch_move) {
                gameplayOptionsUI->onTouchMove(x);
            } else if (is_touch_up) {
                gameplayOptionsUI->onTouchUp();
            } else {
                gameplayOptionsUI->onTouchDown(x, y);
            }
            pumpGameplayOptions();
            return;
        }

        if (videoOptionsUI && videoOptionsUI->isVisible()) {
            if (is_touch_move) {
                videoOptionsUI->onTouchMove(x);
            } else if (is_touch_up) {
                videoOptionsUI->onTouchUp();
            } else {
                videoOptionsUI->onTouchDown(x, y);
            }
            pumpVideoOptions();
            return;
        }

        if (controlsOptionsUI && controlsOptionsUI->isVisible()) {
            if (is_touch_move) {
                controlsOptionsUI->onTouchMove(x);
            } else if (is_touch_up) {
                controlsOptionsUI->onTouchUp();
            } else {
                controlsOptionsUI->onTouchDown(x, y);
            }
            pumpControlsOptions();
            return;
        }

        if (audioOptionsUI && audioOptionsUI->isVisible()) {
            if (is_touch_move) {
                audioOptionsUI->onTouchMove(x);
            } else if (is_touch_up) {
                audioOptionsUI->onTouchUp();
            } else {
                audioOptionsUI->onTouchDown(x, y);
            }
            pumpAudioOptions();
            return;
        }
    }

    // Only process the remaining legacy UI elements on ACTION_DOWN (0 or 5)
    if (is_touch_down) {
        if (uiPauseMenu && uiPauseMenu->isVisible()) {
            // RE 48: swallow taps while the open/close fade runs; the node gates
            // input exactly like the original's visible == 2.0 check (48.4).
            if (pauseMenuInteractive()) {
                uiPauseMenu->onTouchEvent(x, y);
                pumpPauseMenu();
            }
            return;
        }

        if (saveLoadUI && saveLoadUI->isVisible()) {
            saveLoadUI->onTouchEvent(x, y);
            if (saveLoadUI->shouldReturnToMenu()) {
                saveLoadUI->resetReturnFlag();
                saveLoadUI->close();
            }
            return;
        }

        if (optionsUI && optionsUI->isVisible()) {
            optionsUI->onTouchEvent(x, y);
            handleOptionsCategoryRequest(optionsUI->consumeCategoryRequest());
            optionsUI->resetReturnFlag();
            return;
        }

        if (settingsUI && settingsUI->isVisible()) {
            settingsUI->onTouchEvent(x, y);
            if (settingsUI->shouldReturnToMenu()) {
                settingsUI->resetReturnFlag();
                settingsUI->toggle();
            }
            return;
        }

        if (inventoryUI && inventoryUI->isVisible()) {
            inventoryUI->onTouchEvent(x, y);
            return;
        }

        if (!showTitleScreen && worldManager && questUI) {
            questUI->onTouchEvent(x, y);
        }
    }

    // Launcher handles touch when active
    if (showLauncher && launcherScreen) {
        launcherScreen->onTouchEvent(x, y, action);
        return;
    }

    // In-game camera control - only on MOVE (action 2) and if not clicking a UI
    if (!showTitleScreen && worldManager) {
        if (action == 2 && playerController) {
            // Check if touch is on right side of screen (for camera rotation)
            // Hardcoding a check assuming half screen width is around 1000px,
            // but normally we should check real screen size. Let's just pass dx/dy for now
            // since Joystick will consume touches on the left side via UISystem.
            //
            // Suppressed while a menu owns the screen: the original gates this
            // path on the "menu displayed" flag (0x00b3a6d4 != 0) and on the
            // front-most menu's block value, so dragging on a menu panel must
            // not spin the camera behind it.
            if (!anyMenuOpen()) {
                playerController->onTouchInput(dx, dy);
            }
        }
    }
}
void Renderer::initSkinningShaderCache() {
    if (shaderInitialized) return;
            skinningShader.compile(SkinningShader::vertexSource, SkinningShader::fragmentSource);
            shaderInitialized = true;
}

void Renderer::initWaterShaderCache() {
    if (waterShaderInit) return;
        waterShaderInit = true;

        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vs, 1, &waterVertexSrc, nullptr);
        glCompileShader(vs);
        GLint ok = 0;
        glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(vs, sizeof(buf), nullptr, buf);
            LOGE("Water vertex shader error: %s", buf);
            glDeleteShader(vs);
            return;
        }

        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fs, 1, &waterFragmentSrc, nullptr);
        glCompileShader(fs);
        glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(fs, sizeof(buf), nullptr, buf);
            LOGE("Water fragment shader error: %s", buf);
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }

        waterShader = glCreateProgram();
        glAttachShader(waterShader, vs);
        glAttachShader(waterShader, fs);
        glLinkProgram(waterShader);
        glGetProgramiv(waterShader, GL_LINK_STATUS, &ok);
        glDeleteShader(vs);
        glDeleteShader(fs);
        if (!ok) {
            char buf[512];
            glGetProgramInfoLog(waterShader, sizeof(buf), nullptr, buf);
            LOGE("Water shader link error: %s", buf);
            if (waterShader != 0 && glIsProgram(waterShader)) glDeleteProgram(waterShader);
            waterShader = 0;
            return;
        }
        LOGI("Water shader compiled (program=%u)", waterShader);
}

void Renderer::initSkyShaderCache() {
    if (skyInit) return;
        skyInit = true;
        if (!skyWeatherSystem) return;

        const std::string fragSrc = skyWeatherSystem->generateSkyShader();
        const char* vsSrc = kSkyVertexSrc;
        const char* fsSrc = fragSrc.c_str();

        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vs, 1, &vsSrc, nullptr);
        glCompileShader(vs);
        GLint ok = 0;
        glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(vs, sizeof(buf), nullptr, buf);
            LOGE("Sky vertex shader error: %s", buf);
            glDeleteShader(vs);
            return;
        }

        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fs, 1, &fsSrc, nullptr);
        glCompileShader(fs);
        glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(fs, sizeof(buf), nullptr, buf);
            LOGE("Sky fragment shader error: %s", buf);
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }

        skyProgram = glCreateProgram();
        glAttachShader(skyProgram, vs);
        glAttachShader(skyProgram, fs);
        glLinkProgram(skyProgram);
        glGetProgramiv(skyProgram, GL_LINK_STATUS, &ok);
        glDeleteShader(vs);
        glDeleteShader(fs);
        if (!ok) {
            char buf[512];
            glGetProgramInfoLog(skyProgram, sizeof(buf), nullptr, buf);
            LOGE("Sky shader link error: %s", buf);
            if (skyProgram != 0 && glIsProgram(skyProgram)) glDeleteProgram(skyProgram);
            skyProgram = 0;
            return;
        }

        // Build an upper-hemisphere UV sphere (unit radius) as the dome.
        const int stacks = 16;
        const int slices = 24;
        std::vector<float> verts;
        verts.reserve(static_cast<size_t>((stacks + 1) * (slices + 1) * 3));
        for (int i = 0; i <= stacks; ++i) {
            float phi = static_cast<float>(i) / static_cast<float>(stacks) * 1.5707963f; // 0..90 deg
            float cp = std::cos(phi), sp = std::sin(phi);
            for (int j = 0; j <= slices; ++j) {
                float theta = static_cast<float>(j) / static_cast<float>(slices) * 6.2831853f;
                verts.push_back(std::cos(theta) * cp);
                verts.push_back(sp);
                verts.push_back(std::sin(theta) * cp);
            }
        }
        std::vector<uint16_t> idx;
        idx.reserve(static_cast<size_t>(stacks) * slices * 6);
        for (int i = 0; i < stacks; ++i) {
            for (int j = 0; j < slices; ++j) {
                uint16_t a = static_cast<uint16_t>(i * (slices + 1) + j);
                uint16_t b = static_cast<uint16_t>(a + slices + 1);
                idx.push_back(a); idx.push_back(b); idx.push_back(a + 1);
                idx.push_back(a + 1); idx.push_back(b); idx.push_back(b + 1);
            }
        }
        skyIndexCount = static_cast<GLsizei>(idx.size());

        glGenVertexArrays(1, &skyVao);
        glGenBuffers(1, &skyVbo);
        glGenBuffers(1, &skyIbo);
        glBindVertexArray(skyVao);
        glBindBuffer(GL_ARRAY_BUFFER, skyVbo);
        glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(float), verts.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, skyIbo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, idx.size() * sizeof(uint16_t), idx.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glBindVertexArray(0);
        LOGI("Sky dome shader compiled (program=%u), indices=%d", skyProgram, skyIndexCount);
}

void Renderer::initInteriorShaderCache() {
    if (interiorShaderInit) return;
        interiorShaderInit = true;

        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vs, 1, &interiorVertexSrc, nullptr);
        glCompileShader(vs);
        GLint ok = 0;
        glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(vs, sizeof(buf), nullptr, buf);
            LOGE("Interior vertex shader error: %s", buf);
            glDeleteShader(vs);
            return;
        }

        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fs, 1, &interiorFragmentSrc, nullptr);
        glCompileShader(fs);
        glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(fs, sizeof(buf), nullptr, buf);
            LOGE("Interior fragment shader error: %s", buf);
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }

        interiorShader = glCreateProgram();
        glAttachShader(interiorShader, vs);
        glAttachShader(interiorShader, fs);
        glLinkProgram(interiorShader);
        glGetProgramiv(interiorShader, GL_LINK_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetProgramInfoLog(interiorShader, sizeof(buf), nullptr, buf);
            LOGE("Interior shader link error: %s", buf);
            if (interiorShader != 0 && glIsProgram(interiorShader)) glDeleteProgram(interiorShader);
            interiorShader = 0;
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }
        glDeleteShader(vs);
        glDeleteShader(fs);
        LOGI("Interior shader compiled successfully");
}

void Renderer::initStaticShaderCache() {
    if (staticShaderInit) return;
        staticShaderInit = true;
        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vs, 1, &interiorVertexSrc, nullptr);
        glCompileShader(vs);
        GLint ok = 0;
        glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(vs, sizeof(buf), nullptr, buf);
            LOGE("Static vertex shader error: %s", buf);
            glDeleteShader(vs);
            return;
        }
        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fs, 1, &interiorFragmentSrc, nullptr);
        glCompileShader(fs);
        glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(fs, sizeof(buf), nullptr, buf);
            LOGE("Static fragment shader error: %s", buf);
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }
        staticShader = glCreateProgram();
        glAttachShader(staticShader, vs);
        glAttachShader(staticShader, fs);
        glLinkProgram(staticShader);
        glGetProgramiv(staticShader, GL_LINK_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetProgramInfoLog(staticShader, sizeof(buf), nullptr, buf);
            LOGE("Static shader link error: %s", buf);
            if (staticShader != 0 && glIsProgram(staticShader)) glDeleteProgram(staticShader);
            staticShader = 0;
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }
        glDeleteShader(vs);
        glDeleteShader(fs);
        LOGI("Static shader compiled successfully");
}

void Renderer::initNpcShaderCache() {
    if (npcShaderInit) return;
        npcShaderInit = true;
        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vs, 1, &npcVertexSrc, nullptr);
        glCompileShader(vs);
        GLint ok = 0;
        glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(vs, sizeof(buf), nullptr, buf);
            LOGE("NPC vertex shader error: %s", buf);
            glDeleteShader(vs);
            return;
        }
        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fs, 1, &npcFragmentSrc, nullptr);
        glCompileShader(fs);
        glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(fs, sizeof(buf), nullptr, buf);
            LOGE("NPC fragment shader error: %s", buf);
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }
        npcShader = glCreateProgram();
        glAttachShader(npcShader, vs);
        glAttachShader(npcShader, fs);
        glLinkProgram(npcShader);
        glGetProgramiv(npcShader, GL_LINK_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetProgramInfoLog(npcShader, sizeof(buf), nullptr, buf);
            LOGE("NPC shader link error: %s", buf);
            if (npcShader != 0 && glIsProgram(npcShader)) glDeleteProgram(npcShader);
            npcShader = 0;
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }
        glDeleteShader(vs);
        glDeleteShader(fs);
        LOGI("NPC bind-pose shader compiled successfully");
}

void Renderer::initObjLodShaderCache() {
    if (objLodShaderInit) return;
        objLodShaderInit = true;
        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vs, 1, &interiorVertexSrc, nullptr);
        glCompileShader(vs);
        GLint ok = 0;
        glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(vs, sizeof(buf), nullptr, buf);
            LOGE("ObjLod vertex shader error: %s", buf);
            glDeleteShader(vs);
            return;
        }
        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fs, 1, &interiorFragmentSrc, nullptr);
        glCompileShader(fs);
        glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(fs, sizeof(buf), nullptr, buf);
            LOGE("ObjLod fragment shader error: %s", buf);
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }
        objLodShader = glCreateProgram();
        glAttachShader(objLodShader, vs);
        glAttachShader(objLodShader, fs);
        glLinkProgram(objLodShader);
        glGetProgramiv(objLodShader, GL_LINK_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetProgramInfoLog(objLodShader, sizeof(buf), nullptr, buf);
            LOGE("ObjLod shader link error: %s", buf);
            if (objLodShader != 0 && glIsProgram(objLodShader)) glDeleteProgram(objLodShader);
            objLodShader = 0;
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }
        glDeleteShader(vs);
        glDeleteShader(fs);
        LOGI("ObjLod shader compiled successfully");
}

void Renderer::initTerrainShaderCache() {
    if (terrainShaderInit) return;
        terrainShaderInit = true;

        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vs, 1, &terrainVertexSrc, nullptr);
        glCompileShader(vs);
        GLint ok = 0;
        glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(vs, sizeof(buf), nullptr, buf);
            LOGE("Terrain vertex shader error: %s", buf);
            glDeleteShader(vs);
            return;
        }

        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fs, 1, &terrainFragmentSrc, nullptr);
        glCompileShader(fs);
        glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(fs, sizeof(buf), nullptr, buf);
            LOGE("Terrain fragment shader error: %s", buf);
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }

        terrainShader = glCreateProgram();
        glAttachShader(terrainShader, vs);
        glAttachShader(terrainShader, fs);
        glLinkProgram(terrainShader);
        glGetProgramiv(terrainShader, GL_LINK_STATUS, &ok);
        glDeleteShader(vs);
        glDeleteShader(fs);
        if (!ok) {
            char buf[512];
            glGetProgramInfoLog(terrainShader, sizeof(buf), nullptr, buf);
            LOGE("Terrain shader link error: %s", buf);
            if (terrainShader != 0 && glIsProgram(terrainShader)) glDeleteProgram(terrainShader);
            terrainShader = 0;
            return;
        }
        LOGI("Terrain shader compiled (program=%u)", terrainShader);
}

void Renderer::initPhShaderCache() {
    if (phShaderInit) return;
    phShaderInit = true;
        // Compile vertex shader
        GLuint vs = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vs, 1, &placeholderVertexSrc, nullptr);
        glCompileShader(vs);
        GLint ok = 0;
        glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(vs, sizeof(buf), nullptr, buf);
            LOGE("Placeholder vertex shader error: %s", buf);
            glDeleteShader(vs);
            return;
        }

        // Compile fragment shader
        GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fs, 1, &placeholderFragmentSrc, nullptr);
        glCompileShader(fs);
        glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetShaderInfoLog(fs, sizeof(buf), nullptr, buf);
            LOGE("Placeholder fragment shader error: %s", buf);
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }

        phShader = glCreateProgram();
        glAttachShader(phShader, vs);
        glAttachShader(phShader, fs);
        glLinkProgram(phShader);
        glGetProgramiv(phShader, GL_LINK_STATUS, &ok);
        if (!ok) {
            char buf[512];
            glGetProgramInfoLog(phShader, sizeof(buf), nullptr, buf);
            LOGE("Placeholder shader link error: %s", buf);
            if (phShader != 0 && glIsProgram(phShader)) glDeleteProgram(phShader);
            phShader = 0;
            glDeleteShader(vs);
            glDeleteShader(fs);
            return;
        }
        glDeleteShader(vs);
        glDeleteShader(fs);
        phShaderInit = true;
        LOGI("Placeholder entity shader compiled successfully");
}

static void resetRendererStaticGlCaches() {
    skinningShader.cleanup();
    shaderInitialized = false;
    auto deleteProgram = [](GLuint& id) {
        gl_safe::deleteProgram(id, [](GLuint x) { glDeleteProgram(x); });
    };
    auto deleteVertexArray = [](GLuint& id) {
        gl_safe::deleteVertexArray(id, [](GLuint x) { glDeleteVertexArrays(1, &x); });
    };
    auto deleteBuffer = [](GLuint& id) {
        gl_safe::deleteBuffer(id, [](GLuint x) { glDeleteBuffers(1, &x); });
    };
    deleteProgram(waterShader);
    waterShaderInit = false;
    deleteProgram(skyProgram);
    deleteVertexArray(skyVao);
    deleteBuffer(skyVbo);
    deleteBuffer(skyIbo);
    skyIndexCount = 0;
    skyInit = false;
    deleteProgram(interiorShader);
    interiorShaderInit = false;
    deleteProgram(staticShader);
    staticShaderInit = false;
    deleteProgram(npcShader);
    npcShaderInit = false;
    deleteProgram(objLodShader);
    objLodShaderInit = false;
    deleteProgram(terrainShader);
    terrainShaderInit = false;
    for (const auto& entry : landscapeTextureCache) {
        GLuint texture = entry.second;
        gl_safe::deleteTexture(texture, [](GLuint x) { glDeleteTextures(1, &x); });
    }
    landscapeTextureCache.clear();
    // #288 LT-3b S6: release the FaceGen EGT textures with the same glIsTexture
    // guard so a stale name from a previous context cannot raise 0x501 (#303).
    {
        GLuint fallbackId = facegenDefaultTexture.glTextureId;
        gl_safe::deleteTexture(fallbackId,
                               [](GLuint x) { glDeleteTextures(1, &x); });
        facegenDefaultTexture = facegen::FaceGenTexture{};
        for (GLuint egtId : facegenEgtTextureIds) {
            gl_safe::deleteTexture(egtId,
                                   [](GLuint x) { glDeleteTextures(1, &x); });
        }
        facegenEgtTextureIds.clear();
    }
    landscapeTextureUse.clear();
    landscapeTextureFailures.clear();
    landscapeTextureFrame = 0;
    landscapeTexturesLoaded = 0;
    deleteProgram(phShader);
    phShaderInit = false;
    deleteVertexArray(phVAO);
    deleteBuffer(phVBO);
    deleteBuffer(phIBO);
    phIndexCount = 0;
    meshCache.clear();
    unresolvedObjLodMeshes.clear();
    unresolvedNpcMeshes.clear();
    unresolvedStaticMeshes.clear();
    g_denseTerrainLru.clear();
}

void Renderer::cleanupForContextSwitch() {
    contextSwitchCleanupMode_ = true;
    cleanup();
    contextSwitchCleanupMode_ = false;
}

bool Renderer::isReadyForDeferredDelete() {
    if (esmParseInFlight_.load(std::memory_order_acquire)) return false;
    if (!asyncTasksReady) return true;
    const auto stats = asyncTaskMgr_.getStats();
    return stats.activeTasks == 0 && stats.pendingTasks == 0;
}

void Renderer::cleanup() {
    LOGI("Renderer cleaning up");

    // Join any worker still running (e.g. an async ESM parse) before tearing down
    // the systems it writes into.
    if (asyncTasksReady) {
        bool parseActive = esmParseInFlight_.load(std::memory_order_acquire);
        if (!parseActive) {
            const auto stats = asyncTaskMgr_.getStats();
            parseActive = stats.activeTasks > 0 || stats.pendingTasks > 0;
        }
        if (parseActive) {
            LOGI("Renderer::cleanup: async ESM parse still in flight; deferring worker join/delete");
        } else {
            asyncTaskMgr_.cleanup();
            asyncTasksReady = false;
        }
    }

    releaseTerrainMeshes();
    resetRendererStaticGlCaches();
    deferredLandscapeTextureIds_.clear();
    deferredTerrainCells_.clear();
    deferredInitJobs_.clear();
    deferredInitNext_ = 0;
    deferredUiLayoutPending_ = false;
    syncInitialized_ = false;
    // These three screens were not cleaned explicitly before: drop them while
    // the context is current so a deferred destructor cannot touch a later
    // context's texture names.
    if (launcherScreen) launcherScreen.reset();
    if (titleScreen) titleScreen.reset();
    if (loadingScreen) {
        loadingScreen->cleanup();
        loadingScreen.reset();
    }

    // Phase 65: release the original landscape LOD blocks and their DDS textures
    // while the GL context is still current.
    OriginalLodProvider::instance().reset();
    OriginalObjectLodProvider::instance().reset();
    DistantLodManager::instance().cleanup();

    // Imperial Weave: shutdown integration layer
    if (imperialWeaveInitialized) {
        weave::ImperialWeave::instance().shutdown();
        imperialWeaveInitialized = false;
        LOGI("Imperial Weave shut down");
    }

    // Phase 36: Shutdown Jolt Physics
    oblivion::PhysicsManager::getInstance().shutdown();
    LOGI("Jolt Physics shut down");

    // Phase 47: Shutdown Sky & Weather System
    if (skyWeatherSystem) {
        skyWeatherSystem->shutdown();
        skyWeatherSystem = nullptr;
        LOGI("SkyWeatherSystem shut down");
    }

    // Phase 50: Shutdown Crime & Reputation System
    game::CrimeReputationSystem::getInstance().shutdown();
    LOGI("CrimeReputationSystem shut down");

    // Clean up static UI drawing programs/buffers to prevent stale GL context handles across EGL context recreations
    UIDrawHelper::cleanup();
    // The GL context is going away: drop the cached texture sizes so a reused texture id
    // cannot resolve to a stale size after the textures are re-uploaded.
    TextureLoader::clearCache();

    if (mapSystem) {
        mapSystem.reset();
    }

    if (equipmentManager) {
        equipmentManager.reset();
    }

    if (inventoryGrid) {
        inventoryGrid.reset();
    }

    if (uiSystem) {
        uiSystem->cleanup();
        uiSystem = nullptr;
    }

    if (retroFilter) {
        retroFilter->cleanup();
        retroFilter = nullptr;
    }

    if (performanceMonitor) {
        performanceMonitor->logDetailedMetrics();
    }

    if (debugHUD) {
        debugHUD->cleanup();
    }

    if (gameConsole) {
        gameConsole->cleanup();
    }

    DebugSystem::getInstance().cleanup();

    if (npcDebugVisualizer) {
        npcDebugVisualizer->cleanup();
    }

    if (worldDebugInfo) {
        worldDebugInfo->cleanup();
    }

    if (performanceGraph) {
        performanceGraph->cleanup();
    }

    if (debugDraw) {
        debugDraw->shutdown();
    }

    if (settingsUI) {
        settingsUI->cleanup();
    }

    if (saveLoadUI) {
        saveLoadUI->cleanup();
    }

    if (gameplayOptionsUI) {
        gameplayOptionsUI->cleanup();
    }
    if (videoOptionsUI) {
        videoOptionsUI->cleanup();
    }
    if (videoDisplayUI) {
        videoDisplayUI->cleanup();
    }
    if (controlsOptionsUI) {
        controlsOptionsUI->cleanup();
    }
    if (audioOptionsUI) {
        audioOptionsUI->cleanup();
    }
    if (optionsUI) {
        optionsUI->cleanup();
    }
    if (uiPauseMenu) {
        uiPauseMenu->cleanup();
    }
    if (uiMessageBox) {
        uiMessageBox->cleanup();
    }

    if (inventoryUI) {
        inventoryUI = nullptr;
    }

    if (textRenderer) {
        textRenderer->cleanup();
    }

    if (questUI) {
        questUI->cleanup();
    }
    if (questLogUI) {
        questLogUI->cleanup();
        questLogUI.reset();
    }
    uiToast.reset();

    if (questManager) {
        questManager->cleanup();
    }

    if (combatManager) {
        combatManager->cleanup();
    }

    if (spellManager) {
        spellManager->cleanup();
    }

    if (playerController) {
        playerController->cleanup();
        playerController = nullptr;
    }

    if (inventoryManager) {
        inventoryManager->cleanup();
        inventoryManager = nullptr;
    }

    if (assetManager) {
        // #313: only GPU-backed caches must be torn down while the old context
        // is current; the slow BSA file closes run in the deferred destructor.
        assetManager->cleanupForContextSwitch();
    }

    if (worldManager) {
        if (contextSwitchCleanupMode_) {
            LOGI("Renderer::cleanup: deferring WorldManager cell teardown to retired destructor");
        } else {
            worldManager->cleanup();
        }
    }

    if (localizationManager) {
        localizationManager->cleanup();
    }

#ifdef AUDIO_SYSTEM_ENABLED
    if (audioManager) {
        audioManager->cleanup();
    }
#endif

    LOGD("Renderer cleaned up");
}

void Renderer::onTrimMemory(int level) {
    LOGI("Renderer::onTrimMemory level=%d", level);

    // Drop non-essential caches so the process survives the trim.
    if (profilerDashboard) {
        profilerDashboard->onTrimMemory(level);
    }
}

bool Renderer::saveGameState(const std::string& slotName) {
    if (!saveManager) {
        LOGE("SaveManager not initialized");
        return false;
    }

    // Create current game state
    GameState state;
    state.saveName = slotName;
    state.saveTimestamp = std::time(nullptr);

    // Capture world state
    if (worldManager) {
        // BUG FIX: Use actual player position instead of hardcoded default
        state.playerPosition = worldManager->getPlayerPosition();

        // Capture NPC states
        NpcManager* npcMgr = worldManager->getNpcManager();
        if (npcMgr) {
            auto allNpcs = npcMgr->getAllNPCs();
            for (const auto& npc : allNpcs) {
                if (npc) {
                    state.npcStates[npc->npcId] =
                        std::make_pair(npc->position, npc->status);
                }
            }
        }
    }

    // Capture quest states
    if (questManager) {
        auto activeQuests = questManager->getActiveQuests();
        for (const auto& quest : activeQuests) {
            if (quest) {
                state.questStates[quest->questId] = static_cast<int>(quest->state);
            }
        }
    }

    // Save to file (legacy JSON format for UI compatibility)
    bool success = saveManager->saveGameLegacy(slotName, state);
    if (success) {
        LOGI("Game saved to slot: %s", slotName.c_str());
    } else {
        LOGE("Failed to save game to slot: %s", slotName.c_str());
    }
    return success;
}

void Renderer::toggleMap() {
    if (!mapUI) return;
    bool visible = !mapUI->isVisible();
    mapUI->setVisible(visible);
    if (visible) {
        mapUI->resetView();
        LOGI("World Map opened");
    } else {
        LOGI("World Map closed");
    }
}

void Renderer::toggleInventory() {
    if (!uiInventoryPanel) return;
    bool visible = !uiInventoryPanel->isVisible();
    uiInventoryPanel->setVisible(visible);
    if (visible) {
        LOGI("Inventory UI opened");
    } else {
        LOGI("Inventory UI closed");
    }
}

// Character sheet (#127). The panel renders a CharacterStatus snapshot, so the
// snapshot is rebuilt from the live Player every time it opens; the key names are
// the canonical ones UICharacterCreation and UICharacterSheet already agree on
// (RE_EXE_REPORT 46.1 for the 21 skills).
void Renderer::toggleCharacterSheet() {
    if (!characterSheetUI) return;

    if (!characterSheetUI->isVisible()) {
        if (playerController && playerController->getPlayer()) {
            Player* player = playerController->getPlayer().get();
            CharacterStatus& s = characterSheetStatus_;
            s.name = player->name;
            s.raceFormID = player->raceFormID;
            s.currentHealth = player->health;
            s.maxHealth = player->maxHealth;
            s.currentMana = player->magicka;
            s.maxMana = player->maxMagicka;
            s.stamina = player->stamina;
            s.maxStamina = player->maxStamina;
            s.level = player->playerLevel;
            s.weaponDamage = 0.0f;
            s.armorRating = 0.0f;

            s.attributes = {
                {"Strength",     static_cast<float>(player->attributes.Strength)},
                {"Intelligence", static_cast<float>(player->attributes.Intelligence)},
                {"Willpower",    static_cast<float>(player->attributes.Willpower)},
                {"Agility",      static_cast<float>(player->attributes.Agility)},
                {"Speed",        static_cast<float>(player->attributes.Speed)},
                {"Endurance",    static_cast<float>(player->attributes.Endurance)},
                {"Personality",  static_cast<float>(player->attributes.Personality)},
                {"Luck",         static_cast<float>(player->attributes.Luck)},
            };
            s.skills = {
                {"Armorer",       static_cast<float>(player->skills.Armorer)},
                {"Athletics",     static_cast<float>(player->skills.Athletics)},
                {"Blade",         static_cast<float>(player->skills.Blade)},
                {"Block",         static_cast<float>(player->skills.Block)},
                {"Blunt",         static_cast<float>(player->skills.Blunt)},
                {"Hand-to-Hand",  static_cast<float>(player->skills.HandToHand)},
                {"Heavy Armor",   static_cast<float>(player->skills.HeavyArmor)},
                {"Alchemy",       static_cast<float>(player->skills.Alchemy)},
                {"Alteration",    static_cast<float>(player->skills.Alteration)},
                {"Conjuration",   static_cast<float>(player->skills.Conjuration)},
                {"Destruction",   static_cast<float>(player->skills.Destruction)},
                {"Illusion",      static_cast<float>(player->skills.Illusion)},
                {"Mysticism",     static_cast<float>(player->skills.Mysticism)},
                {"Restoration",   static_cast<float>(player->skills.Restoration)},
                {"Acrobatics",    static_cast<float>(player->skills.Acrobatics)},
                {"Light Armor",   static_cast<float>(player->skills.LightArmor)},
                {"Marksman",      static_cast<float>(player->skills.Marksman)},
                {"Mercantile",    static_cast<float>(player->skills.Mercantile)},
                {"Security",      static_cast<float>(player->skills.Security)},
                {"Sneak",         static_cast<float>(player->skills.Sneak)},
                {"Speechcraft",   static_cast<float>(player->skills.Speechcraft)},
            };
        } else {
            LOGW("Character sheet opened with no player; showing empty status");
        }
        characterSheetUI->setVisible(true);
        LOGI("Character sheet opened (level=%u, Blade=%d, Speechcraft=%d)",
             characterSheetStatus_.level,
             static_cast<int>(characterSheetStatus_.skills.count("Blade")
                 ? characterSheetStatus_.skills.at("Blade") : -1),
             static_cast<int>(characterSheetStatus_.skills.count("Speechcraft")
                 ? characterSheetStatus_.skills.at("Speechcraft") : -1));
    } else {
        characterSheetUI->setVisible(false);
        LOGI("Character sheet closed");
    }
}

void Renderer::toggleGameConsole() {
    if (gameConsole) {
        gameConsole->toggle();
        LOGI("Game Console %s", gameConsole->isVisible() ? "opened" : "closed");
    }
}

void Renderer::toggleVirtualController() {
    setVirtualControllerEnabled(!virtualControllerEnabled);
}

void Renderer::setVirtualControllerEnabled(bool enabled) {
    virtualControllerEnabled = enabled;
    // Switching schemes mid-touch: release everything so no stick or button is
    // latched across the switch, and drop the edge-detection history.
    if (virtualController) {
        virtualController->cancelTouches();
    }
    vcPrevButtons.reset();
    // The legacy Phase 9 stick is only shown when the virtual controller is
    // not the active scheme (it is also hidden while menus are open).
    if (joystick && !showLauncher && !showTitleScreen) {
        joystick->setVisible(!enabled);
    }
    LOGI("Virtual Controller %s", virtualControllerEnabled ? "enabled" : "disabled");
}

void Renderer::toggleHUD() {
    hudVisible = !hudVisible;
    if (hudRenderer) hudRenderer->setVisible(hudVisible);
    if (hudCompass) {
        // UIHudCompass doesn't have setVisible, so we'll skip it
    }
    if (hudStatusDisplay) {
        // UIHudStatusDisplay doesn't have setVisible, so we'll skip it
    }
    LOGI("HUD %s", hudVisible ? "enabled" : "disabled");
}

void Renderer::toggleDebugMenu() {
    if (debugMenu) {
        debugMenu->toggle();
        bool menuVisible = debugMenu->isVisible();
        LOGI("Debug Menu %s", menuVisible ? "opened" : "closed");
        if (menuVisible) {
            debugMenu->dumpState();
        }

        // Hide game UI buttons when debug menu is open
        if (attackButton) attackButton->setVisible(!menuVisible);
        if (blockButton) blockButton->setVisible(!menuVisible);
        if (castSpellButton) castSpellButton->setVisible(!menuVisible);
        for (int i = 0; i < QUICK_SLOT_COUNT; i++) {
            if (quickSlotButtons[i]) quickSlotButtons[i]->setVisible(!menuVisible);
        }
        if (joystick) joystick->setVisible(!menuVisible);
    }
}

bool Renderer::isDebugMenuVisible() const {
    return debugMenu && debugMenu->isVisible();
}

void Renderer::startGame() {
    LOGI("startGame() called - skipping launcher and title screen");
    showLauncher = false;
    showTitleScreen = false;
    // Show combat buttons
    if (joystick) { joystick->setVisible(true); }
    if (attackButton) { attackButton->setVisible(true); }
    if (blockButton) { blockButton->setVisible(true); }
    if (castSpellButton) { castSpellButton->setVisible(true); }
    for (auto& btn : quickSlotButtons) {
        if (btn) btn->setVisible(true);
    }

    // Starter gear
    if (inventoryManager) {
        inventoryManager->playerAddItem(Item(1, "Iron Sword", ItemType::WEAPON, 12.5f, 100, 1), 1);
        inventoryManager->playerAddItem(Item(201, "Health Potion", ItemType::POTION, 0.5f, 20, 99), 3);
        inventoryManager->playerAddItem(Item(401, "Gold Coin", ItemType::MISC, 0.01f, 1, 999), 100);
    }

    // Starter quest: Welcome to Cyrodiil
    if (questManager) {
        uint32_t qid = questManager->createQuest(0, "Welcome to Cyrodiil",
            "You have escaped the Imperial Prison. Find your way to the city.");
        questManager->addObjective(qid, "Explore the surrounding area", 1);
        questManager->acceptQuest(qid);
    }

    // Welcome message
    if (uiMessageBox) {
        uiMessageBox->open(
            "You awaken in the wilderness near the Imperial City.\n\n"
            "A new adventure awaits. Use the joystick to move, "
            "and the attack button to fight.",
            {"OK"}, [](int) {});
    }

    LOGI("startGame: Game world should now be visible");
}

bool Renderer::isCharacterNameInputActive() const {
    // The keyboard belongs to whichever chargen UI is active: Legacy while its
    // NAME tab is open, the Panel while race_name (id 10) is the armed text
    // field (spec §10.1). The two are mutually exclusive by construction.
    return (isLegacyChargenActive() && characterCreationUI->isNameInputActive()) ||
           (isPanelChargenActive() && raceSexPanel->isNameInputActive());
}

void Renderer::setChargenUi(ChargenUi ui) {
    // Single switch point: the two chargen UIs are mutually exclusive and
    // RaceSexPanel is created + instantiated before it is first shown.
    if (ui == ChargenUi::Panel) {
        if (!raceSexPanel) {
            // make_shared（make_unique ではない）: instantiate() が addChild を通じて
            // shared_from_this() を使うため。実機クラッシュの修正（ai-todo #178）。
            raceSexPanel = std::make_shared<RaceSexPanel>();
            // UIComponent::render() early-returns while `initialized` is false
            // (ui_component.cpp:35), so the panel must be initialized before use —
            // every other UI does this (title_screen.cpp:200, launcher_screen.cpp:89).
            // It is called here and not inside init() because the host suite calls
            // init() many times and UIComponent::initialize() touches GL.
            // 実機確認は人間ゲート（本 commit 時点で未実施。2026-11-23 の
            // tombstone_24 由来の修正。ai-todo #178）。
            raceSexPanel->initialize();
            // spec §10.3: Done(Main) validates the name, then either notifies
            // (bad name) or asks for confirmation. Yes applies the state and
            // closes chargen. Renderer outlives the panel (both are members), so
            // capturing `this` is safe.
            raceSexPanel->setOnNotify([this](const std::string& body) {
                showMessage(body, {"OK"}, [](int) {});
            });
            raceSexPanel->setOnConfirm([this](const std::string& body,
                                              std::function<void(bool)> done) {
                showMessage(body, {"Yes", "No"},
                            [done](int value) { done(value == 0); });
            });
            raceSexPanel->setOnCommit([this]() {
                // #161: with no playable race (game data never arrived) the commit
                // would silently write raceFormID=0 and drop the player into the
                // world. Block it and keep the panel open instead.
                if (raceSexPanel->selectedRaceFormID() == 0) {
                    LOGE("chargen commit blocked: no race selected (game data missing)");
                    showMessage("Game data was not found, so there are no races to "
                                "choose from.",
                                {"OK"}, nullptr);
                    return;
                }
                if (playerController && playerController->getPlayer()) {
                    Player* player = playerController->getPlayer().get();
                    // §10.2/§10.4: the race/name application lives in
                    // chargen::commit() so the host newgame smoke drives the
                    // exact same code (a copied commit could pass the smoke
                    // while this path regressed).
                    chargen::CommitInput in;
                    in.raceChanged = raceSexPanel->raceChanged();
                    in.raceFormID = raceSexPanel->selectedRaceFormID();
                    in.name = raceSexPanel->playerName();
                    // V-631-1b: the Gender toggle's value (0=Male/1=Female,
                    // player.h:69). It reaches Player::gender through the shared
                    // chargen::commit() so the host smoke drives the same code.
                    in.gender = raceSexPanel->genderFemale() ? 1 : 0;
                    chargen::commit(npcManager.get(), *player, in);
                }
                setChargenUi(ChargenUi::None);
                // startGame() was never called on this path, so the player used to
                // land in the world with the joystick and the combat buttons still
                // hidden (only Legacy's onConfirm reached it) (#161).
                startGame();
            });
            // #255 D6 (v769/v990): while race_name is armed, the original
            // writes the field to the player's name (0x5CC272 -> 0x5C30C0)
            // before id dispatch/validation.
            raceSexPanel->setOnNameWrite([this](const std::string& name) {
                if (playerController && playerController->getPlayer()) {
                    playerController->getPlayer()->name = name;
                }
            });
            // #288 LT-3a S2: slider changes are supplied on the panel's
            // per-frame update tick through to the FaceGen input state.
            raceSexPanel->setOnSliderChanged(
                [this](int sliderOrdinal, float uiValue) {
                    onChargenSliderChanged(sliderOrdinal, uiValue);
                });
        }
        // #275 / spec §7-3: rebuild the 21 panes and reset per-open UI state
        // (current_page_, scroll_rows_, name edit, pressed toggle) on every
        // open, not only on the first creation. initialize() stays inside the
        // !raceSexPanel block above (GL init is device-only and once).
        raceSexPanel->init();
        // hitTestScreen() maps device pixels through this size (spec §9.5), so
        // refresh it on every switch in case the surface resized.
        raceSexPanel->setScreenSize(static_cast<int>(screenWidth),
                                    static_cast<int>(screenHeight));
        // spec §10.4: the race selector lists the playable races; seed it and the
        // player's current race/name.
        seedChargenRaces();
        if (playerController && playerController->getPlayer()) {
            Player* player = playerController->getPlayer().get();
            // spec §10.1: race_name shows the player's current name.
            //
            // #255 / y_apply_name_990 X-4: the original compares the field
            // against the placeholder sEnterName "Enter character name."
            // ([0xB39440]), not against the saved name, and Done rejects that
            // placeholder. Seed the placeholder while the player has no name
            // (the IME overwrites it once race_name is tapped, #181).
            raceSexPanel->setPlayerName(player->name.empty()
                                            ? std::string(RaceSexPanel::kEnterNamePlaceholder)
                                            : player->name);
            raceSexPanel->setCurrentName(std::string());
            raceSexPanel->setCurrentRaceFormID(player->raceFormID);
            // V-631-1b: seed the Gender toggle from the player (0=Male/1=Female).
            raceSexPanel->setGenderFemale(player->gender != 0);
        }
        // #016: apply the default race live once when the panel opens.
        applyInitialChargenRace();
        // #288 LT-3a S2: prepare the FaceGen input state (si.ctl + race block).
        ensureChargenFaceGenInput();
        if (textRenderer) {
            raceSexPanel->instantiate(textRenderer.get());
        }
        raceSexPanel->setVisible(true);
        if (characterCreationUI) characterCreationUI->close();
    } else if (ui == ChargenUi::Legacy) {
        if (raceSexPanel) raceSexPanel->setVisible(false);
        if (characterCreationUI) characterCreationUI->open();
    } else {
        if (raceSexPanel) raceSexPanel->setVisible(false);
        if (characterCreationUI) characterCreationUI->close();
    }
    chargenUi_ = ui;
}

std::string Renderer::setCharacterName(const std::string& name) {
    // The Android side already gates on ownership, but the sink is shared with
    // the debug console, so refuse the write here too rather than letting a
    // stray call blank the field while another panel owns the keyboard.
    if (!isCharacterNameInputActive()) {
        return name;  // no owner: no-op
    }
    if (isLegacyChargenActive() && characterCreationUI) {
        characterCreationUI->setPlayerName(name);
        return name;
    }
    // spec §10.1: the Panel's race_name is the field, so the live write lands in
    // player_name_ (the next applyLayout paints it on the label). The panel drops
    // a name wider than race_name's wrapwidth (425) - 5 = 420 px (FUN_0057de00),
    // so return what the field now holds: the Android side mirrors it back into
    // the shared EditText and drops the same keystroke.
    if (isPanelChargenActive() && raceSexPanel) {
        // Measure with the label's own font (Roboto, the MenuTextComponent
        // default) at scale 1.0: the result is in canvas units, the same units as
        // NAME_MAX_WIDTH, because the label draws at layoutScale(). 0 means the
        // font metrics are not loaded yet, which must not reject.
        const float width =
            textRenderer ? textRenderer->getTextWidth(name, 1.0f, FontType::Roboto) : 0.0f;
        raceSexPanel->trySetPlayerName(name, width);
        return raceSexPanel->playerName();
    }
    return name;
}

bool Renderer::handleOptionsKey(int keyCode) {
    // The modal MessageMenu owns the keyboard while it is open.
    if (uiMessageBox && uiMessageBox->isVisible()) {
        uiMessageBox->onKeyPress(keyCode);
        pumpMessageBox();
        return true;
    }
    if (videoDisplayUI && videoDisplayUI->isVisible()) {
        const bool handled = videoDisplayUI->onKeyPress(keyCode);
        pumpVideoDisplay();
        return handled;
    }
    if (gameplayOptionsUI && gameplayOptionsUI->isVisible()) {
        const bool handled = gameplayOptionsUI->onKeyPress(keyCode);
        pumpGameplayOptions();
        return handled;
    }
    if (videoOptionsUI && videoOptionsUI->isVisible()) {
        const bool handled = videoOptionsUI->onKeyPress(keyCode);
        pumpVideoOptions();
        return handled;
    }
    if (audioOptionsUI && audioOptionsUI->isVisible()) {
        const bool handled = audioOptionsUI->onKeyPress(keyCode);
        pumpAudioOptions();
        return handled;
    }
    if (controlsOptionsUI && controlsOptionsUI->isVisible()) {
        const bool handled = controlsOptionsUI->onKeyPress(keyCode);
        pumpControlsOptions();
        return handled;
    }
    if (optionsUI && optionsUI->isVisible()) {
        const bool handled = optionsUI->onKeyPress(keyCode);
        handleOptionsCategoryRequest(optionsUI->consumeCategoryRequest());
        return handled;
    }
    if (uiPauseMenu && uiPauseMenu->isVisible()) {
        // RE 48: keys are swallowed during the open/close fade, mirroring the
        // touch path.
        if (!pauseMenuInteractive()) {
            return true;
        }
        const bool handled = uiPauseMenu->onKeyPress(keyCode);
        pumpPauseMenu();
        return handled;
    }
    return false;
}

void Renderer::handleOptionsCategoryRequest(OptionsUI::Category category) {
    if (category == OptionsUI::Category::NONE) {
        return;
    }
    if (category == OptionsUI::Category::GAMEPLAY && gameplayOptionsUI) {
        // Options stays alive underneath and resumes when Gameplay returns
        optionsUI->suspend();
        gameplayOptionsUI->open(gameplayOptionsUI->settings());
        return;
    }
    if (category == OptionsUI::Category::VIDEO && videoOptionsUI) {
        // Options stays alive underneath and resumes when Video returns
        optionsUI->suspend();
        videoOptionsUI->open();
        return;
    }
    if (category == OptionsUI::Category::AUDIO && audioOptionsUI) {
        // Options stays alive underneath and resumes when Audio returns
        AudioOptionsUI::Volumes current;
        if (audioManager) {
            current.master = audioManager->getMasterVolume();
            current.music = audioManager->getBGMVolume();
            current.effect = audioManager->getSEVolume();
            current.voice = audioManager->getVoiceVolume();
            current.foot = audioManager->getFootVolume();
        }
        optionsUI->suspend();
        audioOptionsUI->open(current);
        return;
    }
    if (category == OptionsUI::Category::CONTROLS && controlsOptionsUI) {
        // Options stays alive underneath and resumes when Controls returns
        optionsUI->suspend();
        controlsOptionsUI->open(controlsOptionsUI->settings());
        return;
    }
    // Other sub-categories are still provided by SettingsUI until they get their own panels
    optionsUI->close();
    if (settingsUI) {
        settingsUI->toggle();
    }
}

void Renderer::applyGameplaySettings(const GameplaySettings& settings) {
    crosshairEnabled = settings.crosshair;
    subtitlesEnabled_ = settings.generalSubtitles;
    dialogueSubtitlesEnabled_ = settings.dialogueSubtitles;
    Player::setDifficultyScale(difficultyDamageMultiplier(settings.difficulty));
    if (crosshair) {
        // bDisableDynamicCrosshair: inverted into the consumer's enable flag.
        crosshair->setDynamicEnabled(!settings.disableDynamicCrosshair);
    }
    // Of the autosave toggles only bSaveOnTravel / bSaveOnInteriorExteriorSwitch
        // have a consumer (the DoorManager cell-transition callback); bSaveOnRest /
        // bSaveOnWait are consumed by the SleepWaitMenu confirm callback above.
        LOGI("Gameplay settings applied: difficulty=%d (x%.3f) crosshair=%d subtitles=%d/%d",
         settings.difficulty, Player::getDifficultyScale(),
         settings.crosshair ? 1 : 0, settings.generalSubtitles ? 1 : 0,
         settings.dialogueSubtitles ? 1 : 0);
}

void Renderer::pumpAudioOptions() {
    if (!audioOptionsUI) {
        return;
    }
    if (audioOptionsUI->consumeChanged() && audioManager) {
        const AudioOptionsUI::Volumes v = audioOptionsUI->volumes();
        audioManager->setMasterVolume(v.master);
        audioManager->setBGMVolume(v.music);
        audioManager->setSEVolume(v.effect);
        audioManager->setVoiceVolume(v.voice);
        audioManager->setFootVolume(v.foot);
        if (settingsManager) {
            AudioVolumeSettings saved;
            saved.master = v.master;
            saved.music = v.music;
            saved.effect = v.effect;
            saved.voice = v.voice;
            saved.foot = v.foot;
            settingsManager->setAudioVolumes(saved);
        }
    }
    if (audioOptionsUI->shouldReturnToOptions()) {
        audioOptionsUI->resetReturnFlag();
        audioOptionsUI->close();
        if (optionsUI) {
            optionsUI->resume();
        }
    }
}

void Renderer::pumpGameplayOptions() {
    if (!gameplayOptionsUI) {
        return;
    }
    if (gameplayOptionsUI->consumeChanged()) {
        const GameplayOptionsUI::Settings& s = gameplayOptionsUI->settings();
        // Start from what is on disk so fields the panel does not own (the INI-only
        // bSaveOnInteriorExteriorSwitch) survive a change to the visible rows.
        GameplaySettings saved = settingsManager ? settingsManager->gameplaySettings()
                                                 : GameplaySettings{};
        saved.difficulty = s.difficulty;
        saved.generalSubtitles = s.generalSubtitles;
        saved.dialogueSubtitles = s.dialogueSubtitles;
        saved.crosshair = s.crosshair;
        saved.saveOnRest = s.saveOnRest;
        saved.saveOnWait = s.saveOnWait;
        saved.saveOnTravel = s.saveOnTravel;
        applyGameplaySettings(saved);
        if (settingsManager) {
            settingsManager->setGameplaySettings(saved);
        }
    }
    if (gameplayOptionsUI->shouldReturnToOptions()) {
        gameplayOptionsUI->resetReturnFlag();
        gameplayOptionsUI->close();
        if (optionsUI) {
            optionsUI->resume();
        }
    }
}

void Renderer::pumpVideoOptions() {
    if (!videoOptionsUI) {
        return;
    }
    // Values are kept in VideoOptionsUI; renderer-side consumers (resolution, LOD, shadows)
    // are not wired yet.
    videoOptionsUI->consumeChanged();

    // A resolution change pops the original resolution list panel on top.
    int selected = 0;
    if (videoDisplayUI && videoOptionsUI->consumeDisplayRequest(selected)) {
        videoDisplayUI->open(selected);
        return;
    }

    if (videoOptionsUI->shouldReturnToOptions()) {
        videoOptionsUI->resetReturnFlag();
        videoOptionsUI->close();
        if (optionsUI) {
            optionsUI->resume();
        }
    }
}

void Renderer::pumpVideoDisplay() {
    if (!videoDisplayUI) {
        return;
    }

    int committed = -1;
    if (videoDisplayUI->consumeCommit(committed)) {
        // FUN_005ddaa0 runs in this order: write the settings globals, close the
        // menu, raise the restart prompt (RE §36.5). Return and the mode already in
        // use commit nothing and only close the panel.
        videoDisplayUI->close();
        if (committed >= 0) {
            if (videoOptionsUI) {
                VideoOptionsUI::Settings s = videoOptionsUI->settings();
                s.resolution_index = committed;
                videoOptionsUI->setSettings(s);
            }
            applyResolutionSelection(committed);

            const char* const body_fallback =
                "You must exit and restart Oblivion for the new resolution to take effect.";
            const std::string body = localizationManager
                                         ? localizationManager->getGameSetting("sVideoChange", body_fallback)
                                         : std::string(body_fallback);
            const std::string ok = localizationManager
                                       ? localizationManager->getGameSetting("sOk", "Ok")
                                       : std::string("Ok");
            showMessage(body, {ok}, nullptr);
        }
        return;
    }

    if (videoDisplayUI->shouldReturn()) {
        videoDisplayUI->resetReturnFlag();
        videoDisplayUI->close();
    }
}

void Renderer::applyResolutionSelection(int index) {
    // FUN_00497c10 writes only the settings globals (0x00b06c5c / 0x00b06c64); the
    // pair actually used for the frame (0x00b06c4c / 0x00b06c50) is read once at
    // start-up. So the choice is persisted here and takes effect on the next
    // launch - which is exactly what the sVideoChange prompt tells the player.
    if (!settingsManager) {
        return;
    }
    VideoSettings saved = settingsManager->videoSettings();
    saved.resolution_index = index;
    settingsManager->setVideoSettings(saved);
    LOGI("Resolution committed: index %d (%s), applied on next start", index,
         display_modes::label(index).c_str());
}

void Renderer::pumpControlsOptions() {
    if (!controlsOptionsUI) {
        return;
    }
    // Camera sensitivity / invert Y / swap axes are kept in ControlsOptionsUI;
    // those consumers are not wired yet. The device selector is: index 1 is the
    // Phase 36 virtual controller overlay, while Touch Screen (0) and Gamepad
    // (2) leave it off and fall back to the legacy stick / a physical pad.
    if (controlsOptionsUI->consumeChanged()) {
        const bool wantVirtualController =
            controlsOptionsUI->settings().device_index == 1;
        if (wantVirtualController != virtualControllerEnabled) {
            setVirtualControllerEnabled(wantVirtualController);
        }
    }

    if (controlsOptionsUI->shouldReturnToOptions()) {
        controlsOptionsUI->resetReturnFlag();
        controlsOptionsUI->close();
        if (optionsUI) {
            optionsUI->resume();
        }
    }
}

void Renderer::loadUiFonts() {
    if (!textRenderer || uiFontsLoaded) {
        return;
    }
    uiFontsLoaded = true;
    // #313: sync startup only uploads the active title/menu face (Kingthings
    // Regular). The remaining faces are loaded in two capped deferred jobs so a
    // cold start does not spend ~0.7 s uploading five atlases inside
    // onSurfaceCreated.
    textRenderer->loadOblivionFont(FontType::KingthingsRegular);
    textRenderer->setActiveFont(FontType::KingthingsRegular);
}

void Renderer::loadRemainingUiFontsA() {
    if (!textRenderer) return;
    textRenderer->loadOblivionFont(FontType::Daedric);
    textRenderer->loadOblivionFont(FontType::KingthingsShadowed);
    textRenderer->setActiveFont(FontType::KingthingsRegular);
}

void Renderer::loadRemainingUiFontsB() {
    if (!textRenderer) return;
    textRenderer->loadOblivionFont(FontType::Handwritten);
    textRenderer->loadOblivionFont(FontType::TahomaBoldSmall);
    textRenderer->setActiveFont(FontType::KingthingsRegular);
}

void Renderer::openPauseMenu() {
    if (!uiPauseMenu) {
        return;
    }
    // Already open and not mid-close: leave the current state untouched.
    if (uiPauseMenu->isVisible() && !menuFade.isTransitioning(kPauseMenuFadeKey)) {
        return;
    }
    uiPauseMenu->open();
    menuFade.beginOpen(kPauseMenuFadeKey);
    LOGI("Pause menu: fade open (%.3f s)", menuFade.defaultDuration());
}

void Renderer::closePauseMenu(std::function<void()> onCloseComplete) {
    if (!uiPauseMenu || !uiPauseMenu->isVisible()) {
        if (onCloseComplete) {
            onCloseComplete();
        }
        return;
    }
    // The menu stays visible while it fades out; hiding it - and running the
    // pending action - happens when the fade completes (RE 48: the original
    // keeps the menu up until the node reaches progress 1.0).
    menuFade.beginClose(kPauseMenuFadeKey, menuFade.defaultDuration(),
                        [this, onCloseComplete = std::move(onCloseComplete)]() {
        if (uiPauseMenu) {
            uiPauseMenu->close();
        }
        LOGI("Pause menu: fade close complete");
        if (onCloseComplete) {
            onCloseComplete();
        }
    });
}

bool Renderer::pauseMenuInteractive() const {
    return uiPauseMenu && uiPauseMenu->isVisible() &&
           !menuFade.isTransitioning(kPauseMenuFadeKey);
}

void Renderer::pumpPauseMenu() {
    if (!uiPauseMenu || !uiPauseMenu->hasPendingSelection()) {
        return;
    }

    const UIPauseMenu::Item item = uiPauseMenu->consumeSelection();
    switch (item) {
        case UIPauseMenu::Item::RETURN:
            closePauseMenu();
            LOGI("Pause menu: Return to game");
            break;

        case UIPauseMenu::Item::SAVE:
        case UIPauseMenu::Item::LOAD:
            closePauseMenu();
            if (saveLoadUI) {
                // The pause menu comes back once SaveLoadUI closes.
                pauseMenuBehindSubmenu = true;
                saveLoadUI->open(item == UIPauseMenu::Item::SAVE ? SaveLoadUI::Mode::SAVE
                                                                : SaveLoadUI::Mode::LOAD);
                LOGI("Pause menu: opened SaveLoadUI (%s)",
                     item == UIPauseMenu::Item::SAVE ? "save" : "load");
            }
            break;

        case UIPauseMenu::Item::OPTIONS:
            closePauseMenu();
            if (optionsUI) {
                // open(true) keeps the "Paused" banner: OptionsMenu.user0 == 2.0f
                // is the original's "PauseMenu is behind me" flag (RE 30.4).
                pauseMenuBehindSubmenu = true;
                optionsUI->open(true);
                LOGI("Pause menu: opened OptionsUI in pause mode");
            }
            break;

        case UIPauseMenu::Item::QUIT:
            // Quit only lands once the fade-out has fully played (RE 48).
            closePauseMenu([this]() { quitFromPauseMenu = true; });
            LOGI("Pause menu: Quit requested");
            break;
    }
}

void Renderer::pumpMessageBox() {
    if (!uiMessageBox || !uiMessageBox->hasPendingSelection()) {
        return;
    }

    // Close before dispatching so an action that opens another message (for example
    // the fast-travel confirmation chain) is not immediately dismissed again.
    uiMessageBox->close();
    const int value = uiMessageBox->dispatchSelection();
    LOGI("MessageMenu: option %d selected", value);
}

void Renderer::showMessage(const std::string& body,
                           const std::vector<std::string>& optionLabels,
                           std::function<void(int)> callback) {
    if (!uiMessageBox) {
        return;
    }
    uiMessageBox->open(body, optionLabels, std::move(callback));
}

void Renderer::closeMessage() {
    if (uiMessageBox) {
        uiMessageBox->close();
    }
}

void Renderer::syncPauseMenuLifetime() {
    if (!uiPauseMenu || !pauseMenuBehindSubmenu) {
        return;
    }

    // Wait until the sub-menu opened from the pause menu - and any panel that
    // sub-menu spawned in turn - has fully closed before restoring the pause menu.
    const bool subMenuOpen =
        (optionsUI && optionsUI->isVisible()) ||
        (saveLoadUI && saveLoadUI->isVisible()) ||
        (gameplayOptionsUI && gameplayOptionsUI->isVisible()) ||
        (videoOptionsUI && videoOptionsUI->isVisible()) ||
        (videoDisplayUI && videoDisplayUI->isVisible()) ||
        (audioOptionsUI && audioOptionsUI->isVisible()) ||
        (controlsOptionsUI && controlsOptionsUI->isVisible()) ||
        (settingsUI && settingsUI->isVisible());
    if (subMenuOpen) {
        return;
    }

    pauseMenuBehindSubmenu = false;
    openPauseMenu();
    LOGI("Pause menu: restored after sub-menu");
}

// A dialog opened from the title menu (Load/Options and the Options sub-panels) is
// drawn on top of the title, but the title branch of onTouchEvent() hands the whole
// surface to TitleScreen while showTitleScreen is true. Those dialogs therefore never
// saw a tap and could only be dismissed with BACK: the LOAD GAME dialog stayed up and
// NEW never registered (#160).
//
// The call patterns mirror the in-game dispatch below - VideoDisplayMenu first
// because it sits on top of VideoOptions, then the slider sub-panels (they need
// MOVE/UP as well as DOWN), then settings/save-load/options on DOWN. It returns
// true when a dialog took the touch, so the caller can leave the title screen alone.
bool Renderer::dispatchTitleDialogTouch(float x, float y, int action) {
    const bool isDown = (action == 0 || action == 5);
    const bool isMove = (action == 2);
    const bool isUp = (action == 1 || action == 3 || action == 6);

    if (videoDisplayUI && videoDisplayUI->isVisible()) {
        if (isDown) {
            videoDisplayUI->onTouchDown(x, y);
            pumpVideoDisplay();
        }
        return true;
    }

    if (gameplayOptionsUI && gameplayOptionsUI->isVisible()) {
        if (isMove) {
            gameplayOptionsUI->onTouchMove(x);
        } else if (isUp) {
            gameplayOptionsUI->onTouchUp();
        } else if (isDown) {
            gameplayOptionsUI->onTouchDown(x, y);
        }
        pumpGameplayOptions();
        return true;
    }
    if (videoOptionsUI && videoOptionsUI->isVisible()) {
        if (isMove) {
            videoOptionsUI->onTouchMove(x);
        } else if (isUp) {
            videoOptionsUI->onTouchUp();
        } else if (isDown) {
            videoOptionsUI->onTouchDown(x, y);
        }
        pumpVideoOptions();
        return true;
    }
    if (controlsOptionsUI && controlsOptionsUI->isVisible()) {
        if (isMove) {
            controlsOptionsUI->onTouchMove(x);
        } else if (isUp) {
            controlsOptionsUI->onTouchUp();
        } else if (isDown) {
            controlsOptionsUI->onTouchDown(x, y);
        }
        pumpControlsOptions();
        return true;
    }
    if (audioOptionsUI && audioOptionsUI->isVisible()) {
        if (isMove) {
            audioOptionsUI->onTouchMove(x);
        } else if (isUp) {
            audioOptionsUI->onTouchUp();
        } else if (isDown) {
            audioOptionsUI->onTouchDown(x, y);
        }
        pumpAudioOptions();
        return true;
    }

    if (!isDown) {
        return false;
    }

    if (settingsUI && settingsUI->isVisible()) {
        settingsUI->onTouchEvent(x, y);
        if (settingsUI->shouldReturnToMenu()) {
            settingsUI->resetReturnFlag();
            settingsUI->toggle();
        }
        return true;
    }
    if (saveLoadUI && saveLoadUI->isVisible()) {
        saveLoadUI->onTouchEvent(x, y);
        if (saveLoadUI->shouldReturnToMenu()) {
            saveLoadUI->resetReturnFlag();
            saveLoadUI->close();
        }
        return true;
    }
    if (optionsUI && optionsUI->isVisible()) {
        optionsUI->onTouchEvent(x, y);
        handleOptionsCategoryRequest(optionsUI->consumeCategoryRequest());
        optionsUI->resetReturnFlag();
        return true;
    }
    return false;
}

bool Renderer::anyMenuOpen() const {
    // Aggregate of every modal panel. The original tracks this as the active
    // menu count (0x00b13978) plus the "menu displayed" flag (0x00b3a6d4);
    // both are non-zero exactly while one of these panels owns the screen.
    if (uiMessageBox && uiMessageBox->isVisible()) return true;
    if (optionsUI && optionsUI->isVisible()) return true;
    if (uiPauseMenu && uiPauseMenu->isVisible()) return true;
    if (audioOptionsUI && audioOptionsUI->isVisible()) return true;
    if (gameplayOptionsUI && gameplayOptionsUI->isVisible()) return true;
    if (videoOptionsUI && videoOptionsUI->isVisible()) return true;
    if (videoDisplayUI && videoDisplayUI->isVisible()) return true;
    if (controlsOptionsUI && controlsOptionsUI->isVisible()) return true;
    if (settingsUI && settingsUI->isVisible()) return true;
    if (isChargenUiActive()) return true;
    if (saveLoadUI && saveLoadUI->isVisible()) return true;
    if (questUI && questUI->getVisibility()) return true;
    if (questLogUI && questLogUI->isVisible()) return true;
    if (inventoryUI && inventoryUI->isVisible()) return true;
    if (uiInventoryPanel && uiInventoryPanel->isVisible()) return true;
    if (characterSheetUI && characterSheetUI->isVisible()) return true;
    if (mapUI && mapUI->isVisible()) return true;
    if (dialogueUI && dialogueUI->isVisible()) return true;
    if (bookReaderUI && bookReaderUI->isVisible()) return true;
    if (containerMenuUI && containerMenuUI->isVisible()) return true;
    if (shopUI && shopUI->isVisible()) return true;
    return false;
}

bool Renderer::handleBackKey() {
    if (!initialized) return false;
        // Priority: DebugMenu > GameConsole > Title > Launcher > Exit dialog

        // 0. MessageMenu (0x3e9) is modal and is drawn above every other overlay.
        if (uiMessageBox && uiMessageBox->isVisible()) {
            uiMessageBox->handleBack();
            pumpMessageBox();
            LOGI("handleBackKey: Closed MessageMenu");
            return true;
        }

        // 1. Close DebugMenu if open
        if (debugMenu && debugMenu->isVisible()) {
            debugMenu->toggle();
            LOGI("handleBackKey: Closed DebugMenu");
            return true;
        }

        // 2. Close GameConsole if open
        if (gameConsole && gameConsole->isVisible()) {
            gameConsole->toggle();
            LOGI("handleBackKey: Closed GameConsole");
            return true;
        }

        // 3. Close full-screen overlays before falling through to title/launcher
        if (saveLoadUI && saveLoadUI->isVisible()) {
            saveLoadUI->close();
            saveLoadUI->resetReturnFlag();
            LOGI("handleBackKey: Closed SaveLoadUI");
            return true;
        }
        if (gameplayOptionsUI && gameplayOptionsUI->isVisible()) {
            gameplayOptionsUI->handleBack();
            pumpGameplayOptions();
            LOGI("handleBackKey: Closed GameplayOptionsUI");
            return true;
        }
        if (videoDisplayUI && videoDisplayUI->isVisible()) {
            videoDisplayUI->handleBack();
            pumpVideoDisplay();
            LOGI("handleBackKey: Closed VideoDisplayUI");
            return true;
        }
        if (videoOptionsUI && videoOptionsUI->isVisible()) {
            videoOptionsUI->handleBack();
            pumpVideoOptions();
            LOGI("handleBackKey: Closed VideoOptionsUI");
            return true;
        }
        if (audioOptionsUI && audioOptionsUI->isVisible()) {
            audioOptionsUI->handleBack();
            pumpAudioOptions();
            LOGI("handleBackKey: Closed AudioOptionsUI");
            return true;
        }
        if (controlsOptionsUI && controlsOptionsUI->isVisible()) {
            controlsOptionsUI->handleBack();
            pumpControlsOptions();
            LOGI("handleBackKey: Closed ControlsOptionsUI");
            return true;
        }
        if (optionsUI && optionsUI->isVisible()) {
            optionsUI->handleBack();  // Return button
            LOGI("handleBackKey: Closed OptionsUI");
            return true;
        }
        if (uiPauseMenu && uiPauseMenu->isVisible()) {
            if (!pauseMenuInteractive()) {
                // RE 48: don't stack a close on top of a running fade.
                LOGI("handleBackKey: Pause menu fade in progress - consumed");
                return true;
            }
            uiPauseMenu->handleBack();  // pause_return_button
            pumpPauseMenu();
            LOGI("handleBackKey: Closed UIPauseMenu");
            return true;
        }
        if (settingsUI && settingsUI->isVisible()) {
            settingsUI->toggle();
            LOGI("handleBackKey: Closed SettingsUI");
            return true;
        }

        // 3a. The title screen owns BACK before any gameplay overlay. Several
        //     panels default to visible until first opened (an empty UIShop does
        //     too), so falling through to them first let an invisible menu eat
        //     the key and left the Credits overlay stuck on screen. Credits is
        //     dismissed through TitleScreen::onKeyPress(4), which Android's BACK
        //     key never reaches: it is not in MENU_KEY_CODES, so it only flows
        //     here through nativeOnBackKey.
        if (showTitleScreen) {
            if (titleScreen && titleScreen->getState() == TitleScreenState::CREDITS) {
                titleScreen->onKeyPress(4);  // state = MENU, logs "Credits dismissed"
                LOGI("handleBackKey: Closed Credits");
                return true;
            }
            LOGI("handleBackKey: On TitleScreen - not consuming, Activity will handle");
            return false;
        }

        // 3aa. Character creation mirrors its render gate. With the gameplay
        //      panels below genuinely hidden (an empty UIShop no longer counts
        //      as open), falling through during creation would reach the
        //      pause-menu/exit branches and change mid-flow behavior. The
        //      original RaceSexMenu back/cancel behavior is pending the RE
        //      ruling (#130), so consume the key without changing state.
        if (isChargenUiActive()) {
            LOGI("handleBackKey: Character creation - back consumed (cancel behavior pending RE #130)");
            return true;
        }

        // 3b. In-game overlays. In the original, ESC closes the topmost active
        //     menu (0x00b3a6d4 != 0); it never stacks a new menu on top of one.
        if (uiInventoryPanel && uiInventoryPanel->isVisible()) {
            uiInventoryPanel->setVisible(false);
            LOGI("handleBackKey: Closed InventoryPanel");
            return true;
        }
        if (characterSheetUI && characterSheetUI->isVisible()) {
            characterSheetUI->setVisible(false);
            LOGI("handleBackKey: Closed CharacterSheet");
            return true;
        }
        if (mapUI && mapUI->isVisible()) {
            mapUI->setVisible(false);
            LOGI("handleBackKey: Closed MapUI");
            return true;
        }
        if (containerMenuUI && containerMenuUI->isVisible()) {
            containerMenuUI->close();
            LOGI("handleBackKey: Closed ContainerMenu");
            return true;
        }
        if (shopUI && shopUI->isVisible()) {
            shopUI->closeShop();
            LOGI("handleBackKey: Closed ShopMenu");
            return true;
        }
        if (sleepWaitMenuUI && sleepWaitMenuUI->isVisible()) {
            sleepWaitMenuUI->handleBack();
            LOGI("handleBackKey: Closed SleepWaitMenu");
            return true;
        }
        if (levelUpMenuUI && levelUpMenuUI->isVisible()) {
            levelUpMenuUI->close();
            LOGI("handleBackKey: Closed LevelUpMenu");
            return true;
        }
        if (quickKeysMenuUI && quickKeysMenuUI->isVisible()) {
            quickKeysMenuUI->handleBack();
            LOGI("handleBackKey: Closed QuickKeysMenu");
            return true;
        }
        if (questLogUI && questLogUI->isVisible()) {
            questLogUI->setVisible(false);
            LOGI("handleBackKey: Closed UIQuestLog");
            return true;
        }
        if (questUI && questUI->getVisibility()) {
            questUI->toggle();
            LOGI("handleBackKey: Closed QuestUI");
            return true;
        }
        if (bookReaderUI && bookReaderUI->isVisible()) {
            closeBook();
            LOGI("handleBackKey: Closed BookReaderUI");
            return true;
        }
        if (dialogueUI && dialogueUI->isVisible()) {
            closeDialogue();
            LOGI("handleBackKey: Closed DialogueUI");
            return true;
        }

        // 4. Title screen back is handled in 3a above (the gameplay overlay
        //    checks in 3b must never run while the title screen is active).

        // 5. Launcher screen: handle sub-screens, then main goes to exit
        if (showLauncher && launcherScreen) {
            int launcherState = static_cast<int>(launcherScreen->getState());
            if (launcherState != 0) { // 0 = LauncherState::MAIN
                launcherScreen->onKeyPress(4); // BACK key
                LOGI("handleBackKey: Launcher sub-screen (state=%d), returning to main", launcherState);
                return true;
            }
            // On main launcher: don't consume - let Activity show exit dialog
            LOGI("handleBackKey: On Launcher main - not consuming, Activity will handle");
            return false;
        }

        // 6. In game: open the pause menu (original: ESC opens PauseMenu 0x3f5).
        //    Quitting to the launcher is now the pause menu's Quit item, so the
        //    destination is unchanged - it just costs one extra confirmation tap.
        if (uiPauseMenu) {
            openPauseMenu();
            LOGI("handleBackKey: Opened pause menu");
            return true;
        }

        LOGI("handleBackKey: In game - returning to launcher");
        returnToLauncherFromGame();
        return true;
    }

    void Renderer::returnToLauncherFromGame() {
        showLauncher = true;
        // Hide combat buttons
        if (joystick) { joystick->setVisible(false); }
        if (attackButton) { attackButton->setVisible(false); }
        if (blockButton) { blockButton->setVisible(false); }
        if (castSpellButton) { castSpellButton->setVisible(false); }
        for (auto& btn : quickSlotButtons) {
            if (btn) btn->setVisible(false);
        }
    }

    // Phase 65 / virtual controller: the in-game "activate" action. Walks
    // through the door nearest the player. maxDistance > 0 restricts the
    // search radius (returns false when no door lies within it); 0 keeps the
    // console's unrestricted behavior. The success report is the same string
    // the `usedoor` console command prints.
    bool Renderer::activateNearestDoor(float maxDistance, std::string& message) {
        if (!worldManager) { message = "World Manager not available"; return false; }
        auto* doorMgr = worldManager->getDoorManager();
        if (!doorMgr) { message = "Door Manager not available"; return false; }

        auto currentCell = worldManager->getCurrentCell();
        if (!currentCell) { message = "No current cell"; return false; }

        // Interior door positions are cell relative, so doors of different
        // interiors share a coordinate space. Restricting the search to the
        // current cell's FormID is what keeps the lookup unambiguous.
        const auto candidates = doorMgr->getDoorsInCell(currentCell->tesFormID);
        if (candidates.empty()) {
            message = "No doors registered in cell '" + currentCell->cellName + "'";
            return false;
        }

        const glm::vec3 playerPos = worldManager->getPlayerPosition();
        const float bestLimitSq = (maxDistance > 0.0f)
                                      ? maxDistance * maxDistance
                                      : std::numeric_limits<float>::max();
        const Door* door = nullptr;
        float bestSq = bestLimitSq;
        for (const Door* candidate : candidates) {
            if (!candidate) continue;
            const float sq = glm::dot(candidate->position - playerPos,
                                      candidate->position - playerPos);
            if (sq < bestSq) {
                bestSq = sq;
                door = candidate;
            }
        }
        if (!door) {
            message = (maxDistance > 0.0f) ? "No door within reach"
                                           : "No doors registered in this cell";
            return false;
        }

        const uint32_t doorId = door->doorId;
        const std::string name = door->name;
        const std::string destination = door->destinationCellName.empty()
                                            ? formIDToHex(door->destinationCell)
                                            : door->destinationCellName;
        if (!doorMgr->useDoor(doorId)) {
            message = "Door transition failed: " + name + " -> " + destination;
            return false;
        }

        // An interior destination places its geometry lazily on the first frame
        // after the switch, exactly as teleportinterior does; the player
        // controller has to be moved too, since it drives the camera.
        if (playerController) {
            playerController->setPosition(worldManager->getPlayerPosition());
        }
        auto landed = worldManager->getCurrentCell();
        const std::string landedName =
            landed ? (landed->cellName.empty() ? landed->editorID : landed->cellName)
                   : std::string("?");
        if (worldManager->isPlayerIndoors()) {
            const size_t placed = ensureInteriorObjectsPlaced();
            message = "Used door '" + name + "' -> " + landedName + " (interior, " +
                      std::to_string(placed) + " objects placed)";
        } else {
            message = "Used door '" + name + "' -> " + landedName + " (exterior)";
        }
        return true;
    }

    // Phase 69: the in-game "activate" action for containers. Mirrors
    // activateNearestDoor: walk the ESM reference list for the current cell,
    // keep the container REFR nearest the player, materialise it on first use
    // and hand it to the container menu. The REFR FormID is the persistence
    // identity because several instances can share one CONT base record.
    bool Renderer::activateNearestContainer(float maxDistance, std::string& message) {
        if (!worldManager || !assetManager || !objectPlacer) {
            message = "World not ready";
            return false;
        }
        auto cell = worldManager->getCurrentCell();
        if (!cell) { message = "No current cell"; return false; }
        if (!containerMenuUI) { message = "Container menu unavailable"; return false; }

        const auto& esmMgr = assetManager->getEsmManager();
        const glm::vec3 playerPos = worldManager->getPlayerPosition();
        const float bestLimitSq = (maxDistance > 0.0f)
                                      ? maxDistance * maxDistance
                                      : std::numeric_limits<float>::max();

        const oblivion::ReferenceData* best = nullptr;
        float bestSq = bestLimitSq;
        for (const auto& ref : esmMgr.getAllReferences()) {
            if (ref.cellFormID != cell->tesFormID) continue;
            if (ref.refType != 0) continue;  // objects only (REFR), not actors
            if (objectPlacer->resolveObjectType(ref.baseFormID, esmMgr) !=
                ObjectPlacer::ObjectType::CONTAINER) {
                continue;
            }
            // Interior ESM positions are Z-up; the engine world is Y-up.
            const glm::vec3 pos(ref.position.x, ref.position.z, ref.position.y);
            const float sq = glm::dot(pos - playerPos, pos - playerPos);
            if (sq < bestSq) {
                bestSq = sq;
                best = &ref;
            }
        }

        if (!best) { message = "No container within reach"; return false; }

        auto container = worldManager->getContainerByFormID(best->formID);
        if (!container) {
            auto worldObj = std::make_shared<WorldObject>();
            worldObj->objectId = best->formID;
            worldObj->objectName = objectPlacer->resolveObjectName(
                best->baseFormID, ObjectPlacer::ObjectType::CONTAINER, esmMgr);
            worldObj->modelPath = objectPlacer->resolveModelPath(
                best->baseFormID, ObjectPlacer::ObjectType::CONTAINER, esmMgr);
            worldObj->position = glm::vec3(best->position.x, best->position.z,
                                           best->position.y);
            worldObj->rotation = glm::vec3(best->rotation.x, best->rotation.z,
                                           best->rotation.y);
            worldObj->scale = best->scale > 0.0f ? best->scale : 1.0f;
            worldObj->isStatic = true;
            worldObj->isInteractable = true;

            container = std::make_shared<Container>(worldObj);
            container->setFormID(best->formID);  // REFR FormID = unique identity
            // Prefer the contents captured by the last load; fall back to the
            // ESM CONT record for containers the save did not cover.
            if (!saveManager || !saveManager->applyPendingContainerState(container)) {
                container->populateFromESM(esmMgr, best->baseFormID);
            }
            worldManager->registerContainer(container);
        }

        const std::string name = container->getWorldObject()
                                     ? container->getWorldObject()->objectName
                                     : std::string("Container");
        if (container->isLocked()) {
            message = "Locked: " + name;
            return true;
        }

        Player* player = playerController ? playerController->getPlayer().get() : nullptr;
        if (!player) { message = "Player unavailable"; return false; }

        Inventory* pack = inventoryManager ? inventoryManager->getPlayerInventory().get() : nullptr;
        if (!pack) { message = "Inventory unavailable"; return false; }

        containerMenuUI->open(container, pack);
        message = "Opened '" + name + "' (" +
                  std::to_string(container->getItemCount()) + " items)";
        return true;
    }

    bool Renderer::activateNearestMerchant(float maxDistance, std::string& message) {
        if (!worldManager || !assetManager) {
            message = "World not ready";
            return false;
        }
        if (!shopUI) { message = "Shop menu unavailable"; return false; }

        const auto& esmMgr = assetManager->getEsmManager();
        const glm::vec3 playerPos = worldManager->getPlayerPosition();
        const float bestLimitSq = (maxDistance > 0.0f)
                                      ? maxDistance * maxDistance
                                      : std::numeric_limits<float>::max();

        // Merchants are live actors, so they are looked up among the spawned
        // NPCs instead of the ESM REFR list: the spawned position is the one
        // the player actually sees rather than the raw placement record.
        std::shared_ptr<NPC> best;
        float bestSq = bestLimitSq;
        for (const auto& entry : collectSpawnedMerchants(worldManager.get(),
                                                        assetManager.get(), playerPos)) {
            if (entry.second >= bestSq) break;  // nearest first
            bestSq = entry.second;
            best = entry.first;
        }

        if (!best) { message = "No merchant within reach"; return false; }

        // The stock and purse live in the NPC_ record, so one shared Merchant
        // per FormID keeps trades within a session consistent.
        std::shared_ptr<Merchant> merchant;
        auto cached = merchantCache.find(best->formID);
        if (cached != merchantCache.end()) {
            merchant = cached->second;
        } else {
            merchant = game::buildMerchantFromNpc(esmMgr, best->formID);
            if (!merchant) { message = "Merchant data unavailable"; return false; }
            merchantCache.emplace(best->formID, merchant);
            // Replace the ESM-derived purse and stock when the last load had a
            // record for this merchant. No-op for merchants never saved.
            if (saveManager) saveManager->applyPendingMerchantState(merchant);
        }

        Player* player = playerController ? playerController->getPlayer().get() : nullptr;
        if (!player) { message = "Player unavailable"; return false; }

        Inventory* pack = inventoryManager ? inventoryManager->getPlayerInventory().get() : nullptr;
        if (!pack) { message = "Inventory unavailable"; return false; }

        const std::string name = merchant->getShopName();
        shopUI->setTitle(name);
        shopUI->openShop(merchant, player, pack);
        message = "Trading with '" + name + "' (" +
                  std::to_string(merchant->getInventory().size()) + " items)";
        return true;
    }

    void Renderer::toggleNpcDebugVisualizer() {
    if (npcDebugVisualizer) {
        npcDebugVisualizer->toggle();
        LOGI("NPC Debug Visualizer %s", npcDebugVisualizer->isVisible() ? "enabled" : "disabled");
    }
}

void Renderer::toggleWorldDebugInfo() {
    if (worldDebugInfo) {
        worldDebugInfo->toggle();
        LOGI("World Debug Info %s", worldDebugInfo->isVisible() ? "enabled" : "disabled");
    }
}

void Renderer::togglePerformanceGraph() {
    if (performanceGraph) {
        performanceGraph->toggle();
        LOGI("Performance Graph %s", performanceGraph->isVisible() ? "enabled" : "disabled");
    }
}

void Renderer::toggleAllDebugSystems() {
    toggleGameConsole();
    toggleNpcDebugVisualizer();
    toggleWorldDebugInfo();
    togglePerformanceGraph();
}

void Renderer::debugHudNextPage() {
    if (debugHUD) debugHUD->nextPage();
}

void Renderer::debugHudPrevPage() {
    if (debugHUD) debugHUD->prevPage();
}

bool Renderer::loadGameState(const std::string& slotName) {
    if (!saveManager) {
        LOGE("SaveManager not initialized");
        return false;
    }

    GameState state;
    bool success = saveManager->loadGameLegacy(slotName, state);

    if (!success) {
        LOGE("Failed to load game from slot: %s", slotName.c_str());
        return false;
    }

    // Restore NPC states
    if (worldManager && !state.npcStates.empty()) {
        NpcManager* npcMgr = worldManager->getNpcManager();
        if (npcMgr) {
            for (const auto& [npcId, positionStatus] : state.npcStates) {
                auto npc = npcMgr->getNPC(npcId);
                if (npc) {
                    npc->position = positionStatus.first;
                    npc->status = positionStatus.second;
                }
            }
        }
    }

    // BUG FIX: Restore player position from save state
    if (worldManager && playerController) {
        playerController->setPosition(state.playerPosition);
        LOGI("Player position restored to (%.1f, %.1f, %.1f)",
             state.playerPosition.x, state.playerPosition.y, state.playerPosition.z);
    }

    // Restore quest states
    if (questManager && !state.questStates.empty()) {
        for (const auto& [questId, questState] : state.questStates) {
            auto quest = questManager->getQuest(questId);
            if (quest) {
                quest->state = static_cast<QuestState>(questState);
            }
        }
    }

    LOGI("Game loaded from slot: %s", slotName.c_str());
    return true;
}

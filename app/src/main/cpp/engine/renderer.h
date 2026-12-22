#pragma once

#include <memory>
#include <array>
#include <chrono>
#include <atomic>
#include <unordered_map>
#include <android/log.h>
#include <android/asset_manager.h>
#include <GLES3/gl3.h>
#include "camera.h"
#include "async_task_manager.h"
#include "../ui/title_screen.h"
#include "../ui/launcher_screen.h"
#include "../ui/loading_screen.h"
#include "../ui/quest_ui.h"
#include "../ui/ui_quest_log.h"
#include "../ui/ui_toast.h"
#include "../ui/text_renderer.h"
#include "../ui/debug_hud.h"
#include "../system/debug_system.h"
#include "../ui/settings_ui.h"
#include "../ui/save_load_ui.h"
#include "../ui/options_ui.h"
#include "../ui/audio_options_ui.h"
#include "../ui/gameplay_options_ui.h"
#include "../ui/video_options_ui.h"
#include "../ui/video_display_ui.h"
#include "../ui/controls_options_ui.h"
#include "../ui/ui_pause_menu.h"
#include "../ui/race_sex_panel.h"
#include "../ui/menu_fade_system.h"
#include "../ui/ui_message_box.h"
#include "../ui/game_console.h"
#include "../ui/debug_menu.h"
#include "../ui/npc_debug_visualizer.h"
#include "../ui/world_debug_info.h"
#include "../ui/performance_graph.h"
#include "../game/quest_manager.h"
#include "../quest/quest_flow_controller.h"
#include "../game/npc_manager.h"
#include "../system/settings_manager.h"
#include "../game/combat_manager.h"
#include "../game/spell_manager.h"
#include "../game/navmesh_manager.h"
#include "../game/ai_scheduler.h"
#include "../game/player_controller.h"
#include "../game/dialogue.h"
#include "../dialogue/voice_sound_db.h"
#include "../game/book_reader.h"
#include "../quest/quest_flow_controller.h"
#include "../game/inventory_manager.h"
#include "../game/alchemy_system.h"
#include "../game/enchanting_system.h"
#include "../ui/inventory_ui.h"
#include "../ui/ui_inventory_panel.h"
#include "../ui/ui_character_sheet.h"
#include "../world/world_manager.h"
#include "../world/object_placer.h"
#include "../world/world_entity.h"
#include "../localization/localization_manager.h"
#include "../profiling/performance_monitor.h"
#include "../physics/physics_manager.h"
#include "../save_system/save_manager.h"
#include "../assets/asset_manager.h"
#include "graphics/retro_filter.h"
#include "surface_rebuild_scheduler.h"
#include "../ui/ui_system.h"
#include "../ui/ui_joystick.h"
#include "../ui/ui_button.h"
#include "../ui/ui_map_panel.h"
#include "../ui/ui_floating_text.h"
#include "../ui/spell_selection_panel.h"
#include "../ui/responsive_ui_manager.h"
#include "../ui/virtual_controller.h"
#include "../ui/hud_renderer.h"
#include "../ui/ui_hud_compass.h"
#include "../ui/ui_hud_status_display.h"
#include "../ui/crosshair.h"
#include "../ui/ui_target_info.h"
#include "../ui/ui_active_effects.h"
#include "../ui/ui_dialogue.h"
#include "../ui/ui_book_reader.h"
#include "../ui/ui_container_menu.h"
#include "../ui/ui_shop.h"
#include "../ui/ui_sleep_wait_menu.h"
#include "../ui/ui_level_up_menu.h"
#include "../ui/ui_quick_keys_menu.h"
#include "../ui/fast_travel_controller.h"
#include "../ui/ui_character_creation.h"
#include "../ui/subtitle_system.h"
#include "../animation/animation_subscriber.h"
#include "../audio/audio_subscriber.h"
#include "../character/face_expression_system.h"
#include "../character/facegen_chargen.h"
#include "../character/lip_sync_decoder.h"
#include "../map/map_system.h"
#include "../inventory/inventory_grid.h"
#include "../inventory/equipment_manager.h"
#include "../game/equipment_effect_system.h"
#include "../game/crime_reputation_system.h"
#include "sky_weather_system.h"

#ifdef AUDIO_SYSTEM_ENABLED
#include "../audio/audio_manager.h"
#include "../script/script_manager.h"
#endif

#undef LOG_TAG
#undef LOGD
#undef LOGI
#undef LOGW
#undef LOGE

#define LOG_TAG "Renderer"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Global AssetManager (defined in jni_bridge.cpp)
extern AAssetManager* g_assetManager;

// Game data path registered by the Java side (defined in jni_bridge.cpp).
// The Java side registers this before Renderer::init() so that BSA archives and
// ESM data are loaded before the world is built from them.
extern std::string g_pendingDataPath;

// Forward declarations
class ProfilerDashboard;
class LoadingScreen;
class DebugDraw;

class Renderer {
private:
    // UI Systems
    std::unique_ptr<LauncherScreen> launcherScreen;
    std::unique_ptr<TitleScreen> titleScreen;
        std::unique_ptr<LoadingScreen> loadingScreen;
    std::unique_ptr<QuestUI> questUI;
    // v1022: journal panel (map_menu log page equivalent) and HUD toast.
    std::shared_ptr<UIQuestLog> questLogUI;
    std::unique_ptr<UIToast> uiToast;
    std::unique_ptr<InventoryUI> inventoryUI;
    std::unique_ptr<TextRenderer> textRenderer;
    // Spec-faithful RaceSexMenu (docs/chargen_ui_spec.md) reconstruction. Declared
    // right after textRenderer so it is destroyed BEFORE textRenderer: its
    // setOnDone callback binds Renderer's `this` and its widgets borrow the
    // TextRenderer, so Renderer (and textRenderer) must outlive it.
    // shared_ptr（unique_ptr ではない）: UIComponent::addChild は
    // child->setParent(shared_from_this()) を呼ぶため、enable_shared_from_this を
    // 持つ型は shared_ptr で所有しないと std::bad_weak_ptr を投げる。実機で
    // New Game が SIGABRT した原因（2026-11-23・tombstone_24・ai-todo #178）。
    // parent 側は weak_ptr なので循環参照にはならない（ui_component.h:234）。
    std::shared_ptr<RaceSexPanel> raceSexPanel;
    std::unique_ptr<DebugHUD> debugHUD;
    std::unique_ptr<SettingsUI> settingsUI;
    std::unique_ptr<SaveLoadUI> saveLoadUI;
    std::unique_ptr<OptionsUI> optionsUI;
    std::unique_ptr<AudioOptionsUI> audioOptionsUI;
    std::unique_ptr<GameplayOptionsUI> gameplayOptionsUI;
    std::unique_ptr<VideoOptionsUI> videoOptionsUI;
    std::unique_ptr<VideoDisplayUI> videoDisplayUI;
    std::unique_ptr<ControlsOptionsUI> controlsOptionsUI;
    std::unique_ptr<UIPauseMenu> uiPauseMenu;
    // RE 48: per-menu open/close fade nodes (original MenuManager+0x130 list).
    MenuFadeSystem menuFade;
    std::unique_ptr<UIMessageBox> uiMessageBox;
    std::unique_ptr<GameConsole> gameConsole;
    std::unique_ptr<DebugMenu> debugMenu;
    std::unique_ptr<NpcDebugVisualizer> npcDebugVisualizer;
    std::unique_ptr<WorldDebugInfo> worldDebugInfo;
    std::unique_ptr<PerformanceGraph> performanceGraph;
    std::unique_ptr<DebugDraw> debugDraw;
    std::unique_ptr<ProfilerDashboard> profilerDashboard;

    // Settings
    std::unique_ptr<SettingsManager> settingsManager;

    // Asset System
    std::unique_ptr<AssetManager> assetManager;

    // Game Systems
    std::unique_ptr<LocalizationManager> localizationManager;
    std::unique_ptr<NpcManager> npcManager;
    std::unique_ptr<WorldManager> worldManager;
    // Phase 66 P20: resolves interior REFR records into WorldObjects. Kept here
    // rather than inside WorldManager so the world layer stays ESM agnostic.
    std::unique_ptr<ObjectPlacer> objectPlacer;
    std::unique_ptr<QuestManager> questManager;
    std::unique_ptr<QuestFlowController> questFlowController;
    std::unique_ptr<CombatManager> combatManager;
    std::unique_ptr<SpellManager> spellManager;
    std::unique_ptr<oblivion::NavMeshManager> navMeshManager;
    std::unique_ptr<ai::AIScheduler> aiScheduler;
    std::unique_ptr<PlayerController> playerController;
    std::unique_ptr<InventoryManager> inventoryManager;
    std::unique_ptr<DialogueManager> dialogueManager;
    // In-game voice line index built from the BSA voice archives.
        std::unique_ptr<VoiceSoundDatabase> voiceSoundDatabase;
    std::unique_ptr<oblivion::BookReader> bookReader;
    std::unique_ptr<oblivion::AlchemySystem> alchemySystem;
    std::unique_ptr<game::EnchantingSystem> enchantingSystem;

    // Profiling
    std::unique_ptr<PerformanceMonitor> performanceMonitor;

    // Save System
    std::unique_ptr<SaveManager> saveManager;

    // Phase 9: UI Framework System
    std::unique_ptr<UISystem> uiSystem;
    std::shared_ptr<UIJoystick> joystick;

    // Virtual Controller (multi-touch gamepad overlay)
    std::shared_ptr<VirtualController> virtualController;
    bool virtualControllerEnabled = true;
    // Previous frame's virtual-controller buttons, for one-shot edge detection
    // in the per-frame input feed.
    std::bitset<12> vcPrevButtons;

    // HUD System
    std::unique_ptr<HUDRenderer> hudRenderer;
    std::unique_ptr<UIHudCompass> hudCompass;
    std::unique_ptr<UIHudStatusDisplay> hudStatusDisplay;
    std::unique_ptr<Crosshair> crosshair;
    std::unique_ptr<UITargetInfo> targetInfo;
    std::unique_ptr<UIActiveEffects> activeEffects;
    std::unique_ptr<UIDialogue> dialogueUI;
    std::unique_ptr<UIBookReader> bookReaderUI;
    std::unique_ptr<UIContainerMenu> containerMenuUI;
    std::unique_ptr<UIShop> shopUI;
    // Phase 68: a merchant is rebuilt from its NPC_ CNTO list on demand, so the
    // purse and the shelf would reset every time the shop is reopened unless the
    // built instance is kept. One entry per merchant NPC_ base FormID.
    std::unordered_map<uint32_t, std::shared_ptr<Merchant>> merchantCache;
    std::unique_ptr<UISleepWaitMenu> sleepWaitMenuUI;
    std::unique_ptr<UILevelUpMenu> levelUpMenuUI;
    std::unique_ptr<UIQuickKeysMenu> quickKeysMenuUI;
    std::unique_ptr<FastTravelController> fastTravelController;
    std::unique_ptr<UICharacterCreation> characterCreationUI;
    // Which chargen UI owns the screen. One enum (not two bools) so the legacy
    // panel and RaceSexPanel can never both be "active" — the gates below all go
    // through the helpers so a divergence is a compile-time, not a behavioural,
    // problem. None = chargen closed.
    enum class ChargenUi { None, Legacy, Panel };
    ChargenUi chargenUi_ = ChargenUi::None;
    // All gates go through these so a divergence between them is impossible;
    // Panel and Legacy are mutually exclusive by construction.
    bool isChargenUiActive() const { return chargenUi_ != ChargenUi::None; }
    bool isLegacyChargenActive() const {
        return chargenUi_ == ChargenUi::Legacy && characterCreationUI &&
               characterCreationUI->isVisible();
    }
    bool isPanelChargenActive() const {
        return chargenUi_ == ChargenUi::Panel && raceSexPanel && raceSexPanel->isVisible();
    }
    // Switch the active chargen UI (creates + instantiates RaceSexPanel on first
    // Panel use). Defined in renderer.cpp because it needs the complete types.
    void setChargenUi(ChargenUi ui);
    bool hudVisible = true;
    // bCrossHair: when off, the crosshair is not drawn (also hidden behind menus).
    bool crosshairEnabled = true;
    // bGeneralSubtitles: when off, spoken dialogue lines are not shown as subtitles.
    bool subtitlesEnabled_ = true;
    // bDialogueSubtitles: when off, dialogue-response subtitles are not shown.
    // RE_EXE_REPORT 47.3 gates the dialogue/message UI elements with this flag
    // while 47.4 gates subtitle emission with bGeneralSubtitles; the port emits
    // subtitles from a single path, so both gates apply there.
    bool dialogueSubtitlesEnabled_ = true;

        // Lip-sync playback (Phase 65): face morph weights driven by .lip data.
        facegen::FaceExpressionSystem faceExpressionSystem_;
        uint32_t lipSpeakerNpcFormID_ = 0;
    
    // Responsive UI Manager
    std::unique_ptr<ResponsiveUIManager> responsiveUIManager;

    // Combat UI buttons (right side of screen)
    std::shared_ptr<UIButton> attackButton;
    std::shared_ptr<UIButton> blockButton;
    std::shared_ptr<UIButton> castSpellButton;

    // Floating combat text
    std::unique_ptr<UIFloatingText> floatingText;

    // Spoken-dialogue subtitles (HUDSubtitleMenu)
    std::unique_ptr<SubtitleSystem> subtitles;

    // Animation subscriber for NPC animations
    std::unique_ptr<animation::AnimationSubscriber> animSubscriber;

    // Spell selection panel
    std::shared_ptr<SpellSelectionPanel> spellSelectionPanel;
    std::shared_ptr<Spell> selectedSpell;

    // Quick-slot spell buttons (4 slots at bottom-left)
    static constexpr int QUICK_SLOT_COUNT = 4;
    std::array<std::shared_ptr<UIButton>, QUICK_SLOT_COUNT> quickSlotButtons = {};
    int pendingAssignSlot = -1; // >=0 when next spell selection assigns to this slot

    // Audio subscriber for combat sound effects
    std::unique_ptr<audio::AudioSubscriber> audioSubscriber;

    // Phase 9.1: Map System
    std::unique_ptr<map::MapSystem> mapSystem;
    ui::MapUI* mapUI = nullptr;

    // Phase 9.2: Inventory System
    std::unique_ptr<inventory::InventoryGrid> inventoryGrid;
    std::unique_ptr<inventory::EquipmentManager> equipmentManager;
    std::unique_ptr<EquipmentEffectSystem> equipmentEffectSystem;
    ui::UIInventoryPanel* uiInventoryPanel = nullptr;

    // Character sheet (#127): the Attributes/Skills/Effects panel that shows the
    // live player state. `characterSheetStatus_` is the snapshot the sheet reads;
    // it is refreshed from the Player every time the panel opens.
    UICharacterSheet* characterSheetUI = nullptr;
    CharacterStatus characterSheetStatus_;

    // Phase 31: World Entity System
    std::unique_ptr<WorldLoader> worldLoader;

    // Camera
    std::unique_ptr<Camera> camera;
    std::vector<WorldEntity> worldEntities;

    // Imperial Weave: thin integration layer
    bool imperialWeaveInitialized = false;

    // Audio System
#ifdef AUDIO_SYSTEM_ENABLED
    std::unique_ptr<AudioManager> audioManager;
    std::unique_ptr<oblivion::script::ScriptManager> scriptManager;

    // Area/combat-driven BGM state (Phase 66)
    std::string currentBgmCategory;     // "explore" | "dungeon" | "town" | "battle"
    bool wasInCombat = false;
    std::string lastBgmCellName;
    void updateAreaBgm();
    std::string pickRandomBgmTrack(const std::string& category);
#endif

    // Retro Filter (Post-Processing)
    std::unique_ptr<RetroFilter> retroFilter;
    RetroFilter::Settings retroSettings;

    // Phase 47: Sky & Weather System
    engine::SkyWeatherSystem* skyWeatherSystem = nullptr;

    // State
    bool showLauncher;
    bool showTitleScreen;
    bool shouldExit;
    // Pause menu: true while a sub-menu (Options / Save / Load) was opened from
    // it and the pause menu should reappear once that sub-menu closes.
    bool pauseMenuBehindSubmenu = false;
    // Set when the pause menu's Quit item was chosen; consumed by the frame loop,
    // which returns to the launcher exactly like the in-game back key used to.
    bool quitFromPauseMenu = false;
    // #313: surface (re)configuration is staged. The synchronous callback keeps
    // viewport + RetroFilter FBO/RBO regeneration; the deferred GL caches
    // (shaders, landscape textures, dense terrain LRU/expansion) are queued in
    // resize() and advanced with per-frame caps at the top of render().
    engine::SurfaceRebuildScheduler surfaceRebuild_;
    std::vector<uint32_t> deferredLandscapeTextureIds_;
    std::vector<std::shared_ptr<Cell>> deferredTerrainCells_;
    bool deferredUiLayoutPending_ = false;
    unsigned int deferredUiLayoutWidth_ = 0;
    unsigned int deferredUiLayoutHeight_ = 0;
    // #313: deferred startup jobs after initSync(). One job per rendered frame.
    struct DeferredInitJob {
        std::string name;
        std::function<bool()> run;
    };
    std::vector<DeferredInitJob> deferredInitJobs_;
    size_t deferredInitNext_ = 0;
    int deferredInitFrames_ = 0;
    bool syncInitialized_ = false;
    bool deferredInitFirstFrameSkipped_ = false;
    bool deferredInitFailed_ = false;
    bool destructorCleanupSuppressed_ = false;
    bool contextSwitchCleanupMode_ = false;
    bool cjkFontsLoadedSync_ = false;
    bool startupLauncherAutoSkipChecked_ = false;
    bool startupLauncherPathHasEsm_ = false;
    bool initialized = false;  // Track if initialization succeeded (all deferred jobs done)
    std::atomic<bool> scenarioBuilt{false};  // True once the world scenario has been built (ESM or fallback)
    // Written by the async ESM parse worker, read by the render thread each frame.
    std::atomic<bool> gameDataLoadAttempted{false};  // True once BSA/ESM loading has been attempted
    // loadBSAArchives() is reachable from init() and from nativeSetDataPath(),
    // both of which run on the GL thread (onSurfaceCreated); these are atomic as
    // cheap insurance against a future caller from another thread.
    // True once the BSA scan has run, even when it found no archive, so a retry
    // does not re-open all 22 archives.
    std::atomic<bool> archivesLoaded{false};
    // True only once Oblivion.esm has been extracted (the data that matters).
    // maybeRetryGameDataLoad() gates on this, so an empty data dir keeps retrying.
    std::atomic<bool> gameDataLoaded_{false};
    // True while an async ESM parse is running. gameDataLoaded_ only flips after
    // the parse succeeds (#186), so without this a 1 Hz retry would start another
    // 277 MB extraction+parse while the first one is still running.
    std::atomic<bool> esmParseInFlight_{false};
    // True while loadBSAArchives() is running. Both callers (init() and
    // nativeSetDataPath()) run on the GL thread via onSurfaceCreated, so this is
    // not concurrent in practice; it is cheap insurance against a future caller
    // from another thread and keeps a re-entrant call from loading twice (#161).
    std::atomic<bool> archivesLoading_{false};
    bool asyncTasksReady = false;  // True once asyncTaskMgr_ has live worker threads
    bool scenarioBuildDeferred = false;  // True while the world build waits on game data
    // Set when loadBSAArchives() cannot find the game data (no archive / no
    // Oblivion.esm), so the chargen path can say the race list is empty for a
    // reason instead of silently writing raceFormID=0 (#161).
    std::atomic<bool> gameDataMissing_{false};
    // Throttles maybeRetryGameDataLoad() so a frame cannot spin on it.
    std::chrono::steady_clock::time_point lastGameDataRetry_{};
    // Bounds the retry so a machine with no game data does not log/IO at 1 Hz
    // forever. Reset when a load finally succeeds.
    int gameDataRetryCount_ = 0;
    // Declared after assetManager so that its destructor (which joins the workers)
    // runs before the AssetManager the ESM parse writes into.
    AsyncTaskManager asyncTaskMgr_;
    unsigned int screenWidth;
    unsigned int screenHeight;
    float viewWidth = 0.0f;
    float viewHeight = 0.0f;
    float uiScale = 1.0f;  // UI scale factor based on aspect ratio

    // Frame Rate Control
    int targetFPS;
    float frameTimeThreshold;  // Milliseconds per frame (1000/fps)
    std::chrono::high_resolution_clock::time_point lastFrameTime;

public:
    Renderer();
    ~Renderer();

    bool init(unsigned int width, unsigned int height);
    // #313: two-phase startup. initSync() runs only the synchronous essentials
    // (localization core/settings/text core/UI framework/managers/launcher/title,
    // RetroFilter FBO/RBO+shaders, essential render shaders); the remaining
    // asset/UI/audio/map/BSA work is queued and advanced one job per frame.
    bool initSync(unsigned int width, unsigned int height);
    bool isFullyInitialized() const { return initialized; }
    // #313: an old Renderer whose async ESM parse is still running cannot be
    // destroyed (the worker writes its AssetManager/ESM manager and flags), but
    // its GL resources were already cleaned synchronously for the new context.
    bool isReadyForDeferredDelete();
    // Synchronous part of old-context teardown: frees GL-owned UI/static
    // resources with guards but leaves heavy CPU teardown (world cells, BSA
    // file closes) to the deferred destructor on a background thread.
    void cleanupForContextSwitch();
    void suppressDestructorCleanup() { destructorCleanupSuppressed_ = true; }
    void render(float deltaTime);
    void cleanup();
    void onTrimMemory(int level);
    void resize(unsigned int width, unsigned int height);

    // Getters
    AssetManager* getAssetManager() { return assetManager.get(); }
    LocalizationManager* getLocalizationManager() { return localizationManager.get(); }
    NpcManager* getNpcManager() { return npcManager.get(); }
    QuestManager* getQuestManager() { return questManager.get(); }
    CombatManager* getCombatManager() { return combatManager.get(); }
    SpellManager* getSpellManager() { return spellManager.get(); }
    oblivion::NavMeshManager* getNavMeshManager() { return navMeshManager.get(); }
    ai::AIScheduler* getAIScheduler() { return aiScheduler.get(); }
    WorldManager* getWorldManager() { return worldManager.get(); }
    LauncherScreen* getLauncherScreen() { return launcherScreen.get(); }
    TitleScreen* getTitleScreen() { return titleScreen.get(); }
        LoadingScreen* getLoadingScreen() { return loadingScreen.get(); }
    QuestUI* getQuestUI() { return questUI.get(); }
    UIQuestLog* getQuestLogUI() { return questLogUI.get(); }
    TextRenderer* getTextRenderer() { return textRenderer.get(); }
    DebugHUD* getDebugHUD() { return debugHUD.get(); }
    SettingsUI* getSettingsUI() { return settingsUI.get(); }
    GameConsole* getGameConsole() { return gameConsole.get(); }
    DebugMenu* getDebugMenu() { return debugMenu.get(); }
    NpcDebugVisualizer* getNpcDebugVisualizer() { return npcDebugVisualizer.get(); }
    WorldDebugInfo* getWorldDebugInfo() { return worldDebugInfo.get(); }
    PerformanceGraph* getPerformanceGraph() { return performanceGraph.get(); }
    DebugDraw* getDebugDraw() { return debugDraw.get(); }
    SaveLoadUI* getSaveLoadUI() { return saveLoadUI.get(); }
    SettingsManager* getSettingsManager() { return settingsManager.get(); }
    PerformanceMonitor* getPerformanceMonitor() { return performanceMonitor.get(); }
    PlayerController* getPlayerController() { return playerController.get(); }
    InventoryManager* getInventoryManager() { return inventoryManager.get(); }
    DialogueManager* getDialogueManager() { return dialogueManager.get(); }
    oblivion::BookReader* getBookReader() { return bookReader.get(); }
    QuestFlowController* getQuestFlowController() { return questFlowController.get(); }
    InventoryUI* getInventoryUI() { return inventoryUI.get(); }

#ifdef AUDIO_SYSTEM_ENABLED
    AudioManager* getAudioManager() { return audioManager.get(); }
#endif

    // Phase 47: Weather control
    engine::SkyWeatherSystem* getSkyWeatherSystem() { return skyWeatherSystem; }
    void setWeather(int type, float duration = 30.0f) {
        if (skyWeatherSystem) {
            skyWeatherSystem->setWeather(
                static_cast<engine::WeatherType>(type), duration);
        }
    }

    unsigned int getScreenWidth() const { return screenWidth; }
    unsigned int getScreenHeight() const { return screenHeight; }

    // View (physical) dimensions for touch coordinate conversion
    void setViewSize(float w, float h) { viewWidth = w; viewHeight = h; }
    float getViewWidth() const { return viewWidth; }
    float getViewHeight() const { return viewHeight; }

    bool isLauncherActive() const { return showLauncher; }
    bool isTitleScreenActive() const { return showTitleScreen; }
    bool isExitRequested() const { return shouldExit; }
    UISystem* getUISystem() { return uiSystem.get(); }

    // Loading screen convenience
    void showLoadingScreen(const std::string& message = "Loading") {
        if (loadingScreen) loadingScreen->show(message);
    }
    void hideLoadingScreen() {
        if (loadingScreen) loadingScreen->hide();
    }
    void setLoadingProgress(float p) {
        if (loadingScreen) loadingScreen->setProgress(p);
    }
    void setLoadingMessage(const std::string& msg) {
        if (loadingScreen) loadingScreen->setMessage(msg);
    }

    // Phase 9.1: Map System
    map::MapSystem* getMapSystem() { return mapSystem.get(); }
    void toggleMap();
    bool isMapVisible() const { return mapUI && mapUI->isVisible(); }

    // Phase 9.2: Inventory System
    inventory::InventoryGrid* getInventoryGrid() { return inventoryGrid.get(); }
    inventory::EquipmentManager* getEquipmentManager() { return equipmentManager.get(); }
    EquipmentEffectSystem* getEquipmentEffectSystem() { return equipmentEffectSystem.get(); }
    void toggleInventory();
    bool isInventoryVisible() const { return uiInventoryPanel && uiInventoryPanel->isVisible(); }

    // Character sheet (#127): opened with `openmenu stats` (console / debug menu).
    void toggleCharacterSheet();
    bool isCharacterSheetVisible() const { return characterSheetUI && characterSheetUI->isVisible(); }

    // Virtual Controller
    VirtualController* getVirtualController() { return virtualController.get(); }
    void toggleVirtualController();
    void setVirtualControllerEnabled(bool enabled);
    bool isVirtualControllerEnabled() const { return virtualControllerEnabled; }

    // True while any full-screen menu owns the input focus. Mirrors the
    // original's "menu is displayed" gate (0x00b3a6d4 != 0): world/camera input,
    // physics and AI updates are suppressed while it is true.
    bool anyMenuOpen() const;
    // Routes a touch to a dialog that the title menu opened (Load/Options and the
    // Options sub-panels) before the title screen takes the surface (#160).
    bool dispatchTitleDialogTouch(float x, float y, int action);

    // MessageMenu (0x3e9): modal message panel built from the original
    // message_menu.xml. Empty text falls back to sDefaultMessage and an empty option
    // list to a single sOk button; the callback receives the activated option's index
    // (0 = sYes, 1 = sNo), matching the original button array order.
    void showMessage(const std::string& text,
                     const std::vector<std::string>& optionLabels = {},
                     std::function<void(int)> callback = nullptr);
    void closeMessage();
    bool isMessageBoxVisible() const { return uiMessageBox && uiMessageBox->isVisible(); }

    // HUD System
    HUDRenderer* getHUDRenderer() { return hudRenderer.get(); }
    UIHudCompass* getHUDCompass() { return hudCompass.get(); }
    UIHudStatusDisplay* getHUDStatusDisplay() { return hudStatusDisplay.get(); }
    Crosshair* getCrosshair() { return crosshair.get(); }
    UITargetInfo* getTargetInfo() { return targetInfo.get(); }
    UIActiveEffects* getActiveEffects() { return activeEffects.get(); }
    void toggleHUD();
    bool isHUDVisible() const { return hudVisible; }

    // Debug System Toggles
    void toggleGameConsole();
    void toggleDebugMenu();
    bool isDebugMenuVisible() const;
    void startGame();  // Skip launcher/title and start game world directly
        bool handleBackKey();  // Handle Android back button, returns true if consumed
    // Returns true when the Options menu consumed the key (title screen must not see it).
    bool handleOptionsKey(int keyCode);

    // NAME-tab keyboard ownership, polled by the Android input bridge so the
    // soft keyboard attaches only while the creation panel is up on its NAME
    // tab, and the typed text as it arrives (RE task #123: realtime write).
    bool isCharacterNameInputActive() const;
    // Applies a name typed into the shared Android sink and returns the string
    // the field actually accepted (the Panel drops an over-wide name), so the
    // caller can mirror the result back into its EditText.
    std::string setCharacterName(const std::string& name);
    void handleOptionsCategoryRequest(OptionsUI::Category category);
    void pumpAudioOptions();
    void pumpGameplayOptions();
    // Push gameplay options into their live consumers (crosshair, difficulty).
    void applyGameplaySettings(const GameplaySettings& settings);
    void pumpVideoOptions();
    void pumpVideoDisplay();
    void applyResolutionSelection(int index);
    void pumpControlsOptions();
    void pumpPauseMenu();

    // RE 48: pause menu fade wiring (MenuFadeSystem "pause" node). open() /
    // close() go through the fade; closePauseMenu hides the menu - and runs
    // onCloseComplete - only once the fade-out has finished.
    void openPauseMenu();
    void closePauseMenu(std::function<void()> onCloseComplete = nullptr);
    bool pauseMenuInteractive() const;
    void pumpMessageBox();
    // Uploads every Oblivion font face the shipped menus can reference. Render
    // thread only (allocates GL textures); call once the context is current.
    // Idempotent: the second caller (launcher auto-skip) must not upload again.
    void loadUiFonts();
    // #313: only Kingthings Regular is loaded on the sync path; the other
    // Oblivion faces are deferred in two capped startup frames.
    void loadRemainingUiFontsA();
    void loadRemainingUiFontsB();
    bool uiFontsLoaded = false;
    // Re-opens the pause menu after a sub-menu (Options / Save / Load) closes.
    void syncPauseMenuLifetime();
    // Shared "leave the game" path: returns to the launcher and hides the
    // in-game touch controls. Used by the in-game back key and the pause menu.
    void returnToLauncherFromGame();
        void toggleNpcDebugVisualizer();
    void toggleWorldDebugInfo();
    void togglePerformanceGraph();
    void toggleAllDebugSystems();

    // Phase 31: World Entity System
    WorldLoader* getWorldLoader() { return worldLoader.get(); }
    std::vector<WorldEntity>& getWorldEntities() { return worldEntities; }

    // Dialogue
    // Loads DIAL/INFO records from the ESM into the DialogueManager, applying
    // JPWiki text when the current language is Japanese. Safe to call more than
    // once; the previous set is replaced.
    void loadDialoguesFromESM();
    // Opens the dialogue UI for the NPC nearest to the player, if any.
    // Returns true when a dialogue was opened.
    bool openDialogueWithNearestNpc();
    // Opens the dialogue UI for a specific NPC FormID. Returns true on success.
    bool openDialogueWithNpc(uint32_t npcFormID);
    // Opens the dialogue UI for the first spawned NPC that has a dialogue tree,
    // ignoring distance. Used as a fallback so dialogue/voice can be exercised
    // even when no NPC is within activation range.
    bool openDialogueWithAnyNpc();
    bool isDialogueOpen() const;
    // Runs a self-contained dialogue + voice verification and returns a summary
    // line. Opens a dialogue with any available NPC, selects the first topic
    // that has a resolvable voice line, and plays it.
    std::string runVoiceTest();
    void closeDialogue();

    // Books
    // Opens the book reader UI for a book FormID, applying JPWiki text when the
    // current language is Japanese. Returns true when the book was found.
    bool openBook(uint32_t bookFormID);
    bool isBookOpen() const;
    void closeBook();

    // Quests
    // Registers every QUST record from the ESM into the QuestFlowController,
    // applying JPWiki names when the current language is Japanese.
    void loadQuestsFromESM();

    // FPS Control
    void setTargetFPS(int fps);
    int getTargetFPS() const { return targetFPS; }

    // Input Handling
    void onTouchEvent(int pointerId, float x, float y, int action);
    void onScrollWheel(float delta);

    // Touch state tracking
    struct TouchState {
        float lastX = 0.0f;
        float lastY = 0.0f;
        bool active = false;
    };
    std::unordered_map<int, TouchState> touchStates;

    // Save/Load
    bool saveGameState(const std::string& slotName);
    bool loadGameState(const std::string& slotName);
    SaveManager* getSaveManager() { return saveManager.get(); }

    // Retro Filter
    RetroFilter::Settings* getRetroSettings() { return &retroSettings; }
    RetroFilter::Settings& getRetroSettingsRef() { return retroSettings; }
    RetroFilter* getRetroFilter() { return retroFilter.get(); }

    // Debug Rendering Modes
    void setWireframeMode(bool enabled) { wireframeMode = enabled; }
    bool isWireframeMode() const { return wireframeMode; }
    void setAabbVisualization(bool enabled) { aabbVisualization = enabled; }
    bool isAabbVisualization() const { return aabbVisualization; }
    void setNpcOverlay(bool enabled) { npcOverlay = enabled; }
    bool isNpcOverlay() const { return npcOverlay; }
    void setTouchTrail(bool enabled) { touchTrail = enabled; }
    bool isTouchTrail() const { return touchTrail; }

    // Debug HUD page navigation
    void debugHudNextPage();
    void debugHudPrevPage();

private:
    bool wireframeMode = false;
    bool aabbVisualization = false;
    bool npcOverlay = false;
    bool touchTrail = false;

    void initLocalizationCore();
    // #313 deferred startup jobs + surface-rebuild slices.
    void enqueueDeferredInitJob(const char* name, std::function<bool()> job);
    void queueStartupDeferredJobs();
    bool runNextDeferredInitJob();
    void advanceDeferredInit();
    void renderStartupOnly(float deltaTime);
    bool initGameSystemsSync();
    void initSkyWeatherSync();
    bool initDeferredLauncherScreen();
    bool initDeferredCoreManagers();
    bool initDeferredUiPanelsA();
    bool initDeferredUiPanelsB();
    bool initDeferredDebugUi();
    bool initDeferredConsoleRefsAndDebugTools();
    bool initDeferredOptionsA();
    bool initDeferredOptionsB();
    bool initDeferredSaveLoadUi();
    bool initDeferredAudioScriptPhysics();
    bool initDeferredMapAndInventoryUi();
    bool initDeferredLateIntegration();
    void queueDeferredSurfaceWork();
    void applyDeferredUiLayoutResize(unsigned int width, unsigned int height);
    void advanceSurfaceRebuild();
    int countPendingDeferredShaders() const;
    bool initNextDeferredShader();
    void initSkinningShaderCache();
    void initWaterShaderCache();
    void initSkyShaderCache();
    void initInteriorShaderCache();
    void initStaticShaderCache();
    void initNpcShaderCache();
    void initObjLodShaderCache();
    void initTerrainShaderCache();
    void initPhShaderCache();
public:
    void loadBSAArchives();
    void onGameDataLoaded();
    // render() calls this each frame: it retries loadBSAArchives() at most once
    // per second while a data path is registered but the archives are not loaded
    // (the background extraction can finish after the first nativeSetDataPath).
    void maybeRetryGameDataLoad();
private:
    // (Re)seed the panel's race list from the current ESM data. Shared by
    // setChargenUi(Panel) and the late-load path so a fallback list is replaced
    // once the real ESM arrives.
    void seedChargenRaces();
    // #016: apply the panel's default race live once when the panel opens (or
    // when a late game-data load seeds the list), so the commit class guard can
    // skip without inspecting the race.
    void applyInitialChargenRace();
    // #288 LT-3a S2: supply RaceSexPanel slider values to the FaceGen
    // coefficient input (si.ctl + RACE clamps + RACE base block).
    facegen::SiCtlData chargenSiCtl_{};
    facegen::ChargenFaceGenInput chargenFaceGenInput_{};
    uint32_t chargenFaceGenRaceID_ = 0;
    bool chargenFaceGenReady_ = false;
    void ensureChargenFaceGenInput();
    void onChargenSliderChanged(int sliderOrdinal, float uiValue);
    void createTestScenario();
    void ensureScenarioBuilt();

    // Modal overlays (MessageMenu 0x3e9, ...) are drawn last, from one place, so
    // the order cannot drift between the title path and the game path (#194).
    // Both render() paths call this as their last draw.
    void drawModalOverlays();

    // NPC bind-pose body/tail meshes (RACE + GMST parts; v940 §6)
    void renderNpcMeshes();

    // Placeholder rendering for entities without meshes
    void renderPlaceholderEntities();
    void renderSphere(glm::vec3 position, float radius, glm::vec4 color);

    // Terrain rendering from cell heightmaps (TES4 LAND)
    struct TerrainGpuMesh {
        GLuint vao = 0;
        GLuint vbo = 0;
        GLuint ibo = 0;
        GLuint indexCount = 0;
    };
    void renderTerrainMeshes();
    void releaseTerrainMeshes();
    std::unordered_map<uint32_t, TerrainGpuMesh> terrainMeshes;

    // Water rendering from CELL XCLW / WRLD WNAM-WHGT (TES4 WATR)
    struct WaterGpuMesh {
        GLuint vao = 0;
        GLuint vbo = 0;
        GLuint ibo = 0;
        GLuint indexCount = 0;
    };
    void renderWater();
    std::unordered_map<uint32_t, WaterGpuMesh> waterMeshes_;

    // Sky dome rendering driven by SkyWeatherSystem (Phase 56 / 66)
    void renderSkyDome();

    // Phase 50: distant LOD backdrop (DistantLodManager horizon ring)
    void renderDistantLod();

    // Phase 65: draw pass for the replicated statics resolved by
    // OriginalObjectLodProvider from shipped .lod cells (NIF meshes such as
    // towers and ruins that the terrain-only LOD backdrop cannot cover).
    void renderDistantObjectLod(const glm::mat4& viewProj);

        // Phase 65: generate and register distant LOD meshes for the ring of cells
        // around the player that sits between the active 3x3 block and maxDistance.
        void updateDistantLodMeshes();

    // Phase 66 P20: interior cell geometry (REFR resolved NIFs)
    void renderInteriorObjects();
    size_t ensureInteriorObjectsPlaced();
    void anchorPlayerToInteriorCell(const std::vector<InteriorObjectPlacement>& placements);

    // Phase 66: interior actor (ACHR/ACRE) placement, called once per interior
    // cell on first entry so NPCs are present indoors.
    size_t ensureInteriorActorsPlaced();
    std::unordered_set<uint32_t> interiorActorsPlacedCells_;

    // Phase 65: door transitions. Walks the ESM reference list, follows each
    // door REFR's XTEL link to its target door reference and registers the
    // resolved pair with DoorManager. Returns the number of doors registered.
    size_t registerEsmDoors();

    // Phase 65 / virtual controller: the in-game "activate" action. Walks
    // through the door nearest the player and reports the result in message.
    // maxDistance > 0 restricts the search radius and returns false when no
    // door lies within it; 0 keeps the console's unrestricted behavior.
    bool activateNearestDoor(float maxDistance, std::string& message);

    // Phase 69: the container counterpart of activateNearestDoor. Materialises
    // the container REFR nearest the player (populating its inventory from the
    // CONT record on first use), registers it with WorldManager so the save
    // system persists its contents, and opens the container menu.
    bool activateNearestContainer(float maxDistance, std::string& message);

    // Phase 68: the merchant counterpart of activateNearestContainer. Places a
    // live merchant NPC in the world rather than a REFR, so it picks the nearest
    // NPC whose base record carries a CNTO Gold stock, builds (or reuses) its
    // merchant view and opens the trade screen. Returns false when no merchant
    // shopkeeper is within reach.
    bool activateNearestMerchant(float maxDistance, std::string& message);

        // Phase 65: exterior static-object world (REFR -> MODL -> NIF)
        void renderStaticObjects();
    };

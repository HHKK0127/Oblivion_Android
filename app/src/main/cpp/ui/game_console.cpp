#include "game_console.h"
#include "text_renderer.h"
#include <GLES3/gl3.h>
#include <sstream>
#include <algorithm>
#include <cstdio>
#include <stdexcept>
#include <android/log.h>

#define LOG_TAG_CONSOLE "GameConsole"
#define LOGD_CONSOLE(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG_CONSOLE, __VA_ARGS__)
#define LOGI_CONSOLE(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG_CONSOLE, __VA_ARGS__)

namespace {

// Formats a FormID as an 8-digit lowercase hex string without the 0x prefix.
std::string toHex8(uint32_t value) {
    char buf[9];
    std::snprintf(buf, sizeof(buf), "%08x", value);
    return std::string(buf);
}

// Parses a decimal or 0x-prefixed hex unsigned number.
bool parseU32Token(const std::string& raw, uint32_t& out) {
    try {
        size_t consumed = 0;
        const int base = (raw.rfind("0x", 0) == 0 || raw.rfind("0X", 0) == 0) ? 16 : 10;
        const unsigned long long value = std::stoull(raw, &consumed, base);
        if (consumed != raw.size() || value > 0xFFFFFFFFull) {
            return false;
        }
        out = static_cast<uint32_t>(value);
        return true;
    } catch (...) {
        return false;
    }
}

bool parseIntToken(const std::string& raw, int& out) {
    try {
        size_t consumed = 0;
        const int value = std::stoi(raw, &consumed, 10);
        if (consumed != raw.size()) {
            return false;
        }
        out = value;
        return true;
    } catch (...) {
        return false;
    }
}

} // namespace

GameConsole::GameConsole()
    : textRenderer(nullptr), visible(false), initialized(false),
      historyIndex(-1), historyMaxSize(50), scrollOffset(0.0f),
      cursorBlinkTimer(0.0f), cursorVisible(true),
      lastPlayerPos(0.0f, 0.0f, 0.0f), playerHealth(100.0f), playerMaxHealth(100.0f),
      godMode(false), noclip(false), screenWidth(1080), screenHeight(1920) {
}

GameConsole::~GameConsole() {
    cleanup();
}

bool GameConsole::initialize(TextRenderer* tr) {
    if (initialized) return true;
    textRenderer = tr;
    registerBuiltinCommands();
    initialized = true;
    LOGI_CONSOLE("GameConsole initialized");
    return true;
}

void GameConsole::cleanup() {
    commands.clear();
    outputBuffer.clear();
    commandHistory.clear();
    initialized = false;
}

void GameConsole::toggle() {
    visible = !visible;
    if (visible) {
        LOGI_CONSOLE("Console opened");
    }
}

void GameConsole::onTouchEvent(float x, float y, int action) {
    if (!visible) return;
    handleConsoleTouch(x, y, action);
}

void GameConsole::onKeyPress(int key) {
    if (!visible) return;
    handleConsoleKey(key);
}

void GameConsole::onTextInput(const char* text) {
    if (!visible || !text) return;
    currentInput += text;
}

void GameConsole::update(float deltaTime) {
    if (!visible) return;

    cursorBlinkTimer += deltaTime;
    if (cursorBlinkTimer >= 0.5f) {
        cursorBlinkTimer = 0.0f;
        cursorVisible = !cursorVisible;
    }
}

void GameConsole::render() {
    if (!visible || !textRenderer) return;

    // DPI-aware scaling
    float minDim = static_cast<float>(std::min(screenWidth, screenHeight));
    float scale = minDim / 1080.0f;
    if (scale < 0.5f) scale = 0.5f;
    if (scale > 2.0f) scale = 2.0f;

    // Console background (semi-transparent dark)
    glClearColor(0.0f, 0.0f, 0.0f, 0.85f);
    glClear(GL_COLOR_BUFFER_BIT);

    float fontSize = 0.6f * scale;
    float lineH = fontSize * 28.0f;
    float margin = 20.0f * scale;
    float consoleHeight = screenHeight * 0.7f;

    // Console area definition
    consoleArea = {0.0f, 0.0f, static_cast<float>(screenWidth), consoleHeight};
    inputArea = {margin, consoleHeight - lineH * 2.0f, static_cast<float>(screenWidth) - margin * 2.0f, lineH * 1.5f};

    // Title
    glm::vec3 titleColor(0.3f, 0.9f, 0.4f);
    textRenderer->renderText("GAME CONSOLE", margin, margin + lineH, titleColor, 0.8f * scale);

    // Output buffer
    glm::vec3 outputColor(0.8f, 0.8f, 0.8f);
    float y = margin + lineH * 2.5f;
    int maxLines = static_cast<int>((consoleHeight - lineH * 5.0f) / lineH);
    int startLine = std::max(0, static_cast<int>(outputBuffer.size()) - maxLines);

    for (int i = startLine; i < static_cast<int>(outputBuffer.size()); ++i) {
        if (y > consoleHeight - lineH * 3.0f) break;
        textRenderer->renderText(outputBuffer[i].c_str(), margin, y, outputColor, fontSize);
        y += lineH;
    }

    // Input area background
    glm::vec4 inputBg(0.1f, 0.1f, 0.15f, 0.9f);
    // Draw input background quad (simplified - using text renderer)

    // Input prompt
    glm::vec3 promptColor(0.5f, 0.8f, 0.5f);
    textRenderer->renderText("> ", margin, inputArea.y + lineH * 0.3f, promptColor, fontSize);

    // Current input
    glm::vec3 inputColor(1.0f, 1.0f, 1.0f);
    textRenderer->renderText(currentInput.c_str(), margin + fontSize * 20.0f, inputArea.y + lineH * 0.3f, inputColor, fontSize);

    // Cursor
    if (cursorVisible) {
        float cursorX = margin + fontSize * 20.0f + textRenderer->getTextWidth(currentInput.c_str(), fontSize);
        textRenderer->renderText("_", cursorX, inputArea.y + lineH * 0.3f, inputColor, fontSize);
    }

    // Help hint
    glm::vec3 hintColor(0.4f, 0.4f, 0.4f);
    textRenderer->renderText("Type 'help' for commands. Tap outside to close.", margin, consoleHeight - lineH * 0.5f, hintColor, fontSize * 0.8f);
}

bool GameConsole::executeCommand(const std::string& command) {
    if (command.empty()) return false;

    addToHistory(command);
    appendOutput("> " + command);

    std::vector<std::string> args = tokenize(command);
    if (args.empty()) return false;

    std::string cmdName = args[0];
    std::transform(cmdName.begin(), cmdName.end(), cmdName.begin(), ::tolower);

    // Find and execute command
    for (const auto& cmd : commands) {
        if (cmd.name == cmdName) {
            if (cmd.handler) {
                try {
                    cmd.handler(args);
                } catch (const std::exception& e) {
                    LOGI_CONSOLE("Command '%s' failed: %s", cmdName.c_str(), e.what());
                    appendOutput("Command error: " + std::string(e.what()));
                }
            }
            return true;
        }
    }

    appendOutput("Unknown command: " + cmdName + ". Type 'help' for available commands.");
    return false;
}

void GameConsole::print(const std::string& message) {
    appendOutput(message);
}

void GameConsole::registerCommand(const std::string& name, const std::string& description, CommandHandler handler) {
    CommandInfo info;
    info.name = name;
    info.description = description;
    info.handler = handler;
    commands.push_back(info);
}

void GameConsole::registerBuiltinCommands() {
    // === Existing commands ===
    registerCommand("help", "Show available commands", [this](const std::vector<std::string>& args) { cmdHelp(args); });
    registerCommand("clear", "Clear console output", [this](const std::vector<std::string>& args) { cmdClear(args); });
    registerCommand("teleport", "Teleport to coordinates: teleport <x> <y> <z>", [this](const std::vector<std::string>& args) { cmdTeleport(args); });
    registerCommand("tp", "Alias for teleport", [this](const std::vector<std::string>& args) { cmdTeleport(args); });
    registerCommand("setpos", "Set player position: setpos <x> <y> <z>", [this](const std::vector<std::string>& args) { cmdSetPos(args); });
    registerCommand("spawn", "Spawn NPC: spawn <npcId>", [this](const std::vector<std::string>& args) { cmdSpawn(args); });
    registerCommand("god", "Toggle god mode", [this](const std::vector<std::string>& args) { cmdGod(args); });
    registerCommand("kill", "Kill nearest NPC", [this](const std::vector<std::string>& args) { cmdKill(args); });
    registerCommand("heal", "Heal player to full", [this](const std::vector<std::string>& args) { cmdHeal(args); });
    registerCommand("sethealth", "Set player health: sethealth <value>", [this](const std::vector<std::string>& args) { cmdSetHealth(args); });
    registerCommand("setmana", "Set player mana: setmana <value>", [this](const std::vector<std::string>& args) { cmdSetMana(args); });
    registerCommand("noclip", "Toggle noclip mode", [this](const std::vector<std::string>& args) { cmdNoclip(args); });
    registerCommand("fps", "Toggle FPS display", [this](const std::vector<std::string>& args) { cmdFPS(args); });
    registerCommand("setfpscap", "Set frame rate cap: setfpscap <15-120>", [this](const std::vector<std::string>& args) { cmdSetFpsCap(args); });
    registerCommand("menufade", "Menu fade duration: menufade <0.001-10>", [this](const std::vector<std::string>& args) { cmdMenuFade(args); });
    registerCommand("show1stperson", "Switch to first-person camera view", [this](const std::vector<std::string>& args) {
        (void)args;
        if (!gameRefs.setViewMode) {
            appendOutput("View mode not available");
            return;
        }
        gameRefs.setViewMode(1);
        appendOutput("First-person view enabled");
    });
    registerCommand("show3rdperson", "Switch to third-person camera view", [this](const std::vector<std::string>& args) {
        (void)args;
        if (!gameRefs.setViewMode) {
            appendOutput("View mode not available");
            return;
        }
        gameRefs.setViewMode(0);
        appendOutput("Third-person view enabled");
    });
    registerCommand("time", "Show current game time", [this](const std::vector<std::string>& args) { cmdTime(args); });
    registerCommand("pos", "Show current position", [this](const std::vector<std::string>& args) { cmdPos(args); });
    registerCommand("stats", "Show player stats", [this](const std::vector<std::string>& args) { cmdStats(args); });

    // === Player commands ===
    registerCommand("setskill", "Set skill value: setskill <name> <value>", [this](const std::vector<std::string>& args) { cmdSetSkill(args); });
    registerCommand("setattr", "Set attribute value: setattr <name> <value>", [this](const std::vector<std::string>& args) { cmdSetAttribute(args); });
    registerCommand("addxp", "Add experience: addxp <amount>", [this](const std::vector<std::string>& args) { cmdAddXp(args); });
    registerCommand("levelup", "Level up player", [this](const std::vector<std::string>& args) { cmdLevelUp(args); });
    registerCommand("setlevel", "Set player level: setlevel <level>", [this](const std::vector<std::string>& args) { cmdSetLevel(args); });
    registerCommand("maxskills", "Max all skills to 100", [this](const std::vector<std::string>& args) { cmdMaxSkills(args); });
    registerCommand("resetstats", "Reset all stats to default", [this](const std::vector<std::string>& args) { cmdResetStats(args); });
    registerCommand("setstamina", "Set stamina: setstamina <value>", [this](const std::vector<std::string>& args) { cmdSetStamina(args); });

    // === Combat commands ===
    registerCommand("attack", "Attack nearest enemy", [this](const std::vector<std::string>& args) { cmdAttack(args); });
    registerCommand("block", "Block action", [this](const std::vector<std::string>& args) { cmdBlock(args); });
    registerCommand("dodge", "Dodge action", [this](const std::vector<std::string>& args) { cmdDodge(args); });
    registerCommand("damage", "Apply damage to NPC: damage <npcId> <amount>", [this](const std::vector<std::string>& args) { cmdDamage(args); });
    registerCommand("killall", "Kill all NPCs in range", [this](const std::vector<std::string>& args) { cmdKillAll(args); });
    registerCommand("resurrect", "Resurrect nearest NPC", [this](const std::vector<std::string>& args) { cmdResurrect(args); });
    registerCommand("combatdebug", "Toggle combat debug info", [this](const std::vector<std::string>& args) { cmdCombatDebug(args); });
    registerCommand("combatstats", "Show combat statistics", [this](const std::vector<std::string>&) {
        if (gameRefs.getCombatStats) {
            print(gameRefs.getCombatStats());
        } else {
            print("Combat Manager not available");
        }
    });
    registerCommand("activecombats", "Show active combats", [this](const std::vector<std::string>&) {
        if (gameRefs.getActiveCombats) {
            print(gameRefs.getActiveCombats());
        } else {
            print("Combat Manager not available");
        }
    });
    registerCommand("attacknearest", "Attack nearest enemy", [this](const std::vector<std::string>&) {
        if (gameRefs.attackNearestEnemy) {
            gameRefs.attackNearestEnemy();
            print("Attacking nearest enemy");
        } else {
            print("Combat not available");
        }
    });
    registerCommand("setdamagemultiplier", "Set damage multiplier: setdamagemultiplier <multiplier>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: setdamagemultiplier <multiplier>");
            return;
        }
        float mult = std::stof(args[1]);
        if (gameRefs.setDamageMultiplier) {
            gameRefs.setDamageMultiplier(mult);
            print("Damage multiplier set to " + std::to_string(mult));
        } else {
            print("Combat not available");
        }
    });
    registerCommand("invincible", "Toggle invincibility: invincible <on/off>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: invincible <on/off>");
            return;
        }
        bool enabled = (args[1] == "on" || args[1] == "true" || args[1] == "1");
        if (gameRefs.toggleInvincibility) {
            gameRefs.toggleInvincibility(enabled);
            print("Invincibility " + std::string(enabled ? "enabled" : "disabled"));
        } else {
            print("Combat not available");
        }
    });

    // === Inventory commands ===
    registerCommand("additem", "Add item: additem <itemId> [quantity]", [this](const std::vector<std::string>& args) { cmdAddItem(args); });
    registerCommand("removeitem", "Remove item: removeitem <itemId> [quantity]", [this](const std::vector<std::string>& args) { cmdRemoveItem(args); });
    registerCommand("equip", "Equip item: equip <itemId>", [this](const std::vector<std::string>& args) { cmdEquip(args); });
    registerCommand("unequip", "Unequip item: unequip <slotIndex>", [this](const std::vector<std::string>& args) { cmdUnequip(args); });
    registerCommand("listitems", "List all inventory items", [this](const std::vector<std::string>& args) { cmdListItems(args); });
    registerCommand("clearinv", "Clear inventory", [this](const std::vector<std::string>& args) { cmdClearInv(args); });
    registerCommand("setweight", "Set carry weight: setweight <value>", [this](const std::vector<std::string>& args) { cmdSetWeight(args); });
    registerCommand("inventoryinfo", "Show inventory info", [this](const std::vector<std::string>&) {
        if (gameRefs.listPlayerInventory) {
            print(gameRefs.listPlayerInventory());
        } else {
            print("Inventory Manager not available");
        }
    });
    registerCommand("iteminfo", "Get item info: iteminfo <itemId>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: iteminfo <itemId>");
            return;
        }
        uint32_t itemId = std::stoul(args[1]);
        if (gameRefs.getItemInfo) {
            print(gameRefs.getItemInfo(itemId));
        } else {
            print("Inventory Manager not available");
        }
    });
    registerCommand("carryweight", "Show carry weight", [this](const std::vector<std::string>&) {
        if (gameRefs.getInventoryWeight) {
            print(gameRefs.getInventoryWeight());
        } else {
            print("Inventory Manager not available");
        }
    });

    // === Phase 72: Quest debug enhanced commands ===
    registerCommand("activequests", "List active quests with details", [this](const std::vector<std::string>&) {
        if (gameRefs.getActiveQuestList) {
            print(gameRefs.getActiveQuestList());
        } else {
            print("Quest Manager not available");
        }
    });
    registerCommand("questdetails", "Get quest details: questdetails <questId>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: questdetails <questId>");
            return;
        }
        uint32_t questId = std::stoul(args[1]);
        if (gameRefs.getQuestDetails) {
            print(gameRefs.getQuestDetails(questId));
        } else {
            print("Quest Manager not available");
        }
    });
    registerCommand("resetquest", "Reset quest: resetquest <questId>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: resetquest <questId>");
            return;
        }
        uint32_t questId = std::stoul(args[1]);
        if (gameRefs.resetQuest) {
            gameRefs.resetQuest(questId);
            print("Quest " + std::to_string(questId) + " reset");
        } else {
            print("Quest Manager not available");
        }
    });
    registerCommand("questreward", "Get quest reward: questreward <questId>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: questreward <questId>");
            return;
        }
        uint32_t questId = std::stoul(args[1]);
        if (gameRefs.getQuestRewardInfo) {
            print(gameRefs.getQuestRewardInfo(questId));
        } else {
            print("Quest Manager not available");
        }
    });
    registerCommand("completeobjectives", "Complete all objectives: completeobjectives <questId>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: completeobjectives <questId>");
            return;
        }
        uint32_t questId = std::stoul(args[1]);
        if (gameRefs.completeAllObjectives) {
            gameRefs.completeAllObjectives(questId);
            print("All objectives completed for quest " + std::to_string(questId));
        } else {
            print("Quest Manager not available");
        }
    });

    // === Phase 73: Dialogue debug enhanced commands ===
    registerCommand("dialoguestate", "Show dialogue state", [this](const std::vector<std::string>&) {
        if (gameRefs.getDialogueState) {
            print(gameRefs.getDialogueState());
        } else {
            print("Dialogue Runner not available");
        }
    });
    registerCommand("dialoguetopics", "Show available dialogue topics", [this](const std::vector<std::string>&) {
        if (gameRefs.getDialogueTopics) {
            print(gameRefs.getDialogueTopics());
        } else {
            print("Dialogue Runner not available");
        }
    });
    registerCommand("dialoguechoices", "Show current dialogue choices", [this](const std::vector<std::string>&) {
        if (gameRefs.getDialogueChoices) {
            print(gameRefs.getDialogueChoices());
        } else {
            print("Dialogue Runner not available");
        }
    });
    registerCommand("dialoguehistory", "Show dialogue history", [this](const std::vector<std::string>&) {
        if (gameRefs.getDialogueHistory) {
            print(gameRefs.getDialogueHistory());
        } else {
            print("Dialogue Runner not available");
        }
    });
    registerCommand("resetdialogue", "Reset dialogue state", [this](const std::vector<std::string>&) {
        if (gameRefs.resetDialogue) {
            gameRefs.resetDialogue();
            print("Dialogue reset");
        } else {
            print("Dialogue Runner not available");
        }
    });

    // === Book reader commands ===
    registerCommand("readbook", "Open a book by FormID (hex or decimal)", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            appendOutput("Usage: readbook <formID>  (e.g. readbook 0x00002DAB)");
            return;
        }
        if (!gameRefs.openBook) {
            appendOutput("Book reader not connected");
            return;
        }
        try {
            const std::string& raw = args[1];
            const uint32_t formID = static_cast<uint32_t>(
                std::stoul(raw, nullptr, (raw.rfind("0x", 0) == 0 || raw.rfind("0X", 0) == 0) ? 16 : 10));
            if (gameRefs.openBook(formID)) {
                appendOutput("Opened book 0x" + toHex8(formID));
            } else {
                appendOutput("Book 0x" + toHex8(formID) + " not found");
            }
        } catch (...) {
            appendOutput("Invalid FormID. Use: readbook <formID>");
        }
    });
    registerCommand("closebook", "Close the book reader", [this](const std::vector<std::string>&) {
        if (gameRefs.closeBook) {
            gameRefs.closeBook();
            appendOutput("Book closed");
        } else {
            appendOutput("Book reader not connected");
        }
    });
    registerCommand("listbooks", "List books available from the ESM", [this](const std::vector<std::string>&) {
        if (gameRefs.listBooks) {
            appendOutput(gameRefs.listBooks());
        } else {
            appendOutput("Book reader not connected");
        }
    });

    // === Phase 74: World debug enhanced commands ===
    registerCommand("worldinfodetail", "Show detailed world info", [this](const std::vector<std::string>&) {
        if (gameRefs.getWorldInfoDetailed) {
            print(gameRefs.getWorldInfoDetailed());
        } else {
            print("World Manager not available");
        }
    });
    registerCommand("celldetails", "Get cell details: celldetails <x> <y>", [this](const std::vector<std::string>& args) {
        if (args.size() < 3) {
            print("Usage: celldetails <x> <y>");
            return;
        }
        int32_t cellX = std::stoi(args[1]);
        int32_t cellY = std::stoi(args[2]);
        if (gameRefs.getCellDetails) {
            print(gameRefs.getCellDetails(cellX, cellY));
        } else {
            print("World Manager not available");
        }
    });
    registerCommand("activecells", "List active cells", [this](const std::vector<std::string>&) {
        if (gameRefs.getActiveCellsList) {
            print(gameRefs.getActiveCellsList());
        } else {
            print("World Manager not available");
        }
    });
    registerCommand("worlditems", "List world items", [this](const std::vector<std::string>&) {
        if (gameRefs.getWorldItemsList) {
            print(gameRefs.getWorldItemsList());
        } else {
            print("World Manager not available");
        }
    });
    registerCommand("doorinfo", "Show door info", [this](const std::vector<std::string>&) {
        if (gameRefs.getDoorInfo) {
            const std::string result = gameRefs.getDoorInfo();
            print(result);
            LOGI_CONSOLE("%s", result.c_str());
        } else {
            print("World Manager not available");
        }
    });
    registerCommand("usedoor", "Walk through the door nearest the player", [this](const std::vector<std::string>&) {
        if (gameRefs.useNearestDoor) {
            const std::string result = gameRefs.useNearestDoor();
            print(result);
            // Mirrored to logcat so capture scripts can read the outcome
            // without screenshotting the on-screen console.
            LOGI_CONSOLE("%s", result.c_str());
        } else {
            print("Door Manager not available");
        }
    });

    registerCommand("merchants", "List spawned merchants", [this](const std::vector<std::string>&) {
        if (gameRefs.listMerchants) {
            const std::string result = gameRefs.listMerchants();
            print(result);
            LOGI_CONSOLE("%s", result.c_str());
        } else {
            print("World Manager not available");
        }
    });
    registerCommand("useshop", "Trade with the nearest merchant", [this](const std::vector<std::string>&) {
        if (gameRefs.useNearestMerchant) {
            const std::string result = gameRefs.useNearestMerchant();
            print(result);
            // Mirrored to logcat so capture scripts can read the outcome
            // without screenshotting the on-screen console.
            LOGI_CONSOLE("%s", result.c_str());
        } else {
            print("Shop menu not available");
        }
    });

    // === Magic commands ===
    registerCommand("learnspell", "Learn spell: learnspell <spellId>", [this](const std::vector<std::string>& args) { cmdLearnSpell(args); });
    registerCommand("castspell", "Cast spell on target: castspell <spellId> <targetId>", [this](const std::vector<std::string>& args) { cmdCastSpell(args); });
    registerCommand("equipspell", "Equip spell: equipspell <spellId>", [this](const std::vector<std::string>& args) { cmdEquipSpell(args); });
    registerCommand("listspells", "List known spells", [this](const std::vector<std::string>& args) { cmdListSpells(args); });
    registerCommand("createspell", "Create spell: createspell <name> <damage> <manaCost>", [this](const std::vector<std::string>& args) { cmdCreateSpell(args); });
    registerCommand("clearspells", "Clear all known/equipped player spells (test hook)", [this](const std::vector<std::string>& args) { cmdClearSpells(args); });
    registerCommand("spellinfo", "Get spell info: spellinfo <spellId>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: spellinfo <spellId>");
            return;
        }
        uint32_t spellId = std::stoul(args[1]);
        if (gameRefs.getSpellInfo) {
            print(gameRefs.getSpellInfo(spellId));
        } else {
            print("Spell Manager not available");
        }
    });
    registerCommand("playerspells", "List player spells", [this](const std::vector<std::string>&) {
        if (gameRefs.getPlayerSpells) {
            print(gameRefs.getPlayerSpells());
        } else {
            print("Spell Manager not available");
        }
    });
    registerCommand("castspellatenemy", "Cast spell at nearest enemy: castspellatenemy <spellId>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: castspellatenemy <spellId>");
            return;
        }
        uint32_t spellId = std::stoul(args[1]);
        if (gameRefs.castSpellAtNearest) {
            gameRefs.castSpellAtNearest(spellId);
            print("Casting spell " + std::to_string(spellId) + " at nearest enemy");
        } else {
            print("Spell Manager not available");
        }
    });
    registerCommand("infinitmana", "Toggle infinite mana: infinitmana <on/off>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: infinitmana <on/off>");
            return;
        }
        bool enabled = (args[1] == "on" || args[1] == "true" || args[1] == "1");
        if (gameRefs.toggleInfiniteMana) {
            gameRefs.toggleInfiniteMana(enabled);
            print("Infinite mana " + std::string(enabled ? "enabled" : "disabled"));
        } else {
            print("Spell Manager not available");
        }
    });
    registerCommand("setspelldamage", "Set spell damage multiplier: setspelldamage <multiplier>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: setspelldamage <multiplier>");
            return;
        }
        float mult = std::stof(args[1]);
        if (gameRefs.setSpellDamageMultiplier) {
            gameRefs.setSpellDamageMultiplier(mult);
            print("Spell damage multiplier set to " + std::to_string(mult));
        } else {
            print("Spell Manager not available");
        }
    });

    // === Quest commands ===
    registerCommand("acceptquest", "Accept quest: acceptquest <questId>", [this](const std::vector<std::string>& args) { cmdAcceptQuest(args); });
    registerCommand("completequest", "Complete quest: completequest <questId>", [this](const std::vector<std::string>& args) { cmdCompleteQuest(args); });
    registerCommand("failquest", "Fail quest: failquest <questId>", [this](const std::vector<std::string>& args) { cmdFailQuest(args); });
    registerCommand("listquests", "List all quests", [this](const std::vector<std::string>& args) { cmdListQuests(args); });
    registerCommand("updateobj", "Update objective: updateobj <questId> <objId> <progress>", [this](const std::vector<std::string>& args) { cmdUpdateObjective(args); });
    registerCommand("setstage", "Set quest lifecycle stage: setstage <questId> <0-4> [0=unchanged 1=accept 2=progress 3=complete 4=fail]", [this](const std::vector<std::string>& args) { cmdSetStage(args); });

    // === NPC commands ===
    registerCommand("spawnat", "Spawn NPC at position: spawnat <name> <x> <y> <z>", [this](const std::vector<std::string>& args) { cmdSpawnAt(args); });
    registerCommand("setai", "Set NPC AI state: setai <npcId> <idle|wander|patrol|follow|combat>", [this](const std::vector<std::string>& args) { cmdSetAi(args); });
    registerCommand("aggro", "Make NPC aggressive: aggro <npcId>", [this](const std::vector<std::string>& args) { cmdAggro(args); });
    registerCommand("calm", "Calm NPC: calm <npcId>", [this](const std::vector<std::string>& args) { cmdCalm(args); });
    registerCommand("listnpcs", "List all NPCs", [this](const std::vector<std::string>& args) { cmdListNpcs(args); });
    registerCommand("nearby", "List nearby NPCs: nearby [radius]", [this](const std::vector<std::string>& args) { cmdNearby(args); });
    registerCommand("resurrectnpc", "Resurrect NPC: resurrectnpc <npcId>", [this](const std::vector<std::string>& args) { cmdResurrectNpc(args); });
    registerCommand("npccount", "Get NPC count", [this](const std::vector<std::string>&) {
        if (gameRefs.getNpcCount) {
            print(gameRefs.getNpcCount());
        } else {
            print("NPC Manager not available");
        }
    });
    registerCommand("npcinfo", "Get NPC info: npcinfo <npcId>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: npcinfo <npcId>");
            return;
        }
        uint32_t npcId = std::stoul(args[1]);
        if (gameRefs.getNpcInfo) {
            print(gameRefs.getNpcInfo(npcId));
        } else {
            print("NPC Manager not available");
        }
    });
    registerCommand("spawnplayer", "Spawn NPC at player: spawnplayer <name>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: spawnplayer <name>");
            return;
        }
        if (gameRefs.getPlayerPosition && gameRefs.spawnNpc) {
            std::string posStr = gameRefs.getPlayerPosition();
            // Parse position from "Player: (x, y, z)" format
            float x = 0, y = 0, z = 0;
            sscanf(posStr.c_str(), "Player: (%f, %f, %f)", &x, &y, &z);
            gameRefs.spawnNpc(args[1], x + 100.0f, y, z + 100.0f);
            print("Spawned " + args[1] + " at player position");
        } else {
            print("Spawn not available");
        }
    });
    registerCommand("killallnpcs", "Kill all NPCs", [this](const std::vector<std::string>&) {
        if (gameRefs.killAllNpcs) {
            gameRefs.killAllNpcs();
            print("All NPCs killed");
        } else {
            print("NPC Manager not available");
        }
    });
    registerCommand("setnpcspeed", "Set NPC speed: setnpcspeed <speed>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: setnpcspeed <speed>");
            return;
        }
        float speed = std::stof(args[1]);
        if (gameRefs.setNpcSpeed) {
            gameRefs.setNpcSpeed(speed);
            print("NPC speed set to " + std::to_string(speed));
        } else {
            print("NPC Manager not available");
        }
    });

    // === Dialogue commands ===
    registerCommand("talk", "Start dialogue with NPC: talk [npcId] (nearest when omitted)", [this](const std::vector<std::string>& args) { cmdTalk(args); });
    // Verification-only command (port addition; not in the original console
    // table): exercises the v1015 DIAL/INFO start plans and DialogMenu logic.
    registerCommand("dialogueai", "v1015 DIAL/INFO verification: dialogueai <activate|package|greet|script|choose|info> [args]", [this](const std::vector<std::string>& args) {
        if (!gameRefs.dialogueAiCommand) {
            appendOutput("Dialogue AI verifier not connected");
            return;
        }
        std::string line;
        for (size_t i = 1; i < args.size(); ++i) {
            if (i > 1) line.push_back(' ');
            line += args[i];
        }
        appendOutput(gameRefs.dialogueAiCommand(line));
    });
    registerCommand("voicetest", "Verify NPC voice playback end to end", [this](const std::vector<std::string>&) { cmdVoiceTest(); });
    registerCommand("selecttopic", "Select dialogue topic: selecttopic <index>", [this](const std::vector<std::string>& args) { cmdSelectTopic(args); });
    registerCommand("selectchoice", "Select dialogue choice: selectchoice <index>", [this](const std::vector<std::string>& args) { cmdSelectChoice(args); });
    registerCommand("endtalk", "End current dialogue", [this](const std::vector<std::string>& args) { cmdEndTalk(args); });

    // === World commands ===
    registerCommand("setweather", "Set weather: setweather <clear|rain|snow|fog|storm>", [this](const std::vector<std::string>& args) { cmdSetWeather(args); });
    registerCommand("settimescale", "Set time scale: settimescale <multiplier>", [this](const std::vector<std::string>& args) { cmdSetTimeScale(args); });
    registerCommand("settime", "Set time of day: settime <hour 0-24>", [this](const std::vector<std::string>& args) { cmdSetTime(args); });
    registerCommand("loadcell", "Load cell: loadcell <x> <y>", [this](const std::vector<std::string>& args) { cmdLoadCell(args); });
    registerCommand("worldinfo", "Show world info", [this](const std::vector<std::string>& args) { cmdWorldInfo(args); });
    // Phase 66 P16: phase/cell/space dump, also emitted to logcat.
    registerCommand("gamestate", "Show phase, space and current cell (also logs)", [this](const std::vector<std::string>& args) { cmdGameState(args); });
    registerCommand("state", "Alias for gamestate", [this](const std::vector<std::string>& args) { cmdGameState(args); });
    // Phase 66: Map debug commands
    registerCommand("playerpos", "Show player position", [this](const std::vector<std::string>&) {
        if (gameRefs.getPlayerPosition) {
            print(gameRefs.getPlayerPosition());
        } else {
            print("Player position not available");
        }
    });
    registerCommand("teleport", "Teleport: teleport <x> <y> <z>", [this](const std::vector<std::string>& args) {
        if (args.size() < 4) {
            print("Usage: teleport <x> <y> <z>");
            return;
        }
        float x = std::stof(args[1]);
        float y = std::stof(args[2]);
        float z = std::stof(args[3]);
        if (gameRefs.teleportTo) gameRefs.teleportTo(x, y, z);
        print("Teleported to (" + args[1] + ", " + args[2] + ", " + args[3] + ")");
    });
    registerCommand("teleportcell", "Teleport to cell: teleportcell <x> <y>", [this](const std::vector<std::string>& args) {
        if (args.size() < 3) {
            print("Usage: teleportcell <x> <y>");
            return;
        }
        int32_t cx = std::stoi(args[1]);
        int32_t cz = std::stoi(args[2]);
        if (gameRefs.teleportToCell) gameRefs.teleportToCell(cx, cz);
        print("Teleported to cell (" + args[1] + ", " + args[2] + ")");
    });
    registerCommand("teleportinterior", "Enter an interior cell: teleportinterior [name]", [this](const std::vector<std::string>& args) {
        if (!gameRefs.teleportToInterior) {
            print("Interior teleport not available");
            return;
        }
        const std::string query = args.size() >= 2 ? args[1] : std::string();
        print(gameRefs.teleportToInterior(query));
    });
    registerCommand("teleportexterior", "Leave the interior cell and resume exterior streaming", [this](const std::vector<std::string>& args) {
        (void)args;
        if (!gameRefs.teleportToExterior) {
            print("Exterior teleport not available");
            return;
        }
        print(gameRefs.teleportToExterior());
    });
    registerCommand("moverel", "Move relative: moverel <dx> <dz>", [this](const std::vector<std::string>& args) {
        if (args.size() < 3) {
            print("Usage: moverel <dx> <dz>");
            return;
        }
        float dx = std::stof(args[1]);
        float dz = std::stof(args[2]);
        if (gameRefs.movePlayerRelative) gameRefs.movePlayerRelative(dx, dz);
        print("Moved by (" + args[1] + ", " + args[2] + ")");
    });
    registerCommand("nearbycells", "List nearby cells", [this](const std::vector<std::string>&) {
        if (gameRefs.listNearbyCells) {
            print(gameRefs.listNearbyCells());
        } else {
            print("Nearby cells not available");
        }
    });

    // === Save/Load commands ===
    registerCommand("save", "Save game: save <slotIndex>", [this](const std::vector<std::string>& args) { cmdSave(args); });
    registerCommand("load", "Load game: load <slotIndex>", [this](const std::vector<std::string>& args) { cmdLoad(args); });

    // === Font switching commands ===
    registerCommand("font", "Switch font: font <roboto|daedric|kingthings|shadowed|handwritten|tahoma>", [this](const std::vector<std::string>& args) {
        if (!textRenderer) { print("TextRenderer not available"); return; }
        if (args.size() < 2) {
            print("Current font: " + std::string(textRenderer->getFontTypeName(textRenderer->getActiveFont())));
            print("Usage: font <roboto|daedric|kingthings|shadowed|handwritten|tahoma>");
            return;
        }
        std::string name = args[1];
        FontType type = FontType::Roboto;
        if (name == "daedric") type = FontType::Daedric;
        else if (name == "kingthings") type = FontType::KingthingsRegular;
        else if (name == "shadowed") type = FontType::KingthingsShadowed;
        else if (name == "handwritten") type = FontType::Handwritten;
        else if (name == "tahoma") type = FontType::TahomaBoldSmall;
        else if (name != "roboto") { print("Unknown font: " + name); return; }

        textRenderer->requestFont(type);
        print("Font switching to: " + std::string(textRenderer->getFontTypeName(type)));
    });
    registerCommand("font_roboto", "Switch to Roboto", [this](const std::vector<std::string>&) {
        if (textRenderer) { textRenderer->requestFont(FontType::Roboto); print("Font: Roboto"); }
    });
    registerCommand("font_daedric", "Switch to Daedric", [this](const std::vector<std::string>&) {
        if (textRenderer) { textRenderer->requestFont(FontType::Daedric); print("Font: Daedric"); }
    });
    registerCommand("font_kingthings", "Switch to Kingthings", [this](const std::vector<std::string>&) {
        if (textRenderer) { textRenderer->requestFont(FontType::KingthingsRegular); print("Font: Kingthings"); }
    });
    registerCommand("font_shadowed", "Switch to Kingthings Shadowed", [this](const std::vector<std::string>&) {
        if (textRenderer) { textRenderer->requestFont(FontType::KingthingsShadowed); print("Font: Kingthings Shadowed"); }
    });
    registerCommand("font_handwritten", "Switch to Handwritten", [this](const std::vector<std::string>&) {
        if (textRenderer) { textRenderer->requestFont(FontType::Handwritten); print("Font: Handwritten"); }
    });
    registerCommand("font_tahoma", "Switch to Tahoma", [this](const std::vector<std::string>&) {
        if (textRenderer) { textRenderer->requestFont(FontType::TahomaBoldSmall); print("Font: Tahoma"); }
    });
    registerCommand("fontcontrast", "Font contrast curve: fontcontrast <lo> <hi> | on | off",
                    [this](const std::vector<std::string>& args) {
        if (!textRenderer) { print("TextRenderer not available"); return; }
        if (args.size() < 2) {
            print("Contrast curve: " + std::string(textRenderer->isFontAlphaCurveEnabled() ? "on" : "off") +
                  " lo=" + std::to_string(textRenderer->getFontAlphaCurveLo()) +
                  " hi=" + std::to_string(textRenderer->getFontAlphaCurveHi()));
            print("Usage: fontcontrast <lo> <hi> | on | off   (default 0.30 0.72)");
            return;
        }
        if (args[1] == "off") { textRenderer->setFontAlphaCurveEnabled(false); print("Font contrast curve off"); return; }
        if (args[1] == "on")  { textRenderer->setFontAlphaCurveEnabled(true);  print("Font contrast curve on");  return; }
        if (args.size() < 3) { print("Usage: fontcontrast <lo> <hi>"); return; }
        float lo = 0.0f, hi = 0.0f;
        try { lo = std::stof(args[1]); hi = std::stof(args[2]); }
        catch (...) { print("Invalid numbers"); return; }
        textRenderer->setFontAlphaCurve(lo, hi);
        textRenderer->setFontAlphaCurveEnabled(true);
        print("Font contrast curve lo=" + std::to_string(textRenderer->getFontAlphaCurveLo()) +
              " hi=" + std::to_string(textRenderer->getFontAlphaCurveHi()));
    });
    registerCommand("fontsize", "Font size multiplier: fontsize <mult>  (1.0 = native)", [this](const std::vector<std::string>& args) {
        if (!textRenderer) { print("TextRenderer not available"); return; }
        if (args.size() < 2) {
            print("Font size multiplier: " + std::to_string(textRenderer->getFontSizeMultiplier()));
            print("Usage: fontsize <mult>   (1.0 = native, clamped 0.5 - 2.0)");
            return;
        }
        float mult = 1.0f;
        try { mult = std::stof(args[1]); }
        catch (...) { print("Invalid number"); return; }
        textRenderer->setFontSizeMultiplier(mult);
        print("Font size multiplier: " + std::to_string(textRenderer->getFontSizeMultiplier()));
    });
    registerCommand("fontoutline", "Font outline: fontoutline on | off | width <px> | color <r> <g> <b> [a]",
                    [this](const std::vector<std::string>& args) {
        if (!textRenderer) { print("TextRenderer not available"); return; }
        if (args.size() < 2) {
            glm::vec4 c = textRenderer->getFontOutlineColor();
            print("Outline: " + std::string(textRenderer->isFontOutlineEnabled() ? "on" : "off") +
                  " width=" + std::to_string(textRenderer->getFontOutlineWidth()) +
                  " color=" + std::to_string(c.x) + " " + std::to_string(c.y) + " " +
                  std::to_string(c.z) + " " + std::to_string(c.w));
            print("Usage: fontoutline on | off | width <px> | color <r> <g> <b> [a]");
            return;
        }
        if (args[1] == "off") { textRenderer->setFontOutlineEnabled(false); print("Font outline off"); return; }
        if (args[1] == "on")  { textRenderer->setFontOutlineEnabled(true);  print("Font outline on");  return; }
        if (args[1] == "width") {
            if (args.size() < 3) { print("Usage: fontoutline width <px>"); return; }
            float px = 1.0f;
            try { px = std::stof(args[2]); } catch (...) { print("Invalid number"); return; }
            textRenderer->setFontOutlineWidth(px);
            print("Font outline width: " + std::to_string(textRenderer->getFontOutlineWidth()));
            if (!textRenderer->isFontOutlineEnabled()) {
                print("Outline is off - use 'fontoutline on' to see the change");
            }
            return;
        }
        if (args[1] == "color") {
            if (args.size() < 5) { print("Usage: fontoutline color <r> <g> <b> [a]"); return; }
            glm::vec4 c = textRenderer->getFontOutlineColor();
            try {
                c.x = std::stof(args[2]);
                c.y = std::stof(args[3]);
                c.z = std::stof(args[4]);
                if (args.size() >= 6) c.w = std::stof(args[5]);
            } catch (...) { print("Invalid numbers"); return; }
            textRenderer->setFontOutlineColor(c);
            print("Font outline color");
            return;
        }
        print("Usage: fontoutline on | off | width <px> | color <r> <g> <b> [a]");
    });
    registerCommand("titlestyle", "Title screen font style: titlestyle on | off   (on = plain: no alpha binarisation, outline kept)",
                    [this](const std::vector<std::string>& args) {
        if (!gameRefs.setTitlePlainStyle || !gameRefs.getTitlePlainStyle) {
            print("Title screen not available");
            return;
        }
        if (args.size() < 2) {
            print("Title plain style: " + std::string(gameRefs.getTitlePlainStyle() ? "on" : "off"));
            print("Usage: titlestyle on | off   (on = plain, off = shared font styling)");
            return;
        }
        if (args[1] == "on" || args[1] == "plain") {
            gameRefs.setTitlePlainStyle(true);
            print("Title plain style on");
            return;
        }
        if (args[1] == "off" || args[1] == "global") {
            gameRefs.setTitlePlainStyle(false);
            print("Title plain style off (shared font styling)");
            return;
        }
        print("Usage: titlestyle on | off");
    });
    registerCommand("quicksave", "Quick save", [this](const std::vector<std::string>& args) { cmdQuickSave(args); });
    registerCommand("quickload", "Quick load", [this](const std::vector<std::string>& args) { cmdQuickLoad(args); });
    registerCommand("listsaves", "List save slots", [this](const std::vector<std::string>& args) { cmdListSaves(args); });

    // === UI commands ===
    registerCommand("openmenu", "Open menu: openmenu <menuName>", [this](const std::vector<std::string>& args) { cmdOpenMenu(args); });
    registerCommand("closemenu", "Close current menu", [this](const std::vector<std::string>& args) { cmdCloseMenu(args); });
    registerCommand("message", "Show MessageMenu: message <text>[|option1|option2]", [this](const std::vector<std::string>& args) { cmdMessage(args); });
    registerCommand("debugmenu", "Toggle debug menu", [this](const std::vector<std::string>& args) { cmdDebugMenu(args); });
    registerCommand("chargenpanel", "Toggle the RaceSexPanel chargen UI", [this](const std::vector<std::string>& args) { cmdChargenPanel(args); });
    registerCommand("vc", "Toggle/set the virtual controller: vc [on|off]", [this](const std::vector<std::string>& args) { cmdVirtualController(args); });

    // Phase 65: Extended Debug Commands
    registerCommand("wireframe", "Toggle wireframe rendering", [this](const std::vector<std::string>&) {
        if (gameRefs.toggleWireframe) gameRefs.toggleWireframe();
        print("Wireframe mode toggled");
    });
    registerCommand("aabb", "Toggle AABB visualization", [this](const std::vector<std::string>&) {
        if (gameRefs.toggleAabb) gameRefs.toggleAabb();
        print("AABB visualization toggled");
    });
    registerCommand("npcoverlay", "Toggle NPC info overlay", [this](const std::vector<std::string>&) {
        if (gameRefs.toggleNpcOverlay) gameRefs.toggleNpcOverlay();
        print("NPC overlay toggled");
    });
    registerCommand("touchtrail", "Toggle touch trail display", [this](const std::vector<std::string>&) {
        if (gameRefs.toggleTouchTrail) gameRefs.toggleTouchTrail();
        print("Touch trail toggled");
    });
    registerCommand("debugpage", "Switch debug HUD page: debugpage <1-4>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            if (gameRefs.debugHudNextPage) gameRefs.debugHudNextPage();
            print("Debug HUD: next page");
        } else {
            int page = std::atoi(args[1].c_str());
            if (page >= 1 && page <= 4) {
                print("Debug HUD: page " + std::to_string(page));
            }
        }
    });
    registerCommand("debughudnext", "Switch to next debug HUD page", [this](const std::vector<std::string>&) {
        if (gameRefs.debugHudNextPage) {
            gameRefs.debugHudNextPage();
            print("Debug HUD: next page");
        } else {
            print("Debug HUD not available");
        }
    });
    registerCommand("debughudprev", "Switch to previous debug HUD page", [this](const std::vector<std::string>&) {
        if (gameRefs.debugHudPrevPage) {
            gameRefs.debugHudPrevPage();
            print("Debug HUD: previous page");
        } else {
            print("Debug HUD not available");
        }
    });
    registerCommand("percentilereset", "Reset frame time percentile samples", [this](const std::vector<std::string>&) {
        if (gameRefs.resetFrameTimePercentiles) {
            gameRefs.resetFrameTimePercentiles();
            print("Frame time percentiles: samples reset");
        } else {
            print("Debug HUD not available");
        }
    });
    registerCommand("debuglog", "Toggle in-game log overlay", [this](const std::vector<std::string>&) {
        if (gameRefs.toggleDebugLog) gameRefs.toggleDebugLog();
        print("Debug log overlay toggled");
    });
    registerCommand("perfstats", "Show detailed performance stats", [this](const std::vector<std::string>&) {
        print("=== Performance Stats ===");
        print("Use 'debugpage 2' for detailed view");
    });
    registerCommand("fpsstats", "Show FPS statistics", [this](const std::vector<std::string>&) {
        if (gameRefs.getPerformanceStats) {
            print(gameRefs.getPerformanceStats());
        } else {
            print("Performance monitor not available");
        }
    });
    registerCommand("memorystats", "Show memory statistics", [this](const std::vector<std::string>&) {
        if (gameRefs.getMemoryStats) {
            print(gameRefs.getMemoryStats());
        } else {
            print("Memory stats not available");
        }
    });
    registerCommand("performance", "Show detailed performance metrics", [this](const std::vector<std::string>&) {
        if (gameRefs.getDetailedPerformance) {
            print(gameRefs.getDetailedPerformance());
        } else {
            print("Performance monitor not available");
        }
    });
    registerCommand("resetstats", "Reset performance statistics", [this](const std::vector<std::string>&) {
        if (gameRefs.resetPerformanceStats) {
            gameRefs.resetPerformanceStats();
            print("Performance stats reset");
        } else {
            print("Reset not available");
        }
    });

    // === Sound commands ===
    registerCommand("playbgm", "Play background music", [this](const std::vector<std::string>&) {
        if (gameRefs.playBgm) gameRefs.playBgm();
        print("Playing BGM");
    });
    registerCommand("stopbgm", "Stop background music", [this](const std::vector<std::string>&) {
        if (gameRefs.stopBgm) gameRefs.stopBgm();
        print("BGM stopped");
    });
    registerCommand("playse", "Play sound effect", [this](const std::vector<std::string>&) {
        if (gameRefs.playSe) gameRefs.playSe();
        print("Playing SE");
    });
    registerCommand("stopallse", "Stop all sound effects", [this](const std::vector<std::string>&) {
        if (gameRefs.stopAllSe) gameRefs.stopAllSe();
        print("All SE stopped");
    });
    registerCommand("setvolume", "Set master volume: setvolume <0.0-1.0>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: setvolume <0.0-1.0>");
            return;
        }
        float vol = std::stof(args[1]);
        if (gameRefs.setMasterVolume) gameRefs.setMasterVolume(vol);
        print("Volume set to " + std::to_string(vol));
    });
    registerCommand("mute", "Mute all audio", [this](const std::vector<std::string>&) {
        if (gameRefs.muteAll) gameRefs.muteAll();
        print("Audio muted");
    });
    registerCommand("unmute", "Unmute all audio", [this](const std::vector<std::string>&) {
        if (gameRefs.unmuteAll) gameRefs.unmuteAll();
        print("Audio unmuted");
    });
    registerCommand("listaudio", "List all audio files", [this](const std::vector<std::string>&) {
        if (gameRefs.listAudio) {
            print(gameRefs.listAudio());
        } else {
            print("Audio listing not available");
        }
    });
    registerCommand("audiostats", "Show audio statistics", [this](const std::vector<std::string>&) {
        if (gameRefs.getAudioStats) {
            print(gameRefs.getAudioStats());
        } else {
            print("Audio stats not available");
        }
    });
    // Phase 66: BGM browsing commands
    registerCommand("listbgm", "List all BGM tracks", [this](const std::vector<std::string>&) {
        if (gameRefs.listBgmTracks) {
            print(gameRefs.listBgmTracks());
        } else {
            print("BGM listing not available");
        }
    });
    registerCommand("playbgmtrack", "Play specific BGM: playbgmtrack <key>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: playbgmtrack <key>");
            return;
        }
        if (gameRefs.playBgmTrack) gameRefs.playBgmTrack(args[1]);
        print("Playing BGM: " + args[1]);
    });
    registerCommand("bgmvolume", "Set BGM volume: bgmvolume <0.0-1.0>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: bgmvolume <0.0-1.0>");
            return;
        }
        float vol = std::stof(args[1]);
        if (gameRefs.setBgmVolume) gameRefs.setBgmVolume(vol);
        print("BGM volume set to " + std::to_string(vol));
    });
    registerCommand("bgminfo", "Show current BGM info", [this](const std::vector<std::string>&) {
        if (gameRefs.getCurrentBgmInfo) {
            print(gameRefs.getCurrentBgmInfo());
        } else {
            print("BGM info not available");
        }
    });

    // === Asset commands ===
    registerCommand("resolveasset", "Show the winning source for a path: resolveasset <path>",
                    [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: resolveasset <path>");
            return;
        }
        if (gameRefs.resolveAsset) {
            print(gameRefs.resolveAsset(args[1]));
        } else {
            print("Asset resolver not connected");
        }
    });
    registerCommand("listtextures", "List all loaded textures", [this](const std::vector<std::string>&) {
        if (gameRefs.listTextures) {
            print(gameRefs.listTextures());
        } else {
            print("Texture listing not available");
        }
    });
    registerCommand("listmodels", "List all loaded models", [this](const std::vector<std::string>&) {
        if (gameRefs.listModels) {
            print(gameRefs.listModels());
        } else {
            print("Model listing not available");
        }
    });
    registerCommand("textureinfo", "Show texture info", [this](const std::vector<std::string>&) {
        if (gameRefs.getTextureInfo) {
            print(gameRefs.getTextureInfo());
        } else {
            print("Texture info not available");
        }
    });
    registerCommand("modelinfo", "Show model info", [this](const std::vector<std::string>&) {
        if (gameRefs.getModelInfo) {
            print(gameRefs.getModelInfo());
        } else {
            print("Model info not available");
        }
    });
    registerCommand("cachestats", "Show cache statistics", [this](const std::vector<std::string>&) {
        if (gameRefs.getCacheStats) {
            print(gameRefs.getCacheStats());
        } else {
            print("Cache stats not available");
        }
    });
    registerCommand("clearcache", "Clear asset cache", [this](const std::vector<std::string>&) {
        if (gameRefs.clearCache) gameRefs.clearCache();
        print("Cache cleared");
    });
    registerCommand("reloadassets", "Reload all assets", [this](const std::vector<std::string>&) {
        if (gameRefs.reloadAssets) gameRefs.reloadAssets();
        print("Assets reloaded");
    });
    registerCommand("memoryusage", "Show memory usage", [this](const std::vector<std::string>&) {
        if (gameRefs.getMemoryUsage) {
            print(gameRefs.getMemoryUsage());
        } else {
            print("Memory usage not available");
        }
    });
    registerCommand("assetstats", "Show asset statistics", [this](const std::vector<std::string>&) {
        if (gameRefs.getAssetStats) {
            print(gameRefs.getAssetStats());
        } else {
            print("Asset stats not available");
        }
    });
    // Phase 66: Texture browsing commands
    registerCommand("texturesdetail", "List textures with details", [this](const std::vector<std::string>&) {
        if (gameRefs.listTexturesDetailed) {
            print(gameRefs.listTexturesDetailed());
        } else {
            print("Texture detail listing not available");
        }
    });

    // === Log commands ===
    registerCommand("loglevel", "Set log level: loglevel <all|debug|info|warn|error>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: loglevel <all|debug|info|warn|error>");
            return;
        }
        if (gameRefs.setLogLevel) gameRefs.setLogLevel(args[1]);
        print("Log level set to " + args[1]);
    });
    registerCommand("clearlogs", "Clear log buffer", [this](const std::vector<std::string>&) {
        if (gameRefs.clearLogs) gameRefs.clearLogs();
        print("Logs cleared");
    });
    registerCommand("exportlogs", "Export logs to file", [this](const std::vector<std::string>&) {
        if (gameRefs.exportLogs) gameRefs.exportLogs();
        print("Logs exported");
    });
    registerCommand("logstats", "Show log statistics", [this](const std::vector<std::string>&) {
        if (gameRefs.getLogStats) {
            print(gameRefs.getLogStats());
        } else {
            print("Log stats not available");
        }
    });
    registerCommand("searchlog", "Search logs: searchlog <pattern>", [this](const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print("Usage: searchlog <pattern>");
            return;
        }
        if (gameRefs.searchLogs) gameRefs.searchLogs(args[1]);
        print("Searching logs for: " + args[1]);
    });
    registerCommand("logautoscroll", "Toggle log auto-scroll", [this](const std::vector<std::string>&) {
        if (gameRefs.toggleLogAutoScroll) gameRefs.toggleLogAutoScroll();
        print("Log auto-scroll toggled");
    });

    // === Script debugger commands (DBG_SCRIPT tab) ===
    registerCommand("scriptlist", "List active script instances", [this](const std::vector<std::string>&) {
        if (!gameRefs.scriptList) { print("Script debugger not connected"); return; }
        const std::string result = gameRefs.scriptList();
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });
    registerCommand("scriptshow", "Show script state and code at PC: scriptshow [index]", [this](const std::vector<std::string>& args) {
        if (!gameRefs.scriptShow) { print("Script debugger not connected"); return; }
        int index = -1;
        if (args.size() >= 2 && !parseIntToken(args[1], index)) {
            print("Usage: scriptshow [index]");
            return;
        }
        const std::string result = gameRefs.scriptShow(index);
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });
    registerCommand("scriptdisasm", "Disassemble script: scriptdisasm [index] [start|pc] [count]", [this](const std::vector<std::string>& args) {
        if (!gameRefs.scriptDisasm) { print("Script debugger not connected"); return; }
        int index = -1;
        uint32_t start = 0xFFFFFFFFu;  // Current PC
        int count = 0;                 // Default window
        if (args.size() >= 2 && !parseIntToken(args[1], index)) {
            print("Usage: scriptdisasm [index] [start|pc] [count]");
            return;
        }
        if (args.size() >= 3 && args[2] != "pc" && !parseU32Token(args[2], start)) {
            print("Usage: scriptdisasm [index] [start|pc] [count]");
            return;
        }
        if (args.size() >= 4 && !parseIntToken(args[3], count)) {
            print("Usage: scriptdisasm [index] [start|pc] [count]");
            return;
        }
        const std::string result = gameRefs.scriptDisasm(index, start, count);
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });
    registerCommand("scriptstep", "Execute one instruction: scriptstep [index]", [this](const std::vector<std::string>& args) {
        if (!gameRefs.scriptStep) { print("Script debugger not connected"); return; }
        int index = -1;
        if (args.size() >= 2 && !parseIntToken(args[1], index)) {
            print("Usage: scriptstep [index]");
            return;
        }
        const std::string result = gameRefs.scriptStep(index);
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });
    registerCommand("scriptresume", "Resume a paused script: scriptresume [index]", [this](const std::vector<std::string>& args) {
        if (!gameRefs.scriptResume) { print("Script debugger not connected"); return; }
        int index = -1;
        if (args.size() >= 2 && !parseIntToken(args[1], index)) {
            print("Usage: scriptresume [index]");
            return;
        }
        const std::string result = gameRefs.scriptResume(index);
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });
    registerCommand("scriptbreak", "Breakpoints: scriptbreak <offset> | <index> <offset> | list | clear", [this](const std::vector<std::string>& args) {
        if (!gameRefs.scriptBreakList || !gameRefs.scriptBreakClear || !gameRefs.scriptBreakToggle) {
            print("Script debugger not connected");
            return;
        }
        if (args.size() >= 2 && (args[1] == "list" || args[1] == "clear")) {
            const std::string result = args[1] == "list" ? gameRefs.scriptBreakList()
                                                         : gameRefs.scriptBreakClear();
            print(result);
            LOGI_CONSOLE("%s", result.c_str());
            return;
        }

        int index = -1;
        uint32_t offset = 0;
        if (args.size() == 2) {
            if (!parseU32Token(args[1], offset)) {
                print("Usage: scriptbreak <offset> | <index> <offset> | list | clear");
                return;
            }
        } else if (args.size() >= 3) {
            if (!parseIntToken(args[1], index) || !parseU32Token(args[2], offset)) {
                print("Usage: scriptbreak <offset> | <index> <offset> | list | clear");
                return;
            }
        } else {
            print("Usage: scriptbreak <offset> | <index> <offset> | list | clear");
            return;
        }
        const std::string result = gameRefs.scriptBreakToggle(index, offset);
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });
    registerCommand("scriptvars", "Show locals and stack: scriptvars [index]", [this](const std::vector<std::string>& args) {
        if (!gameRefs.scriptVars) { print("Script debugger not connected"); return; }
        int index = -1;
        if (args.size() >= 2 && !parseIntToken(args[1], index)) {
            print("Usage: scriptvars [index]");
            return;
        }
        const std::string result = gameRefs.scriptVars(index);
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });
    registerCommand("scriptrun", "Start a loaded script: scriptrun <formID> [selfRefFormID]", [this](const std::vector<std::string>& args) {
        if (!gameRefs.scriptRun) { print("Script debugger not connected"); return; }
        if (args.size() < 2) {
            print("Usage: scriptrun <formID> [selfRefFormID]");
            return;
        }
        uint32_t formID = 0;
        uint32_t selfRef = 0;
        if (!parseU32Token(args[1], formID) ||
            (args.size() >= 3 && !parseU32Token(args[2], selfRef))) {
            print("Usage: scriptrun <formID> [selfRefFormID]");
            return;
        }
        const std::string result = gameRefs.scriptRun(formID, selfRef);
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });
    registerCommand("scriptglobals", "List script global variables", [this](const std::vector<std::string>&) {
        if (!gameRefs.scriptGlobals) { print("Script debugger not connected"); return; }
        const std::string result = gameRefs.scriptGlobals();
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });
    registerCommand("getglobal", "Show a global variable: getglobal <formID>", [this](const std::vector<std::string>& args) {
        if (!gameRefs.scriptGetGlobal) { print("Script debugger not connected"); return; }
        uint32_t formID = 0;
        if (args.size() < 2 || !parseU32Token(args[1], formID)) {
            print("Usage: getglobal <formID>");
            return;
        }
        const std::string result = gameRefs.scriptGetGlobal(formID);
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });
    registerCommand("setglobal", "Set a global variable: setglobal <formID> <value>", [this](const std::vector<std::string>& args) {
        if (!gameRefs.scriptSetGlobal) { print("Script debugger not connected"); return; }
        uint32_t formID = 0;
        if (args.size() < 3 || !parseU32Token(args[1], formID)) {
            print("Usage: setglobal <formID> <value>");
            return;
        }
        const std::string result = gameRefs.scriptSetGlobal(formID, args[2]);
        print(result);
        LOGI_CONSOLE("%s", result.c_str());
    });

    // === Phase 64: Debug Tool Tab stubs (not yet implemented) ===

    // DBG_PICKER: Picker + Teleport
    registerCommand("pick", "Pick mode: pick", [this](const std::vector<std::string>&) { print("pick: not yet implemented"); });
    registerCommand("pickfollow", "Follow picked NPC: pickfollow", [this](const std::vector<std::string>&) { print("pickfollow: not yet implemented"); });
    registerCommand("pickinfo", "Show picked entity info: pickinfo", [this](const std::vector<std::string>&) { print("pickinfo: not yet implemented"); });

    // DBG_AI: AI State Viewer
    registerCommand("aishow", "Show AI state: aishow", [this](const std::vector<std::string>&) { print("aishow: not yet implemented"); });
    registerCommand("aistep", "Step NPC AI: aistep", [this](const std::vector<std::string>&) { print("aistep: not yet implemented"); });
    registerCommand("ailist", "List AI states: ailist", [this](const std::vector<std::string>&) { print("ailist: not yet implemented"); });
    registerCommand("aireset", "Reset AI: aireset", [this](const std::vector<std::string>&) { print("aireset: not yet implemented"); });

    // DBG_ANIM: Animation Scrubber
    registerCommand("animshow", "Show animation state: animshow", [this](const std::vector<std::string>&) { print("animshow: not yet implemented"); });
    registerCommand("animplay", "Play/pause animation: animplay", [this](const std::vector<std::string>&) { print("animplay: not yet implemented"); });
    registerCommand("animstep", "Step animation: animstep <delta>", [this](const std::vector<std::string>&) { print("animstep: not yet implemented"); });
    registerCommand("animreset", "Reset animation: animreset", [this](const std::vector<std::string>&) { print("animreset: not yet implemented"); });

    // DBG_QUEST: Quest Debugger
    registerCommand("questshow", "Show quest state: questshow", [this](const std::vector<std::string>&) { print("questshow: not yet implemented"); });
    registerCommand("questcomplete", "Complete quest: questcomplete", [this](const std::vector<std::string>&) { print("questcomplete: not yet implemented"); });
    registerCommand("questfail", "Fail quest: questfail", [this](const std::vector<std::string>&) { print("questfail: not yet implemented"); });
    registerCommand("queststage", "Set quest stage: queststage", [this](const std::vector<std::string>&) { print("queststage: not yet implemented"); });
    registerCommand("questflags", "Show quest flags: questflags", [this](const std::vector<std::string>&) { print("questflags: not yet implemented"); });

    // DBG_ITEM: Item Editor
    registerCommand("itemshow", "Show item data: itemshow", [this](const std::vector<std::string>&) { print("itemshow: not yet implemented"); });
    registerCommand("itemedit", "Edit item: itemedit", [this](const std::vector<std::string>&) { print("itemedit: not yet implemented"); });
    registerCommand("itemadd", "Add item: itemadd", [this](const std::vector<std::string>&) { print("itemadd: not yet implemented"); });
    registerCommand("itemremove", "Remove item: itemremove", [this](const std::vector<std::string>&) { print("itemremove: not yet implemented"); });

    // DBG_HOTRELOAD: Hot Reload
    registerCommand("hotreload", "Hot reload assets: hotreload", [this](const std::vector<std::string>&) { print("hotreload: not yet implemented"); });
    registerCommand("hotwatchon", "Enable hot watch: hotwatchon", [this](const std::vector<std::string>&) { print("hotwatchon: not yet implemented"); });
    registerCommand("hotwatchoff", "Disable hot watch: hotwatchoff", [this](const std::vector<std::string>&) { print("hotwatchoff: not yet implemented"); });
    registerCommand("hotreloadlog", "Show hot reload log: hotreloadlog", [this](const std::vector<std::string>&) { print("hotreloadlog: not yet implemented"); });

    // DBG_LIGHT: Lighting Control
    registerCommand("lightshow", "Show lighting state: lightshow", [this](const std::vector<std::string>&) { print("lightshow: not yet implemented"); });
    registerCommand("lightreset", "Reset lighting: lightreset", [this](const std::vector<std::string>&) { print("lightreset: not yet implemented"); });
    registerCommand("lightambient", "Toggle ambient light: lightambient", [this](const std::vector<std::string>&) { print("lightambient: not yet implemented"); });
    registerCommand("lightshadow", "Toggle shadow: lightshadow", [this](const std::vector<std::string>&) { print("lightshadow: not yet implemented"); });

    // DBG_MEM: Memory Trace
    registerCommand("memshow", "Show memory state: memshow", [this](const std::vector<std::string>&) { print("memshow: not yet implemented"); });
    registerCommand("memdump", "Dump memory: memdump", [this](const std::vector<std::string>&) { print("memdump: not yet implemented"); });
    registerCommand("memdiff", "Memory diff: memdiff", [this](const std::vector<std::string>&) { print("memdiff: not yet implemented"); });
    registerCommand("memreset", "Reset memory trace: memreset", [this](const std::vector<std::string>&) { print("memreset: not yet implemented"); });

    // DBG_DIALOG: Dialogue Debugger
    registerCommand("dialogshow", "Show dialogue state: dialogshow", [this](const std::vector<std::string>&) { print("dialogshow: not yet implemented"); });
    registerCommand("dialogtopics", "Show dialogue topics: dialogtopics", [this](const std::vector<std::string>&) { print("dialogtopics: not yet implemented"); });
    registerCommand("dialogchoices", "Show dialogue choices: dialogchoices", [this](const std::vector<std::string>&) { print("dialogchoices: not yet implemented"); });
    registerCommand("dialoghistory", "Show dialogue history: dialoghistory", [this](const std::vector<std::string>&) { print("dialoghistory: not yet implemented"); });
    registerCommand("dialogreset", "Reset dialogue debugger: dialogreset", [this](const std::vector<std::string>&) { print("dialogreset: not yet implemented"); });

    // DBG_INPUT: Input Visualizer
    registerCommand("inputshow", "Show input state: inputshow", [this](const std::vector<std::string>&) { print("inputshow: not yet implemented"); });
    registerCommand("inputtrail", "Toggle input trail: inputtrail", [this](const std::vector<std::string>&) { print("inputtrail: not yet implemented"); });
    registerCommand("inputpad", "Show pad map: inputpad", [this](const std::vector<std::string>&) { print("inputpad: not yet implemented"); });
    registerCommand("inputclear", "Clear input visualizer: inputclear", [this](const std::vector<std::string>&) { print("inputclear: not yet implemented"); });

    // DBG_AUDIO: Audio Browser
    registerCommand("audiobrowse", "Browse audio: audiobrowse", [this](const std::vector<std::string>&) { print("audiobrowse: not yet implemented"); });
    registerCommand("audioplay", "Play audio: audioplay", [this](const std::vector<std::string>&) { print("audioplay: not yet implemented"); });
    registerCommand("audiostop", "Stop audio: audiostop", [this](const std::vector<std::string>&) { print("audiostop: not yet implemented"); });
    registerCommand("audiowave", "Show waveform: audiowave", [this](const std::vector<std::string>&) { print("audiowave: not yet implemented"); });

    // DBG_PHYS: Physics Tool
    registerCommand("physshow", "Show physics state: physshow", [this](const std::vector<std::string>&) { print("physshow: not yet implemented"); });
    registerCommand("physforce", "Apply force: physforce", [this](const std::vector<std::string>&) { print("physforce: not yet implemented"); });
    registerCommand("physimpulse", "Apply impulse: physimpulse", [this](const std::vector<std::string>&) { print("physimpulse: not yet implemented"); });
    registerCommand("physreset", "Reset physics: physreset", [this](const std::vector<std::string>&) { print("physreset: not yet implemented"); });

    // DBG_SLOT: Save Slot Viewer
    registerCommand("slotshow", "Show save slots: slotshow", [this](const std::vector<std::string>&) { print("slotshow: not yet implemented"); });
    registerCommand("slotcompare", "Compare save slots: slotcompare", [this](const std::vector<std::string>&) { print("slotcompare: not yet implemented"); });
    registerCommand("slotdelete", "Delete save slot: slotdelete", [this](const std::vector<std::string>&) { print("slotdelete: not yet implemented"); });

    // DBG_NAV: Navmesh Viewer
    registerCommand("navshow", "Show navmesh: navshow", [this](const std::vector<std::string>&) { print("navshow: not yet implemented"); });
    registerCommand("navpath", "Show nav path: navpath", [this](const std::vector<std::string>&) { print("navpath: not yet implemented"); });
    registerCommand("navzones", "Show nav zones: navzones", [this](const std::vector<std::string>&) { print("navzones: not yet implemented"); });
    registerCommand("navportals", "Show nav portals: navportals", [this](const std::vector<std::string>&) { print("navportals: not yet implemented"); });

    // DBG_TIME: Time & Weather Control
    registerCommand("timeshow", "Show time state: timeshow", [this](const std::vector<std::string>&) { print("timeshow: not yet implemented"); });
    registerCommand("timeset", "Set time of day: timeset <hour>", [this](const std::vector<std::string>&) { print("timeset: not yet implemented"); });

    // DBG_AGGRO: Aggro HUD
    registerCommand("aggroshow", "Show aggro state: aggroshow", [this](const std::vector<std::string>&) { print("aggroshow: not yet implemented"); });
    registerCommand("aggrotarget", "Set aggro target: aggrotarget", [this](const std::vector<std::string>&) { print("aggrotarget: not yet implemented"); });
    registerCommand("aggroclear", "Clear aggro: aggroclear", [this](const std::vector<std::string>&) { print("aggroclear: not yet implemented"); });
    registerCommand("aggroenemies", "List aggro enemies: aggroenemies", [this](const std::vector<std::string>&) { print("aggroenemies: not yet implemented"); });

    // DBG_STATS: Player Stats Panel
    registerCommand("statsshow", "Show player stats panel: statsshow", [this](const std::vector<std::string>&) { print("statsshow: not yet implemented"); });
    registerCommand("statsattr", "Show attributes: statsattr", [this](const std::vector<std::string>&) { print("statsattr: not yet implemented"); });
    registerCommand("statsskills", "Show skills: statsskills", [this](const std::vector<std::string>&) { print("statsskills: not yet implemented"); });
    registerCommand("statsmods", "Show modifiers: statsmods", [this](const std::vector<std::string>&) { print("statsmods: not yet implemented"); });
}

void GameConsole::handleConsoleTouch(float x, float y, int action) {
    // Close console if tapping outside console area
    if (action == 0 && !consoleArea.contains(x, y)) {
        visible = false;
        return;
    }

    // Focus input area on tap
    if (action == 0 && inputArea.contains(x, y)) {
        // Input area focused - keyboard should appear
        // On Android, we'd request soft keyboard here
    }
}

void GameConsole::handleConsoleKey(int key) {
    // Handle special keys
    switch (key) {
        case 66: // Enter
            processInput();
            break;
        case 67: // Backspace
            if (!currentInput.empty()) {
                currentInput.pop_back();
            }
            break;
        case 111: // Escape
            visible = false;
            break;
        case 19: // Up arrow - history
            if (!commandHistory.empty()) {
                if (historyIndex < static_cast<int>(commandHistory.size()) - 1) {
                    historyIndex++;
                }
                currentInput = commandHistory[commandHistory.size() - 1 - historyIndex];
            }
            break;
        case 20: // Down arrow - history
            if (historyIndex > 0) {
                historyIndex--;
                currentInput = commandHistory[commandHistory.size() - 1 - historyIndex];
            } else {
                historyIndex = -1;
                currentInput.clear();
            }
            break;
    }
}

void GameConsole::processInput() {
    if (currentInput.empty()) return;
    executeCommand(currentInput);
    currentInput.clear();
    historyIndex = -1;
}

std::vector<std::string> GameConsole::tokenize(const std::string& str) {
    std::vector<std::string> tokens;
    std::istringstream iss(str);
    std::string token;
    while (iss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

void GameConsole::addToHistory(const std::string& cmd) {
    commandHistory.push_back(cmd);
    if (static_cast<int>(commandHistory.size()) > historyMaxSize) {
        commandHistory.erase(commandHistory.begin());
    }
}

void GameConsole::appendOutput(const std::string& line) {
    outputBuffer.push_back(line);
    // Keep buffer manageable
    if (outputBuffer.size() > 200) {
        outputBuffer.erase(outputBuffer.begin());
    }
}

// ============================================================
// Built-in Command Implementations
// ============================================================

void GameConsole::cmdHelp(const std::vector<std::string>& args) {
    appendOutput("=== Available Commands ===");
    for (const auto& cmd : commands) {
        appendOutput("  " + cmd.name + " - " + cmd.description);
    }
}

void GameConsole::cmdClear(const std::vector<std::string>& args) {
    outputBuffer.clear();
}

void GameConsole::cmdTeleport(const std::vector<std::string>& args) {
    if (args.size() < 4) {
        appendOutput("Usage: teleport <x> <y> <z>");
        return;
    }
    try {
        float x = std::stof(args[1]);
        float y = std::stof(args[2]);
        float z = std::stof(args[3]);
        lastPlayerPos = glm::vec3(x, y, z);
        appendOutput("Teleported to (" + std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z) + ")");
        LOGI_CONSOLE("Teleport command: (%f, %f, %f)", x, y, z);
    } catch (...) {
        appendOutput("Invalid coordinates. Use: teleport <x> <y> <z>");
    }
}

void GameConsole::cmdSetPos(const std::vector<std::string>& args) {
    cmdTeleport(args); // Same as teleport
}

void GameConsole::cmdSpawn(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: spawn <npcId>");
        return;
    }
    try {
        int npcId = std::stoi(args[1]);
        appendOutput("Spawn request for NPC ID=" + std::to_string(npcId));
        LOGI_CONSOLE("Spawn command: NPC ID=%d", npcId);
        // Actual spawn would be handled by callback
    } catch (...) {
        appendOutput("Invalid NPC ID. Use: spawn <npcId>");
    }
}

void GameConsole::cmdGod(const std::vector<std::string>& args) {
    godMode = !godMode;
    appendOutput("God mode: " + std::string(godMode ? "ON" : "OFF"));
}

void GameConsole::cmdKill(const std::vector<std::string>& args) {
    appendOutput("Kill nearest NPC (not implemented - requires NPC manager callback)");
}

void GameConsole::cmdHeal(const std::vector<std::string>& args) {
    playerHealth = playerMaxHealth;
    appendOutput("Player healed to " + std::to_string(static_cast<int>(playerHealth)) + " HP");
}

void GameConsole::cmdSetHealth(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: sethealth <value>");
        return;
    }
    try {
        float hp = std::stof(args[1]);
        playerHealth = std::min(hp, playerMaxHealth);
        appendOutput("Health set to " + std::to_string(static_cast<int>(playerHealth)));
    } catch (...) {
        appendOutput("Invalid value. Use: sethealth <number>");
    }
}

void GameConsole::cmdSetMana(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: setmana <value>");
        return;
    }
    appendOutput("Mana set to " + args[1] + " (requires player mana callback)");
}

void GameConsole::cmdNoclip(const std::vector<std::string>& args) {
    noclip = !noclip;
    appendOutput("Noclip: " + std::string(noclip ? "ON" : "OFF"));
}

void GameConsole::cmdFPS(const std::vector<std::string>& args) {
    appendOutput("FPS display toggled (handled by renderer)");
}

void GameConsole::cmdSetFpsCap(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        if (gameRefs.getTargetFPS) {
            appendOutput("Current FPS cap: " + std::to_string(gameRefs.getTargetFPS()));
        }
        appendOutput("Usage: setfpscap <15-120>");
        return;
    }

    int fps = 0;
    try {
        fps = std::stoi(args[1]);
    } catch (...) {
        appendOutput("Invalid FPS value: " + args[1]);
        return;
    }

    if (fps < 15 || fps > 120) {
        appendOutput("FPS cap out of range (15-120): " + std::to_string(fps));
        return;
    }

    if (!gameRefs.setTargetFPS) {
        appendOutput("FPS cap not available");
        return;
    }

    gameRefs.setTargetFPS(fps);
    appendOutput("FPS cap set to " + std::to_string(fps));
    LOGI_CONSOLE("FPS cap set to %d", fps);
}

void GameConsole::cmdMenuFade(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        if (gameRefs.getMenuFade) {
            char buf[32];
            std::snprintf(buf, sizeof(buf), "%.3f", gameRefs.getMenuFade());
            appendOutput("Menu fade duration: " + std::string(buf) + " s");
        }
        appendOutput("Usage: menufade <0.001-10>");
        return;
    }

    float seconds = 0.0f;
    try {
        seconds = std::stof(args[1]);
    } catch (...) {
        appendOutput("Invalid duration: " + args[1]);
        return;
    }

    if (seconds < 0.001f || seconds > 10.0f) {
        char buf[64];
        std::snprintf(buf, sizeof(buf), "Duration out of range (0.001-10): %.3f", seconds);
        appendOutput(buf);
        return;
    }

    if (!gameRefs.setMenuFade) {
        appendOutput("Menu fade not available");
        return;
    }

    gameRefs.setMenuFade(seconds);
    char buf[64];
    std::snprintf(buf, sizeof(buf), "Menu fade duration set to %.3f s", seconds);
    appendOutput(buf);
    LOGI_CONSOLE("Menu fade duration set to %.3f s", seconds);
}

void GameConsole::cmdTime(const std::vector<std::string>& args) {
    appendOutput("Game time: (requires time system callback)");
}

void GameConsole::cmdPos(const std::vector<std::string>& args) {
    appendOutput("Position: (" + std::to_string(static_cast<int>(lastPlayerPos.x)) + ", " +
                 std::to_string(static_cast<int>(lastPlayerPos.y)) + ", " +
                 std::to_string(static_cast<int>(lastPlayerPos.z)) + ")");
}

void GameConsole::cmdStats(const std::vector<std::string>& args) {
    if (gameRefs.getPlayerStats) {
        appendOutput(gameRefs.getPlayerStats());
    } else {
        appendOutput("=== Player Stats ===");
        appendOutput("Health: " + std::to_string(static_cast<int>(playerHealth)) + "/" + std::to_string(static_cast<int>(playerMaxHealth)));
        appendOutput("God Mode: " + std::string(godMode ? "ON" : "OFF"));
        appendOutput("Noclip: " + std::string(noclip ? "ON" : "OFF"));
    }
}

// ============================================================
// Player Commands
// ============================================================

void GameConsole::cmdSetSkill(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        appendOutput("Usage: setskill <name> <value>");
        appendOutput("Skills: Blade, Blunt, Block, Restoration, Destruction, Alteration,");
        appendOutput("        Conjuration, Illusion, Mysticism, Marksman, Athletics, Acrobatics");
        return;
    }
    try {
        int value = std::stoi(args[2]);
        if (value < 0 || value > 100) {
            appendOutput("Skill value must be 0-100");
            return;
        }
        if (gameRefs.setSkill) {
            gameRefs.setSkill(args[1], value);
            appendOutput("Skill " + args[1] + " set to " + std::to_string(value));
        } else {
            appendOutput("Player system not connected");
        }
    } catch (...) {
        appendOutput("Invalid value. Use: setskill <name> <0-100>");
    }
}

void GameConsole::cmdSetAttribute(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        appendOutput("Usage: setattr <name> <value>");
        appendOutput("Attributes: Strength, Intelligence, Willpower, Agility, Speed, Endurance, Personality, Luck");
        return;
    }
    try {
        int value = std::stoi(args[2]);
        if (value < 1 || value > 255) {
            appendOutput("Attribute value must be 1-255");
            return;
        }
        if (gameRefs.setAttribute) {
            gameRefs.setAttribute(args[1], value);
            appendOutput("Attribute " + args[1] + " set to " + std::to_string(value));
        } else {
            appendOutput("Player system not connected");
        }
    } catch (...) {
        appendOutput("Invalid value. Use: setattr <name> <1-255>");
    }
}

void GameConsole::cmdAddXp(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: addxp <amount>");
        return;
    }
    try {
        float amount = std::stof(args[1]);
        if (gameRefs.addExperience) {
            gameRefs.addExperience(amount);
            appendOutput("Added " + std::to_string(static_cast<int>(amount)) + " XP");
        } else {
            appendOutput("Player system not connected");
        }
    } catch (...) {
        appendOutput("Invalid amount. Use: addxp <number>");
    }
}

void GameConsole::cmdLevelUp(const std::vector<std::string>& args) {
    if (gameRefs.setLevel) {
        // Get current level and increment
        appendOutput("Level up triggered");
    } else {
        appendOutput("Player system not connected");
    }
}

void GameConsole::cmdSetLevel(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: setlevel <level>");
        return;
    }
    try {
        int level = std::stoi(args[1]);
        if (level < 1 || level > 50) {
            appendOutput("Level must be 1-50");
            return;
        }
        if (gameRefs.setLevel) {
            gameRefs.setLevel(level);
            appendOutput("Player level set to " + std::to_string(level));
        } else {
            appendOutput("Player system not connected");
        }
    } catch (...) {
        appendOutput("Invalid level. Use: setlevel <1-50>");
    }
}

void GameConsole::cmdMaxSkills(const std::vector<std::string>& args) {
    if (gameRefs.maxAllSkills) {
        gameRefs.maxAllSkills();
        appendOutput("All skills set to 100");
    } else {
        appendOutput("Player system not connected");
    }
}

void GameConsole::cmdResetStats(const std::vector<std::string>& args) {
    if (gameRefs.resetPlayerStats) {
        gameRefs.resetPlayerStats();
        appendOutput("All stats reset to default");
    } else {
        appendOutput("Player system not connected");
    }
}

void GameConsole::cmdSetStamina(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: setstamina <value>");
        return;
    }
    try {
        float value = std::stof(args[1]);
        if (gameRefs.setStamina) {
            gameRefs.setStamina(value);
            appendOutput("Stamina set to " + std::to_string(static_cast<int>(value)));
        } else {
            appendOutput("Player system not connected");
        }
    } catch (...) {
        appendOutput("Invalid value. Use: setstamina <number>");
    }
}

// ============================================================
// Combat Commands
// ============================================================

void GameConsole::cmdAttack(const std::vector<std::string>& args) {
    if (gameRefs.attackNearest) {
        gameRefs.attackNearest();
        appendOutput("Attacking nearest enemy");
    } else {
        appendOutput("Combat system not connected");
    }
}

void GameConsole::cmdBlock(const std::vector<std::string>& args) {
    if (gameRefs.blockAction) {
        gameRefs.blockAction();
        appendOutput("Block action triggered");
    } else {
        appendOutput("Combat system not connected");
    }
}

void GameConsole::cmdDodge(const std::vector<std::string>& args) {
    if (gameRefs.dodgeAction) {
        gameRefs.dodgeAction();
        appendOutput("Dodge action triggered");
    } else {
        appendOutput("Combat system not connected");
    }
}

void GameConsole::cmdDamage(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        appendOutput("Usage: damage <npcId> <amount>");
        return;
    }
    try {
        uint32_t npcId = static_cast<uint32_t>(std::stoi(args[1]));
        float amount = std::stof(args[2]);
        if (gameRefs.applyDamageToNpc) {
            gameRefs.applyDamageToNpc(npcId, amount);
            appendOutput("Applied " + std::to_string(static_cast<int>(amount)) + " damage to NPC " + std::to_string(npcId));
        } else {
            appendOutput("Combat system not connected");
        }
    } catch (...) {
        appendOutput("Invalid args. Use: damage <npcId> <amount>");
    }
}

void GameConsole::cmdKillAll(const std::vector<std::string>& args) {
    if (gameRefs.killAllNpcs) {
        gameRefs.killAllNpcs();
        appendOutput("All NPCs killed");
    } else {
        appendOutput("Combat system not connected");
    }
}

void GameConsole::cmdResurrect(const std::vector<std::string>& args) {
    if (gameRefs.resurrectNpc) {
        gameRefs.resurrectNpc(0); // 0 = nearest
        appendOutput("Resurrected nearest NPC");
    } else {
        appendOutput("Combat system not connected");
    }
}

void GameConsole::cmdCombatDebug(const std::vector<std::string>& args) {
    if (gameRefs.toggleCombatDebug) {
        gameRefs.toggleCombatDebug();
        appendOutput("Combat debug toggled");
    } else {
        appendOutput("Combat system not connected");
    }
}

// ============================================================
// Inventory Commands
// ============================================================

void GameConsole::cmdAddItem(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: additem <itemId> [quantity]");
        return;
    }
    try {
        uint32_t itemId = static_cast<uint32_t>(std::stoi(args[1]));
        uint32_t quantity = (args.size() >= 3) ? static_cast<uint32_t>(std::stoi(args[2])) : 1;
        if (gameRefs.addItem) {
            gameRefs.addItem(itemId, quantity);
            appendOutput("Added " + std::to_string(quantity) + "x item " + std::to_string(itemId));
        } else {
            appendOutput("Inventory system not connected");
        }
    } catch (...) {
        appendOutput("Invalid args. Use: additem <itemId> [quantity]");
    }
}

void GameConsole::cmdRemoveItem(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: removeitem <itemId> [quantity]");
        return;
    }
    try {
        uint32_t itemId = static_cast<uint32_t>(std::stoi(args[1]));
        uint32_t quantity = (args.size() >= 3) ? static_cast<uint32_t>(std::stoi(args[2])) : 1;
        if (gameRefs.removeItem) {
            gameRefs.removeItem(itemId, quantity);
            appendOutput("Removed " + std::to_string(quantity) + "x item " + std::to_string(itemId));
        } else {
            appendOutput("Inventory system not connected");
        }
    } catch (...) {
        appendOutput("Invalid args. Use: removeitem <itemId> [quantity]");
    }
}

// Validation-only console commands (#304): the original console command table
// has no equip/unequip. The original behaviour lives in the script functions
// EquipItem (opcode 0x10EE, handler 0x5162B0) and UnequipItem (opcode 0x10EF,
// handler 0x5164C0); this port has no script VM, so these commands call the
// same EquipmentManager core routine for device acceptance.
void GameConsole::cmdEquip(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: equip <itemId>");
        return;
    }
    try {
        uint32_t itemId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.equipItem) {
            if (gameRefs.equipItem(itemId)) {
                appendOutput("Equipped item " + std::to_string(itemId));
            } else {
                appendOutput("Failed to equip item " + std::to_string(itemId));
            }
        } else {
            appendOutput("Inventory system not connected");
        }
    } catch (...) {
        appendOutput("Invalid item ID. Use: equip <itemId>");
    }
}

void GameConsole::cmdUnequip(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: unequip <slotIndex>");
        return;
    }
    try {
        uint32_t slot = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.unequipItem) {
            if (gameRefs.unequipItem(slot)) {
                appendOutput("Unequipped slot " + std::to_string(slot));
            } else {
                appendOutput("Failed to unequip slot " + std::to_string(slot));
            }
        } else {
            appendOutput("Inventory system not connected");
        }
    } catch (...) {
        appendOutput("Invalid slot. Use: unequip <slotIndex>");
    }
}

void GameConsole::cmdListItems(const std::vector<std::string>& args) {
    if (gameRefs.listInventory) {
        appendOutput(gameRefs.listInventory());
    } else {
        appendOutput("Inventory system not connected");
    }
}

void GameConsole::cmdClearInv(const std::vector<std::string>& args) {
    if (gameRefs.clearInventory) {
        gameRefs.clearInventory();
        appendOutput("Inventory cleared");
    } else {
        appendOutput("Inventory system not connected");
    }
}

void GameConsole::cmdSetWeight(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: setweight <value>");
        return;
    }
    try {
        float weight = std::stof(args[1]);
        if (gameRefs.setCarryWeight) {
            gameRefs.setCarryWeight(weight);
            appendOutput("Carry weight set to " + std::to_string(static_cast<int>(weight)));
        } else {
            appendOutput("Inventory system not connected");
        }
    } catch (...) {
        appendOutput("Invalid value. Use: setweight <number>");
    }
}

// ============================================================
// Magic Commands
// ============================================================

void GameConsole::cmdLearnSpell(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: learnspell <spellId>");
        return;
    }
    try {
        uint32_t spellId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.learnSpell) {
            gameRefs.learnSpell(spellId);
            appendOutput("Learned spell " + std::to_string(spellId));
        } else {
            appendOutput("Magic system not connected");
        }
    } catch (...) {
        appendOutput("Invalid spell ID. Use: learnspell <spellId>");
    }
}

void GameConsole::cmdCastSpell(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        appendOutput("Usage: castspell <spellId> <targetId>");
        return;
    }
    try {
        uint32_t spellId = static_cast<uint32_t>(std::stoi(args[1]));
        uint32_t targetId = static_cast<uint32_t>(std::stoi(args[2]));
        if (gameRefs.castSpellOnTarget) {
            gameRefs.castSpellOnTarget(spellId, targetId);
            appendOutput("Cast spell " + std::to_string(spellId) + " on target " + std::to_string(targetId));
        } else {
            appendOutput("Magic system not connected");
        }
    } catch (...) {
        appendOutput("Invalid args. Use: castspell <spellId> <targetId>");
    }
}

void GameConsole::cmdEquipSpell(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: equipspell <spellId>");
        return;
    }
    try {
        uint32_t spellId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.equipSpell) {
            gameRefs.equipSpell(spellId);
            appendOutput("Equipped spell " + std::to_string(spellId));
        } else {
            appendOutput("Magic system not connected");
        }
    } catch (...) {
        appendOutput("Invalid spell ID. Use: equipspell <spellId>");
    }
}

void GameConsole::cmdListSpells(const std::vector<std::string>& args) {
    if (gameRefs.listSpells) {
        appendOutput(gameRefs.listSpells());
    } else {
        appendOutput("Magic system not connected");
    }
}

void GameConsole::cmdCreateSpell(const std::vector<std::string>& args) {
    if (args.size() < 4) {
        appendOutput("Usage: createspell <name> <damage> <manaCost>");
        return;
    }
    try {
        float damage = std::stof(args[2]);
        float manaCost = std::stof(args[3]);
        if (gameRefs.createSpell) {
            gameRefs.createSpell(args[1], damage, manaCost);
            appendOutput("Created spell '" + args[1] + "' (damage=" + std::to_string(static_cast<int>(damage)) + ", mana=" + std::to_string(static_cast<int>(manaCost)) + ")");
        } else {
            appendOutput("Magic system not connected");
        }
    } catch (...) {
        appendOutput("Invalid args. Use: createspell <name> <damage> <manaCost>");
    }
}

void GameConsole::cmdClearSpells(const std::vector<std::string>& args) {
    (void)args;
    if (gameRefs.clearSpells) {
        gameRefs.clearSpells();
        appendOutput("Cleared player spells");
    } else {
        appendOutput("Magic system not connected");
    }
}

// ============================================================
// Quest Commands
// ============================================================

void GameConsole::cmdAcceptQuest(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: acceptquest <questId>");
        return;
    }
    try {
        uint32_t questId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.acceptQuest) {
            gameRefs.acceptQuest(questId);
            appendOutput("Accepted quest " + std::to_string(questId));
        } else {
            appendOutput("Quest system not connected");
        }
    } catch (...) {
        appendOutput("Invalid quest ID. Use: acceptquest <questId>");
    }
}

void GameConsole::cmdCompleteQuest(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: completequest <questId>");
        return;
    }
    try {
        uint32_t questId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.completeQuest) {
            gameRefs.completeQuest(questId);
            appendOutput("Completed quest " + std::to_string(questId));
        } else {
            appendOutput("Quest system not connected");
        }
    } catch (...) {
        appendOutput("Invalid quest ID. Use: completequest <questId>");
    }
}

void GameConsole::cmdFailQuest(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: failquest <questId>");
        return;
    }
    try {
        uint32_t questId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.failQuest) {
            gameRefs.failQuest(questId);
            appendOutput("Failed quest " + std::to_string(questId));
        } else {
            appendOutput("Quest system not connected");
        }
    } catch (...) {
        appendOutput("Invalid quest ID. Use: failquest <questId>");
    }
}

void GameConsole::cmdListQuests(const std::vector<std::string>& args) {
    if (gameRefs.listQuests) {
        appendOutput(gameRefs.listQuests());
    } else {
        appendOutput("Quest system not connected");
    }
}

void GameConsole::cmdUpdateObjective(const std::vector<std::string>& args) {
    if (args.size() < 4) {
        appendOutput("Usage: updateobj <questId> <objId> <progress>");
        return;
    }
    try {
        uint32_t questId = static_cast<uint32_t>(std::stoi(args[1]));
        uint32_t objId = static_cast<uint32_t>(std::stoi(args[2]));
        uint32_t progress = static_cast<uint32_t>(std::stoi(args[3]));
        if (gameRefs.updateObjective) {
            gameRefs.updateObjective(questId, objId, progress);
            appendOutput("Updated objective " + std::to_string(objId) + " progress to " + std::to_string(progress));
        } else {
            appendOutput("Quest system not connected");
        }
    } catch (...) {
        appendOutput("Invalid args. Use: updateobj <questId> <objId> <progress>");
    }
}

void GameConsole::cmdSetStage(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        appendOutput("Usage: setstage <questId> <stage>");
        appendOutput("  Stage 1 = ACCEPTED, 2 = IN_PROGRESS, 3 = COMPLETED, 4 = FAILED");
        return;
    }
    try {
        uint32_t questId = static_cast<uint32_t>(std::stoi(args[1]));
        int stage = std::stoi(args[2]);
        switch (stage) {
            case 1:
            case 2:
                if (gameRefs.acceptQuest) {
                    gameRefs.acceptQuest(questId);
                    appendOutput("Quest " + std::to_string(questId) + " stage set to ACCEPTED");
                } else {
                    appendOutput("Quest system not connected");
                }
                break;
            case 3:
                if (gameRefs.completeQuest) {
                    gameRefs.completeQuest(questId);
                    appendOutput("Quest " + std::to_string(questId) + " stage set to COMPLETED");
                } else {
                    appendOutput("Quest system not connected");
                }
                break;
            case 4:
                if (gameRefs.failQuest) {
                    gameRefs.failQuest(questId);
                    appendOutput("Quest " + std::to_string(questId) + " stage set to FAILED");
                } else {
                    appendOutput("Quest system not connected");
                }
                break;
            default:
                appendOutput("Invalid stage " + std::to_string(stage) + " (1-4)");
                break;
        }
    } catch (...) {
        appendOutput("Invalid args. Use: setstage <questId> <stage>");
    }
}

// ============================================================
// NPC Commands
// ============================================================

void GameConsole::cmdSpawnAt(const std::vector<std::string>& args) {
    if (args.size() < 5) {
        appendOutput("Usage: spawnat <name> <x> <y> <z>");
        return;
    }
    try {
        float x = std::stof(args[2]);
        float y = std::stof(args[3]);
        float z = std::stof(args[4]);
        if (gameRefs.spawnNpcAt) {
            uint32_t id = gameRefs.spawnNpcAt(args[1], x, y, z);
            appendOutput("Spawned NPC '" + args[1] + "' at (" + std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(z) + ") ID=" + std::to_string(id));
        } else {
            appendOutput("NPC system not connected");
        }
    } catch (...) {
        appendOutput("Invalid args. Use: spawnat <name> <x> <y> <z>");
    }
}

void GameConsole::cmdSetAi(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        appendOutput("Usage: setai <npcId> <state>");
        appendOutput("States: idle, wander, patrol, follow, combat");
        return;
    }
    try {
        uint32_t npcId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.setNpcAiState) {
            if (gameRefs.setNpcAiState(npcId, args[2])) {
                appendOutput("NPC " + std::to_string(npcId) + " AI set to " + args[2]);
            } else {
                appendOutput("Failed to set AI state for NPC " + std::to_string(npcId) +
                             " (unknown NPC or unsupported state: " + args[2] + ")");
            }
        } else {
            appendOutput("NPC system not connected");
        }
    } catch (...) {
        appendOutput("Invalid args. Use: setai <npcId> <state>");
    }
}

void GameConsole::cmdAggro(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: aggro <npcId>");
        return;
    }
    try {
        uint32_t npcId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.setNpcAggression) {
            gameRefs.setNpcAggression(npcId, 100.0f);
            appendOutput("NPC " + std::to_string(npcId) + " is now aggressive");
        } else {
            appendOutput("NPC system not connected");
        }
    } catch (...) {
        appendOutput("Invalid NPC ID. Use: aggro <npcId>");
    }
}

void GameConsole::cmdCalm(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: calm <npcId>");
        return;
    }
    try {
        uint32_t npcId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.calmNpc) {
            gameRefs.calmNpc(npcId);
            appendOutput("NPC " + std::to_string(npcId) + " calmed");
        } else {
            appendOutput("NPC system not connected");
        }
    } catch (...) {
        appendOutput("Invalid NPC ID. Use: calm <npcId>");
    }
}

void GameConsole::cmdListNpcs(const std::vector<std::string>& args) {
    if (gameRefs.listNpcs) {
        appendOutput(gameRefs.listNpcs());
    } else {
        appendOutput("NPC system not connected");
    }
}

void GameConsole::cmdNearby(const std::vector<std::string>& args) {
    if (gameRefs.listNearbyNpcs) {
        appendOutput(gameRefs.listNearbyNpcs());
    } else {
        appendOutput("NPC system not connected");
    }
}

void GameConsole::cmdResurrectNpc(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: resurrectnpc <npcId>");
        return;
    }
    try {
        uint32_t npcId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.resurrectNpc) {
            gameRefs.resurrectNpc(npcId);
            appendOutput("Resurrected NPC " + std::to_string(npcId));
        } else {
            appendOutput("NPC system not connected");
        }
    } catch (...) {
        appendOutput("Invalid NPC ID. Use: resurrectnpc <npcId>");
    }
}

// ============================================================
// Dialogue Commands
// ============================================================

void GameConsole::cmdTalk(const std::vector<std::string>& args) {
    // "talk" with no argument (or 0) opens the dialogue with the nearest NPC,
    // which is what the debug menu's "Talk NPC" button wants.
    if (args.size() < 2 || args[1] == "0") {
        if (gameRefs.startDialogueWithNearest) {
            if (gameRefs.startDialogueWithNearest()) {
                appendOutput("Started dialogue with nearest NPC");
            } else {
                appendOutput("Failed to start dialogue: no matching dialogue for nearest NPC");
            }
        } else {
            appendOutput("Dialogue system not connected");
        }
        return;
    }
    try {
        uint32_t npcId = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.startDialogueWith) {
            if (gameRefs.startDialogueWith(npcId)) {
                appendOutput("Started dialogue with NPC " + std::to_string(npcId));
            } else {
                appendOutput("Failed to start dialogue with NPC " +
                             std::to_string(npcId));
            }
        } else {
            appendOutput("Dialogue system not connected");
        }
    } catch (...) {
        appendOutput("Invalid NPC ID. Use: talk [npcId]");
    }
}

void GameConsole::cmdVoiceTest() {
    if (!gameRefs.runVoiceTest) {
        appendOutput("Voice test not connected");
        return;
    }
    const std::string result = gameRefs.runVoiceTest();
    // The console buffer is only visible inside the in-game console overlay, so
    // mirror the outcome to logcat for headless verification.
    LOGI_CONSOLE("voicetest -> %s", result.c_str());
    appendOutput(result);
}

void GameConsole::cmdSelectTopic(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: selecttopic <index>");
        return;
    }
    try {
        int index = std::stoi(args[1]);
        if (gameRefs.selectDialogueTopic) {
            gameRefs.selectDialogueTopic(index);
            appendOutput("Selected topic " + std::to_string(index));
        } else {
            appendOutput("Dialogue system not connected");
        }
    } catch (...) {
        appendOutput("Invalid index. Use: selecttopic <index>");
    }
}

void GameConsole::cmdSelectChoice(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: selectchoice <index>");
        return;
    }
    try {
        int index = std::stoi(args[1]);
        if (gameRefs.selectDialogueChoice) {
            gameRefs.selectDialogueChoice(index);
            appendOutput("Selected choice " + std::to_string(index));
        } else {
            appendOutput("Dialogue system not connected");
        }
    } catch (...) {
        appendOutput("Invalid index. Use: selectchoice <index>");
    }
}

void GameConsole::cmdEndTalk(const std::vector<std::string>& args) {
    if (gameRefs.endDialogue) {
        gameRefs.endDialogue();
        appendOutput("Dialogue ended");
    } else {
        appendOutput("Dialogue system not connected");
    }
}

// ============================================================
// World Commands
// ============================================================

void GameConsole::cmdSetWeather(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: setweather <clear|cloudy|overcast|fog|rain|storm|snow|blizzard>");
        return;
    }
    if (gameRefs.setWeather) {
        gameRefs.setWeather(args[1]);
        appendOutput("Weather set to " + args[1]);
    } else {
        appendOutput("World system not connected");
    }
}

void GameConsole::cmdSetTimeScale(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: settimescale <game minutes per real minute>");
        appendOutput("  30 = Oblivion default (a game day in 48 real minutes), 0 = paused");
        return;
    }
    try {
        float scale = std::stof(args[1]);
        if (gameRefs.setTimeScale) {
            gameRefs.setTimeScale(scale);
            appendOutput("Time scale set to " + std::to_string(scale) +
                         " game minutes per real minute");
        } else {
            appendOutput("World system not connected");
        }
    } catch (...) {
        appendOutput("Invalid value. Use: settimescale <number>");
    }
}

void GameConsole::cmdSetTime(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: settime <hour 0-24>");
        appendOutput("  0=midnight, 6=dawn, 12=noon, 18=dusk");
        return;
    }
    try {
        float hour = std::stof(args[1]);
        if (hour < 0.0f || hour > 24.0f) {
            appendOutput("Hour must be 0-24");
            return;
        }
        if (gameRefs.setTimeOfDay) {
            gameRefs.setTimeOfDay(hour);
            appendOutput("Time set to " + std::to_string(hour) + ":00");
        } else {
            appendOutput("World system not connected");
        }
    } catch (...) {
        appendOutput("Invalid hour. Use: settime <0-24>");
    }
}

void GameConsole::cmdLoadCell(const std::vector<std::string>& args) {
    if (args.size() < 3) {
        appendOutput("Usage: loadcell <x> <y>");
        return;
    }
    try {
        int32_t x = std::stoi(args[1]);
        int32_t y = std::stoi(args[2]);
        if (gameRefs.loadCell) {
            gameRefs.loadCell(x, y);
            appendOutput("Loading cell (" + std::to_string(x) + ", " + std::to_string(y) + ")");
        } else {
            appendOutput("World system not connected");
        }
    } catch (...) {
        appendOutput("Invalid coords. Use: loadcell <x> <y>");
    }
}

void GameConsole::cmdWorldInfo(const std::vector<std::string>& args) {
    if (gameRefs.getWorldInfo) {
        appendOutput(gameRefs.getWorldInfo());
    } else {
        appendOutput("World system not connected");
    }
}

void GameConsole::cmdGameState(const std::vector<std::string>& args) {
    // Phase 66 P16: same payload as worldinfo, but also written to logcat so a
    // device measurement can read the phase without a screenshot.
    if (!gameRefs.getWorldInfo) {
        appendOutput("World system not connected");
        return;
    }
    const std::string state = gameRefs.getWorldInfo();
    appendOutput(state);
    LOGI_CONSOLE("%s", state.c_str());
}

// ============================================================
// Save/Load Commands
// ============================================================

void GameConsole::cmdSave(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: save <slotIndex 0-9>");
        return;
    }
    try {
        uint32_t slot = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.saveGameSlot) {
            gameRefs.saveGameSlot(slot);
            appendOutput("Saved to slot " + std::to_string(slot));
        } else {
            appendOutput("Save system not connected");
        }
    } catch (...) {
        appendOutput("Invalid slot. Use: save <0-9>");
    }
}

void GameConsole::cmdLoad(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: load <slotIndex 0-9>");
        return;
    }
    try {
        uint32_t slot = static_cast<uint32_t>(std::stoi(args[1]));
        if (gameRefs.loadGameSlot) {
            gameRefs.loadGameSlot(slot);
            appendOutput("Loaded from slot " + std::to_string(slot));
        } else {
            appendOutput("Save system not connected");
        }
    } catch (...) {
        appendOutput("Invalid slot. Use: load <0-9>");
    }
}

void GameConsole::cmdQuickSave(const std::vector<std::string>& args) {
    if (gameRefs.quickSave) {
        gameRefs.quickSave();
        appendOutput("Quick save complete");
    } else {
        appendOutput("Save system not connected");
    }
}

void GameConsole::cmdQuickLoad(const std::vector<std::string>& args) {
    if (gameRefs.quickLoad) {
        gameRefs.quickLoad();
        appendOutput("Quick load complete");
    } else {
        appendOutput("Save system not connected");
    }
}

void GameConsole::cmdListSaves(const std::vector<std::string>& args) {
    if (gameRefs.listSaveSlots) {
        appendOutput(gameRefs.listSaveSlots());
    } else {
        appendOutput("Save system not connected");
    }
}

// ============================================================
// UI Commands
// ============================================================

void GameConsole::cmdOpenMenu(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: openmenu <menuName>");
        appendOutput("Menus: inventory, magic, map, stats, settings, console");
        return;
    }
    if (gameRefs.openMenu) {
        gameRefs.openMenu(args[1]);
        appendOutput("Opened menu: " + args[1]);
    } else {
        appendOutput("UI system not connected");
    }
}

void GameConsole::cmdCloseMenu(const std::vector<std::string>& args) {
    if (gameRefs.closeMenu) {
        gameRefs.closeMenu();
        appendOutput("Menu closed");
    } else {
        appendOutput("UI system not connected");
    }
}

void GameConsole::cmdMessage(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        appendOutput("Usage: message <text>[|option1|option2]");
        appendOutput("Example: message Fast travel to Bruma?|Yes|No");
        return;
    }
    if (!gameRefs.showMessage) {
        appendOutput("MessageMenu not connected");
        return;
    }

    std::string joined = args[1];
    for (size_t i = 2; i < args.size(); ++i) {
        joined += ' ';
        joined += args[i];
    }

    // Options are pipe separated so the body text itself may contain spaces.
    std::vector<std::string> parts;
    size_t start = 0;
    while (true) {
        const size_t bar = joined.find('|', start);
        if (bar == std::string::npos) {
            parts.push_back(joined.substr(start));
            break;
        }
        parts.push_back(joined.substr(start, bar - start));
        start = bar + 1;
    }

    const std::vector<std::string> options(parts.begin() + 1, parts.end());
    gameRefs.showMessage(parts[0], options);
    appendOutput("MessageMenu shown (" + std::to_string(options.size()) + " option(s))");
}

void GameConsole::cmdDebugMenu(const std::vector<std::string>& args) {
    if (gameRefs.toggleDebugMenu) {
        gameRefs.toggleDebugMenu();
        appendOutput("Debug menu toggled");
    } else {
        appendOutput("Debug menu not connected");
    }
}

void GameConsole::cmdChargenPanel(const std::vector<std::string>& args) {
    if (gameRefs.toggleChargenPanel) {
        gameRefs.toggleChargenPanel();
        appendOutput("Chargen UI toggled (Legacy <-> RaceSexPanel)");
    } else {
        appendOutput("Chargen panel not connected");
    }
}

void GameConsole::cmdVirtualController(const std::vector<std::string>& args) {
    // No argument (or "toggle") flips the current state; on/off set it.
    int state = -1;
    if (args.size() >= 2) {
        const std::string arg = args[1];
        if (arg == "on" || arg == "1" || arg == "enable" || arg == "true") {
            state = 1;
        } else if (arg == "off" || arg == "0" || arg == "disable" || arg == "false") {
            state = 0;
        } else if (arg == "toggle") {
            state = -1;
        } else {
            appendOutput("Usage: vc [on|off]");
            return;
        }
    }

    if (gameRefs.setVirtualControllerState) {
        appendOutput(gameRefs.setVirtualControllerState(state));
    } else {
        appendOutput("Virtual controller not connected");
    }
}

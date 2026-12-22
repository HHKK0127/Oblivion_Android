// Phase 38: Script VM Unit Tests Implementation
// Tests the Oblivion Script VM bytecode interpreter and game functions

#include "script_vm_tests.h"

// Script system
#include "../script/script_vm.h"
#include "../script/script_context.h"
#include "../script/script_disasm.h"
#include "../script/script_functions.h"
#include "../script/script_manager.h"
#include "../script/script_opcodes.h"
#include "../script/native_scda_decoder.h"
#include "../script/native_scda_vm.h"
#include "../script/native_scda_bridge.h"
#include "../script/script_vm_trigger.h"
#include "../dialogue/dialogue_ai_canon.h"
#include "../game/condition_system.h"
#include "../quest/quest_flow_controller.h"
#include "../game/inventory_manager.h"
#include "../game/npc.h"
#include "../game/npc_manager.h"
#include "../game/quest_manager.h"
#include "../game/crime_reputation_system.h"
#include "../assets/esm_reader.h"

#include <chrono>
#include <cstring>
#include <cmath>
#include <sstream>

#ifdef __ANDROID__
#include <android/log.h>
#define LOG_TAG "ScriptVMTest"
#define TEST_LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define TEST_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#else
#include <cstdio>
#define TEST_LOGI(...) printf(__VA_ARGS__)
#define TEST_LOGE(...) fprintf(stderr, __VA_ARGS__)
#endif

using namespace oblivion::script;
using namespace oblivion;

// ============================================
// Helper: High-resolution timer
// ============================================
static float getTimeMs38() {
    static auto start = std::chrono::high_resolution_clock::now();
    auto now = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<float, std::milli>(now - start).count();
}

// ============================================
// Constructor / Destructor
// ============================================
ScriptVMTests::ScriptVMTests() {}
ScriptVMTests::~ScriptVMTests() {}

// ============================================
// Record a test result
// ============================================
void ScriptVMTests::record(const std::string& name, bool passed,
                           const std::string& msg, float ms) {
    ScriptVMTestResult r;
    r.testName = name;
    r.passed = passed;
    r.message = msg;
    r.durationMs = ms;
    results.push_back(r);

    if (passed) {
        TEST_LOGI("[PASS] %s (%.2f ms) %s", name.c_str(), ms, msg.c_str());
    } else {
        TEST_LOGE("[FAIL] %s (%.2f ms) %s", name.c_str(), ms, msg.c_str());
    }
}

// ============================================
// Get pass/fail counts
// ============================================
int ScriptVMTests::getPassCount() const {
    int count = 0;
    for (const auto& r : results) if (r.passed) count++;
    return count;
}

int ScriptVMTests::getFailCount() const {
    int count = 0;
    for (const auto& r : results) if (!r.passed) count++;
    return count;
}

// ============================================
// Test ExecutionContext
// ============================================
void ScriptVMTests::testExecutionContext() {
    TEST_LOGI("--- Testing ExecutionContext ---");

    // Test 1: Stack operations
    {
        float start = getTimeMs38();
        ExecutionContext ctx;
        bool ok = true;

        // Push and pop
        ctx.pushStack(ScriptValue::makeInt(42));
        ctx.pushStack(ScriptValue::makeFloat(3.14f));

        ScriptValue top = ctx.popStack();
        ok = ok && (top.type == ScriptValue::Type::Float);
        ok = ok && (std::abs(top.floatVal - 3.14f) < 0.001f);

        ScriptValue second = ctx.popStack();
        ok = ok && (second.type == ScriptValue::Type::Integer);
        ok = ok && (second.intVal == 42);

        ok = ok && ctx.isStackEmpty();

        record("ExecutionContext: Stack push/pop", ok,
               "Push/pop int and float values", getTimeMs38() - start);
    }

    // Test 2: Stack overflow protection
    {
        float start = getTimeMs38();
        ExecutionContext ctx;
        bool ok = true;

        // Fill stack to max
        for (int i = 0; i < limits::MAX_STACK_SIZE; i++) {
            ctx.pushStack(ScriptValue::makeInt(i));
        }

        // Next push should fail
        bool overflow = !ctx.pushStack(ScriptValue::makeInt(999));
        ok = ok && overflow;
        ok = ok && (ctx.stackSize() == limits::MAX_STACK_SIZE);

        record("ExecutionContext: Stack overflow protection", ok,
               "Max stack size enforced", getTimeMs38() - start);
    }

    // Test 3: Local variables
    {
        float start = getTimeMs38();
        ExecutionContext ctx;
        bool ok = true;

        // Locals use their serialized SLSD indices, not variable-table positions.
        ScriptData script;
        script.lastVarIndex = 6;
        for (uint32_t i : {0u, 2u, 5u, 6u}) {
            ScriptVariable var;
            var.index = i;
            var.type = i == 2 ? ScriptValue::Type::Float :
                       i == 5 ? ScriptValue::Type::String :
                       i == 6 ? ScriptValue::Type::Ref :
                                ScriptValue::Type::Integer;
            var.defaultValue = ScriptValue::makeInt(0);
            script.variables.push_back(var);
        }
        ctx.init(&script);

        ok = ok && ctx.getLocal(2).type == ScriptValue::Type::Float;
        ok = ok && ctx.getLocal(6).type == ScriptValue::Type::Ref;
        ctx.setLocal(0, ScriptValue::makeInt(100));
        ctx.setLocal(2, ScriptValue::makeFloat(2.5f));
        ctx.setLocal(5, ScriptValue::makeString("hello"));
        ctx.setLocal(6, ScriptValue::makeRef(0x01234567));

        ScriptValue v0 = ctx.getLocal(0);
        ScriptValue v2 = ctx.getLocal(2);
        ScriptValue v5 = ctx.getLocal(5);
        ScriptValue v6 = ctx.getLocal(6);

        ok = ok && (v0.intVal == 100);
        ok = ok && (std::abs(v2.floatVal - 2.5f) < 0.001f);
        ok = ok && (v5.strVal == "hello");
        ok = ok && (v6.refVal == 0x01234567);

        record("ExecutionContext: Local variables", ok,
               "Set/get int, float, string locals", getTimeMs38() - start);
    }

    // Test 4: Reference table
    {
        float start = getTimeMs38();
        ExecutionContext ctx;
        bool ok = true;

        ctx.addReference(0, 0x12345678);
        ctx.addReference(1, 0xABCDEF00);

        ok = ok && (ctx.getReference(0) == 0x12345678);
        ok = ok && (ctx.getReference(1) == 0xABCDEF00);

        ctx.setSelfRef(0x11111111);
        ctx.setTargetRef(0x22222222);

        ok = ok && (ctx.getSelfRef() == 0x11111111);
        ok = ok && (ctx.getTargetRef() == 0x22222222);

        record("ExecutionContext: Reference table", ok,
               "Add/get references, self/target refs", getTimeMs38() - start);
    }

    // Test 5: Program counter
    {
        float start = getTimeMs38();
        ExecutionContext ctx;
        bool ok = true;

        ctx.setPC(0);
        ok = ok && (ctx.getPC() == 0);

        ctx.advancePC(10);
        ok = ok && (ctx.getPC() == 10);

        ctx.advancePC(5);
        ok = ok && (ctx.getPC() == 15);

        record("ExecutionContext: Program counter", ok,
               "Set/advance PC", getTimeMs38() - start);
    }
}

// ============================================
// Test ScriptVM
// ============================================
void ScriptVMTests::testScriptVM() {
    TEST_LOGI("--- Testing ScriptVM ---");

    // Test 1: Basic execution - STOP opcode
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // Create minimal bytecode: just STOP
        ScriptData script;
        // Every instruction is opcode (2 bytes) + argument length (2 bytes)
        script.bytecode = {0x00, 0x00, 0x00, 0x00}; // STOP
        ctx.init(&script);
        ctx.setRunning(true);

        VMResult result = vm.execute(ctx);
        ok = ok && (result == VMResult::Success);

        record("ScriptVM: STOP opcode", ok,
               "Execute STOP terminates script", getTimeMs38() - start);
    }

    // Test 2: PUSH_INT + STOP
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // Bytecode: PUSH_INT 42, STOP
        ScriptData script;
        script.bytecode = {
            0x12, 0x00, // PUSH_INT opcode
            0x04, 0x00, // arg length = 4
            0x2A, 0x00, 0x00, 0x00, // 42 in little-endian
            0x00, 0x00, 0x00, 0x00  // STOP
        };
        ctx.init(&script);
        ctx.setRunning(true);

        VMResult result = vm.execute(ctx);
        ok = ok && (result == VMResult::Success);
        ok = ok && !ctx.isStackEmpty();

        ScriptValue val = ctx.popStack();
        ok = ok && (val.type == ScriptValue::Type::Integer);
        ok = ok && (val.intVal == 42);

        record("ScriptVM: PUSH_INT + STOP", ok,
               "Push integer and verify stack", getTimeMs38() - start);
    }

    // Test 3: Arithmetic - ADD
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // Bytecode: PUSH_INT 10, PUSH_INT 20, ADD, STOP
        ScriptData script;
        script.bytecode = {
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 10
            0x0A, 0x00, 0x00, 0x00,
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 20
            0x14, 0x00, 0x00, 0x00,
            0x01, 0x00, // ADD
            0x00, 0x00  // STOP
        };
        ctx.init(&script);
        ctx.setRunning(true);

        VMResult result = vm.execute(ctx);
        ok = ok && (result == VMResult::Success);

        ScriptValue val = ctx.popStack();
        ok = ok && (val.intVal == 30);

        record("ScriptVM: ADD opcode", ok,
               "10 + 20 = 30", getTimeMs38() - start);
    }

    // Test 4: Comparison - CMP_LT
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // Bytecode: PUSH_INT 5, PUSH_INT 10, CMP_LT, STOP
        ScriptData script;
        script.bytecode = {
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 5
            0x05, 0x00, 0x00, 0x00,
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 10
            0x0A, 0x00, 0x00, 0x00,
            0x07, 0x00, // CMP_LT
            0x00, 0x00  // STOP
        };
        ctx.init(&script);
        ctx.setRunning(true);

        VMResult result = vm.execute(ctx);
        ok = ok && (result == VMResult::Success);

        ScriptValue val = ctx.popStack();
        ok = ok && (val.intVal == 1); // 5 < 10 = true

        record("ScriptVM: CMP_LT opcode", ok,
               "5 < 10 = true", getTimeMs38() - start);
    }

    // Test 5: Frame budget
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // Create a loop that exceeds frame budget
        // PUSH_INT 0, PUSH_INT 1, ADD, JUMP back to start
        // The counter must stay on the stack across iterations, so the loop
        // body must not pop it (ADD consumes two values and pushes one).
        ScriptData script;
        script.bytecode = {
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 0 (counter)
            0x00, 0x00, 0x00, 0x00,
            // Loop start (PC = 8):
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 1
            0x01, 0x00, 0x00, 0x00,
            0x01, 0x00, 0x00, 0x00, // ADD
            0x10, 0x00,             // JUMP
            0x04, 0x00,             // arg length = 4
            0x08, 0x00, 0x00, 0x00, // jump to PC = 8
            0x00, 0x00, 0x00, 0x00  // STOP (never reached)
        };
        ctx.init(&script);
        ctx.setRunning(true);

        VMResult result = vm.execute(ctx, 100); // Small budget
        ok = ok && (result == VMResult::FrameBudget);

        record("ScriptVM: Frame budget", ok,
               "Exceeds instruction limit", getTimeMs38() - start);
    }

    // Test 6: Unknown opcode diagnostic
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        ScriptData script;
        script.bytecode = {0x1D, 0x00, 0x00, 0x00};
        ctx.init(&script);
        ctx.setRunning(true);

        const VMResult result = vm.execute(ctx);
        const bool ok = result == VMResult::Error &&
                        vm.getLastError().find("Unknown opcode 0x1d") != std::string::npos;

        record("ScriptVM: Unknown opcode diagnostic", ok,
               "Unknown opcode values are reported in hexadecimal", getTimeMs38() - start);
    }
}

// ============================================
// Test Opcodes
// ============================================
void ScriptVMTests::testOpcodes() {
    TEST_LOGI("--- Testing Opcodes ---");

    // Test 1: PUSH_FLOAT
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // Bytecode: PUSH_FLOAT 3.14, STOP
        ScriptData script;
        // 3.14f in little-endian = 0x4048F5C3
        script.bytecode = {
            0x13, 0x00, // PUSH_FLOAT
            0x04, 0x00, // arg length = 4
            0xC3, 0xF5, 0x48, 0x40, // 3.14f
            0x00, 0x00, 0x00, 0x00  // STOP
        };
        ctx.init(&script);
        ctx.setRunning(true);

        VMResult result = vm.execute(ctx);
        ok = ok && (result == VMResult::Success);

        ScriptValue val = ctx.popStack();
        ok = ok && (val.type == ScriptValue::Type::Float);
        ok = ok && (std::abs(val.floatVal - 3.14f) < 0.01f);

        record("Opcode: PUSH_FLOAT", ok,
               "Push float 3.14", getTimeMs38() - start);
    }

    // Test 2: NEG
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // Bytecode: PUSH_INT 42, NEG, STOP
        ScriptData script;
        script.bytecode = {
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 42
            0x2A, 0x00, 0x00, 0x00,
            0x06, 0x00, // NEG
            0x00, 0x00  // STOP
        };
        ctx.init(&script);
        ctx.setRunning(true);

        VMResult result = vm.execute(ctx);
        ok = ok && (result == VMResult::Success);

        ScriptValue val = ctx.popStack();
        ok = ok && (val.intVal == -42);

        record("Opcode: NEG", ok,
               "-42", getTimeMs38() - start);
    }

    // Test 3: AND/OR/NOT
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // Bytecode: PUSH_INT 1, PUSH_INT 0, AND, STOP
        ScriptData script;
        script.bytecode = {
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 1
            0x01, 0x00, 0x00, 0x00,
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 0
            0x00, 0x00, 0x00, 0x00,
            0x0D, 0x00, // AND
            0x00, 0x00  // STOP
        };
        ctx.init(&script);
        ctx.setRunning(true);

        VMResult result = vm.execute(ctx);
        ok = ok && (result == VMResult::Success);

        ScriptValue val = ctx.popStack();
        ok = ok && (val.intVal == 0); // 1 AND 0 = 0

        record("Opcode: AND", ok,
               "1 AND 0 = 0", getTimeMs38() - start);
    }

    // Test 4: DUP
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // Bytecode: PUSH_INT 99, DUP, STOP
        ScriptData script;
        script.bytecode = {
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 99
            0x63, 0x00, 0x00, 0x00,
            0x17, 0x00, // DUP
            0x00, 0x00  // STOP
        };
        ctx.init(&script);
        ctx.setRunning(true);

        VMResult result = vm.execute(ctx);
        ok = ok && (result == VMResult::Success);
        ok = ok && (ctx.stackSize() == 2);

        ScriptValue v1 = ctx.popStack();
        ScriptValue v2 = ctx.popStack();
        ok = ok && (v1.intVal == 99);
        ok = ok && (v2.intVal == 99);

        record("Opcode: DUP", ok,
               "Duplicate stack top", getTimeMs38() - start);
    }

    // Test 5: JUMP_Z
    {
        float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // Bytecode: PUSH_INT 0, JUMP_Z to STOP, PUSH_INT 99 (skipped), STOP
        ScriptData script;
        script.bytecode = {
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 0
            0x00, 0x00, 0x00, 0x00,
            0x11, 0x00,             // JUMP_Z
            0x04, 0x00,             // arg length = 4
            0x18, 0x00, 0x00, 0x00, // jump to PC 24 (STOP)
            0x12, 0x00, 0x04, 0x00, // PUSH_INT 99 (skipped)
            0x63, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00  // STOP
        };
        ctx.init(&script);
        ctx.setRunning(true);

        VMResult result = vm.execute(ctx);
        ok = ok && (result == VMResult::Success);
        ok = ok && ctx.isStackEmpty(); // 99 was skipped

        record("Opcode: JUMP_Z", ok,
               "Jump when zero", getTimeMs38() - start);
    }

    // Test 6: Raw SCDA marker instruction
    {
        float start = getTimeMs38();
        ScriptData script;
        script.bytecode = {
            0x1C, 0x00, 0xFF, 0xFF,
            0x11, 0x00, 0x00, 0x00
        };

        const std::string disassembly = ScriptDisasm::disassemble(script);
        const bool ok = disassembly.find("0000:") != std::string::npos &&
                        disassembly.find("0004:") != std::string::npos &&
                        disassembly.find("suspicious arg length") == std::string::npos;

        record("Opcode: SCDA marker length", ok,
               "Opcode 0x001C advances by its four-byte header", getTimeMs38() - start);
    }
}

// ============================================
// Test ScriptFunctions
// ============================================
void ScriptVMTests::testScriptFunctions() {
    TEST_LOGI("--- Testing ScriptFunctions ---");

    // Test 1: Function registration
    {
        float start = getTimeMs38();
        ScriptFunctions funcs;
        bool ok = true;

        funcs.init(nullptr, nullptr, nullptr, nullptr);

        ok = ok && funcs.hasFunction(FunctionID::SetStage);
        ok = ok && funcs.hasFunction(FunctionID::GetStage);
        ok = ok && funcs.hasFunction(FunctionID::AddItem);
        ok = ok && funcs.hasFunction(FunctionID::Enable);
        ok = ok && funcs.hasFunction(FunctionID::Disable);
        ok = ok && funcs.hasFunction(FunctionID::GetPlayer);
        ok = ok && funcs.hasFunction(FunctionID::StartQuest);
        ok = ok && funcs.hasFunction(FunctionID::CompleteQuest);
        ok = ok && funcs.hasFunction(FunctionID::SetObjectiveCompleted);
        ok = ok && funcs.hasFunction(FunctionID::GetObjectiveCompleted);
        ok = ok && funcs.hasFunction(FunctionID::IsQuestStageDone);
        ok = ok && funcs.hasFunction(FunctionID::GetQuestCompleted);
        ok = ok && funcs.hasFunction(FunctionID::GetQuestStarted);
        ok = ok && funcs.hasFunction(FunctionID::GetDead);
        ok = ok && funcs.hasFunction(FunctionID::GetStageDone);

        record("ScriptFunctions: Registration", ok,
               "Tier 1+2 functions registered", getTimeMs38() - start);
    }

    // Test 2: Function name lookup
    {
        float start = getTimeMs38();
        ScriptFunctions funcs;
        bool ok = true;

        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::SetStage), "SetStage") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetPlayer), "GetPlayer") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::AddItem), "AddItem") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::IsDead), "IsDead") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::StartQuest), "StartQuest") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetQuestStarted), "GetQuestStarted") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetDead), "GetDead") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetStageDone), "GetStageDone") == 0);
        record("ScriptFunctions: Name lookup", ok,
               "FunctionID to name conversion", getTimeMs38() - start);
    }

    // Test 2b: Tier 5 registration and name lookup
    {
        float start = getTimeMs38();
        ScriptFunctions funcs;
        bool ok = true;

        funcs.init(nullptr, nullptr, nullptr, nullptr);

        ok = ok && funcs.hasFunction(FunctionID::GetAngle);
        ok = ok && funcs.hasFunction(FunctionID::SetAngle);
        ok = ok && funcs.hasFunction(FunctionID::GetStartingAngle);
        ok = ok && funcs.hasFunction(FunctionID::GetStartingPos);
        ok = ok && funcs.hasFunction(FunctionID::GetPosX);
        ok = ok && funcs.hasFunction(FunctionID::GetPosY);
        ok = ok && funcs.hasFunction(FunctionID::GetPosZ);
        ok = ok && funcs.hasFunction(FunctionID::SetPosX);
        ok = ok && funcs.hasFunction(FunctionID::SetPosY);
        ok = ok && funcs.hasFunction(FunctionID::SetPosZ);
        ok = ok && funcs.hasFunction(FunctionID::GetScale);
        ok = ok && funcs.hasFunction(FunctionID::SetScale);
        ok = ok && funcs.hasFunction(FunctionID::GetDisabled);
        ok = ok && funcs.hasFunction(FunctionID::GetInSameCell);
        ok = ok && funcs.hasFunction(FunctionID::GetLineOfSight);
        ok = ok && funcs.hasFunction(FunctionID::GetCurrentAIPackage);
        ok = ok && funcs.hasFunction(FunctionID::GetIsCurrentPackage);
        ok = ok && funcs.hasFunction(FunctionID::GetIsUsedItem);
        ok = ok && funcs.hasFunction(FunctionID::GetIsUsedItemType);
        ok = ok && funcs.hasFunction(FunctionID::SetAlert);

        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetAngle), "GetAngle") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::SetAngle), "SetAngle") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetStartingAngle), "GetStartingAngle") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetStartingPos), "GetStartingPos") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetPosX), "GetPosX") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetPosY), "GetPosY") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetPosZ), "GetPosZ") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::SetPosX), "SetPosX") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::SetPosY), "SetPosY") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::SetPosZ), "SetPosZ") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetScale), "GetScale") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::SetScale), "SetScale") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetDisabled), "GetDisabled") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetInSameCell), "GetInSameCell") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetLineOfSight), "GetLineOfSight") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetCurrentAIPackage), "GetCurrentAIPackage") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetIsCurrentPackage), "GetIsCurrentPackage") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetIsUsedItem), "GetIsUsedItem") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::GetIsUsedItemType), "GetIsUsedItemType") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::SetAlert), "SetAlert") == 0);

        record("ScriptFunctions: Tier 5 registration", ok,
               "Tier 5 functions registered and named", getTimeMs38() - start);
    }

    // Test 2c: Tier 5 position and angle round trip
    {
        float start = getTimeMs38();
        QuestManager questManager;
        QuestFlowController questFlowController;
        ScriptFunctions funcs;
        ExecutionContext ctx;
        Player player;

        questFlowController.initialize(&questManager, nullptr, nullptr, &player,
                                       nullptr, nullptr, nullptr, nullptr);
        funcs.init(nullptr, nullptr, nullptr, nullptr, &questFlowController);

        ctx.setSelfRef(0x00000014);

        player.position = glm::vec3(11.0f, 22.0f, 33.0f);
        player.rotation = glm::vec3(4.0f, 5.0f, 6.0f);

        bool ok = true;

        FunctionResult r = funcs.execute(FunctionID::GetPosX, ctx, {});
        ok = ok && r.success && std::fabs(r.returnValue.toFloat() - 11.0f) < 0.001f;

        r = funcs.execute(FunctionID::GetPosY, ctx, {});
        ok = ok && r.success && std::fabs(r.returnValue.toFloat() - 22.0f) < 0.001f;

        r = funcs.execute(FunctionID::GetPosZ, ctx, {});
        ok = ok && r.success && std::fabs(r.returnValue.toFloat() - 33.0f) < 0.001f;

        r = funcs.execute(FunctionID::SetPosX, ctx, {ScriptValue::makeFloat(44.0f)});
        ok = ok && r.success && std::fabs(player.position.x - 44.0f) < 0.001f;

        r = funcs.execute(FunctionID::SetPosY, ctx, {ScriptValue::makeFloat(55.0f)});
        ok = ok && r.success && std::fabs(player.position.y - 55.0f) < 0.001f;

        r = funcs.execute(FunctionID::SetPosZ, ctx, {ScriptValue::makeFloat(66.0f)});
        ok = ok && r.success && std::fabs(player.position.z - 66.0f) < 0.001f;

        r = funcs.execute(FunctionID::GetAngle, ctx, {ScriptValue::makeInt(1)});
        ok = ok && r.success && std::fabs(r.returnValue.toFloat() - 5.0f) < 0.001f;

        r = funcs.execute(FunctionID::SetAngle, ctx, {ScriptValue::makeInt(1), ScriptValue::makeFloat(90.0f)});
        ok = ok && r.success && std::fabs(player.rotation.y - 90.0f) < 0.001f;

        r = funcs.execute(FunctionID::GetStartingPos, ctx, {ScriptValue::makeInt(0)});
        ok = ok && r.success && std::fabs(r.returnValue.toFloat() - 44.0f) < 0.001f;

        r = funcs.execute(FunctionID::GetStartingAngle, ctx, {ScriptValue::makeInt(1)});
        ok = ok && r.success && std::fabs(r.returnValue.toFloat() - 90.0f) < 0.001f;

        r = funcs.execute(FunctionID::GetAngle, ctx, {ScriptValue::makeInt(7)});
        ok = ok && !r.success;

        record("ScriptFunctions: Tier 5 position round trip", ok,
               "GetPos/SetPos/GetAngle/SetAngle on the player", getTimeMs38() - start);
    }

    // Test 2d: Tier 5 NPC-only functions
    {
        float start = getTimeMs38();
        NpcManager npcManager;
        ScriptFunctions funcs;
        ExecutionContext ctx;

        funcs.init(nullptr, nullptr, &npcManager, nullptr);

        auto npc = npcManager.createNPC("Tier 5 Actor", glm::vec3(1.0f, 2.0f, 3.0f));
        bool ok = npc != nullptr;
        if (!ok) {
            record("ScriptFunctions: Tier 5 NPC functions", false,
                   "createNPC returned null", getTimeMs38() - start);
        } else {
            npc->aiState = AIState::IDLE;
            ctx.setSelfRef(npc->npcId);

            FunctionResult r = funcs.execute(FunctionID::GetCurrentAIPackage, ctx, {});
            ok = ok && r.success && r.returnValue.toInt() == static_cast<int>(AIState::IDLE);

            r = funcs.execute(FunctionID::GetIsCurrentPackage, ctx,
                              {ScriptValue::makeInt(static_cast<int>(AIState::IDLE))});
            ok = ok && r.success && r.returnValue.toInt() == 1;

            r = funcs.execute(FunctionID::GetIsCurrentPackage, ctx, {ScriptValue::makeInt(99)});
            ok = ok && r.success && r.returnValue.toInt() == 0;

            r = funcs.execute(FunctionID::SetAlert, ctx, {ScriptValue::makeInt(2)});
            ok = ok && r.success && npc->aiState == AIState::COMBAT;

            r = funcs.execute(FunctionID::SetAlert, ctx, {ScriptValue::makeInt(0)});
            ok = ok && r.success && npc->aiState == AIState::IDLE;

            r = funcs.execute(FunctionID::SetAlert, ctx, {ScriptValue::makeInt(9)});
            ok = ok && !r.success;

            r = funcs.execute(FunctionID::GetScale, ctx, {});
            ok = ok && r.success && std::fabs(r.returnValue.toFloat() - 1.0f) < 0.001f;

            r = funcs.execute(FunctionID::SetScale, ctx, {ScriptValue::makeFloat(1.5f)});
            ok = ok && r.success;

            r = funcs.execute(FunctionID::SetScale, ctx, {ScriptValue::makeFloat(0.0f)});
            ok = ok && !r.success;

            r = funcs.execute(FunctionID::GetDisabled, ctx, {});
            ok = ok && r.success && r.returnValue.toInt() == 0;

            record("ScriptFunctions: Tier 5 NPC functions", ok,
                   "AI package, alert and scale on an NPC", getTimeMs38() - start);
        }
    }

    // Test 2e: Tier 5 same-cell and line of sight
    {
        float start = getTimeMs38();
        NpcManager npcManager;
        ScriptFunctions funcs;
        ExecutionContext ctx;

        funcs.init(nullptr, nullptr, &npcManager, nullptr);

        auto npcA = npcManager.createNPC("Cell Actor A", glm::vec3(0.0f, 0.0f, 0.0f));
        auto npcB = npcManager.createNPC("Cell Actor B", glm::vec3(10.0f, 0.0f, 0.0f));

        bool ok = npcA != nullptr && npcB != nullptr;
        if (!ok) {
            record("ScriptFunctions: Tier 5 cell queries", false,
                   "createNPC returned null", getTimeMs38() - start);
        } else {
            npcManager.registerNpcToCell(npcA->npcId, 0x0000AAAA);
            npcManager.registerNpcToCell(npcB->npcId, 0x0000AAAA);

            ctx.setSelfRef(npcA->npcId);

            FunctionResult r = funcs.execute(FunctionID::GetInSameCell, ctx,
                                             {ScriptValue::makeRef(npcB->npcId)});
            ok = ok && r.success && r.returnValue.toInt() == 1;

            r = funcs.execute(FunctionID::GetLineOfSight, ctx,
                              {ScriptValue::makeRef(npcB->npcId)});
            ok = ok && r.success && r.returnValue.toInt() == 1;

            npcManager.unregisterNpcFromCell(npcB->npcId);
            npcManager.registerNpcToCell(npcB->npcId, 0x0000BBBB);

            r = funcs.execute(FunctionID::GetInSameCell, ctx,
                              {ScriptValue::makeRef(npcB->npcId)});
            ok = ok && r.success && r.returnValue.toInt() == 0;

            r = funcs.execute(FunctionID::GetLineOfSight, ctx,
                              {ScriptValue::makeRef(npcB->npcId)});
            ok = ok && r.success && r.returnValue.toInt() == 0;

            record("ScriptFunctions: Tier 5 cell queries", ok,
                   "GetInSameCell and GetLineOfSight across cells", getTimeMs38() - start);
        }
    }

    // Test 2f: Tier 5 used item queries
    {
        float start = getTimeMs38();
        ScriptFunctions funcs;
        ExecutionContext ctx;

        funcs.init(nullptr, nullptr, nullptr, nullptr);

        bool ok = true;

        ctx.setTargetRef(0x00030001);

        FunctionResult r = funcs.execute(FunctionID::GetIsUsedItem, ctx, {ScriptValue::makeInt(0x00030001)});
        ok = ok && r.success && r.returnValue.toInt() == 1;

        r = funcs.execute(FunctionID::GetIsUsedItem, ctx, {ScriptValue::makeInt(0x00030002)});
        ok = ok && r.success && r.returnValue.toInt() == 0;

        r = funcs.execute(FunctionID::GetIsUsedItemType, ctx, {ScriptValue::makeInt(1)});
        ok = ok && !r.success;

        ctx.setTargetRef(0);
        r = funcs.execute(FunctionID::GetIsUsedItem, ctx, {ScriptValue::makeInt(0x00030001)});
        ok = ok && !r.success;

        record("ScriptFunctions: Tier 5 used item", ok,
               "GetIsUsedItem compares the activation target", getTimeMs38() - start);
    }

    // Test 2g: RE 68 command registration and native name agreement. These
    // commands only exist behind the native SCDA dispatcher, so the synthetic
    // FunctionID space and the decoder have to agree on the exact names the
    // bridge forwards.
    {
        float start = getTimeMs38();
        ScriptFunctions funcs;
        bool ok = true;

        funcs.init(nullptr, nullptr, nullptr, nullptr);

        ok = ok && funcs.hasFunction(FunctionID::StopQuest);
        ok = ok && funcs.hasFunction(FunctionID::Evp);
        ok = ok && funcs.hasFunction(FunctionID::PlaySound);
        ok = ok && funcs.hasFunction(FunctionID::ModCrimeGold);
        ok = ok && funcs.hasFunction(FunctionID::SetCrimeGold);
        ok = ok && funcs.hasFunction(FunctionID::KillActor);
        ok = ok && funcs.hasFunction(FunctionID::ResurrectActor);

        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::StopQuest), "StopQuest") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::Evp), "Evp") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::PlaySound), "PlaySound") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::ModCrimeGold), "ModCrimeGold") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::SetCrimeGold), "SetCrimeGold") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::KillActor), "KillActor") == 0);
        ok = ok && (std::strcmp(funcs.getFunctionName(FunctionID::ResurrectActor), "ResurrectActor") == 0);

        ok = ok && getNativeOpcodeName(0x1037) == "StopQuest";
        ok = ok && getNativeOpcodeName(0x105E) == "Evp";
        ok = ok && getNativeOpcodeName(0x1026) == "PlaySound";
        ok = ok && getNativeOpcodeName(0x1076) == "ModCrimeGold";
        ok = ok && getNativeOpcodeName(0x1075) == "SetCrimeGold";
        ok = ok && getNativeOpcodeName(0x108B) == "KillActor";
        ok = ok && getNativeOpcodeName(0x108C) == "ResurrectActor";

        record("ScriptFunctions: RE 68 registration", ok,
               "Quest, package, sound, crime and lifecycle commands resolve under their native names",
               getTimeMs38() - start);
    }

    // Test 2h: StopQuest takes the quest out of the running set without
    // completing it, so GetQuestStarted flips back to 0 and the same quest can
    // be started again afterwards.
    {
        float start = getTimeMs38();
        QuestFlowController questFlowController;
        ScriptFunctions funcs;
        ExecutionContext ctx;
        QuestRecord questRecord;
        bool ok = true;

        questRecord.formID = 0x0100ABCF;
        questRecord.fullName = "Script VM StopQuest";
        questRecord.stages.push_back({10});
        questFlowController.registerQuest(questRecord);
        funcs.init(nullptr, nullptr, nullptr, nullptr, &questFlowController);

        const std::vector<ScriptValue> questArgs = {ScriptValue::makeRef(questRecord.formID)};

        FunctionResult stopResult = funcs.execute(FunctionID::StopQuest, ctx, questArgs);
        ok = ok && !stopResult.success;

        FunctionResult startResult = funcs.execute(FunctionID::StartQuest, ctx, questArgs);
        FunctionResult startedResult = funcs.execute(FunctionID::GetQuestStarted, ctx, questArgs);
        ok = ok && startResult.success && startResult.returnValue.intVal == 1;
        ok = ok && startedResult.success && startedResult.returnValue.intVal == 1;

        stopResult = funcs.execute(FunctionID::StopQuest, ctx, questArgs);
        ok = ok && stopResult.success && stopResult.returnValue.intVal == 1;

        startedResult = funcs.execute(FunctionID::GetQuestStarted, ctx, questArgs);
        ok = ok && startedResult.success && startedResult.returnValue.intVal == 0;
        ok = ok && questFlowController.getQuestState(questRecord.formID) == QuestFlowState::REGISTERED;

        // A stopped quest is not completed, so it can run again.
        stopResult = funcs.execute(FunctionID::StopQuest, ctx, questArgs);
        ok = ok && !stopResult.success;

        startResult = funcs.execute(FunctionID::StartQuest, ctx, questArgs);
        ok = ok && startResult.success;
        ok = ok && questFlowController.getQuestState(questRecord.formID) == QuestFlowState::ACTIVE;

        record("ScriptFunctions: StopQuest round trip", ok,
               "StopQuest deactivates without completing and allows reactivation",
               getTimeMs38() - start);
    }

    // Test 2i: Evp re-runs package selection, KillActor drives the death
    // pipeline and ResurrectActor restores health without re-running it.
    {
        float start = getTimeMs38();
        NpcManager npcManager;
        ScriptFunctions funcs;
        ExecutionContext ctx;

        funcs.init(nullptr, nullptr, &npcManager, nullptr);

        auto npc = npcManager.createNPC("RE 68 Actor", glm::vec3(0.0f, 0.0f, 0.0f));
        bool ok = npc != nullptr;
        if (!ok) {
            record("ScriptFunctions: RE 68 actor lifecycle", false,
                   "createNPC returned null", getTimeMs38() - start);
        } else {
            npc->status.maxHealth = 100.0f;
            npc->status.currentHealth = 100.0f;
            ctx.setSelfRef(npc->npcId);

            // An idle actor is released to idle, a fighting actor keeps its
            // combat package.
            npc->aiState = AIState::IDLE;
            FunctionResult r = funcs.execute(FunctionID::Evp, ctx, {});
            ok = ok && r.success && r.returnValue.intVal == 1 && npc->aiState == AIState::IDLE;

            npc->aiState = AIState::COMBAT;
            r = funcs.execute(FunctionID::Evp, ctx, {});
            ok = ok && r.success && npc->aiState == AIState::COMBAT;
            npc->aiState = AIState::IDLE;

            r = funcs.execute(FunctionID::KillActor, ctx, {});
            ok = ok && r.success && npc->isDeadState() && npc->status.currentHealth <= 0.0f;

            r = funcs.execute(FunctionID::ResurrectActor, ctx, {});
            ok = ok && r.success && !npc->isDeadState();
            ok = ok && npc->status.currentHealth == npc->status.maxHealth;
            ok = ok && npc->aiState == AIState::IDLE;

            // Neither command may be applied to the player reference.
            ctx.setSelfRef(0x00000014);
            r = funcs.execute(FunctionID::KillActor, ctx, {});
            ok = ok && !r.success;
            r = funcs.execute(FunctionID::ResurrectActor, ctx, {});
            ok = ok && !r.success;
            ctx.setSelfRef(0);

            record("ScriptFunctions: RE 68 actor lifecycle", ok,
                   "Evp keeps combat, KillActor kills and ResurrectActor restores health",
                   getTimeMs38() - start);
        }
    }

    // Test 2j: crime gold round trip. CrimeReputationSystem is a singleton, so
    // the previous bounty is restored before the test returns.
    {
        float start = getTimeMs38();
        ScriptFunctions funcs;
        ExecutionContext ctx;
        auto& crime = game::CrimeReputationSystem::getInstance();
        const int32_t savedBounty = crime.getBounty();
        bool ok = true;

        funcs.init(nullptr, nullptr, nullptr, nullptr);

        FunctionResult r = funcs.execute(FunctionID::SetCrimeGold, ctx, {ScriptValue::makeInt(500)});
        ok = ok && r.success && r.returnValue.intVal == 500 && crime.getBounty() == 500;

        r = funcs.execute(FunctionID::ModCrimeGold, ctx, {ScriptValue::makeInt(-200)});
        ok = ok && r.success && r.returnValue.intVal == 300 && crime.getBounty() == 300;

        // A negative total is clamped to zero by the crime system.
        r = funcs.execute(FunctionID::SetCrimeGold, ctx, {ScriptValue::makeInt(-50)});
        ok = ok && r.success && r.returnValue.intVal == 0 && crime.getBounty() == 0;

        r = funcs.execute(FunctionID::ModCrimeGold, ctx, {ScriptValue::makeInt(0)});
        ok = ok && r.success && r.returnValue.intVal == 0;

        crime.setBounty(savedBounty);

        record("ScriptFunctions: crime gold round trip", ok,
               "SetCrimeGold and ModCrimeGold read back through the bounty",
               getTimeMs38() - start);
    }

    // Test 3: Unknown function handling
    {
        float start = getTimeMs38();
        ScriptFunctions funcs;
        bool ok = true;

        ok = ok && !funcs.hasFunction(static_cast<FunctionID>(0xFFFF));

        record("ScriptFunctions: Unknown function", ok,
               "Unknown FunctionID returns false", getTimeMs38() - start);
    }

    // Test 4: Quest flow functions
    {
        float start = getTimeMs38();
        QuestFlowController questFlowController;
        ScriptFunctions funcs;
        ExecutionContext ctx;
        QuestRecord questRecord;
        questRecord.formID = 0x0100ABCE;
        questRecord.fullName = "Script VM Quest";
        questRecord.stages.push_back({10});
        questRecord.objectives.push_back({1, "Complete the test objective"});
        questFlowController.registerQuest(questRecord);
        funcs.init(nullptr, nullptr, nullptr, nullptr, &questFlowController);

        const std::vector<ScriptValue> questArgs = {ScriptValue::makeRef(questRecord.formID)};
        bool ok = true;

        FunctionResult startResult = funcs.execute(FunctionID::StartQuest, ctx, questArgs);
        FunctionResult startedResult = funcs.execute(FunctionID::GetQuestStarted, ctx, questArgs);
        FunctionResult stageBeforeResult = funcs.execute(
            FunctionID::GetStageDone,
            ctx,
            {ScriptValue::makeRef(questRecord.formID), ScriptValue::makeInt(10)});
        FunctionResult setStageResult = funcs.execute(
            FunctionID::SetStage,
            ctx,
            {ScriptValue::makeRef(questRecord.formID), ScriptValue::makeInt(10)});
        FunctionResult stageResult = funcs.execute(
            FunctionID::IsQuestStageDone,
            ctx,
            {ScriptValue::makeRef(questRecord.formID), ScriptValue::makeInt(10)});
        FunctionResult getStageDoneResult = funcs.execute(
            FunctionID::GetStageDone,
            ctx,
            {ScriptValue::makeRef(questRecord.formID), ScriptValue::makeInt(10)});
        FunctionResult setObjectiveResult = funcs.execute(
            FunctionID::SetObjectiveCompleted,
            ctx,
            {ScriptValue::makeRef(questRecord.formID), ScriptValue::makeInt(1)});
        FunctionResult objectiveResult = funcs.execute(
            FunctionID::GetObjectiveCompleted,
            ctx,
            {ScriptValue::makeRef(questRecord.formID), ScriptValue::makeInt(1)});
        FunctionResult completeResult = funcs.execute(FunctionID::CompleteQuest, ctx, questArgs);
        FunctionResult completedResult = funcs.execute(FunctionID::GetQuestCompleted, ctx, questArgs);

        ok = ok && startResult.success && startResult.returnValue.intVal == 1;
        ok = ok && startedResult.success && startedResult.returnValue.intVal == 1;
        // StartQuest 0x529820 only sets running bit0; no initial stage (v1022).
        ok = ok && stageBeforeResult.success && stageBeforeResult.returnValue.intVal == 0;
        ok = ok && setStageResult.success && setStageResult.returnValue.intVal == 1;
        ok = ok && stageResult.success && stageResult.returnValue.intVal == 1;
        ok = ok && getStageDoneResult.success && getStageDoneResult.returnValue.intVal == 1;
        ok = ok && setObjectiveResult.success && setObjectiveResult.returnValue.intVal == 1;
        ok = ok && objectiveResult.success && objectiveResult.returnValue.intVal == 1;
        ok = ok && completeResult.success && completeResult.returnValue.intVal == 1;
        ok = ok && completedResult.success && completedResult.returnValue.intVal == 1;

        record("ScriptFunctions: Quest flow", ok,
               "Start, SetStage exact GetStageDone, complete objective, and complete quest",
               getTimeMs38() - start);
    }

    // Test 5: Quest stage round trip
    {
        float start = getTimeMs38();
        QuestFlowController questFlowController;
        ScriptFunctions funcs;
        ExecutionContext ctx;
        bool ok = true;

        funcs.init(nullptr, nullptr, nullptr, nullptr, &questFlowController);

        const uint32_t questFormID = 0x0100ABCD;
        QuestRecord questRecord;
        questRecord.formID = questFormID;
        QuestStageEntry s20;
        s20.stageIndex = 20;
        questRecord.stages.push_back(s20);
        questFlowController.registerQuest(questRecord);
        FunctionResult setResult = funcs.execute(
            FunctionID::SetStage,
            ctx,
            {ScriptValue::makeRef(questFormID), ScriptValue::makeInt(20)});
        FunctionResult getResult = funcs.execute(
            FunctionID::GetStage,
            ctx,
            {ScriptValue::makeRef(questFormID)});
        // 0x529AC0 returns al=1 whenever an entry matches, even when entry+1
        // already suppresses re-resolution (v1022 §2.2/2.3).
        FunctionResult repeatedSetResult = funcs.execute(
            FunctionID::SetStage,
            ctx,
            {ScriptValue::makeRef(questFormID), ScriptValue::makeInt(20)});
        FunctionResult missingSetResult = funcs.execute(
            FunctionID::SetStage,
            ctx,
            {ScriptValue::makeRef(questFormID), ScriptValue::makeInt(99)});

        ok = ok && setResult.success && setResult.returnValue.intVal == 1;
        ok = ok && getResult.success && getResult.returnValue.intVal == 20;
        ok = ok && repeatedSetResult.success && repeatedSetResult.returnValue.intVal == 1;
        ok = ok && !missingSetResult.success && missingSetResult.returnValue.intVal == 0;

        record("ScriptFunctions: SetStage/GetStage", ok,
               "Persist monotonic stage and reject unmatched stage", getTimeMs38() - start);
    }

    // Test 6: Inventory function round trip and input validation
    {
        float start = getTimeMs38();
        InventoryManager inventory_manager;
        ScriptFunctions funcs;
        ExecutionContext ctx;
        bool ok = inventory_manager.initialize();

        funcs.init(nullptr, nullptr, nullptr, &inventory_manager);

        FunctionResult initial_count = funcs.execute(
            FunctionID::GetItemCount, ctx, {ScriptValue::makeRef(201)});
        FunctionResult add_result = funcs.execute(
            FunctionID::AddItem,
            ctx,
            {ScriptValue::makeRef(201), ScriptValue::makeInt(2)});
        FunctionResult added_count = funcs.execute(
            FunctionID::GetItemCount, ctx, {ScriptValue::makeRef(201)});
        FunctionResult remove_result = funcs.execute(
            FunctionID::RemoveItem,
            ctx,
            {ScriptValue::makeRef(201), ScriptValue::makeInt(2)});
        FunctionResult removed_count = funcs.execute(
            FunctionID::GetItemCount, ctx, {ScriptValue::makeRef(201)});
        FunctionResult invalid_count = funcs.execute(
            FunctionID::AddItem,
            ctx,
            {ScriptValue::makeRef(201), ScriptValue::makeInt(0)});
        FunctionResult missing_item = funcs.execute(
            FunctionID::AddItem,
            ctx,
            {ScriptValue::makeRef(0x0BADF00D), ScriptValue::makeInt(1)});

        ok = ok && initial_count.success && initial_count.returnValue.intVal == 5;
        ok = ok && add_result.success && add_result.returnValue.intVal == 1;
        ok = ok && added_count.success && added_count.returnValue.intVal == 7;
        ok = ok && remove_result.success && remove_result.returnValue.intVal == 1;
        ok = ok && removed_count.success && removed_count.returnValue.intVal == 5;
        ok = ok && !invalid_count.success && !missing_item.success;

        record("ScriptFunctions: Inventory", ok,
               "Add, remove, count, and reject invalid items", getTimeMs38() - start);
    }

    // Test 7: Actor functions reject unresolved references
    {
        float start = getTimeMs38();
        ScriptFunctions funcs;
        ExecutionContext ctx;
        NpcManager npc_manager;
        bool ok = true;

        auto npc = npc_manager.createNPC("Script Actor", glm::vec3(0.0f, 0.0f, 0.0f));
        auto target_npc = npc_manager.createNPC("Script Target", glm::vec3(2.0f, 3.0f, 4.0f));
        ok = ok && npc != nullptr;
        ok = ok && target_npc != nullptr;
        if (npc) {
            npc->status.currentHealth = 100.0f;
            npc->status.maxHealth = 100.0f;
            npc->inCombat = true;
            ctx.setSelfRef(npc->npcId);
        }
        funcs.init(nullptr, nullptr, &npc_manager, nullptr);

        FunctionResult health_result = funcs.execute(FunctionID::GetHealth, ctx, {});
        FunctionResult set_health_result = funcs.execute(
            FunctionID::SetHealth, ctx, {ScriptValue::makeFloat(50.0f)});
        FunctionResult dead_result = funcs.execute(FunctionID::IsDead, ctx, {});
        FunctionResult get_dead_result = funcs.execute(FunctionID::GetDead, ctx, {});
        FunctionResult combat_result = funcs.execute(FunctionID::IsInCombat, ctx, {});
        FunctionResult set_pos_result = funcs.execute(
            FunctionID::SetPos, ctx, {ScriptValue::makeInt(0), ScriptValue::makeFloat(2.0f)});
        FunctionResult get_pos_result = funcs.execute(
            FunctionID::GetPos, ctx, {ScriptValue::makeInt(0)});
        FunctionResult distance_result = funcs.execute(
            FunctionID::GetDistance, ctx, {ScriptValue::makeRef(target_npc->npcId)});
        FunctionResult move_result = funcs.execute(
            FunctionID::MoveTo, ctx, {ScriptValue::makeRef(target_npc->npcId)});

        ok = ok && health_result.success && health_result.returnValue.floatVal == 100.0f;
        ok = ok && set_health_result.success && npc->status.currentHealth == 50.0f;
        ok = ok && dead_result.success && dead_result.returnValue.intVal == 0;
        ok = ok && get_dead_result.success && get_dead_result.returnValue.intVal == 0;
        ok = ok && combat_result.success && combat_result.returnValue.intVal == 1;
        ok = ok && set_pos_result.success && get_pos_result.success;
        ok = ok && get_pos_result.returnValue.floatVal == 2.0f;
        ok = ok && distance_result.success && distance_result.returnValue.floatVal == 5.0f;
        ok = ok && move_result.success && npc->position.x == target_npc->position.x;
        ok = ok && npc->position.y == target_npc->position.y;
        ok = ok && npc->position.z == target_npc->position.z;

        ctx.setSelfRef(0x0BADF00D);
        FunctionResult unresolved_result = funcs.execute(FunctionID::GetHealth, ctx, {});
        ok = ok && !unresolved_result.success;

        record("ScriptFunctions: Actor resolution", ok,
               "Read and modify NPC state while rejecting unresolved references",
               getTimeMs38() - start);
    }
}

// ============================================
// Test ScriptManager
// ============================================
void ScriptVMTests::testScriptManager() {
    TEST_LOGI("--- Testing ScriptManager ---");

    // Test 1: Manager initialization
    {
        float start = getTimeMs38();
        ScriptManager mgr;
        bool ok = true;

        mgr.init(nullptr, nullptr, nullptr, nullptr);

        // Should not crash
        mgr.update(0.016f);

        record("ScriptManager: Initialization", ok,
               "Init and update without crash", getTimeMs38() - start);
    }

    // Test 2: Script loading
    {
        float start = getTimeMs38();
        ScriptManager mgr;
        bool ok = true;

        mgr.init(nullptr, nullptr, nullptr, nullptr);

        ScriptData script;
        script.formID = 0x12345678;
        script.editorID = "TestScript";
        script.scriptType = ScriptType::Object;
        script.bytecode = {0x00, 0x00}; // STOP

        mgr.addScript(script);

        // Script should be loaded but not running
        ok = ok && !mgr.isScriptRunning(0x12345678, 0);

        record("ScriptManager: Script loading", ok,
               "Load script by FormID", getTimeMs38() - start);
    }

    // Test 3: Global variables
    {
        float start = getTimeMs38();
        ScriptManager mgr;
        bool ok = true;

        mgr.init(nullptr, nullptr, nullptr, nullptr);

        mgr.setGlobalVariable(0x100, ScriptValue::makeInt(42));
        mgr.setGlobalVariable(0x101, ScriptValue::makeFloat(3.14f));

        ScriptValue v0 = mgr.getGlobalVariable(0x100);
        ScriptValue v1 = mgr.getGlobalVariable(0x101);

        ok = ok && (v0.intVal == 42);
        ok = ok && (std::abs(v1.floatVal - 3.14f) < 0.001f);

        record("ScriptManager: Global variables", ok,
               "Set/get global variables", getTimeMs38() - start);
    }

    // Test 4: Script stop
    {
        float start = getTimeMs38();
        ScriptManager mgr;
        bool ok = true;

        mgr.init(nullptr, nullptr, nullptr, nullptr);

        ScriptData script;
        script.formID = 0xAAAAAAAA;
        script.editorID = "StopTest";
        script.scriptType = ScriptType::Object;
        script.bytecode = {0x00, 0x00};

        mgr.addScript(script);
        mgr.stopScript(0xAAAAAAAA, 0);

        ok = ok && !mgr.isScriptRunning(0xAAAAAAAA, 0);

        record("ScriptManager: Script stop", ok,
               "Stop script by FormID", getTimeMs38() - start);
    }

    // Test 5: Inline script ownership and duplicate rejection
    {
        float start = getTimeMs38();
        ScriptManager mgr;
        mgr.init(nullptr, nullptr, nullptr, nullptr);

        ScriptData script;
        script.bytecode = {0x00, 0x00, 0x00, 0x00};
        const InlineScriptKey key{0x0100ABCD, 20, 0};

        const int firstStart = mgr.startInlineScript(script, key, 0x0100ABCD);
        const int duplicateStart = mgr.startInlineScript(script, key, 0x0100ABCD);
        const bool started = firstStart >= 0 && duplicateStart == -1 &&
                             mgr.getActiveScriptCount() == 1;

        mgr.update(0.0f);
        const bool ok = started && mgr.getActiveScriptCount() == 0;

        record("ScriptManager: Inline script", ok,
               "Own inline data and reject duplicate stage scripts", getTimeMs38() - start);
    }

    // Test 6: Quest stage indices use the on-disk u16 width.
    {
        float start = getTimeMs38();
        QuestStageEntry stage;
        const uint8_t rawStage[] = {0xC8, 0x00};
        const bool ok = QuestRecordParser::parseStageEntry(
                            rawStage, sizeof(rawStage), stage) &&
                        stage.stageIndex == 200;

        record("ScriptManager: Quest stage index", ok,
               "Parse u16 INDX stage indices", getTimeMs38() - start);
    }

    // Test 7: 0x52B080 resolves a stage entry once (entry+1); unmatched stages
    // are rejected. 0x52ADF0 date guard and block CTDA run only after SetStage.
    {
        float start = getTimeMs38();
        QuestManager questManager;
        ScriptManager scriptManager;
        QuestStageManager stageManager;
        scriptManager.init(&questManager, nullptr, nullptr, nullptr);
        stageManager.initialize(&questManager, &scriptManager, nullptr, nullptr);

        QuestRecord quest;
        quest.formID = 0x0100ABCD;
        QuestStageEntry stage;
        stage.stageIndex = 10;
        QuestStageBlock block;
        block.scriptIndex = 0;
        block.qsdtFlags = 0x01;
        block.script.bytecode = {0x00, 0x00, 0x00, 0x00};
        stage.blocks.push_back(block);
        QuestStageBlock repeatableBlock;
        repeatableBlock.scriptIndex = 1;
        repeatableBlock.script.bytecode = {0x00, 0x00, 0x00, 0x00};
        stage.blocks.push_back(repeatableBlock);
        quest.stages.push_back(stage);
        stageManager.registerQuest(quest);

        const bool firstTransition = stageManager.setStage(quest.formID, 10);
        const bool firstStarted = scriptManager.getActiveScriptCount() == 2;
        const bool movedAway = stageManager.setStage(quest.formID, 20);
        const bool returned = stageManager.setStage(quest.formID, 10);
        const bool noDuplicate = scriptManager.getActiveScriptCount() == 2;

        const bool ok = firstTransition && firstStarted && !movedAway && returned &&
                        noDuplicate;
        record("QuestStageManager: entry+1 resolve gate", ok,
               "Resolve stage blocks once; reject unmatched stages and repeats",
               getTimeMs38() - start);
    }

    // Test 7b: QUST DATA byte 0 is copied to TESQuest+0x3C at load, so bit0
    // (Start Game Enabled) is already the running flag before any SetStage.
    {
        float start = getTimeMs38();
        QuestManager questManager;
        QuestStageManager stageManager;
        bool ok = stageManager.initialize(&questManager, nullptr, nullptr, nullptr);

        QuestRecord enabled;
        enabled.formID = 0x0100B001;
        enabled.questFlags = 0x01;
        stageManager.registerQuest(enabled);

        QuestRecord disabled;
        disabled.formID = 0x0100B002;
        disabled.questFlags = 0x00;
        stageManager.registerQuest(disabled);

        QuestRecord repeated;
        repeated.formID = 0x0100B003;
        repeated.questFlags = 0x09;  // bit0 running + bit3 repeated stages
        stageManager.registerQuest(repeated);

        ok = ok && stageManager.isQuestRunning(enabled.formID) &&
             !stageManager.isQuestRunning(disabled.formID) &&
             stageManager.isQuestRunning(repeated.formID) &&
             stageManager.canReResolve(repeated.formID) &&
             !stageManager.canReResolve(enabled.formID);
        record("QuestStageManager: DATA bit0 initial running", ok,
               "QUST DATA flags initialise running bit before SetStage",
               getTimeMs38() - start);
    }

    // Test 8: QUST subrecords follow the on-disk layout, not the old
    // QSTN/QSTF/QSTR shape. INDX is a u16 stage, QSDT opens a block, CNAM is
    // block-level journal text, and CTDA belongs to the nearest preceding
    // owner (QSTA, QSDT or the quest-level run after DATA).
    {
        float start = getTimeMs38();

        auto appendSub = [](std::vector<uint8_t>& out, const char* type,
                            const std::vector<uint8_t>& body) {
            out.insert(out.end(), type, type + 4);
            const uint16_t size = static_cast<uint16_t>(body.size());
            out.push_back(static_cast<uint8_t>(size & 0xFF));
            out.push_back(static_cast<uint8_t>((size >> 8) & 0xFF));
            out.insert(out.end(), body.begin(), body.end());
        };
        auto ascii = [](const char* text) {
            return std::vector<uint8_t>(text, text + std::strlen(text));
        };

        std::vector<uint8_t> questBytes;
        appendSub(questBytes, "EDID", ascii("TestQuest"));
        appendSub(questBytes, "DATA", {0x01, 0x3C});
        // Quest-level condition: runs after DATA, before the first INDX.
        appendSub(questBytes, "CTDA", std::vector<uint8_t>(24, 0x00));
        // Stage 10 with one run-once block carrying bytecode and journal text.
        appendSub(questBytes, "INDX", {0x0A, 0x00});
        appendSub(questBytes, "QSDT", {0x01});
        appendSub(questBytes, "SCHR", std::vector<uint8_t>(20, 0x00));
        appendSub(questBytes, "SCDA", {0x00, 0x00, 0x00, 0x00});
        appendSub(questBytes, "CNAM", ascii("Stage ten journal"));
        appendSub(questBytes, "CTDA", std::vector<uint8_t>(24, 0x00));
        // Stage 20 with a repeatable block and no bytecode.
        appendSub(questBytes, "INDX", {0x14, 0x00});
        appendSub(questBytes, "QSDT", {0x00});
        appendSub(questBytes, "SCHR", std::vector<uint8_t>(20, 0x00));
        appendSub(questBytes, "CNAM", ascii("Stage twenty journal"));

        QuestRecord quest;
        const bool parsed =
            QuestRecordParser::parse(questBytes.data(), questBytes.size(), quest);

        const bool ok = parsed && quest.editorID == "TestQuest" &&
                        quest.questFlags == 0x01 && quest.priority == 0x3C &&
                        quest.conditions.size() == 1 && quest.stages.size() == 2 &&
                        quest.stages[0].stageIndex == 10 &&
                        quest.stages[1].stageIndex == 20 &&
                        quest.stages[0].blocks.size() == 1 &&
                        quest.stages[0].blocks[0].scriptIndex == 0 &&
                        quest.stages[0].blocks[0].runsOnce() &&
                        quest.stages[0].blocks[0].hasBytecode() &&
                        quest.stages[0].blocks[0].logText == "Stage ten journal" &&
                        quest.stages[0].blocks[0].conditions.size() == 1 &&
                        quest.stages[1].blocks.size() == 1 &&
                        !quest.stages[1].blocks[0].runsOnce() &&
                        !quest.stages[1].blocks[0].hasBytecode() &&
                        quest.stages[1].blocks[0].logText == "Stage twenty journal" &&
                        quest.stages[0].isCompletionStage() &&
                        !quest.stages[1].isCompletionStage();

        record("ScriptManager: Quest record layout", ok,
               "Parse INDX/QSDT/CNAM/CTDA owners from the on-disk QUST shape",
               getTimeMs38() - start);
    }

    // Test 9: INFO subrecords follow the measured layout. DATA is 3 bytes
    // (byte 0 = topic category, byte 1 = per-INFO flags), TRDT is 16 bytes
    // (byte 0 = emotion type, byte 4 = emotion value, byte 12 = 1-based
    // response ordinal) and carries no speaker FormID, NAM2 is an acting
    // direction rather than player-facing text, and faction/quest requirements
    // come from CTDA because ANAM/CNAM/QSTN never occur in INFO.
    {
        float start = getTimeMs38();

        auto appendSub = [](std::vector<uint8_t>& out, const char* type,
                            const std::vector<uint8_t>& body) {
            out.insert(out.end(), type, type + 4);
            const uint16_t size = static_cast<uint16_t>(body.size());
            out.push_back(static_cast<uint8_t>(size & 0xFF));
            out.push_back(static_cast<uint8_t>((size >> 8) & 0xFF));
            out.insert(out.end(), body.begin(), body.end());
        };
        auto ascii = [](const char* text) {
            return std::vector<uint8_t>(text, text + std::strlen(text));
        };
        auto u32le = [](uint32_t value) {
            return std::vector<uint8_t>{
                static_cast<uint8_t>(value & 0xFF),
                static_cast<uint8_t>((value >> 8) & 0xFF),
                static_cast<uint8_t>((value >> 16) & 0xFF),
                static_cast<uint8_t>((value >> 24) & 0xFF)};
        };

        ESMRecord infoRec;
        infoRec.recType[0] = 'I';
        infoRec.recType[1] = 'N';
        infoRec.recType[2] = 'F';
        infoRec.recType[3] = 'O';
        infoRec.formID = 0x00012345;

        auto addSub = [&](const char* type, const std::vector<uint8_t>& body) {
            SubRecord sub;
            std::memcpy(sub.tag, type, 4);
            sub.data = body;
            infoRec.subRecords.push_back(std::move(sub));
        };

        addSub("NAM1", ascii("Greetings, traveler."));
        addSub("NAM2", ascii("Lucien Lachance -- sinister"));
        // DATA: type=1, nextSpeaker=1, flags=0x0A (xEdit Type/NextSpeaker/Flags).
        addSub("DATA", {0x01, 0x01, 0x0A});
        // TRDT: emotion type 3, emotion value 50, ordinal 2, filler 0xCD.
        std::vector<uint8_t> trdt(16, 0x00);
        trdt[0] = 0x03;
        trdt[4] = 0x32;
        trdt[12] = 0x02;
        trdt[13] = 0xCD;
        trdt[14] = 0xCD;
        trdt[15] = 0xCD;
        addSub("TRDT", trdt);
        addSub("QSTI", u32le(0x0000ABCD));
        // CTDA: GetFactionRank (73) >= 3 against faction 0x0000BEEF.
        // Real 0x14-byte on-disk layout: flag@0 (op3 GreaterEqual = 3<<5),
        // float@4, u16 function index@8, param1@12, param2@16.
        std::vector<uint8_t> ctda(20, 0x00);
        ctda[0] = 0x60;
        const float rank = 3.0f;
        std::memcpy(ctda.data() + 4, &rank, 4);
        const uint16_t factionRankFunction = 73;
        std::memcpy(ctda.data() + 8, &factionRankFunction, 2);
        const uint32_t factionFormID = 0x0000BEEF;
        std::memcpy(ctda.data() + 12, &factionFormID, 4);
        addSub("CTDA", ctda);

        InfoData info;
        decodeInfoRecord(infoRec, info);

        const bool ok = info.formID == 0x00012345 &&
                        info.responseText == "Greetings, traveler." &&
                        info.actingNotes == "Lucien Lachance -- sinister" &&
                        info.responseType == 0x01 && info.nextSpeaker == 0x01 &&
                        info.infoFlags == 0x0A &&
                        info.emotionType == 3 && info.emotionValue == 50 &&
                        info.responseNumber == 2 &&
                        info.questFormID == 0x0000ABCD &&
                        info.factionFormID == 0x0000BEEF &&
                        info.factionRank == 3;

        record("ScriptManager: INFO record layout", ok,
               "Read DATA/TRDT/CTDA from the on-disk INFO shape and keep NAM2 out of player text",
               getTimeMs38() - start);
    }
}

// ============================================
// Debugger (breakpoints, stepping, inspection)
// ============================================
void ScriptVMTests::testScriptDebugger() {
    TEST_LOGI("--- Testing ScriptVM debugger ---");

    // Test 1: a breakpoint stops before its instruction executes
    {
        const float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        bool ok = true;

        // PUSH_INT 10, PUSH_INT 20, ADD (offset 16), STOP (offset 20)
        ScriptData script;
        script.bytecode = {
            0x12, 0x00, 0x04, 0x00, 0x0A, 0x00, 0x00, 0x00,
            0x12, 0x00, 0x04, 0x00, 0x14, 0x00, 0x00, 0x00,
            0x01, 0x00, 0x00, 0x00,
            0x00, 0x00, 0x00, 0x00
        };

        vm.setBreakpoint(&script, 16, true);
        ctx.init(&script);
        ctx.setRunning(true);

        const VMResult hit = vm.execute(ctx);
        ok = ok && hit == VMResult::Breakpoint;
        ok = ok && ctx.getPC() == 16;
        ok = ok && ctx.stackSize() == 2;  // ADD did not run

        vm.clearBreakpoints();
        const VMResult finished = vm.execute(ctx);
        ok = ok && finished == VMResult::Success;
        ok = ok && ctx.popStack().intVal == 30;

        record("ScriptVM debugger: breakpoint", ok,
               "Stop before the breakpoint instruction, resume cleanly",
               getTimeMs38() - start);
    }

    // Test 2: instruction walk and PC-marked range disassembly
    {
        const float start = getTimeMs38();
        ScriptData script;
        script.bytecode = {
            0x1C, 0x00, 0x08, 0x00,                          // SCDA marker
            0x12, 0x00, 0x04, 0x00, 0x2A, 0x00, 0x00, 0x00,  // PUSH_INT 42
            0x00, 0x00, 0x00, 0x00                           // STOP
        };

        const std::vector<uint32_t> offsets =
            ScriptDisasm::instructionOffsets(script.bytecode.data(), script.bytecode.size());
        bool ok = offsets.size() == 3 &&
                  offsets[0] == 0 && offsets[1] == 4 && offsets[2] == 12;

        const uint32_t next = ScriptDisasm::nextInstructionOffset(
            script.bytecode.data(), script.bytecode.size(), 0);
        ok = ok && next == 4;

        const std::string view = ScriptDisasm::disassembleRange(
            script.bytecode.data(), script.bytecode.size(), 4, 16, 4);
        ok = ok && view.find(">> 0004: PUSH_INT 42") != std::string::npos;
        ok = ok && view.find("STOP") != std::string::npos;
        ok = ok && view.find("SCDA_MARKER") == std::string::npos;

        record("ScriptDisasm: instruction walk", ok,
               "Marker length word and PC-marked range output", getTimeMs38() - start);
    }

    // Test 3: breakpoint -> paused -> step -> resume -> completion
    {
        const float start = getTimeMs38();
        ScriptManager mgr;
        mgr.init(nullptr, nullptr, nullptr, nullptr);

        ScriptData script;
        script.formID = 0x0100BEEF;
        script.editorID = "DebugTarget";
        script.bytecode = {
                    0x12, 0x00, 0x04, 0x00, 0x05, 0x00, 0x00, 0x00,
                    0x12, 0x00, 0x04, 0x00, 0x07, 0x00, 0x00, 0x00,
                    0x01, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00
                };
        mgr.addScript(script);
        const int started = mgr.startScript(script.formID, 0x14);
        bool ok = started == 0;

        const std::string set = mgr.debugToggleBreakpoint(0, 16);
        ok = ok && set.find("Breakpoint set") != std::string::npos;

        mgr.update(0.016f);
        ok = ok && mgr.getActiveScriptCount() == 1;
        ok = ok && mgr.debugListScripts().find("paused") != std::string::npos;
        ok = ok && mgr.debugScriptInfo(0).find("<== current") != std::string::npos;

        const std::string step = mgr.debugStepScript(0);
        ok = ok && step.find("Stepped [0] 0x0010") != std::string::npos;
        ok = ok && step.find("ADD") != std::string::npos;

        const std::string resumed = mgr.debugResumeScript(0);
        ok = ok && resumed.find("Resumed [0]") != std::string::npos;
        ok = ok && resumed.find("script completed") != std::string::npos;
        ok = ok && mgr.getActiveScriptCount() == 0;

        record("ScriptManager debugger: break -> step -> resume", ok,
               "Pause on breakpoint, single-step, resume past it", getTimeMs38() - start);
    }

    // Test 4: variable and global inspection
    {
        const float start = getTimeMs38();
        ScriptManager mgr;
        mgr.init(nullptr, nullptr, nullptr, nullptr);

        ScriptData script;
        script.formID = 0x0100CAFE;
        script.editorID = "VarTarget";
        script.lastVarIndex = 1;
        ScriptVariable counter;
        counter.index = 0;
        counter.name = "counter";
        counter.type = ScriptValue::Type::Integer;
        script.variables.push_back(counter);
        script.bytecode = {0x00, 0x00, 0x00, 0x00};
        mgr.addScript(script);
        mgr.startScript(script.formID, 0x14);

        const std::string vars = mgr.debugScriptVariables(0);
        bool ok = vars.find("[0] counter = 0 (int)") != std::string::npos;
        ok = ok && vars.find("[1] (unnamed)") != std::string::npos;

        ok = ok && mgr.debugSetGlobal(0x100, "7").find("= 7 (int)") != std::string::npos;
        ok = ok && mgr.debugSetGlobal(0x101, "2.5").find("(float)") != std::string::npos;
        ok = ok && mgr.debugGetGlobal(0x100).find("= 7") != std::string::npos;
        ok = ok && mgr.debugGetGlobal(0x999).find("not set") != std::string::npos;
        ok = ok && mgr.debugSetGlobal(0x100, "abc").find("Invalid value") != std::string::npos;
        ok = ok && mgr.debugListGlobals().find("0x00000101") != std::string::npos;

        record("ScriptManager debugger: vars/globals", ok,
               "Named locals, global get/set and validation", getTimeMs38() - start);
    }

    // Test 5: fault PC and script run command
    {
        const float start = getTimeMs38();
        ScriptVM vm;
        ExecutionContext ctx;
        ScriptData script;
        script.bytecode = {0x01, 0x00, 0x00, 0x00};  // ADD on an empty stack
        ctx.init(&script);
        ctx.setRunning(true);

        const VMResult result = vm.execute(ctx);
        bool ok = result == VMResult::Error;
        ok = ok && vm.getLastErrorPC() == 0;
        ok = ok && vm.getLastError().find("underflow") != std::string::npos;

        ScriptManager mgr;
        mgr.init(nullptr, nullptr, nullptr, nullptr);
        ScriptData runnable;
        runnable.formID = 0x0100F00D;
        runnable.editorID = "Runnable";
        runnable.bytecode = {0x00, 0x00, 0x00, 0x00};
        mgr.addScript(runnable);

        ok = ok && mgr.debugRunScript(0x0100DEAD, 0).find("not loaded") != std::string::npos;
        ok = ok && mgr.debugRunScript(0x0100F00D, 0x14).find("Started [0]") != std::string::npos;
        ok = ok && mgr.debugRunScript(0x0100F00D, 0x14).find("already running") != std::string::npos;
        mgr.update(0.0f);
        ok = ok && mgr.getActiveScriptCount() == 0;

        record("ScriptVM debugger: fault PC and run", ok,
               "Error PC points at the faulting instruction; scriptrun guards",
               getTimeMs38() - start);
    }
}

// ============================================
// Native SCDA decoder
// ============================================
namespace {

void appendU16(std::vector<uint8_t>& out, uint16_t value) {
    out.push_back(static_cast<uint8_t>(value & 0xFF));
    out.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
}

void appendU32(std::vector<uint8_t>& out, uint32_t value) {
    for (int i = 0; i < 4; ++i) {
        out.push_back(static_cast<uint8_t>((value >> (8 * i)) & 0xFF));
    }
}

void appendInstruction(std::vector<uint8_t>& out, uint16_t opcode,
                       const std::vector<uint8_t>& payload) {
    appendU16(out, opcode);
    appendU16(out, static_cast<uint16_t>(payload.size()));
    out.insert(out.end(), payload.begin(), payload.end());
}

void appendMarker(std::vector<uint8_t>& out, uint16_t meta) {
    appendU16(out, NATIVE_SCDA_MARKER_OPCODE);
    appendU16(out, meta);
}

} // namespace

void ScriptVMTests::testNativeScdaDecoder() {
    // Test 1: the call reference selector is always 4 bytes
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> code;
        appendMarker(code, 37);
        appendInstruction(code, 0x0019, {});

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 2 &&
                        result.instructions[0].isMarker &&
                        result.instructions[0].encodedLength == 4 &&
                        result.instructions[0].referenceIndex == 37 &&
                        result.instructions[1].opcode == 0x0019;
        record("NativeScda: call ref selector", ok,
               "The selector index is read and its 4 bytes are always consumed",
               getTimeMs38() - start);
    }

    // Test 2: Begin body length lets the decoder skip the whole block
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendU16(body, 0x0000);  // gamemode
        appendU16(body, 0);       // body length patched below
        appendU32(body, 0);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x0010, body);
        appendInstruction(code, 0x0011, {});

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 2 &&
                        result.instructions[0].isStructural &&
                        result.instructions[0].blockType == 0x0000 &&
                        result.instructions[1].opcode == 0x0011;
        record("NativeScda: Begin block", ok,
               "Begin payload exposes block type and body length",
               getTimeMs38() - start);
    }

    // Test 2b: A six byte Begin payload is the dominant retail shape. The
    // trailing word and the argument list are optional, so only blockType and
    // bodyLength are required. Rejecting these dropped 1,556 of 2,393 records.
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 0x0000);  // gamemode
        appendU16(payload, 0x00db);  // body length
        appendU16(payload, 0);       // trailing word, no argument list

        std::vector<uint8_t> code;
        appendInstruction(code, 0x0010, payload);
        appendInstruction(code, 0x0011, {});

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 2 &&
                        result.instructions[0].isStructural &&
                        result.instructions[0].blockType == 0x0000 &&
                        result.instructions[0].bodyLength == 0x00db &&
                        result.instructions[1].opcode == 0x0011;
        record("NativeScda: six byte Begin payload", ok,
               "Begin accepts the minimal blockType and bodyLength payload",
               getTimeMs38() - start);
    }

    // Test 3: If expression length must equal payload length minus 4
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 1);   // compiler metadata
        appendU16(payload, 3);   // expression length
        payload.push_back('n');
        payload.push_back(0x01);
        payload.push_back(0x00);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x0016, payload);
        appendInstruction(code, 0x0019, {});

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 2 &&
                        result.instructions[0].meta == 1 &&
                        result.instructions[0].expression.size() == 3;
        record("NativeScda: If expression", ok,
               "If payload splits into metadata and expression bytes",
               getTimeMs38() - start);
    }

    // Test 4: Else is exactly 2 bytes
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 1);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x0017, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        result.instructions[0].meta == 1;
        record("NativeScda: Else is 2 bytes", ok,
               "Else carries a single metadata word",
               getTimeMs38() - start);
    }

    // Test 5: SetStage SQ07 100 -> [2][<r3>][n 100]
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 2);
        payload.push_back('r');
        appendU16(payload, 3);
        payload.push_back('n');
        appendU32(payload, 100);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x1039, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        result.instructions[0].tokens.size() == 2 &&
                        result.instructions[0].tokens[0].kind == NativeTokenKind::Variable &&
                        result.instructions[0].tokens[0].typeChar == 'r' &&
                        result.instructions[0].tokens[0].index == 3 &&
                        result.instructions[0].tokens[1].kind == NativeTokenKind::Integer &&
                        result.instructions[0].tokens[1].intValue == 100 &&
                        !result.instructions[0].hasImplicitSelf;
        record("NativeScda: SetStage tokens", ok,
               "SetStage decodes as a reference and an integer literal",
               getTimeMs38() - start);
    }

    // Test 6: AddItem with a reference property operand. The declared count
    // counts operands, so the reference and its member fold into one token and
    // the token count matches argc exactly.
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 2);
        payload.push_back('r');
        appendU16(payload, 2);
        payload.push_back('r');
        appendU16(payload, 3);
        payload.push_back('s');
        appendU16(payload, 5);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x1002, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        result.instructions[0].tokens.size() == 2 &&
                        !result.instructions[0].hasImplicitSelf &&
                        result.instructions[0].tokens[1].hasMember &&
                        result.instructions[0].tokens[1].memberIndex == 5 &&
                        result.instructions[0].declaredArgumentCount == 2;
        record("NativeScda: reference property operand", ok,
               "A reference and its member fold into one operand",
               getTimeMs38() - start);
    }

    // Test 7: bare u16 tokens are not limited to values below 0x20
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 2);
        appendU16(payload, 0x0021);  // Aggression
        payload.push_back('n');
        appendU32(payload, 5);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x100F, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        result.instructions[0].tokens.size() == 2 &&
                        result.instructions[0].tokens[0].kind == NativeTokenKind::BareU16 &&
                        result.instructions[0].tokens[0].intValue == 0x0021;
        record("NativeScda: bare u16 actor value", ok,
               "Actor value codes above 0x20 must decode as bare u16 tokens",
               getTimeMs38() - start);
    }

    // Test 8: MoveTo accepts only [1][<r>]
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 1);
        payload.push_back('r');
        appendU16(payload, 4);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x109E, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        result.instructions[0].tokens.size() == 1 &&
                        result.instructions[0].tokens[0].kind == NativeTokenKind::Variable;
        record("NativeScda: MoveTo single reference", ok,
               "MoveTo payload is a single reference token",
               getTimeMs38() - start);
    }

    // Test 8b: MoveTo accepts exactly the four shapes the compiler emits and
    // reads the offsets in source order x, y, z. The one-offset form lands in x
    // with y and z left at zero, and no shape carries a cell reference.
    {
        const float start = getTimeMs38();

        auto decodeMoveTo = [](const std::vector<uint8_t>& payload,
                               NativeMoveToArguments& args) {
            std::vector<uint8_t> code;
            appendInstruction(code, 0x109E, payload);
            const NativeDecodeResult result = decodeNativeScda(code);
            if (!result.success || result.instructions.size() != 1) return false;
            return decodeNativeMoveToArguments(result.instructions[0], args);
        };

        auto refToken = [](std::vector<uint8_t>& payload) {
            payload.push_back('r');
            appendU16(payload, 4);
        };
        auto doubleToken = [](std::vector<uint8_t>& payload, double value) {
            payload.push_back('z');
            uint64_t bits = 0;
            std::memcpy(&bits, &value, 8);
            for (int i = 0; i < 8; ++i) {
                payload.push_back(static_cast<uint8_t>((bits >> (8 * i)) & 0xFF));
            }
        };
        auto floatVarToken = [](std::vector<uint8_t>& payload, uint16_t index) {
            payload.push_back('f');
            appendU16(payload, index);
        };

        bool ok = true;

        // [1][<r>] ? no offsets
        {
            std::vector<uint8_t> payload;
            appendU16(payload, 1);
            refToken(payload);
            NativeMoveToArguments args;
            ok = ok && decodeMoveTo(payload, args) && args.valid &&
                 !args.hasOffsets && args.offsetCount == 0;
        }

        // [2][<r>][z] ? x only
        {
            std::vector<uint8_t> payload;
            appendU16(payload, 2);
            refToken(payload);
            doubleToken(payload, 20.0);
            NativeMoveToArguments args;
            ok = ok && decodeMoveTo(payload, args) && args.valid &&
                 args.hasOffsets && args.offsetCount == 1 &&
                 args.offsetIsLiteral[0] && args.offsetLiterals[0] == 20.0f &&
                 !args.offsetIsLiteral[1] && !args.offsetIsLiteral[2];
        }

        // [4][<r>][z][z][z] ? x y z
        {
            std::vector<uint8_t> payload;
            appendU16(payload, 4);
            refToken(payload);
            doubleToken(payload, 0.0);
            doubleToken(payload, 100.0);
            doubleToken(payload, 0.0);
            NativeMoveToArguments args;
            ok = ok && decodeMoveTo(payload, args) && args.valid &&
                 args.hasOffsets && args.offsetCount == 3 &&
                 args.offsetIsLiteral[0] && args.offsetLiterals[0] == 0.0f &&
                 args.offsetIsLiteral[1] && args.offsetLiterals[1] == 100.0f &&
                 args.offsetIsLiteral[2] && args.offsetLiterals[2] == 0.0f;
        }

        // [4][<r>][f][f][z] ? the shape behind
        // "SEHaskillRef.moveto player x y 0": x and y are float script
        // variables, so only z carries a literal.
        {
            std::vector<uint8_t> payload;
            appendU16(payload, 4);
            refToken(payload);
            floatVarToken(payload, 4);
            floatVarToken(payload, 5);
            doubleToken(payload, 0.0);

            // args.offsetTokens aliases this result's token vector, so the
            // result has to outlive the assertions below. Going through
            // decodeMoveTo would free the tokens before the pointers are read.
            std::vector<uint8_t> code;
            appendInstruction(code, 0x109E, payload);
            const NativeDecodeResult result = decodeNativeScda(code);
            NativeMoveToArguments args;
            ok = ok && result.success && result.instructions.size() == 1 &&
                 decodeNativeMoveToArguments(result.instructions[0], args) &&
                 args.valid &&
                 args.hasOffsets && args.offsetCount == 3 &&
                 !args.offsetIsLiteral[0] && !args.offsetIsLiteral[1] &&
                 args.offsetIsLiteral[2] && args.offsetLiterals[2] == 0.0f &&
                 args.offsetTokens[0] != nullptr &&
                 args.offsetTokens[0]->kind == NativeTokenKind::Variable &&
                 args.offsetTokens[0]->index == 4 &&
                 args.offsetTokens[1] != nullptr &&
                 args.offsetTokens[1]->index == 5;
        }

        // Two offsets never occur, so they must not be accepted.
        {
            std::vector<uint8_t> payload;
            appendU16(payload, 3);
            refToken(payload);
            doubleToken(payload, 10.0);
            doubleToken(payload, 20.0);
            NativeMoveToArguments args;
            ok = ok && !decodeMoveTo(payload, args);
        }

        record("NativeScda: MoveTo offset shapes", ok,
               "MoveTo accepts the four emitted shapes and reads offsets as x, y, z",
               getTimeMs38() - start);
    }

    // Test 9: payload-free commands are bare
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> code;
        appendInstruction(code, 0x1021, {});
        appendInstruction(code, 0x1022, {});
        appendInstruction(code, 0x105E, {});

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 3 &&
                        result.instructions[0].isBare &&
                        result.instructions[1].isBare &&
                        result.instructions[2].isBare;
        record("NativeScda: bare commands", ok,
               "Enable, Disable and Evp carry no payload",
               getTimeMs38() - start);
    }

    // Test 10: MessageBox splits into text, format arguments and buttons
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 1);   // one argument
        appendU16(payload, 4);   // "Yes" plus NUL
        payload.push_back('Y');
        payload.push_back('e');
        payload.push_back('s');
        payload.push_back(0x00);
        appendU16(payload, 0);   // no format arguments
        appendU16(payload, 2);   // two buttons
        appendU16(payload, 1);   // button marker
        appendU16(payload, 4);
        payload.push_back('Y');
        payload.push_back('e');
        payload.push_back('s');
        payload.push_back(0x00);
        appendU16(payload, 1);   // button marker
        appendU16(payload, 3);
        payload.push_back('N');
        payload.push_back('o');
        payload.push_back(0x00);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x1000, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        !result.instructions[0].framingFailed &&
                        result.instructions[0].text == "Yes" &&
                        result.instructions[0].formatArgumentCount == 0 &&
                        result.instructions[0].buttonCount == 2 &&
                        result.instructions[0].buttonTexts.size() == 2 &&
                        result.instructions[0].buttonTexts[0] == "Yes" &&
                        result.instructions[0].buttonTexts[1] == "No";
        record("NativeScda: MessageBox framing", ok,
               "MessageBox splits into text, format arguments and button labels",
               getTimeMs38() - start);
    }

    // Test 10b: Message ends with a zero word
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 1);
        appendU16(payload, 5);
        payload.push_back('H');
        payload.push_back('e');
        payload.push_back('l');
        payload.push_back('l');
        payload.push_back('o');
        appendU16(payload, 0);
        appendU32(payload, 0);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x1059, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        !result.instructions[0].framingFailed &&
                        result.instructions[0].text == "Hello" &&
                        result.instructions[0].formatArgumentCount == 0;
        record("NativeScda: Message framing", ok,
               "Message splits into text, format arguments and a zero word",
               getTimeMs38() - start);
    }

    // Test 10e: a real message whose tail word is not zero
    {
        const float start = getTimeMs38();
        // Payload taken verbatim from Oblivion3.esm: "The lever is stuck and
        // will not budge." carries a nonzero tail word of 5.
        const char* hex =
            "01002600546865206c6576657220697320737475636b20616e642077696c6c20"
            "6e6f742062756467652e000005000000";
        std::vector<uint8_t> payload;
        for (size_t i = 0; hex[i] != '\0' && hex[i + 1] != '\0'; i += 2) {
            const auto nibble = [](char c) -> uint8_t {
                if (c >= '0' && c <= '9') {
                    return static_cast<uint8_t>(c - '0');
                }
                return static_cast<uint8_t>(c - 'a' + 10);
            };
            payload.push_back(static_cast<uint8_t>((nibble(hex[i]) << 4) |
                                                   nibble(hex[i + 1])));
        }

        std::vector<uint8_t> code;
        appendInstruction(code, 0x1059, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        !result.instructions[0].framingFailed &&
                        result.instructions[0].text ==
                            "The lever is stuck and will not budge." &&
                        result.instructions[0].formatArgumentCount == 0;
        record("NativeScda: Message nonzero tail", ok,
               "A message with a nonzero tail word still frames exactly",
               getTimeMs38() - start);
    }

    // Test 10f: a real message whose format count word undercounts
    {
        const float start = getTimeMs38();
        // Payload taken verbatim from Oblivion3.esm: the format count word is
        // 1 but two tokens follow, so the token list is walked greedily.
        const char* hex =
            "01002f0044454255473a2056616c656e204472657468206c61737420696e666f"
            "2c20636f6e7654696d657220746f20252e32660100720100660a0000000000";
        std::vector<uint8_t> payload;
        for (size_t i = 0; hex[i] != '\0' && hex[i + 1] != '\0'; i += 2) {
            const auto nibble = [](char c) -> uint8_t {
                if (c >= '0' && c <= '9') {
                    return static_cast<uint8_t>(c - '0');
                }
                return static_cast<uint8_t>(c - 'a' + 10);
            };
            payload.push_back(static_cast<uint8_t>((nibble(hex[i]) << 4) |
                                                   nibble(hex[i + 1])));
        }

        std::vector<uint8_t> code;
        appendInstruction(code, 0x1059, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        !result.instructions[0].framingFailed &&
                        result.instructions[0].formatArgumentCount == 2 &&
                        result.instructions[0].formatTokens.size() == 2;
        record("NativeScda: Message format count undercount", ok,
               "A message whose count word undercounts still frames exactly",
               getTimeMs38() - start);
    }

    // Test 10d: a real tombstone message with two buttons
    {
        const float start = getTimeMs38();
        // Payload taken verbatim from Oblivion3.esm: the Countess
        // Sheen-In-Glade tombstone offers "Pry Coffin Open" and
        // "Leave it Alone".
        const char* hex =
            "01005c0048657265206c69657320436f756e7465737320536865656e2d496e2d"
            "476c6164652c204d6174726f6e205363686f6c6172206f6620566974686172"
            "6e2c20616e6420416d6261737361646f72206f6620426c61636b204d617273"
            "682e0000020001000f0050727920436f6666696e204f70656e01000e004c65"
            "61766520697420416c6f6e65";
        std::vector<uint8_t> payload;
        for (size_t i = 0; hex[i] != '\0' && hex[i + 1] != '\0'; i += 2) {
            const auto nibble = [](char c) -> uint8_t {
                if (c >= '0' && c <= '9') {
                    return static_cast<uint8_t>(c - '0');
                }
                return static_cast<uint8_t>(c - 'a' + 10);
            };
            payload.push_back(static_cast<uint8_t>((nibble(hex[i]) << 4) |
                                                   nibble(hex[i + 1])));
        }

        std::vector<uint8_t> code;
        appendInstruction(code, 0x1000, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        !result.instructions[0].framingFailed &&
                        result.instructions[0].buttonCount == 2 &&
                        result.instructions[0].buttonTexts.size() == 2 &&
                        result.instructions[0].buttonTexts[0] ==
                            "Pry Coffin Open" &&
                        result.instructions[0].buttonTexts[1] ==
                            "Leave it Alone";
        record("NativeScda: MessageBox tombstone", ok,
               "A real two-button tombstone message frames exactly",
               getTimeMs38() - start);
    }

    // Test 10c: a rename command carries an explicit reference before the text
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 2);
        payload.push_back('r');
        appendU16(payload, 1);
        appendU16(payload, 7);
        payload.push_back('M');
        payload.push_back('y');
        payload.push_back(' ');
        payload.push_back('H');
        payload.push_back('o');
        payload.push_back('m');
        payload.push_back('e');

        std::vector<uint8_t> code;
        appendInstruction(code, 0x111B, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        !result.instructions[0].framingFailed &&
                        result.instructions[0].text == "My Home" &&
                        result.instructions[0].hasImplicitSelf &&
                        result.instructions[0].tokens.size() == 1 &&
                        result.instructions[0].tokens[0].kind == NativeTokenKind::Variable;
        record("NativeScda: rename with reference", ok,
               "A rename command reads its reference before the new name",
               getTimeMs38() - start);
    }

    // Test 10d: a string payload that does not frame keeps its raw bytes
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 1);
        appendU16(payload, 4);
        payload.push_back('Y');
        payload.push_back('e');
        payload.push_back('s');
        payload.push_back(0x00);
        appendU16(payload, 0);
        appendU16(payload, 1);
        appendU16(payload, 4);
        payload.push_back('Y');
        payload.push_back('e');
        payload.push_back('s');
        payload.push_back(0x00);
        payload.push_back(0x00);  // one byte too many

        std::vector<uint8_t> code;
        appendInstruction(code, 0x1000, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        result.instructions[0].framingFailed &&
                        result.instructions[0].text.empty() &&
                        result.instructions[0].payload.size() == payload.size();
        record("NativeScda: unframed string payload kept", ok,
               "A string payload that does not frame keeps its raw bytes",
               getTimeMs38() - start);
    }

    // Test 11: a truncated instruction reports its exact offset
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> code;
        appendInstruction(code, 0x0019, {});
        appendU16(code, 0x1039);
        appendU16(code, 10);
        code.push_back(0x00);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = !result.success && result.errorOffset == 4 &&
                        result.errorOpcode == 0x1039;
        record("NativeScda: truncated payload", ok,
               "Truncation reports the failing opcode and offset",
               getTimeMs38() - start);
    }

    // Test 12: the SCPT prologue is decoded but never required
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> prologuePayload;
        appendU16(prologuePayload, 0x0001);

        std::vector<uint8_t> code;
        appendInstruction(code, NATIVE_SCDA_PROLOGUE_OPCODE, prologuePayload);
        appendInstruction(code, 0x0019, {});

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 2 &&
                        result.instructions[0].isPrologue &&
                        result.instructions[1].opcode == 0x0019;
        record("NativeScda: prologue optional", ok,
               "Prologue decodes without being required by the decoder",
               getTimeMs38() - start);
    }

    // Test 13: an argument count mismatch is an explicit failure
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 3);
        payload.push_back('r');
        appendU16(payload, 1);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x1039, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        result.instructions[0].tokens.empty() &&
                        !result.instructions[0].payload.empty();
        record("NativeScda: argc mismatch", ok,
               "An argument count mismatch falls back to the raw payload",
               getTimeMs38() - start);
    }

    // Test 14: opcode names resolve for the confirmed command set
    {
        const float start = getTimeMs38();
        const bool ok = getNativeOpcodeName(0x1039) == "SetStage" &&
                        getNativeOpcodeName(0x109E) == "MoveTo" &&
                        getNativeOpcodeName(0x001E) == "Return" &&
                        getNativeOpcodeName(0x1076) == "ModCrimeGold" &&
                        getNativeOpcodeName(0x1075) == "SetCrimeGold" &&
                        getNativeOpcodeName(0x111B) == "SetCellFullName" &&
                        getNativeOpcodeName(0x111C) == "SetActorFullName" &&
                        getNativeOpcodeName(0x1007) == "SetPos" &&
                        getNativeOpcodeName(0x10BF) == "ModAmountSoldStolen" &&
                        getNativeOpcodeName(0x10DE) == "CloseOblivionGate" &&
                        getNativeOpcodeName(0x10C0) == "CloseCurrentOblivionGate" &&
                        getNativeOpcodeName(0x1133) == "SetLevel" &&
                        getNativeOpcodeName(0x1114) == "PlayBink" &&
                        getNativeOpcodeName(0x9999).empty();
        record("NativeScda: opcode names", ok,
               "Confirmed opcodes resolve and unknown ones stay unnamed",
               getTimeMs38() - start);
    }

    // Test 14b: the expression side function names resolve
    {
        const float start = getTimeMs38();
        const bool ok = getNativeOpcodeName(0x103A) == "GetStage" &&
                        getNativeOpcodeName(0x102F) == "GetItemCount" &&
                        getNativeOpcodeName(0x103B) == "GetStageDone" &&
                        getNativeOpcodeName(0x102E) == "GetDead" &&
                        getNativeOpcodeName(0x1069) == "IsActionRef" &&
                        getNativeOpcodeName(0x10CE) == "GetSelf" &&
                        getNativeOpcodeName(0x1001) == "GetDistance" &&
                        getNativeOpcodeName(0x100E) == "GetAV" &&
                        getNativeOpcodeName(0x1048) == "GetIsID" &&
                        getNativeOpcodeName(0x1113) == "GetParentRef" &&
                        getNativeOpcodeName(0x1121) == "IsInCombat" &&
                        getNativeOpcodeName(0x1100) == "GetGameSetting" &&
                        getNativeOpcodeName(0x1076) == "ModCrimeGold" &&
                        getNativeOpcodeName(0x1135) == "IsXBox" &&
                        getNativeOpcodeName(0x10E3) == "HasVampireFed" &&
                        getNativeOpcodeName(0x10FC) == "SetPCFame" &&
                        getNativeOpcodeName(0x10FD) == "SetPCInfamy" &&
                        getNativeOpcodeName(0x115B) == "SetNoAvoidance";
        record("NativeScda: expression function names", ok,
               "The expression side function ids resolve to their command names",
               getTimeMs38() - start);
    }

    // Test 15: both spellings of an opcode are accepted
    {
        const float start = getTimeMs38();
        const auto evp = getNativeOpcodeAliases(0x105E);
        const auto moveTo = getNativeOpcodeAliases(0x109E);
        const auto setAv = getNativeOpcodeAliases(0x100F);
        const auto getGs = getNativeOpcodeAliases(0x1100);
        const auto scaOnActor = getNativeOpcodeAliases(0x1101);
        const bool ok = evp.size() == 2 && evp[0] == "evp" &&
                        evp[1] == "evaluatepackage" &&
                        moveTo.size() == 2 && moveTo[0] == "moveto" &&
                        moveTo[1] == "movetomarker" &&
                        setAv.size() == 2 && setAv[0] == "setav" &&
                        getGs.size() == 2 && getGs[0] == "getgs" &&
                        getGs[1] == "getgamesetting" &&
                        scaOnActor.size() == 2 && scaOnActor[0] == "scaonactor" &&
                        scaOnActor[1] == "stopcombalarmonactor" &&
                        getNativeOpcodeAliases(0x1039).empty();
        record("NativeScda: opcode aliases", ok,
               "Short and long spellings resolve to the same opcode",
               getTimeMs38() - start);
    }

    // Test 15b: the begin block type keyword table
    {
        const float start = getTimeMs38();

        // The block type namespace is separate from the opcode namespace, so
        // 0x001E is onreset here and the return opcode there.
        const bool separateNamespace =
            getNativeBlockTypeName(0x001E) == "onreset" &&
            getNativeOpcodeName(0x001E) == "Return";

        const bool knownTypes =
            getNativeBlockTypeName(0x0000) == "gamemode" &&
            getNativeBlockTypeName(0x0002) == "onactivate" &&
            getNativeBlockTypeName(0x000A) == "ondeath" &&
            getNativeBlockTypeName(0x0015) == "onload" &&
            getNativeBlockTypeName(0x001C) == "onactorequip";

        // The package-done block has two spellings; the primary name is the
        // first and the alternate is reachable through the alias list.
        const std::vector<std::string> packageAliases =
            getNativeBlockTypeAliases(0x0010);
        const bool packageSpellings =
            getNativeBlockTypeName(0x0010) == "onpackagedone" &&
            packageAliases.size() == 2 &&
            packageAliases[0] == "onpackagedone" &&
            packageAliases[1] == "onpackageend";

        // An unknown block type is an empty string, not a guessed keyword, and
        // a block type without an alternate spelling has an empty alias list.
        const bool unknownRejected =
            getNativeBlockTypeName(0x0007).empty() &&
            getNativeBlockTypeName(0xFFFF).empty() &&
            getNativeBlockTypeAliases(0x0002).empty();

        const bool ok = separateNamespace && knownTypes && packageSpellings &&
                        unknownRejected;
        record("NativeScda: block type names", ok,
               "Begin block types map to their source keywords in their own namespace",
               getTimeMs38() - start);
    }

    // Test 16: slots number the record's ref subrecords in file order
    {
        const float start = getTimeMs38();
        // XPXirethard01TrapButton01SCRIPT file order: SCRV(myParent), SCRO x3,
        // SCRV(mySelf). A fixed "SCRO first" rule would put myParent at slot 4.
        const std::vector<NativeReferenceEntry> entries = {
            {NativeReferenceKind::LocalRef, 0, 5},
            {NativeReferenceKind::Scro, 0x000446A1, 0},
            {NativeReferenceKind::Scro, 0x000446A7, 0},
            {NativeReferenceKind::Scro, 0x000446B9, 0},
            {NativeReferenceKind::LocalRef, 0, 4},
        };

        NativeReferenceSlot slot{};
        std::string error;
        const bool localFirst = resolveNativeReferenceSlot(1, entries, slot, error) &&
                                slot.kind == NativeReferenceKind::LocalRef &&
                                slot.localOrdinal == 5 && slot.slot == 1;

        const bool scroMiddle = resolveNativeReferenceSlot(2, entries, slot, error) &&
                                slot.kind == NativeReferenceKind::Scro &&
                                slot.formId == 0x000446A1;

        const bool localLast = resolveNativeReferenceSlot(5, entries, slot, error) &&
                               slot.kind == NativeReferenceKind::LocalRef &&
                               slot.localOrdinal == 4;

        const bool zeroRejected = !resolveNativeReferenceSlot(0, entries, slot, error) &&
                                  !error.empty();
        error.clear();
        const bool overRejected = !resolveNativeReferenceSlot(6, entries, slot, error) &&
                                  !error.empty();
        error.clear();
        const bool emptyTable = !resolveNativeReferenceSlot(1, {}, slot, error) &&
                                !error.empty();

        const bool ok = localFirst && scroMiddle && localLast && zeroRejected &&
                        overRejected && emptyTable;
        record("NativeScda: reference slot", ok,
               "Slots number SCRV/SCRO subrecords in file order; out-of-range slots are errors",
               getTimeMs38() - start);
    }

    // Test 16b: the call selector space is separate from the r/Z slot space.
    // XPXirethard01TrapButton01SCRIPT numbers myParent as r1, yet the selector
    // that precedes its Activate is also 1 only because selectors count call
    // targets in first-appearance order. The two tables are supplied separately
    // and must not be interchangeable.
    {
        const float start = getTimeMs38();
        const std::vector<NativeReferenceEntry> entries = {
            {NativeReferenceKind::LocalRef, 0, 5},
            {NativeReferenceKind::Scro, 0x000446A1, 0},
            {NativeReferenceKind::Scro, 0x000446A7, 0},
        };
        const std::vector<uint32_t> callTargets = {0x000446A1, 0x000446A7};

        NativeReferenceSlot slot{};
        std::string error;
        const bool slotIsLocal = resolveNativeReferenceSlot(1, entries, slot, error) &&
                                 slot.kind == NativeReferenceKind::LocalRef;

        uint32_t target = 0;
        error.clear();
        const bool selectorIsFirst = resolveNativeCallTarget(1, callTargets, target, error) &&
                                     target == 0x000446A1;
        error.clear();
        const bool selectorSecond = resolveNativeCallTarget(2, callTargets, target, error) &&
                                    target == 0x000446A7;
        error.clear();
        const bool zeroRejected = !resolveNativeCallTarget(0, callTargets, target, error) &&
                                  !error.empty();
        error.clear();
        const bool overRejected = !resolveNativeCallTarget(3, callTargets, target, error) &&
                                  !error.empty();

        const bool ok = slotIsLocal && selectorIsFirst && selectorSecond &&
                        zeroRejected && overRejected;
        record("NativeScda: call target space", ok,
               "Call selectors number first-appearance order, not the r/Z slot table",
               getTimeMs38() - start);
    }

    // Test 17: the later naming batch resolves
    {
        const float start = getTimeMs38();
        const bool ok = getNativeOpcodeName(0x1071) == "CompleteQuest" &&
                        getNativeOpcodeName(0x10A9) == "ModFactionReaction" &&
                        getNativeOpcodeName(0x10D9) == "ShowClassMenu" &&
                        getNativeOpcodeName(0x10E7) == "SetInChargen" &&
                        getNativeOpcodeName(0x10F0) == "SetClass" &&
                        getNativeOpcodeName(0x1111) == "EnableFastTravel" &&
                        getNativeOpcodeName(0x1127) == "ResetInterior" &&
                        getNativeOpcodeName(0x1141) == "SetNoRumors" &&
                        getNativeOpcodeName(0x1145) == "RefreshTopicList" &&
                        getNativeOpcodeName(0x115C) == "SendTrespassAlarm" &&
                        getNativeOpcodeName(0x1165) == "ForceCloseOblivionGate" &&
                        getNativeOpcodeName(0x116C) == "SetPlayerInSEWorld" &&
                        getNativeOpcodeName(0x1037) == "StopQuest";
        record("NativeScda: naming batch", ok,
               "CompleteQuest and the later command names resolve, StopQuest stays distinct",
               getTimeMs38() - start);
    }

    // Test 17b: the five names the command-position vote settled are backed by
    // the measured payloads. Each opcode's count equals its source keyword
    // count in every record that emits it, and the payload shape agrees with
    // the source argument: a bare command has no payload, a numeric argument
    // is [1][n], and a reference argument is [1][<r>].
    {
        const float start = getTimeMs38();

        // 0x1145 RefreshTopicList: bare command, empty payload (rec 908 x2,
        // 1047, 1274).
        std::vector<uint8_t> refresh;
        appendInstruction(refresh, 0x1145, {});
        const NativeDecodeResult refreshResult = decodeNativeScda(refresh);
        const bool refreshOk = refreshResult.success &&
                               refreshResult.instructions.size() == 1 &&
                               refreshResult.instructions[0].payloadLength == 0;

        // 0x1111 EnableFastTravel: [1][n] (rec 320 "EnableFastTravel 0",
        // rec 2412 x2 with 0 and 1). The argument is a 5 byte integer token.
        std::vector<uint8_t> fastTravel;
        appendU16(fastTravel, 1);
        fastTravel.push_back('n');
        appendU32(fastTravel, 0);
        std::vector<uint8_t> fastTravelCode;
        appendInstruction(fastTravelCode, 0x1111, fastTravel);
        const NativeDecodeResult fastTravelResult = decodeNativeScda(fastTravelCode);
        const bool fastTravelOk = fastTravelResult.success &&
                                  fastTravelResult.instructions.size() == 1 &&
                                  !fastTravelResult.instructions[0].framingFailed &&
                                  fastTravelResult.instructions[0].tokens.size() == 1 &&
                                  fastTravelResult.instructions[0].tokens[0].kind ==
                                      NativeTokenKind::Integer;

        // 0x116C SetPlayerInSEWorld: [1][n] (rec 442 "setPlayerInSEWorld 0").
        std::vector<uint8_t> seWorld;
        appendU16(seWorld, 1);
        seWorld.push_back('n');
        appendU32(seWorld, 0);
        std::vector<uint8_t> seWorldCode;
        appendInstruction(seWorldCode, 0x116C, seWorld);
        const NativeDecodeResult seWorldResult = decodeNativeScda(seWorldCode);
        const bool seWorldOk = seWorldResult.success &&
                               seWorldResult.instructions.size() == 1 &&
                               !seWorldResult.instructions[0].framingFailed &&
                               seWorldResult.instructions[0].tokens.size() == 1 &&
                               seWorldResult.instructions[0].tokens[0].kind ==
                                   NativeTokenKind::Integer;

        // 0x115C SendTrespassAlarm: [1][<r>] (rec 523 "sendTrespassAlarm
        // player", rec 800).
        std::vector<uint8_t> trespass;
        appendU16(trespass, 1);
        trespass.push_back('r');
        appendU16(trespass, 1);
        std::vector<uint8_t> trespassCode;
        appendInstruction(trespassCode, 0x115C, trespass);
        const NativeDecodeResult trespassResult = decodeNativeScda(trespassCode);
        const bool trespassOk = trespassResult.success &&
                                trespassResult.instructions.size() == 1 &&
                                trespassResult.instructions[0].tokens.size() == 1 &&
                                trespassResult.instructions[0].tokens[0].kind ==
                                    NativeTokenKind::Variable &&
                                trespassResult.instructions[0].tokens[0].typeChar == 'r';

        // 0x10F0 SetClass: [1][<r>] (rec 658
        // "SEFelasSarandasRef.setClass SEOrderPriestClass", rec 2492).
        std::vector<uint8_t> setClass;
        appendU16(setClass, 1);
        setClass.push_back('r');
        appendU16(setClass, 7);
        std::vector<uint8_t> setClassCode;
        appendInstruction(setClassCode, 0x10F0, setClass);
        const NativeDecodeResult setClassResult = decodeNativeScda(setClassCode);
        const bool setClassOk = setClassResult.success &&
                                setClassResult.instructions.size() == 1 &&
                                setClassResult.instructions[0].tokens.size() == 1 &&
                                setClassResult.instructions[0].tokens[0].kind ==
                                    NativeTokenKind::Variable &&
                                setClassResult.instructions[0].tokens[0].typeChar == 'r';

        const bool ok = refreshOk && fastTravelOk && seWorldOk && trespassOk &&
                        setClassOk;
        record("NativeScda: elimination names", ok,
               "The five vote-settled names carry the payload shape their source argument implies",
               getTimeMs38() - start);
    }

    // Test 17c: the nine opcode slots that no script in Oblivion3.esm emits are
    // named from the authoritative function table. Eight of them never appear
    // in any SCDA stream, so only the name can be checked; 0x10F5 ForceFlee is
    // emitted once (ParadiseGrotto01, "forceflee ParadiseGrotto01,
    // MQ15ResurrectPad3") and its payload is [u16 8][u16 2][<r>][<r>], which
    // matches the two reference arguments the source line passes.
    {
        const float start = getTimeMs38();
        const bool namesOk =
            getNativeOpcodeName(0x10E1) == "GetPersuasionNumber" &&
            getNativeOpcodeName(0x10E2) == "VampireFeed" &&
            getNativeOpcodeName(0x10E4) == "GetIsClassDefault" &&
            getNativeOpcodeName(0x10E5) == "GetClassDefaultMatch" &&
            getNativeOpcodeName(0x10E6) == "GetInCellParam" &&
            getNativeOpcodeName(0x10F2) == "GetUnconscious" &&
            getNativeOpcodeName(0x10F5) == "ForceFlee" &&
            getNativeOpcodeName(0x10F6) == "GetIsUsedItem" &&
            getNativeOpcodeName(0x10F7) == "GetIsUsedItemType";

        // 0x10F5 ForceFlee: [u16 2][<r>][<r>], the measured payload of the
        // single record that emits it (length word 8 = 2 + 3 + 3).
        std::vector<uint8_t> forceFlee;
        appendU16(forceFlee, 2);
        forceFlee.push_back('r');
        appendU16(forceFlee, 1);
        forceFlee.push_back('r');
        appendU16(forceFlee, 2);
        std::vector<uint8_t> forceFleeCode;
        appendInstruction(forceFleeCode, 0x10F5, forceFlee);
        const NativeDecodeResult forceFleeResult = decodeNativeScda(forceFleeCode);
        const bool forceFleeOk = forceFleeResult.success &&
                                 forceFleeResult.instructions.size() == 1 &&
                                 !forceFleeResult.instructions[0].framingFailed &&
                                 forceFleeResult.instructions[0].tokens.size() == 2 &&
                                 forceFleeResult.instructions[0].tokens[0].kind ==
                                     NativeTokenKind::Variable &&
                                 forceFleeResult.instructions[0].tokens[0].typeChar == 'r' &&
                                 forceFleeResult.instructions[0].tokens[1].kind ==
                                     NativeTokenKind::Variable &&
                                 forceFleeResult.instructions[0].tokens[1].typeChar == 'r';

        record("NativeScda: unused slot names", namesOk && forceFleeOk,
               "The nine unemitted opcode slots resolve and ForceFlee carries its two reference arguments",
               getTimeMs38() - start);
    }

    // Test 18: the remote Set form, taken from SEHaskillSummonQuestScript.
    // The payload is [0x72][u16 refSlot][type][u16 remoteVarIndex][u16 elen][expr]
    // and the remote variable index belongs to the target script's SLSD table.
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        payload.push_back(NATIVE_SCDA_REMOTE_SET_CHAR);
        appendU16(payload, 1);   // reference slot 1
        payload.push_back('f');  // remote variable type
        appendU16(payload, 0x000B);
        appendU16(payload, 2);   // expression length
        payload.push_back(0x20);
        payload.push_back('1');

        std::vector<uint8_t> code;
        appendInstruction(code, 0x0015, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        !result.instructions[0].framingFailed &&
                        result.instructions[0].tokens.size() == 1 &&
                        result.instructions[0].tokens[0].kind == NativeTokenKind::Variable &&
                        result.instructions[0].tokens[0].typeChar == 'f' &&
                        result.instructions[0].tokens[0].index == 0x000B &&
                        result.instructions[0].expressionDecoded &&
                        result.instructions[0].expressionTokens.size() == 1 &&
                        result.instructions[0].expressionTokens[0].kind ==
                            NativeTokenKind::Text &&
                        result.instructions[0].expressionTokens[0].text == "1";
        record("NativeScda: remote Set target", ok,
               "Set resolves a remote variable target and its expression",
               getTimeMs38() - start);
    }

    // Test 18b: a local Set whose target is a reference member. The local form
    // starts with the target's type char, and the measured local type chars are
    // only f, s and G, so a reference member target is written as a reference
    // variable followed by the member variable.
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        payload.push_back('f');
        appendU16(payload, 3);   // local reference variable
        payload.push_back('f');
        appendU16(payload, 8);   // member variable
        appendU16(payload, 2);   // expression length
        payload.push_back(0x20);
        payload.push_back('1');

        std::vector<uint8_t> code;
        appendInstruction(code, 0x0015, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        !result.instructions[0].framingFailed &&
                        result.instructions[0].tokens.size() == 2 &&
                        result.instructions[0].tokens[0].typeChar == 'f' &&
                        result.instructions[0].tokens[0].index == 3 &&
                        result.instructions[0].tokens[1].typeChar == 'f' &&
                        result.instructions[0].tokens[1].index == 8 &&
                        result.instructions[0].expressionDecoded;
        record("NativeScda: Set two token target", ok,
               "Set resolves a reference member target and its expression",
               getTimeMs38() - start);
    }

    // Test 19: the reference literal is a 1-based SCRO index
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        payload.push_back('f');
        appendU16(payload, 7);   // speaker
        appendU16(payload, 4);   // expression length
        payload.push_back(0x20);
        payload.push_back(NATIVE_SCDA_REFERENCE_LITERAL_CHAR);
        appendU16(payload, 2);   // SCRO[1]

        std::vector<uint8_t> code;
        appendInstruction(code, 0x0015, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        !result.instructions[0].framingFailed &&
                        result.instructions[0].expressionDecoded &&
                        result.instructions[0].expressionTokens.size() == 1 &&
                        result.instructions[0].expressionTokens[0].kind ==
                            NativeTokenKind::Variable &&
                        result.instructions[0].expressionTokens[0].typeChar ==
                            static_cast<char>(NATIVE_SCDA_REFERENCE_LITERAL_CHAR) &&
                        result.instructions[0].expressionTokens[0].index == 2;
        record("NativeScda: reference literal", ok,
               "The reference literal decodes as a 1-based SCRO index",
               getTimeMs38() - start);
    }

    // Test 20: expressions keep their postfix ASCII operators and function calls
    {
        const float start = getTimeMs38();
        // Real bytes from SE09RootGateMania02SCRIPT:
        //   " 5869 1005 0001 0072 0300 20 31 20 3d 3d"
        //   X 1069 argc=5 [u16 1][r3] " 1" " =="
        std::vector<uint8_t> expression;
        expression.push_back(0x20);
        expression.push_back('X');
        appendU16(expression, 0x1069);  // IsActionRef
        appendU16(expression, 5);
        appendU16(expression, 1);
        expression.push_back('r');
        appendU16(expression, 3);
        expression.push_back(0x20);
        expression.push_back('1');
        expression.push_back(0x20);
        expression.push_back('=');
        expression.push_back('=');

        std::vector<NativeToken> tokens;
        std::string error;
        const bool ok = decodeNativeExpression(expression.data(), expression.size(),
                                               tokens, error) &&
                        tokens.size() == 3 &&
                        tokens[0].kind == NativeTokenKind::Function &&
                        tokens[0].index == 0x1069 &&
                        tokens[0].arguments.size() == 1 &&
                        tokens[0].arguments[0].kind == NativeTokenKind::Variable &&
                        tokens[0].arguments[0].index == 3 &&
                        tokens[1].kind == NativeTokenKind::Text &&
                        tokens[1].text == "1" &&
                        tokens[2].kind == NativeTokenKind::Text &&
                        tokens[2].text == "==";
        record("NativeScda: expression tokenizer", ok,
               "Expressions keep postfix ASCII operators and nested call arguments",
               getTimeMs38() - start);
    }

    // Test 21: an axis selector is one byte and wins over a bare u16 reading
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 2);
        payload.push_back('Z');
        payload.push_back('z');
        const uint8_t doubleBytes[8] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x69, 0x40};
        payload.insert(payload.end(), doubleBytes, doubleBytes + 8);

        std::vector<uint8_t> code;
        appendInstruction(code, 0x1009, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        !result.instructions[0].framingFailed &&
                        result.instructions[0].tokens.size() == 2 &&
                        result.instructions[0].tokens[0].kind == NativeTokenKind::Axis &&
                        result.instructions[0].tokens[0].typeChar == 'Z' &&
                        result.instructions[0].tokens[1].kind == NativeTokenKind::Double &&
                        result.instructions[0].tokens[1].doubleValue == 200.0;
        record("NativeScda: axis selector", ok,
               "A one byte axis selector is preferred over a bare u16 reading",
               getTimeMs38() - start);
    }

    // Test 22: a Set payload that cannot be framed keeps its raw bytes
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        payload.push_back('r');
        appendU16(payload, 1);
        appendU16(payload, 9);   // expression length does not match the payload
        payload.push_back(0x20);
        payload.push_back('1');

        std::vector<uint8_t> code;
        appendInstruction(code, 0x0015, payload);

        const NativeDecodeResult result = decodeNativeScda(code);
        const bool ok = result.success && result.instructions.size() == 1 &&
                        result.instructions[0].framingFailed &&
                        result.instructions[0].tokens.empty() &&
                        result.instructions[0].payload.size() == payload.size();
        record("NativeScda: unframed Set kept", ok,
               "A Set payload that does not frame keeps its raw bytes",
               getTimeMs38() - start);
    }

    // Test 23: the angle and reload names resolve
    {
        const float start = getTimeMs38();
        const bool ok = getNativeOpcodeName(0x1008) == "GetAngle" &&
                        getNativeOpcodeName(0x1009) == "SetAngle" &&
                        getNativeOpcodeName(0x114D) == "EssentialDeathReload" &&
                        getNativeOpcodeAliases(0x1009).size() == 1 &&
                        getNativeOpcodeAliases(0x1009)[0] == "setangle";
        record("NativeScda: angle and reload names", ok,
               "GetAngle, SetAngle and EssentialDeathReload resolve",
               getTimeMs38() - start);
    }
}

// ============================================
// Native SCDA virtual machine
// ============================================
namespace {

// Builds a Begin block. bodyLength counts the bytes from the payload start to
// the last instruction inside the block, so it is the body size plus the 4 byte
// End that closes it.
void appendBeginBlock(std::vector<uint8_t>& out, uint16_t blockType,
                      const std::vector<uint8_t>& body) {
    std::vector<uint8_t> payload;
    appendU16(payload, blockType);
    appendU16(payload, static_cast<uint16_t>(body.size() + 4));
    appendU32(payload, 0);
    appendInstruction(out, 0x0010, payload);
    out.insert(out.end(), body.begin(), body.end());
    appendInstruction(out, 0x0011, {});
}

// A Begin block whose payload is the six byte shape: blockType, bodyLength and
// a zero word, with no argument list. The vanilla corpus uses this shape for
// gamemode, onreset, onload and the three scripteffect blocks, so the block end
// must be derived from the length word rather than assumed to be eight.
void appendShortBeginBlock(std::vector<uint8_t>& out, uint16_t blockType,
                           const std::vector<uint8_t>& body) {
    std::vector<uint8_t> payload;
    appendU16(payload, blockType);
    appendU16(payload, static_cast<uint16_t>(body.size() + 4));
    appendU16(payload, 0);
    appendInstruction(out, 0x0010, payload);
    out.insert(out.end(), body.begin(), body.end());
    appendInstruction(out, 0x0011, {});
}

// An If/ElseIf/Else payload: compiler metadata, expression length, expression.
// Else carries only the metadata word; measured over the retail corpus, all 172
// Else instructions are exactly 2 bytes.
void appendConditional(std::vector<uint8_t>& out, uint16_t opcode,
                       const std::vector<uint8_t>& expression) {
    std::vector<uint8_t> payload;
    appendU16(payload, 1);
    if (opcode != 0x0017) {
        appendU16(payload, static_cast<uint16_t>(expression.size()));
        payload.insert(payload.end(), expression.begin(), expression.end());
    }
    appendInstruction(out, opcode, payload);
}

// An Else payload: the metadata word only. Measured over the retail corpus, all
// 172 Else instructions are exactly 2 bytes.
void appendElse(std::vector<uint8_t>& out) {
    std::vector<uint8_t> payload;
    appendU16(payload, 1);
    appendInstruction(out, 0x0017, payload);
}

// A Set payload: target tokens, then the expression length and expression.
void appendSet(std::vector<uint8_t>& out, const std::vector<uint8_t>& target,
               const std::vector<uint8_t>& expression) {
    std::vector<uint8_t> payload = target;
    appendU16(payload, static_cast<uint16_t>(expression.size()));
    payload.insert(payload.end(), expression.begin(), expression.end());
    appendInstruction(out, 0x0015, payload);
}

// A postfix expression made of ASCII text operands and operators.
std::vector<uint8_t> textExpression(const std::vector<std::string>& parts) {
    std::vector<uint8_t> out;
    for (const std::string& part : parts) {
        out.push_back(0x20);
        out.insert(out.end(), part.begin(), part.end());
    }
    return out;
}

} // namespace

void ScriptVMTests::testNativeScdaVm() {
    // Test 1: a block runs to its End and stops there
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendInstruction(body, 0x1021, {});  // Enable
        appendInstruction(body, 0x1022, {});  // Disable

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int calls = 0;
        vm.registerCommand(0x1021, [&calls](NativeCommandContext&, const std::vector<NativeToken>&,
                                            ScriptValue&, std::string&) {
            ++calls;
            return true;
        });
        vm.registerCommand(0x1022, [&calls](NativeCommandContext&, const std::vector<NativeToken>&,
                                            ScriptValue&, std::string&) {
            ++calls;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && calls == 2 &&
                        vm.getExecutedInstructionCount() == 2;
        record("NativeVm: block runs to End", ok,
               "A gamemode block executes its commands and stops at End",
               getTimeMs38() - start);
    }

    // Test 1b: a six byte Begin payload still ends at its own End
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendInstruction(body, 0x1021, {});  // Enable
        appendInstruction(body, 0x1022, {});  // Disable

        std::vector<uint8_t> code;
        appendShortBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int calls = 0;
        vm.registerCommand(0x1021, [&calls](NativeCommandContext&, const std::vector<NativeToken>&,
                                            ScriptValue&, std::string&) {
            ++calls;
            return true;
        });
        vm.registerCommand(0x1022, [&calls](NativeCommandContext&, const std::vector<NativeToken>&,
                                            ScriptValue&, std::string&) {
            ++calls;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && calls == 2 &&
                        vm.getExecutedInstructionCount() == 2;
        record("NativeVm: short Begin payload", ok,
               "A six byte Begin payload ends at its own End, not eight bytes on",
               getTimeMs38() - start);
    }

    // Test 2: a block type that is absent reports NotRunning
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, {});

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        const NativeVmResult result = vm.run(program, 0x0003, 0x1234);
        const bool ok = result == NativeVmResult::NotRunning && !vm.getLastError().empty();
        record("NativeVm: missing block type", ok,
               "A block type the program does not contain reports NotRunning",
               getTimeMs38() - start);
    }

    // Test 3: If takes the true branch and skips the else
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendConditional(body, 0x0016, textExpression({"1"}));  // if 1
        appendInstruction(body, 0x1021, {});                     // Enable
        appendElse(body);                                        // else
        appendInstruction(body, 0x1022, {});                     // Disable
        appendInstruction(body, 0x0019, {});                     // endif

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int enabled = 0;
        int disabled = 0;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });
        vm.registerCommand(0x1022, [&disabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                               ScriptValue&, std::string&) {
            ++disabled;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && enabled == 1 && disabled == 0;
        record("NativeVm: if true branch", ok,
               "A true condition runs the if body and skips the else body",
               getTimeMs38() - start);
    }

    // Test 4: a false condition falls through to the else body
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendConditional(body, 0x0016, textExpression({"0"}));  // if 0
        appendInstruction(body, 0x1021, {});                     // Enable
        appendElse(body);                     // else
        appendInstruction(body, 0x1022, {});                     // Disable
        appendInstruction(body, 0x0019, {});                     // endif

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int enabled = 0;
        int disabled = 0;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });
        vm.registerCommand(0x1022, [&disabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                               ScriptValue&, std::string&) {
            ++disabled;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && enabled == 0 && disabled == 1;
        record("NativeVm: if false branch", ok,
               "A false condition skips the if body and runs the else body",
               getTimeMs38() - start);
    }

    // Test 5: ElseIf is only evaluated when no earlier branch was taken
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendConditional(body, 0x0016, textExpression({"0"}));  // if 0
        appendInstruction(body, 0x1021, {});                     // Enable
        appendConditional(body, 0x0018, textExpression({"1"}));  // elseif 1
        appendInstruction(body, 0x1022, {});                     // Disable
        appendElse(body);                     // else
        appendInstruction(body, 0x105E, {});                     // Evp
        appendInstruction(body, 0x0019, {});                     // endif

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int enabled = 0;
        int disabled = 0;
        int evp = 0;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });
        vm.registerCommand(0x1022, [&disabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                               ScriptValue&, std::string&) {
            ++disabled;
            return true;
        });
        vm.registerCommand(0x105E, [&evp](NativeCommandContext&, const std::vector<NativeToken>&,
                                          ScriptValue&, std::string&) {
            ++evp;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && enabled == 0 &&
                        disabled == 1 && evp == 0;
        record("NativeVm: elseif chain", ok,
               "The first true branch wins and later branches are skipped",
               getTimeMs38() - start);
    }

    // Test 6: a stray EndIf at depth zero is a no-op, not an error. The retail
    // corpus ships 43 scripts with an unbalanced block, so rejecting them would
    // drop real content.
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendInstruction(body, 0x0019, {});  // endif with no if
        appendInstruction(body, 0x1021, {});  // Enable
        appendInstruction(body, 0x0019, {});  // another stray endif

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int enabled = 0;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && enabled == 1;
        record("NativeVm: stray endif is a no-op", ok,
               "An EndIf with an empty block stack is ignored and execution continues",
               getTimeMs38() - start);
    }

    // Test 7: a stray Else at depth zero is a no-op too
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendElse(body);  // else with no if
        appendInstruction(body, 0x1021, {});  // Enable

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int enabled = 0;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && enabled == 1;
        record("NativeVm: stray else is a no-op", ok,
               "An Else with an empty block stack is ignored and execution continues",
               getTimeMs38() - start);
    }

    // Test 8: Set writes a local variable and the value survives the run
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> target;
        target.push_back('f');
        appendU16(target, 3);

        std::vector<uint8_t> body;
        appendSet(body, target, textExpression({"7"}));

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success &&
                        vm.variables().get(3).toInt() == 7;
        record("NativeVm: Set local", ok,
               "Set stores the expression result in the target local variable",
               getTimeMs38() - start);
    }

    // Test 9: the whole measured operator set evaluates. The set is closed: it
    // was measured over every expression in the vanilla corpus.
    {
        const float start = getTimeMs38();
        NativeScdaVm vm;
        std::string error;

        auto eval = [&vm, &error](const std::vector<std::string>& parts, ScriptValue& out) {
            error.clear();
            std::vector<uint8_t> bytes = textExpression(parts);
            std::vector<NativeToken> tokens;
            if (!decodeNativeExpression(bytes.data(), bytes.size(), tokens, error)) {
                return false;
            }
            return vm.evaluateExpression(tokens, out, error);
        };

        ScriptValue value;
        bool ok = true;

        ok = ok && eval({"1", "2", "+"}, value) && value.toInt() == 3;
        ok = ok && eval({"5", "3", "-"}, value) && value.toInt() == 2;
        ok = ok && eval({"4", "3", "*"}, value) && value.toInt() == 12;
        ok = ok && eval({"9", "3", "/"}, value) && value.toInt() == 3;
        ok = ok && eval({"1", "1", "=="}, value) && value.toInt() == 1;
        ok = ok && eval({"1", "2", "!="}, value) && value.toInt() == 1;
        ok = ok && eval({"1", "2", "<"}, value) && value.toInt() == 1;
        ok = ok && eval({"2", "2", "<="}, value) && value.toInt() == 1;
        ok = ok && eval({"3", "2", ">"}, value) && value.toInt() == 1;
        ok = ok && eval({"2", "2", ">="}, value) && value.toInt() == 1;
        ok = ok && eval({"1", "0", "&&"}, value) && value.toInt() == 0;
        ok = ok && eval({"1", "0", "||"}, value) && value.toInt() == 1;
        ok = ok && eval({"0", "~"}, value) && value.toInt() == 1;
        ok = ok && eval({"1", "~"}, value) && value.toInt() == 0;

        record("NativeVm: operator set", ok,
               "All thirteen measured operators evaluate in postfix order",
               getTimeMs38() - start);
    }

    // Test 10: decimal literals keep their fractional part
    {
        const float start = getTimeMs38();
        NativeScdaVm vm;
        std::string error;

        auto eval = [&vm, &error](const std::vector<std::string>& parts, ScriptValue& out) {
            error.clear();
            std::vector<uint8_t> bytes = textExpression(parts);
            std::vector<NativeToken> tokens;
            if (!decodeNativeExpression(bytes.data(), bytes.size(), tokens, error)) {
                return false;
            }
            return vm.evaluateExpression(tokens, out, error);
        };

        ScriptValue value;
        bool ok = true;

        // ".5" is a valid literal in this grammar, and a float operand keeps the
        // result a float. Integer operands stay integral: all seven divisions in
        // the retail corpus are "value / 2" or "value / 4", where truncation is
        // the intended behaviour.
        ok = ok && eval({".5"}, value) && value.type == ScriptValue::Type::Float &&
             std::fabs(value.toFloat() - 0.5f) < 0.0001f;
        ok = ok && eval({"1", "2", "/"}, value) &&
             value.type == ScriptValue::Type::Integer && value.toInt() == 0;
        ok = ok && eval({"1.5", "1.5", "+"}, value) &&
             std::fabs(value.toFloat() - 3.0f) < 0.0001f;

        record("NativeVm: decimal literals", ok,
               "Leading-dot and dotted literals parse and keep float precision",
               getTimeMs38() - start);
    }

    // Test 11: division by zero is an explicit error rather than a crash
    {
        const float start = getTimeMs38();
        NativeScdaVm vm;
        std::string error;
        std::vector<uint8_t> bytes = textExpression({"1", "0", "/"});
        std::vector<NativeToken> tokens;
        ScriptValue value;
        const bool decoded = decodeNativeExpression(bytes.data(), bytes.size(), tokens, error);
        const bool ok = decoded && !vm.evaluateExpression(tokens, value, error) &&
                        !error.empty();
        record("NativeVm: division by zero", ok,
               "Dividing by zero reports an error instead of trapping",
               getTimeMs38() - start);
    }

    // Test 12: an expression function is called with evaluated arguments
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        std::vector<uint8_t> target;
        target.push_back('f');
        appendU16(target, 1);

        // set x to (GetStage 42) == 3
        std::vector<uint8_t> expression;
        expression.push_back(0x20);
        expression.push_back('X');
        appendU16(expression, 0x103A);  // GetStage
        // argumentBytes spans the whole argument list, including the 2 byte
        // count word: [argc=1] + 'n' + u32 = 2 + 5 = 7.
        appendU16(expression, 7);
        appendU16(expression, 1);
        expression.push_back('n');
        appendU32(expression, 42);
        expression.push_back(0x20);
        expression.push_back('3');
        expression.push_back(0x20);
        expression.push_back('=');
        expression.push_back('=');

        appendSet(body, target, expression);

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        uint16_t seenOpcode = 0;
        int seenArg = -1;
        vm.registerExpressionFunction(
            0x103A, [&seenOpcode, &seenArg](NativeCommandContext& context,
                                            const std::vector<ScriptValue>& args,
                                            ScriptValue& returnValue, std::string&) {
                seenOpcode = context.opcode;
                if (!args.empty()) seenArg = args[0].toInt();
                returnValue = ScriptValue::makeInt(3);
                return true;
            });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && seenOpcode == 0x103A &&
                        seenArg == 42 && vm.variables().get(1).toInt() == 1;
        record("NativeVm: expression function", ok,
               "An expression function receives evaluated arguments and returns a value",
               getTimeMs38() - start);
    }

    // Test 13: an unregistered expression function is an explicit error
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        std::vector<uint8_t> target;
        target.push_back('f');
        appendU16(target, 1);

        std::vector<uint8_t> expression;
        expression.push_back(0x20);
        expression.push_back('X');
        appendU16(expression, 0x103A);
        appendU16(expression, 5);
        appendU16(expression, 1);
        expression.push_back('n');
        appendU32(expression, 42);

        appendSet(body, target, expression);

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Error && !vm.getLastError().empty();
        record("NativeVm: unknown expression function", ok,
               "An expression function with no handler reports an error",
               getTimeMs38() - start);
    }

    // Test 14: an unregistered command is an explicit unimplemented error
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendInstruction(body, 0x10B8, {});  // valid opid, no confirmed semantics
        appendInstruction(body, 0x1021, {});  // Enable, never reached

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int enabled = 0;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Error && enabled == 0 &&
                        vm.getUnhandledCommandCount() == 1 &&
                        vm.getLastError().find("unimplemented opcode 0x10B8") !=
                            std::string::npos;
        record("NativeVm: unimplemented command is an error", ok,
               "An opcode without a confirmed handler fails explicitly and names the opcode",
               getTimeMs38() - start);
    }

    // Test 15: the selector marker names the reference a command acts on
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendMarker(body, 2);                // selector slot 2
        appendInstruction(body, 0x1021, {});  // Enable

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        vm.setCallTargets({0x000446A1, 0x000446A7, 0x000446B9});

        uint32_t seenRef = 0;
        uint16_t seenIndex = 0;
        vm.registerCommand(0x1021, [&seenRef, &seenIndex](NativeCommandContext& context,
                                                          const std::vector<NativeToken>&,
                                                          ScriptValue&, std::string&) {
            seenRef = context.referenceFormId;
            seenIndex = context.referenceIndex;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && seenIndex == 2 &&
                        seenRef == 0x000446A7;
        record("NativeVm: selector reference", ok,
               "The marker before a command resolves to the call target it names",
               getTimeMs38() - start);
    }

    // Test 16: a selector outside the call target table is an explicit error
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendMarker(body, 9);
        appendInstruction(body, 0x1021, {});

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        vm.setCallTargets({0x000446A1});
        vm.registerCommand(0x1021, [](NativeCommandContext&, const std::vector<NativeToken>&,
                                      ScriptValue&, std::string&) { return true; });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Error && !vm.getLastError().empty();
        record("NativeVm: selector out of range", ok,
               "A selector past the call target table reports an error",
               getTimeMs38() - start);
    }

    // Test 17: the instruction budget stops a run and it can be resumed
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        for (int i = 0; i < 10; ++i) {
            appendInstruction(body, 0x1021, {});
        }

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int calls = 0;
        vm.registerCommand(0x1021, [&calls](NativeCommandContext&, const std::vector<NativeToken>&,
                                            ScriptValue&, std::string&) {
            ++calls;
            return true;
        });

        const NativeVmResult first = vm.run(program, 0x0000, 0x1234, 0, 4);
        const int callsAfterBudget = calls;
        const NativeVmResult second = vm.resume(100);
        const bool ok = first == NativeVmResult::FrameBudget && callsAfterBudget == 4 &&
                        second == NativeVmResult::Success && calls == 10;
        record("NativeVm: instruction budget", ok,
               "A budgeted run stops and resumes where it left off",
               getTimeMs38() - start);
    }

    // Test 18: Return stops the block before its End
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendInstruction(body, 0x1021, {});  // Enable
        appendInstruction(body, 0x001E, {});  // Return
        appendInstruction(body, 0x1022, {});  // Disable, never reached

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int enabled = 0;
        int disabled = 0;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });
        vm.registerCommand(0x1022, [&disabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                               ScriptValue&, std::string&) {
            ++disabled;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && enabled == 1 && disabled == 0;
        record("NativeVm: Return stops the block", ok,
               "Return ends the run before the remaining instructions execute",
               getTimeMs38() - start);
    }

    // Test 19: a handler failure surfaces the handler's own message
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendInstruction(body, 0x1021, {});

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        vm.registerCommand(0x1021, [](NativeCommandContext&, const std::vector<NativeToken>&,
                                      ScriptValue&, std::string& error) {
            error = "handler refused";
            return false;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Error &&
                        vm.getLastError() == "handler refused" &&
                        vm.getLastErrorOpcode() == 0x1021;
        record("NativeVm: handler failure", ok,
               "A failing handler reports its message and the failing opcode",
               getTimeMs38() - start);
    }

    // Test 20: a reference literal in an expression resolves through the table
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        std::vector<uint8_t> target;
        target.push_back('f');
        appendU16(target, 1);

        // set x to (ref literal SCRO[1]) == 0x000446A7
        std::vector<uint8_t> expression;
        expression.push_back(0x20);
        expression.push_back(NATIVE_SCDA_REFERENCE_LITERAL_CHAR);
        appendU16(expression, 2);
        expression.push_back(0x20);
        expression.push_back('n');
        appendU32(expression, 0x000446A7);
        expression.push_back(0x20);
        expression.push_back('=');
        expression.push_back('=');

        appendSet(body, target, expression);

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        vm.setReferences({{NativeReferenceKind::Scro, 0x000446A1, 0},
                          {NativeReferenceKind::Scro, 0x000446A7, 0}});

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success &&
                        vm.variables().get(1).toInt() == 1;
        record("NativeVm: reference literal", ok,
               "A reference literal resolves to the SCRO FormID it indexes",
               getTimeMs38() - start);
    }

    // Test 21: a global variable round-trips through the 'G' type char. The
    // global index is a u16, so the FormID must fit in 16 bits.
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        std::vector<uint8_t> target;
        target.push_back('G');
        appendU16(target, 0x2345);

        appendSet(body, target, textExpression({"11"}));

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success &&
                        vm.getGlobal(0x2345).toInt() == 11;
        record("NativeVm: global variable", ok,
               "Set writes a global variable addressed by its FormID",
               getTimeMs38() - start);
    }

    // Test 21b: the remote form of Set writes a variable of another script.
    // Its payload starts with 0x72 and places the expression length after the
    // remote variable index, so the local length equation must not be applied.
    // 0x72 is also the type char of a reference variable, so the local reading
    // is tried first and the remote reading is the fallback.
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        std::vector<uint8_t> payload;
        payload.push_back(NATIVE_SCDA_REMOTE_SET_CHAR);
        appendU16(payload, 1);          // reference slot 1
        payload.push_back('f');         // remote variable type
        appendU16(payload, 0x000B);     // remote variable index
        const std::vector<uint8_t> expression = textExpression({"0"});
        appendU16(payload, static_cast<uint16_t>(expression.size()));
        payload.insert(payload.end(), expression.begin(), expression.end());
        appendInstruction(body, 0x0015, payload);

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        const bool framed = program.instructions.size() == 3 &&
                            !program.instructions[1].framingFailed &&
                            program.instructions[1].tokens.size() == 1 &&
                            program.instructions[1].tokens[0].index == 0x000B &&
                            program.instructions[1].expressionDecoded;
        record("NativeDecoder: remote Set", framed,
               "A 0x72 Set payload frames as [refSlot][type][varIndex][elen][expr]",
               getTimeMs38() - start);
    }

    // Test 21c: a payload that starts with 0x72 is always the remote form, even
    // when the local two token reading would also satisfy the length equation.
    // The remote variable index belongs to the target script's SLSD table, so
    // the local reading is never taken for a 0x72 payload.
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        std::vector<uint8_t> payload;
        payload.push_back(NATIVE_SCDA_REMOTE_SET_CHAR);
        appendU16(payload, 1);
        payload.push_back('f');
        appendU16(payload, 8);
        const std::vector<uint8_t> expression = textExpression({"1"});
        appendU16(payload, static_cast<uint16_t>(expression.size()));
        payload.insert(payload.end(), expression.begin(), expression.end());
        appendInstruction(body, 0x0015, payload);

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        const bool framed = program.instructions.size() == 3 &&
                            !program.instructions[1].framingFailed &&
                            program.instructions[1].tokens.size() == 1 &&
                            program.instructions[1].tokens[0].typeChar == 'f' &&
                            program.instructions[1].tokens[0].index == 8 &&
                            program.instructions[1].expressionDecoded;
        record("NativeDecoder: remote Set wins", framed,
               "A 0x72 Set payload reads as the remote form, not a local target pair",
               getTimeMs38() - start);
    }

    // Test 21d: a reference operand followed by a local variable operand keeps
    // both tokens. The bytecode for a property access and for two adjacent
    // operands is identical, so the plain reading wins whenever it satisfies the
    // declared count. Folding unconditionally would collapse the pair and break
    // the many argument lists that pass a reference and a local variable.
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        std::vector<uint8_t> payload;
        appendU16(payload, 2);
        payload.push_back('r');
        appendU16(payload, 7);
        payload.push_back('s');
        appendU16(payload, 1);
        appendInstruction(body, 0x1052, payload);

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        const bool framed = program.instructions.size() == 3 &&
                            !program.instructions[1].framingFailed &&
                            program.instructions[1].tokens.size() == 2 &&
                            program.instructions[1].tokens[0].typeChar == 'r' &&
                            program.instructions[1].tokens[0].index == 7 &&
                            !program.instructions[1].tokens[0].hasMember &&
                            program.instructions[1].tokens[1].typeChar == 's' &&
                            program.instructions[1].tokens[1].index == 1;
        record("NativeDecoder: adjacent operands", framed,
               "A reference and a local variable stay two operands when argc says two",
               getTimeMs38() - start);
    }

    // Test 21e: the same byte shape folds into one operand when the declared
    // count only fits the folded reading. This is the reference property form,
    // where the member index selects a variable on the referenced object.
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        std::vector<uint8_t> payload;
        appendU16(payload, 1);
        payload.push_back('r');
        appendU16(payload, 5);
        payload.push_back('s');
        appendU16(payload, 9);
        appendInstruction(body, 0x1076, payload);

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        const bool framed = program.instructions.size() == 3 &&
                            !program.instructions[1].framingFailed &&
                            program.instructions[1].tokens.size() == 1 &&
                            program.instructions[1].tokens[0].typeChar == 'r' &&
                            program.instructions[1].tokens[0].index == 5 &&
                            program.instructions[1].tokens[0].hasMember &&
                            program.instructions[1].tokens[0].memberIndex == 9;
        record("NativeDecoder: reference property folds", framed,
               "A reference and member fold into one operand when argc says one",
               getTimeMs38() - start);
    }

    // Test 22: a nested if inside a taken branch is skipped as a whole
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendConditional(body, 0x0016, textExpression({"0"}));  // if 0
        appendConditional(body, 0x0016, textExpression({"1"}));  // nested if 1
        appendInstruction(body, 0x1021, {});                     // Enable
        appendInstruction(body, 0x0019, {});                     // nested endif
        appendElse(body);                     // else
        appendInstruction(body, 0x1022, {});                     // Disable
        appendInstruction(body, 0x0019, {});                     // endif

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int enabled = 0;
        int disabled = 0;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });
        vm.registerCommand(0x1022, [&disabled](NativeCommandContext&, const std::vector<NativeToken>&,
                                               ScriptValue&, std::string&) {
            ++disabled;
            return true;
        });

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success && enabled == 0 && disabled == 1;
        record("NativeVm: nested if skipped", ok,
               "A false outer condition skips a nested if without running its body",
               getTimeMs38() - start);
    }
}

void ScriptVMTests::testNativeScdaDispatch() {
    // Test 1: ScriptEventList (form, bitmask) OR accumulation and test
    {
        const float start = getTimeMs38();
        ScriptEventList list;
        list.addEvent(0x200, 0x10);
        list.addEvent(0x200, 0x80);
        list.addEvent(0x300, 0x04);
        const bool ok = list.events().size() == 2 &&
                        list.eventMask(0x200) == 0x90 &&
                        list.testEvent(0x200, 0x10) &&
                        list.testEvent(0x200, 0x80) &&
                        !list.testEvent(0x200, 0x04) &&
                        list.testEvent(0x300, 0x04);
        record("NativeVm: ScriptEventList OR accumulation", ok,
               "0x4FB580 ORs event bits per form and 0x4FB5F0 tests them",
               getTimeMs38() - start);
    }

    // Test 2: local variable records are double values plus a type byte
    {
        const float start = getTimeMs38();
        ScriptEventList list;
        list.variables().setDouble(3, 2.5, 1);
        ScriptData script;
        ScriptVariable descriptor;
        descriptor.index = 2;
        descriptor.name = "fQuestDelayTime";
        descriptor.type = ScriptValue::Type::Float;
        descriptor.defaultValue = ScriptValue::makeFloat(2.5f);
        script.variables.push_back(descriptor);
        list.initializeLocals(script);

        const bool ok = list.variables().contains(3) &&
                        list.variables().getDouble(3) == 2.5 &&
                        list.variables().getType(3) == 1 &&
                        list.variables().get(3).toFloat() == 2.5f &&
                        list.variables().contains(2) &&
                        list.variables().getDouble(2) == 2.5 &&
                        list.variables().getType(2) == 1;
        record("NativeVm: ScriptEventList locals", ok,
               "Locals are ScriptEventList+0x0C double records with a type flag",
               getTimeMs38() - start);
    }

    // Test 3: event-backed blocks run only when their event bit is set
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> code;
        std::vector<uint8_t> modeBody;
        appendInstruction(modeBody, 0x1021, {});  // Enable
        appendBeginBlock(code, 0x0000, modeBody);
        std::vector<uint8_t> deathBody;
        appendInstruction(deathBody, 0x1022, {});  // Disable
        appendBeginBlock(code, 0x000A, deathBody); // ondeath

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        int enabled = 0;
        int disabled = 0;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&,
                                              const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });
        vm.registerCommand(0x1022, [&disabled](NativeCommandContext&,
                                               const std::vector<NativeToken>&,
                                               ScriptValue&, std::string&) {
            ++disabled;
            return true;
        });

        const NativeVmResult skipped =
            vm.run(program, 0x000A, 0x200, 0, 1000);
        const bool skippedOk = skipped == NativeVmResult::Success &&
                               vm.wasLastRunSkippedByEvent() && disabled == 0;
        vm.eventList().addEvent(0x200, 0x10);
        const NativeVmResult fired =
            vm.run(program, 0x000A, 0x200, 0, 1000);
        const bool firedOk = fired == NativeVmResult::Success &&
                             !vm.wasLastRunSkippedByEvent() && disabled == 1;
        const NativeVmResult mode = vm.run(program, 0x0000, 0x200, 0, 1000);
        const bool modeOk = mode == NativeVmResult::Success && enabled == 1;
        record("NativeVm: event block gating", skippedOk && firedOk && modeOk,
               "OnDeath runs only after its event bit is ORed into ScriptEventList",
               getTimeMs38() - start);
    }

    // Test 3b: OnMurder (0x000B, bit 0x20) and OnKnockout (0x000C, bit 0x40)
    // use the same event-list gating as OnDeath.
    {
        const float start = getTimeMs38();
        uint32_t murderBit = 0;
        uint32_t knockoutBit = 0;
        const bool bitsOk = nativeBlockEventBit(0x000B, murderBit) &&
                            nativeBlockEventBit(0x000C, knockoutBit) &&
                            murderBit == 0x20u && knockoutBit == 0x40u;

        std::vector<uint8_t> code;
        std::vector<uint8_t> murderBody;
        appendInstruction(murderBody, 0x1021, {});  // Enable
        appendBeginBlock(code, 0x000B, murderBody);
        std::vector<uint8_t> knockoutBody;
        appendInstruction(knockoutBody, 0x1022, {});  // Disable
        appendBeginBlock(code, 0x000C, knockoutBody);
        const NativeDecodeResult program = decodeNativeScda(code);

        NativeScdaVm vm;
        int murderRuns = 0;
        int knockoutRuns = 0;
        vm.registerCommand(0x1021, [&murderRuns](NativeCommandContext&,
                                                 const std::vector<NativeToken>&,
                                                 ScriptValue&, std::string&) {
            ++murderRuns;
            return true;
        });
        vm.registerCommand(0x1022, [&knockoutRuns](NativeCommandContext&,
                                                   const std::vector<NativeToken>&,
                                                   ScriptValue&, std::string&) {
            ++knockoutRuns;
            return true;
        });

        const NativeVmResult murderSkipped = vm.run(program, 0x000B, 0x200, 0, 1000);
        const bool murderSkippedFlag = vm.wasLastRunSkippedByEvent();
        const NativeVmResult knockoutSkipped = vm.run(program, 0x000C, 0x200, 0, 1000);
        const bool knockoutSkippedFlag = vm.wasLastRunSkippedByEvent();
        const bool unsetOk =
            murderSkipped == NativeVmResult::Success && murderSkippedFlag &&
            knockoutSkipped == NativeVmResult::Success && knockoutSkippedFlag &&
            murderRuns == 0 && knockoutRuns == 0;

        vm.eventList().addEvent(0x200, 0x20);
        const NativeVmResult murderFired = vm.run(program, 0x000B, 0x200, 0, 1000);
        const bool murderFiredFlag = vm.wasLastRunSkippedByEvent();
        const NativeVmResult knockoutStillSkipped =
            vm.run(program, 0x000C, 0x200, 0, 1000);
        const bool knockoutStillSkippedFlag = vm.wasLastRunSkippedByEvent();
        const bool murderOk = murderFired == NativeVmResult::Success &&
                              !murderFiredFlag && murderRuns == 1 &&
                              knockoutStillSkipped == NativeVmResult::Success &&
                              knockoutStillSkippedFlag && knockoutRuns == 0;

        vm.eventList().addEvent(0x200, 0x40);
        const NativeVmResult knockoutFired = vm.run(program, 0x000C, 0x200, 0, 1000);
        const bool knockoutFiredFlag = vm.wasLastRunSkippedByEvent();
        const bool knockoutOk = knockoutFired == NativeVmResult::Success &&
                                !knockoutFiredFlag && knockoutRuns == 1;

        record("NativeVm: OnMurder and OnKnockout event gating",
               bitsOk && unsetOk && murderOk && knockoutOk,
               "OnMurder (0x20) and OnKnockout (0x40) blocks run only on their event bits",
               getTimeMs38() - start);
    }

    // Test 4: opcode 0 is rejected at decode; unused control slots are
    // explicit unimplemented errors at run
    {
        const float start = getTimeMs38();
        const NativeDecodeResult invalid = decodeNativeScda({0x00, 0x00, 0x00, 0x00});
        const bool decodeRejected = !invalid.success &&
                                    invalid.error.find("invalid opcode 0x0000") !=
                                        std::string::npos;

        std::vector<uint8_t> body;
        appendInstruction(body, 0x0012, {});  // Unused12
        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);
        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        const NativeVmResult result = vm.run(program, 0x0000, 0x200, 0, 1000);
        const bool unusedRejected =
            result == NativeVmResult::Error &&
            vm.getLastError().find("unimplemented opcode 0x0012") !=
                std::string::npos;
        record("NativeVm: invalid and unused opcodes", decodeRejected && unusedRejected,
               "0x0000 fails decode and unused control slots fail as unimplemented",
               getTimeMs38() - start);
    }

    // Test 5: the v1013 top-30 frequency opcodes are all covered by the
    // structural switch or the confirmed dispatch table
    {
        const float start = getTimeMs38();
        const uint16_t top30[] = {
            0x0015, 0x0019, 0x0016, 0x001C, 0x0010, 0x0011, 0x001D, 0x0018,
            0x1039, 0x0017, 0x100D, 0x1013, 0x101D, 0x105E, 0x1021, 0x1000,
            0x109E, 0x1022, 0x1002, 0x1052, 0x101E, 0x100F, 0x101C, 0x1033,
            0x1059, 0x1097, 0x001E, 0x1016, 0x1089, 0x1034,
        };
        size_t specCount = 0;
        const ConfirmedNativeCommandSpec* specs = confirmedNativeCommandSpecs(specCount);
        auto isControl = [](uint16_t opcode) {
            return opcode == 0x0010 || opcode == 0x0011 || opcode == 0x0015 ||
                   opcode == 0x0016 || opcode == 0x0017 || opcode == 0x0018 ||
                   opcode == 0x0019 || opcode == 0x001C || opcode == 0x001D ||
                   opcode == 0x001E;
        };
        bool allCovered = true;
        for (uint16_t opcode : top30) {
            if (isControl(opcode)) continue;
            bool found = false;
            for (size_t i = 0; i < specCount; ++i) {
                if (specs[i].opcode == opcode) {
                    found = true;
                    break;
                }
            }
            if (!found) allCovered = false;
        }
        record("NativeVm: top-30 opcode coverage", allCovered && specCount == 40,
               "All 30 top-frequency opcodes are in the control switch or confirmed dispatch",
               getTimeMs38() - start);
    }

    // Test 6: every confirmed dispatch opcode evaluates its arguments and
    // reaches its handler. Every token count in minArgs..maxArgs must succeed,
    // and one token below minArgs must fail.
    {
        const float start = getTimeMs38();
        size_t specCount = 0;
        const ConfirmedNativeCommandSpec* specs = confirmedNativeCommandSpecs(specCount);
        bool allOk = specCount == 40;
        int v1016Count = 0;
        std::string failure;

        struct RunObservation {
            bool decodeOk = false;
            NativeVmResult result = NativeVmResult::Error;
            bool sinkCalled = false;
            uint16_t opcode = 0;
            uint32_t self = 0;
            int opcodeCount = 0;
            std::vector<ScriptValue> args;
            std::string error;
        };

        auto runTokenCount = [](const ConfirmedNativeCommandSpec& spec,
                                size_t tokenCount) {
            RunObservation obs;
            std::vector<uint8_t> payload;
            appendU16(payload, static_cast<uint16_t>(tokenCount));
            for (size_t t = 0; t < tokenCount; ++t) {
                payload.push_back('n');
                appendU32(payload, static_cast<uint32_t>(t + 1));
            }
            std::vector<uint8_t> body;
            appendInstruction(body, spec.opcode, payload);
            std::vector<uint8_t> code;
            appendBeginBlock(code, 0x0000, body);
            const NativeDecodeResult program = decodeNativeScda(code);
            obs.decodeOk = program.success;
            if (!program.success) return obs;

            NativeScdaVm vm;
            registerConfirmedNativeDispatch(
                vm, nullptr,
                [&obs](const ConfirmedNativeCommandSpec& seenSpec,
                       NativeCommandContext& context,
                       const std::vector<ScriptValue>& args,
                       ScriptValue& returnValue, std::string&) {
                    obs.sinkCalled = true;
                    obs.opcode = seenSpec.opcode;
                    obs.self = context.selfRef;
                    obs.args = args;
                    returnValue = ScriptValue::makeInt(1);
                    return true;
                });
            obs.result = vm.run(program, 0x0000, 0x1234, 0, 1000);
            obs.opcodeCount = vm.getOpcodeExecutionCount(spec.opcode);
            obs.error = vm.getLastError();
            return obs;
        };

        auto argsOk = [](const RunObservation& obs, const ConfirmedNativeCommandSpec& spec,
                         size_t tokenCount) {
            if (!obs.decodeOk || obs.result != NativeVmResult::Success ||
                !obs.sinkCalled || obs.opcode != spec.opcode || obs.self != 0x1234 ||
                obs.args.size() != tokenCount || obs.opcodeCount != 1) {
                return false;
            }
            for (size_t t = 0; t < obs.args.size(); ++t) {
                if (obs.args[t].toInt() != static_cast<int32_t>(t + 1)) {
                    return false;
                }
            }
            return true;
        };

        for (size_t i = 0; i < specCount; ++i) {
            const ConfirmedNativeCommandSpec& spec = specs[i];
            if (spec.v1016Confirmed) ++v1016Count;

            if (spec.textCommand) {
                std::vector<uint8_t> payload;
                appendU16(payload, 1);  // argc: text only, no reference token
                const std::string text = "hello";
                appendU16(payload, static_cast<uint16_t>(text.size()));
                payload.insert(payload.end(), text.begin(), text.end());
                if (spec.opcode == 0x1000) {
                    appendU16(payload, 0);  // format argument count
                    appendU16(payload, 0);  // button count
                } else {
                    appendU16(payload, 0);  // format count word (under-countable)
                    appendU16(payload, 0);  // value word
                    appendU16(payload, 0);  // zero tail word
                }
                std::vector<uint8_t> body;
                appendInstruction(body, spec.opcode, payload);
                std::vector<uint8_t> code;
                appendBeginBlock(code, 0x0000, body);
                const NativeDecodeResult program = decodeNativeScda(code);

                NativeScdaVm vm;
                bool sinkCalled = false;
                uint16_t seenOpcode = 0;
                uint32_t seenSelf = 0;
                std::vector<ScriptValue> seenArgs;
                registerConfirmedNativeDispatch(
                    vm, nullptr,
                    [&sinkCalled, &seenOpcode, &seenSelf, &seenArgs](
                        const ConfirmedNativeCommandSpec& seenSpec,
                        NativeCommandContext& context,
                        const std::vector<ScriptValue>& args,
                        ScriptValue& returnValue, std::string&) {
                        sinkCalled = true;
                        seenOpcode = seenSpec.opcode;
                        seenSelf = context.selfRef;
                        seenArgs = args;
                        returnValue = ScriptValue::makeInt(1);
                        return true;
                    });
                const NativeVmResult result = vm.run(program, 0x0000, 0x1234, 0, 1000);
                bool ok = program.success && result == NativeVmResult::Success &&
                          sinkCalled && seenOpcode == spec.opcode &&
                          seenSelf == 0x1234 && seenArgs.size() == 1 &&
                          seenArgs[0].type == ScriptValue::Type::String &&
                          seenArgs[0].strVal == "hello" &&
                          vm.getOpcodeExecutionCount(spec.opcode) == 1;
                if (!ok && failure.empty()) {
                    failure = std::string("opcode 0x") + std::to_string(spec.opcode) +
                              " (" + spec.name + ") text";
                }
                allOk = allOk && ok;
                continue;
            }

            for (size_t tokenCount = spec.minArgs; tokenCount <= spec.maxArgs;
                 ++tokenCount) {
                const RunObservation obs = runTokenCount(spec, tokenCount);
                const bool ok = argsOk(obs, spec, tokenCount);
                if (!ok && failure.empty()) {
                    failure = std::string("opcode 0x") + std::to_string(spec.opcode) +
                              " (" + spec.name + ") argc=" +
                              std::to_string(tokenCount) + " error=" + obs.error;
                }
                allOk = allOk && ok;
            }

            if (spec.minArgs > 0) {
                const size_t belowMin = static_cast<size_t>(spec.minArgs) - 1;
                const RunObservation obs = runTokenCount(spec, belowMin);
                const bool ok =
                    obs.decodeOk && obs.result == NativeVmResult::Error &&
                    !obs.sinkCalled &&
                    obs.error.find("expects") != std::string::npos;
                if (!ok && failure.empty()) {
                    failure = std::string("opcode 0x") + std::to_string(spec.opcode) +
                              " (" + spec.name + ") below-min argc=" +
                              std::to_string(belowMin) + " error=" + obs.error;
                }
                allOk = allOk && ok;
            }
        }
        allOk = allOk && v1016Count == 20;
        record("NativeVm: confirmed 40 opcode dispatch", allOk,
               failure.empty()
                   ? "All 40 confirmed opcodes accept minArgs..maxArgs and reject below minArgs"
                   : ("failed: " + failure),
               getTimeMs38() - start);
    }

    // Test 6b: StartConversation's Topic argument is optional (v1016 §2):
    // argc=1 succeeds with one argument, argc=0 is rejected.
    {
        const float start = getTimeMs38();
        auto execute = [](size_t tokenCount, bool& sinkCalled, size_t& argCount,
                          NativeVmResult& result, std::string& error) {
            std::vector<uint8_t> payload;
            appendU16(payload, static_cast<uint16_t>(tokenCount));
            for (size_t t = 0; t < tokenCount; ++t) {
                payload.push_back('n');
                appendU32(payload, static_cast<uint32_t>(0x1234 + t));
            }
            std::vector<uint8_t> body;
            appendInstruction(body, 0x1056, payload);
            std::vector<uint8_t> code;
            appendBeginBlock(code, 0x0000, body);
            const NativeDecodeResult program = decodeNativeScda(code);
            NativeScdaVm vm;
            sinkCalled = false;
            argCount = 0;
            registerConfirmedNativeDispatch(
                vm, nullptr,
                [&sinkCalled, &argCount](
                    const ConfirmedNativeCommandSpec&,
                    NativeCommandContext&,
                    const std::vector<ScriptValue>& args,
                    ScriptValue& returnValue, std::string&) {
                    sinkCalled = true;
                    argCount = args.size();
                    returnValue = ScriptValue::makeInt(1);
                    return true;
                });
            result = program.success ? vm.run(program, 0x0000, 0x1234, 0, 1000)
                                     : NativeVmResult::Error;
            error = vm.getLastError();
        };

        bool argc1Sink = false;
        size_t argc1Args = 0;
        NativeVmResult argc1Result = NativeVmResult::Error;
        std::string argc1Error;
        execute(1, argc1Sink, argc1Args, argc1Result, argc1Error);

        bool argc0Sink = false;
        size_t argc0Args = 0;
        NativeVmResult argc0Result = NativeVmResult::Success;
        std::string argc0Error;
        execute(0, argc0Sink, argc0Args, argc0Result, argc0Error);

        const bool ok = argc1Result == NativeVmResult::Success && argc1Sink &&
                        argc1Args == 1 && !argc0Sink && argc0Args == 0 &&
                        argc0Result == NativeVmResult::Error &&
                        argc0Error.find("StartConversation expects 1..2 arguments, got 0") !=
                            std::string::npos;
        record("NativeVm: StartConversation optional Topic boundary", ok,
               "StartConversation accepts argc=1 (optional Topic) and rejects argc=0",
               getTimeMs38() - start);
    }

    // Test 7: SetStage (top-frequency 0x1039) updates the quest stage
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> payload;
        appendU16(payload, 2);
        payload.push_back('n');
        appendU32(payload, 0x1234);  // quest form ID
        payload.push_back('n');
        appendU32(payload, 10);      // stage

        std::vector<uint8_t> body;
        appendInstruction(body, 0x1039, payload);
        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);
        const NativeDecodeResult program = decodeNativeScda(code);

        QuestFlowController questFlowController;
        QuestRecord questRecord;
        questRecord.formID = 0x1234;
        questRecord.fullName = "Stage Quest";
        questRecord.stages.push_back({10});
        questFlowController.registerQuest(questRecord);
        ScriptFunctions functions;
        functions.init(nullptr, nullptr, nullptr, nullptr, &questFlowController);

        NativeScdaVm vm;
        registerConfirmedNativeDispatch(vm, &functions);
        const NativeVmResult result = vm.run(program, 0x0000, 0x1234, 0, 1000);
        const bool ok = result == NativeVmResult::Success &&
                        questFlowController.getCurrentStage(0x1234) == 10;
        record("NativeVm: SetStage dispatch effect", ok,
               "SetStage evaluates its two arguments and advances the quest stage",
               getTimeMs38() - start);
    }

    // Test 8: Set + expression stack keep local and global scopes separate
    {
        const float start = getTimeMs38();
        auto localTarget = [](char type, uint16_t index) {
            std::vector<uint8_t> target;
            target.push_back(type);
            appendU16(target, index);
            return target;
        };
        std::vector<uint8_t> body;
        appendSet(body, localTarget('f', 1), textExpression({"10"}));
        appendSet(body, localTarget('G', 0x2345), textExpression({"20"}));

        // f2 = f1 + G 0x2345
        std::vector<uint8_t> expr;
        expr.push_back(0x20);
        expr.push_back('f');
        appendU16(expr, 1);
        expr.push_back(0x20);
        expr.push_back('G');
        appendU16(expr, 0x2345);
        expr.push_back(0x20);
        expr.push_back('+');
        appendSet(body, localTarget('f', 2), expr);

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);
        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        const NativeVmResult result = vm.run(program, 0x0000, 0x200, 0, 1000);
        const bool ok = result == NativeVmResult::Success &&
                        vm.variables().getDouble(1) == 10.0 &&
                        vm.getGlobalFloat(0x2345) == 20.0f &&
                        vm.variables().getDouble(2) == 30.0 &&
                        vm.variables().getType(2) ==
                            static_cast<uint8_t>(ScriptValue::Type::Float);
        record("NativeVm: local and global scopes", ok,
               "Set writes local ScriptEventList doubles and GLOB float globals separately",
               getTimeMs38() - start);
    }

    // Test 9: the condition runtime bridge reaches the VM expression dispatch
    // and reads the VM GLOB +0x24 table when a VM is supplied
    {
        const float start = getTimeMs38();
        NativeScdaVm vm;
        bool expressionCalled = false;
        int seenParam = -1;
        vm.registerExpressionFunction(
            0x103A,  // GetStage
            [&expressionCalled, &seenParam](NativeCommandContext&,
                                            const std::vector<ScriptValue>& args,
                                            ScriptValue& returnValue,
                                            std::string&) {
                expressionCalled = true;
                seenParam = args.empty() ? -1 : args[0].toInt();
                returnValue = ScriptValue::makeInt(7);
                return true;
            });
        vm.setGlobalFloat(0x0200, 42.0f);

        ScriptFunctions functions;
        dialogue::ScriptFunctionConditionRuntime runtime(functions, {}, &vm);
        float result = 0.0f;
        const bool queried = runtime.query(58, 0x1234, 99, 0, result);
        const bool globalOk = runtime.global_value(0x0200) == 42.0f;
        const bool ok = queried && expressionCalled && seenParam == 99 &&
                        result == 7.0f && globalOk;
        record("NativeVm: condition bridge connection", ok,
               "Condition queries use the VM expression handler and global float table",
               getTimeMs38() - start);
    }

    // Test 10: quest trigger runs only running quests on the 5.0 s period
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendInstruction(body, 0x1021, {});
        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);
        const NativeDecodeResult program = decodeNativeScda(code);

        int enabled = 0;
        NativeScdaVm vm;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&,
                                              const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });

        ScriptExecutionTrigger trigger;
        trigger.addQuestScript(program, 0x500, 0x600);
        trigger.setQuestRunning(0x600, false);
        const int notRunning = trigger.update(10.0f, vm);
        trigger.setQuestRunning(0x600, true);
        const int beforeDelay = trigger.update(4.9f, vm);
        const int atDelay = trigger.update(0.2f, vm);
        const bool periodStarted = enabled == 1 && atDelay == 1;
        const int beforeSecond = trigger.update(4.8f, vm);
        const int atSecond = trigger.update(0.2f, vm);
        const bool ok = notRunning == 0 && beforeDelay == 0 && periodStarted &&
                        beforeSecond == 0 && atSecond == 1 && enabled == 2 &&
                        trigger.getQuestRunCount() == 2;
        record("NativeVm: quest trigger period", ok,
               "Quest scripts run only when running and after fQuestScriptDelayTime (5.0 s)",
               getTimeMs38() - start);
    }

    // Test 11: fQuestDelayTime overrides the default quest period
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendInstruction(body, 0x1021, {});
        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);
        const NativeDecodeResult program = decodeNativeScda(code);

        ScriptData script;
        ScriptVariable delayVar;
        delayVar.index = 1;
        delayVar.name = "fQuestDelayTime";
        delayVar.type = ScriptValue::Type::Float;
        delayVar.defaultValue = ScriptValue::makeFloat(2.5f);
        script.variables.push_back(delayVar);

        int enabled = 0;
        NativeScdaVm vm;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&,
                                              const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });

        ScriptExecutionTrigger trigger;
        trigger.addQuestScript(program, 0x501, 0x601, &script);
        trigger.setQuestRunning(0x601, true);
        const int before = trigger.update(2.4f, vm);
        const int at = trigger.update(0.2f, vm);
        const bool delayOk =
            questScriptDelayForScript(script, trigger.instance(0)->eventList) == 2.5f;
        const bool ok = before == 0 && at == 1 && enabled == 1 && delayOk;
        record("NativeVm: fQuestDelayTime override", ok,
               "A script fQuestDelayTime variable sets the quest period",
               getTimeMs38() - start);
    }

    // Test 12: object trigger is event driven, not per frame; queued bits run
    // the matching event blocks and the initial run comes from the empty list
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> code;
        std::vector<uint8_t> modeBody;
        appendInstruction(modeBody, 0x1021, {});  // Enable
        appendBeginBlock(code, 0x0000, modeBody);
        std::vector<uint8_t> deathBody;
        appendInstruction(deathBody, 0x1022, {});  // Disable
        appendBeginBlock(code, 0x000A, deathBody); // ondeath
        std::vector<uint8_t> hitBody;
        appendInstruction(hitBody, 0x105E, {});    // Evp
        appendBeginBlock(code, 0x0008, hitBody);   // onhit
        const NativeDecodeResult program = decodeNativeScda(code);

        int enabled = 0;
        int disabled = 0;
        int hitRuns = 0;
        NativeScdaVm vm;
        vm.registerCommand(0x1021, [&enabled](NativeCommandContext&,
                                              const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++enabled;
            return true;
        });
        vm.registerCommand(0x1022, [&disabled](NativeCommandContext&,
                                               const std::vector<NativeToken>&,
                                               ScriptValue&, std::string&) {
            ++disabled;
            return true;
        });
        vm.registerCommand(0x105E, [&hitRuns](NativeCommandContext&,
                                              const std::vector<NativeToken>&,
                                              ScriptValue&, std::string&) {
            ++hitRuns;
            return true;
        });

        ScriptExecutionTrigger trigger;
        trigger.addObjectScript(program, 0x700, 0x701);
        const int initial = trigger.update(0.016f, vm);
        const int idle = trigger.update(0.016f, vm);
        const bool initialOk = initial == 1 && idle == 0 && enabled == 1 &&
                               disabled == 0 && hitRuns == 0;

        const int notified1 = trigger.fireEvent(0x701, 0x10);
        const int notified2 = trigger.fireEvent(0x701, 0x80);
        const uint32_t mask = trigger.instance(0)->eventList.eventMask(0x701);
        const int eventRun = trigger.update(0.016f, vm);
        const bool eventOk = notified1 == 1 && notified2 == 1 && mask == 0x90 &&
                             eventRun == 1 && enabled == 2 && disabled == 1 &&
                             hitRuns == 1;
        const int afterEvent = trigger.update(0.016f, vm);
        const bool noRepeat = afterEvent == 0 && disabled == 1 && hitRuns == 1;
        record("NativeVm: object event trigger", initialOk && eventOk && noRepeat,
               "Object scripts run on the empty-list launch and on accumulated event bits only",
               getTimeMs38() - start);
    }

    // Test 13: ScriptManager isolated event path notifies active object
    // scripts and keeps the persistent script alive across runs
    {
        const float start = getTimeMs38();
        ScriptManager mgr;
        mgr.init(nullptr, nullptr, nullptr, nullptr);

        ScriptData script;
        script.formID = 0x4000;
        script.editorID = "NativeEventProbe";
        script.scriptType = ScriptType::Object;
        // SCPT Prologue (0x001D, length 0) followed by a gamemode Enable block.
        script.bytecode.push_back(0x1D);
        script.bytecode.push_back(0x00);
        script.bytecode.push_back(0x00);
        script.bytecode.push_back(0x00);
        std::vector<uint8_t> body;
        appendInstruction(body, 0x1021, {});
        appendBeginBlock(script.bytecode, 0x0000, body);
        mgr.addScript(script);

        const int started = mgr.startScript(0x4000, 0x5000);
        mgr.update(0.016f);
        const int notified = mgr.fireEvent(0x5000, 0x10);
        mgr.update(0.016f);
        const bool ok = started >= 0 && notified == 1 &&
                        mgr.getActiveScriptCount() == 1;
        record("NativeVm: ScriptManager event path", ok,
               "fireEvent queues an object script and the script persists after its run",
               getTimeMs38() - start);
    }
}

void ScriptVMTests::testNativeScdaBridge() {
    // Test 1: every bridged opcode maps to a FunctionID and is registered
    {
        const float start = getTimeMs38();
        NativeScdaVm vm;
        ScriptFunctions functions;
        const size_t registered = registerNativeFunctionBridge(vm, functions);

        // The bridge only forwards to FunctionIDs that actually have a
        // handler, so the expected count is the number of mapped entries
        // whose FunctionID is implemented.
        size_t expected = 0;
        bool allMapped = true;
        for (uint16_t opcode = 0x1000; opcode <= 0x1170; ++opcode) {
            FunctionID id;
            if (!mapNativeOpcodeToFunctionId(opcode, id)) {
                continue;
            }
            if (!functions.hasFunction(id)) {
                continue;
            }
            ++expected;
            if (!vm.hasCommand(opcode)) {
                allMapped = false;
            }
        }

        const bool ok = registered > 0 && registered == expected && allMapped;
        record("NativeBridge: opcodes registered", ok,
               "Every mapped native opcode with a handler has a forwarding handler",
               getTimeMs38() - start);
    }

    // Test 2: an opcode with no counterpart stays unregistered
    {
        const float start = getTimeMs38();
        FunctionID id;
        const bool mapped = mapNativeOpcodeToFunctionId(0x1004, id);  // Rotate
        const bool ok = !mapped;
        record("NativeBridge: unmapped opcode", ok,
               "An opcode without a FunctionID counterpart is not bridged",
               getTimeMs38() - start);
    }

    // Test 3: a bridged command forwards its selector and arguments
    {
        const float start = getTimeMs38();
        std::vector<uint8_t> body;
        appendMarker(body, 1);  // selector slot 1

        // The marker selector supplies the quest reference; the bridged
        // command only carries the stage token (nativeTokensToArguments
        // prepends the selector reference).
        std::vector<uint8_t> payload;
        appendU16(payload, 1);
        payload.push_back('n');
        appendU32(payload, 10);
        appendInstruction(body, 0x1039, payload);

        std::vector<uint8_t> code;
        appendBeginBlock(code, 0x0000, body);

        const NativeDecodeResult program = decodeNativeScda(code);
        NativeScdaVm vm;
        ScriptFunctions functions;

        // SetStage needs a quest flow controller, so give the bridge a real
        // one with the quest the block targets.
        QuestFlowController questFlowController;
        QuestRecord questRecord;
        questRecord.formID = 0x1234;
        questRecord.fullName = "Bridge Quest";
        questRecord.stages.push_back({10});
        questFlowController.registerQuest(questRecord);
        functions.init(nullptr, nullptr, nullptr, nullptr, &questFlowController);

        registerNativeFunctionBridge(vm, functions);
        vm.setCallTargets({0x1234});
        vm.variables().set(1, ScriptValue::makeRef(0x1234));

        const NativeVmResult result = vm.run(program, 0x0000, 0x1234);
        const bool ok = result == NativeVmResult::Success &&
                        questFlowController.getCurrentStage(0x1234) == 10;
        record("NativeBridge: command forwarded", ok,
               "A bridged command runs through the native VM without error",
               getTimeMs38() - start);
    }

    // Test 4: token conversion preserves literal kinds
    {
        const float start = getTimeMs38();
        NativeCommandContext context;
        context.referenceFormId = 0xABCD;

        std::vector<NativeToken> tokens;
        NativeToken integer;
        integer.kind = NativeTokenKind::Integer;
        integer.intValue = 42;
        tokens.push_back(integer);

        NativeToken text;
        text.kind = NativeTokenKind::String;
        text.text = "hello";
        tokens.push_back(text);

        const std::vector<ScriptValue> args = nativeTokensToArguments(context, tokens);
        const bool ok = args.size() == 3 &&
                        args[0].type == ScriptValue::Type::Ref &&
                        args[0].refVal == 0xABCD &&
                        args[1].toInt() == 42 &&
                        args[2].type == ScriptValue::Type::String &&
                        args[2].strVal == "hello";
        record("NativeBridge: token conversion", ok,
               "The selector becomes a Ref argument and literals keep their kind",
               getTimeMs38() - start);
    }

    // Test 5: a variable token reads its slot from the VM store instead of
    // passing the slot index through as a value.
    {
        const float start = getTimeMs38();
        NativeVariableStore store;
        store.set(3, ScriptValue::makeRef(0x5678));

        NativeCommandContext context;
        context.variables = &store;

        std::vector<NativeToken> tokens;
        NativeToken variable;
        variable.kind = NativeTokenKind::Variable;
        variable.index = 3;
        variable.intValue = 3;
        tokens.push_back(variable);

        const std::vector<ScriptValue> args = nativeTokensToArguments(context, tokens);
        const bool ok = args.size() == 1 &&
                        args[0].type == ScriptValue::Type::Ref &&
                        args[0].refVal == 0x5678;
        record("NativeBridge: variable token", ok,
               "A variable token resolves to its stored value, not its slot index",
               getTimeMs38() - start);
    }

    // Test 6: the mapping table is a bijection and both name spaces agree
    {
        const float start = getTimeMs38();
        std::string error;
        const bool valid = validateNativeFunctionMappings(error);

        size_t count = 0;
        const NativeFunctionMapping* mappings = nativeFunctionMappings(count);

        // Every row must also be reachable through the lookup the bridge uses,
        // so the table and the lookup cannot drift apart.
        bool lookupAgrees = true;
        for (size_t i = 0; i < count; ++i) {
            FunctionID id;
            if (!mapNativeOpcodeToFunctionId(mappings[i].opcode, id) ||
                id != mappings[i].functionId) {
                lookupAgrees = false;
            }
        }

        const bool ok = valid && lookupAgrees && count > 0;
        record("NativeBridge: mapping bijection", ok,
               valid ? "The native-to-FunctionID table is a bijection and both name spaces agree"
                     : error.c_str(),
               getTimeMs38() - start);
    }
}

// ============================================
// Run all tests
// ============================================
// ============================================
// Quest stage transition / journal / SCRI (v1022)
// ============================================
void ScriptVMTests::testQuestJournalRuntime() {
    auto makeCondition = [](uint16_t fn, uint8_t flags, float value,
                            uint32_t p1, uint32_t p2) {
        QuestCondition c;
        c.functionIndex = fn;
        c.flags = flags;
        c.comparisonOp = static_cast<uint8_t>(flags >> 5);
        c.comparisonValue = value;
        c.param1 = p1;
        c.param2 = p2;
        return c;
    };
    auto makeBlock = [](uint16_t ordinal, uint8_t qsdt, const char* text,
                        bool hasCnam) {
        QuestStageBlock b;
        b.scriptIndex = ordinal;
        b.qsdtFlags = qsdt;
        b.hasCnam = hasCnam;
        if (text) b.logText = text;
        return b;
    };

    // Test 1: SCRI/ICON/CNAM parse and record-wide QSDT ordinal.
    {
        const float start = getTimeMs38();
        auto appendSub = [](std::vector<uint8_t>& out, const char* type,
                            const std::vector<uint8_t>& body) {
            out.insert(out.end(), type, type + 4);
            const uint16_t size = static_cast<uint16_t>(body.size());
            out.push_back(static_cast<uint8_t>(size & 0xFF));
            out.push_back(static_cast<uint8_t>((size >> 8) & 0xFF));
            out.insert(out.end(), body.begin(), body.end());
        };
        auto ascii = [](const char* text) {
            return std::vector<uint8_t>(text, text + std::strlen(text));
        };
        std::vector<uint8_t> bytes;
        appendSub(bytes, "EDID", ascii("TestQuest"));
        appendSub(bytes, "ICON", ascii("Quests\\iconSEMisc.dds"));
        std::vector<uint8_t> scri;
        appendU32(scri, 0x00081F5B);
        appendSub(bytes, "SCRI", scri);
        appendSub(bytes, "INDX", {0x0A, 0x00});
        appendSub(bytes, "QSDT", {0x00});
        appendSub(bytes, "CNAM", ascii("ten"));
        appendSub(bytes, "QSDT", {0x00});
        appendSub(bytes, "CNAM", ascii("ten-b"));
        appendSub(bytes, "INDX", {0x14, 0x00});
        appendSub(bytes, "QSDT", {0x01});
        appendSub(bytes, "CNAM", ascii("twenty"));

        QuestRecord rec;
        const bool parsed = QuestRecordParser::parse(bytes.data(), bytes.size(), rec);
        const std::string* body2 = rec.findJournalText(2);
        const bool ok = parsed && rec.scriptFormID == 0x00081F5B &&
                        rec.iconPath == "Quests\\iconSEMisc.dds" &&
                        rec.stages.size() == 2 &&
                        rec.stages[0].blocks.size() == 2 &&
                        rec.stages[0].blocks[0].scriptIndex == 0 &&
                        rec.stages[0].blocks[1].scriptIndex == 1 &&
                        rec.stages[1].blocks.size() == 1 &&
                        rec.stages[1].blocks[0].scriptIndex == 2 &&
                        rec.stages[0].blocks[0].hasCnam &&
                        rec.stages[1].blocks[0].hasCnam &&
                        body2 != nullptr && *body2 == "twenty" &&
                        rec.findJournalText(99) == nullptr;
        record("QuestJournal: SCRI/ICON/CNAM/record-wide ordinal", ok,
               "QuestRecordParser stores scriptFormID, iconPath and QSDT ordinals",
               getTimeMs38() - start);
    }

    // Test 2: 0x529AC0 SetStage / 0x529750 GetStage / 0x529B30 GetStageDone
    // and block CTDA (0x56A950) gating.
    {
        const float start = getTimeMs38();
        QuestFlowController flow;
        const uint32_t qMain = 0x00081DD5;
        const uint32_t qGate = 0x00081DD6;

        QuestRecord gate;
        gate.formID = qGate;
        QuestStageEntry gate10;
        gate10.stageIndex = 10;
        gate.stages.push_back(gate10);

        QuestRecord rec;
        rec.formID = qMain;
        rec.fullName = "Journal Quest";
        rec.iconPath = "Quests\\iconSEMisc.dds";
        QuestStageEntry s10;
        s10.stageIndex = 10;
        s10.blocks.push_back(makeBlock(0, 0x00, "Stage ten", true));
        QuestStageEntry s20;
        s20.stageIndex = 20;
        QuestStageBlock blocked20 = makeBlock(1, 0x01, "Blocked twenty", true);
        blocked20.conditions.push_back(
            makeCondition(59, 0x00, 1.0f, qGate, 10));  // GetStageDone(qGate,10)==1
        s20.blocks.push_back(blocked20);
        QuestStageEntry s30;
        s30.stageIndex = 30;
        QuestStageBlock open30 = makeBlock(2, 0x01, "Open thirty", true);
        open30.conditions.push_back(
            makeCondition(59, 0x00, 1.0f, qGate, 10));
        s30.blocks.push_back(open30);
        rec.stages.push_back(s10);
        rec.stages.push_back(s20);
        rec.stages.push_back(s30);

        flow.registerQuest(gate);
        flow.registerQuest(rec);

        QuestJournalUpdateType lastType = QuestJournalUpdateType::UPDATE;
        int notifications = 0;
        flow.setJournalUpdateCallback(
            [&](const QuestJournalEntry& e) { ++notifications; lastType = e.updateType; });

        const bool unmatchedRejected = !flow.setStage(qMain, 99);
        const bool set10 = flow.setStage(qMain, 10);
        const bool stage10 = flow.getCurrentStage(qMain) == 10;
        const bool done10 = flow.getStageManager()->isStageDone(qMain, 10);
        const bool notDone20 = !flow.getStageManager()->isStageDone(qMain, 20);
        const bool newNotified = notifications == 1 &&
                                 lastType == QuestJournalUpdateType::NEW_QUEST;

        // Stage 20 entry is resolved (entry+1=1) even when its CTDA fails,
        // but the dated/journal/completion side effects do not happen.
        const bool set20 = flow.setStage(qMain, 20);
        const bool stage20 = flow.getCurrentStage(qMain) == 20;
        const bool done20 = flow.getStageManager()->isStageDone(qMain, 20);
        const bool blockedNoJournal = notifications == 1 &&
                                      !flow.isQuestCompleted(qMain);
        const bool noDate = [&]() {
            uint32_t d = 0;
            return !flow.getStageManager()->getBlockJournalDate(qMain, 20, 1, d);
        }();

        // Lower SetStage does not reduce byte[quest+0x5c] and does not re-run
        // stage 10's blocks because entry+1 is already set.
        const bool set10again = flow.setStage(qMain, 10);
        const bool maxKept = flow.getCurrentStage(qMain) == 20;
        const bool noDupNotification = notifications == 1;

        // Opening the gate makes the stage 30 condition pass and completes.
        const bool gateSet = flow.setStage(qGate, 10);
        const bool set30 = flow.setStage(qMain, 30);
        const bool stage30 = flow.getCurrentStage(qMain) == 30;
        const bool completed = flow.isQuestCompleted(qMain);
        const bool completeNotified =
            notifications == 2 && lastType == QuestJournalUpdateType::COMPLETED;

        const bool ok = unmatchedRejected && set10 && stage10 && done10 &&
                        notDone20 && newNotified && set20 && stage20 && done20 &&
                        blockedNoJournal && noDate && set10again && maxKept &&
                        noDupNotification && gateSet && set30 && stage30 &&
                        completed && completeNotified;
        record("QuestJournal: SetStage/GetStage/GetStageDone + block CTDA", ok,
               "0x529AC0/0x529B30 semantics and 0x56A950 block gate",
               getTimeMs38() - start);
    }

    // Test 3: 0x52AF40 CNAM body list, 0x52A8A0 filters, 0x6697A0 notification
    // types, selected quest, and ICON path (quest+0x28).
    {
        const float start = getTimeMs38();
        QuestFlowController flow;
        const uint32_t q = 0x00081DD7;
        QuestRecord rec;
        rec.formID = q;
        rec.fullName = "The Great Divide";
        rec.iconPath = "Quests\\iconSEMisc.dds";
        QuestStageEntry s10;
        s10.stageIndex = 10;
        s10.blocks.push_back(makeBlock(0, 0x00, "Stage ten journal", true));
        QuestStageEntry s20;
        s20.stageIndex = 20;
        s20.blocks.push_back(makeBlock(1, 0x00, "Stage twenty journal", true));
        QuestStageEntry s30;
        s30.stageIndex = 30;
        s30.blocks.push_back(makeBlock(2, 0x01, "Stage thirty complete", true));
        rec.stages.push_back(s10);
        rec.stages.push_back(s20);
        rec.stages.push_back(s30);
        flow.registerQuest(rec);

        std::vector<QuestJournalEntry> notes;
        flow.setJournalUpdateCallback(
            [&](const QuestJournalEntry& e) { notes.push_back(e); });

        flow.setStage(q, 10);
        const auto selected1 = flow.collectJournal(q, false);
        const auto active1 = flow.collectJournal(0, false);
        const auto completed1 = flow.collectJournal(0, true);
        const std::string* body = flow.getJournalText(q, 0);
        const bool first = notes.size() == 1 &&
            notes[0].updateType == QuestJournalUpdateType::NEW_QUEST &&
            notes[0].questName == "The Great Divide" &&
            notes[0].logText == "Stage ten journal" &&
            notes[0].iconPath == "Quests\\iconSEMisc.dds" &&
            notes[0].iconFullPath == "Icons\\Quests\\iconSEMisc.dds" &&
            !notes[0].dateText.empty() && notes[0].journalDate != 0 &&
            flow.getSelectedQuest() == q &&
            selected1.size() == 1 && active1.size() == 1 &&
            completed1.empty() && body != nullptr && *body == "Stage ten journal" &&
            active1[0].iconFullPath == "Icons\\Quests\\iconSEMisc.dds";

        flow.setStage(q, 20);
        const auto selected2 = flow.collectJournal(q, false);
        const auto active2 = flow.collectJournal(0, false);
        const bool second = notes.size() == 2 &&
            notes[1].updateType == QuestJournalUpdateType::UPDATE &&
            notes[1].logText == "Stage twenty journal" &&
            selected2.size() == 2 &&
            selected2[0].logText == "Stage ten journal" &&
            selected2[1].logText == "Stage twenty journal" &&
            active2.size() == 1 && flow.getSelectedQuest() == q;

        flow.setStage(q, 30);
        const auto active3 = flow.collectJournal(0, false);
        const auto completed3 = flow.collectJournal(0, true);
        const auto selected3 = flow.collectJournal(q, false);
        const bool third = notes.size() == 3 &&
            notes[2].updateType == QuestJournalUpdateType::COMPLETED &&
            flow.getSelectedQuest() == 0 && flow.isQuestCompleted(q) &&
            active3.empty() && completed3.size() == 1 &&
            completed3[0].questFormID == q && completed3[0].completed &&
            selected3.size() == 3;

        const bool ok = first && second && third;
        record("QuestJournal: 0x52AF40/0x52A8A0 journal list + notification + ICON",
               ok,
               "Journal body lazy lookup, filters, selected quest and icon path",
               getTimeMs38() - start);
    }

    // Test 4: blocks without CNAM still date/complete/run scripts but do not
    // notify or enter the journal.
    {
        const float start = getTimeMs38();
        QuestFlowController flow;
        const uint32_t q = 0x00081DD8;
        QuestRecord rec;
        rec.formID = q;
        rec.fullName = "No Journal";
        QuestStageEntry s10;
        s10.stageIndex = 10;
        s10.blocks.push_back(makeBlock(0, 0x01, nullptr, false));
        rec.stages.push_back(s10);
        flow.registerQuest(rec);
        int notes = 0;
        flow.setJournalUpdateCallback([&](const QuestJournalEntry&) { ++notes; });
        flow.setStage(q, 10);
        uint32_t date = 0;
        const bool dated = flow.getStageManager()->getBlockJournalDate(q, 10, 0, date);
        const bool ok = dated && date != 0 && flow.isQuestCompleted(q) &&
                        notes == 0 && flow.collectJournal(q, false).empty() &&
                        flow.collectJournal(0, true).empty();
        record("QuestJournal: block without CNAM", ok,
               "No CNAM = no notification/journal; date and completion still apply",
               getTimeMs38() - start);
    }

    // Test 4b: quest bit3 (0x08) re-opens the entry+1 and block date gates.
    {
        const float start = getTimeMs38();
        QuestFlowController flow;
        const uint32_t q = 0x00081DDC;
        QuestRecord rec;
        rec.formID = q;
        rec.fullName = "ReResolve Quest";
        QuestStageEntry s10;
        s10.stageIndex = 10;
        s10.blocks.push_back(makeBlock(0, 0x00, "Repeat journal", true));
        rec.stages.push_back(s10);
        flow.registerQuest(rec);
        int notes = 0;
        flow.setJournalUpdateCallback([&](const QuestJournalEntry&) { ++notes; });
        flow.setStage(q, 10);
        flow.setStage(q, 10);
        const bool once = notes == 1;
        flow.getStageManager()->setQuestReResolve(q, true);
        flow.setStage(q, 10);
        const bool reopened = notes == 2;
        const bool ok = once && reopened;
        record("QuestJournal: bit3 re-resolve gate", ok,
               "bit3 re-allows entry+1 and block date resolution",
               getTimeMs38() - start);
    }

    // Test 5: block scripts run only after the block CTDA passes.
    {
        const float start = getTimeMs38();
        NpcManager npcManager;
        npcManager.initialize();
        QuestManager questManager;
        questManager.initialize(&npcManager);
        Player player;
        QuestFlowController flow;
        ScriptManager scriptManager;
        scriptManager.init(&questManager, nullptr, &npcManager, nullptr, &flow);
        flow.initialize(&questManager, nullptr, &scriptManager, &player,
                        nullptr, nullptr, &npcManager, nullptr, nullptr);

        const uint32_t q = 0x00081DD9;
        const uint32_t gate = 0x00081DDA;
        QuestRecord gateRec;
        gateRec.formID = gate;
        QuestStageEntry gate10;
        gate10.stageIndex = 10;
        gateRec.stages.push_back(gate10);

        QuestRecord rec;
        rec.formID = q;
        rec.fullName = "Block Script";
        QuestStageEntry s10;
        s10.stageIndex = 10;
        QuestStageBlock blocked = makeBlock(0, 0x00, nullptr, false);
        blocked.script.bytecode = {0x00, 0x00, 0x00, 0x00};
        blocked.conditions.push_back(makeCondition(59, 0x00, 1.0f, gate, 10));
        s10.blocks.push_back(blocked);
        QuestStageEntry s20;
        s20.stageIndex = 20;
        QuestStageBlock open = makeBlock(1, 0x00, nullptr, false);
        open.script.bytecode = {0x00, 0x00, 0x00, 0x00};
        open.conditions.push_back(makeCondition(59, 0x00, 1.0f, gate, 10));
        s20.blocks.push_back(open);
        rec.stages.push_back(s10);
        rec.stages.push_back(s20);

        flow.registerQuest(gateRec);
        flow.registerQuest(rec);
        flow.setStage(q, 10);
        const bool noScriptBeforeGate = scriptManager.getActiveScriptCount() == 0;
        flow.setStage(gate, 10);
        flow.setStage(q, 20);
        const bool scriptAfterGate = scriptManager.getActiveScriptCount() == 1;
        const bool ok = noScriptBeforeGate && scriptAfterGate;
        record("QuestJournal: block script after CTDA", ok,
               "Failed CTDA skips script; passing CTDA starts inline script",
               getTimeMs38() - start);
    }

    // Test 6: SCRI quest script is started from QuestRecord::scriptFormID and
    // runs only while the quest is running (0x529AA0 -> 0x4FBE00).
    {
        const float start = getTimeMs38();
        NpcManager npcManager;
        npcManager.initialize();
        QuestManager questManager;
        questManager.initialize(&npcManager);
        Player player;
        QuestFlowController flow;
        ScriptManager scriptManager;
        scriptManager.init(&questManager, nullptr, &npcManager, nullptr, &flow);
        flow.initialize(&questManager, nullptr, &scriptManager, &player,
                        nullptr, nullptr, &npcManager, nullptr, nullptr);

        const uint32_t q = 0x00081DDB;
        const uint32_t scriptFormID = 0x00081F5B;
        std::vector<uint8_t> body;
        std::vector<uint8_t> payload;
        appendU16(payload, 2);
        payload.push_back('n');
        appendU32(payload, q);
        payload.push_back('n');
        appendU32(payload, 20);
        appendInstruction(body, 0x1039, payload);  // SetStage(q, 20)
        // SCPT compiled scripts begin with Prologue (0x001D, length 0).
        std::vector<uint8_t> code = {0x1D, 0x00, 0x00, 0x00};
        appendBeginBlock(code, 0x0000, body);

        ScriptData script;
        script.formID = scriptFormID;
        script.editorID = "QuestStageDriver";
        script.scriptType = ScriptType::Quest;
        script.bytecode = code;
        scriptManager.loadScripts({script});

        QuestRecord rec;
        rec.formID = q;
        rec.fullName = "SCRI Quest";
        rec.scriptFormID = scriptFormID;
        QuestStageEntry s20;
        s20.stageIndex = 20;
        rec.stages.push_back(s20);
        flow.registerQuest(rec);

        const bool scriptStarted = scriptManager.isScriptRunning(scriptFormID, q);
        scriptManager.update(10.0f);
        const bool notRunningSkips = flow.getCurrentStage(q) == 0;

        const bool activated = flow.activateQuest(q);
        scriptManager.update(4.0f);
        const bool beforeDelay = flow.getCurrentStage(q) == 0;
        scriptManager.update(2.0f);
        const bool ranWhenRunning = flow.getCurrentStage(q) == 20;

        const bool ok = scriptStarted && notRunningSkips && activated &&
                        beforeDelay && ranWhenRunning;
        record("QuestJournal: SCRI quest script running gate", ok,
               "SCRI starts from record.scriptFormID and 0x4FBE00 runs only when running",
               getTimeMs38() - start);
    }
}

bool ScriptVMTests::runAllTests() {
    results.clear();

    TEST_LOGI("========================================");
    TEST_LOGI("Phase 38: Script VM Unit Tests");
    TEST_LOGI("========================================");

    testExecutionContext();
    testScriptVM();
    testOpcodes();
    testScriptFunctions();
    testScriptManager();
    testScriptDebugger();
    testNativeScdaDecoder();
    testNativeScdaVm();
    testNativeScdaDispatch();
    testNativeScdaBridge();
    testQuestJournalRuntime();

    TEST_LOGI("========================================");
    TEST_LOGI("Results: %d passed, %d failed, %zu total",
              getPassCount(), getFailCount(), results.size());
    TEST_LOGI("========================================");

    return getFailCount() == 0;
}

std::string ScriptVMTests::getSummary() const {
    std::ostringstream ss;
    ss << "=== Phase 38 Script VM Test Results ===\n";
    ss << "Total: " << results.size()
       << " | Pass: " << getPassCount()
       << " | Fail: " << getFailCount() << "\n\n";

    for (const auto& r : results) {
        ss << (r.passed ? "[PASS]" : "[FAIL]") << " " << r.testName;
        if (r.durationMs > 0.0f) {
            ss << " (" << r.durationMs << " ms)";
        }
        if (!r.message.empty()) {
            ss << " - " << r.message;
        }
        ss << "\n";
    }

    return ss.str();
}

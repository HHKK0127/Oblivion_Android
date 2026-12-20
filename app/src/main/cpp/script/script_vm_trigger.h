#pragma once

#include "native_scda_vm.h"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

// ============================================================================
// Script VM execution triggers (v1013 §3.3 / v1022 §2.3, §4.1)
// ============================================================================
// Object scripts are event driven:
//   0x4FBF90(obj, form, bit) -> ScriptEventList -> 0x4FB580 ORs the bit into
//   the (form, bitmask) list. Block handlers test their own bit through
//   0x4FB5F0. A full script run does not happen every frame.
//   0x4F9EC0 starts the object VM when the event list is empty.
//
// Quest scripts are periodic and only run for running quests:
//   0x4402F0 iterates quests with quest+0x3c bit0 (running) and calls
//   0x529AA0 -> 0x4FBE00. The period is fQuestScriptDelayTime (0xB09E28,
//   default 5.0 s) unless the script's own fQuestDelayTime variable overrides
//   it (0x4FAA90 variable lookup in 0x4FBE00).
//
// Scope: this module is the isolated minimal trigger path. Engine event
// emission sites (the 77 0x4FBF90 callers) and the SCPT/QUST load wiring are
// outside this unit; callers feed fireEvent() and setQuestRunning().

namespace oblivion {
namespace script {

constexpr float kQuestScriptDelayTimeDefault = 5.0f;  // 0xB09E28

struct ScriptTriggerInstance {
    uint32_t scriptFormID = 0;
    uint32_t selfFormID = 0;
    uint32_t targetFormID = 0;
    const NativeDecodeResult* program = nullptr;
    ScriptEventList eventList;
    bool isQuest = false;
    uint32_t questFormID = 0;
    bool questRunning = false;
    float questDelay = kQuestScriptDelayTimeDefault;
    float questElapsed = 0.0f;
    bool objectInitialRunDone = false;
    uint32_t pendingObjectBits = 0;
};

// fQuestScriptDelayTime unless the script has a variable named fQuestDelayTime
// (current ScriptEventList value when defined, else its script default).
float questScriptDelayForScript(const ScriptData& script,
                                const ScriptEventList& eventList);

// Runs every Begin block of a program through the VM. Event-backed blocks test
// their own bit inside NativeScdaVm::run.
bool runNativeProgramBlocks(NativeScdaVm& vm,
                            const NativeDecodeResult& program,
                            uint32_t selfRef,
                            uint32_t targetRef,
                            int maxInstructions = 100000,
                            std::string* error = nullptr);

class ScriptExecutionTrigger {
public:
    int addObjectScript(const NativeDecodeResult& program,
                        uint32_t scriptFormID,
                        uint32_t selfFormID,
                        uint32_t targetFormID = 0);
    int addQuestScript(const NativeDecodeResult& program,
                       uint32_t scriptFormID,
                       uint32_t questFormID,
                       const ScriptData* scriptData = nullptr);

    // 0x4FBF90 -> 0x4FB580: OR the bit into the matching object instances'
    // ScriptEventList and mark the event run pending. Returns the number of
    // instances that received the event.
    int fireEvent(uint32_t formID, uint32_t eventBit);

    void setQuestRunning(uint32_t questFormID, bool running);

    // Executes due quest scripts and object scripts with pending events.
    // Returns the number of instance runs performed.
    int update(float deltaSeconds,
               NativeScdaVm& vm,
               int maxInstructions = 100000);

    size_t instanceCount() const { return instances_.size(); }
    ScriptTriggerInstance* instance(size_t index);
    const ScriptTriggerInstance* instance(size_t index) const;
    const std::vector<ScriptTriggerInstance>& instances() const { return instances_; }

    int getObjectRunCount() const { return objectRuns_; }
    int getQuestRunCount() const { return questRuns_; }
    const std::string& getLastError() const { return lastError_; }

private:
    std::vector<ScriptTriggerInstance> instances_;
    int objectRuns_ = 0;
    int questRuns_ = 0;
    std::string lastError_;

    bool runInstance(ScriptTriggerInstance& instance,
                     NativeScdaVm& vm,
                     int maxInstructions);
};

} // namespace script
} // namespace oblivion

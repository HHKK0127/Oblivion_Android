#include "script_vm_trigger.h"

#include "script_context.h"

#include <algorithm>

namespace oblivion {
namespace script {

float questScriptDelayForScript(const ScriptData& script,
                                const ScriptEventList& eventList) {
    for (const ScriptVariable& variable : script.variables) {
        if (variable.name != "fQuestDelayTime") {
            continue;
        }
        if (eventList.variables().contains(variable.index)) {
            return static_cast<float>(eventList.variables().getDouble(variable.index));
        }
        return variable.defaultValue.toFloat();
    }
    return kQuestScriptDelayTimeDefault;
}

bool runNativeProgramBlocks(NativeScdaVm& vm,
                            const NativeDecodeResult& program,
                            uint32_t selfRef,
                            uint32_t targetRef,
                            int maxInstructions,
                            std::string* error) {
    const std::vector<uint16_t> blockTypes = collectNativeBlockTypes(program);
    for (uint16_t blockType : blockTypes) {
        const NativeVmResult result =
            vm.run(program, blockType, selfRef, targetRef, maxInstructions);
        if (result == NativeVmResult::Error) {
            if (error != nullptr) {
                *error = vm.getLastError();
            }
            return false;
        }
    }
    return true;
}

int ScriptExecutionTrigger::addObjectScript(const NativeDecodeResult& program,
                                            uint32_t scriptFormID,
                                            uint32_t selfFormID,
                                            uint32_t targetFormID) {
    ScriptTriggerInstance instance;
    instance.scriptFormID = scriptFormID;
    instance.selfFormID = selfFormID;
    instance.targetFormID = targetFormID;
    instance.program = &program;
    instance.eventList.setScriptFormID(scriptFormID);
    instance.isQuest = false;
    instances_.push_back(instance);
    return static_cast<int>(instances_.size() - 1);
}

int ScriptExecutionTrigger::addQuestScript(const NativeDecodeResult& program,
                                           uint32_t scriptFormID,
                                           uint32_t questFormID,
                                           const ScriptData* scriptData) {
    ScriptTriggerInstance instance;
    instance.scriptFormID = scriptFormID;
    instance.selfFormID = questFormID;
    instance.targetFormID = 0;
    instance.program = &program;
    instance.eventList.setScriptFormID(scriptFormID);
    instance.isQuest = true;
    instance.questFormID = questFormID;
    instance.questDelay = kQuestScriptDelayTimeDefault;
    if (scriptData != nullptr) {
        instance.eventList.initializeLocals(*scriptData);
        instance.questDelay = questScriptDelayForScript(*scriptData, instance.eventList);
    }
    instances_.push_back(instance);
    return static_cast<int>(instances_.size() - 1);
}

int ScriptExecutionTrigger::fireEvent(uint32_t formID, uint32_t eventBit) {
    int matched = 0;
    for (ScriptTriggerInstance& instance : instances_) {
        if (instance.isQuest || instance.selfFormID != formID) {
            continue;
        }
        // 0x4FBF90 -> 0x41E920 -> 0x4FB580 OR accumulation.
        instance.eventList.addEvent(formID, eventBit);
        instance.pendingObjectBits |= eventBit;
        ++matched;
    }
    return matched;
}

void ScriptExecutionTrigger::setQuestRunning(uint32_t questFormID, bool running) {
    for (ScriptTriggerInstance& instance : instances_) {
        if (instance.isQuest && instance.questFormID == questFormID) {
            instance.questRunning = running;
        }
    }
}

ScriptTriggerInstance* ScriptExecutionTrigger::instance(size_t index) {
    return index < instances_.size() ? &instances_[index] : nullptr;
}

const ScriptTriggerInstance* ScriptExecutionTrigger::instance(size_t index) const {
    return index < instances_.size() ? &instances_[index] : nullptr;
}

bool ScriptExecutionTrigger::runInstance(ScriptTriggerInstance& instance,
                                         NativeScdaVm& vm,
                                         int maxInstructions) {
    if (instance.program == nullptr) {
        lastError_ = "trigger instance has no program";
        return false;
    }
    // Per-instance ScriptEventList: locals and event bits ride with the run.
    vm.eventList() = instance.eventList;
    const bool ok = runNativeProgramBlocks(vm, *instance.program,
                                           instance.selfFormID,
                                           instance.targetFormID,
                                           maxInstructions,
                                           &lastError_);
    instance.eventList = vm.eventList();
    return ok;
}

int ScriptExecutionTrigger::update(float deltaSeconds,
                                   NativeScdaVm& vm,
                                   int maxInstructions) {
    int runs = 0;
    lastError_.clear();

    for (ScriptTriggerInstance& instance : instances_) {
        if (!instance.isQuest) {
            // Object scripts are event driven.
            if (!instance.objectInitialRunDone && !instance.eventList.hasAnyEvent()) {
                // 0x4F9EC0: the event list is empty, so the object VM starts.
                if (!runInstance(instance, vm, maxInstructions)) {
                    return runs;
                }
                instance.objectInitialRunDone = true;
                ++objectRuns_;
                ++runs;
                continue;
            }
            if (instance.pendingObjectBits != 0) {
                // 0x4FBE00: run the blocks whose event bits are set.
                if (!runInstance(instance, vm, maxInstructions)) {
                    return runs;
                }
                instance.objectInitialRunDone = true;
                instance.pendingObjectBits = 0;
                // The queue is consumed by this minimal trigger path. v1013
                // pins 0x4FB580 OR accumulation and 0x4FB5F0 testing; the
                // clear site is not enumerated, so the trigger owns it.
                instance.eventList.clearEvents();
                ++objectRuns_;
                ++runs;
            }
            continue;
        }

        // Quest scripts run only while the quest is running (0x4402F0 checks
        // quest+0x3c bit0 before 0x529AA0 -> 0x4FBE00).
        if (!instance.questRunning) {
            continue;
        }
        instance.questElapsed += deltaSeconds;
        if (instance.questDelay < 0.0f) {
            instance.questDelay = 0.0f;
        }
        if (instance.questElapsed >= instance.questDelay) {
            instance.questElapsed = std::max(0.0f, instance.questElapsed - instance.questDelay);
            if (!runInstance(instance, vm, maxInstructions)) {
                return runs;
            }
            ++questRuns_;
            ++runs;
        }
    }
    return runs;
}

} // namespace script
} // namespace oblivion

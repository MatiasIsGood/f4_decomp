// src/f4staging/f4blk_140500000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14050d530
namespace f4m_14050d530 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// The IsSmallBump condition, evaluated into result.
bool FUN_1404d6480(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsSmallBump", opcode 0x1112; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints True/False when console echo is on, and returns its status.
bool Cmd_IsSmallBump_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404d6480(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        const char* answer = "True";
        if (result == 0.0f) {
            answer = "False";
        }
        DAT_1458e0ae0->FUN_141262e90("Small Bump is: %s", answer);
    }
    return evaluated;
}
}   // namespace f4m_14050d530

// @f4 0x14050d9e0
namespace f4m_14050d9e0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// The IsRotating condition, evaluated into result.
bool FUN_1404d64e0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsRotating", opcode 0x1051; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints True/False when console echo is on, and returns its status.
bool Cmd_IsRotating_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404d64e0(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        const char* answer = "True";
        if (result == 0.0f) {
            answer = "False";
        }
        DAT_1458e0ae0->FUN_141262e90("The actor is rotating: %s", answer);
    }
    return evaluated;
}
}   // namespace f4m_14050d9e0

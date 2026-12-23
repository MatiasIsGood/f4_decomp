// src/f4staging/f4blk_140500000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140507b10
namespace f4m_140507b10 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (only the level query is used here)
class TESObjectREFR {
public:
    uint16_t FUN_14047f570(bool adjusted);  // the level of the reference
};

float FUN_1400bc350(uint32_t difficulty);           // the encounter value multiplier of a difficulty

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetLeveledEncounterValue)
bool Cmd_GetLeveledEncounterValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t difficulty = 4;
    bool parsed = false;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &difficulty)) {
        parsed = true;
        if (thisObj) {
            result = thisObj->FUN_14047f570(false);
            result = floorf(FUN_1400bc350(difficulty) * result);
            if (result < 1.0f)
                result = 1.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("GetLeveledEncounterValue >> %0.2f", result);
        }
    }
    return parsed;
}
}   // namespace f4m_140507b10

// src/f4staging/f4blk_140520000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140528130
namespace f4m_140528130 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESQuest;


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetDebugQuest" (help "Sets the quest to be the only one startable for its event type."), opcode 0x254; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest, integer and state arguments; this build does nothing further with them.
bool Cmd_SetDebugQuest_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    int32_t value = 0;
    int32_t state = 0;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest, &value, &state);
    return true;
}
}   // namespace f4m_140528130

// @f4 0x1405281a0
namespace f4m_1405281a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESQuest;


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetQuestAliasLogging" (short name "sqal", help "Turns alias logging on/off for a quest."), opcode 0x255; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest and on/off arguments; this build does nothing further with them.
bool Cmd_SetQuestAliasLogging_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    int32_t enable = 0;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest, &enable);
    return true;
}
}   // namespace f4m_1405281a0

// @f4 0x140528200
namespace f4m_140528200 {
// Always true (a trivial override).
bool FUN_140528200()
{
    return true;
}
}   // namespace f4m_140528200

// @f4 0x140528210
namespace f4m_140528210 {
// Always true (a trivial override).
bool FUN_140528210()
{
    return true;
}
}   // namespace f4m_140528210

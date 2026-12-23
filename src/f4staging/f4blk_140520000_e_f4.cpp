// src/f4staging/f4blk_140520000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14052e170
namespace f4m_14052e170 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void* data;
};

struct ScriptProfiler
{
    void FUN_141342f60(const BSFixedString& scriptName);
};

struct ProfilerSource
{
    ScriptProfiler* FUN_141374820();
};

struct ConsoleLog
{
    void FUN_141262e90(const char* message);
};

extern ProfilerSource* DAT_1458d3308;
extern ConsoleLog* DAT_1458e0ae0;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t* opcodeOffsetPtr, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);

// src: STRING "StartPapyrusScriptProfile"
bool Cmd_StartPapyrusScriptProfile_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result, uint32_t& opcodeOffsetPtr)
{
    char scriptName[0x200];
    memset(scriptName, 0, sizeof(scriptName));
    if (!FUN_1404e37d0(paramInfo, scriptData, &opcodeOffsetPtr, thisObj, containingObj, script, locals, scriptName))
        return false;
    ScriptProfiler* profiler = DAT_1458d3308->FUN_141374820();
    if (profiler)
        profiler->FUN_141342f60(BSFixedString(scriptName));
    else
        DAT_1458e0ae0->FUN_141262e90("Papyrus profiling is disabled - profile request ignored");
    return true;
}
}   // namespace f4m_14052e170

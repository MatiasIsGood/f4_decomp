// src/f4staging/f4blk_140520000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405296a0
namespace f4m_1405296a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class Script {
public:
    static bool ForceOutOfMemory(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                 Script* apScript, ScriptLocals* apScriptLocals,
                                 float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1405296a0
bool Script::ForceOutOfMemory(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                              Script* apScript, ScriptLocals* apScriptLocals,
                              float& afReturnValue, unsigned int& auiOffset) {
    return true;
}
}   // namespace f4m_1405296a0

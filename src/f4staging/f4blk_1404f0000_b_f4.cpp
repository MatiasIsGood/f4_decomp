// src/f4staging/f4blk_1404f0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404fb160
namespace f4m_1404fb160 {
// src: PC_PDB_2019 0x1404fb160

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class ConsoleLog;

class BSFixedString
{
public:
    BSFixedString(char const* apString);
    ~BSFixedString();

    bool operator==(BSFixedString const& arOther) const
    {
        return pData == arOther.pData;
    }

private:
    void* pData;                            // 0x00
};

class Script
{
public:
    static bool ParseParameters(SCRIPT_PARAMETER const* apParams, char const* apFormat,
                                unsigned int& arValue, TESObjectREFR* apRefr1,
                                TESObjectREFR* apRefr2, Script* apScript, ScriptLocals* apLocals, ...);
};

class ConsoleLog
{
public:
    void PrintLine(char const* apLine, ...);
};

namespace MiscStatManager
{
    int ModVal(BSFixedString const& arName, int aiValue, bool abFlag);
}

extern BSFixedString DAT_1458df408;
extern BSFixedString DAT_1458df410;
extern ConsoleLog* DAT_1458e0ae0;

bool FUN_1404fb160(SCRIPT_PARAMETER const* apParams, char const* apFormat, TESObjectREFR* apRefr1,
                   TESObjectREFR* apRefr2, Script* apScript, ScriptLocals* apLocals, void* apUnused,
                   unsigned int& arValue)
{
    unsigned int uiValue = 0;
    char acName[0x200];

    if (!Script::ParseParameters(apParams, apFormat, arValue, apRefr1, apRefr2, apScript, apLocals, acName,
                                 &uiValue))
        return false;

    BSFixedString kName(acName);
    if (kName == DAT_1458df408 || kName == DAT_1458df410)
        DAT_1458e0ae0->PrintLine("Nice try.");
    else
        MiscStatManager::ModVal(kName, (int)uiValue, true);

    return true;
}
}   // namespace f4m_1404fb160

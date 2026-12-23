// src/f4staging/f4blk_140530000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>
#include <stdlib.h>
#include <string.h>

// @f4 0x1405335a0
namespace f4m_1405335a0 {
// src: PC_PDB_2019 (BSFixedString: the interned string and its out-of-line members)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    BSFixedString& operator=(const char* apString);
    unsigned int QLength() const;
    const char* QString() const;

    void* pData;
};

extern unsigned int DAT_1458d4178;      // guard of the shared empty string
extern BSFixedString DAT_1458d4170;     // the shared empty string
extern const char DAT_142c4bb83[];      // ""
void FUN_142b57d10();                   // destroys the shared empty string at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(DAT_1458d4178 & 1))
    {
        DAT_1458d4178 |= 1;
        new (&DAT_1458d4170) BSFixedString(DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

class Script;
class ScriptLocals;
class BGSBaseAlias;

// src: PC_PDB_2019 (TESQuest::GetAlias)
class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(const BSFixedString& arName) const;
};

bool CalculateFormFromString(const char* const apString, const Script* const apScript, const ScriptLocals* const apLocals, TESForm*& arpForm);

extern TESQuest* DAT_145adb408;   // the quest console commands use when the text names none

namespace
{
// Finds the alias named by "Quest.Alias" (or just "Alias" on the default quest).
// src: PC_PDB_2019 0x1405335a0
bool CalculateAliasFromString(const char* const apString, const Script* const apScript, const ScriptLocals* const apScriptLocals, BGSBaseAlias*& arpOutAlias)
{
    TESQuest* pquestForm = DAT_145adb408;
    bool bFound = false;
    BSFixedString questName;
    BSFixedString aliasName;
    questName = QEmptyString();
    aliasName = apString;
    const char* pDot = strchr(apString, '.');
    if (pDot)
    {
        const unsigned int uiSize = (unsigned int)strlen(apString) + 1;
        MemoryManager::AutoScrapBuffer kBuffer(uiSize, 8);
        char* pCopy = static_cast<char*>(kBuffer.pPtr);
        strcpy_s(pCopy, uiSize, apString);
        pCopy[pDot - apString] = '\0';
        questName = pCopy;
        aliasName = pDot + 1;
    }
    if (questName.QLength())
    {
        TESForm* pForm = 0;
        if (CalculateFormFromString(questName.QString(), apScript, apScriptLocals, pForm) && pForm && pForm->cFormType == 0x50)   // a quest
            pquestForm = static_cast<TESQuest*>(pForm);
        else
            pquestForm = 0;
    }
    if (pquestForm)
    {
        arpOutAlias = pquestForm->GetAlias(aliasName);
        bFound = arpOutAlias != 0;
    }
    return bFound;
}
}
}   // namespace f4m_1405335a0

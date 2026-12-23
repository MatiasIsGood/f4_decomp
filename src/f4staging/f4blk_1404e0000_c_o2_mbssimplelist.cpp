// src/f4staging/f4blk_1404e0000_c_o2_mbssimplelist.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <new>

// @f4 0x1404ec590
#pragma push_macro("BSSIMPLELIST_SPECIAL_MEMBERS")
namespace f4m_1404ec590 {
#define BSSIMPLELIST_SPECIAL_MEMBERS

extern const char DAT_142c98150[]; // format for the line-read error
extern const char DAT_142c98180[]; // format for the console-only command error
extern const char DAT_142c981b0[]; // format for the command-not-found error
extern const char DAT_142c981d0[]; // format for the missing script name error
extern const char DAT_142c981f8[]; // format for the empty script name error

class TESForm;
class Script;
class ScriptVariable;
struct SCRIPT_REFERENCED_OBJECT;

enum SCRIPT_OUTPUT {}; // src: PC_PDB_2019 0x1404ec590
enum SCRIPT_ERROR {};
enum COMPILER_NAME {};

class DynamicMemoryManagementPol {};

template <class T, int Length, class Policy>
class BSStringT
{
public:
    bool Set(const char* text, uint64_t length);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
    uint8_t unknown00c[4];
};

struct SCRIPT_LINE // src: PC_PDB_2019 (member layout)
{
    SCRIPT_LINE()
    {
        uiLineNumber = 0;
        uiSize = 0;
        uiOffset = 0;
        uiOutputSize = 0;
        eScriptError = (SCRIPT_ERROR)0;
        memset(pLine, 0, sizeof(pLine));
        memset(pOutput, 0, sizeof(pOutput));
    }

    uint32_t uiLineNumber;
    char pLine[512];
    uint32_t uiSize;
    uint32_t uiOffset;
    char pOutput[512];
    uint32_t uiOutputSize;
    SCRIPT_OUTPUT sExpression;
    uint32_t uiRefObjectIndex;
    SCRIPT_ERROR eScriptError;
};

struct SCRIPT_WORD // src: PC_PDB_2019 (member layout)
{
    SCRIPT_WORD()
    {
        uiRefObjectIndex = 0;
        eFunctionCode = (SCRIPT_OUTPUT)0;
        uiVariableID = 0;
        cVariableType = 0;
        pForm = 0;
        memset(pText, 0, sizeof(pText));
    }

    char pText[512];
    uint32_t uiRefObjectIndex;
    char cVariableType;
    SCRIPT_OUTPUT eFunctionCode;
    uint32_t uiVariableID;
    TESForm* pForm;
};

class ScriptCompileData // src: PC_PDB_2019 (member layout)
{
public:
    const char* input;
    uint32_t uiInputOffset;
    COMPILER_NAME eCompilerIndex;
    BSStringT<char, -1, DynamicMemoryManagementPol> cScriptName;
    SCRIPT_ERROR eLastError;
    bool bIsPartialScript;
    uint8_t unknown025[3];
    uint32_t uiLastLineNumber;
    char* pOutput;
    uint32_t uiOutputOffset;
    uint8_t unknown03c[0x14];
    BSSimpleList<ScriptVariable*> listVariables;
    BSSimpleList<SCRIPT_REFERENCED_OBJECT*> listRefObjects;
    Script* pCurrentScript;
    BSSimpleList<SCRIPT_LINE*> listLines;
};

class ScriptCompiler // src: PC_PDB_2019 0x1404ec590
{
public:
    static void ScriptError(ScriptCompileData* apCompileData, const char* format, ...);

protected:
    SCRIPT_OUTPUT GetNextExpression(ScriptCompileData* apCompileData);
    static int GetNextLine(ScriptCompileData* apCompileData, SCRIPT_LINE* line);
    static int GetNextWord(ScriptCompileData* apCompileData, SCRIPT_WORD* word, const char* text, uint32_t& offset, bool first, bool second);
};


namespace
{
    void CleanText(char* cleanedText, const char* text)
    {
        char* dest = cleanedText;
        const char* source = text;
        while (*source != 0 && (uint32_t)(source - text) < 0x1ff)
        {
            *dest++ = (*source == '%') ? '0' : *source;
            ++source;
        }
        *dest = 0;
    }

    void CleanLineText(char* cleanedText, const char* text)
    {
        char* dest = cleanedText;
        const char* source = text;
        while (*source != 0 && (uint32_t)(source - text) < 0x1ff)
        {
            if (*source == '%') *dest = '0'; else *dest = *source;
            ++dest; ++source;
        }
        *dest = 0;
    }

    __forceinline void AppendLine(BSSimpleList<SCRIPT_LINE*>* node, SCRIPT_LINE* line) // without the forced inline the compiled function is 1088 bytes and leaves the list append as a call
    {
        while (node->m_pkNext != 0)
            node = node->m_pkNext;
        if (node->m_item != 0)
        {
            BSSimpleList<SCRIPT_LINE*>* newNode = ::new (MemoryManager::Instance().Allocate(sizeof(BSSimpleList<SCRIPT_LINE*>), 0, false)) BSSimpleList<SCRIPT_LINE*>(line);
            node->m_pkNext = newNode;
        }
        else
        {
            node->m_item = line;
        }
    }
}

SCRIPT_OUTPUT ScriptCompiler::GetNextExpression(ScriptCompileData* apCompileData) // src: PC_PDB_2019 0x1404ec590
{
    if (apCompileData->uiInputOffset >= strlen(apCompileData->input))
        return (SCRIPT_OUTPUT)0xffff;

    SCRIPT_LINE* line = ::new (MemoryManager::Instance().Allocate(sizeof(SCRIPT_LINE), 0, false)) SCRIPT_LINE;
    line->uiLineNumber = apCompileData->uiLastLineNumber + 1;

    int lineResult = GetNextLine(apCompileData, line);
    if (lineResult == 0)
    {
        apCompileData->eLastError = line->eScriptError;
        MemoryManager::Instance().Deallocate(line, false);
        return (SCRIPT_OUTPUT)0xffff;
    }
    apCompileData->uiInputOffset += lineResult;

    SCRIPT_WORD currentWord;
    char* pLine = line->pLine; // the line text pointer, read again below
    int wordResult = GetNextWord(apCompileData, &currentWord, pLine, line->uiOffset, true, true);
    if (wordResult == 0)
    {
        char cleanedLine[512];
        CleanLineText(cleanedLine, line->pLine);
        ScriptError(apCompileData, DAT_142c98150, cleanedLine);
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    line->uiRefObjectIndex = currentWord.uiRefObjectIndex;
    bool bIsFunctionCode = currentWord.cVariableType == 0x58; // tested again for the not-found branch below
    if (bIsFunctionCode && (uint32_t)currentWord.eFunctionCode - 0x100 <= 0x208 && apCompileData->eCompilerIndex != 1)
    {
        char cleanedLine[512];
        CleanText(cleanedLine, currentWord.pText);
        ScriptError(apCompileData, DAT_142c98180, cleanedLine);
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }
    if (!bIsFunctionCode)
    {
        ++apCompileData->uiLastLineNumber;
        char cleanedLine[512];
        CleanText(cleanedLine, currentWord.pText);
        ScriptError(apCompileData, DAT_142c981b0, cleanedLine);
        apCompileData->eLastError = (SCRIPT_ERROR)0xd;
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    line->sExpression = currentWord.eFunctionCode;
    line->uiSize -= line->uiOffset;
    memmove_s(pLine, 0x200, line->pLine + line->uiOffset, line->uiSize + 1);
    apCompileData->uiLastLineNumber = line->uiLineNumber;

    if (line->sExpression == 0x1d)
    {
        uint32_t uiOffset = 0;
        SCRIPT_WORD scriptWord;
        int secondResult = GetNextWord(apCompileData, &scriptWord, pLine, uiOffset, false, false);
        if (secondResult != 0)
        {
            apCompileData->cScriptName.Set(scriptWord.pText, 0);
        }
        else
        {
            ScriptError(apCompileData, DAT_142c981d0);
            apCompileData->eLastError = (SCRIPT_ERROR)1;
            delete line;
            return (SCRIPT_OUTPUT)0xffff;
        }
    }

    if ((line->sExpression == 0x16 || line->sExpression == 0x18) && pLine[0] == 0)
    {
        ScriptError(apCompileData, DAT_142c981f8);
        apCompileData->eLastError = (SCRIPT_ERROR)6;
        delete line;
        return (SCRIPT_OUTPUT)0xffff;
    }

    AppendLine(&apCompileData->listLines, line);
    return line->sExpression;
}
}   // namespace f4m_1404ec590
#pragma pop_macro("BSSIMPLELIST_SPECIAL_MEMBERS")

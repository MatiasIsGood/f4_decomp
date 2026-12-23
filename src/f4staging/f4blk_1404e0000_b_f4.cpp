// src/f4staging/f4blk_1404e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "SCRIPT_PARAMETER.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <ctype.h>
#include <new>

// @f4 0x1404eb9d0
namespace f4m_1404eb9d0 {
class Script;
class ScriptCompileData;
struct SCRIPT_LINE;
typedef bool (*SCRIPT_COMPILE_FUNCTION)(unsigned short ausParamCount, const SCRIPT_PARAMETER *apParameters, SCRIPT_LINE *apScriptLine, ScriptCompileData *apCompileData);
struct SCRIPT_FUNCTION {
  const char *pFunctionName;                // 0x00
  const char *pShortName;                   // 0x08
  unsigned short usOutput;                  // 0x10
  const char *pHelpString;                  // 0x18
  bool bReferenceFunction;                  // 0x20
  unsigned short usParamCount;              // 0x22
  SCRIPT_PARAMETER *pParameters;            // 0x28
  void *pExecuteFunction;                   // 0x30
  SCRIPT_COMPILE_FUNCTION pCompileFunction; // 0x38
  void *pConditionFunction;                 // 0x40
  bool bEditorFilter;                       // 0x48
};
struct SCRIPT_LINE {
  unsigned int uiLineNumber;       // 0x000
  char pLine[512];                 // 0x004
  unsigned int uiSize;             // 0x204
  unsigned int uiOffset;           // 0x208
  char pOutput[512];               // 0x20c
  unsigned int uiOutputSize;       // 0x40c
  int iExpression;                 // 0x410
  unsigned int uiRefObjectIndex;   // 0x414
  int iScriptError;                // 0x418
  SCRIPT_LINE() {
    uiLineNumber = 0;
    uiSize = 0;
    uiOffset = 0;
    uiOutputSize = 0;
    iScriptError = 0;
    memset(pLine, 0, sizeof(pLine));
    memset(pOutput, 0, sizeof(pOutput));
  }
};
struct SCRIPT_WORD {
  char pWord[512];           // 0x000
  unsigned int uiReference;  // 0x200
  char cVariableType;        // 0x204
  int iFunction;             // 0x208
  unsigned int uiVariable;   // 0x20c
  TESForm *pForm;            // 0x210
  SCRIPT_WORD() {
    uiReference = 0;
    uiVariable = 0;
    iFunction = 0;
    cVariableType = 0;
    pForm = 0;
    memset(pWord, 0, sizeof(pWord));
  }
};
class DynamicMemoryManagementPol;
template <class CharT, int MaxLength, class Policy> class BSStringT {
public:
  CharT *pString;
  unsigned short usLen, usMaxLen;
  const CharT *c_str() const { return pString ? pString : ""; }
  bool Set(const CharT *apString, unsigned __int64 auiMaxLen);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
struct ScriptVariable {
  unsigned int uiID;   // 0x00
  float fValue;        // 0x04
  bool bIsInteger;     // 0x08
  BSString Name;   // 0x10
  ScriptVariable();
};
struct SCRIPT_REFERENCED_OBJECT {
  BSString Name;          // 0x00
  TESForm *pForm;             // 0x10
  unsigned int uiVariableID;  // 0x18
};
struct VariableNode : public BSSimpleList<ScriptVariable *> {
  VariableNode(ScriptVariable *apItem) {
    m_item = apItem;
    m_pkNext = 0;
  }
  // The list node uses the memory manager directly at the allocation site.
  static __forceinline void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
};
class ScriptCompileData {
public:
  const char *pInput;                                       // 0x00
  unsigned int uiInputOffset;                               // 0x08
  unsigned char pad_000c[0x24];
  char *pOutput;                                            // 0x30
  unsigned int uiOutputOffset;                              // 0x38
  unsigned char pad_003c[0xc];
  unsigned int uiVariableCount;                             // 0x48
  bool bIsQuestScript;                                      // 0x4c
  BSSimpleList<ScriptVariable *> listVariables;             // 0x50
  BSSimpleList<SCRIPT_REFERENCED_OBJECT *> listRefObjects;  // 0x60
  bool GetReferencedObject(SCRIPT_WORD *apCurrentWord, bool abAddRefVariable, bool abAllowUnknownRef);
  SCRIPT_REFERENCED_OBJECT *GetReferencedObject(unsigned int aiIndex);
};
class Script {
public:
  char FindVariable(const char *varName, unsigned int *auiID) const;
};
class CExpression {
public:
  int iError;
  unsigned char pad_0004[0x604];
  CExpression();
  void FUN_1404c4a20();
  // All exits call the same cleanup routine with the expression as its sole argument.
  ~CExpression() { FUN_1404c4a20(); }
  char *InfixToPostfix(char *apInfix, unsigned int &auiSize);
};
static inline char *CleanLine(const char *apSource, char *apDest) {
  char *dst = apDest;
  const char *src = apSource;
  while (*src && static_cast<unsigned>(src - apSource) < 511) {
    *dst++ = *src == '%' ? '0' : *src;
    ++src;
  }
  *dst = 0;
  return apDest;
}
extern SCRIPT_FUNCTION DAT_1436f5d90[36];
extern SCRIPT_FUNCTION DAT_143706dc0[0x209];
extern SCRIPT_FUNCTION DAT_1436f6dd0[0x332];
extern const char *DAT_1436f0648[];
// Output offset of the open block, or zero outside a block.
static unsigned int DAT_1459da060;
static inline SCRIPT_FUNCTION *GetFunction(int aiCode) {
  if (aiCode >= 0x100 && aiCode <= 0x308)
    return &DAT_143706dc0[aiCode - 0x100];
  if (aiCode >= 0x1000 && aiCode <= 0x1331)
    return &DAT_1436f6dd0[aiCode - 0x1000];
  return 0;
}

class ScriptCompiler {
public:
  static void ScriptError(ScriptCompileData *apCompileData, const char *apFormat, ...);
  static bool IsValidVariableName(const char *apVarName);
protected:
  static void SkipWhiteSpace(const char *apExpLine, unsigned int &auiLineOffset);
  static bool CheckParentheses(const char *apExpLine, unsigned int auiLineOffset);
  static int GetNextWord(ScriptCompileData *apCompileData, SCRIPT_WORD *apNextWord, const char *apExpLine, unsigned int &auiLineOffset, bool abAllowVariable, bool abAllowUnknownRef);
  int CountBlockLines(ScriptCompileData *apCompileData, SCRIPT_LINE *apStartingLine);
  int CountIfLines(ScriptCompileData *apCompileData, SCRIPT_LINE *apStartingLine);
  unsigned int ReplaceVariablesAndFunctions(ScriptCompileData *apCompileData, const SCRIPT_LINE *apScriptLine, char *apPostfix, char *apExpLine);
  bool CompileLine(Script *apScript, ScriptCompileData *apCompileData, SCRIPT_LINE *apScriptLine);
};

// src: PC_PDB_2019 0x1404eb9d0
bool ScriptCompiler::CompileLine(Script *apScript, ScriptCompileData *apCompileData, SCRIPT_LINE *apScriptLine) {
  SCRIPT_WORD scriptWord;
  CExpression ce;
  char expLine[512];
  char cleanedLine[512];
  unsigned int uiSize;
  apScriptLine->uiOutputSize = 0;
  apScriptLine->uiOffset = 0;
  switch (apScriptLine->iExpression) {
  case 0x10:
    if (GetNextWord(apCompileData, &scriptWord, apScriptLine->pLine, apScriptLine->uiOffset, false, false)) {
      int i;
      bool bFound = false;
      for (i = 0; i < 36; ++i) {
        if (!_stricmp(DAT_1436f5d90[i].pFunctionName, scriptWord.pWord) || !_stricmp(DAT_1436f5d90[i].pShortName, scriptWord.pWord)) {
          bFound = true;
          break;
        }
      }
      if (!bFound) {
        ScriptError(apCompileData, "Syntax Error.  Invalid block type in 'begin' command.");
        return false;
      }
      *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = DAT_1436f5d90[i].usOutput;
      apScriptLine->uiOutputSize += 2;
      if (CountBlockLines(apCompileData, apScriptLine) == -1) {
        ScriptError(apCompileData, "Mismatched begin/end block.");
        return false;
      }
      *reinterpret_cast<unsigned int *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = 0x55555555;
      DAT_1459da060 = apScriptLine->uiOutputSize + apCompileData->uiOutputOffset;
      apScriptLine->uiOutputSize += 4;
      SCRIPT_FUNCTION *pBlock = &DAT_1436f5d90[i];
      if (pBlock) {
        if (pBlock->bReferenceFunction && apCompileData->bIsQuestScript) {
          ScriptError(apCompileData, "Invalid block type for quest script.");
          return false;
        }
        SCRIPT_PARAMETER *pParameters = pBlock->pParameters;
        if (pParameters) {
          SCRIPT_COMPILE_FUNCTION pCompileFunction = pBlock->pCompileFunction;
          unsigned short usParamCount = pBlock->usParamCount;
          SCRIPT_LINE tempLine;
          strcpy_s(tempLine.pLine, 512, apScriptLine->pLine + apScriptLine->uiOffset);
          tempLine.uiLineNumber = apScriptLine->uiLineNumber;
          tempLine.uiOutputSize = 0;
          if (!pCompileFunction(usParamCount, pParameters, &tempLine, apCompileData))
            return false;
          memcpy(&apScriptLine->pOutput[apScriptLine->uiOutputSize], tempLine.pOutput, tempLine.uiOutputSize);
          apScriptLine->uiOutputSize += tempLine.uiOutputSize;
        }
      }
      if (DAT_1459da060)
        *reinterpret_cast<unsigned int *>(&apScriptLine->pOutput[DAT_1459da060 - apCompileData->uiOutputOffset]) = apScriptLine->uiOutputSize + apCompileData->uiOutputOffset;
    } else {
      ScriptError(apCompileData, "Syntax Error.  Missing block type in 'begin' command.");
      return false;
    }
    break;
  case 0x11:
    if (DAT_1459da060) {
      unsigned int uiBlockStart;
      memcpy(&uiBlockStart, &apCompileData->pOutput[DAT_1459da060 + 4], sizeof(uiBlockStart));
      unsigned int uiBlockLength = apCompileData->uiOutputOffset - uiBlockStart;
      memcpy(&apCompileData->pOutput[DAT_1459da060 + 4], &uiBlockLength, sizeof(uiBlockLength));
      DAT_1459da060 = 0;
    } else {
      ScriptError(apCompileData, "Syntax Error.  Failed to store the 'begin' 'end' jump block.");
      return false;
    }
    break;
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x1f:
    if (GetNextWord(apCompileData, &scriptWord, apScriptLine->pLine, apScriptLine->uiOffset, false, false)) {
      const char *pName = scriptWord.pWord;
      if (!IsValidVariableName(pName)) {
        ScriptError(apCompileData, "Invalid variable name '%s'.\r\nCompiled script not saved!", CleanLine(pName, expLine));
        return false;
      }
      ScriptVariable *pVariable = new ScriptVariable;
      pVariable->bIsInteger = apScriptLine->iExpression != 0x14 && apScriptLine->iExpression != 0x1f;
      pVariable->Name.Set(scriptWord.pWord, 0);
      if (!apScript->FindVariable(pVariable->Name.c_str(), &pVariable->uiID)) {
        apCompileData->uiVariableCount++;
        pVariable->uiID = apCompileData->uiVariableCount;
      }
      BSSimpleList<ScriptVariable *> *pNode = &apCompileData->listVariables;
      while (pNode->m_pkNext)
        pNode = pNode->m_pkNext;
      if (pNode->m_item)
        pNode->m_pkNext = new VariableNode(pVariable);
      else
        pNode->m_item = pVariable;
      if (apScriptLine->iExpression == 0x1f) {
        scriptWord.uiVariable = pVariable->uiID;
        apCompileData->GetReferencedObject(&scriptWord, true, false);
      }
    } else {
      ScriptError(apCompileData, "Missing variable name in variable declaration.");
      return false;
    }
    break;
  case 0x15:
    if (!GetNextWord(apCompileData, &scriptWord, apScriptLine->pLine, apScriptLine->uiOffset, true, true)) {
      ScriptError(apCompileData, "Missing variable name in set command.");
      return false;
    }
    if (scriptWord.cVariableType != 0 && scriptWord.cVariableType != 'X') {
      SCRIPT_WORD scriptWord2;
      GetNextWord(apCompileData, &scriptWord2, apScriptLine->pLine, apScriptLine->uiOffset, false, false);
      if (tolower(scriptWord2.pWord[0]) == 't' && tolower(scriptWord2.pWord[1]) == 'o') {
        if (scriptWord.uiReference > 0) {
          if (scriptWord.cVariableType == 'G')
            apScriptLine->pOutput[apScriptLine->uiOutputSize++] = 'G';
          else
            apScriptLine->pOutput[apScriptLine->uiOutputSize++] = 'r';
          *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(scriptWord.uiReference);
          apScriptLine->uiOutputSize += 2;
        }
        if (scriptWord.uiVariable > 0) {
          apScriptLine->pOutput[apScriptLine->uiOutputSize] = scriptWord.cVariableType;
          apScriptLine->uiOutputSize++;
          *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(scriptWord.uiVariable);
          apScriptLine->uiOutputSize += 2;
        }
        if (!CheckParentheses(apScriptLine->pLine, apScriptLine->uiOffset)) {
          ScriptError(apCompileData, "Syntax Error.  Mismatched parentheses in set command.");
          return false;
        }
        SkipWhiteSpace(apScriptLine->pLine, apScriptLine->uiOffset);
        memset(expLine, 0, sizeof(expLine));
        uiSize = 0;
        uiSize = ReplaceVariablesAndFunctions(apCompileData, apScriptLine, apScriptLine->pLine + apScriptLine->uiOffset, expLine);
        if (!uiSize) {
          ScriptError(apCompileData, "Syntax Error.  Missing expression in set command.");
          return false;
        }
        char *pPostfix = ce.InfixToPostfix(expLine, uiSize);
        if (ce.iError != 0) {
          ScriptError(apCompileData, "InfixToPostfix Error.");
          return false;
        }
        *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(uiSize);
        apScriptLine->uiOutputSize += 2;
        memcpy(&apScriptLine->pOutput[apScriptLine->uiOutputSize], pPostfix, uiSize);
        apScriptLine->uiOutputSize += uiSize;
      } else {
        ScriptError(apCompileData, "Syntax Error.  Missing \"to\" in set command.");
        return false;
      }
    } else {
      char *dst = cleanedLine;
      if (*scriptWord.pWord) {
        const char *src = scriptWord.pWord;
        do {
          if (static_cast<unsigned>(src - scriptWord.pWord) >= 511)
            break;
          *dst++ = *src == '%' ? '0' : *src;
          ++src;
        } while (*src);
      }
      *dst = 0;
      ScriptError(apCompileData, "Unknown variable '%s'.", cleanedLine);
      return false;
    }
    break;
  case 0x16:
  case 0x18: {
    unsigned int uiOffset = 0;
    if (!CheckParentheses(apScriptLine->pLine, 0)) {
      ScriptError(apCompileData, "Mismatched parentheses.");
      return false;
    }
    while (apScriptLine->pLine[uiOffset] == ' ' || apScriptLine->pLine[uiOffset] == '\t' || apScriptLine->pLine[uiOffset] == ',')
      ++uiOffset;
    memset(expLine, 0, sizeof(expLine));
    uiSize = 0;
    uiSize = ReplaceVariablesAndFunctions(apCompileData, apScriptLine, apScriptLine->pLine + uiOffset, expLine);
    if (!uiSize)
      return false;
    char *pPostfix = ce.InfixToPostfix(expLine, uiSize);
    if (ce.iError != 0) {
      ScriptError(apCompileData, DAT_1436f0648[ce.iError]);
      return false;
    }
    int iLines = CountIfLines(apCompileData, apScriptLine);
    if (iLines == -1) {
      ScriptError(apCompileData, "Mismatched if/then/else block.");
      return false;
    }
    *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(iLines);
    apScriptLine->uiOutputSize += 2;
    *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(uiSize);
    apScriptLine->uiOutputSize += 2;
    memcpy(&apScriptLine->pOutput[apScriptLine->uiOutputSize], pPostfix, uiSize);
    apScriptLine->uiOutputSize += uiSize;
    break;
  }
  case 0x17: {
    int iLines = CountIfLines(apCompileData, apScriptLine);
    if (iLines == -1) {
      ScriptError(apCompileData, "Mismatched if/then/else block.");
      return false;
    }
    *reinterpret_cast<unsigned short *>(&apScriptLine->pOutput[apScriptLine->uiOutputSize]) = static_cast<unsigned short>(iLines);
    apScriptLine->uiOutputSize += 2;
    break;
  }
  case 0x19:
  case 0x1c:
  case 0x1d:
  case 0x1e:
    break;
  default: {
    SCRIPT_FUNCTION *pFunction = GetFunction(apScriptLine->iExpression);
    if (!pFunction) {
      ScriptError(apCompileData, "Unknown function code %d.", apScriptLine->iExpression);
      return false;
    }
    if (pFunction->bReferenceFunction && apCompileData->bIsQuestScript && apScriptLine->uiRefObjectIndex == 0) {
      ScriptError(apCompileData, "Reference function requires explicit reference in quest script.");
      return false;
    }
    if (pFunction->bReferenceFunction && apScriptLine->uiRefObjectIndex != 0) {
      SCRIPT_REFERENCED_OBJECT *pRefObject = apCompileData->GetReferencedObject(apScriptLine->uiRefObjectIndex);
      if (!dynamic_cast<TESObjectREFR *>(pRefObject->pForm) && pRefObject->uiVariableID == 0) {
        ScriptError(apCompileData, "Syntax error.  Invalid reference '%s' (only object references and reference variables are allowed in this context).", pRefObject->Name.c_str());
        return false;
      }
    }
    if (pFunction->pParameters) {
      SCRIPT_COMPILE_FUNCTION pCompileFunction = pFunction->pCompileFunction;
      if (!pCompileFunction(pFunction->usParamCount, pFunction->pParameters, apScriptLine, apCompileData))
        return false;
    }
    break;
  }
  }
  if (apScriptLine->iExpression != 0x12 && apScriptLine->iExpression != 0x13 && apScriptLine->iExpression != 0x14 && apScriptLine->iExpression != 0x1f) {
    if (apScriptLine->uiOutputSize + 10 + apCompileData->uiOutputOffset >= 0x4000) {
      ScriptError(apCompileData, "MAX_SCRIPT_SIZE exceeded.\r\nCompiled script not saved!");
      return false;
    }
    if (apScriptLine->uiRefObjectIndex > 0) {
      *reinterpret_cast<unsigned short *>(apCompileData->pOutput + apCompileData->uiOutputOffset) = 0x1c;
      apCompileData->uiOutputOffset += 2;
      *reinterpret_cast<unsigned short *>(apCompileData->pOutput + apCompileData->uiOutputOffset) = static_cast<unsigned short>(apScriptLine->uiRefObjectIndex);
      apCompileData->uiOutputOffset += 2;
    }
    *reinterpret_cast<unsigned short *>(apCompileData->pOutput + apCompileData->uiOutputOffset) = static_cast<unsigned short>(apScriptLine->iExpression);
    apCompileData->uiOutputOffset += 2;
    *reinterpret_cast<unsigned short *>(apCompileData->pOutput + apCompileData->uiOutputOffset) = static_cast<unsigned short>(apScriptLine->uiOutputSize);
    apCompileData->uiOutputOffset += 2;
    memcpy(apCompileData->pOutput + apCompileData->uiOutputOffset, apScriptLine->pOutput, apScriptLine->uiOutputSize);
    apCompileData->uiOutputOffset += apScriptLine->uiOutputSize;
  }
  return true;
}
}   // namespace f4m_1404eb9d0

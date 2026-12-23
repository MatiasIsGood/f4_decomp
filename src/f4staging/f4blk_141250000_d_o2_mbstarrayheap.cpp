// src/f4staging/f4blk_141250000_d_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include <string.h>

// @f4 0x14125d950
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14125d950 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14125d950 (function name, parameters)
// src: PDB 1.10.155 (ConsoleMacro and BSStringT layouts)

namespace
{

struct ConsoleMacroString
{
    const char* QString() const { return pString ? pString : ""; }

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class ConsoleMacro
{
public:
    const char* QMacro() const { return Macro.QString(); }
    bool QCommand() const { return bCommand; }

    ConsoleMacroString Macro;
    ConsoleMacroString Text;
    int32_t iArgumentCount;
    int32_t iLineCount;
    bool bCommand;
    bool bDefault;
};

template <class T, class TFunctor, class TAllocator, class TFind>
uint32_t Find(const BSTArray<T, TAllocator>& aArray, const TFind& aFind, uint32_t auiStartIndex, const TFunctor& aFunctor)
{
    uint32_t uiResult = static_cast<uint32_t>(-1);
    const uint32_t uiCount = aArray.size;
    for (uint32_t uiIndex = auiStartIndex; uiIndex < uiCount && uiResult == static_cast<uint32_t>(-1); ++uiIndex)
    {
        if (aFunctor(static_cast<const T*>(aArray.QBuffer())[uiIndex], aFind))
        {
            uiResult = uiIndex;
        }
    }
    return uiResult;
}

}

extern BSTArray<ConsoleMacro, BSTArrayHeapAllocator> DAT_145adb450;

namespace
{

// src: PC_PDB_2019 0x14125d950
unsigned int FindMacro(const char* apMacro, bool abFindCommands)
{
    return Find(DAT_145adb450, apMacro, 0, [&abFindCommands](const ConsoleMacro& arMacro, const char* apName) -> bool {
        return (abFindCommands || !arMacro.QCommand())
            ? (_stricmp(arMacro.QCommand() ? arMacro.QMacro() + 1 : arMacro.QMacro(), apName) == 0)
            : false;
    });
}

}
}   // namespace f4m_14125d950
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

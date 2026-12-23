#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <new>

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};

void FUN_141b41ca0(BSFixedString* apThis);                 // BSFixedString::BSFixedString
const char* FUN_141b41fe0(const BSFixedString* apThis);    // BSFixedString::QString

namespace BSCRC32 {
enum ForceCaseMode { FCM_NONE = 0, FCM_UPPER = 1, FCM_LOWER = 2 };
uint32_t GenerateCRC(uint32_t& arCRC, const char* __restrict apString, ForceCaseMode aeMode, uint32_t auiSeed);
}

namespace BSScript {
class TypeInfo
{
public:
    uint64_t uiRawType;
};

namespace Internal {

struct NameTypeEntry
{
    BSFixedString kName;   // 00
    TypeInfo kType;        // 08
};

extern NameTypeEntry DAT_14671e6e8;   // the static empty entry of VDescTable's bounds-checked lookup
extern uint32_t DAT_14671e6f8;        // its init guard
void FUN_142c074e0();                 // its atexit destructor

class VDescTable
{
public:
    const NameTypeEntry& GetEntry(uint32_t auiIndex) const
    {
        if (auiIndex < usTotalEntries)
            return pEntries[auiIndex];
        uint32_t uiGuard = DAT_14671e6f8;
        if (!(uiGuard & 1))
        {
            DAT_14671e6f8 = uiGuard | 1;
            FUN_141b41ca0(&DAT_14671e6e8.kName);
            DAT_14671e6e8.kType.uiRawType = 0;
            *(uint32_t*)&DAT_14671e6e8.kType = 0;
            atexit(FUN_142c074e0);
        }
        return DAT_14671e6e8;
    }

    NameTypeEntry* pEntries;       // 00
    uint16_t usParamCount;         // 08
    uint16_t usTotalEntries;       // 0a
};

class StackIndexMap
{
public:
    struct Slot
    {
        Slot() : uiValue(0x1ffff) {}
        uint32_t uiValue;
    };

    StackIndexMap(const VDescTable& arDesc);

    Slot* pkSlots;     // 00
    uint32_t uiSize;   // 08
};

inline uint32_t NextPowerOfTwo(uint32_t auiValue)
{
    uint32_t uiResult = 1;
    uint32_t uiBits = 31;
    while (uiResult < auiValue && uiBits--)
        uiResult += uiResult;
    return uiResult;
}

// src: PC_PDB_2019 0x1427941c0
StackIndexMap::StackIndexMap(const VDescTable& arDesc) : pkSlots(0)
{
    uiSize = arDesc.usTotalEntries ? NextPowerOfTwo(arDesc.usTotalEntries) : 0;
    if (uiSize)
    {
        uint32_t uiMask = uiSize - 1;
        pkSlots = (Slot*)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiSize * sizeof(Slot), 8);
        for (uint32_t i = 0; i < uiSize; ++i)
            new (&pkSlots[i]) Slot();
        for (uint32_t i = 0; i < arDesc.usTotalEntries; ++i)
        {
            uint32_t uiHash;
            BSCRC32::GenerateCRC(uiHash, FUN_141b41fe0(&arDesc.GetEntry(i).kName), BSCRC32::FCM_LOWER, 0);
            uiHash &= uiMask;
            uint32_t uiIndex = uiHash;
            Slot* pSlot = &pkSlots[uiIndex];
            while (pSlot->uiValue != 0x1ffff)
            {
                uiIndex = (uiIndex + 1) & uiMask;
                pSlot = &pkSlots[uiIndex];
            }
            pSlot->uiValue = i;
        }
    }
}

}
}

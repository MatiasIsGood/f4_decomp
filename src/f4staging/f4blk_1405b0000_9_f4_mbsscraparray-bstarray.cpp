// src/f4staging/f4blk_1405b0000_9_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x1405b9e50
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1405b9e50 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiCount)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T));
    }

    ~BSTArray()
    {
        if (data) {
            Allocator::Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& aItem)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(data) + index;
            if (pSlot)
                *pSlot = aItem;
        }
        return index;
    }

    int GetItemIndex(const T& aItem, uint32_t auiStart = 0) const
    {
        int index = -1;
        for (uint32_t i = auiStart; i < size && index == -1; ++i) {
            if (static_cast<const T*>(data)[i] == aItem)
                index = i;
        }
        return index;
    }
};

class BGSHeadPart {
public:
    enum HeadPartType { kMisc = 0 };

    uint8_t unk00[0x74];
    HeadPartType eType;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> ExtraParts;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiCount) : BSTArray<T, BSScrapArrayAllocator>(auiCount) {}
};

namespace TESNPCHelper {
struct MergeHeadPartsFunctor {
    BSContainer::ForEachResult operator()(BGSHeadPart* apPart) const;
    BSScrapArray<BGSHeadPart*>* parts;
    uint32_t* count;
};
}

class TESNPC {
public:
    void RemoveHeadType(BGSHeadPart::HeadPartType aeType);
    BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType aeType);
    void ClearHeadParts();
    void CopyHeadPartsFrom(BGSHeadPart* const* apParts, uint32_t auiCount, BGSHeadPart**& arpOut, uint32_t& arCount);
    void CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart*>& arParts);

    uint8_t unk00[0x2d0];
    BGSHeadPart** pHeadPartsA;
    uint8_t unk2d8[0x10];
    uint8_t uiNumHeadParts;
};

// @f4-second-body 0x1405b5730
inline BGSHeadPart* TESNPC::GetHeadPart(BGSHeadPart::HeadPartType aeType)
{
    BGSHeadPart* pPart = 0;
    uint32_t count = uiNumHeadParts;
    for (uint32_t i = 0; !pPart && i < count; ++i) {
        BGSHeadPart* pCurrent = pHeadPartsA[i];
        if (pCurrent && aeType == pCurrent->eType)
            pPart = pCurrent;
    }
    return pPart;
}

// @f4-second-body 0x1405b97c0
inline void TESNPC::ClearHeadParts()
{
    uint32_t count = uiNumHeadParts;
    BGSHeadPart** pParts = pHeadPartsA;
    if (pParts) {
        MemoryManager::Instance().Deallocate(pParts, false);
        pHeadPartsA = 0;
        count = 0;
    }
    uiNumHeadParts = static_cast<uint8_t>(count);
}

// @f4-second-body 0x1405b9ae0
inline void TESNPC::CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart*>& arParts)
{
    if (arParts.size) {
        uint32_t count = uiNumHeadParts;
        CopyHeadPartsFrom(static_cast<BGSHeadPart* const*>(arParts.data), arParts.size, pHeadPartsA, count);
        uiNumHeadParts = static_cast<uint8_t>(count);
    }
}

// src: PC_PDB_2019 0x1405b9e50
void TESNPC::RemoveHeadType(BGSHeadPart::HeadPartType aeType)
{
    BGSHeadPart* pRemovedPart = GetHeadPart(aeType);

    BSScrapArray<BGSHeadPart*> temparray(uiNumHeadParts);
    for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
        if (pRemovedPart && (pRemovedPart == pHeadPartsA[i] || pRemovedPart->ExtraParts.GetItemIndex(pHeadPartsA[i]) != -1))
            continue;
        temparray.Add(pHeadPartsA[i]);
    }

    uint32_t uiusedFlags = 0;
    BSScrapArray<BGSHeadPart*> flattenedHeadPartsA;
    {
        TESNPCHelper::MergeHeadPartsFunctor doMergeHeadParts = { &flattenedHeadPartsA, &uiusedFlags };
        BGSHeadPart** pBuffer = static_cast<BGSHeadPart**>(temparray.data);
        uint32_t uiCount = temparray.size;
        BGSHeadPart** it = uiCount == 0 ? 0 : pBuffer;
        BGSHeadPart** itEnd = 0;
        if (uiCount)
            itEnd = pBuffer + uiCount;
        for (; it != itEnd; ++it) {
            if (doMergeHeadParts(*it) != BSContainer::kContinue)
                break;
        }
    }

    ClearHeadParts();
    CopyHeadPartsFrom(flattenedHeadPartsA);
}
}   // namespace f4m_1405b9e50
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// src/f4staging/f4blk_140030000_3_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"

// @f4 0x1400333c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1400333c0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSKeyword;

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<8> >
{
};

struct SubgraphIdentifier
{
    uint64_t uiIdentifier;
};

struct SubGraphData
{
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA;
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    int eRole;
    BSFixedString GraphName;
    uint32_t uiRank;
    uint32_t uiOrder;
    uint16_t OwnedRaceIndex;
    bool bFirst;
};

namespace BSTArrayInternal
{
    void SwapElements(void* apFirst, void* apSecond, void* apBuffer, unsigned int auiSize);
}

// The sort order BGSAnimationSubGraphDataSingleton.cpp hands to the array sort (the map names this lambda's type
// lambda_7168b5c1b6bf54d35bfd6a7f6a447466): more actor keywords first, then more target keywords, then rank, then order.
struct lambda_7168b5c1b6bf54d35bfd6a7f6a447466
{
    int operator()(const SubGraphData& arA, const SubGraphData& arB) const
    {
        if (arA.ActorKeywordA.size > arB.ActorKeywordA.size)
            return -1;
        if (arA.ActorKeywordA.size < arB.ActorKeywordA.size)
            return 1;
        if (arA.TargetKeywordA.size > arB.TargetKeywordA.size)
            return -1;
        if (arA.TargetKeywordA.size < arB.TargetKeywordA.size)
            return 1;
        if (arA.uiRank > arB.uiRank)
            return 1;
        if (arA.uiRank < arB.uiRank)
            return -1;
        return arA.uiOrder > arB.uiOrder ? 1 : (arA.uiOrder < arB.uiOrder ? -1 : 0);
    }
};

// One partition step of the array quicksort: the item at aiLowIndex is the pivot; gives the pivot's final index.
template <class T, class F, class A>
unsigned int ArrayPartitionRecursive(BSTArray<T, A>& arArray, const F& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char aSwapBuffer[sizeof(T)];
    unsigned int uiLow = aiLowIndex;
    unsigned int uiHigh = aiHighIndex;
    const T& rPivot = static_cast<T*>(arArray.QBuffer())[aiLowIndex];
    while (uiLow < uiHigh)
    {
        while (uiLow < uiHigh && arFunctor(static_cast<T*>(arArray.QBuffer())[uiHigh], rPivot) > 0)
            --uiHigh;
        while (uiLow < uiHigh && arFunctor(static_cast<T*>(arArray.QBuffer())[uiLow], rPivot) <= 0)
            ++uiLow;
        if (uiLow < uiHigh)
            BSTArrayInternal::SwapElements(&static_cast<T*>(arArray.QBuffer())[uiLow], &static_cast<T*>(arArray.QBuffer())[uiHigh],
                                           aSwapBuffer, sizeof(T));
    }
    BSTArrayInternal::SwapElements(&static_cast<T*>(arArray.QBuffer())[aiLowIndex], &static_cast<T*>(arArray.QBuffer())[uiHigh],
                                   aSwapBuffer, sizeof(T));
    return uiHigh;
}

// src: PC_PDB_2019 0x1400333c0
template unsigned int ArrayPartitionRecursive<SubGraphData, lambda_7168b5c1b6bf54d35bfd6a7f6a447466, BSTArrayHeapAllocator>(
    BSTArray<SubGraphData, BSTArrayHeapAllocator>& arArray, const lambda_7168b5c1b6bf54d35bfd6a7f6a447466& arFunctor,
    unsigned int aiLowIndex, unsigned int aiHighIndex);
}   // namespace f4m_1400333c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

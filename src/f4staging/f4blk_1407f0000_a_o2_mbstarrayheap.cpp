// src/f4staging/f4blk_1407f0000_a_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <new>

// @f4 0x1407fad00
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1407fad00 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSStoryEvent;
class BGSStoryTeller;
struct TESQuestStageItemDoneEvent;

class TESQuest
{
public:
    bool FUN_1405d7b40();   // TESQuest::HasHellos
    bool FUN_1405d7b70();   // TESQuest::HasGreetings
};

template <class T, class TSought>
struct ArrayEqualFunctor
{
    bool operator()(const T& arElement, const TSought& arKey) const
    {
        return arElement == arKey;
    }
};

template <class T, class TEqual, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue, unsigned int aiStartIndex, const TEqual& arFunctor)
{
    unsigned int uiFoundIndex = 0xFFFFFFFF;
    for (unsigned int uiIndex = aiStartIndex; uiIndex < arArray.size && uiFoundIndex == 0xFFFFFFFF; ++uiIndex)
    {
        if (arFunctor(static_cast<const T*>(arArray.QBuffer())[uiIndex], arValue))
            uiFoundIndex = uiIndex;
    }
    return uiFoundIndex;
}

template <class T, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T, TSought>());
}

template <class T, class TAllocator, class TEqual>
unsigned int AddUnique(BSTArray<T, TAllocator>& arArray, const T& arValue, const TEqual& arEqual)
{
    unsigned int uiIndex = Find(arArray, arValue, 0, arEqual);
    if (uiIndex == 0xFFFFFFFF)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(&arArray);
        uiIndex = arArray.AddUninitialized(kFunctor, arArray.QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(arArray.QBuffer())[uiIndex]) T(arValue);
    }
    return uiIndex;
}

template <class T, class TAllocator>
unsigned int AddUnique(BSTArray<T, TAllocator>& arArray, const T& arValue)
{
    return AddUnique(arArray, arValue, ArrayEqualFunctor<T, T>());
}

class BGSStoryTeller : public BSTSingletonSDM<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<TESQuestStageItemDoneEvent>
{
public:
    void AddQuestToTopicArrays(TESQuest& arQuest);

private:
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> ImmediateEventsA;        // 0x10
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> StoryEventQueueA;        // 0x28
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QueuedStartQuestsA;          // 0x40
    BSTArray<TESQuest*, BSTArrayHeapAllocator> RunningQuestsA;              // 0x58
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QueuedStopQuestsA;           // 0x70
    BSTArray<TESQuest*, BSTArrayHeapAllocator> InfoClearQuestsA;            // 0x88
    BSTArray<TESQuest*, BSTArrayHeapAllocator> HelloTopicQuestsA;           // 0xa0
    BSTArray<TESQuest*, BSTArrayHeapAllocator> GreetingTopicQuestsA;        // 0xb8
    bool bStartUpQuestsInitted;                                             // 0xd0
};

// src: PC_PDB_2019 0x1407fad00
void BGSStoryTeller::AddQuestToTopicArrays(TESQuest& arQuest)
{
    if (Find(RunningQuestsA, &arQuest) != 0xFFFFFFFF)
    {
        if (arQuest.FUN_1405d7b40())
            AddUnique(HelloTopicQuestsA, &arQuest);
        if (arQuest.FUN_1405d7b70())
            AddUnique(GreetingTopicQuestsA, &arQuest);
    }
}
}   // namespace f4m_1407fad00
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

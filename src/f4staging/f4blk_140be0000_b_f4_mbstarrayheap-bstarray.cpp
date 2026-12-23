// src/f4staging/f4blk_140be0000_b_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140bebd00
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bebd00 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: modding community, typed view of the array allocator
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // constructs the new item in place
    template <class A1, class A2>
    void Emplace(A1 aArg1, A2 aArg2)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), QAllocSize(), sizeof(T));
        T* pItem = static_cast<T*>(QBuffer()) + uiIndex;
        if (pItem)
            new (pItem) T(aArg1, aArg2);
    }
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(T1 aFirst, T2 aSecond) : first(aFirst), second(aSecond) {}

    T1 first;
    T2 second;
};

class TESForm;
class TESBoundObject;

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };
}

// the condition functions' opcodes start at 0x1000
enum SCRIPT_OUTPUT
{
    kScriptOutput_HasPerk = 0x11c0
};

// one condition (layout only up to the function data)
class TESConditionItem
{
public:
    SCRIPT_OUTPUT GetFunction() const { return static_cast<SCRIPT_OUTPUT>(usFunction + 0x1000); }

    TESConditionItem* pNext;    // +0x00
    uint64_t uiUnk08;           // +0x08 (CONDITION_ITEM_DATA)
    uint64_t uiUnk10;           // +0x10
    uint16_t usFunction;        // +0x18 FUNCTION_DATA::function
    void* pParam1;              // +0x20 FUNCTION_DATA::param[0]
};

class TESCondition
{
public:
    TESConditionItem* pHead;    // +0x00
};

// a perk (layout only)
class BGSPerk
{
public:
    uint64_t uiUnk00, uiUnk08, uiUnk10, uiUnk18, uiUnk20, uiUnk28, uiUnk30, uiUnk38, uiUnk40, uiUnk48, uiUnk50;
    bool bTrait;            // +0x58
    char cLevel;            // +0x59
    uint8_t ucNumRanks;     // +0x5a
    bool bPlayable;         // +0x5b
    bool bHidden;           // +0x5c
    uint64_t uiUnk60, uiUnk68, uiUnk70, uiUnk78;
    BGSPerk* pNextPerk;     // +0x80
};

// a recipe (layout only)
class BGSConstructibleObject
{
public:
    uint64_t uiUnk00, uiUnk08, uiUnk10, uiUnk18, uiUnk20, uiUnk28, uiUnk30, uiUnk38, uiUnk40, uiUnk48, uiUnk50;
    TESCondition conditions;    // +0x58
};

class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        void FillPerkRankInfo();

        union
        {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };                                                                                              // +0x00
        const BGSConstructibleObject* pRecipe;                                                          // +0x08
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItems;  // +0x10
        BSTArray<BSTTuple<BGSPerk*, uint32_t>, BSTArrayHeapAllocator> RequiredPerksA;                   // +0x18
        uint8_t cRank;                                                                                  // +0x30
        uint8_t Index;                                                                                  // +0x31
    };
};

// src: reasoned (the walk to the first rank goes on while there is a next rank and none was found)
// Q14: the compound condition in an inline call keeps the game's top-tested loop
inline bool KeepSearchingFirstRank(const BGSPerk* apCurrent, const BGSPerk* apFirstRank)
{
    return apCurrent->pNextPerk && !apFirstRank;
}

// src: PC_PDB_2019 0x140bebd00
void WorkbenchMenuBase::ModChoiceData::FillPerkRankInfo()
{
    // Q14: the head read into a local first (written inside the for, the null-recipe jump is threaded past the loop test)
    TESConditionItem* pHead = pRecipe ? pRecipe->conditions.pHead : 0;
    for (TESConditionItem* pItem = pHead; pItem; pItem = pItem->pNext)
    {
        if (pItem->GetFunction() == kScriptOutput_HasPerk)
        {
            BGSPerk* pPerk = static_cast<BGSPerk*>(pItem->pParam1);
            if (pPerk)
            {
                BGSPerk* pFirstRank = 0;
                BGSPerk* pCurrent = pPerk;
                while (KeepSearchingFirstRank(pCurrent, pFirstRank))
                {
                    const char cLevel = pCurrent->cLevel;
                    pCurrent = pCurrent->pNextPerk;
                    if (cLevel > pCurrent->cLevel)
                        pFirstRank = pCurrent;
                }
                if (!pFirstRank)
                    pFirstRank = pPerk;
                // Q14: the walk pointer set before the rank count (the other order moves the count's register load)
                BGSPerk* pRankPerk = pFirstRank;
                uint32_t uiRank = 1;
                while (pRankPerk && pRankPerk->pNextPerk && pRankPerk != pPerk)
                {
                    ++uiRank;
                    pRankPerk = pRankPerk->pNextPerk;
                }
                RequiredPerksA.Emplace(pFirstRank, uiRank);
            }
        }
    }
}
}   // namespace f4m_140bebd00
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

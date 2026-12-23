// src/f4staging/f4blk_140200000_2_f2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140202b50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140202b50 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t pad000[0x408];
    ActorValueInfo* pLOGIC_OPERATION;
    ActorValueInfo* pLOGIC_OUTPUT;
};

class TESObjectACTI
{
public:
    static bool IsSwitch(const TESForm* apForm);
};

struct BSTObjectArenaScrapAllocBase
{
    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes, unsigned int Option>
class BSTBTreePolicy : protected NodeAllocator
{
public:
    struct Node
    {
        EntryType Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    bool QContainsKeyImpl(const KeyType& arKey) const
    {
        const Node* pNode = pRoot;
        while (pNode)
        {
            unsigned int uiLow = 0;
            unsigned int uiHigh = pNode->uiUsedEntries;
            if (uiHigh > 0)
            {
                while (uiLow < uiHigh)
                {
                    unsigned int uiMid = (uiLow + uiHigh) / 2;
                    if (arKey <= pNode->Entries[uiMid].Elem)
                        uiHigh = uiMid;
                    else
                        uiLow = uiMid + 1;
                }
                if (uiHigh < pNode->uiUsedEntries && pNode->Entries[uiHigh].Elem == arKey)
                    return true;
            }
            pNode = pNode->pNodes[uiHigh];
        }
        return false;
    }

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;
    };

    bool GetIsElement(const T& arElem) const { return Map.QContainsKeyImpl(arElem); }

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

struct GateInputEntry
{
    TESObjectREFR* pSourceRef;
    float fPowerValue;
    uint32_t uiPadding;
    uint64_t uiConnectionData;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() : pCurrent(0) {}
    explicit BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    bool operator==(const BSTArrayIterator& arOther) const { return pCurrent == arOther.pCurrent; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

template <class T, class TAllocator>
BSTArrayIterator<T> begin(BSTArray<T, TAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}

template <class T, class TAllocator>
BSTArrayIterator<T> end(BSTArray<T, TAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T, class TAllocator>
unsigned int AddUnique(BSTArray<T, TAllocator>& arArray, const T& arValue);

extern bool FUN_1402024d0(void* apContext, TESObjectREFR* apRef);

struct InterruptsPowerFunctor
{
    bool operator()(TESObjectREFR* apRef)
    {
        return FUN_1402024d0(this, apRef);
    }
};

// Evaluates a logic gate's inputs during Workshop power propagation and queues it if unfinished.
// src: PC_PDB_2019 0x140202b50
class lambda_752d96296264bc5b6a9f808d6546998f
{
public:
    BSContainer::ForEachResult operator()(TESObjectREFR* apGate, BSTArray<GateInputEntry, BSTArrayHeapAllocator>* apInputsA) const;

    BSTScrapSet<TESObjectREFR*>& processedNodeSet;
    InterruptsPowerFunctor& interruptsPowerFn;
    BSScrapArray<TESObjectREFR*>& nodeQueue;
    bool& repeatPass;
};

static inline bool IsLogicGate(TESObjectREFR* apRef)
{
    if (!apRef)
        return false;
    const ActorValueInfo* pLogicOp = ActorValue::QInstance().pLOGIC_OPERATION;
    return static_cast<int>(apRef->GetActorValue(*pLogicOp)) != 0;
}

static inline float GetLogicOutput(TESObjectREFR* apRef)
{
    const ActorValueInfo* pLogicOutput = ActorValue::QInstance().pLOGIC_OUTPUT;
    return apRef->GetActorValue(*pLogicOutput);
}

BSContainer::ForEachResult lambda_752d96296264bc5b6a9f808d6546998f::operator()(TESObjectREFR* apGate, BSTArray<GateInputEntry, BSTArrayHeapAllocator>* apInputsA) const
{
    unsigned int uiZeroInputCount = 0;
    unsigned int uiInputCount = 0;
    bool bHasNegativeInput = false;

    if (apGate && apInputsA && !processedNodeSet.GetIsElement(apGate))
    {
        if (GetLogicOutput(apGate) < 0.0f)
        {
            for (GateInputEntry& rInput : *apInputsA)
            {
                ++uiInputCount;
                if (rInput.fPowerValue < 0.0f)
                {
                    if (IsLogicGate(rInput.pSourceRef) || (TESObjectACTI::IsSwitch(rInput.pSourceRef) && interruptsPowerFn(rInput.pSourceRef)))
                        rInput.fPowerValue = 0.0f;
                    bHasNegativeInput = true;
                }
                if (rInput.fPowerValue == 0.0f)
                    ++uiZeroInputCount;
            }
            if (bHasNegativeInput && uiInputCount != uiZeroInputCount)
            {
                AddUnique(nodeQueue, apGate);
                repeatPass = true;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140202b50
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

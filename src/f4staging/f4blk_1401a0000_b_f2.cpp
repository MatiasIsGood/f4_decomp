// src/f4staging/f4blk_1401a0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1401abfb0
namespace f4m_1401abfb0 {
// src: PC_PDB_2019 0x1401abfb0
// Removes up to a count from one stack of every entry for the given object, keeps the
// player's cached inventory weight in step, and drops entries left with no stacks.

class TESBoundObject;
class TESObjectREFR;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}

    unsigned int uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int DAT_145aa4390;
extern float DAT_1458d4a60;
extern float DAT_142c4b1f0;

class BGSInventoryItem
{
public:
    struct Stack
    {
        uint8_t header[0x10];
        Stack* pNextStack;
        void* pExtra;
        int iCount;
    };

    unsigned int RemoveFromStack(unsigned int auiStackID, unsigned int auiNumberToRemove, bool abManualMerge,
                                 ObjectRefHandle ahOwner);

    bool IsEmpty() const { return !pStackData->pNextStack && !pStackData->iCount; }

    TESBoundObject* pObject;
    Stack* pStackData;
};

struct BGSInventoryItemArray
{
    BGSInventoryItem& operator[](unsigned int auiIndex)
    {
        BGSInventoryItem* items = data;
        return items[auiIndex];
    }

    BGSInventoryItem* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

class BGSInventoryList
{
public:
    unsigned int RemoveFromItem(TESBoundObject* apTargetObj, unsigned int auiStackID, unsigned int auiNumberToRemove,
                                bool abManualMerge);

protected:
    void RemoveItem(unsigned int auiIndex);

    void ResetWeight()
    {
        if (hOwner.uiHandle == DAT_145aa4390 && fCachedWeight != DAT_142c4b1f0)
            DAT_1458d4a60 = fCachedWeight;
        fCachedWeight = -1.0f;
    }

    uint8_t eventSource[0x58];
    BGSInventoryItemArray DataA;
    float fCachedWeight;
    ObjectRefHandle hOwner;
};

unsigned int BGSInventoryList::RemoveFromItem(TESBoundObject* apTargetObj, unsigned int auiStackID,
                                              unsigned int auiNumberToRemove, bool abManualMerge)
{
    unsigned int uiRemoved = 0;
    for (unsigned int i = 0; i < DataA.size; ++i)
    {
        if (DataA[i].pObject == apTargetObj)
        {
            uiRemoved += DataA[i].RemoveFromStack(auiStackID, auiNumberToRemove, abManualMerge, hOwner);
            ResetWeight();
            if (DataA[i].IsEmpty())
                RemoveItem(i);
        }
    }
    return uiRemoved;
}
}   // namespace f4m_1401abfb0

#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"

class Actor;
class MagicTarget;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();                                                // 0x00
    virtual void AdjustForPerks(Actor* apCaster, MagicTarget* apTarget);    // 0x08
    virtual void OnAdd(MagicTarget* apTarget);                              // 0x10
    virtual void Unknown18();                                               // 0x18
    virtual void Unknown20();                                               // 0x20
    virtual void Unknown28();                                               // 0x28
    virtual void EvaluateConditions(float afElapsed, bool abForce);         // 0x30
    virtual void EvaluateActiveStatus(float afElapsed, bool abForce);       // 0x38
    virtual void Unknown40();                                               // 0x40
    virtual void Unknown48();                                               // 0x48
    virtual void Unknown50();                                               // 0x50
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer) const;               // 0x58
    virtual void LoadGame(BGSLoadFormBuffer* apBuffer);                     // 0x60
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);               // 0x68
    virtual void Revert(BGSLoadFormBuffer* apBuffer);                       // 0x70
    virtual int Compare(ActiveEffect* apOther);                             // 0x78
};

typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;
typedef BSTArray<ActiveEffectPtr, BSTArrayHeapAllocator> ActiveEffectArray;

// Binary search of a sorted array: the index of an element that compares equal to arValue, or the index where it
// would be inserted.
// src: PC_PDB_2019 0x140c6f8b0
template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor)
{
    unsigned int uiCount = arArray.size;
    int iFound = -1;
    int iLow = 0;
    if (uiCount == 0)
    {
        iFound = 0;
    }
    else
    {
        int iHigh = uiCount - 1;
        while (iLow <= iHigh && iFound == -1)
        {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arValue, static_cast<const T*>(arArray.data)[uiMid]);
            if (iResult > 0)
                iLow = uiMid + 1;
            else if (iResult < 0)
                iHigh = uiMid - 1;
            else
                iFound = uiMid;
        }
        if (iFound == -1)
            iFound = iLow;
    }
    return iFound;
}

// The comparison the game passes here (a lambda in MagicTarget.cpp): ActiveEffect::Compare on the two effects, and
// equal when either is missing. The lambda's own name is compiler-made, so this one cannot carry it.
static auto CompareActiveEffects = [](const ActiveEffectPtr& arA, const ActiveEffectPtr& arB) -> int
{
    if (arA.pPtr && arB.pPtr)
        return arA.pPtr->Compare(arB.pPtr);
    return 0;
};

template unsigned int FindFirstGreaterEqualSorted<ActiveEffectPtr, decltype(CompareActiveEffects), BSTArrayHeapAllocator, ActiveEffectPtr>(
    const ActiveEffectArray& arArray, const ActiveEffectPtr& arValue, const decltype(CompareActiveEffects)& arFunctor);

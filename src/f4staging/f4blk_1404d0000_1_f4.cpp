// src/f4staging/f4blk_1404d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404d17e0
namespace f4m_1404d17e0 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class Actor;

class TESObjectREFR
{
public:
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }
    char pad00[0x1a];
    unsigned char cFormType;
};

class BGSInventoryList
{
public:
    char pad00[0x58];
    char kItems[0x20];
    BSReadWriteLock kLock;
};

class Actor : public TESObjectREFR
{
public:
    char pad1b[0xf8 - 0x1b];
    BGSInventoryList* pInventoryList;
};

struct ConditionCheckParams
{
    TESObjectREFR* pTargetRef;
};

// the item visitor: tests each worn item's biped slots against the slot
struct CoversSlotFunctor
{
    uint32_t* puiSlot;
    float* pfResult;
};

struct CoversSlotVisitor
{
    CoversSlotFunctor* pFunctor;
};

void FUN_1404dc1b0(void* apItems, CoversSlotVisitor& arVisitor);

namespace Script
{
    bool WornCoversBipedSlotConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult);
}

// src: PC_PDB_2019 0x1404d17e0
bool Script::WornCoversBipedSlotConditionFunction(ConditionCheckParams& arParams, void* apParam1, void* apParam2, float& afResult)
{
    uint32_t uiSlot = (uint32_t)(uintptr_t)apParam1;
    // the result is cleared as a 32-bit integer zero: a float store lets the compiler hoist the read of the params above it
    *(uint32_t*)&afResult = 0;
    TESObjectREFR* pRef = arParams.pTargetRef;
    Actor* pActor = pRef ? pRef->AsActor() : 0;
    if (pActor)
    {
        if (uiSlot >= 30)
            uiSlot -= 30;
        BGSInventoryList* pList = pActor->pInventoryList;
        CoversSlotFunctor kFunctor = { &uiSlot, &afResult };
        if (pList)
        {
            CoversSlotVisitor kVisitor = { &kFunctor };
            BSAutoReadLock kLock(&pList->kLock);
            FUN_1404dc1b0(pList->kItems, kVisitor);
        }
    }
    return true;
}
}   // namespace f4m_1404d17e0

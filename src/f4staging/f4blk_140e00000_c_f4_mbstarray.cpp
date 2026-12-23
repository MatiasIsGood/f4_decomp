// src/f4staging/f4blk_140e00000_c_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "Actor.h"

// @f4 0x140e0c680
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e0c680 {
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;
class BGSAttackData;
class Projectile;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// BSPointerHandleManager<>::HandleEntry (0x10)
struct HandleEntry {
    unsigned int iBits;            // 0x0
    unsigned int uiPad04;          // 0x4
    BSHandleRefObject* pObject;    // 0x8
};
extern HandleEntry DAT_1438cd030[];

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arSmartPointer)
{
    const unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        const unsigned int uiIndex = uiBits & 0x1FFFFF;
        const unsigned int uiAge = uiBits & 0x3E00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<Actor*>(rEntry.pObject);
        if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
            || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        return FUN_140023870(arHandle, arSmartPointer);
    }
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

// The equip slot of an attack.
class BGSEquipIndex {
public:
    uint32_t uiIndex;   // 0x0
};

void FUN_140e05a30(Actor* apAttacker, Actor* apTarget, BGSEquipIndex aEquipIndex, Projectile* apProjectile);   // Actor::CombatHit
float FUN_1410aea20(const Actor* apAttacker, const Actor* apTarget);   // CombatUtilities::GetAttackerTargetExtents
bool FUN_1410b04d0(Actor* apAttacker, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngle, float* apfAngleOut, bool abFlag);   // CombatUtilities::IsTargetWithinStrikeAngle
float FUN_1410b6b70(const Actor* apAttacker, const Actor* apTarget);   // CombatUtilities::CalculateMeleeDistanceSquared

extern const float DAT_143725f40;   // fMeleeSweepViewAngleMult

// src: PC_PDB_2019
class SweepAttackFunctor {
public:
    __forceinline void operator()(Actor* apTarget)
    {
        Actor* pActor = pAttacker;
        if (pActor && apTarget && apTarget != pPrimaryTarget) {
            float fReach = FUN_1410aea20(pActor, apTarget);
            const float fDistanceSquared = FUN_1410b6b70(pActor, apTarget);
            fReach += fAttackReach;
            if (fDistanceSquared > fReach * fReach)
                return;
            if (FUN_1410b04d0(pAttacker, apTarget, pAttackData, DAT_143725f40, 0, true))
                FUN_140e05a30(pAttacker, apTarget, EquipIndex, 0);
        }
    }

    Actor* pAttacker;             // 0x0
    Actor* pPrimaryTarget;        // 0x8
    BGSAttackData* pAttackData;   // 0x10
    BGSEquipIndex EquipIndex;     // 0x18
    float fAttackReach;           // 0x1c
};

class ProcessLists {
public:
    template <class T> void ForHighProcessArray(T& aVisitor) const;

    uint64_t uiUnk00;   // 0x0
    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;   // 0x40
};

// src: PC_PDB_2019 0x140e0c680
template <>
void ProcessLists::ForHighProcessArray<SweepAttackFunctor>(SweepAttackFunctor& aVisitor) const
{
    for (uint32_t i = 0; i < HighActorHandleArray.size; ++i) {
        const ActorHandle& hActor = ArrayAt(HighActorHandleArray, i);
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
        aVisitor(spActor);
    }
}
}   // namespace f4m_140e0c680
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// src/f4staging/f4blk_140fe0000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140feb500
namespace f4m_140feb500 {
class HandleManager;
class MagicItem;
class TESObjectCELL;
class CombatTarget;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140e140f0
    // Asks whether the spell from apCaster would kill this actor; the damage and the delay of the hit are handed
    // back through the two float references (the parameter names are reasoned).
    bool WouldSpellKill(Actor* apCaster, MagicItem* apSpell, bool abSpellFlag, float& arfDamage, float& arfDelay,
        bool abLastFlag);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// It has no destructor: the reference a lookup adds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    // src: reasoned name (the counted assignment: the new object gains a reference before the old one is let go)
    // Q14: a member function of the pointer; written out at the two places that assign the target, the old
    // pointer is read ahead of the stores that come before it.
    NiPointer& Assign(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatMember, the element of CombatGroup::MemberArray)
// src: reasoned layout (0x18 bytes by the stride of the array, the member's actor handle first)
class CombatMember
{
public:
    // src: reasoned name (the handle of the member actor, handed out as a copy)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    BSPointerHandle<Actor> hActor;              // 00
    uint32_t unk04;                             // 04
    uint64_t unk08;                             // 08
    uint64_t unk10;                             // 10
};

// src: PC_PDB_2019 (CombatGroup; the members before and after MemberArray are not used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                         // 00
    uint32_t uiGroupNum;                        // 04
    BSTArray<CombatTarget> TargetArray;         // 08
    BSTArray<CombatMember> MemberArray;         // 20
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: reasoned name (the player character)
extern "C" Actor* DAT_145aa4388;

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
// Q14: keeps the NiPointer as a member; derived from NiPointer, the looked-up pointer is kept in a register after
// the reference counts change instead of being read back from its slot.
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::WouldKillAllCombatantsIdentifyNearestTargetFunctor, a for-each
    // callback over combat groups in Game/AI/Combat/VATS.cpp)
    // src: reasoned layout (the spell, the nearest member found so far, held counted, its squared distance to the
    // player, a flag passed on to the kill test, and whether the spell would kill every member seen so far)
    struct WouldKillAllCombatantsIdentifyNearestTargetFunctor
    {
        BSContainer::ForEachResult operator()(CombatGroup* apGroup);

        MagicItem* pSpell;                      // 00
        NiPointer<Actor> spNearestTarget;       // 08
        float fNearestDistanceSq;               // 10
        bool bSpellFlag;                        // 14
        bool bWouldKillAll;                     // 15
    };

    // src: PC_PDB_2019 0x140feb500
    BSContainer::ForEachResult WouldKillAllCombatantsIdentifyNearestTargetFunctor::operator()(CombatGroup* apGroup)
    {
        // Go on with the next group unless a member survives the spell.
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i)
        {
            // Look up the member's actor; members that no longer resolve are skipped.
            // Q14: the member is bound to a reference first; looking the handle up straight from the indexed
            // element compiles to different code (the pointer is zeroed after the handle is read, not before).
            const CombatMember& member = apGroup->MemberArray[i];
            // Q14: the handle is handed over as a copy from the getter; passing the member's handle itself
            // compiles to different code (a pointer to the element is passed instead of a copy on the stack).
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(member.GetActorHandle()));
            if (spactor)
            {
                float fdamage = 0.0f;
                float fdelay = 0.0f;
                if (!spactor->WouldSpellKill(DAT_145aa4388, pSpell, bSpellFlag, fdamage, fdelay, true))
                {
                    // This member would survive: not all of them would die, so there is no target to pick.
                    // End the loop and stop the walk over the groups.
                    // Q14: the loop is ended by moving the index to the end, before the target is cleared; a break,
                    // returning kStop here, or clearing the target first compiles to different code.
                    bWouldKillAll = false;
                    i = apGroup->MemberArray.GetSize();
                    eResult = BSContainer::kStop;
                    spNearestTarget.Assign(0);
                }
                else
                {
                    // Squared distance from the player to this member.
                    __m128 vDelta = _mm_sub_ps(_mm_load_ps(&DAT_145aa4388->location.x),
                                               _mm_load_ps(&spactor->location.x));
                    // Q14: the difference is also kept as four floats; without that copy the frame is 16 bytes
                    // smaller and the locals move to other stack slots.
                    __declspec(align(16)) float afDelta[4];
                    _mm_store_ps(afDelta, vDelta);
                    __m128 vDistanceSq = _mm_mul_ss(vDelta, vDelta);
                    __m128 vY = _mm_shuffle_ps(vDelta, vDelta, 0x55);
                    vDelta = _mm_shuffle_ps(vDelta, vDelta, 0xaa);
                    vY = _mm_mul_ss(vY, vY);
                    vDelta = _mm_mul_ss(vDelta, vDelta);
                    vDistanceSq = _mm_add_ss(vDistanceSq, vY);
                    vDistanceSq = _mm_add_ss(vDistanceSq, vDelta);

                    // Keep the nearest member that would die.
                    float fDistanceSq = _mm_cvtss_f32(vDistanceSq);
                    if (fDistanceSq < fNearestDistanceSq)
                    {
                        fNearestDistanceSq = fDistanceSq;
                        spNearestTarget.Assign(spactor);
                    }
                }
            }
        }
        return eResult;
    }
}
}   // namespace f4m_140feb500

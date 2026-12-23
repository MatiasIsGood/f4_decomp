// src/f4staging/f4blk_140fe0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x140feb2a0
namespace f4m_140feb2a0 {
class HandleManager;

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

class TESObjectCELL;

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
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference a lookup adds is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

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

// src: PC_PDB_2019 (CombatMember, 0x18 bytes; only the member's handle is used here)
class CombatMember
{
public:
    BSPointerHandle<Actor> hActor;              // 00
    uint32_t unk04;                             // 04
    uint64_t unk08;                             // 08
    uint64_t unk10;                             // 10
};

class CombatTarget;

// src: PC_PDB_2019 (CombatGroup; only the members up to MemberArray are used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                         // 00
    uint32_t uiGroupNum;                        // 04
    BSTArray<CombatTarget> TargetArray;         // 08
    BSTArray<CombatMember> MemberArray;         // 20
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

// src: reasoned name (the player character)
extern "C" Actor* DAT_145aa4388;

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::IdentifyNearestCombatantFunctor)
    // src: reasoned layout (the nearest actor found so far, held counted, and its squared distance to the player)
    struct IdentifyNearestCombatantFunctor
    {
        BSContainer::ForEachResult operator()(CombatGroup* apGroup);

        Actor* pNearest;                        // 00
        float fNearestDistanceSq;               // 08
    };
}

// src: PC_PDB_2019 0x140feb2a0
BSContainer::ForEachResult IdentifyNearestCombatantFunctor::operator()(CombatGroup* apGroup)
{
    for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i)
    {
        // Look the member up; members that no longer resolve are skipped.
        BSPointerHandle<Actor> hActor = apGroup->MemberArray[i].hActor;
        // Q14: the looked-up pointer lives in a block of its own; declared directly in the loop body, its
        // clearing moves after the handle copy.
        {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
            if (spactor)
            {
                // Squared distance from the player to this member.
                __m128 vDelta = _mm_sub_ps(_mm_load_ps(&DAT_145aa4388->location.x),
                                           _mm_load_ps(&spactor->location.x));
                // Q14: the difference is also kept as four floats; without that copy the frame shrinks and the
                // squaring is scheduled differently.
                __declspec(align(16)) float afDelta[4];
                _mm_store_ps(afDelta, vDelta);
                __m128 vDistanceSq = _mm_mul_ss(vDelta, vDelta);
                __m128 vY = _mm_shuffle_ps(vDelta, vDelta, 0x55);
                vDelta = _mm_shuffle_ps(vDelta, vDelta, 0xaa);
                vY = _mm_mul_ss(vY, vY);
                vDelta = _mm_mul_ss(vDelta, vDelta);
                vDistanceSq = _mm_add_ss(vDistanceSq, vY);
                vDistanceSq = _mm_add_ss(vDistanceSq, vDelta);

                // Keep the nearest member seen so far: hold the new one, drop the old one.
                if (_mm_cvtss_f32(vDistanceSq) < fNearestDistanceSq)
                {
                    // Q14: stored from the vector; a float local assigned here makes the old pointer load move
                    // ahead of this store.
                    _mm_store_ss(&fNearestDistanceSq, vDistanceSq);
                    Actor* pOld = pNearest;
                    if (pOld != spactor)
                    {
                        spactor->IncRefCount();
                        pNearest = spactor;
                        if (pOld)
                            pOld->DecRefCount();
                    }
                }

                // Drop the reference the lookup added.
                spactor->DecRefCount();
            }
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140feb2a0

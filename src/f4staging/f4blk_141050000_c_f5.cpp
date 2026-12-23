// src/f4staging/f4blk_141050000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14105c670
namespace f4m_14105c670 {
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
    BSPointerHandle() { m_handle.m_handle = 0; }
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;                  // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d89690
    BSPointerHandle<Actor> GetActorHandle();
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only; the reference it stands for is dropped by CombatHandlePtrProxy below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : pObject(0) {}
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(CombatHandlePtr<T> aPtr)
    {
        if (aPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = aPtr.pObject;
        }
    }
    ~CombatHandlePtrProxy()
    {
        if (spObject.m_pObject)
            spObject.m_pObject->DecRefCount();
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtr<Actor> GetAttackerPtr() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

class CombatInventoryItemMagic;

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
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

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 (ProcessLists)
// src: reasoned layout (the handles of the actors in high process at 40)
class ProcessLists
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    BSTArray<BSPointerHandle<Actor> > highActorHandles;    // 40
};

// src: PC_PDB_2019 (ProcessLists::pinstanceS)
extern ProcessLists* DAT_1458cee98;
// src: reasoned name (the player character)
extern Actor* DAT_145aa4388;

// src: PC_PDB_2019 (<lambda_f3c0c4924825e2e34b614bd89615dabb>, the caller's test of a candidate target)
struct lambda_f3c0c4924825e2e34b614bd89615dabb
{
};

// src: PC_PDB_2019 0x14105a0a0 (<lambda_f3c0c4924825e2e34b614bd89615dabb>::operator())
bool FUN_14105a0a0(const lambda_f3c0c4924825e2e34b614bd89615dabb* apThis, Actor* apAttacker, Actor* apTarget);

struct lambda_046db60ea36cc45748cbc251cb19c566;

// src: PC_PDB_2019 (CombatMagicCaster)
class CombatMagicCaster
{
public:
    template <class F>
    static BSPointerHandle<Actor> FindAreaEffectTarget(const CombatController* apCombatController,
        const CombatInventoryItemMagic* apMagicItem, const NiPoint3& arLocation, float afRadius, const F& arFunctor);

protected:
    friend struct lambda_046db60ea36cc45748cbc251cb19c566;

    // src: PC_PDB_2019 0x141054800
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget,
        const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 (<lambda_046db60ea36cc45748cbc251cb19c566>: tests one actor and keeps the first that passes)
struct lambda_046db60ea36cc45748cbc251cb19c566
{
    CombatHandlePtrProxy<Actor>& spattacker;
    const NiPoint3& arLocation;
    float& afRadius;
    const CombatController*& apCombatController;
    const CombatInventoryItemMagic*& apMagicItem;
    const lambda_f3c0c4924825e2e34b614bd89615dabb& arFunctor;
    BSPointerHandle<Actor>& hresult;

    // Keeps the actor as the result when it is not the attacker, is inside the radius, is a valid target for the
    // spell and passes the caller's test; the search goes on while no result has been found.
    BSContainer::ForEachResult operator()(Actor* apActor) const
    {
        if (apActor != spattacker.pObject) {
            // Q14: the squared distance is kept in a local before the radius test; tested in one chained condition,
            // the radius is read before the distance call and kept in a saved float register (42 bytes longer).
            float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(apActor, arLocation);
            if (fDistanceSquared < afRadius * afRadius
                && CombatMagicCaster::CheckTargetValid(apCombatController, apActor, apMagicItem)
                // Q14: the attacker is read through GetPointer(); read as the member, the address of the proxy is
                // loaded into rdx instead of rax.
                && FUN_14105a0a0(&arFunctor, spattacker.GetPointer(), apActor))
                hresult = apActor->GetActorHandle();
        }
        return hresult.m_handle.m_handle == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: PC_PDB_2019 (<lambda_ac43a5024e63dc020ebdd3c33b873008>: looks each handle up and hands the actor on to the
// lambda it captured by reference)
struct lambda_ac43a5024e63dc020ebdd3c33b873008
{
    const lambda_046db60ea36cc45748cbc251cb19c566& rfunctor;
};

// src: PC_PDB_2019 0x14105c670
template <>
BSPointerHandle<Actor> CombatMagicCaster::FindAreaEffectTarget<lambda_f3c0c4924825e2e34b614bd89615dabb>(
    const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem,
    const NiPoint3& arLocation, float afRadius, const lambda_f3c0c4924825e2e34b614bd89615dabb& arFunctor)
{
    // No target yet; look up the actor the combat controller fights for.
    BSPointerHandle<Actor> hresult(DAT_1438cce04);
    CombatHandlePtrProxy<Actor> spattacker(apCombatController->GetAttackerPtr());
    Actor* pPlayer = DAT_145aa4388;
    ProcessLists* pProcessLists = DAT_1458cee98;
    lambda_046db60ea36cc45748cbc251cb19c566 testActor = { spattacker, arLocation, afRadius, apCombatController,
        apMagicItem, arFunctor, hresult };
    // The player is tested first; when the player is not taken, every actor in high process is tested.
    if (testActor(pPlayer) == BSContainer::kContinue) {
        lambda_ac43a5024e63dc020ebdd3c33b873008 testHandle = { testActor };
        pProcessLists->highActorHandles.ForEach(testHandle);
    }
    return hresult;
}
}   // namespace f4m_14105c670

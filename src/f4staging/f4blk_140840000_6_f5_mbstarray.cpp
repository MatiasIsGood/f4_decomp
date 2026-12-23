// src/f4staging/f4blk_140840000_6_f5_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "AITimeStamp.h"

// @f4 0x1408467a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1408467a0 {
// src: PC_PDB_2019 0x1408467a0
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;
class CombatController;

// bsmain/bspointerhandle.h
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iBits(ahHandle.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};


// shared/tesforms/world/bgsworldlocation.h
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // +00
    TESForm* pSpace;  // +10
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // Placeholders for the TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278(), Unused280(), Unused288();
    virtual void Unused290(), Unused298(), Unused2A0(), Unused2A8(), Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8();
    virtual void Unused2D0(), Unused2D8(), Unused2E0(), Unused2E8(), Unused2F0(), Unused2F8(), Unused300(), Unused308();
    virtual void Unused310(), Unused318(), Unused320(), Unused328(), Unused330(), Unused338(), Unused340(), Unused348();
    virtual void Unused350(), Unused358(), Unused360(), Unused368(), Unused370(), Unused378(), Unused380(), Unused388();
    virtual void Unused390(), Unused398(), Unused3A0(), Unused3A8(), Unused3B0(), Unused3B8(), Unused3C0(), Unused3C8();
    virtual void Unused3D0(), Unused3D8(), Unused3E0(), Unused3E8(), Unused3F0(), Unused3F8(), Unused400(), Unused408();
    virtual void Unused410(), Unused418(), Unused420(), Unused428(), Unused430(), Unused438(), Unused440(), Unused448();
    virtual void Unused450(), Unused458(), Unused460(), Unused468(), Unused470(), Unused478(), Unused480(), Unused488();
    virtual void Unused490(), Unused498(), Unused4A0(), Unused4A8(), Unused4B0(), Unused4B8(), Unused4C0(), Unused4C8();
    virtual void Unused4D0(), Unused4D8(), Unused4E0(), Unused4E8(), Unused4F0(), Unused4F8(), Unused500(), Unused508();
    virtual void Unused510(), Unused518(), Unused520(), Unused528(), Unused530(), Unused538(), Unused540(), Unused548();
    virtual void Unused550(), Unused558(), Unused560(), Unused568(), Unused570(), Unused578(), Unused580(), Unused588();
    virtual void Unused590(), Unused598(), Unused5A0(), Unused5A8(), Unused5B0(), Unused5B8(), Unused5C0(), Unused5C8();
    virtual void Unused5D0(), Unused5D8(), Unused5E0(), Unused5E8(), Unused5F0(), Unused5F8();
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
    BGSWorldLocation GetWorldLocation() const;
    float GetDistanceSqFromReference(const TESObjectREFR* apOther, bool abIgnoreZ, bool abUseCollisionCenter,
                                     bool abUseActorBounds) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsFleeing();
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;
// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of each form.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& arspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& arspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(arspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const ActorHandle DAT_1438cce04;  // a null actor handle
// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};


// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // inline element storage used before the array grows
    } kData;
};


template<class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T)*N> > {};

template<class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatBehaviorThread;
class CombatEventSource
{
    template<class, class> friend class CombatBehaviorEventSink;
protected:
    void Unregister(unsigned int, const class CombatPtr&);
private:
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;
// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatState* GetCombatState() const { return pCombatState; }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    ActorHandle hAttacker;
    ActorHandle hTarget;
    ActorHandle hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
struct CombatFlagsT
{
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;
    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatState
{
public:
    float GetUnreachableTargetDistance(Actor* apTarget) const;
};

class CombatAIFormulas
{
public:
    static float CalcRelentDistance(Actor* apAttacker, Actor* apTarget);
    static float CalcGoCloseIfNotHittingDistance(Actor* apAttacker, Actor* apTarget);
};

class CombatTargetLocation : public NiRefObject {};
class CombatTargetSelectorPreferred : public NiRefObject
{
public:
    virtual void Unused10();
    virtual void Unused18();
    virtual void Unused20();
    virtual void Unused28();
    virtual ActorHandle SelectTarget();   // slot 6 (+0x30); src: map name CombatTargetSelector*::SelectTarget
};
class CombatTrackTargetAimController;
class CombatBehaviorContextCloseMovement
{
    NiPointer<CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
};

template <class Owner, class Event>
class CombatBehaviorEventSink
{
};
class CombatActorHitEvent;
class CombatMeleeAttackEvent;

class CombatProblematicTargets
{
public:
    void Update();
    class Target;
    BSTArray<Target> targets;
};

extern float DAT_145b5b6d0;
extern float DAT_14371fd90;
extern float DAT_14371fdd8;

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    void Update();

    NiPointer<CombatTargetLocation> spChargeTargetLocation;
    ActorHandle hMoveTarget;
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;
    AITimeStamp AllowFlipDynamicObject;
    AITimeStamp AllowRecheckNearDynamicObject;
    AITimeStamp AllowAOEAttack;
    AITimeStamp AllowSideswipe;
    AITimeStamp AllowChargeRoar;
    AITimeStamp AllowDisengage;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget;
    float fTimeNearTargetWithoutHitting;
    bool bKeepTryingToFlipThrow;
    CombatProblematicTargets ProblematicFlipThrowTargets;
};

// src: PC_PDB_2019 0x1408467a0
void CombatBehaviorContextChargingMovement::Update()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());

    if (spPriorityTarget)
    {
        CombatHandlePtr<Actor> spnewPriorityTarget(spPriorityTarget->SelectTarget());
        if (spnewPriorityTarget.pPointer && !spnewPriorityTarget.pPointer->IsDead(false) && !spnewPriorityTarget.pPointer->IsFleeing()
            && !(DAT_146a8c8f0->pController->pCombatController->GetCombatState()->GetUnreachableTargetDistance(spnewPriorityTarget.pPointer) > 0.0f))
        {
            BGSWorldLocation attackerWorldLoc = spattacker.pPointer->GetWorldLocation();
            BGSWorldLocation targetWorldLoc = spnewPriorityTarget.pPointer->GetWorldLocation();
            if (targetWorldLoc.pSpace != attackerWorldLoc.pSpace)
                spPriorityTarget = 0;
        }
        else
        {
            spPriorityTarget = 0;
        }
    }

    float fRelentDistance = CombatAIFormulas::CalcRelentDistance(spattacker.pPointer, sptarget.pPointer);
    float fGoCloseDistance = CombatAIFormulas::CalcGoCloseIfNotHittingDistance(spattacker.pPointer, sptarget.pPointer);
    float fGoCloseDistanceSq = fGoCloseDistance * fGoCloseDistance;
    float fDistanceSq = spattacker.pPointer->GetDistanceSqFromReference(sptarget.pPointer, false, false, true);

    if (fDistanceSq <= fRelentDistance * fRelentDistance)
    {
        float fTime = DAT_145b5b6d0 + fTimeInCloseProximityToTarget;
        fTimeInCloseProximityToTarget = DAT_14371fd90 < fTime ? DAT_14371fd90 : fTime;
    }
    else
    {
        float fTime = fTimeInCloseProximityToTarget - DAT_145b5b6d0;
        fTimeInCloseProximityToTarget = fTime >= 0.0f ? fTime : 0.0f;
    }

    if (fDistanceSq <= fGoCloseDistanceSq)
    {
        float fTime = DAT_145b5b6d0 + fTimeNearTargetWithoutHitting;
        fTimeNearTargetWithoutHitting = DAT_14371fdd8 < fTime ? DAT_14371fdd8 : fTime;
    }
    else
    {
        float fTime = fTimeNearTargetWithoutHitting - DAT_145b5b6d0;
        fTimeNearTargetWithoutHitting = fTime < 0.0f ? 0.0f : fTime;
    }

    ProblematicFlipThrowTargets.Update();
}
}   // namespace f4m_1408467a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// src/f4staging/f4blk_140840000_7_f5_mbstarray-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "AITimeStamp.h"

// @f4 0x140847270
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140847270 {
// src: PC_PDB_2019 0x140847270
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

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
    const NiPoint3& GetLocationOnActor() const;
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


class BSNavmeshInfo;
class BSPathingCell;

struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

// bspathfinding/bspathinglocation.h
class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();

    NiPoint3 Location;                       // +00
    const BSNavmeshInfo* pNavMesh;           // +10
    const void* pNavMeshes;                  // +18
    BSPathingCell* spCell;                   // +20
    unsigned short usTriangle;               // +28
    unsigned char uiFlags;                   // +2a
    unsigned char uiClientData;              // +2b
};

class BSPathingStart
{
public:
    BSPathingLocation Location;              // +00
    float Tangent;                           // +30
};

class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;                    // +00
    float fTargetAngleTolerance;             // +0c
    BSPathingLocation Location;              // +10
    float fZDelta;                           // +40
    float fGoalRadius;                       // +44
    float fNormalizedSpeedAtGoal;            // +48
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;                    // +10
    BSPathingGoal Goal;                      // +48
};

class BSPathing
{
public:
    struct CheckLineOfSightFilter;
    bool CheckLineOfSightRadius(BSPathingLocation& arStart, BSPathingLocation& arEnd, float afRadius,
                                CheckLineOfSightFilter* apFilter, CheckLineOfSightFilter* apSecondFilter,
                                bool abUseFlightPath);
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
};

extern Pathing* DAT_1458cd038;
extern BSPathing* DAT_1458ceb18;

float FUN_140d86590(const Actor* apActor);   // the actor's width
bool FUN_140dae8e0(const Actor* apActor, BSTSmartPointer<BSPathingRequest>& arspRequest);  // current pathing request

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    float CalcAOEAttackChance() const;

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

extern float DAT_145ac7a08;  // the current AI time
extern const float DAT_14371fc58;
extern const float DAT_14371fc70;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x140847270
float CombatBehaviorContextChargingMovement::CalcAOEAttackChance() const
{
    float fChance = 0.0f;
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
    if (sptarget.pPointer && !(AllowAOEAttack.fTimeStamp - DAT_145ac7a08 > 0.0f))
    {
        float fDistance = DAT_146a8c8f0->pController->pCombatController->GetCombatState()->GetUnreachableTargetDistance(sptarget.pPointer);
        if (fDistance > 0.0f && !(fDistance > DAT_14371fc58))
        {
            CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
            const NiPoint3& targetLoc = sptarget.pPointer->GetLocationOnActor();
            const NiPoint3& attackerLoc = spattacker.pPointer->GetLocationOnActor();
            if (!(fabsf(targetLoc.z - attackerLoc.z) > DAT_14371fc70))
                fChance = DAT_142c48d60;
        }
    }
    return fChance;
}
}   // namespace f4m_140847270
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408474a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408474a0 {
// src: PC_PDB_2019 0x1408474a0
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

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
    const NiPoint3& GetLocationOnActor() const;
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


class BSNavmeshInfo;
class BSPathingCell;

struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

// bspathfinding/bspathinglocation.h
class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();

    NiPoint3 Location;                       // +00
    const BSNavmeshInfo* pNavMesh;           // +10
    const void* pNavMeshes;                  // +18
    BSPathingCell* spCell;                   // +20
    unsigned short usTriangle;               // +28
    unsigned char uiFlags;                   // +2a
    unsigned char uiClientData;              // +2b
};

class BSPathingStart
{
public:
    BSPathingLocation Location;              // +00
    float Tangent;                           // +30
};

class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;                    // +00
    float fTargetAngleTolerance;             // +0c
    BSPathingLocation Location;              // +10
    float fZDelta;                           // +40
    float fGoalRadius;                       // +44
    float fNormalizedSpeedAtGoal;            // +48
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;                    // +10
    BSPathingGoal Goal;                      // +48
};

class BSPathing
{
public:
    struct CheckLineOfSightFilter;
    bool CheckLineOfSightRadius(BSPathingLocation& arStart, BSPathingLocation& arEnd, float afRadius,
                                CheckLineOfSightFilter* apFilter, CheckLineOfSightFilter* apSecondFilter,
                                bool abUseFlightPath);
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& arLocation, TESObjectREFR* apRef);
};

extern Pathing* DAT_1458cd038;
extern BSPathing* DAT_1458ceb18;

float FUN_140d86590(const Actor* apActor);   // the actor's width
bool FUN_140dae8e0(const Actor* apActor, BSTSmartPointer<BSPathingRequest>& arspRequest);  // current pathing request

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    float CalcRelentChance(bool abCheckGoalTooCloseToTarget) const;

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

// src: PC_PDB_2019 0x1408474a0
float CombatBehaviorContextChargingMovement::CalcRelentChance(bool abCheckGoalTooCloseToTarget) const
{
    float fChance = 0.0f;
    bool bRelent = false;
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());

    if (DAT_14371fd90 > fTimeInCloseProximityToTarget)
    {
        if (abCheckGoalTooCloseToTarget)
        {
            BSTSmartPointer<BSPathingRequest> sprequest;
            if (spattacker.pPointer && sptarget.pPointer && FUN_140dae8e0(spattacker.pPointer, sprequest)
                && !((sprequest->Goal.Location.uiFlags & 2) > 0))
            {
                const NiPoint3& attackerLoc = spattacker.pPointer->GetLocationOnActor();
                const NiPoint3& targetLoc = sptarget.pPointer->GetLocationOnActor();
                float fWidth = FUN_140d86590(sptarget.pPointer) + FUN_140d86590(spattacker.pPointer);
                float fWidthSq = fWidth * fWidth;
                float fX = targetLoc.x - attackerLoc.x;
                float fY = targetLoc.y - attackerLoc.y;
                if (fX * fX + fY * fY < fWidthSq * 1.25f)
                {
                    float fGoalX = sprequest->Goal.Location.Location.x - targetLoc.x;
                    float fGoalY = sprequest->Goal.Location.Location.y - targetLoc.y;
                    if (fWidthSq > fGoalX * fGoalX + fGoalY * fGoalY)
                        bRelent = true;
                }
            }
        }
    }
    else
    {
        bRelent = true;
    }

    if (bRelent)
    {
        const NiPoint3& attackerLoc = spattacker.pPointer->GetLocationOnActor();
        const NiPoint3& targetLoc = sptarget.pPointer->GetLocationOnActor();
        NiPoint3 kDirection(targetLoc.x - attackerLoc.x, targetLoc.y - attackerLoc.y, 0.0f);
        float fTargetWidth = FUN_140d86590(sptarget.pPointer);
        float fDistance = FUN_140d86590(spattacker.pPointer) * 1.41421354f + fTargetWidth;
        kDirection.Unitize();
        kDirection *= fDistance;
        NiPoint3 kSide(kDirection.y, -kDirection.x, 0.0f);

        NiPoint3 pathingPointA = attackerLoc + kDirection;
        NiPoint3 pathingPointB1 = attackerLoc + kSide;
        NiPoint3 pathingPointB2 = attackerLoc - kSide;

        BSPathingLocation escapePointA = DAT_1458cd038->MakePathingLocation(pathingPointA, sptarget.pPointer);
        BSPathingLocation escapePointB1 = DAT_1458cd038->MakePathingLocation(pathingPointB1, sptarget.pPointer);
        BSPathingLocation escapePointB2 = DAT_1458cd038->MakePathingLocation(pathingPointB2, sptarget.pPointer);
        BSPathingLocation endPathingLocation;

        if (!DAT_1458ceb18->CheckLineOfSightRadius(escapePointA, escapePointB1, fTargetWidth, 0, 0, false)
            && !DAT_1458ceb18->CheckLineOfSightRadius(escapePointA, escapePointB2, fTargetWidth, 0, 0, false))
        {
            fChance = 1.0f;
        }
    }

    return fChance;
}
}   // namespace f4m_1408474a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

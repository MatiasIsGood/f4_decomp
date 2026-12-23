// src/f4staging/f4blk_141180000_b_f5_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "AITimer.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x14118b300
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_14118b300 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;

// src: PDB 1.10.155 (class template BSUntypedPointerHandle: the member, the static hNull, and the default and value constructors, as their game copies 0x14000a0e0 and 0x140002aa0 have them)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(unsigned int aiVal) : iBits(aiVal) {}

    static const BSUntypedPointerHandle<iIndexBits, iAgeBits> hNull;

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle over BSUntypedPointerHandle: the default, copy, untyped and value constructors, as their game copies 0x14001ea20, 0x14001ea00, 0x14001ea10 and 0x14071f120 have them)
template <class TObject, class TUntypedHandle>
class BSPointerHandle : public TUntypedHandle
{
public:
    BSPointerHandle() : TUntypedHandle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : TUntypedHandle(ahThat) {}
    BSPointerHandle(const TUntypedHandle& ahThat) : TUntypedHandle(ahThat) {}
    BSPointerHandle(unsigned int aiVal) : TUntypedHandle(aiVal) {}
};

// src: PDB 1.10.155 (class Actor over TESObjectREFR, the size 0x490; only the base is needed here)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

extern const NiPoint3 DAT_1438487e0;  // the compared point (its three floats are the compared globals)

// src: PDB 1.10.155 (class template NiPointer: the member, the default and pointer constructors' work, the destructor, assignment from a pointer, the dereference and the conversion)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the handle manager entry: the handle bits and the counted object pointer)
struct HandleEntry
{
    uint32_t uiBits;             // age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;
};

// The handle table (src: PDB 1.10.155), read through its placeholder at its use
extern HandleEntry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface template: GetSmartPointer and its parameters)
template <class TObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        uint32_t uiHandle = aHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;   // 21 index bits
            uint32_t uiAge = uiHandle & 0x3e00000;    // 5 age bits
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<TObject*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};


// src: PDB 1.10.155 (class template CombatHandlePtrProxy: the constructor with its parameters and the members)
// A cached pointer, or the handle to look it up by when there is no cached pointer.
template <class TObject>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(TObject* apObject, BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle<21, 5>::hNull : ahObject) {}

    TObject* pObject;                                       // +00
    BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > hObject;  // +08
};

// src: PDB 1.10.155 (class template CombatHandlePtr: the constructor from the proxy with its parameter and the members)
// Holds the object of a CombatHandlePtrProxy alive while it is used.
template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<TObject>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<TObject> spObject;  // +00
    TObject* pObject;             // +08
};

template <> class BSTSmallArrayHeapAllocator<256>
{
public:
    // align(8): measured need; the function differs on both unit flag sets without it
    __declspec(align(8)) unsigned char ExtendedBuffer[0x108];   // capacity, then the heap pointer or 256 local bytes
};

template <class TObject, int iCount>
class BSTSmallArray : public BSTArray<TObject, BSTSmallArrayHeapAllocator<sizeof(TObject) * iCount> > {};

template <class TMapKey, class TMapValue>
struct BSTScatterTableDefaultKVStorage;

template <class TMapKey, class TMapValue, template <class, class> class TStorage>
struct BSTScatterTableEntry;

template <class TMapKey> struct BSTScatterTableDefaultHashPolicy {};
template <class TEntry> struct BSTScatterTableHeapAllocator {};

template <class TMapKey, class TMapValue, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int uiCount>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<TMapKey, TMapValue, TStorage> entry_type;
    typedef THashPolicy hash_policy_type;
    typedef TAllocator allocator_type;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::hash_policy_type
{
public:
    typedef typename TTraits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>, public TTraits::allocator_type
{
public:
    typename TTraits::entry_type* pTable;
};

template <class TMapKey, class TMapValue>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<TMapKey>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<TMapKey, TMapValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class TMapKey, class TMapValue, class TTable>
struct BSTHashMapTraits
{
    typedef TTable table_type;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::table_type
{
};

template <class TMapKey, class TMapValue, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TMapKey, TMapValue, TTable<TMapKey, TMapValue> > >
{
};

class CombatDelegateBase;
class CombatBehaviorTree;
// src: PDB 1.10.155 (class CombatEventSource: the members at their offsets up to the counted base size)
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;

// src: PDB 1.10.155 (class CombatController at its offsets, with GetAttacker and GetTarget)
class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorThread;
// src: PDB 1.10.155 (class CombatBehaviorController: the members at their offsets)
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

// src: PDB 1.10.155 (class CombatBehaviorStack: the members)
class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

template <class TFlags>
class CombatFlagsT
{
public:
    CombatFlagsT(TFlags aFlags) : Flags(aFlags) {}

    TFlags Flags;
};

// src: PDB 1.10.155 (class CombatBehaviorThread: the members at their offsets)
class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        size_t uiStackPosition;         // name inferred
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


// src: PDB 1.10.155 (class CombatRange: the two-float constructor, CheckDistanceSquared and the members)
class CombatRange
{
public:
    CombatRange(float afMinRange, float afMaxRange) { fMinRange = afMinRange; fMaxRange = afMaxRange; }
    bool CheckDistanceSquared(float afDistanceSquared) const { return afDistanceSquared >= fMinRange * fMinRange && afDistanceSquared <= fMaxRange * fMaxRange; }

    float fMinRange;  // +00
    float fMaxRange;  // +04
};

// src: PDB 1.10.155 (class CombatAIFormulas: CalcActiveOptimalRanges)
class CombatAIFormulas
{
public:
    static void CalcActiveOptimalRanges(Actor* apAttacker, const NiPoint3& arLocation, CombatRange& arRange);
};

// src: PDB 1.10.155 (class CombatUtilities: CalculateDistanceSquared)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatUnreachableTarget;
class UnreachableLocation;
class CombatThreat;
enum ACTOR_LOS_LOCATION : int;

// src: PDB 1.10.155 (class CombatState: CheckTargetRecentlySeen and the members at their offsets)
class CombatState
{
public:
    bool CheckTargetRecentlySeen() const;

    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargetArray;
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    ACTOR_LOS_LOCATION eTargetLOSLocation;
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
};

class CombatTrackTargetAimController;
// src: PDB 1.10.155 (class CombatBehaviorContextRangedMovement over its templated base: CheckOutOfRange and the member)
template <class TClass> class CombatBehaviorContext {};
class CombatBehaviorContextRangedMovement : public CombatBehaviorContext<CombatBehaviorContextRangedMovement>
{
public:
    bool CheckOutOfRange();

    NiPointer<CombatTrackTargetAimController> spAimController;
};

// src: PC_PDB_2019 0x14118b300
bool CombatBehaviorContextRangedMovement::CheckOutOfRange()
{
    bool bOutOfRange = true;  // the out-of-range result flag, carried through the branch to the return (the PDB lists no such local)
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
    CombatState* pCombatState = DAT_146a8c8f0->pController->pCombatController->pCombatState;  // the combat state reached through the current thread, used again after the two handle fetches (the PDB lists no such local)
    NiPoint3 targetLocation = pCombatState->bTarget360LOS ? sptarget.pObject->data.Location
                              : pCombatState->CheckTargetRecentlySeen() ? pCombatState->TargetLastSeenLocation
                                                                        : DAT_1438487e0;
    if (targetLocation != DAT_1438487e0)
    {
        CombatRange optimalRange(0.0f, 0.0f);
        CombatAIFormulas::CalcActiveOptimalRanges(spattacker.pObject, targetLocation, optimalRange);
        bOutOfRange = !optimalRange.CheckDistanceSquared(CombatUtilities::CalculateDistanceSquared(spattacker.pObject, targetLocation));
    }
    return bOutOfRange;
}
}   // namespace f4m_14118b300
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

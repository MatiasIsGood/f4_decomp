// src/f4staging/f4blk_1410f0000_8_o2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>
#include <DirectXMath.h>
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "AITimer.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"

// @f4 0x1410f8d50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1410f8d50 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;

namespace Private
{
template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

// The engine's 16-byte aligned point (the shared header's copy lacks the alignment and the vector members).
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
    explicit NiPoint3A(DirectX::FXMVECTOR aValue) { _mm_store_ps(&x, aValue); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }
};
}
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    uint32_t iBits;
};

typedef BSUntypedPointerHandle<21, 5> ActorHandleBase;

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    // The release ~NiPointer does; called by hand so that no local needs an unwind entry.
    void Release()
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

class Actor : public TESObjectREFR
{
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afAngle) const throw();
    bool IsMovementAnimationDriven() const throw();
    float GetRadius() const throw();
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T, ActorHandleBase>& ahHandle, NiPointer<T>& aspObject) throw()
    {
        enum
        {
            INDEX_MASK = ActorHandleBase::INDEX_MASK,
            AGE_MASK = ActorHandleBase::AGE_MASK,
            IN_USE_BIT = ActorHandleBase::IN_USE_BIT
        };
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & INDEX_MASK;
            uint32_t uiAge = uiHandle & AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & IN_USE_BIT) || (rEntry.uiBits & AGE_MASK) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const BSPointerHandle<Actor, ActorHandleBase> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T, ActorHandleBase> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                                  // +00
    BSPointerHandle<T, ActorHandleBase> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used.
template <class T>
class CombatHandlePtr
{
public:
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

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    T Flags;
};

namespace Private
{
// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const
    {
        return (uiCapacity & 0x80000000) ? (void*)kData.cLocalBuffer : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // inline element storage used when the capacity flag is set
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};
}

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    Private::BSTHashMap<unsigned, Private::BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;


// Only the member this function reads is named; its meaning is unknown.
class CombatState
{
public:
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint16_t uiUnknown20;  // meaning unknown
    bool bUnknown22;       // meaning unknown; a fallback is only tried while it is set
};

// Only the ranges are named; the rest is padding to their offsets.
class CombatInventory
{
public:
    char cUnknown000[0x1b0];  // members not needed here
    float fMaxRange;          // +1B0
    float fOptimalMinRange;   // +1B4
};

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

    bool CheckStraightPath(NiPoint3& arDestination, float afSpeed, float afRadius, CombatFlagsT<int> aFlags) const throw();

    class CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    Private::BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    Private::BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> CurrentThreadStack;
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
    Private::BSTSmallArray<Private::BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;

    void Ascend() throw();
    void SetFailed(bool abFailed) throw();

};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatObject : public NiRefObject
{
public:
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(class BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(class BGSLoadGameBuffer* apBuffer);
};

class CombatPath : public CombatObject
{
public:
    enum SPEED  // value names are guesses
    {
        SPEED_WALK,
        SPEED_RUN,
        SPEED_SPRINT
    };
    enum DIRECTION
    {
        DIRECTION_FORWARD,
        DIRECTION_BACKWARD
    };

    virtual void Update();
    virtual void Queue();
    virtual void Start() throw();

    static float CalculateSpeed(Actor* apActor, SPEED aeSpeed, DIRECTION aeDirection) throw();
};

class CombatPathUtilities
{
public:
    static CombatPath* CreateStraightPath(Actor* apActor, const NiPoint3& arDestination, float afRadius, CombatFlagsT<__int64> aFlags) throw();
};

class CombatUtilities
{
public:
    static bool IsActorMovingAway(Actor* apActor, Actor* apTarget) throw();
};

void FUN_140863fb0(NiPointer<CombatPath>* apThis, CombatPath* apObject) throw();
extern const float DAT_145ad8fc8;  // 1 degree
extern const float DAT_142c5617c;  // 120
extern const float DAT_145ad8fe4;  // 60 degrees
extern const float DAT_14371e860;  // smallest radius for the path check
extern const float DAT_142d79a04;
extern const float DAT_145ac7a08;  // the current AI time

float FUN_14010d960(NiPoint3* apThis) throw();  // NiPoint3::UnitizeGetLength

class CombatAIFormulas
{
public:
    static float CalcFallbackDistance(Actor* apActor) throw();
};

class CombatBehaviorAction
{
};

class CombatBehaviorFallback : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;  // +00
    AITimer CheckPathTimer;        // +08
    AITimer WaitTimer;             // +10
};

inline NiPoint3 Sub(const NiPoint3& a, const NiPoint3& b) { NiPoint3 r; float fx = a.x - b.x; float fy = a.y - b.y; if (fx) r.x = fx; else r.x = fx; float az = a.z; r.y = fy; r.z = az - b.z; return r; }

// src: PC_PDB_2019 0x1410f8d50
void CombatBehaviorFallback::Enter()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
    if (sptarget.pPointer->IsPointInAimCone(spattacker.pPointer->data.Location, DAT_142c5617c * DAT_145ad8fc8)
        && !CombatUtilities::IsActorMovingAway(sptarget.pPointer, spattacker.pPointer)
        && !spattacker.pPointer->IsMovementAnimationDriven()
        && DAT_146a8c8f0->pController->pCombatController->pCombatState->bUnknown22
        && spattacker.pPointer->IsPointInAimCone(sptarget.pPointer->data.Location, DAT_145ad8fe4))
    {
        const NiPoint3& rAttackerLoc = spattacker.pPointer->data.Location;
        const NiPoint3& rTargetLoc = sptarget.pPointer->data.Location;
        NiPoint3 vec = Sub(rAttackerLoc, rTargetLoc);
        CombatBehaviorThread* __restrict pThread = DAT_146a8c8f0;
        CombatBehaviorController* __restrict pBehavior = pThread->pController;
        CombatController* __restrict pCombatController = pBehavior->pCombatController;
        float fRange = pCombatController->pCombatInventory->fOptimalMinRange;
        float fDistance = CombatAIFormulas::CalcFallbackDistance(spattacker.pPointer) + fRange - FUN_14010d960(&vec);
        if (fDistance > 0.0f)
        {
            NiPoint3 destination = vec * fDistance + rAttackerLoc;
            float fMinRadius = DAT_14371e860;
            float fRadius = spattacker.pPointer->GetRadius();
            if (!(fRadius > fMinRadius))
                fRadius = fMinRadius;
            float fSpeed = CombatPath::CalculateSpeed(spattacker.pPointer, CombatPath::SPEED_SPRINT, CombatPath::DIRECTION_BACKWARD);
            if (pCombatController->CheckStraightPath(destination, fSpeed, fRadius, 1))
            {
                FUN_140863fb0(&spPath, CombatPathUtilities::CreateStraightPath(spattacker.pPointer, destination, DAT_142d79a04, 2));
                spPath->Start();
                AITimer& rTimer = this ? CheckPathTimer : CheckPathTimer;
                rTimer.fStartTime = DAT_145ac7a08;
                rTimer.fTargetTime = 0.5f;
            }
        }
    }
    if (!spPath)
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    sptarget.spPointer.Release();
    spattacker.spPointer.Release();
}
}   // namespace f4m_1410f8d50
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

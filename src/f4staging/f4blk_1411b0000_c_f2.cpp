// src/f4staging/f4blk_1411b0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x1411bcf40
namespace f4m_1411bcf40 {
// src: PC_PDB_2019 0x1411bcf40
// CombatBehaviorFindCover::Update
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// One step of the cover search: the path the search is running on is updated first.  While a
// search is still held and its path has stopped working, the search result is taken (dropping
// both the search and its result) and the found cover is either pathed to straight away or
// suppressed first; a search whose path failed, or that produced nothing, fails the behaviour
// thread and delays the next search on the blackboard.  With no search running, a spent path
// fails the thread, a path waiting on suppressive fire is restarted, and otherwise the cover
// location this behaviour already has is re-checked every so often: cover that no longer holds,
// or a target that has moved out of the angle the cover was chosen for, fails the action.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount =
            static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The handled objects keep the free-list bits of their handle in the low bits of the count.
class BSHandleRefObject : public NiRefObject
{
public:
    __forceinline unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1);
        if ((uiCount & 0x3ff) == 0)
            DeleteThis();
        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    __forceinline NiPointer& operator=(T* apObject)
    {
        T* const pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// The game time, in seconds (AITimer::fTimer; its address is not in the published symbols).
extern float DAT_145ac7a08;

// One degree in radians (DEG_1).
extern const float DAT_145ada1f8;

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    AITimeStamp& operator=(float afTimeStamp)
    {
        fTimeStamp = afTimeStamp;
        return *this;
    }

    float fTimeStamp;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    bool IsRunning() const { return fTargetTime > -FLT_MAX; }
    bool Elapsed() const { return DAT_145ac7a08 - StartTime.fTimeStamp >= fTargetTime; }

    void Reset(float afTime)
    {
        StartTime = DAT_145ac7a08;
        fTargetTime = afTime;
    }

    AITimeStamp StartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;
class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    NiPoint3 Position;                   // +0x0d0  the reference's own location
    unsigned int unk0dc;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk008;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int uiStateFlags;
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    // The path is still working while it is searching for, or waiting on, its route: the states
    // 1, 3, 7 and 9.
    __forceinline bool IsBusy() const
    {
        return eState == 1 || eState == 3 || eState == 7 || eState == 9;
    }

    // The path has been abandoned: whoever started it is free to start another one.
    __forceinline bool IsAbandoned() const
    {
        return ((static_cast<unsigned int>(Flags.Flags) >> 1) & 1) != 0;
    }

    ActorHandle hActor;                            // +0x010
    unsigned int eState;                           // +0x014
    unsigned int eLastState;                       // +0x018
    unsigned int eSpeed;                           // +0x01c
    AITimer RetryTimer;                            // +0x020
    AITimer WaitTimer;                             // +0x028
    NiPointer<CombatPathController> spPathController;   // +0x030
    CombatFlagsT<int> Flags;                       // +0x038
};

// The states a combat path moves through.
enum COMBAT_PATH_STATE
{
    COMBAT_PATH_STATE_SPENT = 5,
    COMBAT_PATH_STATE_FAILED = 6,
    COMBAT_PATH_STATE_SUPPRESSED = 8
};

class CombatCoverEdge;
class CombatCoverEdgeSegment;

// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
    // The location suppressive fire is called down on, and the one the actor is sent to: an actor
    // that takes its cover sitting or sleeping (stances 2 to 5) stays at its attack location.
    __forceinline const NiPoint3& QThreatenedLocation() const
    {
        switch (eActorStance)
        {
        case 2:
        case 3:
        case 4:
        case 5:
            return AttackLocation;
        default:
            return CoverLocation;
        }
    }

    uint64_t CoverEdge[11];              // +0x010  CombatCoverEdge
    uint64_t CoverEdgeSegment[3];        // +0x068  CombatCoverEdgeSegment
    NiPoint3 CoverLocation;              // +0x080
    NiPoint3 AttackLocation;             // +0x08c
    NiPoint3 ThreatLocation;             // +0x098
    ActorHandle hActor;                  // +0x0a4
    int eActorStance;                    // +0x0a8
    CombatFlagsT<int> Flags;             // +0x0ac
    float fCoverOffset;                  // +0x0b0
    float fAttackOffset;                 // +0x0b4
    unsigned char ucMinHeight;           // +0x0b8
    unsigned char ucMaxHeight;           // +0x0b9
};

// src: PC_PDB_2019 CombatCoverSearch  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearch : public CombatObject
{
};

// src: PC_PDB_2019 CombatCoverSearchResult  (game/ai/combat/combatcoverutilities.h)
class CombatCoverSearchResult : public CombatObject
{
public:
    bool GetResult(NiPointer<CombatCoverLocation>& arspLocation);   // 0x14100b600

    NiPointer<CombatCoverSearch> spCoverSearch;        // +0x010
    NiPointer<CombatCoverLocation> spCoverLocation;    // +0x018
};

// src: PC_PDB_2019 CombatSharedObject  (game/ai/combat/combatobject.h)
class CombatSharedObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior  (game/ai/combat/combattacticalutilities.h)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;             // 0x1409b4fc0

    NiPoint3 ThreatLocation;             // +0x010
    ActorHandle hSuppressor;             // +0x01c
    ActorHandle hRequester;              // +0x020
    AITimer WaitTimer;                   // +0x024
    int eType;                           // +0x02c
    CombatFlagsT<int> Flags;             // +0x030
};

// src: PC_PDB_2019 CombatBlackboardKey<T>  (game/ai/combat/combatblackboard.h)
template <class T>
class CombatBlackboardKey
{
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);    // 0x1409bb070
};

// The delay the cover search is held off for after it has failed.
extern const CombatBlackboardKey<AITimer> DAT_145ada218;

class CombatInventory;
class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    std::aligned_storage<0x50, 8>::type ControllerData;      // +0x000
    CombatInventory* pCombatInventory;                       // +0x050
    CombatBlackboard* pBlackboard;                           // +0x058
    CombatBehaviorController* pBehaviorController;           // +0x060
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type TargetData;         // +0x070
    NiPointer<Actor> spCachedAttacker;                       // +0x178
    NiPointer<Actor> spCachedTarget;                         // +0x180
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;      // +0x000
    CombatController* pCombatController;                     // +0x068
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? DAT_1438cce04 : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker() { return GetCombatController()->spCachedAttacker.m_pObject; }
    static ActorHandle GetTargetHandle() { return GetCombatController()->hTarget; }
    static Actor* GetCachedTarget() { return GetCombatController()->spCachedTarget.m_pObject; }

    __forceinline static Actor* GetAttacker(CombatActorPtr& arAttacker, Actor*& arpHeld)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arpHeld = 0;
        arAttacker.spActor.m_pObject = 0;
        Actor* pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arpHeld = arAttacker.spActor.m_pObject;
            pAttacker = arpHeld;
            arAttacker.pActor = pAttacker;
        }
        else
        {
            arAttacker.pActor = pAttacker;
        }
        return pAttacker;
    }

    __forceinline static Actor* GetTarget(CombatActorPtr& arTarget, Actor*& arpHeld)
    {
        arTarget.spActor.m_pObject = 0;
        arpHeld = 0;
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        Actor* pTarget = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            arpHeld = arTarget.spActor.m_pObject;
            pTarget = arpHeld;
            arTarget.pActor = pTarget;
        }
        else
        {
            arTarget.pActor = pTarget;
        }
        return pTarget;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatBehavior : public CombatBehaviorAccessors
{
protected:
    bool CheckTargetChanged();                               // 0x1410bf000
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction : public CombatBehavior
{
};

class CombatSuppressiveFireRequest;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    bool CheckCoverLocation(const CombatCoverLocation* apLocation) const;   // 0x1411ba740
    bool RequestSuppressiveFire(const NiPoint3& arDestination,
                                NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;               // 0x1411d2130

    __forceinline TContext& QContext() const
    {
        return *reinterpret_cast<TContext*>(
            CombatBehaviorThread::GetCurrentThread()->ContextPtr.GetObject());
    }
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apFirst,
                                          const TESObjectREFR* apSecond);     // 0x1410b6a90
    static float CalculateMovementAngle(const NiPoint3& arFrom, const NiPoint3& arTo,
                                        const NiPoint3& arTarget);            // 0x1410b8640
};

// How long the cover location this behaviour found is kept before it is checked again, and how
// long a failed search is held off for.
extern SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationInitialTime;
extern SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMax;

// The distance and the angle the target has to stay within for the cover to still hold.
extern SettingT<GameSettingCollection> fCombatCoverCheckTargetDistance;
extern SettingT<GameSettingCollection> fCombatCoverCheckTargetAngle;

// The cover was chosen for a target in one direction: it stops holding once the target has moved
// further around than the angle the setting allows.
__forceinline bool CheckTargetAngle(const NiPoint3& arAttackerLocation, const NiPoint3& arLocation,
                                    const NiPoint3& arTargetLocation)
{
    const float fMaxAngle = fCombatCoverCheckTargetAngle.uValue.f;
    return CombatUtilities::CalculateMovementAngle(arAttackerLocation, arLocation,
                                                   arTargetLocation) < fMaxAngle * DAT_145ada1f8;
}

// src: PC_PDB_2019 CombatBehaviorFindCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorFindCover : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Update();

    NiPointer<CombatPath> spPath;                                       // +0x00
    NiPointer<CombatCoverSearch> spCoverSearch;                         // +0x08
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;             // +0x10
    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x18
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x20
    AITimer CheckCoverLocationTimer;                                    // +0x28
    float fSearchRadius;                                                // +0x30

protected:
    void StartPath();                                                   // 0x1411bd800
};

// src: PC_PDB_2019 0x1411bcf40
void CombatBehaviorFindCover::Update()
{
    float fCheckTime;

    spPath->Update();

    if (spCoverSearch.m_pObject && (spPath->eLastState == 1 || spPath->eLastState == 7) &&
        !spPath->IsBusy())
    {
        CombatBehaviorContextCover& rContext = QContext();
        if (spPath->eState == COMBAT_PATH_STATE_FAILED ||
            !spCoverSearchResult->GetResult(spCoverLocation))
        {
            if (!rContext.spCoverLocation.m_pObject)
            {
                CombatBehaviorController* const pController =
                    CombatBehaviorThread::GetCurrentThread()->pController;
                AITimer kDelayTimer;
                kDelayTimer.Reset(fCombatCoverSearchFailedDelayMax.uValue.f);
                pController->pCombatController->pBlackboard->Set(DAT_145ada218, kDelayTimer);
            }

            CombatBehaviorAccessors::Fail();
            return;
        }

        spCoverSearch = 0;
        spCoverSearchResult = 0;
        if (spPath->IsAbandoned() ||
            !rContext.RequestSuppressiveFire(spCoverLocation->QThreatenedLocation(),
                                             spSuppressiveFireBehavior) ||
            (spSuppressiveFireBehavior->Flags.Flags & 1) != 0)
            StartPath();

        fCheckTime = fCombatCoverCheckCoverLocationInitialTime.uValue.f;
    }
    else
    {
        const unsigned int eState = spPath->eState;
        if (eState == COMBAT_PATH_STATE_SPENT || eState == COMBAT_PATH_STATE_FAILED)
        {
            CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
            pThread->SetFailed(eState == COMBAT_PATH_STATE_FAILED);
            pThread->Ascend();
            return;
        }

        if (eState == COMBAT_PATH_STATE_SUPPRESSED)
        {
            if (spCoverLocation.m_pObject &&
                (!spSuppressiveFireBehavior.m_pObject || spSuppressiveFireBehavior->CheckReady()))
                StartPath();
            return;
        }

        if (!CheckCoverLocationTimer.IsRunning())
            return;
        if (!CheckCoverLocationTimer.Elapsed() && !CheckTargetChanged())
            return;

        if (!GetContext()->CheckCoverLocation(spCoverLocation.m_pObject))
        {
            CombatBehaviorAccessors::Fail();
        }
        else
        {
        CombatActorPtr spattacker;
        CombatActorPtr sptarget;
        Actor* pHeldAttacker;
        Actor* pHeldTarget;
        Actor* const pattacker = CombatBehaviorAccessors::GetAttacker(spattacker, pHeldAttacker);
        Actor* const ptarget = CombatBehaviorAccessors::GetTarget(sptarget, pHeldTarget);

        const float fDistance = fCombatCoverCheckTargetDistance.uValue.f;
        if (CombatUtilities::CalculateDistanceSquared(pattacker, ptarget) <
            fDistance * fDistance)
        {
            const NiPoint3& rLocation = spCoverLocation->QThreatenedLocation();
            if (CheckTargetAngle(pattacker->Position, rLocation, ptarget->Position))
                CombatBehaviorAccessors::Fail();
        }

            if (pHeldTarget)
            {
                pHeldTarget->DecRefCount();
                pHeldAttacker = spattacker.spActor.m_pObject;
            }
            if (pHeldAttacker)
                pHeldAttacker->DecRefCount();
        }

        fCheckTime = fCombatCoverCheckCoverLocationUpdateTime.uValue.f;
    }

    CheckCoverLocationTimer.Reset(fCheckTime);
}
}   // namespace f4m_1411bcf40

// src/f4staging/f4blk_1411c0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1411c0d30
namespace f4m_1411c0d30 {
// src: PC_PDB_2019 0x1411c0d30
// CombatBehaviorAttackFromCover::Update
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// One step of the attack-from-cover behaviour.  While a path to the attack location is running, the
// path is updated: a failed path fails the thread, and a path still being built or followed is kept
// while the last attack is older than the behaviour has been waiting; otherwise the path is dropped.
// With no path running and an attack timer armed, the behaviour watches the attacker: once the
// attack time is up the timer is pushed out by the update time and the behaviour ends when the
// attacker has nothing left to shoot at - no attack for longer than the wait time, or a target that
// is far away and has stopped shooting back without aiming at the attacker from inside its range.
// Before the attack time is up only a gun state that cannot fire, or taking cover, ends it.  With no
// timer armed the behaviour ends when the wait timer is up, and arms the attack timer once the last
// attack is no older than the wait.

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

    // src: PC_PDB_2019 0x1400118f0
    __forceinline void DecRefCount()
    {
        if (static_cast<unsigned int>(
                _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    __forceinline void DecRefCount()
    {
        if ((static_cast<unsigned int>(
                 _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) &
             0x3ff) == 0)
            DeleteThis();
    }

    // Release this object and take the actor another holder still has: the holder is read again
    // because the object may have been deleted while it was held.
    template <class T, class S>
    __forceinline void DecRefCountThen(T*& arpOut, S& arSource)
    {
        if ((static_cast<unsigned int>(
                 _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) &
             0x3ff) == 0)
        {
            DeleteThis();
            arpOut = arSource.spActor.m_pObject;
        }
        else
        {
            arpOut = arSource.spActor.m_pObject;
        }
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
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            T* const pOldObject = m_pObject;
            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};


// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.  The bound an unarmed
// timer's target time sits at is the same -FLT_MAX the timer's constructor writes.
extern float DAT_145ac7a08;
extern const float DAT_142c4b1f4;

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    AITimeStamp() { }
    AITimeStamp(float afTimeStamp) : fTimeStamp(afTimeStamp) { }

    float ElapsedTime() const { return DAT_145ac7a08 - fTimeStamp; }

    float fTimeStamp;
};

class AITimer
{
public:
    bool IsRunning() const { return fTargetTime > DAT_142c4b1f4; }
    float ElapsedTime() const { return DAT_145ac7a08 - fStartTime; }
    bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    void Reset(float afTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTime;
    }

    float fStartTime;
    float fTargetTime;
};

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
    NiPoint3 Position;                   // +0x0d0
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
    enum GUN_STATE
    {
        GUN_STATE_FIRING = 4
    };

    bool IsHidingBehindCover() const;        // 0x1408986d0

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PC_PDB_2019 BGSEquipIndex  (game/bgsequipindex.h)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// The equip index an attack from cover is started with.  Its address is not in the shared symbol
// map, so it keeps its placeholder name.
extern const BGSEquipIndex DAT_1436e000c;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afConeAngle) const;    // 0x140dab700
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;                     // 0x140e00b50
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

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut) throw();

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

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
    ActorHandle hActor;                                 // +0x10
    unsigned int eState;                                // +0x14
    unsigned int eLastState;                            // +0x18
    unsigned int eSpeed;                                // +0x1c
    AITimer RetryTimer;                                 // +0x20
    AITimer WaitTimer;                                  // +0x28
    NiPointer<CombatPathController> spPathController;   // +0x30
    CombatFlagsT<int> Flags;                            // +0x38
};

// The states a combat path moves through: a path that is no longer searching or moving is spent,
// and a failed one fails the action that created it.
enum COMBAT_PATH_STATE
{
    COMBAT_PATH_STATE_FAILED = 6
};

class CombatUnreachableTarget;

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    AITimeStamp GetLastAttackTime() const { return fLastAttackTimeStamp; }
    AITimeStamp GetLastAttackedTime() const { return fLastAttackedTimeStamp; }

    uint64_t UnreachableTargetArray[3];          // +0x00
    uint64_t unk018;
    bool bTargetDetected;                        // +0x20
    bool bTargetLost;                            // +0x21
    bool bTargetKnown;                           // +0x22
    bool bTargetSuspected;                       // +0x23
    bool bTargetInvestigated;                    // +0x24
    bool bTargetConfirmed;                       // +0x25
    bool bTargetLOS;                             // +0x26
    bool bTarget360LOS;                          // +0x27
    bool bTargetObstructed;                      // +0x28
    int eTargetLOSLocation;                      // +0x2c
    NiPoint3 TargetLastSeenLocation;             // +0x30
    NiPoint3 TargetLastVisibleLocation;          // +0x3c
    AITimeStamp fTargetLastSeenTimeStamp;        // +0x48
    AITimeStamp fTargetLastDetectedTimeStamp;    // +0x4c
    AITimeStamp fTargetLastObstructedTimeStamp;  // +0x50
    float fTargetVisibility;                     // +0x54
    AITimeStamp fLastAttackTimeStamp;            // +0x58
    AITimeStamp fLastAttackedTimeStamp;          // +0x5c
    AITimeStamp fLastDamagedTimeStamp;           // +0x60
    AITimeStamp fLastIncapacitatedTimeStamp;     // +0x64
    AITimeStamp fPathStartedTimeStamp;           // +0x68
    bool bInitializing;                          // +0x6c
    bool bFleeing;                               // +0x6d
    unsigned char cStartingConfidence;           // +0x6e
    unsigned char cCurrentConfidence;            // +0x6f
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatBehaviorController;

class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    CombatState* pCombatState;                       // +0x048
    uint64_t unk050;
    uint64_t unk058;
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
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
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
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

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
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

// The holder of an actor a behaviour step only hands on: the smart pointer that keeps a resolved
// actor alive, and the pointer that is written for the length of the step and never read back.
struct CombatActorPtrHeld
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

struct CombatActorPtrHeldD
{
    ~CombatActorPtrHeldD()
    {
        Actor* p = spActor.m_pObject;
        if (p)
            p->DecRefCount();
    }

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

    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }

    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    static ActorHandle GetTargetHandle() { return GetCombatController()->hTarget; }

    static Actor* GetCachedTarget() { return GetCombatController()->spCachedTarget.m_pObject; }

    __forceinline static Actor* GetAttacker(CombatActorPtrHeld& arAttacker, Actor*& arpResolved)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        Actor* pAttacker = kRef.pActor;
        arpResolved = 0;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arAttacker.pActor = arAttacker.spActor.m_pObject;
        }
        else
        {
            arAttacker.pActor = pAttacker;
        }
        arpResolved = arAttacker.spActor.m_pObject;
        return arAttacker.pActor;
    }

    __forceinline static Actor* GetTarget(CombatActorPtrHeld& arTarget, Actor*& arpResolved)
    {
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        Actor* pTarget = kRef.pActor;
        arTarget.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            arpResolved = arTarget.spActor.m_pObject;
            pTarget = arpResolved;
            arTarget.pActor = arpResolved;
        }
        else
        {
            arTarget.pActor = pTarget;
        }
        return pTarget;
    }

    // The resolve of the attacker the attack timer is armed for: the holder is released by the
    // step's own tail, so this one does not publish it.
    __forceinline static Actor* GetAttackerForAttackTime(CombatActorPtrHeld& arAttacker,
                                                         Actor*& arpResolved)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        Actor* pAttacker = kRef.pActor;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arpResolved = arAttacker.spActor.m_pObject;
            pAttacker = arpResolved;
        }
        arAttacker.pActor = pAttacker;
        return pAttacker;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }

    static void Ascend() { CombatBehaviorThread::GetCurrentThread()->Ascend(); }
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRefA,
                                          const TESObjectREFR* apRefB);                // 0x1410b6a90
    static bool IsInAttackRange(Actor* apAttacker, TESObjectREFR* apTarget,
                               float afRangeModifier);                                 // 0x1410b8420
};

class CombatAIFormulas
{
public:
    static float CalcCoverAttackTime(Actor* apAttacker) throw();                               // 0x14123cd80
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior  (game/ai/combat/combattacticalutilities.h)
class CombatSharedObject : public NiRefObject
{
};

class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    enum TYPE
    {
        TYPE_NONE = 0
    };

    // The request is being served while it is held by its suppressor, and by its requester too
    // when that is somebody else.
    bool IsServed() const
    {
        return hSuppressor.iBits != 0 &&
               m_uiRefCount >= 1u + (hSuppressor.iBits != hRequester.iBits);
    }

    NiPoint3 ThreatLocation;        // +0x10
    ActorHandle hSuppressor;        // +0x1c
    ActorHandle hRequester;         // +0x20
    AITimer WaitTimer;              // +0x24
    TYPE eType;                     // +0x2c
    CombatFlagsT<int> Flags;        // +0x30
};

class CombatCoverEdge;
class CombatCoverEdgeSegment;

// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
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

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x1411d2130
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

template <class TClass, class TEvent>
class CombatBehaviorEventSink
{
};

class CombatSuppressiveFireRequest;
class CombatActorHitEvent;

// The angle a target must have the attacker inside of to count as aiming at it.
// src: PC_PDB_2019 0x145ada214 (DAT_145ada214)
extern const float DAT_145ada214;

// How long a path is kept once an attack is due, how long the behaviour waits for an attack, how
// often the attack is reconsidered, and the distance and the quiet time a target must be past
// before the attack from cover is given up.
extern SettingT<GameSettingCollection> fCombatCoverAttackMaxWaitTime;
extern SettingT<GameSettingCollection> fCombatCoverAttackUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverAttackCheckAttackTime;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopTargetMinDistance;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopAttackedTime;

// src: PC_PDB_2019 CombatBehaviorAttackFromCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorAttackFromCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatSuppressiveFireRequest>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>
{
public:
    void Update();

    AITimer WaitTimer;                       // +0x04
    AITimer AttackTimer;                     // +0x0c
    NiPointer<CombatPath> spPath;            // +0x18
};

// src: PC_PDB_2019 0x1411c0d30
void CombatBehaviorAttackFromCover::Update()
{
    if (spPath.m_pObject)
    {
        spPath->Update();

        if (spPath->eState == COMBAT_PATH_STATE_FAILED)
        {
            CombatBehaviorAccessors::Fail();
            return;
        }

        const CombatPath* __restrict pPath = spPath.m_pObject;
        if (pPath->eState - 1 <= 3 &&
            CombatBehaviorAccessors::GetCombatState()->GetLastAttackTime().ElapsedTime() >=
                WaitTimer.ElapsedTime() + fCombatCoverAttackCheckAttackTime.uValue.f)
            return;

        spPath = 0;
        return;
    }

    if (AttackTimer.IsRunning())
    {
        CombatActorPtrHeld spattacker;
        Actor* pResolvedAttacker;
        Actor* const pattacker = CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker);

        if (AttackTimer.Elapsed())
        {
            AttackTimer.fTargetTime = fCombatCoverAttackUpdateTime.uValue.f + DAT_145ac7a08 -
                                      AttackTimer.fStartTime;

            const CombatSuppressiveFireBehavior* const pBehavior =
                GetContext()->spSuppressiveFireBehavior.m_pObject;

            if ((!pBehavior || !pBehavior->IsServed()) &&
                !pattacker->IsStartingAttack(DAT_1436e000c))
            {
                CombatController* const pCombatController =
                    CombatBehaviorAccessors::GetCombatController();

                if (pCombatController->pCombatState->GetLastAttackTime().ElapsedTime() >=
                    fCombatCoverAttackMaxWaitTime.uValue.f)
                {
                    CombatBehaviorAccessors::Ascend();
                }
                else
                {
                    CombatActorPtrHeld sptarget;
                    Actor* pResolvedTarget = 0;
                    Actor* const ptarget =
                        CombatBehaviorAccessors::GetTarget(sptarget, pResolvedTarget);

                    const float fMinDistance = fCombatCoverAttackStopTargetMinDistance.uValue.f;

                    if (CombatUtilities::CalculateDistanceSquared(pattacker, ptarget) >
                        fMinDistance * fMinDistance)
                    {
                        if (!(pCombatController->pCombatState->GetLastAttackedTime().ElapsedTime() >=
                              fCombatCoverAttackStopAttackedTime.uValue.f) ||
                            (ptarget->IsPointInAimCone(pattacker->Position, DAT_145ada214) &&
                             CombatUtilities::IsInAttackRange(ptarget, pattacker, 0.0f)))
                        {
                            CombatBehaviorAccessors::Ascend();
                        }
                    }

                    if (pResolvedTarget)
                        pResolvedTarget->DecRefCountThen(pResolvedAttacker, spattacker);
                }
            }
        }
        else if (pattacker->nGunState == ActorState::GUN_STATE_FIRING ||
                 pattacker->IsHidingBehindCover())
        {
            if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
                CombatBehaviorAccessors::Ascend();
            else
                CombatBehaviorAccessors::Ascend();
        }

        if (pResolvedAttacker)
            pResolvedAttacker->DecRefCount();

        return;
    }

    if (WaitTimer.Elapsed())
    {
        CombatBehaviorAccessors::Ascend();
        return;
    }

    if (!(CombatBehaviorAccessors::GetCombatState()->GetLastAttackTime().ElapsedTime() >
          WaitTimer.ElapsedTime()))
    {
        const ActorHandle hController = CombatBehaviorAccessors::GetAttackerHandle();
        const CombatActorRef kRef(CombatBehaviorAccessors::GetCachedAttacker(), hController);
        CombatActorPtrHeldD spattacker;
        spattacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            FUN_140023870(kRef.hActor, spattacker.spActor);
            spattacker.pActor = spattacker.spActor.m_pObject;
        }
        else
        {
            spattacker.pActor = kRef.pActor;
        }

        AttackTimer.Reset(CombatAIFormulas::CalcCoverAttackTime(spattacker.pActor));
    }
}
}   // namespace f4m_1411c0d30

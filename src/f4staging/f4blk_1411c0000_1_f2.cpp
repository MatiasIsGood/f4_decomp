// src/f4staging/f4blk_1411c0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1411c13b0
namespace f4m_1411c13b0 {
// src: PC_PDB_2019 0x1411c13b0
// CombatBehaviorAttackFromCover::ProcessEvent
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// The attacker was hit while attacking from cover.  Only an actor that is actually firing or
// reloading reacts: once its attack has run, or it has already waited out most of its attack wait
// time, it may decide to stop attacking.  If it does, it either blind fires once more (and pushes
// the attack out by a random time) or lets whichever timer is still running expire now.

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
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    __forceinline unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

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

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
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
    uint64_t unk0d0;
    uint64_t unk0d8;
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

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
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

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder name
// the pack resolves by address: the resolve only reads the handle it is given and writes the smart
// pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, and the target time that means "not
// running" (-FLT_MAX), are static members of AITimer; their addresses are not in the shared symbol
// map, so they keep their placeholder names.
extern const float DAT_145ac7a08;
extern const float DAT_142c4b1f4;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        const float fCurrentTime = DAT_145ac7a08;
        fTargetTime = afTargetTime;
        fStartTime = fCurrentTime;
    }

    void Expire() { fTargetTime = -1.0f; }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float fTimeStamp;
};

class CombatInventory;
class CombatState;
class CombatGroup;
class CombatBlackboard;
class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    CombatGroup* pCombatGroup;                       // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    uint64_t unk078[31];                             // +0x078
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

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : iFlags(aFlags) { }

    T iFlags;
};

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

// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    struct Data
    {
        Data(unsigned int auiData) { uiData = auiData; }

        union
        {
            float fData;
            int iData;
            volatile unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 CombatAnimation  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_BlindFire = 0x16
    };

    // src: PC_PDB_2019 0x140ffa0d0
    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aActionData);
};

// src: PC_PDB_2019 CombatAIFormulas  (game/ai/combat/combataiformulas.h)
class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x14123ba30
    static float Interpolate(float afValue, float afOutputRangeMin, float afOutputRangeMax);

    // src: PC_PDB_2019 0x14123cdf0
    static float CalcCoverAttackStopChance(Actor* apAttacker);
};

// src: PC_PDB_2019 BSRandom  (bscore/bsrandom.h)
namespace BSRandom
{
    float Float(float afMin, float afMax);      // 0x141b12e50
    float Float0To1();                          // 0x141b12ec0
}

class CombatCoverLocation;
class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    bool CanBlindFire() const;                                         // 0x1411bb680

    NiPointer<CombatCoverLocation> spCoverLocation;                    // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                               // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                        // +0x20
    bool bAttackLocationThreatened;                                    // +0x21
    bool bAttackLocationInvalid;                                       // +0x22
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

class CombatPath;
class CombatSuppressiveFireRequest;

// src: PC_PDB_2019 CombatActorHitEvent  (game/ai/combat/combatevents.h)
template <class T>
class CombatEventT
{
};

class CombatActorHitEvent : public CombatEventT<CombatActorHitEvent>
{
public:
    Actor* pAttacker;
    Actor* pTarget;
};

// How far into its wait the actor must be before it reconsiders attacking, the chance band for one
// more blind fire, and the time band the attack is pushed out by.
extern SettingT<GameSettingCollection> fCombatCoverAttackStopWaitTimePercent;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMin;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMax;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMin;
extern SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMax;

// src: PC_PDB_2019 CombatBehaviorAttackFromCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorAttackFromCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatSuppressiveFireRequest>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>
{
public:
    void ProcessEvent(const CombatActorHitEvent&);

    AITimer WaitTimer;                       // +0x04
    AITimer AttackTimer;                     // +0x0c
    NiPointer<CombatPath> spPath;            // +0x18
};

// src: PC_PDB_2019 0x1411c13b0
void CombatBehaviorAttackFromCover::ProcessEvent(const CombatActorHitEvent&)
{
    CombatBehaviorController* const pController =
        CombatBehaviorThread::GetCurrentThread()->pController;
    CombatActorPtr spattacker;
    CombatController* const pCombatController = pController->pCombatController;
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? DAT_1438cce04 : hContext;
    Actor* pHeldAttacker = 0;
    Actor* pAttacker = kRef.pActor;
    spattacker.spActor.m_pObject = 0;
    if (kRef.hActor.iBits)
    {
        FUN_140023870(kRef.hActor, spattacker.spActor);
        pHeldAttacker = spattacker.spActor.m_pObject;
        pAttacker = pHeldAttacker;
        spattacker.pActor = pAttacker;
    }
    else
    {
        spattacker.pActor = pAttacker;
    }

    // Only an actor that is firing or reloading reacts to being hit.
    if (pAttacker->nGunState == 6 || pAttacker->nGunState == 8)
    {
        const float fNotRunning = DAT_142c4b1f4;
        if (AttackTimer.fTargetTime > fNotRunning
            || (WaitTimer.fTargetTime > fNotRunning
                    ? (DAT_145ac7a08 - WaitTimer.fStartTime) / WaitTimer.fTargetTime
                    : 0.0f)
                > fCombatCoverAttackStopWaitTimePercent.uValue.f)
        {
            const float fStopChance = CombatAIFormulas::CalcCoverAttackStopChance(pAttacker);
            if (BSRandom::Float0To1() <= fStopChance)
            {
                const float fBlindFireChance = CombatAIFormulas::Interpolate(
                    AttackTimer.fTargetTime > fNotRunning
                        ? (DAT_145ac7a08 - AttackTimer.fStartTime) / AttackTimer.fTargetTime
                        : 0.0f,
                    fCombatCoverAttackStopBlindFireChanceMax.uValue.f,
                    fCombatCoverAttackStopBlindFireChanceMin.uValue.f);
                if (BSRandom::Float0To1() <= fBlindFireChance && GetContext()->CanBlindFire())
                {
                    if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
                        CombatAnimation::Execute(pAttacker, CombatAnimation::ANIM_BlindFire,
                                                 ActionInput::Data(0));
                    else
                        CombatAnimation::Execute(pAttacker, CombatAnimation::ANIM_BlindFire,
                                                 ActionInput::Data(0));
                    AttackTimer.fTargetTime =
                        BSRandom::Float(fCombatCoverAttackStopBlindFireTimeMin.uValue.f,
                                        fCombatCoverAttackStopBlindFireTimeMax.uValue.f)
                        + DAT_145ac7a08 - AttackTimer.fStartTime;
                }
                else if (AttackTimer.fTargetTime > fNotRunning)
                {
                    AttackTimer.Expire();
                }
                else
                {
                    WaitTimer.Expire();
                }
            }
        }
    }

    if (!pHeldAttacker)
        return;

    pHeldAttacker->DecRefCount();
}
}   // namespace f4m_1411c13b0

// @f4 0x1411c1d00
namespace f4m_1411c1d00 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
struct Actor {
  char objectData[0x20];
  HandleBase handle;
  char referenceAndActorState[0x104];
  unsigned movementFlags;
};

extern bool FUN_140023870(const unsigned &, Actor *&);

struct AITimeStamp {
  float fTimeStamp;
};
struct CombatState {
  char targetInformation[0x48];
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp GetLastSeen() const { return fTargetLastSeenTimeStamp; }
};
struct CombatController {
  char behaviorState[0x48];
  CombatState *pCombatState;
  char steering[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      FUN_140023870(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

extern float DAT_145ac7a08;
extern const float DAT_143720978, DAT_143720900;
void FUN_1410c7fd0(CombatBehaviorThread *, bool);
void FUN_1410c7be0(CombatBehaviorThread *);
class CombatPath {
public:
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void Start();
  virtual void Pause();
  virtual void Resume();
  virtual void Update();
  long references;
  unsigned flags, hActor, eState;
  bool Running() const { return eState >= 1 && eState <= 4; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  void Reset() {
    if (ptr) {
      T *old = ptr;
      ptr = 0;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
class CombatAimController;
struct AITimer {
  float fStartTime, fTargetTime;
  void Start(float interval) {
    fStartTime = DAT_145ac7a08;
    fTargetTime = interval;
  }
};
struct CombatBehaviorContextCover;
template <class Context> struct CombatBehaviorContextAction {};
class CombatSuppressiveFireRequest;
template <class Receiver, class Event> struct CombatBehaviorEventSink {};
class CombatBehaviorWaitBehindCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>,
      public CombatBehaviorEventSink<CombatBehaviorWaitBehindCover,
                                     CombatSuppressiveFireRequest> {
public:
  NiPointer<CombatAimController> spAimController;
  NiPointer<CombatPath> spPath;
  AITimer WaitTimer;
  void Update();
};

// src: PC_PDB_2019 0x1411c1d00
void CombatBehaviorWaitBehindCover::Update() {
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->eState == 6) {
      CombatBehaviorThread *thread = DAT_146a8c8f0;
      FUN_1410c7fd0(thread, true);
      FUN_1410c7be0(thread);
    } else if (!spPath.ptr->Running()) {
      spPath.Reset();
      WaitTimer.Start(WaitTimer.fTargetTime);
    }
  } else {
    float elapsed = DAT_145ac7a08 - WaitTimer.fStartTime;
    if (elapsed >= WaitTimer.fTargetTime ||
        (elapsed >= DAT_143720978 &&
         DAT_145ac7a08 -
                 DAT_146a8c8f0->pController->pCombatController->pCombatState
                     ->GetLastSeen()
                     .fTimeStamp <
             elapsed - DAT_143720978)) {
      CombatController *state = DAT_146a8c8f0->pController->pCombatController;
      ActorRef spattacker(
          ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));
      Actor *retained = spattacker.held;
      if ((spattacker.actor->movementFlags & 0x3c000) == 0x10000)
        WaitTimer.fTargetTime =
            DAT_143720900 + DAT_145ac7a08 - WaitTimer.fStartTime;
      else
        FUN_1410c7be0(DAT_146a8c8f0);
      if (retained)
        retained->handle.release();
    }
  }
}
static_assert(offsetof(CombatBehaviorWaitBehindCover, spPath) == 16,
              "path layout");
}   // namespace f4m_1411c1d00

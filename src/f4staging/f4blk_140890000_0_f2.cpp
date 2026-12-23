// src/f4staging/f4blk_140890000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <float.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140890760
namespace f4m_140890760 {
// src: PC_PDB_2019 0x140890760
// CombatBehaviorGunBurstFire::Update
// Unit: Game/AI/Combat/CombatBehaviorRangedGun.cpp (CombatBehaviorRangedGun.obj)
//
// One update of a gun's burst: while the burst-fire timer runs, the combat attacker (the
// controller's cached pointer when it has one, otherwise the actor resolved from its handle into a
// smart pointer held for the length of the step) decides what happens.  A burst that has run its
// time is stopped, the cooldown is started, and the thread fails when the gun can no longer see or
// reach its target; a burst that is still running is given up when the actor can no longer attack,
// no longer aims at anything, or no longer has to suppress.  Once the burst is over, the behaviour
// restarts as soon as the cooldown has run.  The update itself is paced by its own timer.

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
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

    T* m_pObject;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
};

// The index of an equipped item: which hand or slot a weapon is held in.
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR
{
public:
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;      // 0x140e00a20
    bool IsBlindFiring() const;                             // 0x140e00d30

    bool GetBoolFlag(unsigned int auiFlag) const { return ((BoolFlags >> auiFlag) & 1) != 0; }

    unsigned char unk038[0x43c - 0x38];
    unsigned int BoolFlags;                                 // +0x43c
};

// The actor's bool flags: it is being interrupted out of whatever it is doing.
const unsigned int kActorBoolFlagInterrupted = 20;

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

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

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
class CombatBehaviorController;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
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
    void Restart();                     // 0x1410c7cb0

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

class CombatController;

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

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000[12];                             // +0x000
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
    uint64_t unk078[31];                             // +0x078
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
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

class CombatBehaviorAccessors
{
public:
    static void Fail();                     // 0x140870280
};

// The time the combat AI is running on.
extern float DAT_145ac7a08;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) { }

    bool IsRunning() const { return fTargetTime > -FLT_MAX; }
    bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    void Reset(float afTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTime;
    }

    void Clear()
    {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }

    float fStartTime;
    float fTargetTime;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    void* pInstanceData;
};

// src: PC_PDB_2019 CombatProjectileAimController  (game/ai/combat/combataimcontroller.h)
class CombatProjectileAimController
{
public:
    bool CheckRange();                      // 0x140ff2030
};

template <class TContext>
class CombatBehaviorContext
{
};

// src: PC_PDB_2019 CombatBehaviorContextGun  (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    void StopFiring();                      // 0x14088f500
    bool CheckDetection() const;            // 0x14088f7e0
    bool CheckAim() const;                  // 0x14088f9d0
    bool ShouldStopSuppression() const;     // 0x14088fe30
    float CalcCooldownTime() const;         // 0x1408900d0

    AITimer TargetUpdateTimer;                                      // +0x00
    AITimer GunStateUpdateTimer;                                    // +0x08
    NiPointer<CombatProjectileAimController> spAimController;       // +0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;    // +0x18
    CombatProjectileAimController* pCurrentAimController;           // +0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                       // +0x28
    BGSEquipIndex EquipIndex;                                       // +0x38
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;           // 0x140898070
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// The context the current step of the behaviour tree runs on.
template <class TContext>
inline TContext* GetCurrentContext(const CombatBehaviorThread* apThread)
{
    return reinterpret_cast<TContext*>(apThread->ContextPtr.GetObject());
}

// How often a running burst is looked at.
extern const float DAT_14371d900;

// src: PC_PDB_2019 CombatBehaviorGunBurstFire  (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorGunBurstFire : public CombatBehaviorContextAction<CombatBehaviorContextGun>
{
public:
    void Update();

    AITimer UpdateTimer;                    // +0x00
    AITimer FireTimer;                      // +0x08
    AITimer CooldownTimer;                  // +0x10
};

// src: PC_PDB_2019 0x140890760
void CombatBehaviorGunBurstFire::Update()
{
    if (!UpdateTimer.Elapsed())
        return;

    CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
    CombatBehaviorContextGun* const pContext = GetCurrentContext<CombatBehaviorContextGun>(pThread);

    if (FireTimer.IsRunning())
    {
        CombatController* const pCombatController = pThread->pController->pCombatController;
        const ActorHandle hContext = pCombatController->hAttacker;
        CombatActorRef kRef;
        kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
        kRef.hActor = kRef.pActor ? DAT_1438cce04 : hContext;
        CombatActorPtr spattacker;
        Actor* pAttacker;
        Actor* pResolved = 0;
        spattacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, spattacker.spActor);
            pResolved = spattacker.spActor.m_pObject;
            pAttacker = pResolved;
        }
        else
            pAttacker = kRef.pActor;
        spattacker.pActor = pAttacker;

        const bool bBlindFiring = pAttacker->IsBlindFiring();
        if (FireTimer.Elapsed() && !bBlindFiring)
        {
            pContext->StopFiring();
            FireTimer.Clear();
            CooldownTimer.Reset(GetContext()->CalcCooldownTime());
            if (!pContext->CheckDetection() ||
                (pContext->pCurrentAimController != 0 &&
                 !pContext->pCurrentAimController->CheckRange()))
            {
                if ((reinterpret_cast<uintptr_t>(pAttacker) & 1) != 0)
                    CombatBehaviorAccessors::Fail();
                else
                    CombatBehaviorAccessors::Fail();
            }
        }
        else if (pAttacker->GetBoolFlag(kActorBoolFlagInterrupted) ||
                 !(bBlindFiring ? pAttacker->IsAttacking(pContext->EquipIndex)
                                : pAttacker->IsAttacking(pContext->EquipIndex)) ||
                 (!bBlindFiring && !pContext->CheckAim()))
        {
            CombatBehaviorThread* const pFailedThread = CombatBehaviorThread::GetCurrentThread();
            pFailedThread->SetFailed(true);
            pFailedThread->Ascend();
        }
        else if (pContext->ShouldStopSuppression())
        {
            CombatBehaviorThread::GetCurrentThread()->Ascend();
        }

        if (pResolved)
            pResolved->DecRefCount();
    }
    else if (CooldownTimer.Elapsed())
    {
        pThread->Restart();
    }

    UpdateTimer.Reset(DAT_14371d900);
}
}   // namespace f4m_140890760

// @f4 0x140890da0
namespace f4m_140890da0 {
class TESObjectCELL;
enum ATTACK_STATE_ENUM {};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const throw();
  bool IsBlindFiring() const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

struct CombatController {
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorContextGun {
public:
  char gunState[0x38];
  BGSEquipIndex EquipIndex;
  bool CheckAmmo() const throw();
  float CalcFireWaitTime() const throw();
  bool ShouldStopSuppression() const throw();
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x24];
  CombatBehaviorController *pController;
  CombatBehaviorContextGun *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextGun *>(
        context->data + context->Entries()[index].offset);
  }
  bool GetInitialUpdate() const throw();
  void Ascend() throw();
  void Restart() throw();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
extern float DAT_145ac7a08;
struct AITimer {
  float fStartTime, fTargetTime;
  bool IsSet() const { return !(fTargetTime <= -FLT_MAX); }
  bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
  void Start(float t) {
    fStartTime = DAT_145ac7a08;
    fTargetTime = t;
  }
};
class CombatBehaviorGunFire {
  AITimer WaitTimer;

public:
  void Update() throw();
};
// src: PC_PDB_2019 0x140890da0
void CombatBehaviorGunFire::Update() throw() {
  if (!WaitTimer.IsSet() && !DAT_146a8c8f0->GetInitialUpdate()) {
    ActorRef spattacker(
        DAT_146a8c8f0->pController->pCombatController->Attacker());
    CombatBehaviorContextGun *context = DAT_146a8c8f0->Context();
    if (spattacker.actor->GetAttackState(context->EquipIndex) != 15 &&
        !spattacker.actor->IsBlindFiring())
      WaitTimer.Start(context->CheckAmmo() ? context->CalcFireWaitTime()
                                           : 0.0f);
  }
  if (WaitTimer.IsSet() && WaitTimer.Elapsed()) {
    if (DAT_146a8c8f0->Context()->ShouldStopSuppression())
      DAT_146a8c8f0->Ascend();
    else
      DAT_146a8c8f0->Restart();
  }
}
}   // namespace f4m_140890da0

// src/f4staging/f4blk_140dc0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "IMovementState.h"
#include "WEAPON_STATE.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "TESObjectREFR.h"

// @f4 0x140dc2180
namespace f4m_140dc2180 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void deleteThis();
  long refs;
  void releaseHandle() {
    long remaining = _InterlockedDecrement(&refs);
    if (!(remaining & 1023))
      deleteThis();
  }
};
struct Actor {
  char form[0x20];
  BSHandleRefObject handle;
  void retain() { _InterlockedIncrement(&handle.refs); }
  void release() { handle.releaseHandle(); }
};
struct ActorPtr {
  Actor *ptr;
  void assign(Actor *const &other) {
    Actor *old = ptr;
    if (old != other) {
      if (other)
        other->retain();
      ptr = other;
      if (old)
        old->release();
    }
  }
};
struct ActorHandle {
  unsigned id;
  void FUN_140023870(ActorPtr *);
};
struct ProcessLists {
  char processState[0x40];
  ActorHandle *handles;
  size_t capacity;
  unsigned count;
};
struct TargetQuery;
struct TargetVisitor {
  TargetQuery *query;
  float *score;
  ActorPtr *best;
  unsigned FUN_140dc81e0(unsigned, unsigned *);
};
struct TargetEntry {
  unsigned key, value;
  TargetEntry *next;
};
struct TargetIterator {
  static bool empty(TargetEntry *it, TargetEntry *end) {
    return it < end && !it->next;
  }
};
struct ReadLock {
  unsigned owner, count;
};
void FUN_141b10930(ReadLock *);
void FUN_141b10bf0(ReadLock *);
struct ReadGuard {
  ReadLock *held;
  ReadGuard(ReadLock &l) : held(&l) { FUN_141b10930(held); }
  void release() {
    if (held) {
      FUN_141b10bf0(held);
      held = 0;
    }
  }
};
struct EntryMap {
  char flags[12];
  unsigned capacity;
  char allocator[0x18];
  TargetEntry *entries;
};
struct TargetTable {
  ReadLock lock;
  EntryMap map;
};
struct TargetManager {
  char state[0x230];
  TargetTable table;
};
extern Actor *DAT_145aa4388;
extern ProcessLists *DAT_1458cee98;
extern TargetManager *DAT_1459d64c8;
struct TargetQuery {
  bool FUN_140db62f0(Actor *, bool);
  float FUN_140dc1460(Actor *);
  void FUN_140dc2180(ActorPtr &result);
};
void TargetQuery::FUN_140dc2180(ActorPtr &result) {
  float score = -1.0f;
  ActorPtr best = {0};
  if (DAT_145aa4388 && FUN_140db62f0(DAT_145aa4388, true)) {
    float weight = FUN_140dc1460(DAT_145aa4388);
    if (weight > score) {
      score = weight;
      Actor *player = DAT_145aa4388;
      best.assign(player);
    }
  }
  for (unsigned i = 0; i < DAT_1458cee98->count; ++i) {
    ActorHandle &id = DAT_1458cee98->handles[i];
    ActorPtr actor = {0};
    id.FUN_140023870(&actor);
    Actor *resolved = actor.ptr;
    if (resolved) {
      if (FUN_140db62f0(resolved, true)) {
        float weight = FUN_140dc1460(resolved);
        if (weight > score) {
          score = weight;
          Actor *old = best.ptr;
          if (old != resolved) {
            resolved->retain();
            resolved = actor.ptr;
            best.ptr = resolved;
            if (old) {
              old->release();
              resolved = actor.ptr;
            }
          }
        }
      }
      resolved->release();
    }
  }
  TargetVisitor visit = {this, &score, &best};
  TargetTable *table = &DAT_1459d64c8->table;
  ReadGuard guard(table->lock);
  EntryMap &map = table->map;
  TargetEntry *it = 0, *limit = 0;
  if (map.entries) {
    it = map.entries;
    limit = it + map.capacity;
    while (TargetIterator::empty(it, limit))
      ++it;
  }
  TargetEntry *end = map.entries ? map.entries + map.capacity : 0;
  unsigned action = 1;
  while (it != end && action == 1) {
    unsigned key = it->key;
    unsigned value = it->value;
    action = visit.FUN_140dc81e0(key, &value);
    do {
      ++it;
    } while (it < limit && !it->next);
  }
  guard.release();
  if (best.ptr) {
    Actor *selected = best.ptr;
    result.assign(selected);
  }
  if (best.ptr)
    best.ptr->release();
}
}   // namespace f4m_140dc2180

// @f4 0x140dc2420
namespace f4m_140dc2420 {
// src: PC_PDB_2019 0x140dc2420
// Actor::GetMaxHeadTrackDistance() const

extern "C" {
    extern void* const DAT_145a013e0;
    extern float DAT_14371b0a8;
    extern float DAT_14371b0d8;
    extern float DAT_14371b090;
}

class TBO_InstanceData;

struct ExtraDataList
{
    TBO_InstanceData* GetInstanceData() const;
};

struct HeadTrackerVtbl
{
    char pad[8];
    bool (*Check)(const void* obj, void* data, TBO_InstanceData* instance);
};

struct HeadTracker
{
    HeadTrackerVtbl* vtbl;
};

struct ActorData
{
    char pad[0x1ac];
    int type;
};

struct Actor
{
    char pad0[0x50];
    HeadTracker headTracker;          // 0x50
    char pad1[0xa8];
    ExtraDataList* extraDataList;     // 0x100
    char pad2[0x310];
    ActorData* actorData;             // 0x418

protected:
    float GetMaxHeadTrackDistance() const;
};

float Actor::GetMaxHeadTrackDistance() const
{
    void* data = DAT_145a013e0;
    if (data)
    {
        TBO_InstanceData* instance = extraDataList->GetInstanceData();
        const HeadTracker* tracker = &headTracker;
        if (tracker->vtbl->Check(tracker, data, instance))
            return DAT_14371b0a8;
    }
    if (actorData->type == 3)
        return DAT_14371b0d8;
    return DAT_14371b090;
}
}   // namespace f4m_140dc2420

// @f4 0x140dc24e0
namespace f4m_140dc24e0 {
struct Object;
class Type1_308;

struct Object
{
	char pad00[0x308];
	Type1_308* p308;
};

class Type1_308
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_140f1ed30(unsigned __int64, Object*);

void FUN_140dc24e0(Object* apThis)
{
	Type1_308* v0 = apThis->p308;
	if (v0)
	{
	v0->V0(1);
	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x10, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = FUN_140f1ed30(r2, apThis);
	apThis->p308 = (Type1_308*)r3;
	return;
	}
	apThis->p308 = 0;
}
}   // namespace f4m_140dc24e0

// @f4 0x140dc2570
namespace f4m_140dc2570 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140dc2570(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x308));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        *reinterpret_cast<char**>((arg0 + 0x308)) = 0;
    }
}
}   // namespace f4m_140dc2570

// @f4 0x140dc2850
namespace f4m_140dc2850 {
class MovementMessageActorCollision;
class Actor;
class TESObjectREFR;
class TESRace;
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }
    unsigned int uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
};

template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<typename Manager::ObjectType> {};

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetFollowTarget();
    unsigned char GetProcessLevel() const { return ucProcessLevel; }
    char cPad000[0xdf];
    unsigned char ucProcessLevel;   // 0xdf
};

class TESRace
{
public:
    char cPad000[0x1ac];
    int iUnknown1AC;                // 0x1ac
};

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
}

class Actor
{
public:
    virtual bool ShouldRespondToActorCollision(const MovementMessageActorCollision&,
        const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >&) const;
    bool IsRunning() const;
    bool GetGhost() const;
    bool GetMoving() const;
    char cPad008[0x2f8];
    AIProcess* pCurrentProcess;     // 0x300
    char cPad308[0x110];
    TESRace* pRace;                 // 0x418
};

extern const BSPointerHandle<TESObjectREFR> DAT_145aa4390;
extern "C" void FUN_140e48540(AIProcess*);

typedef void* (__fastcall* PFN_VirtPtr)(const void*);
typedef bool  (__fastcall* PFN_VirtBool)(const void*);

// src: PC_PDB_2019 0x140dc2850
bool Actor::ShouldRespondToActorCollision(const MovementMessageActorCollision&,
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> >& aspOtherActor) const
{
    if (!pCurrentProcess)
        goto fail;
    {
        unsigned int uiLevel = pCurrentProcess->ucProcessLevel;
        if (uiLevel == 0 && uiLevel < 1u)
            ;
        else
            goto fail;
    }
    if (((PFN_VirtPtr)(*(void***)this)[0x2e0 / 8])(this))
        goto fail;
    if (IsRunning())
        goto fail;
    if (GetGhost())
        goto fail;
    if (((PFN_VirtBool)(*(void***)this)[0x7f0 / 8])(this))
        goto fail;
    if (!aspOtherActor.m_pObject)
        goto fail;
    if (!(pCurrentProcess->GetFollowTarget() == DAT_145aa4390
        || !pRace || pRace->iUnknown1AC < 2
        || ((PFN_VirtPtr)(*(void***)this)[0x488 / 8])(this) == PowerArmor::GetPowerArmorRace()))
        goto fail;
    {
        const char* pState = (const char*)aspOtherActor.m_pObject + 0x128;
        if (((PFN_VirtBool)(*(void***)pState)[0xf8 / 8])(pState))
            return true;
        if (!GetMoving())
            return true;
        goto retfalse;
    }
fail:
    FUN_140e48540(pCurrentProcess);
retfalse:
    return false;
}
}   // namespace f4m_140dc2850

// @f4 0x140dc2980
namespace f4m_140dc2980 {
// src: PC_PDB_2019 0x140dc2980
// Actor::DoSetSitSleepState(SIT_SLEEP_STATE aeState)

enum SIT_SLEEP_STATE {
    SIT_SLEEP_STATE_0 = 0,
    SIT_SLEEP_STATE_1 = 1,
    SIT_SLEEP_STATE_2 = 2,
    SIT_SLEEP_STATE_3 = 3,
    SIT_SLEEP_STATE_4 = 4,
    SIT_SLEEP_STATE_5 = 5,
    SIT_SLEEP_STATE_6 = 6,
    SIT_SLEEP_STATE_7 = 7,
    SIT_SLEEP_STATE_8 = 8,
};

class Actor;

class AIProcess {
public:
    void SetStartedFurnitureAnimation() const;
    void SetEyeTrackingState(bool abState, Actor* apActor);
};

// The vtable of the complete object at this - 0x128. The predicate lives at a
// fixed byte offset in that table, not at a low virtual slot.
typedef bool (*IsEyeFn)(void* apObject, int aiArg);
struct RefrVTable {
    char pad[0x600];
    IsEyeFn isEyeTarget;
};
struct RefrBase {
    RefrVTable* vtbl;
};

class Actor {
protected:
    virtual bool DoSetSitSleepState(SIT_SLEEP_STATE aeState);

public:
    unsigned int m_formState;     // +0x08
    unsigned int m_sitSleepFlags; // +0x0c

private:
    char m_pad10[0x1a8 - 0x10];

public:
    unsigned int m_aiFlags;       // +0x1a8

private:
    char m_pad1ac[0x1d8 - 0x1ac];

public:
    AIProcess* m_pAIProcess;      // +0x1d8

private:
    char m_pad1e0[0x314 - 0x1e0];

public:
    unsigned int m_extraFlags;    // +0x314
};

extern "C" {
    extern char DAT_140000000[];
    extern void* const DAT_145a73360;
}

bool Actor::DoSetSitSleepState(SIT_SLEEP_STATE aeState)
{
    bool result = true;
    switch (aeState) {
    case SIT_SLEEP_STATE_0:
        m_extraFlags |= 0x400000;
        m_sitSleepFlags &= ~0xc0000u;
        break;
    case SIT_SLEEP_STATE_1:
    case SIT_SLEEP_STATE_2:
        {
            AIProcess* pProcess = m_pAIProcess;
            if (pProcess && aeState == SIT_SLEEP_STATE_2)
                pProcess->SetStartedFurnitureAnimation();
        }
        m_sitSleepFlags &= ~0x80000u;
        m_sitSleepFlags |= 0x40000u;
        break;
    case SIT_SLEEP_STATE_3:
    case SIT_SLEEP_STATE_7:
        m_sitSleepFlags &= ~0x40000u;
        m_sitSleepFlags |= 0x80000u;
        break;
    case SIT_SLEEP_STATE_4:
    case SIT_SLEEP_STATE_8:
        m_sitSleepFlags |= 0xc0000u;
        break;
    case SIT_SLEEP_STATE_5:
    case SIT_SLEEP_STATE_6:
        m_sitSleepFlags &= ~0x80000u;
        m_sitSleepFlags |= 0x40000u;
        break;
    default:
        result = false;
        break;
    }

    if ((m_formState & 0x1e0000) != 0x60000) {
        bool bTracks = ((m_aiFlags >> 1) & 1) != 0;
        if (bTracks) {
            RefrBase* pBase = (RefrBase*)((char*)this - 0x128);
            if (!pBase->vtbl->isEyeTarget(pBase, 0)) {
                AIProcess* pProcess = m_pAIProcess;
                if (pProcess) {
                    unsigned int uiState = *(unsigned int*)((char*)DAT_145a73360 + 0x360);
                    pProcess->SetEyeTrackingState(((uiState >> 1) & 1) == 0, (Actor*)pBase);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140dc2980

// @f4 0x140dc2ac0
namespace f4m_140dc2ac0 {
// DoGetSitSleepState: Actor's sit/sleep state from the interaction state bits and the current process furniture.

class BGSLocation;
class TESForm;
struct ActorCPMEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class MovementMessageUpdateRequestImmediate;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_WANT_TO_SIT = 1,
    SIT_SLEEP_STATE_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_STATE_IS_SITTING = 3,
    SIT_SLEEP_STATE_WANT_TO_STAND = 4,
    SIT_SLEEP_STATE_WANT_TO_SLEEP = 5,
    SIT_SLEEP_STATE_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_STATE_IS_SLEEPING = 7,
    SIT_SLEEP_STATE_WANT_TO_WAKE = 8
};

class AIProcess
{
public:
    bool GetIsFurnitureForSleeping(bool abOccupied) const;
};

unsigned int* FUN_140e753a0(const AIProcess* apProcess, unsigned int* apHandle);
bool HasOptionalByteAt8Offset4B7(const unsigned char* const* apData);

// ActorState.h layout, with the protected sit/sleep virtual this override needs
class ActorState : public IMovementState
{
public:
    virtual ~ActorState();
protected:
    virtual bool DoGetSprinting() const;
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
public:
    virtual bool SetWeaponMagicDrawn(bool abTF);
    virtual bool SetWeaponState(WEAPON_STATE aeState);
protected:
    virtual void SetReloadingImpl(bool abReloading);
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

// Actor.h layout up to the current process
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
protected:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
public:
    __declspec(align(4)) unsigned char m_uFlags[0x4];
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dc2ac0
SIT_SLEEP_STATE Actor::DoGetSitSleepState() const
{
    SIT_SLEEP_STATE eState = SIT_SLEEP_STATE_NORMAL;
    bool bSleep = false;
    bool bWaiting = false;
    if (nInteractingState != 0 && pCurrentProcess) {
        unsigned int hFurniture;
        bSleep = pCurrentProcess->GetIsFurnitureForSleeping(*FUN_140e753a0(pCurrentProcess, &hFurniture) != 0);
        // Q14: cast only to pass the parameter type the shared map gives this helper.
        bWaiting = HasOptionalByteAt8Offset4B7(reinterpret_cast<const unsigned char* const*>(pCurrentProcess));
    }
    // Q14: outer zero test kept on purpose (game tests 0 before the case ladder); same logic, shapes code only.
    if (nInteractingState != 0) {
    switch (static_cast<int>(nInteractingState)) {
    case 1:
        if (bSleep)
            eState = bWaiting ? SIT_SLEEP_STATE_WAITING_FOR_SLEEP_ANIM : SIT_SLEEP_STATE_WANT_TO_SLEEP;
        else
            eState = bWaiting ? SIT_SLEEP_STATE_WAITING_FOR_SIT_ANIM : SIT_SLEEP_STATE_WANT_TO_SIT;
        break;
    case 2:
        eState = bSleep ? SIT_SLEEP_STATE_IS_SLEEPING : SIT_SLEEP_STATE_IS_SITTING;
        break;
    case 3:
        eState = bSleep ? SIT_SLEEP_STATE_WANT_TO_WAKE : SIT_SLEEP_STATE_WANT_TO_STAND;
        break;
    }
    }
    return eState;
}
}   // namespace f4m_140dc2ac0

// @f4 0x140dc2bc0
namespace f4m_140dc2bc0 {
// FUN_140dc2bc0: Actor, virtual function slot 8: fills a_angles with the default angles, then,
// when the actor has a movement controller, with its current x, y and z angles.

struct AngleTriple
{
    float x;
    float y;
    float z;
};

extern AngleTriple DAT_145c08da0;

struct ActorMovement
{
    float FUN_140e73b10();
    float FUN_140e73b50();
    float FUN_140e73ad0();
};

class AngleActor
{
public:
    void FUN_140dc2bc0(AngleTriple* a_angles);

    unsigned char pad000[0x1d8];
    ActorMovement* movement;
};

void AngleActor::FUN_140dc2bc0(AngleTriple* a_angles)
{
    a_angles->x = DAT_145c08da0.x;
    a_angles->y = DAT_145c08da0.y;
    a_angles->z = DAT_145c08da0.z;
    if (movement) {
        a_angles->x = movement->FUN_140e73b10();
        a_angles->y = movement->FUN_140e73b50();
        a_angles->z = movement->FUN_140e73ad0();
    }
}
}   // namespace f4m_140dc2bc0

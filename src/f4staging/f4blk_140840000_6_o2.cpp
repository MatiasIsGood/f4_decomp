// src/f4staging/f4blk_140840000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140846050
namespace f4m_140846050 {
// A timer keyed by id: the time it runs out.
struct IdTimer
{
    uint32_t id;  // 00
    float expireTime;  // 04
};

extern float DAT_145ac7a08;

struct IdTimerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    IdTimer* items() const { return static_cast<IdTimer*>(data); }
    // Index of the timer for id, or 0xffffffff.
    uint32_t Find(const uint32_t& id) const
    {
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
        {
            if (items()[i].id == id)
                index = i;
        }
        return index;
    }

    bool FUN_140846050(const uint32_t& id) const;
};

// Returns whether the timer for id exists and has not yet run out.
bool IdTimerArray::FUN_140846050(const uint32_t& id) const
{
    bool result = false;
    uint32_t index = Find(id);
    if (index != 0xffffffff)
        result = items()[index].expireTime - DAT_145ac7a08 > 0.0f;
    return result;
}
}   // namespace f4m_140846050

// @f4 0x1408462b0
namespace f4m_1408462b0 {
extern void FUN_140009f10(uint64_t, uint64_t);
extern void FUN_14087dc00(uint64_t, uint32_t);
extern uint32_t FUN_140d06dc0(uint64_t);
extern void FUN_140e8f200(uint64_t, uint64_t);

void FUN_1408462b0(int64_t *argument1,uint64_t argument2)
{
  int64_t value1;
  uint32_t value2;
  uint64_t value3;
  int64_t value4;

  value2 = FUN_140d06dc0((uint64_t)(argument2));
  FUN_14087dc00((uint64_t)(argument1), (uint32_t)(value2));
  if (value2 != 0) {
    value4 = 0;
    value3 = (uint64_t)value2;
    do {
      value1 = *argument1;
      FUN_140009f10((uint64_t)(argument2), (uint64_t)(value1 + value4));
      FUN_140e8f200((uint64_t)(value1 + value4 + 4), (uint64_t)(argument2));
      value4 = value4 + 8;
      value3 = value3 - 1;
    } while (value3 != 0);
  }
  return;
}
}   // namespace f4m_1408462b0

// @f4 0x140846360
namespace f4m_140846360 {
class Resource_140846360
{
public:
    virtual void Dummy0();
    virtual void Destroy();
    volatile long refCount;
};

struct Object_140846360
{
    char pad[0x20];
    Resource_140846360 inner;     // 0x20
};

struct Self_140846360
{
    uint32_t handle;
    uint32_t rest;
};

void FUN_14000ab60(const uint32_t* key, Object_140846360** out);
void FUN_140d09aa0(void* a, Object_140846360* obj, uint64_t c);
void FUN_140e8f180(uint32_t* p, void* a);

static void Process_140846360(Self_140846360* self, void* arg)
{
    Object_140846360* found = 0;
    uint32_t key = self->handle;
    FUN_14000ab60(&key, &found);
    Object_140846360* obj = found;
    FUN_140d09aa0(arg, obj, 0);
    if (obj)
    {
        Resource_140846360* r = &obj->inner;
        if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0)
            r->Destroy();
    }
}

void FUN_140846360(Self_140846360* self, void* arg)
{
    Process_140846360(self, arg);
    FUN_140e8f180(&self->rest, arg);
}
}   // namespace f4m_140846360

// @f4 0x1408463f0
namespace f4m_1408463f0 {
extern "C" void FUN_140009f10(void* self, void* src);
extern "C" void FUN_140e8f200(void* self, void* src);

extern "C" void FUN_1408463f0(void* self, void* src)
{
    FUN_140009f10(src, self);
    FUN_140e8f200(reinterpret_cast<uint8_t*>(self) + 4, src);
}
}   // namespace f4m_1408463f0

// @f4 0x140846750
namespace f4m_140846750 {
extern "C" void FUN_1410f7360(void* self);
extern "C" float FUN_141b12e50(float a, float b);
extern "C" float DAT_14371ff40;
extern "C" float DAT_14371ff28;
extern "C" float DAT_145ac7a08;

extern "C" void FUN_140846750(void* self)
{
    FUN_1410f7360(self);
    float t = FUN_141b12e50(DAT_14371ff28, DAT_14371ff40);
    float r = FUN_141b12e50(0.0f, t);
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x30) = DAT_145ac7a08 + r;
}
}   // namespace f4m_140846750

// @f4 0x140846ac0
namespace f4m_140846ac0 {
// src: PC_PDB_2019 0x140846ac0
// CombatBehaviorContextChargingMovement::ProcessEvent(const CombatActorHitEvent&): when the charging actor is hit by
// someone who can kill it, and no preferred target is pending, make the attacker its preferred target.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20

    // src: PC_PDB_2019 (Actor::CanKillMe)
    bool CanKillMe(Actor* apKiller) const;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) : handle(rhs.handle) {}
    operator bool() const { return handle != 0; }

    uint32_t handle;
};

extern const ActorHandle DAT_1438cce04;   // the empty handle

// src: PC_PDB_2019 (NiPointer<Actor>, released through the handle ref count)
struct ActorPtr
{
    ActorPtr() throw() : ptr(0) {}
    ActorPtr& operator=(ActorPtr&& rhs) throw() { Actor* p = rhs.ptr; rhs.ptr = 0; ptr = p; return *this; }
    ~ActorPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    Actor* ptr;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer)
bool FUN_140023870(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

// Reasoned: a cached actor pointer, or the handle to look it up through when nothing is cached.
struct CachedActorReference
{
    CachedActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;          // 00
    ActorHandle hActor;     // 08
};

// Reasoned: resolves a CachedActorReference: the looked-up actor (kept alive) or the cached one.
struct ActorLookup
{
    ActorLookup(const CachedActorReference& arReference)
    {
        if (arReference.hActor) {
            FUN_140023870(arReference.hActor, spActor);
            pActor = spActor.ptr;
        } else {
            pActor = arReference.pActor;
        }
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: keeps the actor of a CachedActorReference alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(const CachedActorReference& arReference)
    {
        ActorLookup lookup(arReference);
        pActor = lookup.pActor;
        spActor = static_cast<ActorPtr&&>(lookup.spActor);
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
class CombatController
{
public:
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x68];
    ActorHandle hAttacker;      // 068
    char unk06c[0x178 - 0x6c];
    Actor* pAttacker;           // 178
};

struct CombatBehaviorTreeData
{
    char unk00[0x68];
    CombatController* pCombatController;   // 68
};

struct CombatBehaviorThread
{
    char unk000[0x158];
    CombatBehaviorTreeData* pTreeData;     // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current behavior-tree run

class CombatActorHitEvent
{
public:
    Actor* pAttacker;   // 00
    Actor* pTarget;     // 08
};

class TargetSource;

// src: PC_PDB_2019 (the default game heap allocation)
void* AllocateDefaultAlignedBytes(unsigned __int64 auiSize);

class CombatTargetSelectorPreferred
{
public:
    CombatTargetSelectorPreferred(void* apCombatController, TargetSource* apTarget, unsigned int auiPriority);

    // Reasoned: slot 5, starts using the selector once it is installed
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void Activate();

    // src: Gamebryo (NiPointer user operator new is the game heap)
    void* operator new(size_t stSize) { return AllocateDefaultAlignedBytes(stSize); }
    void operator delete(void* apMemory);

    char unk08[0x20 - 0x08];
    unsigned int bActive : 1;     // 20
    unsigned int bFinished : 1;   // 20
    char unk24[0x38 - 0x24];

    bool QInProgress() const { return !bFinished; }
};

// src: PC_PDB_2019 (NiPointer<CombatTargetSelectorPreferred>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject);
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatBehaviorContextChargingMovement
{
public:
    void ProcessEvent(const CombatActorHitEvent& arEvent) throw();

    char unk00[0x28];
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;   // 28
};

void CombatBehaviorContextChargingMovement::ProcessEvent(const CombatActorHitEvent& arEvent) throw()
{
    ActorReferenceLock spattacker(DAT_146a8c8f0->pTreeData->pCombatController->GetAttacker());
    if (arEvent.pAttacker && arEvent.pTarget && arEvent.pTarget == spattacker.pActor)
    {
        if ((!spPriorityTarget || !spPriorityTarget->QInProgress()) && arEvent.pAttacker->CanKillMe(spattacker.pActor))
        {
            spPriorityTarget = new CombatTargetSelectorPreferred(DAT_146a8c8f0->pTreeData->pCombatController,
                                                                 reinterpret_cast<TargetSource*>(arEvent.pAttacker), 3);
            spPriorityTarget->Activate();
        }
    }
}
}   // namespace f4m_140846ac0

// @f4 0x140846c10
namespace f4m_140846c10 {
class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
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
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESForm {
public:
  virtual ~TESForm() throw();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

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
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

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
struct CombatBehaviorThread {
  char stack[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

class CombatMeleeAttackEvent {
public:
  Actor *pAttacker;
  Actor *pTarget;
};

class CombatBehaviorContextChargingMovement {
public:
  char closeMovementData[0x50];
  float fTimeNearTargetWithoutHitting;

  void ProcessEvent(const CombatMeleeAttackEvent &arEvent);
};

// src: PC_PDB_2019 0x140846c10
void CombatBehaviorContextChargingMovement::ProcessEvent(
    const CombatMeleeAttackEvent &arEvent) {
  if (arEvent.pAttacker && arEvent.pTarget) {
    ActorRef spattacker(
        DAT_146a8c8f0->pController->pCombatController->Attacker());
    Actor *attacker = spattacker.actor;
    ActorRef sptarget(DAT_146a8c8f0->pController->pCombatController->Target());
    Actor *target = sptarget.actor;
    if (arEvent.pTarget == target && arEvent.pAttacker == attacker)
      fTimeNearTargetWithoutHitting = 0.0f;
  }
}
}   // namespace f4m_140846c10

// @f4 0x140846f30
namespace f4m_140846f30 {
struct ReferenceCounter
{
    virtual ~ReferenceCounter();
    virtual void DeleteThis();
    long count;

    void Release()
    {
        if ((_InterlockedDecrement(&count) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct CombatActor
{
    void* formVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint32_t formState;
    ReferenceCounter handle;
};

struct CombatTarget
{
    uint8_t targetState[0x68];
    uint32_t actorHandle;
    uint8_t threatState[0x178 - 0x6c];
    CombatActor* actor;
};

struct CombatGroup
{
    uint8_t groupState[0x68];
    CombatTarget* target;
};

struct CombatContext
{
    uint8_t contextState[0x158];
    CombatGroup* group;
};

extern __declspec(thread) CombatContext* DAT_146a8c8f0;
extern const uint32_t DAT_1438cce04;
extern const float DAT_142c48d60;

bool FUN_140023870(const uint32_t* handle, CombatActor** actor) throw();
float FUN_14123c640(CombatActor* actor) throw();
float FUN_14123c660(CombatActor* actor) throw();

struct TargetLookup
{
    CombatActor* acquired;
    CombatActor* actor;
    CombatActor* direct;
    uint32_t handle;

    TargetLookup(CombatActor* current, const uint32_t& selected)
    {
        direct = current;
        const uint32_t value = selected;
        acquired = 0;
        handle = value;
        if (value)
        {
            FUN_140023870(&handle, &acquired);
            current = acquired;
        }
        actor = current;
    }

    void Release(CombatActor* owned) const
    {
        if (owned)
            owned->handle.Release();
    }
};

struct CombatEvaluator
{
    float FUN_140846f30();
};

float CombatEvaluator::FUN_140846f30()
{
    CombatTarget* target = DAT_146a8c8f0->group->target;
    uint32_t targetHandle = target->actorHandle;
    CombatActor* actor = target->actor;
    float ratio = 0.0f;
    TargetLookup lookup(actor, actor ? DAT_1438cce04 : targetHandle);
    CombatActor* owned = lookup.acquired;
    CombatActor* selected = lookup.actor;
    if (selected)
    {
        const float remainder = DAT_142c48d60 - FUN_14123c640(selected);
        ratio = FUN_14123c660(selected) / remainder;
    }
    lookup.Release(owned);
    return ratio;
}
}   // namespace f4m_140846f30

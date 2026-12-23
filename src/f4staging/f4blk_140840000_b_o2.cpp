// src/f4staging/f4blk_140840000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x14084b290
namespace f4m_14084b290 {
class CombatBehaviorContextChargingMovement
{
public:
    bool CheckMoveTarget() const;
};

// One entry of the thread's context stack (names are guesses).
struct CombatBehaviorContextEntry
{
    void* pNode;          // +00 meaning unknown
    uint32_t uiOffset;    // +08 offset of the context in the stack buffer
};

// The thread's context stack: one buffer that holds the contexts, and the entries that locate them.
// Names are guesses; the entry array keeps a small local buffer (flag in the top bit of its capacity).
class CombatBehaviorContextStack
{
public:
    char* pBuffer;                       // +00
    uint64_t uiUnknown08;                // meaning unknown
    uint32_t uiEntryCapacity;            // +10 top bit set: entries are in the local buffer
    uint32_t uiUnknown14;                // meaning unknown
    union
    {
        CombatBehaviorContextEntry* pHeapEntries;      // +18
        CombatBehaviorContextEntry kLocalEntries[1];   // +18
    };

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiEntryCapacity & 0x80000000) ? kLocalEntries : pHeapEntries;
    }

    template <class T>
    T* GetAt(uint32_t auiIndex) const
    {
        return (T*)(pBuffer + GetEntries()[auiIndex].uiOffset);
    }
};

// The current context: the stack that holds it and its entry index (names are guesses).
struct CombatBehaviorContextRef
{
    CombatBehaviorContextStack* pStack;  // +00
    uint32_t uiIndex;                    // +08

    template <class T>
    T* Get() const
    {
        return pStack->GetAt<T>(uiIndex);
    }
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown0;  // meaning unknown
    uint64_t uiUnknown8;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    uint64_t uiUnknown110;  // meaning unknown
    uint64_t uiUnknown118;  // meaning unknown
    uint64_t uiUnknown120;  // meaning unknown
    CombatBehaviorContextRef kContext;              // +128

    void SetFailed(bool abFailed);
    void Ascend();

    template <class T>
    T* GetCurrentContext() const
    {
        CombatBehaviorContextRef kRef = kContext;
        return kRef.Get<T>();
    }
};

// The behavior thread that is updating on this thread (name is a guess).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// The path the sprint follows (names are guesses; only what Update needs).
class CombatPath : public NiRefObject
{
public:
    virtual void UnknownVirtual10();  // unused here
    virtual void UnknownVirtual18();  // unused here
    virtual void UnknownVirtual20();  // unused here
    virtual void Update();

    unsigned int uiUnknown0C;  // meaning unknown
    enum STATE : unsigned;
    STATE eState;              // +14

    // True for states 1 to 4. The name and the meaning of these states are guesses.
    bool QInProgress() const { return eState >= 1 && eState <= 4; }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() const { return m_pObject; }
};

class CombatAimController;

class CombatBehaviorAction
{
};

template <class Context, class Action>
class CombatBehaviorContextChild
{
public:
    Context* GetContext() const
    {
        return DAT_146a8c8f0->GetCurrentContext<Context>();
    }
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<Context, CombatBehaviorAction>
{
};

class CombatNonSupportContactEvent;

template <class Sink, class Event>
class CombatBehaviorEventSink
{
};

class CombatBehaviorSprintAway
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorSprintAway, const CombatNonSupportContactEvent>
{
public:
    NiPointer<CombatPath> spPath;                  // +08
    NiPointer<CombatAimController> spAimController;  // +10

    void Update();
};

// src: PC_PDB_2019 0x14084b290
void CombatBehaviorSprintAway::Update()
{
    spPath->Update();
    if (spPath->eState == 6)  // failed (QBuildingFailed tests the same state)
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
        return;
    }
    if (spPath->QInProgress() && GetContext()->CheckMoveTarget())
        return;
    DAT_146a8c8f0->Ascend();
}
}   // namespace f4m_14084b290

// @f4 0x14084b360
namespace f4m_14084b360 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Actor;
struct CombatPath;

// A pointer handle: the 32-bit bits live at offset zero.  // src: reasoned
struct ActorHandle
{
    unsigned iBits;
};

// The combat handle plus its cached smart pointer and the original target.
// src: reasoned
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char DAT_1438cce04[];  // hNull handle bits  // src: PDB 1.10.155

void FUN_140023870(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
char FUN_140853510(Actor* attacker);  // ShouldStopForContactEvent
void FUN_140870280();                 // Fail
void FUN_1411d9300(CombatPath* path); // CombatPath::Stop

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
};

struct CombatBehaviorSideswipe
{
    char pad0[8];
    CombatPath* spPath;  // src: PDB 1.10.155
};

// src: PDB 1.10.155
struct ContactEvent
{
    char pad0[0x68];
    unsigned contactBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct ContactHolder
{
    char pad0[0x68];
    ContactEvent* event;
};

struct CombatState
{
    char pad0[0x148];
    unsigned stateFlag;
    char pad14C[0x158 - 0x14C];
    ContactHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* DAT_146a8c8f0;

// CombatBehaviorSideswipe::ProcessEvent  // src: PDB 1.10.155
// CombatBehaviorSprintAway::ProcessEvent in the 2019 PC symbols; placeholder name kept (this parameter type CombatBehaviorSideswipe* is not a stand-in)
void FUN_14084b360(CombatBehaviorSideswipe* self, const void* /*event*/)
{
    ContactEvent* contact = DAT_146a8c8f0->holder->event;
    unsigned rawBits = contact->contactBits;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;
    Actor* attacker = contact->attacker;

    ActorHandle* selected = (ActorHandle*)DAT_1438cce04;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr attackerPtr;
    attackerPtr.savedAttacker = attacker;
    attackerPtr.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&attackerPtr.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        FUN_140023870(handle, &attackerPtr);
        heldActor = attackerPtr.spObject;
        current = heldActor;
        attackerPtr.pObject = heldActor;
    }
    else
    {
        attackerPtr.pObject = current;
    }

    if (current != nullptr && self->spPath != nullptr && FUN_140853510(current) != 0)
    {
        FUN_1411d9300(self->spPath);
        if (DAT_146a8c8f0->stateFlag != 1)
            FUN_140870280();
    }

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace f4m_14084b360

// @f4 0x14084b460
namespace f4m_14084b460 {
// Callee at 0x14108bbf0: feeds one tagged value into the object in rcx.
void FUN_14108bbf0(void* collector, void* value);

// A lock-guarded holder of two tagged values.  src: xs
struct ValuePair {
    BSSpinLock lock;
    void* first;
    void* second;
};

// Visit both values held by this pair with the given collector.
void FUN_14084b460(ValuePair* self, void* collector)
{
    FUN_14108bbf0(collector, self->first);
    FUN_14108bbf0(collector, self->second);
}
}   // namespace f4m_14084b460

// @f4 0x14084b4a0
namespace f4m_14084b4a0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
class CombatBehaviorContextChargingMovement;

// The action base of a behavior with a charging-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// src: PC_PDB_2019 (CombatNonSupportContactEvent)
class CombatNonSupportContactEvent;

// The event-sink base of a behavior.  src: PC_PDB_2019 CombatBehaviorEventSink
template <class Behavior, class Event>
class CombatBehaviorEventSink {
};

// Sprints away from the target.  src: PC_PDB_2019 CombatBehaviorSprintAway
class CombatBehaviorSprintAway : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>, public CombatBehaviorEventSink<CombatBehaviorSprintAway, const CombatNonSupportContactEvent> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
};

// Reads the path and the aim controller from a save game.  src: PC_PDB_2019 0x14084b4a0
void CombatBehaviorSprintAway::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spAimController = static_cast<CombatAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
}
}   // namespace f4m_14084b4a0

// @f4 0x14084b590
namespace f4m_14084b590 {
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char referenceData[0xd0 - 0x30];
  NiPoint3 Location;
  void StopMoving(float) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long *>(&value->m_uiRefCount));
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
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>
  CreateHandle(T *) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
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
  ActorSource(Actor *ptr, ActorHandle h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatController {
public:
  char controllerState[0x68];
  ActorHandle hAttacker, hTarget;
  char updateState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
inline ActorHandle GetHandle(Actor *target) {
  if (target && !(target->m_uiRefCount & 0x3ff))
    return DAT_1438cce04;
  return ActorManager::CreateHandle(target);
}
class CombatBehaviorContextChargingMovement {
public:
  char movementState[0x20];
  ActorHandle hMoveTarget;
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
  CombatBehaviorContextChargingMovement *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextChargingMovement *>(
        context->data + context->Entries()[index].offset);
  }
  void Ascend() throw();
  void SetFailed(bool) throw();
  void Fail() throw() {
    SetFailed(true);
    Ascend();
  }
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

class CombatObject : public NiRefObject {
public:
  void Release() { DecRefCount(); }
  virtual void Save();
  virtual void Load();
  virtual void PostLoad();
};
class CombatPath : public CombatObject {
public:
  virtual void Update();
  virtual void Stop();
  virtual void Begin();
};
class CombatDisableActionController : public CombatObject {
public:
  ActorHandle hActor;
  CombatDisableActionController(Actor *) throw();
  static void *operator new(size_t n) throw() {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT(const T &value) : bits(value) {}
};
class CombatPathUtilities {
public:
  static CombatPath *CreateRotatePath(Actor *, const NiPoint3 &,
                                      CombatFlagsT<__int64>) throw();
};
struct AITimer {
  float fStartTime, fTargetTime;
};
class CombatBehaviorAnimate {
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableActionController> spDisableActionController;
  AITimer fAnimTimer;
  unsigned eAnimation, ActionData;
  bool bTurnTowardTarget;

public:
  void Enter() throw();
};
// src: PC_PDB_2019 0x14084b590
void CombatBehaviorAnimate::Enter() throw() {
  CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(
      ActorSource(controller->spCachedAttacker, controller->hAttacker));
  controller = DAT_146a8c8f0->pController->pCombatController;
  ActorRef sptarget(
      ActorSource(controller->spCachedTarget, controller->hTarget));
  if (spattacker.actor && sptarget.actor) {
    spDisableActionController.Set(
        new CombatDisableActionController(spattacker.actor));
    if (bTurnTowardTarget) {
      spPath.Set(CombatPathUtilities::CreateRotatePath(
          spattacker.actor, sptarget.actor->Location, 5));
      spPath.ptr->Begin();
    } else
      spattacker.actor->StopMoving(1.0f);
    CombatBehaviorContextChargingMovement *ctx = DAT_146a8c8f0->Context();
    ctx->hMoveTarget = GetHandle(sptarget.actor);
  } else
    DAT_146a8c8f0->Fail();
}
}   // namespace f4m_14084b590

// @f4 0x14084bb70
namespace f4m_14084bb70 {
struct Form;
struct SaveBuffer;

struct SavedState
{
    Form* owner;
    Form* target;
    float elapsedTime;
    uint32_t timerState;
    uint32_t state;
    uint32_t stateGeneration;
    uint8_t flags;
};

struct SaveBuffer
{
    void* vtable;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t length;

    void WriteByte(uint8_t value);
};

void FUN_14108bbf0(SaveBuffer* buffer, const Form* form);
void FUN_140e8f060(const float* time, SaveBuffer* buffer);
void FUN_140d09eb0(SaveBuffer* buffer, const void* data, uint32_t bytes,
                  uint32_t elementSize, uint32_t flags);
void FUN_140d0a110(SaveBuffer* buffer, uint32_t minimumCapacity);

inline void SaveBuffer::WriteByte(uint8_t value)
{
    const uint32_t newLength = length + 1;
    if (newLength > capacity)
    {
        FUN_140d0a110(this, newLength);
    }
    bytes[length] = value;
    length = newLength;
}

void FUN_14084bb70(const SavedState* state, SaveBuffer* buffer)
{
    FUN_14108bbf0(buffer, state->target);
    FUN_14108bbf0(buffer, state->owner);
    FUN_140e8f060(&state->elapsedTime, buffer);
    FUN_140d09eb0(buffer, &state->state, sizeof(state->state), sizeof(state->state), 0);
    buffer->WriteByte(state->flags);
}
}   // namespace f4m_14084bb70

// @f4 0x14084bc10
namespace f4m_14084bc10 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatDisableActionController)
class CombatDisableActionController : public CombatObject {
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// The combat animations.  src: PC_PDB_2019 CombatAnimation::ANIM
namespace CombatAnimation {
    enum ANIM {
    };
}

// The input data of an action.  src: PC_PDB_2019 (ActionInput::Data)
struct Unknown14084bc10ActionData {
    uint32_t uiData;
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
class CombatBehaviorContextChargingMovement;

// The action base of a behavior with a charging-movement context.  src: PC_PDB_2019 CombatBehaviorContextAction
template <class Context>
class CombatBehaviorContextAction {
};

// Plays a combat animation.  src: PC_PDB_2019 CombatBehaviorAnimate
class CombatBehaviorAnimate : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatPath> spPath;
    NiPointer<CombatDisableActionController> spDisableActionController;
    AITimer fAnimTimer;
    CombatAnimation::ANIM eAnimation;
    Unknown14084bc10ActionData ActionData;
    bool bTurnTowardTarget;
};

// Reads the controllers, the timer, the animation and the turn flag from a save game.  src: PC_PDB_2019 0x14084bc10
void CombatBehaviorAnimate::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    spDisableActionController = static_cast<CombatDisableActionController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spPath = static_cast<CombatPath*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    fAnimTimer.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&eAnimation, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&bTurnTowardTarget, 1, 1);
}
}   // namespace f4m_14084bc10

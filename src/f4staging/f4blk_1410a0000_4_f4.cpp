// src/f4staging/f4blk_1410a0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x1410a40e0
namespace f4m_1410a40e0 {
extern long DAT_145c08e70;
extern const float DAT_142c4b198;
extern const float DAT_142c48d60;
extern const float DAT_142d65388;

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    long m_uiRefCount;
};

class CombatObject : public NiRefObject
{
};

class CombatTargetSelector;

class CombatController
{
public:
    void AddTargetSelector(CombatTargetSelector* apTargetSelector);
};

class ActorHandle
{
public:
    ActorHandle() : uiHandle(0) {}

    unsigned int uiHandle;
};

class SelectorFlags
{
public:
    SelectorFlags(unsigned int auiFlags) : uiFlags(auiFlags) {}

    unsigned int uiFlags;
};

class CombatTargetSelector : public CombatObject
{
public:
    enum PRIORITY
    {
        PRIORITY_NORMAL = 0
    };

    CombatTargetSelector(CombatController* apCombatController, PRIORITY aePriority)
        : pCombatController(apCombatController), ePriority(aePriority), Flags(1)
    {
        pCombatController->AddTargetSelector(this);
    }
    virtual ~CombatTargetSelector();

    CombatController* pCombatController;   // 10
    ActorHandle hTarget;                   // 18
    PRIORITY ePriority;                    // 1c
    SelectorFlags Flags;                   // 20
};

class AITimer
{
public:
    AITimer() : fStartTime(-3.402823466e+38f), fTargetTime(-3.402823466e+38f) {}

    float fStartTime;
    float fTargetTime;
};

class CombatTargetSelectorRandom : public CombatTargetSelector
{
public:
    CombatTargetSelectorRandom(CombatController* apCombatController, PRIORITY aePriority, float aChance, float aInterval);
    virtual ~CombatTargetSelectorRandom();

    AITimer UpdateTimer;   // 28
    float Chance;          // 30
    float Interval;        // 34
};

// src: PC_PDB_2019 0x1410a40e0
CombatTargetSelectorRandom::CombatTargetSelectorRandom(CombatController* apCombatController, CombatTargetSelector::PRIORITY aePriority, float aChance, float aInterval)
    : CombatTargetSelector(apCombatController, aePriority)
{
    float fChance = aChance > 0.01f ? aChance : 0.01f;
    Chance = fChance >= 1.0f ? 1.0f : fChance;
    Interval = aInterval > 0.03f ? aInterval : 0.03f;
}
}   // namespace f4m_1410a40e0

// @f4 0x1410a4490
namespace f4m_1410a4490 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
  union {
    __m128 position;
    NiPoint3 location;
  };
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  operator T *() const { return ptr; }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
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
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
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
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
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
class CombatTarget {
public:
  ActorHandle hTarget;
  char targetState[0xd0 - 4];
};
template <class T> class BSTArray {
public:
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  T &operator[](unsigned i) { return data[i]; }
};
class CombatGroup {
public:
  void *vptr;
  BSTArray<CombatTarget> targets;
};
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char handleState[0x68 - 0x48];
  ActorHandle hAttacker, hTarget;
  char cacheState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spReference;
  T *pObject;
  CombatHandlePtr(ActorHandle ahHandle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spReference);
    pObject = spReference.ptr;
  }
  operator T *() const { return pObject; }
};
class AITimer {
public:
  float fStart, fEnd;
};
namespace BSRandom {
int Int(int aMin, int aMax);
}
class CombatTargetSelector {
public:
  virtual ~CombatTargetSelector();
  static bool IsValidTarget(Actor *apAttacker, Actor *apTarget);
  void *pOwner;
  CombatController *pCombatController;
  ActorHandle hTarget;
  char selectorState[0x10 - 4];
};
class CombatTargetSelectorRandom : public CombatTargetSelector {
public:
  AITimer UpdateTimer;
  float Chance;
  float Interval;

private:
  ActorHandle PickRandomTarget() const;
};
// src: PC_PDB_2019 0x1410a4490
ActorHandle CombatTargetSelectorRandom::PickRandomTarget() const {
  ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker,
                                  pCombatController->hAttacker));
  ActorHandle target(hTarget);
  CombatGroup *pgroup = pCombatController->pCombatGroup;
  unsigned count = pgroup->targets.size;
  unsigned tries = count > 4 ? 4 : count;
  for (unsigned i = 0; i < tries; ++i) {
    CombatTarget *ptarget = &pgroup->targets[BSRandom::Int(0, count)];
    if (IsValidTarget(spattacker.actor, CombatHandlePtr<Actor>(ptarget->hTarget))) {
      target = ptarget->hTarget;
      break;
    }
  }
  return target;
}
}   // namespace f4m_1410a4490

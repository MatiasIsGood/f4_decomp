// src/f4staging/f4blk_141150000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <float.h>

// @f4 0x141150d00
namespace f4m_141150d00 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize,
                           unsigned auiAlignment, bool abAlignmentRequired);

struct CombatPathFlag {
  __int64 iFlags;
  CombatPathFlag(__int64 f) : iFlags(f) {}
};
template <class T> class CombatFlagsT {
public:
  T flags;
  template <class F> CombatFlagsT(const F &f) : flags(f.iFlags) {}
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    const unsigned left = _InterlockedDecrement(&refCount);
    if (!left)
      DeleteThis();
  }
};
template <class T> class IntrusivePtr {
public:
  T *ptr;
  IntrusivePtr() : ptr(0) {}
  IntrusivePtr(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRefCount();
  }
  IntrusivePtr(const IntrusivePtr &o) : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~IntrusivePtr() {
    if (ptr) {
      if (!_InterlockedDecrement(&ptr->refCount))
        ptr->DeleteThis();
    }
  }
  IntrusivePtr &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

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
  char behaviorState[0x48];
  void *pCombatState;
  struct Style {
    char combatParameters[0x1b4];
    float minHoverRange, maxHoverRange;
  };
  Style *pCombatStyle;
  char steering[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};

class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  void SetFailed(bool);
  void Ascend();
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

extern unsigned DAT_145ad9788, DAT_145ad9784;
extern Actor *DAT_145aa4388;
extern bool FUN_140d71d40(const Actor *);
extern void FUN_140d7f1f0(Actor *, const NiPoint3 &, TESObjectREFR *&,
                          TESObjectREFR *&);
extern TESObjectREFR *FUN_140d7f140(Actor *, const NiPoint3 &, bool, bool);
extern bool FUN_1403f73d0(const TESObjectREFR *);
class CombatPath : public NiRefObject {
public:
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void Start();
};
class CombatDisableActionController : public NiRefObject {
public:
  void *actionState;
  CombatDisableActionController(Actor *);
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0((MemoryManager *)DAT_1438cc980, size, 0, false);
  }
};
extern CombatPath *FUN_1411f8710(Actor *, TESObjectREFR *, int,
                                 CombatFlagsT<__int64>);
class CombatBehaviorLand {
public:
  IntrusivePtr<CombatPath> spPath;
  IntrusivePtr<CombatDisableActionController> spDisableActionController;
  float fDistance;
  void Enter();
};
struct AlignedPosition {
  union {
    __m128 vector;
    struct {
      float x, y, z, w;
    };
  };
  AlignedPosition(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
static inline float distanceSquared2D(const TESObjectREFR *marker,
                                      AlignedPosition position) {
  __m128 delta = _mm_sub_ps(marker->position, position.vector);
  return delta.m128_f32[0] * delta.m128_f32[0] +
         delta.m128_f32[1] * delta.m128_f32[1];
}
// src: PC_PDB_2019 0x141150d00
void CombatBehaviorLand::Enter() {
  if (DAT_145ad9788 <= 1 && DAT_145ad9784 <= 1) {
    CombatController *c = DAT_146a8c8f0->pController->pCombatController;
    ActorRef spattacker(
        ActorSource(c->spCachedAttacker, ActorHandle(c->hAttacker)));
    bool injured = FUN_140d71d40(spattacker.actor);
    const NiPoint3 &position =
        injured ? DAT_145aa4388->location : spattacker.actor->location;
    TESObjectREFR *marker = 0;
    if (fDistance != FLT_MAX && injured) {
      TESObjectREFR *pclosestLandMarker = 0;
      TESObjectREFR *pclosestCrashMarker = 0;
      FUN_140d7f1f0(spattacker.actor, position, pclosestLandMarker,
                    pclosestCrashMarker);
      if (pclosestCrashMarker &&
          distanceSquared2D(pclosestCrashMarker, position) <
              fDistance * fDistance)
        marker = pclosestCrashMarker;
      else if (pclosestLandMarker &&
               distanceSquared2D(pclosestLandMarker, position) <
                   fDistance * fDistance)
        marker = pclosestLandMarker;
    } else {
      TESObjectREFR *closest =
          FUN_140d7f140(spattacker.actor, position, true, injured);
      if (closest &&
          distanceSquared2D(closest, position) < fDistance * fDistance)
        marker = closest;
    }
    if (marker) {

      int type = FUN_1403f73d0(marker) ? 2 : 0;
      spPath = FUN_1411f8710(spattacker.actor, marker, type, CombatPathFlag(5));
      spPath.ptr->Start();
      spDisableActionController =
          new CombatDisableActionController(spattacker.actor);
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *t = DAT_146a8c8f0;
    t->SetFailed(true);
    t->Ascend();
  }
}
}   // namespace f4m_141150d00

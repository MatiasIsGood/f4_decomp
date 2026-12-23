// src/f4staging/f4blk_140e50000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e5dcd0
namespace f4m_140e5dcd0 {
class AIProcess;
class Actor;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float SqrLength() const { return x * x + y * y + z * z; }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
};
extern const NiPoint3 DAT_1438487e0;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;

  void Delete() throw() { DeleteThis(); }
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      Delete();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &o) { handle = o.handle; }
  bool operator==(const BSPointerHandle &o) const { return handle == o.handle; }
};

class TESForm {
public:
  virtual ~TESForm();
  char formBase[8];
  unsigned flags, formID;
  bool TestFlag(unsigned bit) const { return (flags >> bit) & 1; }
  unsigned short changeFlags;
  unsigned char formType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xa0];
  NiPoint3 location;
  Actor *AsActor() {
    return formType == 65 ? reinterpret_cast<Actor *>(this) : 0;
  }
  bool IsDead(bool essential) const {
    typedef bool (*IsDeadFn)(const TESObjectREFR *, bool);
    return (*reinterpret_cast<IsDeadFn *const *>(this))[192](this, essential);
  }
};
class ActorState {};
class Actor : public TESObjectREFR {
public:
  char actorBase[0x128 - 0xe0];
  ActorState state;
  char actorData[0x300 - 0x129];
  AIProcess *currentProcess;
};
class TESPackage {
public:
  char packageForm[0x22];
  unsigned char procedureType;
};
class AIProcess {
  char packageData[0xbc];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hTarget;
  void ProcessAccompany_High(Actor *apActor);

public:
  NiPoint3 GetCurrentDestinationCoordinate(Actor *, bool) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  NiPointer(const NiPointer &o) throw() : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

// One slot of the handle manager's table.
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T Object;
  // Resolves a handle; a stale handle is cleared.
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.handle = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

extern class TESPackage *FUN_140e2a710(AIProcess *self) throw();
extern bool FUN_140e6fe70(AIProcess *self, class Actor *apActor) throw();
extern bool FUN_1403fb1a0(TESObjectREFR const *self, unsigned int aId,
                          bool abSkipRefHandleCheck) throw();
extern class TESObjectCELL *FUN_140e29b00(AIProcess *self,
                                          class Actor *apActor) throw();
extern class TESWorldSpace *FUN_140e29cb0(AIProcess *self,
                                          class Actor *apActor) throw();
extern int FUN_14071d430(TESPackage *self) throw();
extern bool FUN_140daf7c0(Actor const *self) throw();
extern float FUN_14040f6f0(TESObjectREFR const *self,
                           class TESObjectREFR const *apRef, bool abDisabled,
                           bool abSameSpace, bool abDiffZHeight) throw();
extern void FUN_140e2a800(AIProcess *self, class Actor *apActor,
                          int ainumb) throw();
extern bool FUN_140daf800(Actor const *self) throw();
extern unsigned short FUN_140e23040(ActorState const *self) throw();
extern bool FUN_140e22fe0(ActorState *self, unsigned short anMoveMode) throw();
extern bool FUN_140dae3f0(Actor *self, class NiPoint3 const &aGoalLocation,
                          class TESObjectCELL *apCell,
                          class TESWorldSpace *apWorldSpace,
                          float afTargetRadius,
                          class BSPathingAvoidNodeArray *apAvoidNodes) throw();

// src: PC_PDB_2019 0x140e5dcd0
void AIProcess::ProcessAccompany_High(Actor *apActor) {
  TESPackage *package = FUN_140e2a710(this);
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(hTarget,
                                                                  sptarget);
  if (!package || (package->procedureType & 1))
    return;
  if (!sptarget.ptr || !sptarget.ptr->AsActor()) {
    FUN_140e6fe70(this, apActor);
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(hTarget,
                                                                    sptarget);
    if (!sptarget.ptr || (!sptarget.ptr->AsActor() &&
                          !FUN_1403fb1a0(apActor, sptarget.ptr->formID, false)))
      goto noTarget;
  }
  {
    Actor *target = sptarget.ptr->AsActor();
    if (!target)
      return;
    AIProcess *process = target->currentProcess;
    if (!process || !FUN_140e2a710(process))
      return;
    NiPoint3 TargetCoordinate =
        process->GetCurrentDestinationCoordinate(target, true);
    TESObjectCELL *cell = FUN_140e29b00(process, target);
    TESWorldSpace *world = FUN_140e29cb0(process, target);
    if (target->IsDead(false) || target->TestFlag(11))
      goto noTarget;
    struct {
      NiPoint3A actor, target;
    } goals;
    goals.actor = DAT_1438487e0;
    NiPoint3 actorDelta = TargetCoordinate - apActor->location;
    NiPoint3 targetDelta = TargetCoordinate - target->location;
    NiPoint3 actorOffset = target->location - apActor->location;
    goals.target = DAT_1438487e0;
    NiPoint3 delta = goals.target - goals.actor;
    float follow = static_cast<float>(FUN_14071d430(package));
    float radiusSq = follow * follow;
    float goalSeparation = delta.SqrLength();
    if (FUN_140daf7c0(apActor) &&
        (!(actorDelta.SqrLength() >= targetDelta.SqrLength() &&
           actorOffset.SqrLength() >= radiusSq))) {
      follow += 300.0f;
      if (FUN_14040f6f0(apActor, target, false, false, true) > follow * follow)
        FUN_140e2a800(this, apActor, -1);
    } else if (!FUN_140daf800(apActor) && goalSeparation > radiusSq) {
      FUN_140e22fe0(&apActor->state, FUN_140e23040(&target->state));
      FUN_140dae3f0(apActor, goals.actor, cell, world, follow, 0);
    }
  }
  return;
noTarget:
  FUN_140e2a800(this, apActor, 1);
  FUN_140daf7c0(apActor);
}
}   // namespace f4m_140e5dcd0

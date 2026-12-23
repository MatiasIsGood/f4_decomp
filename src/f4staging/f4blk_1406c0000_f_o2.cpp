// src/f4staging/f4blk_1406c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406cf170
namespace f4m_1406cf170 {
class Actor;
class TESPackage;
class AIProcess;
class TESObjectREFR;
class IPackageDataAIWorldLocationHandle;
class ObjectListIterInterface;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  bool operator==(const BSUntypedPointerHandle &rhs) const {
    return value == rhs.value;
  }
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  struct Methods {
    void *formMethods[249];
    void (*GetUp)(Actor *);
  } *methods;
  char formState[8];
  unsigned formFlags;
  char formID[6];
  unsigned char formType;
  char formTail[5];
  BSHandleRefObject handle;
  bool TestFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
};
class Actor;
static inline Actor *AsActor(TESObjectREFR *ref);
class ActorState {
public:
  struct Methods {
    void *stateMethods[35];
    void (*SetSitSleepState)(ActorState *, int);
    int (*GetSitSleepState)(ActorState *);
  } *methods;
};
class Actor : public TESObjectREFR {
public:
  char refState[0x128 - sizeof(TESObjectREFR)];
  ActorState actorState;
  char characterData[0x300 - 0x128 - sizeof(ActorState)];
  AIProcess *pCurrentProcess;
  ActorHandle GetActorHandle() throw();
};
static inline Actor *AsActor(TESObjectREFR *ref) {
  return ref->formType == 0x41 ? static_cast<Actor *>(ref) : 0;
}
extern bool FUN_14000ab60(ObjectHandle &, TESObjectREFR *&) throw();
class RefPointer {
public:
  TESObjectREFR *ptr;
  explicit RefPointer(ObjectHandle &h) throw() {
    TESObjectREFR *resolved = 0;
    FUN_14000ab60(h, resolved);
    ptr = resolved;
  }
  ~RefPointer() throw() {
    if (ptr)
      ptr->handle.DecRefCount();
  }
};

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package)
      : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &) throw();
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual void TargetMethod8();
  virtual void TargetMethod9();
  virtual void TargetMethod10();
  virtual ObjectListIterInterface *GetObjectList() throw();
};
class ObjectListItem : public IAITarget {
public:
  char itemData[40];
};
template <class T> class BSTArrayIterator {
public:
  T *current;
};
template <class T> class BSTArrayConstIterator {
public:
  const T *current;
};
class ObjectListIterInterface {
public:
  BSTArrayIterator<ObjectListItem> Begin() throw();
  BSTArrayConstIterator<ObjectListItem> End() const throw();
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};
class IPackageDataAIWorldLocationHandle : public IAITarget,
                                          public IPackageData {};
class DistanceData : public IPackageData {
public:
  float value;
};
class CountData : public IPackageData {
public:
  int value;
};

struct WorldLocation {
  struct Methods {
    void *locationMethods[11];
    float (*GetRadius)(const WorldLocation *);
  } *methods;
};
class EscortedActorArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  __forceinline unsigned Find(const ObjectHandle &handle,
                              unsigned startIndex = 0) const {
    unsigned found = ~0u;
    for (unsigned i = startIndex; i < size && found == ~0u; ++i) {
      if (static_cast<ActorHandle *>(data)[i].value == handle.value)
        found = i;
    }
    return found;
  }
};
struct BGSProcedureEscortExecState {
  void *methods;
  const WorldLocation *pDestination;
  EscortedActorArray EscortedActorsA;
};
class BGSPackageDataList;
struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureEscortExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *FUN_1406c09e0(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
};
extern int FUN_140db8920(const Actor *) throw();
extern bool FUN_140d79b00(Actor *, bool) throw();
extern TESPackage *FUN_140e2a710(AIProcess *) throw();
extern void FUN_140e2a300(AIProcess *, bool) throw();
extern unsigned FUN_1406d16c0(EscortedActorArray *, ActorHandle &&) throw();
class AIProcess {
public:
  void SetTarget(Actor *, ObjectHandle) throw();
};
extern const ObjectHandle DAT_1438cce04;
extern TESObjectREFR *DAT_145aa4388;
extern Actor *DAT_1459d6fd0;

class BGSProcedureEscort : public BGSProcedureBase {
  IPackageData *Param(const BGSProcessContext &context, unsigned index) const
      throw() {
    return Parameters.FUN_1406c09e0(index, context.Data());
  }

protected:
  void CreateFollower(Actor &, Actor &, IPackageDataAIWorldLocationHandle *,
                      TESPackage *, float, float, bool) const throw();
  void InitFollowers(BGSProcessContext &) const throw();
};

// src: PC_PDB_2019 0x1406cf170
void BGSProcedureEscort::InitFollowers(BGSProcessContext &arContext) const
    throw() {
  Actor &leader = *arContext.package->actor;
  if (FUN_140db8920(&leader) <= 1) {
    int state = leader.actorState.methods->GetSitSleepState(&leader.actorState);
    if (FUN_140d79b00(&leader, false))
      leader.methods->GetUp(&leader);
    else if (state != 0)
      return;
  } else {
    leader.actorState.methods->SetSitSleepState(&leader.actorState, 0);
  }
  AIProcess *process = leader.pCurrentProcess;
  if (!process)
    return;
  TESPackage *running = FUN_140e2a710(process);
  BGSProcedureEscortExecState *state = arContext.state;
  TargetData *target = static_cast<TargetData *>(Param(arContext, 0));
  CountData *count = static_cast<CountData *>(Param(arContext, 1));
  DistanceData *minData = static_cast<DistanceData *>(Param(arContext, 4));
  float minRadius =
      minData ? minData->value
              : state->pDestination->methods->GetRadius(state->pDestination);
  DistanceData *maxData = static_cast<DistanceData *>(Param(arContext, 5));
  float maxRadius =
      maxData ? maxData->value
              : state->pDestination->methods->GetRadius(state->pDestination) +
                    100.0f;
  int remaining = (count ? count->value : 1) - state->EscortedActorsA.size;
  ObjectHandle preferred = DAT_1438cce04;
  TargetContext targContext(leader, arContext.package->package);
  ObjectListIterInterface *list = target->GetObjectList();
  if (list) {
    BSTArrayIterator<ObjectListItem> iter = list->Begin();
    BSTArrayConstIterator<ObjectListItem> end = list->End();
    for (; iter.current != end.current && remaining > 0; ++iter.current) {
      ObjectHandle htarget = iter.current->GetTarget(targContext);
      RefPointer sptarget(htarget);
      if (!sptarget.ptr)
        continue;
      Actor *follower = AsActor(sptarget.ptr);
      if (!follower || follower->TestFlag(11) || follower->TestFlag(5) ||
          follower == &leader || state->EscortedActorsA.Find(htarget) != ~0u)
        continue;
      FUN_1406d16c0(&state->EscortedActorsA, follower->GetActorHandle());
      --remaining;
      if (sptarget.ptr == DAT_145aa4388) {
        preferred = htarget;
        FUN_140e2a300(process, true);
      } else {
        IPackageDataAIWorldLocationHandle *destination =
            static_cast<IPackageDataAIWorldLocationHandle *>(
                Param(arContext, 2));
        IPackageData *ride = Param(arContext, 6);
        CreateFollower(*follower, leader, destination, running, minRadius,
                       maxRadius, ride ? ride->Boolean() : false);
        if (preferred == DAT_1438cce04)
          preferred = htarget;
      }
    }
  } else {
    TargetContext targContext2(leader, arContext.package->package);
    ObjectHandle href = target->GetTarget(targContext2);
    RefPointer spref(href);
    if (!spref.ptr)
      return;
    Actor *follower = AsActor(spref.ptr);
    if (follower) {
      FUN_1406d16c0(&state->EscortedActorsA, follower->GetActorHandle());
      process->SetTarget(&leader, href);
      if (follower == DAT_1459d6fd0)
        FUN_140e2a300(process, true);
    }
  }
}
}   // namespace f4m_1406cf170

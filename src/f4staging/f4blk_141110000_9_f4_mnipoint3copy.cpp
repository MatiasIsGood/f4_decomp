// src/f4staging/f4blk_141110000_9_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "Actor.h"
#include "AITimer.h"
#include "NiPointer.h"
#include <float.h>
#include <new>

// @f4 0x141119290
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141119290 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return static_cast<Actor *>(spSmartPointerOut) != 0;
}

extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle() {
    handle.iBits = (ptr ? DAT_1438cce04 : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
};


class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
};
// The member returns its location in the caller's buffer passed after this.
extern BGSWorldLocation *FUN_14040bcb0(const TESObjectREFR *, BGSWorldLocation *);

extern float DAT_145ac7a08;
class CombatState {
public:
  char trackingState[0x22];
  bool bTargetKnown;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  char behaviorState[0x18];
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}
template <class T> class CombatFlagsT {
public:
  T flags;
};

class CombatPath : public NiRefObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void Start();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual void vf17();
  virtual void vf18();
  virtual void vf19();
  virtual void vf20();
  virtual void Initialize(CombatFlagsT<__int64> parameters);
};
class CombatPathingSearchPolicyStandard {
public:
  void *pState, *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};
class CombatPathingRequest {
public:
  // Slot zero receives the free-storage flag after the final release.
  virtual void *ScalarDeletingDestructor(unsigned flags);
  long refs;
};
template<class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *const &value) {
    if (value && !_InterlockedDecrement(&value->refs))
      value->ScalarDeletingDestructor(1);
  }
};
template <class T, template<class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    Policy<T>::Release(ptr);
  }
};
template <class T> struct CombatPathRequest {
  BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> spRequest;
};
template <class Goal, class Search = CombatPathingSearchPolicyStandard> class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequest> {
public:
  Goal GoalData;
  Search SearchData;
  CombatPathRequestGeneric(const Goal &goal, const Search &search)
      : GoalData(goal), SearchData(search) {}
};
extern const float DAT_142d79a04;
class CombatPathDestinationLocation {
public:
  BGSWorldLocation Destination;
  float fRadius;
  explicit CombatPathDestinationLocation(const BGSWorldLocation &l,
                                         float radius = DAT_142d79a04)
      : Destination(l), fRadius(radius) {}
};
struct CombatPathingGoalPolicy {
  class CombatPathingSearch *pSearch;
  CombatPathingGoalPolicy() : pSearch(0) {}
};
class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy {
public:
  NiPoint3 StartLocation, GoalLocation;
  float fFlankDistance;
  CombatPathingGoalPolicyFlankDistant(float distance)
      : StartLocation(NiPoint3::ZERO), GoalLocation(NiPoint3::ZERO),
        fFlankDistance(distance) {}
};
typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant>
    FlankRequest;
extern bool FUN_1411f9580(Actor *, CombatFlagsT<__int64>);
extern bool FUN_1411f96f0(Actor *, CombatFlagsT<__int64>);
// The four path constructors copy the same request and destination after their different bases.
template <size_t BaseSize> struct FlankPathLayout {
  const void *vtable;
  char pathState[BaseSize - sizeof(void *)];
  FlankRequest Request;
  CombatPathDestinationLocation Destination;

  __forceinline void Init(const FlankRequest &request,
                          const CombatPathDestinationLocation &destination,
                          const void *derivedTable) {
    Request.spRequest.ptr = request.spRequest.ptr;
    CombatPathingRequest *held = request.spRequest.ptr;
    if (held)
      _InterlockedIncrement(&held->refs);
    Request.GoalData = request.GoalData;
    Request.SearchData = request.SearchData;
    Destination = destination;
    vtable = derivedTable;
  }
};

typedef FlankPathLayout<0xd0> SharedCoveredFlankPath;
typedef FlankPathLayout<0x78> CoveredFlankPath;
typedef FlankPathLayout<0x98> SharedFlankPath;
typedef FlankPathLayout<0x40> StandardFlankPath;

extern void FUN_140860220(void *, Actor *, CombatFlagsT<__int64>);
extern const char DAT_142d6cf28[];
// The shared covered path constructor returns the object passed in the first register.
// @f4-second-body 0x141122c40
CombatPath *FUN_141122c40(void *storage, Actor *actor, const FlankRequest *request,
                          const CombatPathDestinationLocation *destination,
                          CombatFlagsT<__int64> parameters) {
  FUN_140860220(storage, actor, parameters);
  static_cast<SharedCoveredFlankPath *>(storage)->Init(*request, *destination, DAT_142d6cf28);
  return static_cast<CombatPath *>(storage);
}

extern void FUN_1408ab4a0(void *, Actor *, CombatFlagsT<__int64>);
extern const char DAT_142d6cd28[];
// The covered path constructor returns the object passed in the first register.
// @f4-second-body 0x1411236b0
CombatPath *FUN_1411236b0(void *storage, Actor *actor, const FlankRequest *request,
                          const CombatPathDestinationLocation *destination,
                          CombatFlagsT<__int64> parameters) {
  FUN_1408ab4a0(storage, actor, parameters);
  static_cast<CoveredFlankPath *>(storage)->Init(*request, *destination, DAT_142d6cd28);
  return static_cast<CombatPath *>(storage);
}

extern void FUN_140860350(void *, Actor *, CombatFlagsT<__int64>);
extern const char DAT_142d6ce28[];
// The shared path constructor returns the object passed in the first register.
// @f4-second-body 0x141123180
CombatPath *FUN_141123180(void *storage, Actor *actor, const FlankRequest *request,
                          const CombatPathDestinationLocation *destination,
                          CombatFlagsT<__int64> parameters) {
  FUN_140860350(storage, actor, parameters);
  static_cast<SharedFlankPath *>(storage)->Init(*request, *destination, DAT_142d6ce28);
  return static_cast<CombatPath *>(storage);
}

extern void FUN_1411d8e50(void *, Actor *, CombatFlagsT<__int64>);
extern const char DAT_142d6cc28[];
// The standard path constructor returns the object passed in the first register.
// @f4-second-body 0x141123bd0
CombatPath *FUN_141123bd0(void *storage, Actor *actor, const FlankRequest *request,
                          const CombatPathDestinationLocation *destination,
                          CombatFlagsT<__int64> parameters) {
  FUN_1411d8e50(storage, actor, parameters);
  static_cast<StandardFlankPath *>(storage)->Init(*request, *destination, DAT_142d6cc28);
  return static_cast<CombatPath *>(storage);
}

// @f4-second-body 0x14111e980
CombatPath *FUN_14111e980(Actor *apActor, const FlankRequest &arRequest,
                          const CombatPathDestinationLocation &arDestination,
                          CombatFlagsT<__int64> aParameters) {
  CombatPath *path;
  if (FUN_1411f9580(apActor, aParameters)) {
    if (FUN_1411f96f0(apActor, aParameters)) {
      void *storage = MemoryManager::Instance().Allocate(sizeof(SharedCoveredFlankPath), 0, false);
      path = storage ? FUN_141122c40(storage, apActor, &arRequest, &arDestination, aParameters) : 0;
    } else {
      void *storage = MemoryManager::Instance().Allocate(sizeof(CoveredFlankPath), 0, false);
      path = storage ? FUN_1411236b0(storage, apActor, &arRequest, &arDestination, aParameters) : 0;
    }
  } else {
    if (FUN_1411f96f0(apActor, aParameters)) {
      void *storage = MemoryManager::Instance().Allocate(sizeof(SharedFlankPath), 0, false);
      path = storage ? FUN_141123180(storage, apActor, &arRequest, &arDestination, aParameters) : 0;
    } else {
      void *storage = MemoryManager::Instance().Allocate(sizeof(StandardFlankPath), 0, false);
      path = storage ? FUN_141123bd0(storage, apActor, &arRequest, &arDestination, aParameters) : 0;
    }
  }
  // Initialization runs unconditionally after the four construction branches.
  path->Initialize(aParameters);
  return path;
}
extern const float DAT_142c52e94;
struct BSPathingAvoidNode {
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  unsigned eType;
  BSPathingAvoidNode(const NiPoint3 &p, float radius)
      : Point1(p), fRadius(radius), fCost(DAT_142c52e94), eType(0) {}
};
extern void FUN_1411da540(CombatPath *, const BSPathingAvoidNode &);
extern bool FUN_140d89f00(const Actor *);
extern float FUN_14123c440(Actor *, Actor *);
struct CommandFlag {
  unsigned flags;
  explicit CommandFlag(unsigned value) : flags(value) {}
};
struct CommandOptions {
  unsigned flags;
  CommandOptions(const CommandFlag &flag) : flags(flag.flags) {}
};

class CombatDisableAimController : public NiRefObject {
public:
  enum PRIORITY { FlankPriority = 5 };
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void Update();
  char command[0x24];
  unsigned Flags;
  AITimer UpdateTimer;
  bool IsClear(unsigned bit) const { return ((~(Flags >> bit)) & 1) != 0; }
  CombatDisableAimController(void *, unsigned, CommandOptions);
  // The caller checks for allocation failure before calling the constructor.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class CombatBehaviorFlankDistant {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableAimController> spAimController;
  void Enter();
};
// src: PC_PDB_2019 0x141119290
void CombatBehaviorFlankDistant::Enter() {
  CombatController *c = CurrentController();
  ActorRef spattacker(ActorSource(c->spCachedAttacker, ActorHandle(c->hAttacker)));
  if (FUN_140d89f00(spattacker.actor) ||
      !CurrentController()->pCombatState->bTargetKnown) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
    return;
  }
  c = CurrentController();
  ActorRef sptarget(ActorSource(c->spCachedTarget, ActorHandle(c->hTarget)));
  float distance = FUN_14123c440(spattacker.actor, sptarget.actor);
  BGSWorldLocation location;
  CombatPathDestinationLocation destination(*FUN_14040bcb0(sptarget.actor, &location));
  CombatFlagsT<__int64> parameters = {0x10005};
  CombatPath *path =
      FUN_14111e980(spattacker.actor,
                    FlankRequest(CombatPathingGoalPolicyFlankDistant(distance),
                                 CombatPathingSearchPolicyStandard()),
                    destination, parameters);
  spPath = path;
  FUN_1411da540(spPath,
                BSPathingAvoidNode(sptarget.actor->data.Location, distance));
  spPath->Start();
  spAimController = new CombatDisableAimController(
      CurrentController(), CombatDisableAimController::FlankPriority,
      CommandFlag(0));
  CombatDisableAimController *aim = spAimController;
  if (DAT_145ac7a08 - aim->UpdateTimer.fStartTime >=
          aim->UpdateTimer.fTargetTime &&
      aim->IsClear(1))
    aim->Update();
}
}   // namespace f4m_141119290
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141119800
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")
namespace f4m_141119800 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  // Q14: Request copies retain the incoming pointer before committing the reference.
  void Attach(T *p) {
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  NiPointer(T *p) : ptr(p) { Attach(p); }
  NiPointer(const NiPointer &o) : ptr(o.ptr) { Attach(ptr); }
  void Release(T *p) {
    if (p)
      p->DecRefCount();
  }
  ~NiPointer() { Release(ptr); }
  NiPointer &operator=(T *p) {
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
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle() {
    handle.iBits = (ptr ? DAT_1438cce04 : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char trackingState[0x22];
  bool bTargetKnown;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  class CombatInventory *pCombatInventory;
  void *pCombatBlackboard, *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};

class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(T f) : flags(f) {}
};

template <class T> inline void *AllocateObject() {
  return MemoryManager::Instance().Allocate(sizeof(T), 0, false);
}

class CombatTargetLocationSearch : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
};
class CombatFlankingSearchData : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
  NiPoint3 StartLocation, GoalLocation, StartDirection, ChosenLocation;
  float fStartAngle, fGoalAngle, fCurrentAngle, fStartDistance, fFlankDistance, fRange;
  unsigned uiDirection;
  CombatFlankingSearchData(float afFlankDistance, float afRange);
};

class BSPathingAvoidNode {
public:
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  unsigned eType;
};
class CombatPath : public NiRefObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void Start();
  void AddAvoidNode(const BSPathingAvoidNode &);
};

class BSNavmeshInfo;
struct BSFastNavmeshTriHandle {
  BSNavmeshInfo *pNavmeshInfo;
  unsigned short iTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &o)
      : pNavmeshInfo(o.pNavmeshInfo), iTriangle(o.iTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicy {
public:
  CombatNavmeshSearch *pSearch;
  CombatPathingGoalPolicy() : pSearch(0) {}
};
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
  BSFastNavmeshTriLocation Goal;
};

class CombatPathingGoalPolicyDistract : public CombatPathingGoalPolicyLocation {
public:
  NiPointer<CombatFlankingSearchData> spSearchData;
  CombatPathingGoalPolicyDistract(CombatFlankingSearchData *data) : spSearchData(data) {}
};
struct CombatPathingSearchPolicyStandard {
  CombatNavmeshSearch *pSearch;
  class CombatPathingRequest *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pSearch(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};

extern const char DAT_14374dd40[];
struct NodeTable;
struct CopyKV;
extern void FUN_14085cfa0(NodeTable *, unsigned);
extern void FUN_140861d80(NodeTable *);
extern void FUN_1408592b0(const NodeTable *, const CopyKV &);
struct NodeTable {
  unsigned hashPolicy, capacity, freeCount, freeOffset;
  const void *sentinel;
  void *storagePolicy;
  void *entries;
  NodeTable() : capacity(0), freeCount(0), freeOffset(0), sentinel(DAT_14374dd40), entries(0) {}
  NodeTable(unsigned size) { FUN_14085cfa0(this, size); }
  ~NodeTable() { FUN_140861d80(this); }
};
struct NodeMap;
struct CopyKV {
  NodeMap *destination;
  CopyKV(NodeMap *map) : destination(map) {}
};
struct NodeMap {
  void *keyPolicy;
  NodeTable table;
  NodeMap() {}
  NodeMap(const NodeMap &other) : table(0) { FUN_1408592b0(&other.table, CopyKV(this)); }
};
template <class T> class SearchReference {
public:
  T *ptr;
  SearchReference(T *p = 0) : ptr(p) {
    if (p)
      p->IncRefCount();
  }
  ~SearchReference() {
    if (ptr && !_InterlockedDecrement(reinterpret_cast<long *>(&ptr->m_uiRefCount)))
      ptr->DeleteThis();
  }
};
class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
  NiPointer<CombatFlankingSearchData> spSearchData;
  NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
  CombatPathingSearchPolicyFlank(const CombatPathingSearchPolicyStandard &p,
                                 CombatFlankingSearchData *data, const struct NodeMap &nodes)
      : CombatPathingSearchPolicyStandard(p), spSearchData(data), NodeMap(nodes) {}
  struct NodeMap NodeMap;
};
class CombatPathingSearchPolicyDistract : public CombatPathingSearchPolicyFlank {
public:
  CombatPathingSearchPolicyDistract(const CombatPathingSearchPolicyStandard &p,
                                    CombatFlankingSearchData *data, const struct NodeMap &nodes)
      : CombatPathingSearchPolicyFlank(p, data, nodes) {}
};
// The local policy rereads each owner on final release. Request copies release a saved pointer.
struct DistractSearch : CombatPathingSearchPolicyStandard {
  SearchReference<CombatFlankingSearchData> spSearchData;
  SearchReference<CombatTargetLocationSearch> spTargetLocationSearch;
  struct NodeMap NodeMap;
  DistractSearch(CombatFlankingSearchData *data) : spSearchData(data) {}
};
class CombatPathingRequest {
public:
  // Slot zero receives the free-storage flag after the final release.
  virtual void *ScalarDeletingDestructor(unsigned flags);
  long refs;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *value) {
    if (value && !_InterlockedDecrement(&value->refs))
      value->ScalarDeletingDestructor(1);
  }
};
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() { Policy<T>::Release(ptr); }
};
template <class T> struct CombatPathRequest {
  BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> spRequest;
};
template <class Goal, class Search>
class CombatPathRequestGeneric : CombatPathRequest<CombatPathingRequest> {
public:
  Goal GoalData;
  Search SearchData;
  CombatPathRequestGeneric(const Goal &goal, const DistractSearch &search,
                           CombatFlankingSearchData *data)
      : GoalData(goal), SearchData(search, data, search.NodeMap) {}
};
class CombatPathDestinationActor {
public:
  void *pRef;
  char data[0x30];
  float fHeight;
  CombatPathDestinationActor(Actor *, float);
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>
    DistractRequest;
extern CombatPath *FUN_14111e5c0(Actor *, const DistractRequest &,
                                 const CombatPathDestinationActor &, CombatFlagsT<__int64>);
class CombatPathUtilities {
public:
  static BSPathingAvoidNode CreateActorAvoidNode(const Actor &, float);
};
class CombatAIFormulas {
public:
  static float CalcDistractDistance(Actor *, Actor *);
};
class CombatAimController : public NiRefObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void Update();

  enum PRIORITY { kDistract = 2 };
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget;
  PRIORITY ePriority, eCurrentPriority;
  unsigned uiOwnerID;
  CombatFlagsT<int> Flags;
  AITimer UpdateTimer;
  bool IsClear(unsigned bit) const { return ((~(static_cast<unsigned>(Flags.flags) >> bit)) & 1) != 0; }
};
class CombatDisableAimController : public CombatAimController {
public:
  CombatDisableAimController(CombatController *, PRIORITY, CombatFlagsT<int>);
  // Allocation failure skips construction.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
extern float DAT_145ac7a08;
extern const float DAT_142d79a04, DAT_142c4b1f4, DAT_14371f910;
class CombatBehaviorDistract {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableAimController> spAimController;
  NiPointer<CombatFlankingSearchData> spSearchData;
  AITimer UpdateTimer;
  void Enter();
};

// src: PC_PDB_2019 0x141119800
void CombatBehaviorDistract::Enter() {
  CombatController *c = CurrentController();
  if (c->pCombatState->bTargetKnown) {
    ActorRef spattacker(ActorSource(c->spCachedAttacker, ActorHandle(c->hAttacker)));
    c = CurrentController();
    ActorRef sptarget(ActorSource(c->spCachedTarget, ActorHandle(c->hTarget)));
    float distance = CombatAIFormulas::CalcDistractDistance(spattacker.actor, sptarget.actor);
    spSearchData =
        new (AllocateObject<CombatFlankingSearchData>()) CombatFlankingSearchData(distance, 0.0f);
    CombatPathDestinationActor destination(sptarget.actor, DAT_142d79a04);
    CombatPathingGoalPolicyDistract goalPolicy(spSearchData.ptr);
    // Both policies start with the same search data and an empty target search.
    CombatFlankingSearchData *data = spSearchData.ptr;
    DistractSearch searchPolicy(data);
    CombatFlagsT<__int64> parameters(0xd0005);
    CombatPath *path = FUN_14111e5c0(
        spattacker.actor, DistractRequest(goalPolicy, searchPolicy, data), destination, parameters);
    spPath = path;
    CombatPath *currentPath = spPath.ptr;
    currentPath->AddAvoidNode(
        CombatPathUtilities::CreateActorAvoidNode(*sptarget.actor, DAT_142c4b1f4));
    spPath.ptr->Start();
    spAimController =
        new CombatDisableAimController(CurrentController(), CombatAimController::kDistract, 0);
    CombatDisableAimController *aim = spAimController.ptr;
    if (DAT_145ac7a08 - aim->UpdateTimer.fStartTime >= aim->UpdateTimer.fTargetTime &&
        aim->IsClear(1))
      aim->Update();
    const float interval = DAT_14371f910;
    UpdateTimer.fStartTime = DAT_145ac7a08;
    UpdateTimer.fTargetTime = interval;
  } else {
    DAT_146a8c8f0->Ascend();
  }
}
}   // namespace f4m_141119800
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_CTOR_SPECIAL_MEMBERS")

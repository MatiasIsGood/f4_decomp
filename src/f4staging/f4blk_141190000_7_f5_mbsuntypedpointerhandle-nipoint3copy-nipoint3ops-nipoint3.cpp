// src/f4staging/f4blk_141190000_7_f5_mbsuntypedpointerhandle-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "AITimer.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <new>
#include <math.h>

// @f4 0x1411971c0
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1411971c0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern const ActorHandle DAT_1438cce04;
// Each lookup reads a separate copy of the controller handle.
struct ActorHandleCopy : ActorHandle {
  ActorHandleCopy(const ActorHandle &h) { iBits = h.iBits; }
  ActorHandleCopy(const ActorHandleCopy &h) { iBits = h.iBits; }
};
struct ActorSource {
  Actor *direct;
  ActorHandleCopy handle;
  ActorSource(Actor *a, const ActorHandle &h) : direct(a), handle(a ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class CombatGroup;
class CombatController {
public:
  char state[0x40];
  CombatGroup *pCombatGroup;
  char state2[0x68 - 0x48];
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
  struct StackEntry {
    unsigned __int64 node;
    unsigned offset, state;
  };
  struct Stack {
    char *data;
    void *allocator;
    unsigned capacity, size;
    union {
      StackEntry *entries;
      StackEntry local[1];
    };
  };
  char executionState[0x128];
  struct BehaviorCursor {
    Stack *frames;
    unsigned index, depth;
  } current;
  char controllers[0x158 - 0x138];
  BehaviorCursor GetCurrent() const { return current; }
  unsigned Priority() const {
    BehaviorCursor cursor = GetCurrent();
    Stack *stack = cursor.frames;
    const StackEntry *entries = (stack->capacity & 0x80000000) ? stack->local : stack->entries;
    struct SearchState {
      char state[0x2c];
      unsigned priority;
    };
    return reinterpret_cast<SearchState *>(stack->data + entries[cursor.index].offset)->priority;
  }
  CombatBehaviorController *pController;
  CombatController *GetCombatController() const { return pController->pCombatController; }
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

class BGSWorldLocation {
public:
  NiPoint3 Point;
  void *pSpace;
  BGSWorldLocation() {}
  BGSWorldLocation(const NiPoint3 &p, void *s) : Point(p), pSpace(s) {}
};
class CombatSearchLocation {
public:
  BGSWorldLocation WorldLoc;
  ActorHandle hActor;
  int eType;
  float fTimeStamp;
  float fRadius;
  float Radius() const { return fRadius; }
  unsigned uiFlags;
};

class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange(float a, float b) : fMinRange(a), fMaxRange(b) {}
};
template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(const T &f) : flags(f) {}
  void SetUpperParameter(unsigned parameter) {
    flags = (flags & 0xffffffffffffULL) | (static_cast<unsigned __int64>(parameter) << 48);
  }
};
class CombatCoverSearchData {
public:
  ActorHandle hActor;
  CombatFlagsT<int> Flags;
  CombatRange OptimalRange, MaximumRange;
  float fActorRadius, fActorHighAttackOffset, fActorLowAttackOffset, fActorSpeed;
  unsigned char ucCoverHeights[8];
  NiPoint3 ActorLocation, ThreatLocation, ThreatAimLocation;
  struct {
    void *allocator;
    void *data;
    unsigned capacity, size;
  } SecondaryThreatArray;
  void *spAimController;
  CombatCoverSearchData(CombatController *, CombatFlagsT<int>, const CombatRange &, const CombatRange &);
  ~CombatCoverSearchData();
};
class CombatCoverSearch : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
  char searchState[0x4];
  unsigned uiFlags;
  char searchParameters[0x4c - 0x18];
  NiPoint3 location;
  NiPoint3 offset;
  char searchResults[0x178 - 0x64];
  CombatCoverSearch(const CombatCoverSearchData &);
};
class CombatCoverSearchResult : public NiRefObject {
public:
  char resultState[0x20 - 0x10];
  CombatCoverSearchResult(CombatCoverSearch *);
};
template <class T> inline void *AllocateObject() {
  return MemoryManager::Instance().Allocate(sizeof(T), 0, false);
}

class CombatPathingRequest {
public:
  // The final release calls slot zero with the free-storage flag.
  virtual void *ScalarDeletingDestructor(unsigned flags);
  long refs;
  char state[0xba - 12];
  unsigned short flags;
};
class CombatPath : public NiRefObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void Start();
  virtual void Rotate();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual CombatPathingRequest *GetRequest();
};
// Assignment consumes the returned location before its cell is released.
extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *, const BSPathingLocation &);
extern void FUN_1424891c0(BSPathingLocation *);
class Pathing;
// The member returns its location in the second argument and passes it on to assignment.
extern BSPathingLocation *FUN_1407688e0(Pathing *, BSPathingLocation *, const BGSWorldLocation &);
extern Pathing *DAT_1458cd038;
struct FindTriangleForLocationTraversableFilter {
  void *vtable;
  float minDeltaZ, maxDeltaZ;
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
class CombatBehaviorSearchLocation {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatCoverSearch> spCoverSearch;
  NiPointer<CombatCoverSearchResult> spCoverSearchResult;
  NiPointer<class CombatCoverLocation> spCoverLocation;
  NiPointer<class CombatAimController> spAimController;
  AITimer CheckTimer;
  CombatSearchLocation SearchLocation;
  BSPathingLocation SearchPathingLocation;
  void Enter();
};
extern bool FUN_14102d2e0(const CombatGroup *, Actor *, unsigned, CombatSearchLocation &, float, float);
extern unsigned char FUN_140d71b70(const Actor *);
// The call passes the traversable filter at its base address.
extern bool FUN_142489fb0(BSPathingLocation *, FindTriangleForLocationTraversableFilter &);
extern float FUN_141024b30(const CombatSearchLocation *);
// The priority result passes straight through as a 32-bit argument.
extern int FUN_141024db0(const CombatSearchLocation *, float);
// The search action base starts at the address of this object.
extern void FUN_1411b8d40(CombatBehaviorSearchLocation *, unsigned);
extern bool FUN_141198580(CombatBehaviorSearchLocation *, Actor *);
extern float FUN_1410b6ad0(const TESObjectREFR *, const BGSWorldLocation &);
// The caller sign-extends the movement speed before combining the flags.
extern int FUN_14119a0c0();
extern void FUN_1410c7fd0(CombatBehaviorThread *, bool);
extern void FUN_1410c7be0(CombatBehaviorThread *);
extern float DAT_143723c48, DAT_143723c60, DAT_143723c90, DAT_143723e10, DAT_143723cf0, DAT_145ac7a08;
struct CombatPathingSearchPolicyStandard {
  void *pState, *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};
extern const float DAT_142d79a04;
struct CombatPathDestinationLocation {
  BGSWorldLocation Destination;
  float fRadius;
  explicit CombatPathDestinationLocation(const BGSWorldLocation &l, float radius = DAT_142d79a04)
      : Destination(l), fRadius(radius) {}
};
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
class CombatPathingSearch;
class CombatPathingGoalPolicy {
public:
  CombatPathingSearch *pSearch;
  CombatPathingGoalPolicy() : pSearch(0) {}
};
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
  BSFastNavmeshTriLocation Goal;
};
struct CombatPathingGoalPolicyFindCover : CombatPathingGoalPolicy {
  // Retain before storing the copy and reread the owner after the last decrement.
  CombatCoverSearch *pCoverSearch;
  explicit CombatPathingGoalPolicyFindCover(CombatCoverSearch *c) : pCoverSearch(c) {
    if (c)
      c->IncRefCount();
  }
  CombatPathingGoalPolicyFindCover(const CombatPathingGoalPolicyFindCover &o)
      : CombatPathingGoalPolicy(o) {
    CombatCoverSearch *search = o.pCoverSearch;
    if (search)
      search->IncRefCount();
    pCoverSearch = search;
  }
  ~CombatPathingGoalPolicyFindCover() {
    if (pCoverSearch && !_InterlockedDecrement(reinterpret_cast<long *>(&pCoverSearch->m_uiRefCount)))
      pCoverSearch->DeleteThis();
  }

private:
  CombatPathingGoalPolicyFindCover &operator=(const CombatPathingGoalPolicyFindCover &);
};
struct CombatPathingGoalPolicyInvestigateLocation : CombatPathingGoalPolicyFindCover {
  CombatPathingGoalPolicyLocation GoalLocation;
  float fLOSDistance;
  CombatPathingGoalPolicyInvestigateLocation(CombatCoverSearch *c, float r)
      : CombatPathingGoalPolicyFindCover(c), fLOSDistance(r) {}
};
template <class T> struct RequestRefCount {
  static void Release(T *const &value) {
    if (!_InterlockedDecrement(&value->refs))
      value->ScalarDeletingDestructor(1);
  }
};
template <class T, class Policy> struct RequestPointer {
  T *ptr;
  RequestPointer() : ptr(0) {}
  ~RequestPointer() {
    if (ptr)
      Policy::Release(ptr);
  }
};
template <class T> struct CombatPathRequest {
  RequestPointer<T, RequestRefCount<T>> spRequest;
};
template <class Goal> struct CombatPathRequestGeneric : CombatPathRequest<CombatPathingRequest> {
  Goal GoalData;
  CombatPathingSearchPolicyStandard SearchData;
  explicit CombatPathRequestGeneric(const Goal &goal, const CombatPathingSearchPolicyStandard &search)
      : GoalData(goal), SearchData(search) {}
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation> PathRequest;
extern CombatPath *FUN_14119dbb0(Actor *, const PathRequest &, const CombatPathDestinationLocation &,
                                 CombatFlagsT<__int64>);
extern CombatPath *FUN_1411f8520(Actor *, const NiPoint3 &, CombatFlagsT<__int64>);
static inline float SearchRadius(float limit, float distance, float radius) {
  float offset = distance;
  if (!(offset < limit))
    offset = limit;
  return radius + offset;
}
static inline CombatFlagsT<__int64> MakeParameters() {
  CombatFlagsT<__int64> flags(static_cast<__int64>(FUN_14119a0c0()) | 0x8800);
  flags.SetUpperParameter(static_cast<unsigned>(DAT_143723e10));
  return flags;
}
// src: PC_PDB_2019 0x1411971c0
void CombatBehaviorSearchLocation::Enter() {
  CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandleCopy(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  CombatBehaviorThread *thread = DAT_146a8c8f0;
  CombatGroup *group = thread->pController->pCombatController->pCombatGroup;
  if (FUN_14102d2e0(group, attacker, thread->Priority(), SearchLocation, -3.402823466e+38F,
                    3.402823466e+38F)) {
    {
      BSPathingLocation location;
      FUN_1424891f0(&SearchPathingLocation,
                    *FUN_1407688e0(DAT_1458cd038, &location, SearchLocation.WorldLoc));
      FUN_1424891c0(&location);
    }
    FindTriangleForLocationTraversableFilter filter(FUN_140d71b70(attacker), 0, 64);
    if (FUN_142489fb0(&SearchPathingLocation, filter)) {
      FUN_1411b8d40(this, FUN_141024db0(&SearchLocation, FUN_141024b30(&SearchLocation)));
      if (!FUN_141198580(this, attacker)) {

        float dist = sqrtf(FUN_1410b6ad0(attacker, SearchLocation.WorldLoc));
        spCoverSearch =
            new (AllocateObject<CombatCoverSearch>()) CombatCoverSearch(CombatCoverSearchData(
                DAT_146a8c8f0->GetCombatController(), 0x205,
                CombatRange(0, SearchRadius(DAT_143723c48, dist * 0.5f, SearchLocation.Radius())),
                CombatRange(0, SearchRadius(DAT_143723c60, dist * 0.75f, SearchLocation.Radius()))));
        CombatCoverSearch *cover = spCoverSearch;
        cover->offset += SearchLocation.WorldLoc.Point - cover->location;
        cover->location = SearchLocation.WorldLoc.Point;
        cover->uiFlags |= 0x40000;
        spCoverSearchResult =
            new (AllocateObject<CombatCoverSearchResult>()) CombatCoverSearchResult(spCoverSearch);
        CombatPathingGoalPolicyInvestigateLocation investigateGoal(
            spCoverSearch, SearchRadius(DAT_143723c90, dist * .5f, SearchLocation.Radius()));
        CombatPathDestinationLocation investigateLocation(
            BGSWorldLocation(SearchPathingLocation.Location, SearchLocation.WorldLoc.pSpace));

        CombatPath *path =
            FUN_14119dbb0(attacker, PathRequest(investigateGoal, CombatPathingSearchPolicyStandard()),
                          investigateLocation, MakeParameters());
        spPath = path;
        spPath->GetRequest()->flags |= 0x10;
        spPath->Start();
        float interval = DAT_143723cf0;
        CheckTimer.fStartTime = DAT_145ac7a08;
        CheckTimer.fTargetTime = interval;
      } else {
        spPath = FUN_1411f8520(attacker, SearchLocation.WorldLoc.Point, 5);
        spPath->Rotate();
        CheckTimer.fStartTime = DAT_145ac7a08;
        CheckTimer.fTargetTime = 1000;
      }
    }
  }
  if (!spPath) {
    thread = DAT_146a8c8f0;
    FUN_1410c7fd0(thread, true);
    FUN_1410c7be0(thread);
  }
}
}   // namespace f4m_1411971c0
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

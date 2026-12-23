#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS
#include "NiPoint3A.h"
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include <new>

#include "AITimer.h"
#include "Actor.h"
#include "MemoryManager.h"

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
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
  char trackingState[0x7c];
  float fThreatScore;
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
template <> class BSTSmallArrayHeapAllocator<256> {
public:
  void *GetBuffer() const { return bLocal ? (void *)&acLocal : pHeap; }
  uint32_t uiCapacity : 31;
  uint32_t bLocal : 1;
  union {
    void *pHeap;
    char acLocal[256];
  };
};
struct CombatBehaviorStack {
  char *pBuffer;
  unsigned uiBufferSize, uiSize;
};
class CombatBehaviorTreeNode;
struct CombatBehaviorThread {
  struct StackFrame {
    const CombatBehaviorTreeNode *node;
    unsigned offset;
  };
  struct ObjectPtr {
    CombatBehaviorThread *pThread;
    unsigned uiStackIndex;
    template <class T> T *GetObject() const {
      return reinterpret_cast<T *>(pThread->GetStackObject(uiStackIndex));
    }
  };
  CombatBehaviorStack Stack;
  struct FrameArray : BSTSmallArrayHeapAllocator<0x100> {
    unsigned uiSize;
    const StackFrame &operator[](unsigned i) const {
      return static_cast<const StackFrame *>(GetBuffer())[i];
    }
  };
  FrameArray StackFrameArray;
  unsigned uiStackPosition;
  ObjectPtr ContextPtr;
  ObjectPtr GetContext() const { return ContextPtr; }
  const StackFrame &GetFrame(unsigned i) const { return StackFrameArray[i]; }
  char *GetStackObject(unsigned i) const { return Stack.pBuffer + GetFrame(i).offset; }
  char executionState[0x20];
  CombatBehaviorController *pController;
  void SetFailed(bool);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

extern bool FUN_140daf880(const Actor *);
// The current goal getter forwards the output directly to the mover's point overload.
extern bool FUN_140db03e0(Actor *, NiPoint3 &);
extern float FUN_1410b6b10(const TESObjectREFR *, const NiPoint3 &);
extern void FUN_1410b2710(TESObjectREFR *, float, NiPoint3 &);
class CombatThreatMap;
class CombatObject : public NiRefObject {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class CombatThreat : public CombatObject {
public:
  unsigned iThreatID;
  RefHandle hThreatRef;
  NiPoint3 ThreatLocation, ThreatAngle;
  float fRadius, fDamage, fLength, fHeight, fAngle, fGravity;
  float fStartTimeStamp, fEndTimeStamp;
  unsigned Flags;
  RefHandle hOwner, hTarget;
  NiPoint3 CachedLinearVelocity;
};
extern CombatThreatMap *DAT_1458d3478;
extern float FUN_1410a8db0(const CombatThreatMap *, Actor *, const NiPoint3 &, float, float,
                           const CombatThreat *);
extern void FUN_140daeda0(Actor *, float);
extern void FUN_140daef10(Actor *);
extern float FUN_14047e560(const TESObjectREFR *);
extern float FUN_140d864d0(const Actor *);

extern bool FUN_1410b4950(TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float, float);

class BSPathingSolution {
public:
  long references;
  static __forceinline void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
extern BSPathingSolution *FUN_1411f89a0(Actor *, const NiPoint3 &);
extern void FUN_14249c4f0(BSPathingSolution *);

// Packed loads and stores require aligned point temporaries.
struct __declspec(align(16)) SimdPoint : NiPoint3A {
  SimdPoint(const NiPoint3 &p) : NiPoint3A(p) {}
  SimdPoint(__m128 v) : NiPoint3A(v) {}
};
static inline NiPoint3 ToPoint(SimdPoint p) { return NiPoint3(p.x, p.y, p.z); }
static inline SimdPoint Subtract(const NiPoint3A &a, SimdPoint b) { return _mm_sub_ps(a, b); }
static inline SimdPoint Add(const NiPoint3A &a, SimdPoint b) {
  return _mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x));
}
namespace CombatMathUtilities {
class LineSegment {
public:
  NiPoint3 Start, Vector;
  float fSquaredLength;
  LineSegment(const NiPoint3 &s, const NiPoint3 &e) : Start(s), Vector(e - s) {
    fSquaredLength = Vector.x * Vector.x + Vector.y * Vector.y + Vector.z * Vector.z;
  }
};
void CalculateClosestPoint(const LineSegment &, const NiPoint3 &, NiPoint3 &);
} // namespace CombatMathUtilities
struct CombatBehaviorContextAvoidThreat {
  CombatThreat *pThreat;
};
class CombatPath : public NiRefObject {
public:
  enum SPEED { kAvoidThreat = 5 };
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void Start();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void SetSpeeds(float, float);
};
template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(T f) : flags(f) {}
};

extern float FUN_1411dac00(Actor *, CombatPath::SPEED);
class CombatAimController;
extern void FUN_1411dad60(CombatPath *, float);
// The path setter receives the address of the single pointer retained below.
extern void FUN_1411d9a10(CombatPath *, BSPathingSolution *const &);
class CombatPathingRequest {
public:
  // The first virtual call receives the free-storage flag on the final release.
  virtual void *Destroy(int flags);
  long references;
};
struct CombatPathingGoalPolicyAvoidThreat {
  void *pSearch;
  float fCurrentThreatScore, fActorHealth;
  CombatPathingGoalPolicyAvoidThreat() : pSearch(0) {}
};
struct CombatPathingSearchPolicyStandard {
  void *pSearch, *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pSearch(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};
struct CombatPathRequest {
  CombatPathingRequest *spRequest;
  CombatPathingGoalPolicyAvoidThreat GoalData;
  CombatPathingSearchPolicyStandard SearchData;
  CombatPathRequest(const CombatPathingGoalPolicyAvoidThreat &goal,
                    const CombatPathingSearchPolicyStandard &search)
      : spRequest(0), GoalData(goal), SearchData(search) {}
  ~CombatPathRequest() {
    if (spRequest && !_InterlockedDecrement(&spRequest->references))
      spRequest->Destroy(1);
  }
};
struct CombatPathDestinationNone {};
// The request contains the intrusive owner, avoidance goal and standard search in that order.
extern CombatPath *FUN_1410e60f0(Actor *, const CombatPathRequest &,
                                 const CombatPathDestinationNone &, CombatFlagsT<__int64>);

class CombatViewController : public CombatObject {
public:
  enum PRIORITY { kGlance = 4 };
  char viewState[0x20];
};
class CombatViewControllerGlance : public CombatViewController {
public:
  RefHandle hRef;
  AITimer Timer;

  // Allocation failure skips construction.
  static void *operator new(size_t n) throw() {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
};
// The glance constructor receives the copied reference handle by address.
extern CombatViewControllerGlance *FUN_1409bc4a0(void *, CombatController *,
                                                 CombatViewController::PRIORITY, const RefHandle &,
                                                 float, float);
extern void FUN_1408a1020(CombatController *, CombatObject *);
extern const float DAT_143722ee0, DAT_143722ef8, DAT_142c48d60, DAT_143723018, DAT_143722eb0,
    DAT_143722e98, DAT_143722fa0, DAT_143722f40, DAT_143722f10, DAT_143722f28, DAT_143722ec8;

struct CombatBehaviorAvoidThreatBase {
  NiPointer<CombatPath> spPath;
  NiPointer<CombatPath> spInterruptedPath;
};
class CombatBehaviorAvoidThreat : public CombatBehaviorAvoidThreatBase {
public:
  NiPointer<CombatAimController> spAimController;
  AITimer WaitTimer;
  AITimer CheckThreatTimer;
  float fThreatScore;
  void Enter();
};

static inline bool NearDestination(Actor *actor, const NiPoint3 &dest, float distance) {
  return FUN_1410b6b10(actor, dest) < distance * distance;
}
static inline bool SaferDestination(Actor *actor, const NiPoint3 &dest, CombatThreat *threat,
                                    const float &score, float ratio) {
  return FUN_1410a8db0(DAT_1458d3478, actor, dest, 0.0f, DAT_143722f40, threat) < ratio * score;
}
// src: PC_PDB_2019 0x1410e2900
void CombatBehaviorAvoidThreat::Enter() {
  CombatBehaviorThread *thread = DAT_146a8c8f0;
  CombatBehaviorContextAvoidThreat *context =
      thread->GetContext().GetObject<CombatBehaviorContextAvoidThreat>();
  if (context->pThreat) {
    fThreatScore = CurrentController()->pCombatState->fThreatScore;
    CombatController *state = CurrentController();
    ActorRef spattacker(ActorSource(state->spCachedAttacker, ActorHandle(state->hAttacker)));

    bool bFailed = false;
    bool bStop = false;
    if (FUN_140daf880(spattacker.actor)) {
      CombatController *cc = CurrentController();
      ActorRef sptarget(ActorSource(cc->spCachedTarget, ActorHandle(cc->hTarget)));
      NiPoint3 currentDestination;

      if (FUN_140db03e0(spattacker.actor, currentDestination) &&
          NearDestination(sptarget.actor, currentDestination, DAT_143722ee0)) {
        bFailed = true;
      } else {
        NiPoint3 anticipatedLocation;
        FUN_1410b2710(spattacker.actor, DAT_143722ef8, anticipatedLocation);
        if (!(FUN_1410a8db0(DAT_1458d3478, spattacker.actor, anticipatedLocation, 0.0f,
                            DAT_143722ef8, 0) > 0.0f)) {
          bFailed = true;
        } else if (!(FUN_1410a8db0(DAT_1458d3478, spattacker.actor, spattacker.actor->data.Location,
                                   0.0f, DAT_143722ef8, 0) > 0.0f)) {
          bStop = true;
        }
      }
    }
    if (bFailed || bStop) {
      if (bFailed)
        FUN_140daef10(spattacker.actor);
      else
        FUN_140daeda0(spattacker.actor, DAT_142c48d60);
      void *mem = CombatViewControllerGlance::operator new(sizeof(CombatViewControllerGlance));
      CombatViewControllerGlance *glance =
          mem ? FUN_1409bc4a0(mem, CurrentController(), CombatViewController::kGlance,
                              RefHandle(context->pThreat->hThreatRef), 0.0f, DAT_143723018)
              : 0;
      FUN_1408a1020(CurrentController(), glance);
      CombatBehaviorThread *activeThread = DAT_146a8c8f0;
      activeThread->SetFailed(bFailed);
      activeThread->Ascend();
    } else {
      CombatPath *newPath;
      {
        CombatPathDestinationNone destination;
        CombatFlagsT<__int64> parameters(0x407);
        CombatPathingGoalPolicyAvoidThreat goal;
        goal.fCurrentThreatScore = fThreatScore;
        goal.fActorHealth = FUN_14047e560(spattacker.actor);
        newPath = FUN_1410e60f0(spattacker.actor,
                                CombatPathRequest(goal, CombatPathingSearchPolicyStandard()),
                                destination, parameters);
      }
      spPath = newPath;
      spPath.ptr->SetSpeeds(DAT_143722e98, DAT_143722eb0);
      FUN_1411dad60(spPath.ptr, DAT_143722fa0);
      const CombatThreat *threat = context->pThreat;
      NiPoint3 threatClosestLocation = NiPoint3::ZERO;
      CombatMathUtilities::LineSegment segment(
          threat->ThreatLocation, context->pThreat->ThreatLocation +
                                      context->pThreat->CachedLinearVelocity * DAT_143722f40);
      CombatMathUtilities::CalculateClosestPoint(segment, spattacker.actor->data.Location,
                                                 threatClosestLocation);
      NiPoint3 diff =
          ToPoint(Subtract(spattacker.actor->data.Location, SimdPoint(threatClosestLocation)));
      diff.z = 0.0f;
      float len = diff.UnitizeGetLength();
      float clearance = context->pThreat->fRadius - len;
      if (!(clearance > DAT_143722f10))
        clearance = DAT_143722f10;
      const float extra = DAT_143722f28;
      float total = FUN_140d864d0(spattacker.actor) + clearance + extra;
      NiPoint3 endLocation = ToPoint(Add(spattacker.actor->data.Location, SimdPoint(diff * total)));
      float speed = FUN_1411dac00(spattacker.actor, CombatPath::kAvoidThreat);
      if (FUN_1410b4950(spattacker.actor, spattacker.actor->data.Location, endLocation, speed,
                        clearance) &&
          SaferDestination(spattacker.actor, endLocation, context->pThreat, fThreatScore,
                           DAT_143722ec8)) {
        BSPathingSolution *spSolution = FUN_1411f89a0(spattacker.actor, endLocation);
        if (spSolution)
          _InterlockedIncrement(&spSolution->references);
        FUN_1411d9a10(spPath.ptr, spSolution);
        BSPathingSolution *solution = spSolution;
        if (solution && !_InterlockedDecrement(&solution->references)) {
          FUN_14249c4f0(solution);
          BSPathingSolution::operator delete(solution);
        }
      }
      spPath.ptr->Start();
    }

  } else {
    thread->SetFailed(true);
    thread->Ascend();
  }
}

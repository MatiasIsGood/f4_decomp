#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

#include "MemoryManager.h"
#include "Actor.h"
#include "AITimer.h"

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) : ptr(p) {
    if (p)
      p->IncRefCount();
  }
  NiPointer(const NiPointer &o) {
    T *p = o.ptr;
    if (p)
      p->IncRefCount();
    ptr = p;
  }
  void Release(T *p) { if (p) p->DecRefCount(); }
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

class CombatInventory {
public:
  char data[0x1b0];
  float fMaxRange, fOptimalMinRange, fOptimalMaxRange;
};
template<class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template<class T> void Set(const CombatBlackboardKey<T> &, const T &);
};
class CombatState {
public:
  const NiPoint3 &GetTargetLocation() const;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  CombatBlackboard *pCombatBlackboard;
  void *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
  CombatState *GetState() const { return pCombatState; }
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
class CombatBehaviorContextCover {
public:
  bool CheckSuppressiveFireAvailable() const;
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
  void Limit(float upper) {
    if (fMaxRange >= upper)
      fMaxRange = upper;
    if (fMinRange >= fMaxRange)
      fMinRange = fMaxRange;
  }
  CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(T f) : Flags(f) {}
};

class CombatCoverSearchData {
public:
  char searchParameters[0x58];
  class Locations : public BSTArrayHeapAllocator, public BSTArrayBase {
  } SecondaryThreatArray;
  void *spAimController;
  CombatCoverSearchData(CombatController *, CombatFlagsT<int>,
                        const CombatRange &, const CombatRange &);
  ~CombatCoverSearchData();
};
class CombatCoverSearch : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
  char data[0x178 - 0x10];
  CombatCoverSearch(const CombatCoverSearchData &);
};
template <> inline NiPointer<CombatCoverSearch>::~NiPointer() {
  if (ptr && !_InterlockedDecrement(reinterpret_cast<long *>(&ptr->m_uiRefCount)))
    ptr->DeleteThis();
}
class CombatCoverSearchResult : public NiRefObject {
public:
  char data[0x20 - 0x10];
  CombatCoverSearchResult(CombatCoverSearch *);
};

class CombatPathingRequest;
class CombatPath : public NiRefObject {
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
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual void vf16();
  virtual CombatPathingRequest *GetPathingRequest();
};
class CombatPathingSearch;
class CombatPathingGoalPolicyFindCover {
public:
  CombatPathingSearch *pSearch;
  NiPointer<CombatCoverSearch> spCoverSearch;
  CombatPathingGoalPolicyFindCover(CombatCoverSearch *s)
      : pSearch(0), spCoverSearch(s) {}
};
class CombatPathUtilities {
public:
  template<class Goal>
  static CombatPath *CreateGenericPath(Actor *, const Goal &, CombatFlagsT<__int64>);
};
extern void FUN_1411dad30(CombatPath *, float);
extern void FUN_1411dad60(CombatPath *, float);

extern unsigned int DAT_145a5cfd0;
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType;
  unsigned char Flags;
  Shape(unsigned char type) : usID(0), ucType(type), Flags(0) {}
};
class Plane {
public:
  NiPoint3 Normal;
  float fPosition;
  explicit Plane(const NiPoint3 &vector) : Normal(vector) {}
};
class HalfSpace : public Shape {
public:
  Plane m_Plane;
  NiPoint3 Point;
  HalfSpace(const NiPoint3 &arPoint, const NiPoint3 &arVector)
      : Shape(DAT_145a5cfd0), m_Plane(arVector) {
    m_Plane.Normal.Unitize();
    m_Plane.fPosition = arPoint.Dot(m_Plane.Normal);
    Point = arPoint;
  }
};
class GenericShape {
public:
  char pBuffer[0xa0];
  template <class T> GenericShape(const T &shape) {
    memcpy_s(pBuffer, sizeof(pBuffer), &shape, sizeof(shape));
  }
};
} // namespace CombatMathUtilities
using CombatMathUtilities::GenericShape;
using CombatMathUtilities::HalfSpace;
class CombatPathingRequest {
public:
  void AddSearchArea(const GenericShape &, unsigned short, bool);
};

template <class T> inline void *AllocateObject() {
  return MemoryManager::Instance().Allocate(sizeof(T), 0, false);
}

template <class Context> class CombatBehaviorContextAction {};
class CombatCoverLocation : public NiRefObject {};
class CombatSuppressiveFireBehavior : public NiRefObject {};
class CombatBehaviorFindCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover> {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatCoverSearch> spCoverSearch;
  NiPointer<CombatCoverSearchResult> spCoverSearchResult;
  NiPointer<class CombatCoverLocation> spCoverLocation;
  NiPointer<class CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
  AITimer CheckCoverLocationTimer;
  float fSearchRadius;
  void Enter();
protected:
  void QueuePath();
};
static inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *, const NiPoint3 &);
};
class CombatAIFormulas {
public:
  static void CalcCoverRanges(Actor *, const NiPoint3 &, CombatRange &);
  static float CalcCoverSearchDistance(Actor *);
};
// Both checks receive the same position reference, with no world location conversion.
extern bool FUN_1408a10f0(const CombatController *, const NiPoint3 &, float);
extern float DAT_143720d98, DAT_143720db0, DAT_143720dc8, DAT_143720750,
    DAT_143720798, DAT_143720cc0, DAT_145ac7a08;
extern CombatBlackboardKey<AITimer> DAT_145ada218;

// src: PC_PDB_2019 0x1411bc8a0
void CombatBehaviorFindCover::Enter() {
  CombatController *c = CurrentController();
  ActorRef spattacker(ActorSource(c->spCachedAttacker, ActorHandle(c->hAttacker)));
  c = CurrentController();
  ActorRef sptarget(ActorSource(c->spCachedTarget, ActorHandle(c->hTarget)));

  const NiPoint3 &target = CurrentController()->GetState()->GetTargetLocation();
  float distance = sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker.actor, target));
  CombatRange coverRange, maximumCoverRange;
  CombatAIFormulas::CalcCoverRanges(spattacker.actor, target, coverRange);
  float maxRange = CurrentController()->pCombatInventory->fMaxRange;
  if (maxRange >= distance)
    maxRange = distance;
  if (maxRange <= coverRange.fMaxRange)
    maxRange = coverRange.fMaxRange;
  maximumCoverRange.fMaxRange = maxRange;
  maximumCoverRange.fMinRange = coverRange.fMinRange;
  float optimal =
      DAT_143720d98 + CurrentController()->pCombatInventory->fOptimalMaxRange;
  if (distance < optimal) {
    coverRange.Limit(optimal);
    maximumCoverRange.fMaxRange = maxRange >= optimal ? optimal : maxRange;
    if (maximumCoverRange.fMinRange >= maximumCoverRange.fMaxRange)
      maximumCoverRange.fMinRange = maximumCoverRange.fMaxRange;
  }
  if (distance < coverRange.fMaxRange - DAT_143720db0) {
    float upper =
        distance + (DAT_146a8c8f0->GetContext().GetObject<CombatBehaviorContextCover>()->CheckSuppressiveFireAvailable()
                        ? DAT_143720dc8
                        : DAT_143720db0);
    coverRange.Limit(upper);
    maximumCoverRange.Limit(upper);
  }
  if (coverRange.fMaxRange - coverRange.fMinRange >= DAT_143720750 &&
      FUN_1408a10f0(CurrentController(), target, maximumCoverRange.fMaxRange)) {
    spCoverSearch = new (AllocateObject<CombatCoverSearch>()) CombatCoverSearch(
        CombatCoverSearchData(CurrentController(), 0x201,
                              coverRange, maximumCoverRange));
    spCoverSearchResult = new (AllocateObject<CombatCoverSearchResult>())
        CombatCoverSearchResult(spCoverSearch.ptr);
    CombatPathingGoalPolicyFindCover coverGoal(spCoverSearch.ptr);
    float radius =
        fSearchRadius > 0 ? fSearchRadius : CombatAIFormulas::CalcCoverSearchDistance(spattacker.actor);
    spPath = CombatPathUtilities::CreateGenericPath(spattacker.actor, coverGoal, 5);
    FUN_1411dad30(spPath.ptr, radius);
    FUN_1411dad60(spPath.ptr, DAT_143720798 * radius);
    HalfSpace searchArea(NiPoint3(target), target - spattacker.actor->data.Location);
    GenericShape shape(searchArea);
    spPath.ptr->GetPathingRequest()->AddSearchArea(shape, 0, false);
    QueuePath();
  } else {
    CombatBehaviorController *behavior = DAT_146a8c8f0->pController;
    AITimer timer = {DAT_145ac7a08, DAT_143720cc0};
    behavior->pCombatController->pCombatBlackboard->Set(DAT_145ada218, timer);
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}

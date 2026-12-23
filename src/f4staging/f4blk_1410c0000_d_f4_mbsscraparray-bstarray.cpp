// src/f4staging/f4blk_1410c0000_d_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include <new>

// @f4 0x1410cd210
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1410cd210 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
extern SettingT<GameSettingCollection> fCombatAcquireItemReachMult;
extern SettingT<GameSettingCollection> fCombatAcquireObjectAvoidTargetRadius;
extern SettingT<GameSettingCollection> fCombatAcquireObjectScoreCostMult;
extern SettingT<GameSettingCollection> fCombatAcquireObjectSearchDistanceBuffer;
extern SettingT<GameSettingCollection> fCombatAcquireObjectSearchRadiusBuffer;
extern const float DAT_142c48d68;

// GetRadius takes the actor as its only argument.
extern float FUN_140d864d0(const Actor* self);
template <class T> class NiPointer;
template <> class NiPointer<Actor> {
  typedef Actor T;

public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void reset() {
    if (ptr) {
      NiPointer<Actor> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *value) {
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
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

// GetSmartPointer reads a handle and writes the owning actor pointer through its second argument.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut.Set(static_cast<Actor*>(entry.object));
        if (!(entry.state & 0x4000000) ||
            (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index)
            spSmartPointerOut.Set(0);
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.ptr != 0;
}
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle() { handle.iBits = (ptr ? DAT_1438cce04 : h).iBits; }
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
class CombatController {
public:
  char controllerState[0x68];
  ActorHandle hAttacker, hTarget;
  char combatState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;
class CombatPathingRequest;
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void vf16();
  virtual CombatPathingRequest *GetPathingRequest();
  void AddAvoidNode(const class BSPathingAvoidNode &);
};
class CombatPathingRequest {
public:
  char pathingData[0x83];
  unsigned char flags;
};
class BSPathingAvoidNode {
public:
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  int eType;
  BSPathingAvoidNode(const NiPoint3 &center, float radius)
      : Point1(center), fRadius(radius), fCost(DAT_142c48d68), eType(0) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ReferenceHandle;
template <class First, class Second> struct BSTTuple {
  First first;
  Second second;
  BSTTuple(const First &a, const Second &b) : first(a), second(b) {}
};
// Array insertion copies the handle by value before the buffer can grow.
struct ObjectRefHandle : ReferenceHandle {
    ObjectRefHandle() { iBits = 0; }
    ObjectRefHandle(const ObjectRefHandle& handle) { iBits = handle.iBits; }
};
typedef BSTTuple<ObjectRefHandle, float> ObjectDistance;
extern const void *DAT_142c49db8[];
extern const void *DAT_142c496c8[];
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  explicit BSScrapArray(unsigned reserve) {
    ScrapFunctor functor = {DAT_142c49db8, this};
    InitialReserve(reinterpret_cast<const IAllocatorFunctor &>(functor),
                   reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  template <class A, class B>
  void ConstructItems(unsigned index, unsigned count, A first, B second) {
    T *next = static_cast<T *>(data) + index;
    for (unsigned i = 0; i < count; ++i, ++next)
      new (next) T(first, second);
  }
  template <class A, class B> unsigned Add(A first, B second) {
    ScrapFunctor functor = {DAT_142c49db8, this};
    unsigned index =
        AddUninitialized(reinterpret_cast<const IAllocatorFunctor &>(functor),
                         capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != ~0u)
      ConstructItems(index, 1, first, second);
    return index;
  }
  void Add(const T &value) {
    ScrapFunctor functor = {DAT_142c49db8, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = DAT_142c496c8;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
struct CombatAcquireObject {
  ObjectRefHandle hRef;
  struct BGSObjectInstance {
    void *pObject, *spInstanceData;
  } Object;
  float fRadius;
  NiPoint3 Location;
  float fAngle;
};
class CombatBehaviorFindObject {
public:
  class SearchData {
  public:
    CombatController *pCombatController;
    Actor *pAttacker;
    float fAttackerRadius, fAttackerSpeed;
    char worldLocations[48];
    float fCurrentOffensiveScore, fCurrentDefensiveScore;
    struct {
      float fMinRange, fMaxRange;
    } AcquireRange;
    bool bTargetUnreachable;
    SearchData(CombatController *);
  };
  class ObjectData {
  public:
    CombatAcquireObject Object, SecondaryObject;
    float fScore;
  };
  BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectArray;
  CombatPath *spPath;
  void Enter();

protected:
  void FindWeapons(const SearchData &);
  void FindFurniture(const SearchData &);
};
extern float FUN_140d86660(const Actor *);
// QuickSort receives the object array by reference.
template<class T, class A> void QuickSort(BSTArray<T, A>& arArray);
struct CombatPathFlag {
  long long flags;
  CombatPathFlag(long long n) : flags(n) {}
};
template <class Storage> struct CombatFlagsT {
  Storage flags;
  template <class Flags> CombatFlagsT(const Flags &f) : flags(f.flags) {}
};
typedef CombatFlagsT<long long> CombatFlags;
// CreatePath reads pairs with a four-byte handle copy followed by a float.
extern CombatPath *FUN_1411f7fb0(Actor *, const BSScrapArray<ObjectDistance> &,
                                 BSScrapArray<float> &, CombatFlags);
extern void FUN_1411dad30(CombatPath *, float);
extern void FUN_1411dad60(CombatPath *, float);
static inline CombatController *GetController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

// src: PC_PDB_2019 0x1410cd210
void CombatBehaviorFindObject::Enter() {
  SearchData searchData(GetController());
  FindWeapons(searchData);
  FindFurniture(searchData);
  if (ObjectArray.size) {
    CombatController *controller = GetController();
    ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                    ActorHandle(controller->hAttacker)));
    float attackerRadius = FUN_140d864d0(spattacker.actor);
    float forwardLength = FUN_140d86660(spattacker.actor);
    QuickSort<ObjectData, BSTArrayHeapAllocator>(ObjectArray);
    BSScrapArray<ObjectDistance> objectArray(ObjectArray.size);
    BSScrapArray<float> costArray(ObjectArray.size);
    float previous = static_cast<ObjectData*>(ObjectArray.data)[0].fScore;
    float cost = 0.0f;
    for (unsigned i = 0; i < ObjectArray.size; ++i) {
      ObjectData &entry = static_cast<ObjectData*>(ObjectArray.data)[i];
      cost += (1.0f - entry.fScore / previous) *
              fCombatAcquireObjectScoreCostMult.uValue.f;
      previous = entry.fScore;
      float radius = entry.Object.fRadius;
      float reach = fCombatAcquireItemReachMult.Float() * forwardLength;
      objectArray.Add(entry.Object.hRef, (radius + attackerRadius) + reach);
      costArray.Add(cost);
    }
    controller = GetController();
    ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                  ActorHandle(controller->hTarget)));
    CombatPath *path = FUN_1411f7fb0(spattacker.actor, objectArray, costArray,
                                     CombatPathFlag(0x100005));
    CombatPath *old = spPath;
    if (old != path) {
      if (path)
        path->IncRefCount();
      spPath = path;
      if (old)
        old->DecRefCount();
    }
    CombatPathingRequest *request = spPath->GetPathingRequest();
    request->flags &= ~1;
    request->flags |= 2;
    {
      float maxRange = searchData.AcquireRange.fMaxRange;
      maxRange += fCombatAcquireObjectSearchRadiusBuffer.uValue.f;
      FUN_1411dad30(spPath, maxRange);
    }
    {
      float maxRange = searchData.AcquireRange.fMaxRange;
      maxRange += fCombatAcquireObjectSearchDistanceBuffer.uValue.f;
      FUN_1411dad60(spPath, maxRange);
    }
    float margin = fCombatAcquireObjectAvoidTargetRadius.uValue.f;
    spPath->AddAvoidNode(BSPathingAvoidNode(
        sptarget.actor->data.Location, FUN_140d864d0(sptarget.actor) + margin));
    spPath->Queue();
  } else {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_1410cd210
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

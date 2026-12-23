// src/f4staging/f4blk_140870000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSPathingLocation.h"
#include "NiPointer.h"

// @f4 0x14087f790
namespace f4m_14087f790 {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup receives the mutable handle and output pointer by reference.
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(ActorHandle hActor) {
    FUN_140023740(hActor, spHeld);
    pActor = spHeld;
  }
};

extern const ActorHandle DAT_1438cce04;
extern float DAT_145ac7a08;
template <class T> class CombatFlagsT {
public:
  T iFlags;
};
class BSPathingRequest {
public:
  // The release passes the delete flag to the first virtual slot.
  virtual void *DestroyInPlace(unsigned);
  long uiRefCount;
};
class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *);
// The location copy and both destructor calls are out of line.
extern void FUN_142488de0(BSPathingLocation *self, const BSPathingLocation &other);
extern void FUN_1424891c0(BSPathingLocation *self);
struct BSPathingNode {
  BSPathingLocation Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
};
class BSPathingSolution {
public:
  long uiRefCount;
  char pathState[0x90 - 4];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void Destroy() {
    FUN_14249c4f0(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
  const NiPoint3 *firstLocation() const {
    if (!CurrentPathingNodes.size)
      return nullptr;
    return &static_cast<const BSPathingNode *>(CurrentPathingNodes.data)->Location.Location;
  }
};
template <> class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingSolution *ptr;
  BSTSmartPointer(BSPathingSolution *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingSolution *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->Destroy();
  }
};
template <> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
public:
  BSPathingRequest *ptr;
  BSTSmartPointer(BSPathingRequest *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->DestroyInPlace(1);
  }
};
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> SolutionPtr;
typedef BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> RequestPtr;
class CombatPathingSolution {
public:
  SolutionPtr spPath;
  float fPosition;
  CombatPathingSolution(BSPathingSolution *p) : spPath(p), fPosition(0) {}
};
class CombatPathingData {
public:
  char movementState[0xc0];
  float fSpeed;
  float GetSpeed() const { return fSpeed; }
  void SetSpeed(float f) { fSpeed = f; }
};
class CombatPathController;
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void pathSlot13();
  virtual void pathSlot14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void pathSlot16();
  virtual CombatPathingData *GetPathingData();
  virtual BSPathingRequest *GetPathingRequest();
  void Repath();
  enum STATE { RUNNING = 2 };
  ActorHandle hActor;
  STATE eState, eLastState;
  int eSpeed;
  AITimer RetryTimer, WaitTimer;
  CombatPathController *spPathController;
  CombatFlagsT<int> Flags;
};

class CombatPathManager {
public:
  bool GetPath(const CombatPath *, SolutionPtr &);
  bool SetPath(const CombatPath *, const RequestPtr &, const SolutionPtr &);
};
extern CombatPathManager *DAT_145a5c770;
class Pathing;
// The member call passes the destination after this and returns it for the copy constructor.
extern BSPathingLocation *FUN_140768570(Pathing *self, BSPathingLocation *result, const Actor *actor);
extern Pathing *DAT_1458cd038;
class CombatPathUtilities {
public:
  static float CalculateFollowDistance(const Actor &, const Actor &, float);
  static bool CheckLocationNearPath(const CombatPathingSolution &, BSPathingLocation &, float,
                                    NiPoint3 &);
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *, const TESObjectREFR *);
};
// An empty solution passes null in the position argument, so the reference is shown as a pointer.
extern float FUN_1410b6b10(const TESObjectREFR *, const NiPoint3 *);
extern SettingT<GameSettingCollection> fCombatSharedPathStartPartnerDistance;
extern SettingT<GameSettingCollection> fCombatSharedPathStartPartnerPathDistance;
extern SettingT<GameSettingCollection> fCombatSharedPathUpdatePartnerTime;
class CombatMovementRequest {
public:
  char header[8];
  unsigned count;
  unsigned priority;
  int flags;
  unsigned Type() const { return (flags >> 29) & 7; }
};
template <class T> static inline void clear(BSTArray<T, BSTArrayHeapAllocator> &array) {
  if (array.data) {
    array.Deallocate();
    array.size = 0;
  }
}
class CombatCoveredPath : public CombatPath {
  char coverState[0x38];

protected:
  void Repath();
};
template <class Base> class CombatSharedPathT : public Base {
  SolutionPtr spPath;
  NiPointer<CombatPath> spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle, BSTArrayHeapAllocator> PartnerArray;
  typename Base::STATE eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength, fFollowPathLength;
  const ActorHandle &GetPartner() const {
    return PartnerArray.size ? *static_cast<const ActorHandle *>(PartnerArray.data) : DAT_1438cce04;
  }

protected:
  bool StartQueuedPath();
  void UpdatePartner();
  void BeginPath();
  void ClearCurrentPartner();
};

struct CheckDistanceProxy {
  float fDistanceSquared, fOffsetDistance;
  CheckDistanceProxy(float distance, float offset)
      : fDistanceSquared(distance), fOffsetDistance(offset) {}
  bool operator<(float range) const {
    range += fOffsetDistance;
    return fDistanceSquared < range * range;
  }
};

static inline CheckDistanceProxy CheckDistance(const Actor *actor, const Actor *target, float offset) {
  return CheckDistanceProxy(CombatUtilities::CalculateDistanceSquared(actor, target), offset);
}
static inline CheckDistanceProxy CheckDistance(const Actor *actor, const NiPoint3 *location, float offset) {
  return CheckDistanceProxy(FUN_1410b6b10(actor, location), offset);
}
static inline bool IsNearPath(const CombatPathingSolution &path, const Actor *actor, float follow,
                              float extra) {
  BSPathingLocation original, copy;
  FUN_142488de0(&copy, *FUN_140768570(DAT_1458cd038, &original, actor));
  NiPoint3 closest;
  bool near = CombatPathUtilities::CheckLocationNearPath(path, copy, follow + extra, closest);
  FUN_1424891c0(&copy);
  FUN_1424891c0(&original);
  return near;
}
template <>
// src: PC_PDB_2019 0x14087f790
void CombatSharedPathT<CombatCoveredPath>::UpdatePartner() {
  CombatActorPtr spactor(hActor);
  CombatActorPtr sppartner(GetPartner());
  if (!spactor.pActor || !sppartner.pActor || spMovementRequest->Type() == 3 ||
      spMovementRequest->count < 2) {
    ClearCurrentPartner();
    clear(PartnerArray);
    BeginPath();
  } else if (spMovementRequest->Type() == 1 &&
             DAT_145ac7a08 - UpdateTimer.fStartTime >= UpdateTimer.fTargetTime) {
    float follow = CombatPathUtilities::CalculateFollowDistance(*sppartner.pActor, *spactor.pActor, 0);
    bool near = CheckDistance(sppartner.pActor, spactor.pActor,
                              fCombatSharedPathStartPartnerDistance.Float()) < follow ||
                CheckDistance(sppartner.pActor, spPath.ptr->firstLocation(),
                              fCombatSharedPathStartPartnerDistance.Float()) < follow;
    if (!near) {
      CombatPathingSolution path(spPath.ptr);
      near =
          IsNearPath(path, sppartner.pActor, follow, fCombatSharedPathStartPartnerPathDistance.Float());
    }
    if (near) {
      SolutionPtr sppartnerPath;
      if (spPartnerPath && DAT_145a5c770->GetPath(spPartnerPath, sppartnerPath)) {
        DAT_145a5c770->SetPath(this, GetPathingRequest(), sppartnerPath);
        GetPathingData()->SetSpeed(spPartnerPath->GetPathingData()->GetSpeed());
      }
      if (!StartQueuedPath())
        Repath();
    }
    const float interval = fCombatSharedPathUpdatePartnerTime.Float();
    UpdateTimer.fStartTime = DAT_145ac7a08;
    UpdateTimer.fTargetTime = interval;
  }
}
}   // namespace f4m_14087f790

// @f4 0x14087fb60
namespace f4m_14087fb60 {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The static lookup receives the mutable handle and output pointer by reference.
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class CombatActorPtr {
public:
  NiPointer<Actor> spHeld;
  Actor *pActor;
  explicit CombatActorPtr(ActorHandle hActor) {
    FUN_140023740(hActor, spHeld);
    pActor = spHeld;
  }
};

extern const ActorHandle DAT_1438cce04;
extern float DAT_145ac7a08;
template <class T> class CombatFlagsT {
public:
  T iFlags;
};
class BSPathingRequest {
public:
  virtual void *DestroyInPlace(unsigned);
  long uiRefCount;
};
class BSPathingSolution;
// Release destroys the solution before freeing its storage.
extern void FUN_14249c4f0(BSPathingSolution *);
// The location copy and both releases call out of line.
extern void FUN_142488de0(BSPathingLocation *, const BSPathingLocation &);
extern void FUN_1424891c0(BSPathingLocation *);
struct ScopedLocation {
  BSPathingLocation location;
  ScopedLocation() {}
  ScopedLocation(const ScopedLocation &src) {
    FUN_142488de0(&location, src.location);
  }
  ~ScopedLocation() { FUN_1424891c0(&location); }
};
struct BSPathingNode {
  BSPathingLocation Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
};
class BSPathingSolution {
public:
  long uiRefCount;
  char pathState[0x90 - 4];
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  void Destroy() {
    FUN_14249c4f0(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
  const BSPathingNode *first() const {
    return !CurrentPathingNodes.size
               ? 0
               : static_cast<const BSPathingNode *>(CurrentPathingNodes.data);
  }
};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;
template <> class BSTSmartPointer<BSPathingSolution> {
public:
  BSPathingSolution *ptr;
  BSTSmartPointer(BSPathingSolution *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingSolution *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->Destroy();
  }
};
template <> class BSTSmartPointer<BSPathingRequest> {
public:
  BSPathingRequest *ptr;
  BSTSmartPointer(BSPathingRequest *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->uiRefCount);
  }
  ~BSTSmartPointer() {
    BSPathingRequest *p = ptr;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      p->DestroyInPlace(1);
  }
};
typedef BSTSmartPointer<BSPathingSolution> SolutionPtr;
typedef BSTSmartPointer<BSPathingRequest> RequestPtr;
class CombatPathingSolution {
public:
  SolutionPtr spPath;
  float fPosition;
  CombatPathingSolution(BSPathingSolution *p) : spPath(p), fPosition(0) {}
};
class CombatPathingData {
public:
  char movementState[0xc0];
  float fSpeed;
  float GetSpeed() const { return fSpeed; }
  void SetSpeed(float f) { fSpeed = f; }
};
class CombatPathController;
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  // Unused virtual slots keep the two path queries at their original indices.
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void pathSlot13();
  virtual void pathSlot14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void pathSlot16();
  virtual CombatPathingData *GetPathingData();
  virtual BSPathingRequest *GetPathingRequest();
  void Repath();
  enum STATE { RUNNING = 2 };
  ActorHandle hActor;
  STATE eState, eLastState;
  int eSpeed;
  AITimer RetryTimer, WaitTimer;
  CombatPathController *spPathController;
  CombatFlagsT<int> Flags;
};

class CombatPathManager {
public:
  bool GetPath(const CombatPath *, SolutionPtr &);
  bool SetPath(const CombatPath *, const RequestPtr &, const SolutionPtr &);
};
extern CombatPathManager *DAT_145a5c770;
class Pathing;
// The factory receives its return buffer after this and the caller releases the
// result.
extern ScopedLocation *FUN_140768570(Pathing *, ScopedLocation *,
                                     const Actor *);
extern Pathing *DAT_1458cd038;
class CombatPathUtilities {
public:
  static float CalculateFollowDistance(const Actor &, const Actor &, float);
  static bool CheckLocationNearPath(const CombatPathingSolution &,
                                    BSPathingLocation &, float, NiPoint3 &);
};
class CombatUtilities {
public:
  struct CheckDistanceProxy {
    float fDistanceSquared, fOffsetDistance;
    CheckDistanceProxy(float distance, float offset)
        : fDistanceSquared(distance), fOffsetDistance(offset) {}
    bool operator<(float range) const {
      range += fOffsetDistance;
      return fDistanceSquared < range * range;
    }
  };
  template <class T>
  static CheckDistanceProxy CheckDistance(const Actor *actor, const T &target,
                                          float offset) {
    return CheckDistanceProxy(CalculateDistanceSquared(actor, target), offset);
  }
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const TESObjectREFR *);
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &);
};
extern const float DAT_143721920, DAT_143721938, DAT_143721950;
static inline float PartnerOffset() { return DAT_143721920; }
class CombatMovementRequest {
public:
  char header[8];
  unsigned count;
  unsigned priority;
  int flags;
  unsigned Type() const { return (flags >> 29) & 7; }
};
template <class Base> class CombatSharedPathT : public Base {
  SolutionPtr spPath;
  NiPointer<CombatPath> spMeetPartnerPath, spPartnerPath, spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle, BSTArrayHeapAllocator> PartnerArray;
  typename Base::STATE eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength, fFollowPathLength;
  const ActorHandle &GetPartner() const {
    return PartnerArray.size
               ? *static_cast<const ActorHandle *>(PartnerArray.data)
               : DAT_1438cce04;
  }

protected:
  bool StartQueuedPath();
  void UpdatePartner();
  void BeginPath();
  void ClearCurrentPartner();
};

static inline void
ClearPartners(BSTArray<ActorHandle, BSTArrayHeapAllocator> &partners) {
  if (partners.data) {
    partners.Deallocate();
    partners.size = 0;
  }
}
static inline bool IsNearPath(const CombatPathingSolution &path,
                              const ScopedLocation &loc, float follow,
                              float extra) {
  ScopedLocation copy(loc);
  NiPoint3 closest;
  return CombatPathUtilities::CheckLocationNearPath(path, copy.location,
                                                    follow + extra, closest);
}
// src: PC_PDB_2019 0x14087fb60
template <> void CombatSharedPathT<CombatPath>::UpdatePartner() {
  CombatActorPtr spactor(hActor);
  CombatActorPtr sppartner(GetPartner());
  if (!spactor.pActor || !sppartner.pActor ||
      spMovementRequest->Type() == 3 ||
      spMovementRequest->count < 2) {
    ClearCurrentPartner();
    ClearPartners(PartnerArray);
    BeginPath();
  } else if (spMovementRequest->Type() == 1 &&
             DAT_145ac7a08 - UpdateTimer.fStartTime >=
                 UpdateTimer.fTargetTime) {
    float follow = CombatPathUtilities::CalculateFollowDistance(
        *sppartner.pActor, *spactor.pActor, 0);
    bool near = CombatUtilities::CheckDistance(sppartner.pActor, spactor.pActor,
                                               PartnerOffset()) < follow ||
                CombatUtilities::CheckDistance(
                    sppartner.pActor, spPath.ptr->first()->Location.Location,
                    PartnerOffset()) < follow;
    if (!near) {
      CombatPathingSolution path(spPath.ptr);
      ScopedLocation partnerLocation;
      near = IsNearPath(
          path,
          *FUN_140768570(DAT_1458cd038, &partnerLocation, sppartner.pActor),
          follow, DAT_143721938);
    }
    if (near) {
      SolutionPtr sppartnerPath;
      if (spPartnerPath &&
          DAT_145a5c770->GetPath(spPartnerPath, sppartnerPath)) {
        DAT_145a5c770->SetPath(this, GetPathingRequest(), sppartnerPath);
        GetPathingData()->SetSpeed(
            spPartnerPath->GetPathingData()->GetSpeed());
      }
      if (!StartQueuedPath())
        Repath();
    }
    float interval = DAT_143721950;
    UpdateTimer.fStartTime = DAT_145ac7a08;
    UpdateTimer.fTargetTime = interval;
  }
}
}   // namespace f4m_14087fb60

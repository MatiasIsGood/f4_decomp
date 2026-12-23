#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "f4_common.h"
#include <float.h>
#include <intrin.h>

template <class T> class NiPointer {
public:
  T *m_pObject;
  T *get() const { return m_pObject; }
};

// The returned location requires destruction at scope exit.
struct PathingLocation : BSPathingLocation {
  ~PathingLocation();
};
extern void FUN_1424891c0(BSPathingLocation *self);
inline PathingLocation::~PathingLocation() { FUN_1424891c0(this); }

class Pathing {
public:
  // The member receives result storage second. The returned location needs a
  // destructor.
  PathingLocation FUN_140768700(const NiPoint3 &, TESObjectREFR *);
};
class BGSDeferredPathHelper;
class BSNavmesh;
struct FindTriangleForLocationFilter {
  virtual bool IsValidTri(const NiPoint3 &, const BSNavmesh &, unsigned short,
                          const NiPoint3 &) = 0;
};
struct FindTriangleForLocationFilterCheckDeltaZ
    : FindTriangleForLocationFilter {
  float fMaxDistAbove, fMaxDistBelow;
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilterCheckDeltaZ {
  virtual bool IsValidTri(const NiPoint3 &, const BSNavmesh &, unsigned short,
                          const NiPoint3 &);
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char aeTraversalFlags,
                                           float afMaxDelta, float afMaxHeight);
};

extern bool FUN_140fe03a0(const TESObjectREFR *apTarget,
                          float &arNavmeshZ); // VATS::IsValidGoalLocation
extern unsigned char
FUN_140d71b70(const Actor *self);              // Actor::GetTraversalFlags
extern float FUN_140d864d0(const Actor *self); // Actor::GetRadius
extern bool FUN_142489fb0(BSPathingLocation *self,
                          FindTriangleForLocationFilter
                              &arFilter); // ResolveToClosestNavmeshAndTriangle
extern BSPathingLocation &
FUN_1424891f0(BSPathingLocation *self,
              const BSPathingLocation &arLoc); // operator=
class BSPathingRequest;

extern void FUN_1424c28b0(
    BSPathingRequest
        *self); // BSPathingRequest::SetActorAvoidanceParametersAllActors
// The path builder receives the address of the retained request copy.
extern bool FUN_14000c5a0(
    BGSDeferredPathHelper *self, Actor &arActor,
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>
        &arspRequest,
    float afPredictionLookAheadTime, bool abForceBuild);

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    TargetHandle;
// Both handle getters take their result storage after the object and return its
// address.
extern ActorHandle &FUN_140d89690(Actor *, ActorHandle &);
extern TargetHandle &FUN_140411410(TESObjectREFR *, TargetHandle &);
extern Pathing *DAT_1458cd038;
extern BGSDeferredPathHelper DAT_145ad70e0;
extern float DAT_1437b3008;
extern float DAT_1437b300c;
extern NiPoint3 DAT_145ad70f8;
extern bool DAT_145ad7020;

class IValidateGoalFunctor : public BSIntrusiveRefCounted {
public:
  IValidateGoalFunctor() {
    BSIntrusiveRefCounted &base = *this;
    base.uiRefCount = 0;
  }
  virtual ~IValidateGoalFunctor();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void IncRef() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRef() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) == 0)
      delete this;
  }
};

template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
  explicit BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      p->IncRef();
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old &&
        !_InterlockedDecrement(reinterpret_cast<long *>(&old->uiRefCount)))
      delete old;
  }
  BSTSmartPointer &operator=(T *p) {
    T *old = ptr;
    if (p != old) {
      if (p)
        p->IncRef();
      ptr = p;
      if (old)
        old->DecRef();
    }
    return *this;
  }
};

namespace VATSUtils {
class ValidateStrangerLineOfSightGoalToOriginFunctor
    : public IValidateGoalFunctor {
public:
  ValidateStrangerLineOfSightGoalToOriginFunctor(const ActorHandle &aAttacker,
                                                 const TargetHandle &aTarget)
      : hStranger(aAttacker), hTarget(aTarget) {}
  virtual ~ValidateStrangerLineOfSightGoalToOriginFunctor();
  ActorHandle hStranger;
  TargetHandle hTarget;
};
} // namespace VATSUtils

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void IncRef() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
    void SetLocation(const BSPathingLocation &location) {
      unsigned char saved = Location.uiClientData;
      FUN_1424891f0(&Location, location);
      Location.uiClientData = saved;
    }
  } Start;
  char goalAndRestrictions[0xc0 - 0x48];
  struct BSPathingActorAttributes {
    float fRadius, fHeight, fFloatHeight;
    void *spLockData;
    unsigned uiData;
    unsigned char ucTraversalFlags;
  } ActorAttributes;
  char movementParameters[0x140 - 0xe0];
};
class PathingRequest : public BSPathingRequest {};
class PathingRequestClosePoint : public PathingRequest {
public:
  PathingRequestClosePoint();
  BSTSmartPointer<IValidateGoalFunctor> spValidGoalFunc; // +0x140
  BSPathingLocation MinDistLoc;                          // +0x148
  float fMinDistance;                                    // +0x178
  float fMaxDistance;                                    // +0x17c
  bool bPreferredTrisOnly;                               // +0x180
  bool NonPreferredTrisOnly;
  bool bStochastic;
  bool bSucceeded;
};

inline Actor *AsActor(TESObjectREFR *apRef) {
  return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}
namespace VATSUtils {
// src: PC_PDB_2019 0x140fe7e10
bool SetupDeferredClosePointPath(const NiPointer<Actor> &aspVATSAttacker,
                                 const NiPointer<TESObjectREFR> &aspVATSTarget,
                                 float afMinDist, float afMaxDist) {
  bool bResult = false;
  float fnavmeshZ;
  if (FUN_140fe03a0(aspVATSTarget.get(), fnavmeshZ)) {
    NiPoint3 targetPos = aspVATSTarget.get()->data.Location;
    targetPos.z = fnavmeshZ;
    PathingLocation goalLocation =
        DAT_1458cd038->FUN_140768700(targetPos, aspVATSTarget.get());
    Actor *targetActor = AsActor(aspVATSTarget.get());
    if (targetActor) {
      FindTriangleForLocationTraversableFilter filter(
          FUN_140d71b70(targetActor), 180.0f, 64.0f);
      FUN_142489fb0(&goalLocation, filter);
    }
    DAT_1437b3008 = FLT_MAX;
    DAT_145ad70f8 = targetPos;
    BSTSmartPointer<PathingRequestClosePoint> bsspRequest(
        new PathingRequestClosePoint());
    bsspRequest->ActorAttributes.ucTraversalFlags =
        FUN_140d71b70(aspVATSAttacker.get());
    bsspRequest->Start.SetLocation(goalLocation);
    bsspRequest->fMinDistance = afMinDist;
    FUN_1424891f0(&bsspRequest->MinDistLoc, goalLocation);
    bsspRequest->fMaxDistance = afMaxDist;
    bsspRequest->bPreferredTrisOnly = false;
    bsspRequest->bStochastic = true;
    bsspRequest->ActorAttributes.fRadius = FUN_140d864d0(aspVATSAttacker.get());
    {
      ActorHandle attackerHandle;
      TargetHandle targetHandle;
      BSTSmartPointer<IValidateGoalFunctor> spFilter(
          new VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor(
              FUN_140d89690(aspVATSAttacker.get(), attackerHandle),
              FUN_140411410(aspVATSTarget.get(), targetHandle)));
      bsspRequest->spValidGoalFunc = spFilter.ptr;
    }
    FUN_1424c28b0(bsspRequest.ptr);
    BSTSmartPointer<BSPathingRequest> spRequest(bsspRequest.ptr);
    if (FUN_14000c5a0(&DAT_145ad70e0, *aspVATSAttacker.get(), spRequest, 1.0f,
                      true)) {
      bResult = true;
      DAT_145ad7020 = bResult;
      DAT_1437b300c = 0.0f;
    }
  }
  return bResult;
}
} // namespace VATSUtils

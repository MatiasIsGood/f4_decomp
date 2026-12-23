// src/f4staging/f4blk_140010000_5_f5_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include <float.h>
#include <intrin.h>

// @f4 0x140015280
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140015280 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSPathingRequest;
class BSPathingAvoidNodeArray;

// The shared interfaces omit GetLinearVelocity and leave pathing slot 2 unnamed.
struct ReferenceMethods {
  void *beforeVelocity[172];
  void (*GetLinearVelocity)(const TESObjectREFR *, NiPoint3 &);
};
struct MovementMethods {
  void *beforePathingLocation[2];
  void (*GetPathingLocation)(const IMovementState *, BSPathingLocation &);
};

// The actor is the implicit first argument of these calls.
// The returned pointer is compared to the active request and released with it.
extern bool FUN_140dae8e0(const Actor *, void *);
extern bool FUN_140daf860(const Actor *);
extern float FUN_140d87570(const Actor *);
extern float FUN_140d875a0(const Actor *);
extern float FUN_140d875d0(const Actor *);
extern void FUN_140daef70(Actor *, void *, BSPathingLocation &, float,
                          BSPathingAvoidNodeArray *, bool);
extern bool FUN_140dae310(Actor *, void *);

struct BSNavmeshWaypoint {
  NiPoint3 Position;
  unsigned short usTriangleIndex;
  unsigned int uiFlags;
};

// Both locations are constructed in place and destroyed in reverse order.
extern void FUN_142488da0(BSPathingLocation *);
extern void FUN_142489110(BSPathingLocation *, const NiPoint3 &, const BSPathingLocation &);
extern void FUN_1424891c0(BSPathingLocation *);
struct PathLocation : BSPathingLocation {
  PathLocation() { FUN_142488da0(this); }
  PathLocation(const NiPoint3 &position, const BSPathingLocation &origin) {
    FUN_142489110(this, position, origin);
  }
  ~PathLocation() { FUN_1424891c0(this); }
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
  virtual ~IMovementParameters();
  void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRef() {
    if (_InterlockedExchangeAdd(reinterpret_cast<long *>(&uiRefCount), -1) - 1 == 0)
      delete this;
  }
};
class MovementParameters : public IMovementParameters {
public:
  NiPoint3 MaxRotationSpeedMult;
  float fMaxSpeed, fAcceleration, fDeceleration, fAngleAcceleration;
};
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer() : pObject(0) {}
  BSTSmartPointer(T *p) : pObject(p) {
    if (p)
      p->IncRef();
  }
  ~BSTSmartPointer() {
    T *obj = pObject;
    if (obj)
      obj->DecRef();
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) {
    T *old = pObject;
    if (p.pObject != old) {
      if (p.pObject)
        p.pObject->IncRef();
      pObject = p.pObject;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  T *operator->() const { return pObject; }
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  char pathingData[0x100 - 0xc];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char searchData[0x38];
  void DecRef() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) == 0)
      delete this;
  }
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  static void *operator new(size_t);
};
extern void *FUN_1400030d0(size_t);
inline void *PathingRequest::operator new(size_t size) {
  return FUN_1400030d0(size);
}

class BSPathingSolution;
class IProcedureTreeExecState {};
class BGSProcedureRangeExecState : public IProcedureTreeExecState {
public:
  char execState[0x18];
  BSPathingLocation CurrentTargetLocation;
  char ValidWaypoints[0x18];
  char InvalidWaypoints[0x18];
  BSNavmeshWaypoint CurrentWaypoint;
  char WarpUtil[0xc];
  float fLastWaypointEvalTime;
  unsigned hActor;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<MovementParameters> spParameters;
  void *spMessageQueue;
  BSPathingRequest *spRequestFromLeaderToLocation;
  enum RANGE_STATE { Unset, Guided = 4 } eState;
  unsigned eDestination;
  BSPathingSolution *spSolution;
  int iSpliceStartIndex, iSpliceEndIndex;
  float MovementTimer, GoToLeaderCooldown, SideSwitchCooldown;
  NiPoint3 IdleWanderPoint;
  bool bDoSplice, bPreferRightSide, RequiresDirectPathFromLeader, IsVisible;
  TESObjectREFR *spLeaderRef;
};

class BGSProcessParams {
public:
  Actor &rProcessingActor;
};
class BGSProcessContext {
public:
  BGSProcessParams &rParams;
  IProcedureTreeExecState &rExecState;
};
class BGSProcedureRange {
public:
  bool DoGuidedRanging(BGSProcessContext &arContext) const;
};

extern Actor *DAT_145aa4388;
extern float DAT_14371c608, DAT_145b5b6d0, DAT_1436cc300, DAT_1436cc450,
    DAT_1436cc330;
extern float DAT_142c4b198;
extern uint64_t DAT_145b5b6d8;
extern NiPoint3 DAT_1436cc2c8;

// Member calls pass the state or location first.
extern bool FUN_140018b60(BGSProcedureRangeExecState const *);
extern bool FUN_14001b8e0();
extern void FUN_1400189c0(BGSProcedureRangeExecState *, float);
extern void FUN_140018810(BGSProcedureRangeExecState *,
                          BSNavmeshWaypoint const &, float);
extern bool FUN_140018ca0(BGSProcedureRangeExecState *, Actor const *,
                          BSNavmeshWaypoint &);
extern bool FUN_142489a90(BSPathingLocation *);
extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *,
                                        BSPathingLocation const &);
// These assignments receive the smart pointer by address and discard its returned reference.
extern void *FUN_14000d790(void *, BSPathingRequest *);
extern void *FUN_140020560(void *, BSPathingSolution *);

static inline float LengthSquared(const NiPoint3 &p) {
  return p.Dot(p);
}

// src: PC_PDB_2019 0x140015280
bool BGSProcedureRange::DoGuidedRanging(BGSProcessContext &arContext) const
    {
  BGSProcedureRangeExecState &state =
      static_cast<BGSProcedureRangeExecState &>(arContext.rExecState);
  bool guided = false;
  TESObjectREFR *ref = state.spLeaderRef;
  Actor *leader =
      ref ? (ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0) : 0;
  if (leader) {
    Actor *actor = &arContext.rParams.rProcessingActor;
    if (FUN_140018b60(&state) &&
        (leader != DAT_145aa4388 || !FUN_14001b8e0())) {
      guided = false;
    } else {
      NiPoint3 actorPos = actor->data.Location;
      NiPoint3 leaderPos = leader->data.Location;
      NiPoint3 leaderVel;
      const ReferenceMethods *methods = *reinterpret_cast<const ReferenceMethods *const *>(leader);
      methods->GetLinearVelocity(leader, leaderVel);
      float speedSquared = LengthSquared(leaderVel);

      leaderPos += leaderVel * (DAT_145b5b6d0 * DAT_14371c608);
      leaderPos -= actorPos;
      if (LengthSquared(leaderPos) <
          4.f * DAT_1436cc300 * DAT_1436cc300) {
        float currentTime = static_cast<float>(DAT_145b5b6d8) * 0.001f;
        FUN_1400189c0(&state, currentTime);
        BSTSmartPointer<BSPathingRequest> spcurrentRequest;
        FUN_140dae8e0(actor, &spcurrentRequest);
        if (spcurrentRequest.pObject &&
            state.spRequest.pObject == spcurrentRequest.pObject &&
            FUN_140daf860(actor) &&
            state.CurrentWaypoint.usTriangleIndex != 0xffff)
          FUN_140018810(&state, state.CurrentWaypoint, currentTime);
        if (state.CurrentWaypoint.usTriangleIndex != 0xffff &&
            state.spRequest.pObject &&
            !(speedSquared > DAT_142c4b198 &&
              currentTime - state.fLastWaypointEvalTime > DAT_1436cc450) &&
            currentTime - state.fLastWaypointEvalTime < 3.f) {
          guided = true;
        } else {
          BSNavmeshWaypoint targetWaypoint;
          if (FUN_140018ca0(&state, actor, targetWaypoint)) {
            if (!state.spRequest.pObject ||
                targetWaypoint.usTriangleIndex !=
                    state.CurrentWaypoint.usTriangleIndex ||
                !(LengthSquared(targetWaypoint.Position -
                                state.CurrentWaypoint.Position) <
                  DAT_142c4b198) ||
                state.eState != state.Guided) {
              state.CurrentWaypoint = targetWaypoint;
              NiPoint3 newTargetPos(targetWaypoint.Position);
              PathLocation currentLoc;
              const IMovementState *movement = actor;
              const MovementMethods *movementMethods =
                  *reinterpret_cast<const MovementMethods *const *>(movement);
              movementMethods->GetPathingLocation(movement, currentLoc);
              PathLocation targetLocation(newTargetPos, currentLoc);
              FUN_142489a90(&targetLocation);
              FUN_1424891f0(&state.CurrentTargetLocation, targetLocation);
              FUN_14000d790(&state.spRequest, new PathingRequest);
              state.spParameters->fMaxSpeed = 2.5f;
              state.spParameters->MaxRotationSpeedMult = DAT_1436cc2c8;
              state.spParameters->fAcceleration = FUN_140d87570(actor);
              state.spParameters->fDeceleration = FUN_140d875a0(actor);
              state.spParameters->fAngleAcceleration = FUN_140d875d0(actor);
              state.bDoSplice = false;
              FUN_140020560(&state.spSolution, 0);
              FUN_140daef70(actor, &state.spRequest, state.CurrentTargetLocation,
                            DAT_1436cc330, 0, false);
              state.spRequest->spDefaultParameters = state.spParameters.pObject;
              FUN_140dae310(actor, &state.spRequest);
              state.eState = state.Guided;
            }
            guided = true;
          } else {
            state.CurrentWaypoint.usTriangleIndex = 0xffff;
          }
        }
      }
    }
  }
  if (!guided && state.eState == state.Guided) {
    state.eState = state.Unset;
    state.eDestination = 0;
    state.RequiresDirectPathFromLeader = false;
    state.IsVisible = (arContext.rParams.rProcessingActor.nVisFlags & 1) != 0;
    state.fLastWaypointEvalTime = -FLT_MAX;
  }
  return guided;
}
}   // namespace f4m_140015280
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

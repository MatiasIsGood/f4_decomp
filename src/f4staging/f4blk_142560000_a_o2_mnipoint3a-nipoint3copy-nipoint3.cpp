// src/f4staging/f4blk_142560000_a_o2_mnipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "NiPoint3A.h"
#include "IMovementState.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"

// @f4 0x14256a000
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14256a000 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class IMovementParameters : public BSIntrusiveRefCounted {
public:
  virtual ~IMovementParameters();
};
template <> class BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> {
public:
  IMovementParameters *value;
  BSTSmartPointer(const BSTSmartPointer &rhs) : value(rhs.value) {
    if (value)
      _InterlockedIncrement(reinterpret_cast<long *>(&value->uiRefCount));
  }
  void reset() {
    if (value) {
      IMovementParameters *old = value;
      value = 0;
      if (!_InterlockedDecrement(reinterpret_cast<long *>(&old->uiRefCount)))
        delete old;
    }
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) {
    IMovementParameters *old = value;
    if (p.value != old) {
      if (p.value)
        _InterlockedIncrement(reinterpret_cast<long *>(&p.value->uiRefCount));
      value = p.value;
      if (old && !_InterlockedDecrement(reinterpret_cast<long *>(&old->uiRefCount)))
        delete old;
    }
    return *this;
  }
};
typedef BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> ParameterRef;
struct BSPathingGoal {
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};

class BSPathingRequest {
public:
  unsigned char requestBase[16];
  unsigned char Start[56];
  BSPathingGoal Goal;
  unsigned char Restrictions[24], SearchParameters[16];
  unsigned char ActorAttributes[32], ActorAvoidanceParameters[32];
  ParameterRef spDefaultParameters;
};
// The state interface omits these two nonvirtual methods from its declaration.
extern bool FUN_1424cbac0(const IMovementState *self);
extern float FUN_1424cbc30(const IMovementState *self, float fSpeed);
class BSPathingFaceTarget;
class IMovementFaceTargetInterface : public IMovementInterface {
public:
  virtual const BSPathingFaceTarget *GetFaceTarget() const;
  virtual bool IsFaceTargetDone() const;
};
class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void RegisterInterface();
  virtual void UnregisterInterface();
  virtual IMovementFaceTargetInterface *GetInterfaceByName(const BSFixedString &name);
};
extern const BSFixedString DAT_146594890;

class BSPathingSolution;
struct __declspec(align(16)) PathFollowerStateUpdateData {
  NiPoint3A CurrentLocation, CurrentEuler;
  const BSPathingRequest *spRequest;
  const BSPathingSolution *spPath;
  const IMovementState &rMovementState;
  IMovementControllerRegisterInterface *pRegisterInterface;
  const NiPoint3A &rCurrentPointOnPath;
  float fCurrentParameter, fDistanceToGoal, fTimeDelta;
};
struct __declspec(align(16)) MovementVector {
  MovementVector() {}
  MovementVector(const NiPoint3 &e, float s) : EulerAngles(e), fSpeed(s) {}
  const MovementVector &operator=(const MovementVector &source) {
    _mm_store_ps(&EulerAngles.x, _mm_load_ps(&source.EulerAngles.x));
    fSpeed = source.fSpeed;
    return *this;
  }
  NiPoint3A EulerAngles;
  float fSpeed;
};
template <class T> struct WeightedModifier {
  WeightedModifier() {}
  WeightedModifier(const T &v, float w) : fWeight(w), Value(v) {}
  float fWeight;
  T Value;
};
template <> struct WeightedModifier<ParameterRef> {
  float fWeight;
  ParameterRef Value;
  WeightedModifier(const ParameterRef &p, float weight) : fWeight(weight), Value(p) {}
};
class MovementPlannerAgentReturnDataSmallDelta {
public:
  WeightedModifier<MovementVector> Translation;
  WeightedModifier<NiPoint3> Angle;
  WeightedModifier<ParameterRef> spParameters;
  void *rMovingSphereObstacles, *rPolygonObstacles;
  float fPredictedGoalPathingDistance, fPredictedGoalSpeedAtGoal, fDistanceUntilAction, fRequestedSpeedAtAction;
  bool bValidGoalData, bPredictedGoalSoftGoalRadius, bValidActionData;
};
struct MovementTweenerAgentOutputData;
extern const float DAT_142c48d60;

class BSPathingFaceTarget {
public:
  bool IsWithinTolerance(const IMovementState &arState) const;
  void ComputeTargetAngle(const IMovementState &arState, NiPoint3 &arRetAngle) const;
  int eType;
  NiPoint3 Point;
  float fAngle, fAngleToleranceCCW, fAngleToleranceCW;
};
class IPathFollowerState {
public:
  enum PATH_FOLLOWER_STATE_RESULT { PFSR_CONTINUE = 0, PFSR_FINISHED = 1 };
  virtual ~IPathFollowerState();
};
class PathFollowerStateTurnToAngle : public IPathFollowerState {
public:
  virtual PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData &arData,
                                            MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData,
                                            MovementTweenerAgentOutputData &);
  BSPathingFaceTarget FaceTarget;
};

// src: PC_PDB_2019 0x14256a000
IPathFollowerState::PATH_FOLLOWER_STATE_RESULT
PathFollowerStateTurnToAngle::Update(const PathFollowerStateUpdateData &arData,
                                     MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData,
                                     MovementTweenerAgentOutputData &) {
  PATH_FOLLOWER_STATE_RESULT result = PFSR_CONTINUE;
  IMovementFaceTargetInterface *pInterface = arData.pRegisterInterface
      ? arData.pRegisterInterface->GetInterfaceByName(DAT_146594890) : 0;
  if ((pInterface && !pInterface->IsFaceTargetDone()) || FaceTarget.IsWithinTolerance(arData.rMovementState))
    result = PFSR_FINISHED;
  else {
    NiPoint3 targetAngle = arData.CurrentEuler;
    if (!FUN_1424cbac0(&arData.rMovementState))
      FaceTarget.ComputeTargetAngle(arData.rMovementState, targetAngle);
    MovementVector desired(targetAngle, 0);
    WeightedModifier<MovementVector> command;
    arReturnPlannerData.Angle.fWeight = .5f;
    arReturnPlannerData.Angle.Value.z = targetAngle.z;
    command.fWeight = 1.0f;
    arReturnPlannerData.Angle.Value.x = targetAngle.x;
    arReturnPlannerData.Angle.Value.y = targetAngle.y;
    command.Value = desired;
    arReturnPlannerData.Translation = command;
    arReturnPlannerData.bValidGoalData = true;
    arReturnPlannerData.fPredictedGoalPathingDistance = arData.fDistanceToGoal;
    arReturnPlannerData.fPredictedGoalSpeedAtGoal =
        FUN_1424cbc30(&arData.rMovementState, arData.spRequest->Goal.fNormalizedSpeedAtGoal);
    arReturnPlannerData.bPredictedGoalSoftGoalRadius = (arData.spRequest->Goal.Location.uiClientData & 3) == 1;
    WeightedModifier<ParameterRef> weighted(arData.spRequest->spDefaultParameters, 1.f);
    arReturnPlannerData.spParameters.fWeight = weighted.fWeight;
    arReturnPlannerData.spParameters.Value = weighted.Value;
    weighted.Value.reset();
  }
  return result;
}
}   // namespace f4m_14256a000
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

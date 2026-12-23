// src/f4staging/f4blk_142560000_8_f2_mnipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <math.h>
#include "NiPoint3A.h"
#include "IMovementState.h"

// @f4 0x1425682e0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1425682e0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class __declspec(align(16)) PathVector : public NiPoint3A {
public:
  PathVector() {}
  PathVector &operator=(const PathVector &v) {
    _mm_store_ps(&x, _mm_load_ps(&v.x));
    return *this;
  }
};

struct MovementParameters {
  virtual ~MovementParameters();
  virtual float speed() const;
  long refCount;
};
struct ParameterRef {
  MovementParameters *value;
  ParameterRef(const ParameterRef &rhs) : value(rhs.value) {
    if (value)
      _InterlockedIncrement(&value->refCount);
  }
  void reset() {
    if (value) {
      MovementParameters *old = value;
      value = 0;
      if (!_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
  ParameterRef &operator=(const ParameterRef &p) {
    MovementParameters *old = value;
    if (p.value != old) {
      if (p.value)
        _InterlockedIncrement(&p.value->refCount);
      value = p.value;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
};

// These calls pass the state in the first argument and dispatch speed through slot seven.
extern bool FUN_1424cbb70(const IMovementState *self);
extern bool FUN_1424cbb90(const IMovementState *self);
extern float FUN_1424cbc30(const IMovementState *self, float afSpeed);
extern float FUN_1424cb530(const IMovementState *self);
struct MovementStateMethods {
  void *beforeMaxSpeed[7];
  float (*GetMaxSpeed)(const IMovementState *);
};

struct MovementRequest {
  char requestData[0x83];
  unsigned char mode;
  char movementOptions[0xc];
  float fSpeed;
  char pathOptions[0x100 - 0x94];
  ParameterRef parameters;
};

struct PathIdleData {
  char idleData[0x154];
  float fEndParameter;
};

struct IAgentQuery {
  virtual void vf0();
  virtual void vf1();
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void ProjectToEnd(float afSpeed, float afDistance, const float *apParameter, float &arResult);
};
struct IAgentContext {
  virtual void vf0();
  virtual void vf1();
  virtual void vf2();
  virtual IAgentQuery *Query(const void *apType);
};

struct PathPoints {
  char allocator[0x10];
  unsigned size;
};
struct MovementPath {
  char pathState[0x90];
  PathPoints points;
};

struct PathFollowerStateUpdateData {
  PathVector position;
  PathVector rotation;
  MovementRequest *request;
  MovementPath *path;
  IMovementState *pState;
  IAgentContext *pContext;
  PathVector *pActorPosition;
  char pathProgress[4];
  float fDistance;
  float fDeltaTime;
};

struct Motion {
  PathVector angles;
  float speed;
};
struct WeightedMotion {
  float weight;
  Motion motion;
};
struct WeightedParameters {
  float weight;
  ParameterRef parameters;
  WeightedParameters(const ParameterRef &p, float w) : weight(w), parameters(p) {}
};
class MovementPlannerAgentReturnDataSmallDelta {
public:
  WeightedMotion movement;
  float targetWeight;
  NiPoint3 target;
  WeightedParameters motionParameters;
  char timing[0x10];
  float distance, stopDistance, distanceToParameter, nextNodeSpeed;
  bool steer, specialMode;
  unsigned char parameterTarget;
};
struct MovementTweenerAgentOutputData {
  NiPoint3 offset;
};

class ICheckEndReachedFunctor {
public:
  virtual ~ICheckEndReachedFunctor();
  virtual bool IsEndReached() const;
};

class IPathFollowerState {
public:
  enum PATH_FOLLOWER_STATE_RESULT { PFSR_CONTINUE = 0, PFSR_FINISHED = 1 };
  virtual ~IPathFollowerState();
};

namespace IPathFollowerStateUtils {
float GetDistanceToParameter(const PathFollowerStateUpdateData &arDataC, float afNextNodeParameter);
}

extern const float DAT_142c48d60;
extern const float DAT_142c49dd8;
extern const float DAT_142c49ddc;
extern const float DAT_142c54430;
extern const float DAT_146595154;
extern const float DAT_142c5fa44;
extern const float DAT_142c5442c;
extern const float DAT_142d57cdc;
extern const float DAT_142c48d68;
extern const bool DAT_1438ad680;
extern const __m128 DAT_142c4a520;
extern const NiPoint3 DAT_1438487e0;
extern const char DAT_146594690[];

class PathFollowerStateFollowPathToParameter : public IPathFollowerState {
public:
  virtual PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData &arData,
                                            MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData,
                                            MovementTweenerAgentOutputData &arReturnTweenerData);

private:
  static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData &arData,
                                              bool &arbActorVectorToPathContributing,
                                              NiPoint3A &arRetDirection);

  __declspec(align(16)) NiPoint3A GoalPosition;
  const ICheckEndReachedFunctor *pEndReachedFunctor;
  // Only the stored pointer is read. The state keeps ownership throughout the update.
  PathIdleData *spAnimationAtEndParameter;
  float fNextNodeSpeed;
  float fNextNodeParameter;
  bool bActorVectorToPathContributing;
  bool bPassedParameterIsGoal;
  bool bNextNodeSpeedNormalized;
};

static __forceinline __m128 length3(__m128 v) {
  __m128 sq = _mm_mul_ps(v, v);
  __m128 t = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, t);
  t = _mm_shuffle_ps(t, t, 0x55);
  sq = _mm_add_ss(sq, t);
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
  return _mm_and_ps(length, _mm_cmpneq_ps(length, DAT_142c4a520));
}

// src: PC_PDB_2019 0x1425682e0
IPathFollowerState::PATH_FOLLOWER_STATE_RESULT
PathFollowerStateFollowPathToParameter::Update(const PathFollowerStateUpdateData &arData,
                                               MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData,
                                               MovementTweenerAgentOutputData &arReturnTweenerData) {
  PATH_FOLLOWER_STATE_RESULT status;
  if (pEndReachedFunctor && pEndReachedFunctor->IsEndReached())
    status = PFSR_FINISHED;
  else if (arData.path->points.size > 0) {
    PathVector movementDirection;
    if (ComputeCurrentMovementDirection(arData, bActorVectorToPathContributing, movementDirection)) {
      float fsyncSpeedSpeedC = arData.request->parameters.value->speed();
      Motion desired;
      desired.speed = fsyncSpeedSpeedC;
      desired.angles.x = -atan2f(movementDirection.z, sqrtf(movementDirection.x * movementDirection.x +
                                                            movementDirection.y * movementDirection.y));
      desired.angles.y = 0;
      desired.angles.z = atan2f(movementDirection.x, movementDirection.y);
      WeightedMotion command;
      command.weight = DAT_142c48d60;
      command.motion = desired;
      arReturnPlannerData.movement = command;
      WeightedParameters weighted(arData.request->parameters, 1.f);
      arReturnPlannerData.motionParameters.weight = weighted.weight;
      arReturnPlannerData.motionParameters.parameters = weighted.parameters;
      weighted.parameters.reset();
      if (FUN_1424cbb70(arData.pState)) {
        NiPoint3 target = DAT_1438487e0;
        arReturnPlannerData.targetWeight = .5f;
        arReturnPlannerData.target = target;
      } else {
        arReturnPlannerData.targetWeight = .5f;
        arReturnPlannerData.target = NiPoint3(0.f, 0.f, arReturnPlannerData.movement.motion.angles.z);
      }
      arReturnPlannerData.steer = true;
      PathVector vectorToGoal;
      _mm_store_ps(&vectorToGoal.x, GoalPosition - *arData.pActorPosition);
      if (!FUN_1424cbb90(arData.pState))
        vectorToGoal.z = 0;
      float distance;
      if (bPassedParameterIsGoal)
        distance = _mm_cvtss_f32(length3(vectorToGoal));
      else
        distance = arData.fDistance;
      arReturnPlannerData.distance = distance;
      arReturnPlannerData.stopDistance = FUN_1424cbc30(arData.pState, arData.request->fSpeed);
      arReturnPlannerData.specialMode = (arData.request->mode & 3) == 1;
      int parameterTarget = !bPassedParameterIsGoal || spAnimationAtEndParameter;
      arReturnPlannerData.parameterTarget = static_cast<unsigned char>(parameterTarget);
      if (arReturnPlannerData.parameterTarget) {
        arReturnPlannerData.distanceToParameter =
            IPathFollowerStateUtils::GetDistanceToParameter(arData, fNextNodeParameter);
        arReturnPlannerData.nextNodeSpeed =
            bNextNodeSpeedNormalized ? FUN_1424cbc30(arData.pState, fNextNodeSpeed) : fNextNodeSpeed;
      }
      float heading = FUN_1424cb530(arData.pState);
      float angleDelta;
      if (movementDirection.x == 0 && movementDirection.y == 0)
        angleDelta = DAT_142c49dd8;
      else {
        angleDelta = movementDirection.GetZAngleFromVector() - heading;
        if (angleDelta > DAT_142c49dd8)
          angleDelta = fmodf(angleDelta - DAT_142c49ddc, DAT_142c54430) - DAT_142c49dd8;
        else if (angleDelta < DAT_142c49ddc)
          angleDelta = fmodf(angleDelta - DAT_142c49ddc, DAT_142c54430) + DAT_142c49dd8;
      }
      if (!bActorVectorToPathContributing && fabsf(angleDelta) < DAT_146595154 && DAT_1438ad680) {
        PathVector actorToPathVector;
        _mm_store_ps(&actorToPathVector.x, *arData.pActorPosition - arData.position);
        actorToPathVector.z = 0;
        __m128 v = actorToPathVector;
        __m128 sq = _mm_mul_ps(v, v);
        __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
        sq = _mm_add_ss(sq, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        sq = _mm_add_ss(sq, yz);
        __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
        v = _mm_div_ps(v, length);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());

        float threshold = DAT_142c5fa44 / arData.fDeltaTime * DAT_142c5442c;
        v = _mm_and_ps(v, nonzero);
        v = _mm_and_ps(v, _mm_cmpneq_ps(length, DAT_142c4a520));
        length = _mm_and_ps(length, _mm_cmpneq_ps(length, DAT_142c4a520));
        float magnitude = _mm_cvtss_f32(length);
        if (magnitude > threshold) {
          float limit = (*reinterpret_cast<const MovementStateMethods *const *>(arData.pState))
                            ->GetMaxSpeed(arData.pState) *
                        DAT_142d57cdc * arData.fDeltaTime;
          if (!(magnitude < limit))
            magnitude = limit;
          v = _mm_mul_ps(v, _mm_set1_ps(magnitude));
          float vY = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
          float vX = _mm_cvtss_f32(v);
          v = _mm_shuffle_ps(v, v, 0xaa);
          arReturnTweenerData.offset.x = vX;
          arReturnTweenerData.offset.z = _mm_cvtss_f32(v);
          arReturnTweenerData.offset.y = vY;
        }
      }
      status = PFSR_CONTINUE;
      if (spAnimationAtEndParameter && arData.pContext) {
        IAgentQuery *query = arData.pContext->Query(DAT_146594690);
        if (query) {
          float speed = FUN_1424cbc30(arData.pState, fsyncSpeedSpeedC);
          union {
            float result;
            unsigned bits;
          } projection;
          // Start with the largest finite float in case the query leaves the result untouched.
          projection.bits = 0x7f7fffff;
          query->ProjectToEnd(speed, arReturnPlannerData.distanceToParameter,
                              &spAnimationAtEndParameter->fEndParameter, projection.result);
          if (projection.result < DAT_142c48d68) {
            __m128 delta =
                _mm_mul_ps(_mm_set1_ps((projection.result - speed) * arData.fDeltaTime), movementDirection);
            float deltaY = _mm_cvtss_f32(_mm_shuffle_ps(delta, delta, 0x55));
            arReturnTweenerData.offset.x += _mm_cvtss_f32(delta);
            delta = _mm_shuffle_ps(delta, delta, 0xaa);
            arReturnTweenerData.offset.z += _mm_cvtss_f32(delta);
            arReturnTweenerData.offset.y += deltaY;
          }
        }
      }
    } else
      status = PFSR_FINISHED;
  } else
    status = PFSR_CONTINUE;
  return status;
}
}   // namespace f4m_1425682e0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

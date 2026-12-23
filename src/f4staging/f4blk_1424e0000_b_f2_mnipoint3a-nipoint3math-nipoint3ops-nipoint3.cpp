// src/f4staging/f4blk_1424e0000_b_f2_mnipoint3a-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include <float.h>

// @f4 0x1424eb720
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424eb720 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DAT_142c4a520;
extern const float DAT_142c48d60;

class __declspec(align(16)) MovementVector {
public:
  NiPoint3A EulerAngles;
  float fSpeed;
  void setYaw(float yaw) {
    EulerAngles.y = 0;
    EulerAngles.z = yaw;
  }
};

extern void FUN_1424e9d80(float afZAngle, float afXAngle, float afYAngle, NiMatrix3 &arOutRotation);
extern unsigned int FUN_1425641d0(const NiPoint3 &arRayStart, const NiPoint3 &arRayEnd,
                                  const NiPoint3 &arSphereCenter, float afSphereRadius,
                                  float &arfRetTOI, float &arfRetTOE);
extern bool FUN_1424c75f0(const NiPoint3 &arSegment1, const NiPoint3 &arSegment2,
                          const NiPoint3 &arLine1, const NiPoint3 &arLine2,
                          float &arfReturnParameter);
extern void FUN_140f4d0b0(NiPoint3A &arAngleVector);

static inline float vectorLength(__m128 vector) {
  __m128 sq = _mm_mul_ps(vector, vector);
  __m128 zy = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, zy);
  zy = _mm_shuffle_ps(zy, zy, 0x55);
  sq = _mm_add_ss(sq, zy);
  __m128 root = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
  return _mm_cvtss_f32(_mm_and_ps(root, _mm_cmpneq_ps(root, DAT_142c4a520)));
}

static inline NiPoint3 velocity(const MovementVector &motion) {
  if (motion.fSpeed > 0.0f) {
    NiMatrix3 basis;
    FUN_1424e9d80(motion.EulerAngles.z, motion.EulerAngles.x, motion.EulerAngles.y, basis);
    return NiPoint3(basis.m_pEntry[1].v.x, basis.m_pEntry[1].v.y, basis.m_pEntry[1].v.z) *
           motion.fSpeed;
  }
  return NiPoint3::ZERO;
}

static inline float clampTurn(float value, float low, float high) {
  if (value > high)
    return high;
  if (value < low)
    return low;
  return value;
}
static inline void acceptHit(float &fraction, float hit) {
  if (hit >= 0 && hit < fraction)
    fraction = hit;
}
static inline NiPoint3 direction(float a) { return NiPoint3(cosf(a), sinf(a), 0); }

namespace MovementUtils {
// src: PC_PDB_2019 0x1424eb720
void DampenMovementVector(const MovementVector &arCurrentVel, const MovementVector &arTargetVel,
                          float afAcceleration, float afDeceleration,
                          const NiPoint3 &arMaxRotationSpeed, float afTimeDelta,
                          MovementVector &arOutVel) {
  NiPoint3 currentVel = velocity(arCurrentVel);
  float currentSpeed = arCurrentVel.fSpeed;
  NiPoint3 targetVel = velocity(arTargetVel);
  float maximumSpeed = currentSpeed + afAcceleration * afTimeDelta;
  float minimumSpeed = currentSpeed - afDeceleration * afTimeDelta;
  if (minimumSpeed < 0)
    minimumSpeed = 0;
  float speedFraction = 1.0f;
  {
    // Intersect the velocity segment with both speed limits.
    float fintersectionAccelTemp1 = FLT_MAX, fintersectionAccelTemp2 = FLT_MAX;
    if (minimumSpeed > 0) {
      FUN_1425641d0(currentVel, targetVel, NiPoint3::ZERO, minimumSpeed, fintersectionAccelTemp1,
                    fintersectionAccelTemp2);
      acceptHit(speedFraction, fintersectionAccelTemp1);
      acceptHit(speedFraction, fintersectionAccelTemp2);
    }
    FUN_1425641d0(currentVel, targetVel, NiPoint3::ZERO, maximumSpeed, fintersectionAccelTemp1,
                  fintersectionAccelTemp2);
    acceptHit(speedFraction, fintersectionAccelTemp1);
    acceptHit(speedFraction, fintersectionAccelTemp2);
  }
  const NiPoint3 fromPlanar(currentVel.x, currentVel.y, 0);
  float planar = fromPlanar.XYLength();
  float headingFraction = speedFraction;
  if (fabsf(planar) >= DAT_142c48d60) {
    float fintersectionYawTemp = FLT_MAX;
    float yaw = arCurrentVel.EulerAngles.z;
    NiPoint3 startDir = direction(yaw);
    NiPoint3A currentVelXY(NiPoint3(startDir.x * planar, startDir.y * planar, 0));
    float goalPlanar = targetVel.XYLength();
    NiPoint3 targetVelXY = direction(arTargetVel.EulerAngles.z);
    targetVelXY.x *= goalPlanar;
    targetVelXY.y *= goalPlanar;
    // Bound horizontal turning over this time step.
    float turn = afTimeDelta * arMaxRotationSpeed.z;
    NiPoint3 leftAxis = direction(yaw - turn);
    NiPoint3 rightAxis = direction(yaw + turn);
    NiPoint3A leftMax(NiPoint3(leftAxis.x * maximumSpeed, leftAxis.y * maximumSpeed, 0));
    NiPoint3A rightMax(NiPoint3(rightAxis.x * maximumSpeed, rightAxis.y * maximumSpeed, 0));
    FUN_1424c75f0(currentVelXY, targetVelXY, NiPoint3::ZERO, leftMax, fintersectionYawTemp);
    acceptHit(headingFraction, fintersectionYawTemp);
    FUN_1424c75f0(currentVelXY, targetVelXY, NiPoint3::ZERO, rightMax, fintersectionYawTemp);
    acceptHit(headingFraction, fintersectionYawTemp);
  }
  NiPoint3 change = targetVel - currentVel;
  float planarFraction = speedFraction;
  acceptHit(planarFraction, headingFraction);
  NiPoint3 finalVelocity;
  finalVelocity.x = currentVel.x + change.x * planarFraction;
  finalVelocity.y = currentVel.y + change.y * planarFraction;
  finalVelocity.z = currentVel.z + change.z * speedFraction;
  float horizontal = finalVelocity.XYLength();
  __declspec(align(16)) NiPoint3A newMovementVector(finalVelocity);
  if (vectorLength(_mm_load_ps(&newMovementVector.x)) < 0.1f) {
    __declspec(align(16)) NiPoint3A deltaAngles =
        arTargetVel.EulerAngles - arCurrentVel.EulerAngles;
    if (fabsf(horizontal) <= 0.001f)
      deltaAngles.z = 0;
    if (fabsf(finalVelocity.z) <= 0.001f)
      deltaAngles.x = 0;
    FUN_140f4d0b0(deltaAngles);
    NiPoint3 limits = arMaxRotationSpeed * afTimeDelta;
    deltaAngles.x = clampTurn(deltaAngles.x, -limits.x, limits.x);
    deltaAngles.y = clampTurn(deltaAngles.y, -limits.y, limits.y);
    deltaAngles.z = clampTurn(deltaAngles.z, -limits.z, limits.z);
    float speed = vectorLength(_mm_load_ps(&newMovementVector.x));
    NiPoint3A next(_mm_add_ps(_mm_load_ps(&deltaAngles.x), arCurrentVel.EulerAngles));
    arOutVel.EulerAngles = NiPoint3(next.x, next.y, next.z);
    arOutVel.fSpeed = speed;
  } else {
    float speed = vectorLength(_mm_load_ps(&newMovementVector.x));
    arOutVel.EulerAngles.x = -atan2f(finalVelocity.z, horizontal);
    arOutVel.EulerAngles.y = 0;
    arOutVel.EulerAngles.z = atan2f(finalVelocity.x, finalVelocity.y);
    arOutVel.fSpeed = speed;
    if (fabsf(horizontal) <= 0.001f) {
      arOutVel.setYaw(arCurrentVel.EulerAngles.z);
    }
    if (fabsf(finalVelocity.z) <= 0.001f) {
      arOutVel.EulerAngles.x = arCurrentVel.EulerAngles.x;
      arOutVel.EulerAngles.y = 0;
    }
  }
}
} // namespace MovementUtils
}   // namespace f4m_1424eb720
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

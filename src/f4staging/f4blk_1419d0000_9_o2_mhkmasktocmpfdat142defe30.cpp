// src/f4staging/f4blk_1419d0000_9_o2_mhkmasktocmpfdat142defe30.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142defe30
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419d91f0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace f4m_1419d91f0 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatOne DAT_142db9e80
#define hkSse_pi DAT_142db9e10
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_signMask DAT_142db9e00
#define g_vectorfConstants DAT_143828450
#define HK_MASKTOCMP_F DAT_142defe30

struct hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime,
      m_subStepInvDeltaTime, m_frameDeltaTime, m_frameInvDeltaTime,
      m_invNumSteps, m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd,
      m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
  int stepPadding;
};
struct hkpVelocityAccumulator;
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};

struct AngularLimitInfo {
  hkVector4f axis;
  float minAngle, maxAngle, angle, tau;
};
struct hkpTwistLimitConstraintAtom {
  unsigned short m_type;
  unsigned char m_isEnabled, m_twistAxis, m_refAxis;
  float m_minAngle, m_maxAngle, m_angularLimitsTauFactor;
};
struct hkpConstraintQueryOut;
static __forceinline void hkInternalConstraintUtils_inlineCalcRelativeAngle(
    const hkVector4f &twistA, const hkVector4f &twistB, const hkVector4f &refA,
    const hkVector4f &refB, hkVector4f &axisOut, float &angleOut,
    float &tauMax) {
  hkVector4f axis;
  axis.setAdd(twistB, twistA);
  hkSimdFloat32 length = axis.length<3>();
  if (length > hkSimdFloat32::fromFloat(1e-16f)) {
    (length * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>())
        .store<1>(&tauMax);
    axis.mul(length.reciprocal());
  } else {
    tauMax = 0;
    axis = twistB;
  }
  hkRotationf basis;
  hkVector4f &tangent = basis.getColumn(1);
  hkVector4f &normal = basis.getColumn(2);
  basis.getColumn(0) = axis;
  tangent.setCross(axis, refB);
  normal.setCross(tangent, basis.getColumn(0));
  hkSimdFloat32 sinAngle = tangent.dot<3>(refA);
  hkSimdFloat32 cosAngle = normal.dot<3>(refA);
  hkVector4fUtil::atan2(sinAngle, cosAngle).store<1>(&angleOut);
  axisOut = axis;
}

namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419d91f0
hkResult bulidJacobianFromTwistLimitAtom(
    const hkpTwistLimitConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkRotationf &baseA, const hkRotationf &baseB, AngularLimitInfo &ali,
    hkpConstraintQueryOut *out) {

  ali.axis = baseA.getColumn(atom.m_twistAxis);
  ali.minAngle = atom.m_minAngle;
  ali.maxAngle = atom.m_maxAngle;
  float tauMax;
  hkInternalConstraintUtils_inlineCalcRelativeAngle(
      baseA.getColumn(atom.m_twistAxis), baseB.getColumn(atom.m_twistAxis),
      baseA.getColumn(atom.m_refAxis), baseB.getColumn(atom.m_refAxis),
      ali.axis, ali.angle, tauMax);
  ali.tau = in.m_tau * atom.m_angularLimitsTauFactor * tauMax * tauMax;
  return HK_SUCCESS;
}
} // namespace NpJacobianBuilder
}   // namespace f4m_1419d91f0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")

// @f4 0x1419d9530
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace f4m_1419d9530 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatOne DAT_142db9e80
#define hkSse_pi DAT_142db9e10
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_signMask DAT_142db9e00
#define g_vectorfConstants DAT_143828450
#define HK_MASKTOCMP_F DAT_142defe30

struct hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime,
      m_subStepInvDeltaTime, m_frameDeltaTime, m_frameInvDeltaTime,
      m_invNumSteps, m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd,
      m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
  int stepPadding;
};
struct hkpVelocityAccumulator;
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};

struct AngularLimitInfo {
  hkVector4f axis;
  float minAngle, maxAngle, angle, tau;
};
struct hkpConeLimitConstraintAtom {
  unsigned short m_type;
  unsigned char m_isEnabled, m_twistAxisInA, m_refAxisInB,
      m_angleMeasurementMode, m_memOffsetToAngleOffset;
  float m_minAngle, m_maxAngle, m_angularLimitsTauFactor;
};
struct hkpConstraintQueryOut;
namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419d9530
hkResult buildJacobianFromConeLimitAtom(const hkpConeLimitConstraintAtom &atom,
                                        const hkpConstraintQueryIn &in,
                                        const hkRotationf &baseA,
                                        const hkRotationf &baseB,
                                        AngularLimitInfo &ali,
                                        hkpConstraintQueryOut *out) {

  const hkVector4f &twistRef = baseA.getColumn(atom.m_twistAxisInA);
  const hkVector4f &constraintV = baseB.getColumn(atom.m_refAxisInB);
  hkVector4f axis;
  axis.setCross(twistRef, constraintV);
  const hkSimdFloat32 lenSqrd = axis.lengthSquared<3>();
  if (lenSqrd.isLess(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    return HK_FAILURE;
  hkSimdFloat32 sinAngle = lenSqrd.sqrt<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
  hkSimdFloat32 cosAngle = twistRef.dot<3>(constraintV);
  hkSimdFloat32 angle = hkVector4fUtil::atan2(sinAngle, cosAngle);
  hkVector4fComparison angleMode;
  angleMode.set(atom.m_angleMeasurementMode
                    ? hkVector4ComparisonMask::MASK_XYZW
                    : hkVector4ComparisonMask::MASK_NONE);
  angle.setSelect(angleMode,
                  hkSimdFloat32::getConstant<HK_QUADREAL_PI_HALF>() - angle,
                  angle);
  hkSimdFloat32 flipAxis;
  flipAxis.setFlipSign(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(),
                       angleMode);
  ali.tau = in.m_tau * atom.m_angularLimitsTauFactor;
  hkSimdFloat32 inv = lenSqrd.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
  hkVector4f unit;
  unit.setMul(axis, inv);
  ali.axis.setMul(unit, flipAxis);
  angle.store<1>(&ali.angle);
  ali.minAngle = atom.m_minAngle;
  ali.maxAngle = atom.m_maxAngle;
  return HK_SUCCESS;
}
} // namespace NpJacobianBuilder
}   // namespace f4m_1419d9530
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")

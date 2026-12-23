// src/f4staging/f4blk_1419d0000_8_o2_mhkdisablemathconstructors-hkmasktocmpfdat142defe30.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142defe30
#include "f4_common.h"
#include <float.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419d83b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1419d83b0 {
#define HK_MASKTOCMP_F DAT_142defe30
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
};

struct hknpVelocityAccumulator : hkpVelocityAccumulator {
  hkQuaternionf m_coreQworld;
};

struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps;
  hkPadSpu<float> m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};

struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};

class hkpJacobianSchema;
struct hkpConstraintQueryOut {
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
};

struct hkpConstraintAtom {
  hkUint16 m_type;
};

struct hkpBallSocketConstraintAtom : hkpConstraintAtom {
  hkUint8 m_solvingMethod, m_bodiesToNotify;
  hkUFloat8 m_velocityStabilizationFactor;
  hkBool m_enableLinearImpulseLimit;
  float m_breachImpulse, m_inertiaStabilizationFactor;
};

struct hkpStableBallSocketSchema {
  hkVector4f m_data0, m_armVecA, m_armVecB, m_data1;

  hkSimdFloat32 getArmLengthA() const { return m_armVecA.getComponent<3>(); }
  hkSimdFloat32 getArmLengthB() const { return m_armVecB.getComponent<3>(); }

  __forceinline void setArms(const hkVector4f &vArmA, const hkVector4f &vArmB) {
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
    const hkVector4f axis = hkVector4f::getConstant<HK_QUADREAL_1000>();
    const hkSimdFloat32 armLenA = vArmA.lengthSquared<3>();
    const hkSimdFloat32 armLenB = vArmB.lengthSquared<3>();
    const hkVector4fComparison cmpA = armLenA.greater(eps);
    const hkVector4fComparison cmpB = armLenB.greater(eps);
    const hkSimdFloat32 invArmLenA = armLenA.sqrtInverse();
    const hkSimdFloat32 invArmLenB = armLenB.sqrtInverse();

    hkVector4f dA;
    dA.setMul(vArmA, invArmLenA);
    hkVector4f dB;
    dB.setMul(vArmB, invArmLenB);
    dA.setSelect(cmpA, dA, axis);
    dB.setSelect(cmpB, dB, axis);
    m_armVecA.setXYZ_W(dA, armLenA * invArmLenA);
    m_armVecB.setXYZ_W(dB, armLenB * invArmLenB);
  }
};

class hknpStableBallSocketSchema : public hkpStableBallSocketSchema {
public:
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};

static __forceinline void hkInternalConstraintUtils_computeInertiaScaleFactors(
    const hkVector4f &invInertiaA, const hkVector4f &invInertiaB,
    const hkSimdFloat32 &armLenA, const hkSimdFloat32 &armLenB,
    const hkSimdFloat32 &scaleFactor, hkSimdFloat32 &fOutA, hkSimdFloat32 &fOutB) {
  const hkSimdFloat32 maxInvInertiaA = invInertiaA.horizontalMax<3>();
  const hkSimdFloat32 maxInvInertiaB = invInertiaB.horizontalMax<3>();
  hkSimdFloat32 fA = maxInvInertiaA * armLenA * scaleFactor;
  hkSimdFloat32 fB = maxInvInertiaB * armLenB * scaleFactor;

  const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  hkVector4fComparison cmpA = fA.greater(eps);
  hkVector4fComparison cmpB = fB.greater(eps);
  fA.setDiv(invInertiaA.getComponent<3>(), fA);
  fB.setDiv(invInertiaB.getComponent<3>(), fB);

  const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  fA.setSelect(cmpA, fA, one);
  fB.setSelect(cmpB, fB, one);
  fA.setMin(fA, one);
  fB.setMin(fB, one);
  fOutA = armLenA * fA;
  fOutB = armLenB * fB;
}

namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419d83b0
void buildSchemaFromBallSocketAtomNewPhysics(
    const hkpBallSocketConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkTransformf &baseA, const hkTransformf &baseB,
    const hkVector4f &vLocalArmA, const hkVector4f &vLocalArmB,
    const hkSimdFloat32 &maxAngularImpulse,
    const hkSimdFloat32 &maxLinearImpulse, hkpConstraintQueryOut &out) {
  // The new schema occupies its own slot in the output stream.
  hknpStableBallSocketSchema *__restrict schema =
      reinterpret_cast<hknpStableBallSocketSchema *>(out.m_jacobianSchemas.val());
  schema->setArms(vLocalArmA, vLocalArmB);

  const hknpVelocityAccumulator *velA =
      static_cast<const hknpVelocityAccumulator *>(in.m_bodyA.val());
  const hknpVelocityAccumulator *velB =
      static_cast<const hknpVelocityAccumulator *>(in.m_bodyB.val());
  schema->m_comAinWorld = velA->m_scratch3;
  schema->m_comAinWorld(3) = in.m_virtMassFactor;
  schema->m_comBinWorld = velB->m_scratch3;
  schema->m_coreQworldA = velA->m_coreQworld;
  schema->m_coreQworldB = velB->m_coreQworld;

  const hkSimdFloat32 armLenB = schema->getArmLengthB();
  const float stabilization = atom.m_inertiaStabilizationFactor;
  hkSimdFloat32 armA, armB;
  hkInternalConstraintUtils_computeInertiaScaleFactors(
      velA->m_invMasses, velB->m_invMasses, schema->getArmLengthA(), armLenB,
      hkSimdFloat32::fromFloat(stabilization), armA, armB);

  hkSimdFloat32 erp =
      hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime.val()) *
      hkSimdFloat32::fromFloat(in.m_tau.val());
  hkSimdFloat32 breachImpulse = hkSimdFloat32::fromFloat(atom.m_breachImpulse);
  // Preserve the unlimited impulse sentinel when squaring would overflow.
  hkSimdFloat32 squared;
  const hkVector4fComparison large = breachImpulse.greaterEqual(
      hkSimdFloat32::fromFloat(1.8446726e19f));
  squared.setSelect(large, breachImpulse, breachImpulse * breachImpulse);

  hkVector4fComparison cmpmi;
  cmpmi.set(static_cast<hkVector4ComparisonMask::Mask>(
      hkVector4ComparisonMask::MASK_XYZW *
      static_cast<int>(bool(atom.m_enableLinearImpulseLimit))));
  hkSimdFloat32 maxLinImpulse;
  maxLinImpulse.setSelect(cmpmi, maxLinearImpulse,
                          hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

  schema->m_data0.setAll(squared);
  schema->m_data0.setComponent<2>(maxLinImpulse);
  schema->m_data1.set(erp, maxLinearImpulse, armA, armB);

  // Bias the header before packing the ball-and-socket type into its low byte.
  schema->m_data0(0) += FLT_EPSILON;
  *reinterpret_cast<hkUint8 *>(schema) = 0x11;
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
}
} // namespace NpJacobianBuilder
}   // namespace f4m_1419d83b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")

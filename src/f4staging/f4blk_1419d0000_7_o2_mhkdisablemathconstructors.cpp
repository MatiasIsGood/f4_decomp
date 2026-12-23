// src/f4staging/f4blk_1419d0000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <float.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419d7ba0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419d7ba0 {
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

struct hkpStiffSpringConstraintAtom : hkpConstraintAtom {
  float m_length, m_maxLength;
};

struct hkpStableStiffSpringSchema {
  hkVector4f m_data0, m_armVecA, m_armVecB;

  __forceinline void setArms(const hkVector4f &vArmA, const hkVector4f &vArmB) {
    const hkVector4f axis = hkVector4f::getConstant<HK_QUADREAL_1000>();
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    const hkSimdFloat32 armLenA = vArmA.length<3>();
    const hkSimdFloat32 armLenB = vArmB.length<3>();
    const hkVector4fComparison cmpA = armLenA.greater(eps);
    const hkVector4fComparison cmpB = armLenB.greater(eps);
    hkSimdFloat32 invArmLenA;
    invArmLenA.setReciprocal(armLenA);
    hkSimdFloat32 invArmLenB;
    invArmLenB.setReciprocal(armLenB);
    hkVector4f dA;
    dA.setMul(vArmA, invArmLenA);
    hkVector4f dB;
    dB.setMul(vArmB, invArmLenB);
    dA.setSelect(cmpA, dA, axis);
    dB.setSelect(cmpB, dB, axis);
    m_armVecA.setXYZ_W(dA, armLenA);
    m_armVecB.setXYZ_W(dB, armLenB);
  }
};

class hknpStableStiffSpringSchema : public hkpStableStiffSpringSchema {
public:
  hkVector4f m_comAinWorld;
  hkQuaternionf m_coreQworldA;
  hkVector4f m_comBinWorld;
  hkQuaternionf m_coreQworldB;
};

namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419d7ba0
void buildJacobianFromStiffSpringAtom(
    const hkpStiffSpringConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkTransformf &baseA, const hkTransformf &baseB,
    const hkVector4f &vLocalArmA, const hkVector4f &vLocalArmB,
    float maxAngularImpulse, float maxLinearImpulse,
    hkpConstraintQueryOut &out) {
  // The new schema occupies its own slot in the output stream.
  hknpStableStiffSpringSchema *__restrict schema =
      reinterpret_cast<hknpStableStiffSpringSchema *>(out.m_jacobianSchemas.val());
  schema->setArms(vLocalArmA, vLocalArmB);

  const hknpVelocityAccumulator *velA = static_cast<const hknpVelocityAccumulator *>(in.m_bodyA.val());
  const hknpVelocityAccumulator *velB = static_cast<const hknpVelocityAccumulator *>(in.m_bodyB.val());
  schema->m_comAinWorld = velA->m_scratch3;
  schema->m_comBinWorld = velB->m_scratch3;
  schema->m_coreQworldA = velA->m_coreQworld;
  schema->m_coreQworldB = velB->m_coreQworld;
  schema->m_comAinWorld(3) = in.m_virtMassFactor;

  hkSimdFloat32 erp = hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime.val()) *
                      hkSimdFloat32::fromFloat(in.m_tau.val());
  schema->m_data0.setW(erp);
  const hkSimdFloat32 maxLength = hkSimdFloat32::fromFloat(atom.m_maxLength);
  schema->m_data0.setComponent<1>(hkSimdFloat32::fromFloat(atom.m_length));
  schema->m_data0.setComponent<2>(maxLength);

  // Bias the header before packing the stiff spring type into its low byte.
  schema->m_data0(0) += FLT_EPSILON;
  *reinterpret_cast<unsigned char *>(&schema->m_data0) = 0x13;
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
}
} // namespace NpJacobianBuilder
}   // namespace f4m_1419d7ba0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

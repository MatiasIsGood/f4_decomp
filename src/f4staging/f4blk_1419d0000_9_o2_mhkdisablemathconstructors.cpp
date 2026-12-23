// src/f4staging/f4blk_1419d0000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x1419d9c80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419d9c80 {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
  __forceinline const hkRotationf &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkRotationf *>(&m_scratch0);
  }
};
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps,
      m_invNumStepsTimesMicroSteps;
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
class hkp2Lin2AngJacobian {
public:
  hkVector4f m_linear[2], m_angular[2];
};
struct hkpPulleyConstraintInfo {
  hkVector4f m_positionA, m_positionB, m_pulleyPivotA, m_pulleyPivotB;
  hkPadSpu<float> m_ropeLength, m_leverageOnBodyB;
};

namespace hkJacobianBuilder {
struct build2LinearAndRhsInfo {
  const hkpVelocityAccumulator *m_opaA, *m_opaB;
  hkVector4f m_positionA, m_positionB, m_direction0, m_direction1, m_pulleyPivotA, m_pulleyPivotB;
  hkReal m_ropeLength, m_leverageRatio, m_rhsFactor, m_virtMassFactor;
};

// Both axes stay in registers. Return the first row so the caller can read
// the existing header before storing all four components.
static __forceinline hkVector4f build2LinearAndRhs(const build2LinearAndRhsInfo &info,
                                                   const hkVector4f &axisA, const hkVector4f &axisB,
                                                   hkp2Lin2AngJacobian *jac) {
  hkSimdFloat32 leverageRatio = hkSimdFloat32::fromFloat(info.m_leverageRatio);
  hkVector4f direction1;
  direction1.setMul(leverageRatio, axisB);
  jac->m_linear[1] = direction1;

  hkVector4f massCenterRelative0, massCenterRelative1, cross0, cross1;
  hkVector4f angularA;
  hkVector4f angularB;
  massCenterRelative0.setSub(info.m_positionA, info.m_opaA->m_scratch3);
  massCenterRelative1.setSub(info.m_positionB, info.m_opaB->m_scratch3);
  cross0.setCross(massCenterRelative0, axisA);
  cross1.setCross(direction1, massCenterRelative1);

  hkVector4f inertiaA, inertiaB;
  angularA._setRotatedDir(info.m_opaA->getCoreFromWorldMatrix(), cross0);
  angularB._setRotatedDir(info.m_opaB->getCoreFromWorldMatrix(), cross1);
  const hkVector4f invMassesA = info.m_opaA->m_invMasses;
  const hkVector4f invMassesB = info.m_opaB->m_invMasses;
  jac->m_angular[1] = angularB;

  inertiaA.setMul(angularA, angularA);
  inertiaA.mul(invMassesA);
  inertiaB.setMul(angularB, angularB);
  inertiaB.mul(invMassesB);
  hkSimdFloat32 invMass =
      invMassesA.getComponent<3>() + invMassesB.getComponent<3>() * (leverageRatio * leverageRatio);
  inertiaB.add(inertiaA);
  invMass.add(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
  invMass.add(inertiaB.horizontalAdd<3>());
  hkSimdFloat32 mass = hkSimdFloat32::fromFloat(info.m_virtMassFactor) / invMass;
  jac->m_angular[0].setXYZ_W(angularA, mass);

  hkVector4f diff, diff2;
  diff.setSub(info.m_pulleyPivotA, info.m_positionA);
  diff2.setSub(info.m_positionB, info.m_pulleyPivotB);
  hkSimdFloat32 rhs;
  rhs.setAddMul(diff.length<3>(), leverageRatio, diff2.length<3>());
  rhs.sub(hkSimdFloat32::fromFloat(info.m_ropeLength));
  rhs.mul(hkSimdFloat32::fromFloat(info.m_rhsFactor));
  hkVector4f linear;
  linear.setXYZ_W(axisA, rhs);
  return linear;
}
} // namespace hkJacobianBuilder

namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419d9c80
void hkPulleyConstraintBuildJacobian(const hkpPulleyConstraintInfo &pulleyInput,
                                     const hkpConstraintQueryIn &in, hkpConstraintQueryOut &out) {
  hkJacobianBuilder::build2LinearAndRhsInfo info;
  const hkpVelocityAccumulator *accuA = in.m_bodyA;
  const hkpVelocityAccumulator *accuB = in.m_bodyB;
  // The output stream owns this slot independently of the two bodies.
  hkp2Lin2AngJacobian *__restrict psc =
      reinterpret_cast<hkp2Lin2AngJacobian *>(out.m_jacobianSchemas.val());

  hkVector4f axisA;
  hkVector4f axisB;
  axisA.setSub(pulleyInput.m_pulleyPivotA, pulleyInput.m_positionA);
  axisB.setSub(pulleyInput.m_positionB, pulleyInput.m_pulleyPivotB);
  if (axisA.lengthSquared<3>() > hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
    axisA.normalize<3>();
  else
    axisA = hkVector4f::getConstant<HK_QUADREAL_1000>();
  if (axisB.lengthSquared<3>() > hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
    axisB.normalize<3>();
  else
    axisB.setNeg<1>(hkVector4f::getConstant<HK_QUADREAL_1000>());

  info.m_opaA = accuA;
  info.m_opaB = accuB;
  info.m_positionA = pulleyInput.m_positionA;
  info.m_positionB = pulleyInput.m_positionB;
  info.m_pulleyPivotA = pulleyInput.m_pulleyPivotA;
  info.m_pulleyPivotB = pulleyInput.m_pulleyPivotB;
  info.m_ropeLength = pulleyInput.m_ropeLength;
  info.m_leverageRatio = pulleyInput.m_leverageOnBodyB;
  info.m_rhsFactor = in.m_subStepInvDeltaTime;
  info.m_virtMassFactor = in.m_virtMassFactor;

  hkVector4f linear = hkJacobianBuilder::build2LinearAndRhs(info, axisA, axisB, psc);
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(psc + 1);

  // The schema type occupies the low byte of the biased header.
  const float header = psc->m_linear[0](0);
  linear.store<4>(&psc->m_linear[0](0));
  psc->m_linear[0](0) = header + FLT_EPSILON;
  *reinterpret_cast<hkUint8 *>(psc) = 0x0b;
}
} // namespace NpJacobianBuilder
}   // namespace f4m_1419d9c80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

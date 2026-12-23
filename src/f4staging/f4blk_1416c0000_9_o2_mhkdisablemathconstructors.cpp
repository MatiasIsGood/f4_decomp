// src/f4staging/f4blk_1416c0000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416c9ab0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416c9ab0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450
struct hknpManifoldCollisionCache;

struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType, m_clipImpulseFraction,
      m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkPackedUnitVector<3> m_contactPlaneNormal;
  hkUint16 m_padding2;
  hknpManifoldCollisionCache *m_manifoldCache;
};
struct hknpSolverStep {
  hkPadSpu<int> m_currentStep;
  hkSimdFloat32 m_intregratePositionFactor;
  hkPadSpu<int> m_flags;
};
class hkp1Lin2AngJacobian {
public:
  hkVector4f m_linear0, m_angular[2];
};
class hkp2AngJacobian {
public:
  hkVector4f m_angular[2];
};
extern const int DAT_142dc0c58[];
struct hknpSolverVelocity;
namespace StreamContactSolver {
struct Jac3dFriction {
  hkp1Lin2AngJacobian m_jacDir0, m_jacDir1;
  hkp2AngJacobian m_jacAng;
  float m_invJac01, m_maxImpulse, m_contactRadius, m_iterativeFriction;
};
struct ModifierHeader {
  unsigned m_enabledModifiers;
  unsigned char m_hasExtraHeader;
  unsigned char m_reserved[11];
};
struct SolveStateHdr {
  float frictionFraction, firstNormalImpulse;
};
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA, *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
static __forceinline void linearVelocity(hkSimdFloat32 &out, hkVector4fParameter linear,
                                         hkVector4fParameter angular, hkVector4fParameter linearA,
                                         hkVector4fParameter angularA) {
  hkVector4f velocity;
  velocity.setMul(angular, angularA);
  velocity.addMul(linear, linearA);
  out = velocity.horizontalAdd<3>();
}
static __forceinline void spinVelocity(hkSimdFloat32 &out, hkVector4fParameter angular,
                                       hkVector4fParameter angularA) {
  hkVector4f velocity;
  velocity.setMul(angular, angularA);
  out = velocity.horizontalAdd<3>();
}
static __forceinline void calc3dFrictionVelDiffs(const hknpSolverStep &step,
                                                 const hknpStreamContactJacobian *jh, const Jac3dFriction *jf,
                                                 const VelocityAccumulator &accum, hkSimdFloat32 &dv0,
                                                 hkSimdFloat32 &dv1, hkSimdFloat32 &dva) {
  const hkVector4f linearA(accum.m_linVelA.m_quad);
  const bool hasSurface = (jh->m_modTypes & 2) != 0;
  if (hasSurface) {
    const int offset = (jh->m_numPoints + 2) * 32 + DAT_142dc0c58[jh->m_frictionType];
    const ModifierHeader *header =
        reinterpret_cast<const ModifierHeader *>(reinterpret_cast<const char *>(jh) + offset);
    const hkVector4f &surface = *reinterpret_cast<const hkVector4f *>(reinterpret_cast<const char *>(header) +
                                                                      (header->m_hasExtraHeader ? 16 : 0));
    const hkVector4f &angularA = accum.m_angVelA;
    dv0 = jf->m_jacDir0.m_linear0.getComponent<3>();
    dv1 = jf->m_jacDir1.m_linear0.getComponent<3>();
    dva = jf->m_jacAng.m_angular[1].getComponent<3>();
    dv0.addMul(surface.getComponent<0>(), step.m_intregratePositionFactor);
    dv1.addMul(surface.getComponent<1>(), step.m_intregratePositionFactor);
    dva.addMul(surface.getComponent<2>(), step.m_intregratePositionFactor);
    hkSimdFloat32 velocity0;
    linearVelocity(velocity0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular[0], linearA, angularA);
    dv0.sub(velocity0);
    hkSimdFloat32 velocity1;
    linearVelocity(velocity1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular[0], linearA, angularA);
    dv1.sub(velocity1);
    hkSimdFloat32 velocity2;
    spinVelocity(velocity2, jf->m_jacAng.m_angular[0], angularA);
    dva.sub(velocity2);
  } else {
    const hkVector4f &angularA = accum.m_angVelA;
    dv0 = jf->m_jacDir0.m_linear0.getComponent<3>();
    dv1 = jf->m_jacDir1.m_linear0.getComponent<3>();
    dva = jf->m_jacAng.m_angular[1].getComponent<3>();
    hkSimdFloat32 velocity0;
    linearVelocity(velocity0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular[0], linearA, angularA);
    dv0.sub(velocity0);
    hkSimdFloat32 velocity1;
    linearVelocity(velocity1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular[0], linearA, angularA);
    dv1.sub(velocity1);
    hkSimdFloat32 velocity2;
    spinVelocity(velocity2, jf->m_jacAng.m_angular[0], angularA);
    dva.sub(velocity2);
  }
}
template <int STATIC_B>
void solve3dFrictionOrig(const hknpSolverStep &, const hknpStreamContactJacobian *, const Jac3dFriction *,
                         const hkSimdFloat32 &, VelocityAccumulator &, SolveStateHdr *);
// src: PC_PDB_2019 0x1416c9ab0
template <>
void solve3dFrictionOrig<1>(const hknpSolverStep &step, const hknpStreamContactJacobian *jh,
                            const Jac3dFriction *jf, const hkSimdFloat32 &maxImpulse,
                            VelocityAccumulator &accum, SolveStateHdr *state) {
  hkSimdFloat32 dv0, dv1, dva;
  calc3dFrictionVelDiffs(step, jh, jf, accum, dv0, dv1, dva);
  const hkSimdFloat32 invJac01 = hkSimdFloat32::fromFloat(jf->m_invJac01);
  hkSimdFloat32 imp1 = jf->m_jacDir1.m_angular[1].getComponent<3>() * dv1;
  hkSimdFloat32 imp0 = jf->m_jacDir0.m_angular[1].getComponent<3>() * dv0;
  imp0.add(invJac01 * dv1);
  imp1.add(invJac01 * dv0);
  hkSimdFloat32 angularImp = jf->m_jacAng.m_angular[0].getComponent<3>() * dva;
  const hkSimdFloat32 impSquared = imp0 * imp0 + imp1 * imp1 + angularImp * angularImp;
  const hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
  if (impSquared.isGreater(maxSquared)) {
    if (maxSquared.isEqualZero()) {
      state->frictionFraction = 0;
      return;
    }

    hkSimdFloat32 frictionRadius;
    frictionRadius.load<1>(&jf->m_contactRadius);
    hkSimdFloat32 angVel = frictionRadius * dva;
    hkSimdFloat32 linVelSqr = (dv1 * dv1 + dv0 * dv0) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkSimdFloat32 relLinFrictionImportance;
    relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVel * angVel);
    relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    relLinFrictionImportance.setMax(relLinFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
    const hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
    hkSimdFloat32 linFrictionMultiplier =
        sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
    hkSimdFloat32 relAngFrictionImportance;
    relAngFrictionImportance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance,
                                    hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
    const hkSimdFloat32 maxAngFriction = relAngFrictionImportance * maxImpulse;
    linFrictionMultiplier.mul(maxImpulse * relLinFrictionImportance);
    hkSimdFloat32 angFrictionImpulse;
    angFrictionImpulse.setAbs(angularImp);
    hkSimdFloat32 angFrictionMultiplier;
    angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
    linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);
    angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);
    imp0.mul(linFrictionMultiplier);
    imp1.mul(linFrictionMultiplier);
    angularImp.mul(angFrictionMultiplier);
    if (step.m_flags.val() & 2) {
      hkSimdFloat32 minMultiplier, maxMultiplier, multiplier;
      minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
      maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
      multiplier.setMin(minMultiplier * hkSimdFloat32::getConstant<HK_QUADREAL_15>(), maxMultiplier);
      multiplier.store<1>(&state->frictionFraction);
    }
  } else {
    state->frictionFraction = 1;
  }

  hkSimdFloat32 contactRadius;
  contactRadius.load<1>(&jf->m_contactRadius);
  angularImp.m_real = _mm_mul_ps(angularImp.m_real, contactRadius.m_real);

  {
    const hkVector4f mass(_mm_load_ps(accum.m_invMassA.m_quad.m128_f32));
    hkVector4f spin;
    spin.setMul(mass, jf->m_jacDir0.m_angular[0]);
    hkVector4f linear;
    linear.setMul(jf->m_jacDir0.m_linear0, mass.getComponent<3>());
    accum.m_linVelA.addMul(linear, imp0);
    accum.m_angVelA.m_quad = _mm_add_ps(accum.m_angVelA.m_quad, _mm_mul_ps(imp0.m_real, spin.m_quad));
  }

  {
    const hkVector4f &mass = accum.m_invMassA;
    hkVector4f spin;
    spin.setMul(mass, jf->m_jacDir1.m_angular[0]);
    hkVector4f linear;
    linear.setMul(jf->m_jacDir1.m_linear0, mass.getComponent<3>());
    accum.m_linVelA.addMul(linear, imp1);
    accum.m_angVelA.m_quad = _mm_add_ps(accum.m_angVelA.m_quad, _mm_mul_ps(imp1.m_real, spin.m_quad));
  }

  const __m128 angular = _mm_mul_ps(jf->m_jacAng.m_angular[0].m_quad, accum.m_invMassA.m_quad);
  accum.m_angVelA.m_quad = _mm_add_ps(accum.m_angVelA.m_quad, _mm_mul_ps(angularImp.m_real, angular));
}
} // namespace StreamContactSolver
}   // namespace f4m_1416c9ab0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// src/f4staging/f4blk_1416c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416cf310
namespace f4m_1416cf310 {
struct hknpSolverVelocity;
struct hknpStreamContactJacobian {
  hkUint8 m_type, m_flags, m_numPoints, m_frictionType, m_modTypes, m_manifoldType,
      m_clipImpulseFraction, m_padding0;
  hkUint32 m_bodyA, m_bodyB, m_solverVelIdA, m_solverVelIdB;
  float m_clipMaxImpulse;
  hkUint32 m_padding1;
  hkVector4f m_normal;
  hkUint16 m_contactPlaneNormal[3], m_padding2;
  void *m_manifoldCache;
};
namespace StreamContactSolver {
struct PairVelocities {
  hkVector4f m_angVelA, m_angVelB, m_linVelA, m_linVelB;
};
struct VelocityAccumulator : PairVelocities {
  hkVector4f m_invMassA, m_invMassB;
  hknpSolverVelocity *m_velA;
  hknpSolverVelocity *m_velB;
  hkSimdFloat32 m_iterSumImpulses;
};
struct ImpulseClipper {
  hkSimdFloat32 maxImpulseThreshold, maxImpulseToApply;
  float sumUnclipped, sumClipped;
  unsigned wasClipped;
  bool hasModifier, enableSticky;
  hkSimdFloat32 clipImpulse(hkSimdFloat32 unclipped) {
    hkSimdFloat32 impulse;
    const hkSimdFloat32 threshold = maxImpulseThreshold;
    wasClipped |= unclipped.isGreater(threshold);
    hkVector4fComparison exceeds = unclipped.greater(threshold);
    impulse.m_real = _mm_or_ps(_mm_and_ps(exceeds.m_mask, maxImpulseToApply.m_real),
                               _mm_andnot_ps(exceeds.m_mask, unclipped.m_real));
    hkSimdFloat32 clippedSum, unclippedSum;
    unclippedSum = hkSimdFloat32::fromFloat(sumUnclipped);
    unclippedSum.add(unclipped);
    float &limitedTotal = sumClipped;
    clippedSum.load<1>(&limitedTotal);
    clippedSum.add(impulse);
    unclippedSum.store<1>(&sumUnclipped);
    clippedSum.store<1>(&limitedTotal);
    return impulse;
  }
};
struct SolveStateHdr {
  float frictionFraction;
  float normalImpulses[1];
  float *normalImpulse(int i) { return normalImpulses + i; }
};
struct ConvergeState {
  hkSimdFloat32 maxDv;
};
struct Stats;
struct JacAngular {
  hkVector4f m_angular[2];
  hkSimdFloat32 getEffMass() const { return m_angular[0].getComponent<3>(); }
};
static __forceinline hkSimdFloat32 calcNormalVelDiff(const hknpStreamContactJacobian *header,
                                                     const JacAngular &aj,
                                                     const VelocityAccumulator &accum) {
  hkVector4f linear;
  linear.setSub(accum.m_linVelA, accum.m_linVelB);
  linear.mul(header->m_normal);
  hkVector4f angular;
  angular.setMul(accum.m_angVelA, aj.m_angular[0]);
  angular.addMul(accum.m_angVelB, aj.m_angular[1]);
  angular.add(linear);
  return aj.m_angular[1].getComponent<3>() - angular.horizontalAdd<3>();
}

static __forceinline void clipAndStoreImpulse(ImpulseClipper &clipper, hkSimdFloat32 &impulse,
                                                       const hkSimdFloat32 &old, float *stored) {
  hkSimdFloat32 lower;
  lower.setZero();
  if (clipper.enableSticky)
    lower = -old;
  impulse.setMax(lower, impulse);
  impulse = clipper.clipImpulse(impulse);
  (old + impulse).store<1>(stored);
}

static __forceinline void applyImpulseBroadcast(const hkVector4f &normal, const JacAngular &aj,
                                                 const hkSimdFloat32 &impulse, VelocityAccumulator &accum) {
  PairVelocities &velocity = accum;
  hkVector4f &angularB = accum.m_angVelB;
  hkVector4f scale[2];
  scale[0].setMul(impulse, accum.m_invMassA);
  scale[1].setMul(impulse, accum.m_invMassB);
  velocity.m_linVelA.addMul(scale[0].getComponent<3>(), normal);
  velocity.m_linVelB.subMul(scale[1].getComponent<3>(), normal);
  velocity.m_angVelA.addMul(scale[0], aj.m_angular[0]);
  angularB.addMul(scale[1], aj.m_angular[1]);
  accum.m_iterSumImpulses.setAdd(impulse, accum.m_iterSumImpulses);
}

static __forceinline hkSimdFloat32 calcPairDependency(const JacAngular &aj0, const JacAngular &aj1,
                                                      const VelocityAccumulator &accum) {
  hkVector4f crossMass;
  crossMass.setMul(aj0.m_angular[0], aj1.m_angular[0]);
  // Both dot products use body A. The linear weight is set twice.
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  crossMass.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  hkSimdFloat32 coupling = crossMass.dot<4>(accum.m_invMassA);
  coupling.add(crossMass.dot<4>(accum.m_invMassA));
  return coupling;
}
template <int, int, int, int>
void solvePairNormal(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                     VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                     ConvergeState &converge, Stats &stats);

// src: PC_PDB_2019 0x1416cf310
template <>
void solvePairNormal<0, 1, 1, 1>(const hknpStreamContactJacobian *header, const JacAngular *aj0, int pi,
                                VelocityAccumulator &accum, ImpulseClipper &clipper, SolveStateHdr *state,
                                ConvergeState &converge, Stats &stats) {
  hkSimdFloat32 dv0 = calcNormalVelDiff(header, aj0[0], accum);
  converge.maxDv.setMax(converge.maxDv, dv0);
  hkSimdFloat32 dv1 = calcNormalVelDiff(header, aj0[1], accum);
  converge.maxDv.setMax(converge.maxDv, dv1);
  hkSimdFloat32 old0 = hkSimdFloat32::fromFloat(*state->normalImpulse(pi));
  hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
  clipAndStoreImpulse(clipper, impulse0, old0, state->normalImpulse(pi));
  applyImpulseBroadcast(header->m_normal, aj0[0], impulse0, accum);
  dv1.subMul(impulse0, calcPairDependency(aj0[0], aj0[1], accum));
  hkSimdFloat32 old1, checkdv1;
  old1.setFromFloat(*state->normalImpulse(pi + 1));
  checkdv1.setMax(old1, dv1);
  if (!checkdv1.isGreaterZero())
    return;
  hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
  const JacAngular &second = aj0[1];
  clipAndStoreImpulse(clipper, impulse1, old1, state->normalImpulse(pi + 1));
  applyImpulseBroadcast(header->m_normal, second, impulse1, accum);
}
} // namespace StreamContactSolver
}   // namespace f4m_1416cf310

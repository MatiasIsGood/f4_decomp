// src/f4staging/f4blk_141a80000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a8c9d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a8c9d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkSimplexSolverInput {
  hkVector4f m_position, m_velocity, m_maxSurfaceVelocity, m_upVector;
};
struct hkSimplexSolverInfo {
  char m_supportPlanes[96];
  int m_numSupportPlanes;
  hkSimdFloat32 m_currentTime;
  const hkSimplexSolverInput *m_input;
};
struct hkSurfaceConstraintInfo {
  hkVector4f m_plane, m_velocity;
  float m_staticFriction, m_extraUpStaticFriction, m_extraDownStaticFriction,
      m_dynamicFriction;
  int m_priority;
};

// src: PC_PDB_2019 0x141a8c9d0
void hkSimplexSolverSolve1d(const hkSimplexSolverInfo &info,
                            const hkSurfaceConstraintInfo &sci,
                            const hkVector4f &velocityIn,
                            hkVector4f &velocityOut) {
  const hkSimdFloat32 dynamic = hkSimdFloat32::fromFloat(sci.m_dynamicFriction);
  hkSimdFloat32 friction;
  friction.load<1>(&sci.m_staticFriction);
  hkVector4f relative;
  relative.setSub(velocityIn, sci.m_velocity);
  hkSimdFloat32 normal = relative.dot<3>(sci.m_plane);
  hkSimdFloat32 speedSq = relative.lengthSquared<3>();
  relative.subMul(normal, sci.m_plane);
  const hkSimdFloat32 normalSq = normal * normal;

  hkSimdFloat32 extra = hkSimdFloat32::fromFloat(
      info.m_input->m_upVector.dot<3>(relative).isGreaterZero()
          ? sci.m_extraUpStaticFriction
          : sci.m_extraDownStaticFriction);
  if (extra.isGreaterZero()) {
    hkVector4f side;
    side.setCross(info.m_input->m_upVector, sci.m_plane);
    hkSimdFloat32 sideSq = side.lengthSquared<3>();
    hkSimdFloat32 slide;
    slide.setZero();
    if (sideSq > hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) {
      side.mul(sideSq.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());
      slide = side.dot<3>(relative);
      if (friction * friction * normalSq >= slide * slide) {
        relative.subMul(side, slide);
        slide.setZero();
      }
    }
    const hkSimdFloat32 total = friction + extra;
    if (total * total * normalSq >= (speedSq - slide * slide) - normalSq) {
      if (slide.isEqualZero()) {
        velocityOut = sci.m_velocity;
        return;
      }
      relative.setMul(side, slide);
    }
  } else if ((hkSimdFloat32::getConstant<HK_QUADREAL_1>() + friction * friction) *
             normalSq >= speedSq) {
    velocityOut = sci.m_velocity;
    return;
  }
  if (dynamic < hkSimdFloat32::getConstant<HK_QUADREAL_1>()) {
    hkSimdFloat32 projectedSq = relative.lengthSquared<3>();
    if (projectedSq >= hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() &&
        projectedSq > hkSimdFloat32::fromFloat(0.001f) * speedSq) {
      hkSimdFloat32 ratio;
      ratio.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(speedSq, projectedSq);
      relative.mul(dynamic + (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - dynamic) * ratio.sqrt());
      relative.subMul(sci.m_plane, relative.dot<3>(sci.m_plane));
    }
  }
  velocityOut.setAdd(relative, sci.m_velocity);
}
}   // namespace f4m_141a8c9d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

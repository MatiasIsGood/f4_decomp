// src/f4staging/f4blk_1419d0000_c_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x1419dc290
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419dc290 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const __m128 DAT_143828680;

class hkpVelocityAccumulator {
public:
  unsigned char m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;

  __forceinline const hkMatrix3f &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkMatrix3f *>(&m_scratch0);
  }
};

class hkpConstraintQueryStepInfo {
public:
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps;
  hkPadSpu<float> m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd;
  hkPadSpu<float> m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
};

struct hkpAngFrictionConstraintAtom {
  hkUint16 m_type;
  hkUint8 m_isEnabled, m_firstFrictionAxis, m_numFrictionAxes;
  float m_maxFrictionTorque;
  hkUint8 m_padding[4];
  __forceinline int numSolverResults() const { return 2 * m_numFrictionAxes; }
};

class hkpSolverResults {
public:
  float m_impulseApplied, m_internalSolverData;
};

union SchemaHeader {
  float value;
  hkUint8 type;
  __forceinline void setType(hkUint8 tag) {
    value += FLT_EPSILON;
    type = tag;
  }
};
struct AngularFrictionSchema {
  hkVector4f angularA;
  hkVector4f angularB;
  float maxImpulse;
  int axisIndex;
};

class hkpJacobianSchema;
class hkpConstraintRuntime;
class hkpConstraintQueryOut {
public:
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
  hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;
  hkPadSpu<void *> m_constraintRuntimeInMainMemory;
};

struct SkipSchema {
  SchemaHeader header;
  unsigned char m_resultCount;
  unsigned char m_reserved[11];
};

static __forceinline void _1dAngularFrictionBuildJacobian(const hkpAngFrictionConstraintAtom &afi,
                                                          const hkVector4f *axis,
                                                          const hkpConstraintQueryIn &in,
                                                          hkpConstraintQueryOut &out) {
  const hkUint8 count = afi.m_numFrictionAxes;
  const float torque = afi.m_maxFrictionTorque;
  const hkpSolverResults *result =
      reinterpret_cast<const hkpSolverResults *>(out.m_constraintRuntime.val());
  AngularFrictionSchema *sc =
      reinterpret_cast<AngularFrictionSchema *>(out.m_jacobianSchemas.val());

  hkLong cursor = 0;
  for (int i = 0; i < count; ++i, ++sc, ++cursor) {
    const float virtualMassFactor = 1.0f;
    const hkVector4f &direction = axis[cursor];
    hkVector4f negAxis;
    negAxis.setNeg<4>(direction);
    hkSimdFloat32 effectiveMass = hkSimdFloat32::fromFloat(virtualMassFactor);
    const hkpVelocityAccumulator &a = *in.m_bodyA, &b = *in.m_bodyB;
    sc->angularA._setRotatedDir(a.getCoreFromWorldMatrix(), direction);
    sc->angularB._setRotatedDir(b.getCoreFromWorldMatrix(), negAxis);
    hkVector4f inertiaA, inertiaB;
    inertiaA.setMul(sc->angularA, sc->angularA);
    inertiaB.setMul(sc->angularB, sc->angularB);
    inertiaA.mul(a.m_invMasses);
    inertiaB.mul(b.m_invMasses);
    inertiaA.add(inertiaB);
    hkSimdFloat32 sum = inertiaA.horizontalAdd<3>() + hkSimdFloat32::convert(DAT_143828680);
    effectiveMass.div(sum);
    sc->angularA.setW(effectiveMass);
    const hkSimdFloat32 target = hkSimdFloat32::fromFloat(result[2 * cursor].m_internalSolverData);
    sc->angularB.setW(hkSimdFloat32::fromFloat(in.m_rhsFactor) * target);
    sc->maxImpulse = torque * in.m_microStepDeltaTime;
    sc->axisIndex = i;
    reinterpret_cast<SchemaHeader *>(sc)->setType(14);
  }
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(sc);
}

static __forceinline void hkSkipSolverResults(int numResults, hkpConstraintQueryOut &out) {
  SkipSchema *skip = reinterpret_cast<SkipSchema *>(out.m_jacobianSchemas.val());
  const float header = skip->header.value + FLT_EPSILON;
  skip->header.value = header;
  skip->header.type = 3;
  skip->m_resultCount = static_cast<hkUint8>(numResults);
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(skip + 1);
}

namespace NpJacobianBuilder {
template <class Query>
void buildJacobianFromAngFrictionAtom(const hkpAngFrictionConstraintAtom &, const Query &,
                                      const hkRotationf &, const hkRotationf &, hkpConstraintQueryOut *);

template <>
// src: PC_PDB_2019 0x1419dc290
void buildJacobianFromAngFrictionAtom<hkpConstraintQueryIn>(
    const hkpAngFrictionConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkRotationf &baseA, const hkRotationf &baseB, hkpConstraintQueryOut *out) {
  if (atom.m_isEnabled && atom.m_maxFrictionTorque != 0.0f) {
    _1dAngularFrictionBuildJacobian(atom, &baseA.getColumn(atom.m_firstFrictionAxis), in, *out);
  } else {
    hkSkipSolverResults(atom.numSolverResults(), *out);
  }
}

}
}   // namespace f4m_1419dc290
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

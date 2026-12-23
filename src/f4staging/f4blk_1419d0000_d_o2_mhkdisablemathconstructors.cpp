// src/f4staging/f4blk_1419d0000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x1419dd2c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419dd2c0 {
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

class hkpSolverResults {
public:
  float m_impulseApplied, m_internalSolverData;
};

struct AngularFrictionInfo {
  hkPadSpu<const hkVector4f *> axes;
  hkPadSpu<const hkpSolverResults *> targetVelocities;
  hkPadSpu<float> maxTorque;
  hkPadSpu<int> numAxes;
};

struct AngularFrictionSchema {
  union {
    __m128 angularA;
    unsigned char schemaType;
    float header;
  };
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

namespace NpJacobianBuilder {
template <class Query>
void _1dAngularFrictionBuildJacobian(const AngularFrictionInfo &, const Query &,
                                     hkpConstraintQueryOut &);

template <>
// src: PC_PDB_2019 0x1419dd2c0
void _1dAngularFrictionBuildJacobian<hkpConstraintQueryIn>(const AngularFrictionInfo &info,
                                                           const hkpConstraintQueryIn &in,
                                                           hkpConstraintQueryOut &out) {
  const hkVector4f *axes = info.axes;
  const hkpSolverResults *velocities = info.targetVelocities;
  // The schema stream is separate from both input streams.
  AngularFrictionSchema *__restrict sc =
      reinterpret_cast<AngularFrictionSchema *>(out.m_jacobianSchemas.val());
  for (int i = 0; i < info.numAxes; ++i, ++axes, velocities += 2) {
    hkVector4f negAxis, angularA, angularB;
    const hkpVelocityAccumulator &a = *in.m_bodyA;
    const hkpVelocityAccumulator &b = *in.m_bodyB;
    const float virtualMassFactor = 1.0f;
    const hkVector4f &constraintDOF = *axes;
    negAxis.setNeg<4>(constraintDOF);
    hkSimdFloat32 effectiveMass = hkSimdFloat32::fromFloat(virtualMassFactor);
    const hkSimdFloat32 rhsFactor = hkSimdFloat32::fromFloat(in.m_rhsFactor);
    const float corrMaxImpulse = info.maxTorque * in.m_microStepDeltaTime;
    sc->axisIndex = i;
    sc->maxImpulse = corrMaxImpulse;
    angularA._setRotatedDir(a.getCoreFromWorldMatrix(), constraintDOF);
    angularB._setRotatedDir(b.getCoreFromWorldMatrix(), negAxis);
    hkVector4f inertiaA, inertiaB;
    inertiaA.setMul(angularA, angularA);
    inertiaB.setMul(angularB, angularB);
    inertiaA.mul(a.m_invMasses);
    inertiaB.mul(b.m_invMasses);
    inertiaA.add(inertiaB);
    hkSimdFloat32 sum = inertiaA.horizontalAdd<3>() + hkSimdFloat32::convert(DAT_143828680);
    effectiveMass.div(sum);
    angularA.setW(effectiveMass);
    sc->angularA = angularA.m_quad;
    hkSimdFloat32 rhs = hkSimdFloat32::fromFloat(velocities->m_internalSolverData) * rhsFactor;
    angularB.setW(rhs);
    sc->angularB = angularB;

    sc->header += FLT_EPSILON;
    sc->schemaType = 14;
    ++sc;
  }
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(sc);
}
} // namespace NpJacobianBuilder
}   // namespace f4m_1419dd2c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dd520
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419dd520 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        hkVector4f linMass; linMass.setAdd(mA.m_invMasses, mB.m_invMasses);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};

struct hkpSolverResults
{
    hkReal m_impulseApplied;
    hkReal m_internalSolverData;
};

class hkpConstraintQueryIn
{
public:
    hkReal m_subStepDeltaTime;              // 0x00
    hkReal m_microStepDeltaTime;            // 0x04
    hkReal m_unk08[6];                      // 0x08
    hkPadSpu<hkReal> m_rhsFactor;           // 0x20
    hkPadSpu<hkReal> m_virtMassFactor;      // 0x24
    hkReal m_unk28[2];                      // 0x28
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;   // 0x30
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;   // 0x38
};

class hkpJacobianSchema;

class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
};

class hkp1dLinearFrictionInfo
{
public:
    hkVector4f m_pivot;                     // 0x00
    hkVector4f m_constrainedDofW;           // 0x10
    hkPadSpu<hkReal> m_maxFrictionForce;    // 0x20
    hkPadSpu<hkpSolverResults*> m_lastSolverResults; // 0x28
};

extern "C" const float DAT_142c4b18c;

class hkp1dLinearFrictionSchema
{
public:
    hkp1Lin2AngJacobian m_jac;              // 0x00
    hkReal m_maxFrictionForce;              // 0x30
    hkReal m_pad[3];
};

namespace hkJacobianBuilder
{
    __forceinline void buildLinearJacobian(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& position, const hkVector4f& direction, float invJacFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(position, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(position, opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
        hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(a);
        hkSimdFloat32 invJacFactorSr; invJacFactorSr.setFromFloat(invJacFactor);
        invJacFactorSr.div<HK_ACC_23_BIT, HK_DIV_IGNORE>(a);
        jac->setEffMass(invJacFactorSr);
    }
}

namespace NpJacobianBuilder
{
    __forceinline void initHeader(void* sc, int type)
    {
        reinterpret_cast<hkReal*>(sc)[0] += 1.192092896e-07f;
        *reinterpret_cast<hkUint8*>(sc) = hkUint8(type);
    }

    template <typename QUERYIN>
    void _1dLinearFrictionBuildJacobian(const hkp1dLinearFrictionInfo& info, const QUERYIN& in, hkpConstraintQueryOut& out);

    // src: PC_PDB_2019 0x1419dd520
    template <>
    void _1dLinearFrictionBuildJacobian<hkpConstraintQueryIn>(const hkp1dLinearFrictionInfo& info, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
    {
        hkp1dLinearFrictionSchema* __restrict sc = reinterpret_cast<hkp1dLinearFrictionSchema*>(out.m_jacobianSchemas.val());
        const hkpVelocityAccumulator* accuA = in.m_bodyA;
        const hkpVelocityAccumulator* accuB = in.m_bodyB;
        hkJacobianBuilder::buildLinearJacobian(accuA, accuB, info.m_pivot, info.m_constrainedDofW, in.m_virtMassFactor, &sc->m_jac);

        const hkpSolverResults* sr = info.m_lastSolverResults; hkSimdFloat32 rhs = hkSimdFloat32::fromFloat(sr->m_internalSolverData); rhs.mul(hkSimdFloat32::fromFloat(in.m_rhsFactor));
        sc->m_jac.setRHS(rhs);
        hkp1dLinearFrictionSchema* s2 = reinterpret_cast<hkp1dLinearFrictionSchema*>(out.m_jacobianSchemas.val());
        out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(s2 + 1);
        const hkReal x = reinterpret_cast<hkReal*>(s2)[0] + 1.192092896e-07f;
        const hkReal f = info.m_maxFrictionForce * in.m_microStepDeltaTime;
        s2->m_maxFrictionForce = f;
        reinterpret_cast<hkReal*>(s2)[0] = x;
        *reinterpret_cast<hkUint8*>(s2) = 9;
    }
}
}   // namespace f4m_1419dd520
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419ddbe0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419ddbe0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp2Lin2AngJacobian
{
public:
    hkVector4f m_linear[2];
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB, hkSimdFloat32Parameter leverageRatio) const
    {
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        mass1.add(mass0);
        const hkSimdFloat32 linear = mB.m_invMasses.getW() * (leverageRatio * leverageRatio) + mA.m_invMasses.getW();
        return linear + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() + mass1.horizontalAdd<3>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear[0].setW(v); }
};

namespace hkJacobianBuilder
{
    struct build2LinearAndRhsInfo
    {
        const hkpVelocityAccumulator* m_opaA;
        const hkpVelocityAccumulator* m_opaB;
        hkVector4f m_positionA;
        hkVector4f m_positionB;
        hkVector4f m_direction0;
        hkVector4f m_direction1;
        hkVector4f m_pulleyPivotA;
        hkVector4f m_pulleyPivotB;
        float m_ropeLength;
        float m_leverageRatio;
        float m_rhsFactor;
        float m_virtMassFactor;
    };

    // src: PC_PDB_2019 0x1419ddbe0
    void build2LinearAndRhs(const build2LinearAndRhsInfo& info, hkp2Lin2AngJacobian* __restrict jac)
    {
        hkSimdFloat32 leverageRatio; leverageRatio.setFromFloat(info.m_leverageRatio);
        hkVector4f direction1; direction1.setMul(info.m_direction1, leverageRatio);
        jac->m_linear[0] = info.m_direction0;
        jac->m_linear[1] = direction1;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(info.m_positionA, info.m_opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(info.m_positionB, info.m_opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, info.m_direction0);
        hkVector4f cross1; cross1.setCross(direction1, massCenterRelative1);
        jac->m_angular[0]._setRotatedDir(info.m_opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(info.m_opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*info.m_opaA, *info.m_opaB, leverageRatio);
        jac->setEffMass(hkSimdFloat32::fromFloat(info.m_virtMassFactor) / a);

        hkVector4f diff; diff.setSub(info.m_positionB, info.m_pulleyPivotB);
        hkVector4f diff2; diff2.setSub(info.m_pulleyPivotA, info.m_positionA);
        hkSimdFloat32 rhs; rhs.setAddMul(diff2.length<3>(), diff.length<3>(), leverageRatio);
        rhs.sub(hkSimdFloat32::fromFloat(info.m_ropeLength));
        jac->setRHS(rhs * hkSimdFloat32::fromFloat(info.m_rhsFactor));
    }
}
}   // namespace f4m_1419ddbe0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419ddf20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419ddf20 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;                 // 0x00 hkEnum<hkpAccumulatorType, hkUint8>
    hkUint8 m_context;              // 0x01 hkEnum<hkpAccumulatorContext, hkUint8>
    hkUint32 m_deactivationClass;   // 0x04
    hkReal m_gravityFactor;         // 0x08
    hkVector4f m_linearVel;         // 0x10
    hkVector4f m_angularVel;        // 0x20
    hkVector4f m_invMasses;         // 0x30
    hkVector4f m_scratch0;          // 0x40
    hkVector4f m_scratch1;          // 0x50
    hkVector4f m_scratch2;          // 0x60
    hkVector4f m_scratch3;          // 0x70

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const { return reinterpret_cast<const hkRotationf&>(m_scratch0); }
    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline const hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        hkVector4f mass0; mass0.setMul(m_angular[0], m_angular[0]); mass0.mul(mA.m_invMasses);
        hkVector4f mass1; mass1.setMul(m_angular[1], m_angular[1]); mass1.mul(mB.m_invMasses);
        hkVector4f linMass; linMass.setAdd(mA.m_invMasses, mB.m_invMasses);
        linMass.setMax(linMass, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        mass1.add(mass0);
        mass1.setW(linMass);
        return mass1.horizontalAdd<4>();
    }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setW(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setW(v); }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setW(v); }
};

namespace hkJacobianBuilder
{
    // src: PC_PDB_2019 0x1419ddf20
    void buildLinearAndRhs(const hkpVelocityAccumulator* opaA, const hkpVelocityAccumulator* opaB, const hkVector4f& positionA, const hkVector4f& positionB, const hkVector4f& direction, const float& rhsFactor, float virtMassFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(positionA, opaA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(positionB, opaB->getCenterOfMassInWorld());
        hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
        hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
        jac->m_angular[0]._setRotatedDir(opaA->getCoreFromWorldMatrix(), cross0);
        jac->m_angular[1]._setRotatedDir(opaB->getCoreFromWorldMatrix(), cross1);
        const hkSimdFloat32 a = jac->getDiag(*opaA, *opaB);
        jac->setUserValue(a);
        hkSimdFloat32 virtMassFactorSr; virtMassFactorSr.setFromFloat(virtMassFactor);
        virtMassFactorSr.div<HK_ACC_23_BIT, HK_DIV_IGNORE>(a);
        jac->setEffMass(virtMassFactorSr);

        hkVector4f diff; diff.setSub(positionB, positionA);
        hkSimdFloat32 rhsF; rhsF.setFromFloat(rhsFactor);
        const hkSimdFloat32 rhs = diff.dot<3>(direction) * rhsF;
        jac->setRHS(rhs);
    }
}
}   // namespace f4m_1419ddf20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

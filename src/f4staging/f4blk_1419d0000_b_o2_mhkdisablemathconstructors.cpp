// src/f4staging/f4blk_1419d0000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <float.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419db3d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419db3d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
  const hkRotationf &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkRotationf *>(&m_scratch0);
  }
};
// Each solver body stores its orientation just past the base accumulator.
struct SolverAccumulator : hkpVelocityAccumulator {
  hkQuaternionf m_orientation;
};
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps;
  hkPadSpu<float> m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd;
  hkPadSpu<float> m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};
class hkpJacobianSchema;
class hkpConstraintQueryOut {
public:
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
};
struct hkpDeformableLinConstraintAtom {
  hkUint16 m_type;
  hkVector4f m_offset, m_yieldStrengthDiag, m_yieldStrengthOffDiag;
  hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
  hkSimdFloat32 getMaxDistance() const { return m_offset.getComponent<3>(); }
};

struct hkpDeformableLinSchema {
  hkVector4f m_yieldStrengthDiag, m_yieldStrengthOffDiag;
  hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
  hkVector4f m_pivotA, m_pivotB, m_offsetA, m_offsetB;
  __forceinline void setStrength(hkSimdFloat32Parameter dt, const hkSymmetricMatrix3f &y,
                                 const hkSymmetricMatrix3f &u) {
    m_yieldStrengthDiag.setMul(dt, y.m_diag);
    m_yieldStrengthOffDiag.setMul(dt, y.m_offDiag);
    m_ultimateStrengthDiag.setMul(dt, u.m_diag);
    m_ultimateStrengthOffDiag.setMul(dt, u.m_offDiag);
  }
  __forceinline void setPivots(hkVector4fParameter a, hkVector4fParameter b) {
    m_pivotA.setXYZ_W(a, a.length<3>());
    m_pivotB.setXYZ_W(b, b.length<3>());
  }
  __forceinline void setData(hkSimdFloat32Parameter tau, hkSimdFloat32Parameter erp,
                             hkSimdFloat32Parameter d0, hkSimdFloat32Parameter dMax) {
    m_ultimateStrengthDiag.setW(tau);
    m_ultimateStrengthOffDiag.setW(erp);
    m_offsetA.setW(d0);
    m_offsetB.setW(dMax);
  }
};
struct hknpDeformableLinSchema : hkpDeformableLinSchema {
  hkVector4f m_worldComA, m_worldComB;
  hkQuaternionf m_coreFromWorldA, m_coreFromWorldB;
  __forceinline void initNpDeformableLinSchema(const SolverAccumulator &a,
                                               const SolverAccumulator &b) {
    const hkVector4f positionA = a.m_scratch3;
    const hkVector4f positionB = b.m_scratch3;
    const hkQuaternionf orientationA = a.m_orientation;
    const hkQuaternionf orientationB = b.m_orientation;
    m_coreFromWorldA = orientationA;
    m_worldComA = positionA;
    m_worldComB = positionB;
    m_coreFromWorldB = orientationB;
  }
};

namespace NpJacobianBuilder {
template <class Query>
void buildJacobianFromLinDeformableAtom(const hkpDeformableLinConstraintAtom &, const Query &,
                                        const hkTransformf &, const hkTransformf &,
                                        hkpConstraintQueryOut &);
template <>
// src: PC_PDB_2019 0x1419db3d0
void buildJacobianFromLinDeformableAtom<hkpConstraintQueryIn>(
    const hkpDeformableLinConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkTransformf &baseA, const hkTransformf &baseB, hkpConstraintQueryOut &out) {
  const SolverAccumulator *bodyA = static_cast<const SolverAccumulator *>(in.m_bodyA.val());
  const SolverAccumulator *bodyB = static_cast<const SolverAccumulator *>(in.m_bodyB.val());
  hknpDeformableLinSchema *__restrict schema =
      reinterpret_cast<hknpDeformableLinSchema *>(out.m_jacobianSchemas.val());
  schema->initNpDeformableLinSchema(*bodyA, *bodyB);

  const hkSimdFloat32 &dt = hkSimdFloat32::fromFloat(in.m_microStepDeltaTime);
  hkSymmetricMatrix3f u, y;
  u.m_diag = atom.m_ultimateStrengthDiag;
  u.m_offDiag = atom.m_ultimateStrengthOffDiag;
  y.m_diag = atom.m_yieldStrengthDiag;
  y.m_offDiag = atom.m_yieldStrengthOffDiag;
  schema->setStrength(dt, y, u);

  const hkRotationf &rotationA = bodyA->getCoreFromWorldMatrix();
  const hkRotationf &rotationB = bodyB->getCoreFromWorldMatrix();
  hkVector4f vPivotPosA, vPivotPosB, arm;
  arm.setSub(baseA.getTranslation(), schema->m_worldComA);
  vPivotPosA._setRotatedDir(rotationA, arm);
  arm.setSub(baseB.getTranslation(), schema->m_worldComB);
  vPivotPosB._setRotatedDir(rotationB, arm);
  schema->setPivots(vPivotPosA, vPivotPosB);

  hkVector4f vWorldOffset, vLocalOffsetA, vLocalOffsetB;
  vWorldOffset._setRotatedDir(in.m_transformA->getRotation(), atom.m_offset);
  vLocalOffsetA._setRotatedDir(rotationA, vWorldOffset);
  vLocalOffsetB._setRotatedDir(rotationB, vWorldOffset);

  const hkSimdFloat32 invMassA = bodyA->m_invMasses.getComponent<3>();
  const hkSimdFloat32 invMassB = bodyB->m_invMasses.getComponent<3>();
  hkSimdFloat32 massAB;
  massAB.setReciprocal(invMassA + invMassB);
  vLocalOffsetA.mul(massAB * invMassB);
  vLocalOffsetB.mul(massAB * invMassA);
  schema->m_offsetA = vLocalOffsetA;
  schema->m_offsetB = vLocalOffsetB;

  const hkSimdFloat32 tau = hkSimdFloat32::fromFloat(in.m_tau);
  const hkSimdFloat32 erp = hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime) * tau;
  const hkSimdFloat32 dMax = atom.getMaxDistance();
  const hkSimdFloat32 d0 = atom.m_offset.length<3>();
  schema->setData(tau, erp, d0, dMax);

  // The low byte of the biased yield strength holds the schema type.
  float *const header = reinterpret_cast<float *>(&schema->m_yieldStrengthDiag);
  *header += FLT_EPSILON;
  *reinterpret_cast<hkUint8 *>(schema) = 0x24;
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
}
} // namespace NpJacobianBuilder
}   // namespace f4m_1419db3d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419db780
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419db780 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2;
  hkVector4f m_scratch3;
  const hkRotationf &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkRotationf *>(&m_scratch0);
  }
};
// Each solver body stores its orientation just past the base accumulator.
struct SolverAccumulator : hkpVelocityAccumulator {
  hkQuaternionf m_orientation;
};
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps;
  hkPadSpu<float> m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd;
  hkPadSpu<float> m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo {
public:
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};
class hkpJacobianSchema;
class hkpConstraintQueryOut {
public:
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
};
struct hkpDeformableAngConstraintAtom {
  hkUint16 m_type;
  hkQuaternionf m_offset;
  hkVector4f m_yieldStrengthDiag, m_yieldStrengthOffDiag;
  hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
  hkSimdFloat32 getCosMaxAngle() const { return m_yieldStrengthDiag.getComponent<3>(); }
};
struct hkpDeformableAngSchema {
  hkVector4f m_yieldStrengthDiag, m_yieldStrengthOffDiag;
  hkVector4f m_ultimateStrengthDiag, m_ultimateStrengthOffDiag;
  hkQuaternionf m_coreFromPivotA, m_coreFromPivotB;
  hkQuaternionf m_pivotFromOffsetA, m_pivotFromOffsetB;
  __forceinline void setStrength(hkSimdFloat32Parameter dt,
                                 const hkSymmetricMatrix3f &yieldStrength,
                                 const hkSymmetricMatrix3f &ultimateStrength) {
    hkVector4f scale;
    scale.setAll(dt);
    m_yieldStrengthDiag.setMul(yieldStrength.m_diag, scale);
    m_yieldStrengthOffDiag.setMul(yieldStrength.m_offDiag, scale);
    m_ultimateStrengthDiag.setMul(ultimateStrength.m_diag, scale);
    m_ultimateStrengthOffDiag.setMul(ultimateStrength.m_offDiag, scale);
  }
  __forceinline void setPivots(const hkRotationf &pivotLocalA, const hkRotationf &pivotLocalB) {
    hkQuaternionf pivotA;
    pivotA.setAndNormalize(pivotLocalA);
    m_coreFromPivotA = pivotA;
    hkQuaternionf pivotB;
    pivotB.setAndNormalize(pivotLocalB);
    m_coreFromPivotB = pivotB;
  }
  __forceinline void setOffsets(hkQuaternionfParameter a, hkQuaternionfParameter b) {
    m_pivotFromOffsetA = a;
    m_pivotFromOffsetB = b;
  }
  __forceinline void setData(hkSimdFloat32Parameter tau, hkSimdFloat32Parameter erp,
                             hkSimdFloat32Parameter cosA0, hkSimdFloat32Parameter cosAMax) {
    m_yieldStrengthDiag.setW(tau);
    m_yieldStrengthOffDiag.setW(erp);
    m_ultimateStrengthDiag.setW(cosA0);
    m_ultimateStrengthOffDiag.setW(cosAMax);
  }
};
struct hknpDeformableAngSchema : hkpDeformableAngSchema {
  hkVector4f m_worldComA, m_worldComB;
  hkQuaternionf m_coreFromWorldA, m_coreFromWorldB;
  __forceinline void initNpDeformableAngSchema(const SolverAccumulator &a, const SolverAccumulator &b) {
    const hkVector4f positionA = a.m_scratch3;
    const hkVector4f positionB = b.m_scratch3;
    m_worldComA = positionA;
    m_coreFromWorldA = a.m_orientation;
    m_worldComB = positionB;
    m_coreFromWorldB = b.m_orientation;
  }
};

namespace NpJacobianBuilder {
template <class Query>
void buildJacobianFromAngDeformableAtom(const hkpDeformableAngConstraintAtom &,
                                       const Query &, const hkTransformf &,
                                       const hkTransformf &, hkpConstraintQueryOut &);

template <>
// src: PC_PDB_2019 0x1419db780
void buildJacobianFromAngDeformableAtom<hkpConstraintQueryIn>(
    const hkpDeformableAngConstraintAtom &atom, const hkpConstraintQueryIn &in,
    const hkTransformf &baseA, const hkTransformf &baseB, hkpConstraintQueryOut &out) {
  const SolverAccumulator *__restrict bodyA = static_cast<const SolverAccumulator *>(in.m_bodyA.val());
  const SolverAccumulator *__restrict bodyB = static_cast<const SolverAccumulator *>(in.m_bodyB.val());
  const hkRotationf &rotationA = bodyA->getCoreFromWorldMatrix();
  const hkRotationf &rotationB = bodyB->getCoreFromWorldMatrix();
  hknpDeformableAngSchema *schema =
      reinterpret_cast<hknpDeformableAngSchema *>(out.m_jacobianSchemas.val());
  schema->initNpDeformableAngSchema(*bodyA, *bodyB);

  const hkSimdFloat32 dt = hkSimdFloat32::fromFloat(in.m_microStepDeltaTime);
  const hkpDeformableAngConstraintAtom *__restrict strength = &atom;
  hkSymmetricMatrix3f yieldStrength, ultimateStrength;
  yieldStrength.m_diag = strength->m_yieldStrengthDiag;
  ultimateStrength.m_offDiag = strength->m_ultimateStrengthOffDiag;
  ultimateStrength.m_diag = strength->m_ultimateStrengthDiag;
  yieldStrength.m_offDiag = strength->m_yieldStrengthOffDiag;
  schema->setStrength(dt, yieldStrength, ultimateStrength);

  const hkRotationf *__restrict pivotLocalA = &baseA.getRotation();
  const hkRotationf *__restrict pivotLocalB = &baseB.getRotation();
  hkRotationf coreFromPivotA, coreFromPivotB;
  coreFromPivotA._setMul(rotationA, *pivotLocalA);
  coreFromPivotB._setMul(rotationB, *pivotLocalB);

  {
    hknpDeformableAngSchema *__restrict dst = schema;
    dst->setPivots(coreFromPivotA, coreFromPivotB);

    const hkSimdFloat32 invMassA = bodyA->m_invMasses.getComponent<3>();
    const hkSimdFloat32 invMassB = bodyB->m_invMasses.getComponent<3>();
    hkSimdFloat32 massAB;
    massAB.setReciprocal(invMassA + invMassB);
    const hkQuaternionf &offset = atom.m_offset;
    hkQuaternionf qUnit, qOffsetA, qOffsetB;
    qUnit.setClosest(hkQuaternionf::getIdentity(), offset);
    hkQuaternionfUtil::_computeNlerp(qUnit, offset, invMassB * massAB, qOffsetA);
    qOffsetB.setInverseMul(offset, qOffsetA);
    const hkSimdFloat32 cosA0 = hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
        hkSimdFloat32::getConstant<HK_QUADREAL_2>() * atom.m_offset.getImag().lengthSquared<3>();
    dst->setOffsets(qOffsetA, qOffsetB);

    const hkSimdFloat32 tau = hkSimdFloat32::fromFloat(in.m_tau);
    const hkSimdFloat32 erp = hkSimdFloat32::fromFloat(in.m_subStepInvDeltaTime) * tau;
    const hkSimdFloat32 cosAMax = strength->getCosMaxAngle();
    dst->setData(tau, erp, cosA0, cosAMax);

    // The low byte of the biased yield strength holds the schema type.
    dst->m_yieldStrengthDiag(0) += FLT_EPSILON;
    *reinterpret_cast<hkUint8 *>(dst) = 0x25;
  }
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 1);
}
}
}   // namespace f4m_1419db780
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dbeb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419dbeb0 {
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
    hkPadSpu<hkpSolverResults*> m_constraintRuntime;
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

class hkpSkipSolverResultsSchema
{
public:
    hkUint8 m_header[4];
    hkUint8 m_numSolverResults;
    hkUint8 m_pad[11];
};

class hkpLinFrictionConstraintAtom
{
public:
    hkUint16 m_type;
    hkUint8 m_isEnabled;
    hkUint8 m_frictionAxis;
    hkReal m_maxFrictionForce;
};

namespace NpJacobianBuilder
{
    __forceinline void initHeader(void* sc, int type)
    {
        reinterpret_cast<hkReal*>(sc)[0] += 1.192092896e-07f;
        *reinterpret_cast<hkUint8*>(sc) = hkUint8(type);
    }

    template <typename QUERYIN>
    __forceinline void _1dLinearFrictionBuildJacobian(const hkp1dLinearFrictionInfo& info, const QUERYIN& in, hkpConstraintQueryOut& out)
    {
        hkp1dLinearFrictionSchema*  sc = reinterpret_cast<hkp1dLinearFrictionSchema*>(out.m_jacobianSchemas.val());
        const hkpVelocityAccumulator* accuA = in.m_bodyA;
        const hkpVelocityAccumulator* accuB = in.m_bodyB;
        // Builds on earlier contributors' exact-size draft (bodyA/bodyB register swap); passing accuA through
        // a pointer to it restores the game's register roles (found by permuter, 2026-12-04).
        const hkpVelocityAccumulator* const* ppAccuA = &accuA;
        hkJacobianBuilder::buildLinearJacobian(*ppAccuA, accuB, info.m_pivot, info.m_constrainedDofW, in.m_virtMassFactor, &sc->m_jac);
        const hkpSolverResults* sr = info.m_lastSolverResults; hkSimdFloat32 rhs = hkSimdFloat32::fromFloat(sr->m_internalSolverData); rhs.mul(hkSimdFloat32::fromFloat(in.m_rhsFactor));
        sc->m_jac.setRHS(rhs);
        hkp1dLinearFrictionSchema* s2 = reinterpret_cast<hkp1dLinearFrictionSchema*>(out.m_jacobianSchemas.val());
        out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(s2 + 1);
        const hkReal f = info.m_maxFrictionForce * in.m_microStepDeltaTime;
        initHeader(s2, 9);
        s2->m_maxFrictionForce = f;
    }

    template <typename QUERYIN>
    void buildJacobianFromLinFrictionAtom(const hkpLinFrictionConstraintAtom* atom, const QUERYIN& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out);

    // src: PC_PDB_2019 0x1419dbeb0
    template <>
    void buildJacobianFromLinFrictionAtom<hkpConstraintQueryIn>(const hkpLinFrictionConstraintAtom* atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
    {
        if (atom->m_isEnabled && atom->m_maxFrictionForce > 0.0f)
        {
            hkp1dLinearFrictionInfo lfi;
            lfi.m_pivot = baseA.getColumn<3>();
            lfi.m_constrainedDofW = baseB.getColumn(atom->m_frictionAxis);
            lfi.m_maxFrictionForce = atom->m_maxFrictionForce;
            lfi.m_lastSolverResults = out.m_constraintRuntime.val();
            _1dLinearFrictionBuildJacobian(lfi, in, out);
        }
        else
        {
            hkpSkipSolverResultsSchema* sc = reinterpret_cast<hkpSkipSolverResultsSchema*>(out.m_jacobianSchemas.val());
            sc->m_numSolverResults = 2;
            initHeader(sc, 3);
            out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(sc + 1);
        }
    }
}
}   // namespace f4m_1419dbeb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// src/f4staging/f4blk_1419d0000_a_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x1419da4b0
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419da4b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

struct hkpConstraintAtom {
  hkUint16 m_type;
};
struct hkpRackAndPinionConstraintAtom : hkpConstraintAtom {
  float m_pinionRadiusOrScrewPitch;
  hkBool m_isScrew;
  char m_memOffsetToInitialAngleOffset, m_memOffsetToPrevAngle, m_memOffsetToRevolutionCounter;
};

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  unsigned m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel, m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
  __forceinline const hkRotationf& getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkRotationf*>(&m_scratch0);
  }
};

struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime;
  hkPadSpu<float> m_frameDeltaTime, m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps;
  hkPadSpu<float> m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator*> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf*> m_transformA, m_transformB;
  hkPadSpu<float> m_tau, m_damping;
};
class hkpJacobianSchema;
class hkpConstraintRuntime;
struct hkpConstraintQueryOut {
  hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
  hkPadSpu<hkpConstraintRuntime*> m_constraintRuntime;
  hkPadSpu<void*> m_constraintRuntimeInMainMemory;
};
struct hkp1Lin2AngJacobian {
  hkVector4f m_linear0, m_angular[2];
};
struct hkpJacobian1dBilateralUserTauSchema {
  hkp1Lin2AngJacobian m_jac;
  float m_tau, m_damping, m_padding[2];

  __forceinline void init1dBilateralUserTau(float tau, float damping) {
    m_tau = tau;
    m_damping = damping;
  }

  __forceinline void setType() {
    // The schema tag occupies the low byte of the biased first component.
    float* header = &m_jac.m_linear0(0);
    *header += FLT_EPSILON;
    *reinterpret_cast<hkUint8*>(this) = 7;
  }
};

namespace hkJacobianBuilder {
static __forceinline hkSimdFloat32 diagonal(const hkVector4f& angularA, const hkVector4f& angularB,
                                            const hkVector4f& invMassA, const hkVector4f& invMassB) {
  hkVector4f inertiaA, inertiaB, linear;
  inertiaA.setMul(angularA, angularA);
  inertiaB.setMul(angularB, angularB);
  inertiaA.mul(invMassA);
  inertiaB.mul(invMassB);
  inertiaA.add(inertiaB);
  linear.setAdd(invMassA, invMassB);
  linear.setMax(linear, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
  inertiaA.setW(linear);
  return inertiaA.horizontalAdd<4>();
}

static __forceinline void buildLinearAndRhs(const hkpVelocityAccumulator* a,
    const hkpVelocityAccumulator* b, const hkVector4f& positionA, const hkVector4f& positionB,
    const hkVector4f& axis, float virtualMass, const float& rhsFactor, hkp1Lin2AngJacobian& jac) {
  hkVector4f armA, armB, crossA, crossB;
  armA.setSub(positionA, a->m_scratch3);
  armB.setSub(positionB, b->m_scratch3);
  crossA.setCross(armA, axis);
  crossB.setCross(axis, armB);
  hkVector4f angularA, angularB;
  angularA._setRotatedDir(a->getCoreFromWorldMatrix(), crossA);
  angularB._setRotatedDir(b->getCoreFromWorldMatrix(), crossB);
  hkSimdFloat32 diag = diagonal(angularA, angularB, a->m_invMasses, b->m_invMasses);
  jac.m_angular[1].setXYZ_W(angularB, diag);
  hkSimdFloat32 mass = hkSimdFloat32::fromFloat(virtualMass);
  mass.div(diag);
  jac.m_angular[0].setXYZ_W(angularA, mass);
  hkVector4f diff;
  diff.setSub(positionB, positionA);
  jac.m_linear0.setW(diff.dot<3>(axis) * hkSimdFloat32::fromFloat(rhsFactor));
}

static __forceinline void buildLinearAndRhsForScrew(const hkpVelocityAccumulator* a,
    const hkpVelocityAccumulator* b, const hkVector4f& positionA, const hkVector4f& positionB,
    const hkVector4f& axis, float rhsFactor, float virtualMass, float pitch, hkp1Lin2AngJacobian& jac) {
  hkVector4f armA, armB, crossA, crossB;
  armA.setSub(positionA, a->m_scratch3);
  armB.setSub(positionB, b->m_scratch3);
  crossA.setCross(armA, axis);
  crossB.setCross(axis, armB);
  hkSimdFloat32 screwPitch = hkSimdFloat32::fromFloat(pitch);
  crossA.addMul(screwPitch, axis);
  crossB.subMul(screwPitch, axis);
  hkVector4f& angularA = jac.m_angular[0];
  angularA._setRotatedDir(a->getCoreFromWorldMatrix(), crossA);
  hkVector4f& angularB = jac.m_angular[1];
  angularB._setRotatedDir(b->getCoreFromWorldMatrix(), crossB);
  hkVector4f rotatedB = angularB;
  hkSimdFloat32 diag = diagonal(jac.m_angular[0], rotatedB, a->m_invMasses, b->m_invMasses);
  jac.m_angular[1].setXYZ_W(rotatedB, diag);
  hkSimdFloat32 mass = hkSimdFloat32::fromFloat(virtualMass) / diag;
  jac.m_angular[0].setW(mass);
  hkVector4f diff;
  diff.setSub(positionB, positionA);
  jac.m_linear0.setW(diff.dot<3>(axis) * hkSimdFloat32::fromFloat(rhsFactor));
}
}

extern const float DAT_142c5442c;
extern const float DAT_142deffd4;
namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419da4b0
void buildJacobianFromRackAndPinionAtom(const hkpRackAndPinionConstraintAtom& atom,
    const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB,
    hkpConstraintQueryOut& out) {
  hkpConstraintRuntime* runtime = out.m_constraintRuntime.val();
  float& initialAngleOffset = *reinterpret_cast<float*>(hkAddByteOffset(runtime, atom.m_memOffsetToInitialAngleOffset));
  float& prevAngle = *reinterpret_cast<float*>(hkAddByteOffset(runtime, atom.m_memOffsetToPrevAngle));
  int& revolutionCounter = *reinterpret_cast<int*>(hkAddByteOffset(runtime, atom.m_memOffsetToRevolutionCounter));
  hkpJacobian1dBilateralUserTauSchema* schema =
      reinterpret_cast<hkpJacobian1dBilateralUserTauSchema*>(out.m_jacobianSchemas.val());
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema + 1);

  hkVector4f contactPositionA = baseA.getTranslation();
  hkVector4f contactPositionB = baseB.getTranslation();
  hkVector4f pinionRotationAxis = baseA.getRotation().getColumn<0>();
  hkVector4f rackShiftAxis = baseB.getRotation().getColumn<0>();
  hkVector4f arbitraryErrorAxisInWOrB, cross;
  cross.setZero();
  if (!atom.m_isScrew) {
    cross.setCross(rackShiftAxis, pinionRotationAxis);
    hkSimdFloat32 length2 = cross.lengthSquared<3>();
    if (length2 < hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()) {
      out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema);
      return;
    }
    cross.mul(length2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());
    hkSimdFloat32 f = hkSimdFloat32::fromFloat(atom.m_pinionRadiusOrScrewPitch);
    contactPositionA.addMul(f, cross);
    contactPositionB.addMul(f, cross);
    arbitraryErrorAxisInWOrB = cross;
  } else {
    hkSimdFloat32 cosx;
    cosx.setAbs(pinionRotationAxis.dot<3>(rackShiftAxis));
    const float minCos = DAT_142c5442c;
    if (cosx < hkSimdFloat32::fromFloat(minCos)) {
      out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema);
      return;
    }
    arbitraryErrorAxisInWOrB = baseB.getRotation().getColumn<1>();
  }

  hkSimdFloat32 sine = baseA.getRotation().getColumn<1>().dot<3>(arbitraryErrorAxisInWOrB);
  hkSimdFloat32 cosine = baseA.getRotation().getColumn<2>().dot<3>(arbitraryErrorAxisInWOrB);
  float computedAngle;
  const float pi = 3.14159265358979323846f;
  hkVector4fUtil::atan2(sine, cosine).store<1>(&computedAngle);
  hkVector4f diff;
  diff.setSub(contactPositionB, contactPositionA);
  float rhs = diff.dot<3>(rackShiftAxis).getReal();
  if (initialAngleOffset == 0) {
    initialAngleOffset = computedAngle - rhs / atom.m_pinionRadiusOrScrewPitch;
    initialAngleOffset = initialAngleOffset == 0 ? DAT_142deffd4 : initialAngleOffset;
    prevAngle = computedAngle;
  }
  if (computedAngle - prevAngle > pi)
    --revolutionCounter;
  if (computedAngle - prevAngle < -pi)
    ++revolutionCounter;
  prevAngle = computedAngle;
  float fullAngle = revolutionCounter * (2.0f * pi);
  fullAngle += computedAngle - initialAngleOffset;
  float f = atom.m_pinionRadiusOrScrewPitch;
  float fullAngularRhs = fullAngle * f;
  {
    hkp1Lin2AngJacobian* __restrict jac = &schema->m_jac;
    jac->m_linear0 = rackShiftAxis;
    if (!atom.m_isScrew) {
      hkVector4f pinionRhsDirection;
      pinionRhsDirection.setCross(pinionRotationAxis, cross);
      fullAngularRhs *= pinionRhsDirection.dot<3>(rackShiftAxis).getReal();
      hkJacobianBuilder::buildLinearAndRhs(in.m_bodyA, in.m_bodyB, contactPositionA,
          contactPositionB, rackShiftAxis, in.m_virtMassFactor, in.m_rhsFactor.ref(), *jac);
    } else {
      fullAngularRhs *= 1.0f / (2.0f * pi);
      hkJacobianBuilder::buildLinearAndRhsForScrew(in.m_bodyA, in.m_bodyB, contactPositionA,
          contactPositionB, rackShiftAxis, in.m_rhsFactor, in.m_virtMassFactor, f, *jac);
    }
    const hkpConstraintQueryStepInfo* __restrict step = &in;
    schema->init1dBilateralUserTau(in.m_tau, in.m_damping);
    float jacRhs = (rhs - fullAngularRhs) * step->m_rhsFactor;
    jac->m_linear0(3) = jacRhs;
  }
  schema->setType();
}
}
}   // namespace f4m_1419da4b0
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419dac30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace f4m_1419dac30 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

// src: Havok 2014.1.0 SDK, Physics/Constraint/Atom/hkpConstraintAtom.h
struct hkpConstraintAtom
{
    hkUint16 m_type;
};

// src: Havok 2014.1.0 SDK, Physics/Constraint/Atom/hkpConstraintAtom.h (hkpCogWheelConstraintAtom)
struct hkpCogWheelConstraintAtom : public hkpConstraintAtom
{
    hkReal m_cogWheelRadiusA;
    hkReal m_cogWheelRadiusB;
    hkBool m_isScrew;
    hkInt8 m_memOffsetToInitialAngleOffset;
    hkInt8 m_memOffsetToPrevAngle;
    hkInt8 m_memOffsetToRevolutionCounter;
};

struct hkpConstraintRuntime;

// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/Accumulator/hkpVelocityAccumulator.h
class hkpVelocityAccumulator
{
public:
    hkUint8 m_type;
    hkUint8 m_context;
    hkUint32 m_deactivationClass;
    hkReal m_gravityFactor;
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;

    const hkVector4f& getCenterOfMassInWorld() const { return m_scratch3; }
    const hkRotationf& getCoreFromWorldMatrix() const { return *(const hkRotationf*)&m_scratch0; }
};

// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/Constraint/hkpConstraintQueryIn.h
class hkpConstraintQueryStepInfo
{
public:
    __declspec(align(16)) hkPadSpu<hkReal> m_subStepDeltaTime;
    hkPadSpu<hkReal> m_microStepDeltaTime;
    hkPadSpu<hkReal> m_subStepInvDeltaTime;
    hkPadSpu<hkReal> m_frameDeltaTime;
    hkPadSpu<hkReal> m_frameInvDeltaTime;
    hkPadSpu<hkReal> m_invNumSteps;
    hkPadSpu<hkReal> m_invNumStepsTimesMicroSteps;
    hkPadSpu<hkReal> m_maxConstraintViolationSqrd;
    hkPadSpu<hkReal> m_rhsFactor;
    hkPadSpu<hkReal> m_virtMassFactor;
    hkPadSpu<hkReal> m_frictionRhsFactor;
};

class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    __declspec(align(16)) hkPadSpu<const hkpVelocityAccumulator*> m_bodyA;
    hkPadSpu<const hkpVelocityAccumulator*> m_bodyB;
    hkPadSpu<const hkTransformf*> m_transformA;
    hkPadSpu<const hkTransformf*> m_transformB;
    hkPadSpu<hkReal> m_tau;
    hkPadSpu<hkReal> m_damping;
};

class hkpJacobianSchema;

// src: Havok 2014.1.0 SDK, Physics/ConstraintSolver/Constraint/hkpConstraintQueryOut.h
class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
    hkPadSpu<hkpConstraintRuntime*> m_constraintRuntime;
};

// src: Havok 2013 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianSchema.h
class hkpJacobianSchema
{
public:
    enum SchemaType
    {
        SCHEMA_TYPE_1D_BILATERAL_USER_TAU = 7
    };
    typedef hkEnum<SchemaType, hkInt8> JointSchemaType;

    // src: PC_PDB_2019 0x1418f95a0
    // @f4-second-body 0x1418f95a0
    static __forceinline void setType(hkpJacobianSchema* schema, SchemaType type)
    {
        *reinterpret_cast<hkReal*>(schema) += FLT_EPSILON;
        *reinterpret_cast<JointSchemaType*>(hkAddByteOffset(schema, 0)) = type;
    }
};

// src: Havok 2013 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h and .inl
class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    __forceinline void setRHS(hkReal v) { m_linear0(3) = v; }
    __forceinline void setRHS(hkSimdFloat32Parameter v) { m_linear0.setComponent<3>(v); }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setComponent<3>(v); }
    __forceinline void setUserValue(hkSimdFloat32Parameter v) { m_angular[1].setComponent<3>(v); }

    template<class VEL>
    static __forceinline hkSimdFloat32 computeDiag(hkVector4fParameter jacLinA, hkVector4fParameter jacAngA, hkVector4fParameter jacAngB, const VEL& velAccA, const VEL& velAccB)
    {
        hkVector4f ang0; ang0.setMul(jacAngA, jacAngA);
        hkVector4f ang1; ang1.setMul(jacAngB, jacAngB);

        ang0.mul(velAccA->m_invMasses);
        ang1.mul(velAccB->m_invMasses);
        ang0.add(ang1);

        hkVector4f sm; sm.setAdd(velAccA->m_invMasses, velAccB->m_invMasses);
        sm.setMax(sm, hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        ang0.setW(sm);
        hkSimdFloat32 dot = ang0.horizontalAdd<4>();
        return dot;
    }

    __forceinline hkSimdFloat32 getDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        return computeDiag(m_linear0, m_angular[0], m_angular[1], &mA, &mB);
    }
};

namespace hkpJacobianSchemaInfo { struct BilateralUserTau1D {}; }

class hkpJacobian1dBilateralUserTauSchema : public hkpJacobianSchemaInfo::BilateralUserTau1D
{
public:
    hkp1Lin2AngJacobian m_jac;
    hkReal m_tau;
    hkReal m_damping;
    hkReal m_padding[2];

    // src: PC_PDB_2019 0x1419de730
    // @f4-second-body 0x1419de730
    __forceinline void init1dBilateralUserTau(hkReal tau, hkReal damping)
    {
        m_tau = tau;
        m_damping = damping;
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema*>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_BILATERAL_USER_TAU);
    }
};

namespace hkJacobianBuilder
{
    // src: PC_PDB_2019 0x1419dee00
    // @f4-second-body 0x1419dee00
    __forceinline void setJacRhs(hkp1Lin2AngJacobian* __restrict jac, hkReal rhs, hkReal rhsFactor)
    {
        jac->setRHS(rhs * rhsFactor);
    }

    // src: PC_PDB_2019 0x1419ddf20
    // @f4-second-body 0x1419ddf20
    __forceinline void buildLinearAndRhs(const hkpVelocityAccumulator* mA, const hkpVelocityAccumulator* mB, const hkVector4f& positionA, const hkVector4f& positionB, const hkVector4f& direction, const hkReal& rhsFactor, hkReal virtMassFactor, hkp1Lin2AngJacobian* __restrict jac)
    {
        jac->m_linear0 = direction;
        hkVector4f massCenterRelative0; massCenterRelative0.setSub(positionA, mA->getCenterOfMassInWorld());
        hkVector4f massCenterRelative1; massCenterRelative1.setSub(positionB, mB->getCenterOfMassInWorld());
        {
            hkVector4f cross0; cross0.setCross(massCenterRelative0, direction);
            hkVector4f cross1; cross1.setCross(direction, massCenterRelative1);
            jac->m_angular[0]._setRotatedDir(mA->getCoreFromWorldMatrix(), cross0);
            jac->m_angular[1]._setRotatedDir(mB->getCoreFromWorldMatrix(), cross1);
        }
        hkSimdFloat32 a = jac->getDiag(*mA, *mB);
        jac->setUserValue(a);
        hkSimdFloat32 virtMassFactorSr; virtMassFactorSr.setFromFloat(virtMassFactor);
        virtMassFactorSr.div(a);
        jac->setEffMass(virtMassFactorSr);

        hkVector4f diff; diff.setSub(positionB, positionA);
        hkSimdFloat32 rhsF; rhsF.setFromFloat(rhsFactor);
        hkSimdFloat32 rhs = diff.dot<3>(direction) * rhsF;
        jac->setRHS(rhs);
    }
}

extern const float DAT_142deffd4;

class NpJacobianBuilder
{
public:
    static void buildJacobianFromCogWheelAtom(const hkpCogWheelConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out);
};

// src: PC_PDB_2019 0x1419dac30
void NpJacobianBuilder::buildJacobianFromCogWheelAtom(const hkpCogWheelConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
{
    hkReal* initialAngleOffset = reinterpret_cast<hkReal*>(hkAddByteOffset(out.m_constraintRuntime.val(), atom.m_memOffsetToInitialAngleOffset));
    hkReal* prevAngle = reinterpret_cast<hkReal*>(hkAddByteOffset(out.m_constraintRuntime.val(), atom.m_memOffsetToPrevAngle));
    int* revolutionCounter = reinterpret_cast<int*>(hkAddByteOffset(out.m_constraintRuntime.val(), atom.m_memOffsetToRevolutionCounter));

    hkpJacobian1dBilateralUserTauSchema* schema = reinterpret_cast<hkpJacobian1dBilateralUserTauSchema*>(out.m_jacobianSchemas.val());
    {
        hkp1Lin2AngJacobian* __restrict jac = &schema->m_jac;
        out.m_jacobianSchemas = hkAddByteOffset(reinterpret_cast<hkpJacobianSchema*>(schema), sizeof(hkpJacobian1dBilateralUserTauSchema));
        hkVector4f contactPositionB = baseB.getTranslation();
        hkVector4f contactPositionA = baseA.getTranslation();

        hkVector4f rotationAxisA = baseA.getColumn<0>();
        hkVector4f rotationAxisB = baseB.getColumn<0>();

        hkVector4f posDiff; posDiff.setSub(contactPositionB, contactPositionA);
        const hkSimdFloat32 posDiffLen2 = posDiff.lengthSquared<3>();

        const hkSimdFloat32 eps2 = hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
        if (posDiffLen2 < eps2)
        {
            out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema);
            return;
        }

        hkVector4f crossA; crossA.setCross(posDiff, rotationAxisA);
        hkVector4f crossB; crossB.setCross(rotationAxisB, posDiff);
        hkVector4f radiusVecA; radiusVecA.setCross(rotationAxisA, crossA);
        hkVector4f radiusVecB; radiusVecB.setCross(rotationAxisB, crossB);

        const hkSimdFloat32 lenA2 = radiusVecA.lengthSquared<3>();
        const hkSimdFloat32 lenB2 = radiusVecB.lengthSquared<3>();

        if (lenA2 < eps2 || lenB2 < eps2)
        {
            out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(schema);
            return;
        }

        radiusVecA.mul(lenA2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());
        radiusVecB.mul(lenB2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>());

        contactPositionA.addMul(hkSimdFloat32::fromFloat(atom.m_cogWheelRadiusA), radiusVecA);
        contactPositionB.addMul(hkSimdFloat32::fromFloat(atom.m_cogWheelRadiusB), radiusVecB);

        const hkSimdFloat32 sinA = baseA.getColumn<1>().dot<3>(radiusVecA);
        const hkSimdFloat32 cosA = baseA.getColumn<2>().dot<3>(radiusVecA);
        const hkSimdFloat32 sinB = baseB.getColumn<1>().dot<3>(radiusVecB);
        const hkSimdFloat32 cosB = baseB.getColumn<2>().dot<3>(radiusVecB);
        hkSimdFloat32 zero; zero.setZero();
        hkVector4f sines; sines.set(sinA, sinB, zero, zero);
        hkVector4f cosines; cosines.set(cosA, cosB, zero, zero);
        hkVector4f a;
        hkVector4fUtil::atan2(sines, cosines, a);
        hkReal computedAngle[2];
        a.store<2>(computedAngle);

        if (initialAngleOffset[0] == 0.0f)
        {
            const hkReal smallAngle = DAT_142deffd4;
            initialAngleOffset[0] = (computedAngle[0] != 0.0f) ? computedAngle[0] : smallAngle;
            initialAngleOffset[1] = (computedAngle[1] != 0.0f) ? computedAngle[1] : smallAngle;
            prevAngle[0] = computedAngle[0];
            prevAngle[1] = computedAngle[1];
        }

        for (int i = 0; i < 2; i++)
        {
            if (computedAngle[i] - prevAngle[i] > 3.14159265358979f)
            {
                revolutionCounter[i]--;
            }
            if (computedAngle[i] - prevAngle[i] < -3.14159265358979f)
            {
                revolutionCounter[i]++;
            }
        }
        prevAngle[0] = computedAngle[0];
        prevAngle[1] = computedAngle[1];

        hkReal fullAngleA = computedAngle[0] - initialAngleOffset[0] + hkReal(revolutionCounter[0]) * 6.28318530717958f;
        hkReal fullAngleB = computedAngle[1] - initialAngleOffset[1] + hkReal(revolutionCounter[1]) * 6.28318530717958f;
        hkReal fullAngularRhsA = fullAngleA * atom.m_cogWheelRadiusA;
        hkReal fullAngularRhsB = fullAngleB * atom.m_cogWheelRadiusB;

        hkVector4f directionA; directionA.setCross(rotationAxisA, radiusVecA);
        hkVector4f directionB; directionB.setCross(rotationAxisB, radiusVecB);
        hkVector4f direction;
        if (directionA.dot<3>(directionB).isLessEqualZero())
        {
            direction.setSub(directionA, directionB);
            direction.normalize<3>();
        }
        else
        {
            direction.setAdd(directionA, directionB);
            direction.normalize<3>();
            fullAngularRhsB *= -1.0f;
        }

        hkJacobianBuilder::buildLinearAndRhs(in.m_bodyA, in.m_bodyB, contactPositionA, contactPositionB, direction, in.m_rhsFactor.ref(), in.m_virtMassFactor, jac);
        hkReal rhs = fullAngularRhsA + fullAngularRhsB;
        hkJacobianBuilder::setJacRhs(jac, -rhs, in.m_rhsFactor);
    }
    schema->init1dBilateralUserTau(in.m_tau, in.m_damping);
}
}   // namespace f4m_1419dac30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

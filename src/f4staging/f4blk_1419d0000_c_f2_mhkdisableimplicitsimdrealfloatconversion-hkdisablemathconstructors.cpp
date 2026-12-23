// src/f4staging/f4blk_1419d0000_c_f2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <float.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419dca40
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_1419dca40 {
// src: PC_PDB_2019 0x1419dca40
// src: Havok 2014.1 SDK (hkpConstraintAtom.h, hkpConstraintQueryIn.h, hkpConstraintQueryOut.h, hkpMotorConstraintInfo.h, hkpInternalConstraintUtils.h)
// src: Havok 2013.2 SDK (hkpJacobianElement.h, hkpJacobianElement.inl, hkpJacobianSchema.h, hkpSolverInfo.h, hkpSolverResults.h, hkpVelocityAccumulator.h)
// src: fnv_decomp hkpbuildjacobianfromatoms.cpp (case19 in 0x00d6f460)

#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

// Using HK_REAL_EPSILON (1.192092896e-07F) per Havok 2013.2 hkpJacobianSchema.h:182

class hkpConstraintMotor;
// src: Havok 2013 SDK, Physics/ConstraintSolver/Jacobian/hkpJacobianSchema.h
class hkpJacobianSchema
{
public:
    enum SchemaType
    {
        SCHEMA_TYPE_SHIFT_SOLVER_RESULTS_POINTER = 3,
        SCHEMA_TYPE_1D_ANGULAR_MOTOR = 15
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
struct hkpConstraintRuntime;

class hkpSolverResults
{
public:
    __forceinline hkpSolverResults() { init(); }
    __forceinline void init()
    {
        m_impulseApplied = 0.0f;
        m_internalSolverData = 0.0f;
    }
    hkReal m_impulseApplied;
    hkReal m_internalSolverData;
};

class __declspec(align(16)) hkpVelocityAccumulator
{
public:
    hkEnum<int, hkUint8> m_type;
    hkEnum<int, hkUint8> m_context;
    hkUint32 m_deactivationClass;
    hkReal m_gravityFactor;
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;

    __forceinline const hkRotationf& getCoreFromWorldMatrix() const
    {
        return *reinterpret_cast<const hkRotationf*>(&m_scratch0);
    }
};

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
};

class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema*> m_jacobianSchemas;
    hkPadSpu<hkpConstraintRuntime*> m_constraintRuntime;
    hkPadSpu<void*> m_constraintRuntimeInMainMemory;
};

struct hkpRagdollMotorConstraintAtom
{
    hkUint16 m_type;
    hkBool m_isEnabled;
    hkUint8 m_pad3;
    hkInt16 m_initializedOffset;
    hkInt16 m_previousTargetAnglesOffset;
    hkUint8 m_pad8[8];
    hkMatrix3f m_target_bRca;
    hkpConstraintMotor* m_motors[3];
};

class hkp1dBilateralConstraintStatus
{
public:
    hkPadSpu<hkReal> m_effMass;
};

class hkp1dConstraintMotorInfo
{
public:
    hkPadSpu<hkReal> m_targetPosition;
    hkPadSpu<hkReal> m_targetVelocity;
    hkPadSpu<hkReal> m_maxForce;
    hkPadSpu<hkReal> m_minForce;
    hkPadSpu<hkReal> m_tau;
    hkPadSpu<hkReal> m_damping;
};

class hkpConstraintMotorInput : public hkp1dBilateralConstraintStatus
{
public:
    hkPadSpu<const hkpConstraintQueryStepInfo*> m_stepInfo;
    hkpSolverResults m_lastResults;
    hkPadSpu<hkReal> m_deltaTarget;
    hkPadSpu<hkReal> m_positionError;
};

class hkpConstraintMotorOutput : public hkp1dConstraintMotorInfo
{
};

struct hkp1dMotorSolverInfo
{
    hkReal m_maxImpulsePerSubstep;
    hkReal m_minImpulsePerSubstep;
    hkReal m_velocity;
    hkReal m_tau;
    hkReal m_damping;
};

class hkp2AngJacobian
{
public:
    hkVector4f m_angular[2];

    __forceinline hkReal getInvJacDiag() const { return m_angular[0](3); }
    __forceinline void setEffMass(hkSimdFloat32Parameter v) { m_angular[0].setComponent<3>(v); }
    __forceinline void setAngularRhs(hkReal v) { m_angular[1](3) = v; }

    // src: PC_PDB_2019 0x1419de3b0
    // @f4-second-body 0x1419de3b0
    __forceinline hkSimdFloat32 getAngularDiag(const hkpVelocityAccumulator& mA, const hkpVelocityAccumulator& mB) const
    {
        hkVector4f ang0; ang0.setMul(m_angular[0], m_angular[0]);
        hkVector4f ang1; ang1.setMul(m_angular[1], m_angular[1]);
        ang0.mul(mA.m_invMasses);
        ang1.mul(mB.m_invMasses);
        ang0.add(ang1);
        const hkSimdFloat32 d = ang0.horizontalAdd<3>();
        return d + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    }
};

// src: PC_PDB_2019 hkpJacobian1dAngularMotorSchema
class __declspec(align(16)) hkpJacobian1dAngularMotorSchema
{
public:
    hkp2AngJacobian m_jac;
    hkp1dMotorSolverInfo m_motorSolverInfo;
    hkUint32 m_motorIndex;

    // src: PC_PDB_2019 0x1419de710
    // @f4-second-body 0x1419de710
    __forceinline hkp1dMotorSolverInfo& init1dAngularMotor()
    {
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema*>(this), hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_MOTOR);
        return m_motorSolverInfo;
    }
};

// src: PC_PDB_2019 hkpJacobianShiftSolverResultsPointerSchema
class __declspec(align(16)) hkpJacobianShiftSolverResultsPointerSchema
{
public:
    hkUint32 m_padding_1;
    hkUint8 m_numSolverResultsToSkip;
    hkUint32 m_padding2[2];

    // src: PC_PDB_2019 0x1419de830
    // @f4-second-body 0x1419de830
    __forceinline void initShiftSolverResultsPointer(hkUint8 count)
    {
        m_numSolverResultsToSkip = count;
        hkpJacobianSchema::setType(reinterpret_cast<hkpJacobianSchema*>(this), hkpJacobianSchema::SCHEMA_TYPE_SHIFT_SOLVER_RESULTS_POINTER);
    }
};

extern "C" void __cdecl hkCalcMotorData(const hkpConstraintMotor* someMotor, const hkpConstraintMotorInput* input, hkpConstraintMotorOutput* output);

namespace NpJacobianBuilder
{
// src: PC_PDB_2019 0x1419d7b70
// @f4-second-body 0x1419d7b70
__forceinline void hkSkipSolverResults(int numSolverResultsToSkip, hkpConstraintQueryOut& out)
{
    hkpJacobianShiftSolverResultsPointerSchema* s = reinterpret_cast<hkpJacobianShiftSolverResultsPointerSchema*>(out.m_jacobianSchemas.val());
    s->initShiftSolverResultsPointer(static_cast<hkUint8>(numSolverResultsToSkip));
    out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema*>(s + 1);
}

}

// src: PC_PDB_2019 0x1419322e0
// @f4-second-body 0x1419322e0
__forceinline void hkInternalConstraintUtils_inlineCalcRelativeAngle(
    const hkVector4f& twistAxisAinWorld, const hkVector4f& twistAxisBinWorld,
    const hkVector4f& planeAxisAinWorld, const hkVector4f& planeAxisBinWorld,
    hkVector4f& axisOut, hkPadSpu<hkReal>& angleOut, hkPadSpu<hkReal>& tauMaxOut)
{
    hkVector4f twist_axis_ws;
    twist_axis_ws.setAdd(twistAxisBinWorld, twistAxisAinWorld);

    const hkSimdFloat32 twist_axis_ws_length3 = twist_axis_ws.length<3>();
    if (twist_axis_ws_length3 > hkSimdFloat32::fromFloat(1e-16f))
    {
        const hkSimdFloat32 tauMax = twist_axis_ws_length3 * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        tauMax.store<1>(reinterpret_cast<hkReal*>(&tauMaxOut));

        hkSimdFloat32 invF;
        invF.setReciprocal(twist_axis_ws_length3);
        twist_axis_ws.mul(invF);
    }
    else
    {
        tauMaxOut = hkReal(0);
        twist_axis_ws = twistAxisBinWorld;
    }

    hkRotationf m_ws_us;
    {
        hkVector4f& c0 = m_ws_us.getColumn(0);
        hkVector4f& c1 = m_ws_us.getColumn(1);
        hkVector4f& c2 = m_ws_us.getColumn(2);
        c0 = twist_axis_ws;
        c1.setCross(twist_axis_ws, planeAxisBinWorld);
        c2.setCross(c1, c0);
    }

    hkSimdFloat32 d1 = m_ws_us.getColumn<1>().dot<3>(planeAxisAinWorld);
    hkSimdFloat32 d2 = m_ws_us.getColumn<2>().dot<3>(planeAxisAinWorld);
    hkSimdFloat32 a = hkVector4Util::atan2(d1, d2);
    a.store<1>(reinterpret_cast<hkReal*>(&angleOut));
    axisOut = twist_axis_ws;
}

namespace hkJacobianBuilder
{
    // src: PC_PDB_2019 0x1419dde40
    // @f4-second-body 0x1419dde40
    __forceinline void buildAngularJacobian(const hkpVelocityAccumulator* bodyA, const hkpVelocityAccumulator* bodyB, const hkVector4f& directionOfConstraint, hkReal factor, hkp2AngJacobian* __restrict jac)
    {
        hkVector4f negDir;
        negDir.setNeg<4>(directionOfConstraint);
        hkVector4f a0;
        a0._setRotatedDir(bodyA->getCoreFromWorldMatrix(), directionOfConstraint);
        hkVector4f a1;
        a1._setRotatedDir(bodyB->getCoreFromWorldMatrix(), negDir);

        jac->m_angular[0] = a0;
        jac->m_angular[1] = a1;
        const hkSimdFloat32 diag = jac->getAngularDiag(*bodyA,*bodyB);
        hkSimdFloat32 invJacDiag;
        invJacDiag.setFromFloat(factor);
        invJacDiag.div(diag);
        jac->setEffMass(invJacDiag);
    }
}

namespace NpJacobianBuilder
{
// src: PC_PDB_2019 0x1419d7a40
// @f4-second-body 0x1419d7a40
__forceinline void _hk1dAngularVelocityMotorBeginJacobian(
    hkVector4fParameter directionOfConstraint, const hkpConstraintQueryIn& in,
    hkp2AngJacobian* __restrict jac, hkp1dBilateralConstraintStatus& statusOut)
{
    const hkpVelocityAccumulator* bodyB = in.m_bodyB;
    hkJacobianBuilder::buildAngularJacobian(in.m_bodyA, bodyB, directionOfConstraint, 1.0f, jac);
    statusOut.m_effMass = jac->getInvJacDiag();
}

// src: PC_PDB_2019 0x1419dd9f0
// @f4-second-body 0x1419dd9f0
__forceinline void _hk1dAngularVelocityMotorCommitJacobian(
    hkp1dConstraintMotorInfo& info, const hkpConstraintQueryIn& in,
    hkp2AngJacobian* __restrict jac, hkpConstraintQueryOut& out)
{
    const hkReal rhs = info.m_targetPosition * in.m_subStepInvDeltaTime;
    jac->setAngularRhs(rhs);
    hkpJacobian1dAngularMotorSchema* __restrict schema = reinterpret_cast<hkpJacobian1dAngularMotorSchema*>(out.m_jacobianSchemas.val());
    hkp1dMotorSolverInfo* __restrict solver = &schema->init1dAngularMotor();
    solver->m_maxImpulsePerSubstep = info.m_maxForce * in.m_microStepDeltaTime;
    solver->m_minImpulsePerSubstep = info.m_minForce * in.m_microStepDeltaTime;
    solver->m_velocity = info.m_targetVelocity;
    solver->m_tau = info.m_tau;
    solver->m_damping = info.m_damping;
    out.m_jacobianSchemas = hkAddByteOffset(reinterpret_cast<hkpJacobianSchema*>(schema), sizeof(hkpJacobian1dAngularMotorSchema));
}

// src: PC_PDB_2019 0x1419dca40
template <typename QueryIn>
void buildJacobianFromRagdollMotorAtom(
    const hkpRagdollMotorConstraintAtom& atom, const QueryIn& in,
    const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out);

template <>
void buildJacobianFromRagdollMotorAtom<hkpConstraintQueryIn>(
    const hkpRagdollMotorConstraintAtom& atom, const hkpConstraintQueryIn& in,
    const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
{
    if (atom.m_isEnabled)
    {
        hkBool* initialized = hkAddByteOffset(reinterpret_cast<hkBool*>(out.m_constraintRuntime.val()), atom.m_initializedOffset);
        hkReal* previousTargetAngles = hkAddByteOffset(reinterpret_cast<hkReal*>(out.m_constraintRuntime.val()), atom.m_previousTargetAnglesOffset);

        hkMatrix3f targetFrameW;
        hkMatrix3f_setMulMat3Mat3(&targetFrameW, in.m_transformB->getRotation(), atom.m_target_bRca);

        hkpConstraintMotorInput motorIn;
        motorIn.m_stepInfo = &in;

        int twistAxisIndex[3] = { 0, 1, 2 };
        int planeAxisIndex[3] = { 1, 0, 0 };

        for (int m = 0; m < 3; ++m)
        {
            hkpConstraintMotor* motorImage = atom.m_motors[m];
            if (motorImage)
            {
                const hkVector4f& twistAxisA = baseA.getColumn(twistAxisIndex[m]);
                const hkVector4f& planeAxisA = baseA.getColumn(planeAxisIndex[m]);
                hkVector4f axis;
                hkPadSpu<hkReal> currentAngle;
                hkPadSpu<hkReal> maxTau;
                hkInternalConstraintUtils_inlineCalcRelativeAngle(
                    twistAxisA, baseB.getColumn(twistAxisIndex[m]),
                    planeAxisA, baseB.getColumn(planeAxisIndex[m]),
                    axis, currentAngle, maxTau);

                hkPadSpu<hkReal> targetAngle;
                hkInternalConstraintUtils_inlineCalcRelativeAngle(
                    targetFrameW.getColumn(twistAxisIndex[m]), baseB.getColumn(twistAxisIndex[m]),
                    targetFrameW.getColumn(planeAxisIndex[m]), baseB.getColumn(planeAxisIndex[m]),
                    axis, targetAngle, maxTau);

                if (!initialized[m])
                {
                    previousTargetAngles[m] = currentAngle;
                    initialized[m] = true;
                }

                {
                    hkp2AngJacobian* __restrict jac = reinterpret_cast<hkp2AngJacobian*>(out.m_jacobianSchemas.val());
                    _hk1dAngularVelocityMotorBeginJacobian(axis, in, jac, motorIn);
                }
                hkpJacobian1dAngularMotorSchema* __restrict motorSchema = reinterpret_cast<hkpJacobian1dAngularMotorSchema*>(out.m_jacobianSchemas.val());
                hkpConstraintRuntime* runtime = out.m_constraintRuntime.val();
                hkpSolverResults* __restrict sr = reinterpret_cast<hkpSolverResults*>(runtime);
                motorSchema->m_motorIndex = m;
                motorIn.m_lastResults = sr[2 * m];
                motorIn.m_deltaTarget = targetAngle - previousTargetAngles[m];
                motorIn.m_positionError = previousTargetAngles[m] - currentAngle;
                hkpConstraintMotorOutput motorOut;
                hkCalcMotorData(motorImage, &motorIn, &motorOut);
                _hk1dAngularVelocityMotorCommitJacobian(motorOut, in, &motorSchema->m_jac, out);
                if (previousTargetAngles[m] != targetAngle)
                {
                    previousTargetAngles[m] = targetAngle;
                }
            }
            else
            {
                hkSkipSolverResults(2, out);
            }
        }
    }
    else
    {
        hkSkipSolverResults(6, out);
    }
}
}
}   // namespace f4m_1419dca40
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

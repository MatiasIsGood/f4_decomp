// src/f4staging/f4blk_1419d0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>

// @f4 0x1419dc0d0
namespace f4m_1419dc0d0 {
class hkpConstraintMotor;

// Results the solver wrote for one constraint row.
class hkpSolverResults
{
public:
    hkpSolverResults() : impulse(0.0f), solverData(0.0f) {}

    hkReal impulse;      // guess
    hkReal solverData;   // guess
};

class hkpConstraintQueryIn;

class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkUint8*> jacobians;
    hkPadSpu<hkUint8*> runtime;
};

// Field names below are guesses from how this function uses them.
struct hkpLinMotorConstraintAtom
{
    hkUint16 type;
    hkBool enabled;
    hkUint8 axis;
    hkInt16 initializedOffset;
    hkInt16 previousTargetPositionOffset;
    hkReal targetPosition;
    hkpConstraintMotor* motor;
};

// Type names MotorInput/MotorOutput are guesses (pdb locals motorIn/motorOut).
class MotorInput
{
public:
    hkReal fUnknown00;   // meaning unknown: written by the begin-Jacobian call
    const hkpConstraintQueryIn* queryIn;
    hkpSolverResults previousResults;
    hkReal targetChange;
    hkReal distanceToTarget;
};

class MotorOutput
{
public:
    hkUint64 uiUnknown00;   // meaning unknown
    hkUint64 uiUnknown08;   // meaning unknown
    hkUint64 uiUnknown10;   // meaning unknown
};

// Solver schema record that stands in for a disabled atom's result slot.
struct SkippedResultsSchema
{
    union
    {
        hkUint8 schemaType;
        hkReal value;   // meaning unknown
    };
    hkUint8 numResults;   // guess
    hkUint64 uiUnknown08;   // meaning unknown
};

extern "C" void hk1dLinearVelocityMotorBeginJacobian(const hkVector4f& direction, const hkVector4f& pivot,
                                          const hkpConstraintQueryIn& in, hkUint8* jac,
                                          MotorInput& motorIn);
extern "C" void hkCalcMotorData(const hkpConstraintMotor* motor, const MotorInput* motorIn,
                     MotorOutput* motorOut);
extern "C" void hk1dLinearVelocityMotorCommitJacobian(MotorOutput& motorOut, const hkpConstraintQueryIn& in,
                                           hkUint8* jac, hkpConstraintQueryOut& out);

inline void hkSkipSolverResults(hkpConstraintQueryOut& out)
{
    SkippedResultsSchema* schema = reinterpret_cast<SkippedResultsSchema*>(out.jacobians.val());
    schema->numResults = 2;
    schema->value += FLT_EPSILON;
    schema->schemaType = 3;
    out.jacobians = reinterpret_cast<hkUint8*>(schema + 1);
}

namespace NpJacobianBuilder
{
    // src: PC_PDB_2019 0x1419dc0d0
    template <class IN>
    void buildJacobianFromLinMotorAtom(const hkpLinMotorConstraintAtom* atom, const IN& in,
                                       const hkTransformf& baseA, const hkTransformf& baseB,
                                       hkpConstraintQueryOut& out)
    {
        if (!atom->enabled || !atom->motor)
        {
            hkSkipSolverResults(out);
            return;
        }
        hkpConstraintMotor* motor = atom->motor;

        hkUint8* runtime = out.runtime.val();
        hkBool* initialized = reinterpret_cast<hkBool*>(hkAddByteOffset(runtime, atom->initializedOffset));
        hkReal* previousTargetPosition =
            reinterpret_cast<hkReal*>(hkAddByteOffset(runtime, atom->previousTargetPositionOffset));
        if (!*initialized)
        {
            *previousTargetPosition = atom->targetPosition;
        }

        hkUint8* jac = out.jacobians.val();
        const hkVector4f& pivot = baseA.getTranslation();
        MotorInput motorIn;
        hk1dLinearVelocityMotorBeginJacobian(baseB.getColumn(atom->axis), pivot, in, jac, motorIn);

        hkpSolverResults sr = *reinterpret_cast<const hkpSolverResults*>(out.runtime.val());
        motorIn.queryIn = &in;
        motorIn.previousResults = sr;
        motorIn.targetChange = atom->targetPosition - *previousTargetPosition;

        hkVector4f pivotDiff;
        pivotDiff.setSub(pivot, baseB.getTranslation());
        motorIn.distanceToTarget =
            *previousTargetPosition - pivotDiff.dot<3>(baseB.getColumn(atom->axis)).getReal();

        MotorOutput motorOut;
        hkCalcMotorData(motor, &motorIn, &motorOut);
        hk1dLinearVelocityMotorCommitJacobian(motorOut, in, jac, out);

        if (atom->targetPosition != *previousTargetPosition || !*initialized)
        {
            *previousTargetPosition = atom->targetPosition;
            *initialized = true;
        }
    }

    template void buildJacobianFromLinMotorAtom<hkpConstraintQueryIn>(
        const hkpLinMotorConstraintAtom*, const hkpConstraintQueryIn&, const hkTransformf&, const hkTransformf&,
        hkpConstraintQueryOut&);
}
}   // namespace f4m_1419dc0d0

// @f4 0x1419dc4a0
namespace f4m_1419dc4a0 {
struct __declspec(align(16)) hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime, m_frameDeltaTime,
      m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps,
      m_maxConstraintViolationSqrd, m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
};
struct hkpVelocityAccumulator;
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau, m_damping;
  hkSimdFloat32 m_maxConstraintViolationSqrd;
};

struct hkpVelocityAccumulator {
  hkUint8 m_type, m_context;
  hkUint32 m_deactivationClass;
  float m_gravityFactor;
  hkVector4f m_linearVel, m_angularVel;
  hkVector4f m_invMasses;
  hkVector4f m_scratch0, m_scratch1, m_scratch2, m_scratch3;
  const hkMatrix3f &getCoreFromWorldMatrix() const {
    return *reinterpret_cast<const hkMatrix3f *>(&m_scratch0);
  }
};
struct hkpConstraintMotor;
struct hkpAngMotorConstraintAtom {
  unsigned short m_type;
  hkBool m_isEnabled;
  hkUint8 m_motorAxis;
  short m_initializedOffset, m_previousTargetAngleOffset, m_correspondingAngLimitSolverResultOffset;
  float m_targetAngle;
  hkpConstraintMotor *m_motor;
};
struct hkpSolverResults {
  float m_impulseApplied, m_internalSolverData;
  hkpSolverResults() : m_impulseApplied(0), m_internalSolverData(0) {}
};
struct hkp1dBilateralConstraintStatus {
  hkPadSpu<float> m_effMass;
};
struct hkpConstraintMotorInput : public hkp1dBilateralConstraintStatus {
  hkPadSpu<const hkpConstraintQueryStepInfo *> m_stepInfo;
  hkpSolverResults m_lastResults;
  hkPadSpu<float> m_deltaTarget, m_positionError;
};
struct hkp1dConstraintMotorInfo {
  hkPadSpu<float> m_targetPosition, m_targetVelocity, m_maxForce, m_minForce, m_tau, m_damping;
};
struct hkpConstraintMotorOutput : hkp1dConstraintMotorInfo {};
struct hkp2AngJacobian {
  hkVector4f m_angular[2];
};
struct hkp1dMotorSolverInfo {
  float m_maxImpulsePerSubstep, m_minImpulsePerSubstep, m_velocity, m_tau, m_damping;
};
struct hkpJacobianSchema {};
struct hkpJacobian1dAngularMotorSchema {
  hkp2AngJacobian m_jac;
  hkp1dMotorSolverInfo m_motorSolverInfo;
  hkUint32 m_motorIndex;
};
struct hkpConstraintRuntime;
struct hkpConstraintQueryOut {
  hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;
  hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;
  hkPadSpu<void *> m_constraintRuntimeInMainMemory;
};
extern "C" void hkCalcMotorData(const hkpConstraintMotor *, const hkpConstraintMotorInput *,
                                hkpConstraintMotorOutput *);
extern const hkUint8 DAT_142deff30[];

struct SchemaHeader {
  float m_taggedValue;
  hkUint8 m_numSolverResults;
};
static __forceinline void setSchemaType(char *schema, hkUint8 type) {
  SchemaHeader *header = reinterpret_cast<SchemaHeader *>(schema);
  header->m_taggedValue += FLT_EPSILON;
  *reinterpret_cast<hkUint8 *>(&header->m_taggedValue) = type;
}

static __forceinline void
beginAngularMotor(hkVector4fParameter axis, const hkpVelocityAccumulator &bodyA,
                  const hkpVelocityAccumulator &bodyB, hkp2AngJacobian *jac,
                  hkp1dBilateralConstraintStatus &motorIn, float virtualMassFactor) {

  hkVector4f angularA, angularB, negAxis;
  negAxis.setNeg<4>(axis);
  angularA._setRotatedDir(bodyA.getCoreFromWorldMatrix(), axis);
  angularB._setRotatedDir(bodyB.getCoreFromWorldMatrix(), negAxis);
  jac->m_angular[1] = angularB;
  hkVector4f massA, massB;
  massA.setMul(angularA, angularA);
  massA.mul(bodyA.m_invMasses);
  massB.setMul(angularB, angularB);
  massB.mul(bodyB.m_invMasses);
  massB.add(massA);
  hkSimdFloat32 denominator =
      massB.horizontalAdd<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  hkSimdFloat32 effMass = hkSimdFloat32::fromFloat(virtualMassFactor);
  effMass.div(denominator);
  angularA.setW(effMass);
  jac->m_angular[0] = angularA;
  motorIn.m_effMass = jac->m_angular[0](3);
}

static __forceinline void hk1dAngularVelocityMotorCommitJacobian(hkp1dConstraintMotorInfo &info,
                                                                 const hkpConstraintQueryIn &in,
                                                                 hkp2AngJacobian *__restrict jac,
                                                                 hkpConstraintQueryOut &out) {
  jac->m_angular[1](3) = info.m_targetPosition * in.m_subStepInvDeltaTime;
  char *schema = reinterpret_cast<char *>(out.m_jacobianSchemas.val());
  setSchemaType(schema, 15);
  hkpJacobian1dAngularMotorSchema *motor =
      reinterpret_cast<hkpJacobian1dAngularMotorSchema *>(schema);
  // The motor fields follow the two angular rows in the same slot.
  hkp1dMotorSolverInfo *__restrict solver = &motor->m_motorSolverInfo;
  solver->m_maxImpulsePerSubstep = info.m_maxForce * in.m_microStepDeltaTime;
  solver->m_minImpulsePerSubstep = info.m_minForce * in.m_microStepDeltaTime;
  solver->m_velocity = info.m_targetVelocity;
  solver->m_tau = info.m_tau;
  solver->m_damping = info.m_damping;
  out.m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(motor + 1);
}

namespace NpJacobianBuilder {
template <class Query>
void buildJacobianFromAngMotorAtom(const hkpAngMotorConstraintAtom &, const Query &,
                                   const hkRotationf &, const hkRotationf &,
                                   hkpConstraintQueryOut *);
template <>
// src: PC_PDB_2019 0x1419dc4a0
void buildJacobianFromAngMotorAtom<hkpConstraintQueryIn>(const hkpAngMotorConstraintAtom &atom,
                                                         const hkpConstraintQueryIn &in,
                                                         const hkRotationf &baseA,
                                                         const hkRotationf &baseB,
                                                         hkpConstraintQueryOut *out) {
  const hkpConstraintMotor *motorImage = atom.m_motor;
  if (!motorImage || !atom.m_isEnabled) {
    char *schema = reinterpret_cast<char *>(out->m_jacobianSchemas.val());
    reinterpret_cast<SchemaHeader *>(schema)->m_numSolverResults = 2;
    setSchemaType(schema, 3);
    out->m_jacobianSchemas = reinterpret_cast<hkpJacobianSchema *>(schema + 16);
    return;
  }
  hkpSolverResults *sr = reinterpret_cast<hkpSolverResults *>(out->m_constraintRuntime.val());
  hkBool &initialized = *hkAddByteOffset(reinterpret_cast<hkBool *>(sr), atom.m_initializedOffset);
  float &previousTargetAngle =
      *hkAddByteOffset(reinterpret_cast<float *>(sr), atom.m_previousTargetAngleOffset);
  const hkVector4f &ca =
      *hkAddByteOffset(&baseA.getColumn<0>(), DAT_142deff30[atom.m_motorAxis + 1]);
  const hkVector4f &la =
      *hkAddByteOffset(&baseB.getColumn<0>(), DAT_142deff30[atom.m_motorAxis + 2]);

  hkSimdFloat32 sinx = ca.dot<3>(la);
  hkVector4f cosCheck;
  cosCheck.setCross(la, baseB.getColumn(atom.m_motorAxis));
  hkSimdFloat32 cosx = ca.dot<3>(cosCheck);
  hkSimdFloat32 angle;
  angle.m_real = hkMath::quadAtan2(sinx.m_real, cosx.m_real);

  // Unwrap the angle relative to the previous limit result.
  if (atom.m_correspondingAngLimitSolverResultOffset) {
    float lastAngle =
        hkAddByteOffset(sr, atom.m_correspondingAngLimitSolverResultOffset)->m_internalSolverData *
        -1.0f;
    hkSimdFloat32 turns;
    hkVector4UtilImpl<float>::toRange(angle - hkSimdFloat32::fromFloat(lastAngle),
                                      hkSimdFloat32::getConstant<HK_QUADREAL_PI>(),
                                      hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>(), turns);
    angle.subMul(turns, hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>());
  }
  float computedAngle;
  angle.store<1>(&computedAngle);
  if (!initialized)
    previousTargetAngle = computedAngle;

  // The runtime owns the previous results. The new Jacobian occupies the output stream.
  hkpConstraintMotorOutput motorOut;
  hkpConstraintMotorInput motorIn;
  {
    const hkpVelocityAccumulator &bodyA = *in.m_bodyA.val();
    const hkpVelocityAccumulator &bodyB = *in.m_bodyB.val();
    float virtualMassFactor = 1.0f;
    hkp2AngJacobian *__restrict jac =
        reinterpret_cast<hkp2AngJacobian *>(out->m_jacobianSchemas.val());
    const hkVector4f &axis = baseA.getColumn(atom.m_motorAxis);
    beginAngularMotor(axis, bodyA, bodyB, jac, motorIn, virtualMassFactor);
    motorIn.m_stepInfo = &in;
    const hkpSolverResults *__restrict lastResults = sr;
    motorIn.m_lastResults = *lastResults;
    motorIn.m_deltaTarget = atom.m_targetAngle - previousTargetAngle;
    motorIn.m_positionError = previousTargetAngle - computedAngle;
    hkCalcMotorData(motorImage, &motorIn, &motorOut);
    hk1dAngularVelocityMotorCommitJacobian(motorOut, in, jac, *out);
  }
  if (atom.m_targetAngle != previousTargetAngle || !initialized) {
    previousTargetAngle = atom.m_targetAngle;
    initialized = true;
  }
}
} // namespace NpJacobianBuilder
}   // namespace f4m_1419dc4a0

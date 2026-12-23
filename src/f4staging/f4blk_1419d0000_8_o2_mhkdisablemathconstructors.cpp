// src/f4staging/f4blk_1419d0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419d87e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419d87e0 {
// src: PC_PDB_2019 0x1419d87e0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const unsigned char DAT_142deff30[]; // perp-zero-axis table

struct hkp2dAngConstraintAtom { unsigned char m_info[4]; };
struct hkpConstraintQueryIn { unsigned char m_info[1]; };
struct hkpConstraintQueryOut { unsigned char m_info[1]; };

struct hkp1dAngularBilateralConstraintInfo {
    hkVector4f m_atom0;
    hkVector4f m_atom1;
    hkVector4f m_atom2;
};

extern "C" void FUN_1419e8440(hkp1dAngularBilateralConstraintInfo&, const hkpConstraintQueryIn&, const hkpConstraintQueryOut&);

struct NpJacobianBuilder { static void buildJacobianFrom2dAngAtom(const hkp2dAngConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out); };
void NpJacobianBuilder::buildJacobianFrom2dAngAtom(const hkp2dAngConstraintAtom& atom, const hkpConstraintQueryIn& in, const hkTransformf& baseA, const hkTransformf& baseB, hkpConstraintQueryOut& out)
{
	hkp1dAngularBilateralConstraintInfo bp;
	int perpZeroAxisB1 = DAT_142deff30[atom.m_info[2] + 1];
	int perpZeroAxisB2 = DAT_142deff30[atom.m_info[2] + 2];
	bp.m_atom0 = baseA.getColumn(atom.m_info[2]);
	bp.m_atom2 = *((const hkVector4f*)((const unsigned char*)&baseB + perpZeroAxisB1));
	bp.m_atom1 = *((const hkVector4f*)((const unsigned char*)&baseB + perpZeroAxisB2));
	FUN_1419e8440(bp, in, out);
	bp.m_atom2 = *((const hkVector4f*)((const unsigned char*)&baseB + perpZeroAxisB2));
	hkVector4f tempneg;
	const hkVector4f& srcv = *((const hkVector4f*)((const unsigned char*)&baseB + perpZeroAxisB1));
	tempneg.setNeg<4>(srcv);
	bp.m_atom1 = tempneg;
	FUN_1419e8440(bp, in, out);
}
}   // namespace f4m_1419d87e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419d8a00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419d8a00 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkp3dAngConstraintAtom
{
    hkUint16 m_type;                         // 0x00
};

struct hknpSolverVelocityInfo
{
    hkUint64 unk00;                          // 0x00
    hkVector4f unk10;                        // 0x10
    hkVector4f unk20;                        // 0x20
    hkVector4f unk30;                        // 0x30
    hkRotationf m_coreFromWorld;             // 0x40
    hkVector4f m_angularVelocity;            // 0x70
    hkVector4f m_invInertia;                 // 0x80

    const hkRotationf& getCoreFromWorldMatrix() const { return m_coreFromWorld; }
};

struct NpJacobianBuildInput
{
    hkUint64 unk00;                          // 0x00
    hkPadSpu<hkFloat32> m_invDt;             // 0x08
    hkFloat32 unk0c;                         // 0x0c
    hkUint64 unk10;                          // 0x10
    hkUint64 unk18;                          // 0x18
    hkUint32 unk20;                          // 0x20
    hkUint32 m_velocityIds;                  // 0x24
    hkUint64 unk28;                          // 0x28
    const hknpSolverVelocityInfo* m_velA;    // 0x30
    const hknpSolverVelocityInfo* m_velB;    // 0x38
    hkUint64 unk40;                          // 0x40
    hkUint64 unk48;                          // 0x48
    hkPadSpu<hkFloat32> m_erp;               // 0x50
};

struct NpJacobianHeader
{
    union
    {
        hkFloat32 m_value;                   // 0x00
        hkUint8 m_type;                      // 0x00
    };
};

struct NpStableAngularSchema3d
{
    hkVector4f m_data;                       // 0x00
    hkQuaternionf m_pivotA;                  // 0x10
    hkQuaternionf m_pivotB;                  // 0x20
    hkVector4f m_angVelA;                    // 0x30
    hkVector4f m_angVelB;                    // 0x40
    hkVector4f m_invInertiaA;                // 0x50
    hkVector4f m_invInertiaB;                // 0x60
};

struct NpJacobianWriter
{
    NpStableAngularSchema3d* m_schema;       // 0x00
};

struct NpJacobianBuilder
{
    static void buildJacobianFrom3dAngularAtom(const hkp3dAngConstraintAtom& atom, const NpJacobianBuildInput& in,
                                               const hkRotationf& baseA, const hkRotationf& baseB,
                                               hkVector4fParameter vLocalArmA, hkVector4fParameter vLocalArmB,
                                               hkSimdFloat32Parameter maxAngularImpulse,
                                               hkSimdFloat32Parameter maxLinearImpulse, NpJacobianWriter& out);
};

static __forceinline void setData(NpStableAngularSchema3d* schema, hkSimdFloat32Parameter tau,
                                  hkSimdFloat32Parameter maxImpulse)
{
    hkVector4f data;
    data.m_quad = _mm_movelh_ps(_mm_unpacklo_ps(hkVector4f::getZero().m_quad, tau.m_real),
                                _mm_unpacklo_ps(maxImpulse.m_real, hkVector4f::getZero().m_quad));
    schema->m_data = data;
}

// Q14: stand-in copy of the SDK's rotation-to-quaternion conversion with the trace summed from the second diagonal
// element first; the SDK form allocates the first two diagonal loads in swapped registers for the first quaternion
static __forceinline void setFromRotationSwapped(const hkRotationf& r, hkVector4f& vec)
{
    const hkFloat32 trace = r(1,1) + r(0,0) + r(2,2);
    const hkFloat32 half = hkFloat32(0.5f);
    __declspec(align(16)) hkFloat32 v[4];
    if( trace > hkFloat32(0) )
    {
        hkFloat32 s = hkMath::sqrt( trace + hkFloat32(1) );
        hkFloat32 t = half / s;
        v[0] = (r(2,1)-r(1,2)) * t;
        v[1] = (r(0,2)-r(2,0)) * t;
        v[2] = (r(1,0)-r(0,1)) * t;
        v[3] = half * s;
    }
    else
    {
        const int next[] = {1,2,0};
        int i=0;
        if(r(1,1) > r(0,0)) i=1;
        if(r(2,2) > r(i,i)) i=2;
        int j = next[i];
        int k = next[j];
        hkFloat32 s = hkMath::sqrt(r(i,i) - (r(j,j)+r(k,k)) + hkFloat32(1));
        hkFloat32 t = half / s;
        v[i] = half * s;
        v[3] = (r(k,j)-r(j,k)) * t;
        v[j] = (r(j,i)+r(i,j)) * t;
        v[k] = (r(k,i)+r(i,k)) * t;
    }
    vec.load<4>(v);
}

// src: PC_PDB_2019 0x1419d8a00
void NpJacobianBuilder::buildJacobianFrom3dAngularAtom(const hkp3dAngConstraintAtom& atom, const NpJacobianBuildInput& in,
                                                       const hkRotationf& baseA, const hkRotationf& baseB,
                                                       hkVector4fParameter vLocalArmA, hkVector4fParameter vLocalArmB,
                                                       hkSimdFloat32Parameter maxAngularImpulse,
                                                       hkSimdFloat32Parameter maxLinearImpulse, NpJacobianWriter& out)
{
    const hknpSolverVelocityInfo* velA = in.m_velA;
    const hknpSolverVelocityInfo* velB = in.m_velB;
    // Q14: restrict-qualified schema pointer
    NpStableAngularSchema3d* __restrict schema = out.m_schema;

    const hkRotationf& worldToCoreA = velA->getCoreFromWorldMatrix();
    const hkRotationf& worldToCoreB = velB->getCoreFromWorldMatrix();

    hkRotationf pivotLocalRotA; pivotLocalRotA.setMul(worldToCoreA, baseA);
    hkRotationf pivotLocalRotB; pivotLocalRotB.setMul(worldToCoreB, baseB);

    hkQuaternionf qPivA; setFromRotationSwapped(pivotLocalRotA, qPivA.m_vec); qPivA.normalize<HK_ACC_MID,HK_SQRT_IGNORE>();
    hkQuaternionf qPivB; qPivB.setAndNormalize(pivotLocalRotB);

    schema->m_pivotA = qPivA;
    schema->m_pivotB = qPivB;

    const hkSimdFloat32 invDt = hkSimdFloat32::fromFloat(in.m_invDt.val());
    const hkSimdFloat32 erp = hkSimdFloat32::fromFloat(in.m_erp.val());
    setData(schema, erp * invDt, maxAngularImpulse);
    schema->m_angVelA = velA->m_angularVelocity;
    // Q14: the velocity ids go into the w lane as a plain 32-bit store
    schema->m_angVelA.m_quad.m128_u32[3] = in.m_velocityIds;
    schema->m_angVelB = velB->m_angularVelocity;
    schema->m_invInertiaA = velA->m_invInertia;
    schema->m_invInertiaB = velB->m_invInertia;
    NpJacobianHeader* header = reinterpret_cast<NpJacobianHeader*>(schema);
    header->m_value += 1.192092896e-07f;
    out.m_schema = schema + 1;
    header->m_type = 0x21;
}
}   // namespace f4m_1419d8a00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419d8e80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419d8e80 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkpAngLimitConstraintAtom {
  unsigned short m_type;
  unsigned char m_isEnabled, m_limitAxis;
  float m_minAngle, m_maxAngle, m_angularLimitsTauFactor;
};
struct hkpConstraintQueryStepInfo {
  hkPadSpu<float> m_subStepDeltaTime, m_microStepDeltaTime, m_subStepInvDeltaTime, m_frameDeltaTime,
      m_frameInvDeltaTime, m_invNumSteps, m_invNumStepsTimesMicroSteps, m_maxConstraintViolationSqrd,
      m_rhsFactor, m_virtMassFactor, m_frictionRhsFactor;
  int stepPadding;
};
struct hkpVelocityAccumulator;
struct hkpConstraintQueryIn : hkpConstraintQueryStepInfo {
  hkPadSpu<const hkpVelocityAccumulator *> m_bodyA, m_bodyB;
  hkPadSpu<const hkTransformf *> m_transformA, m_transformB;
  hkPadSpu<float> m_tau;
};

struct AngularLimitInfo {
  hkVector4f axis;
  float minAngle, maxAngle, angle, tau;
};
struct hkpSolverResults {
  float impulseApplied, internalSolverData;
};
struct hkpConstraintQueryOut {
  void *m_jacobianSchemas;
  hkpSolverResults *m_constraintRuntime;
};
extern const unsigned char DAT_142deff30[];

namespace NpJacobianBuilder {
// src: PC_PDB_2019 0x1419d8e80
hkResult buildJacobianFromAngLimitAtom(const hkpAngLimitConstraintAtom &atom,
                                       const hkpConstraintQueryIn &in, const hkRotationf &baseA,
                                       const hkRotationf &baseB, AngularLimitInfo &ali,
                                       hkpConstraintQueryOut *out) {
  if (atom.m_isEnabled) {
    const int axis = atom.m_limitAxis;
    const int perpZeroAxis1 = DAT_142deff30[atom.m_limitAxis + 1];
    const int perpZeroAxis2 = DAT_142deff30[atom.m_limitAxis + 2];
    ali.tau = atom.m_angularLimitsTauFactor * in.m_tau;
    ali.axis = baseA.getColumn(axis);

    const hkVector4f zeroErrorAxisAinW = *hkAddByteOffsetConst(&baseA.getColumn(0), perpZeroAxis1);
    const hkVector4f negZeroErrorAxisBinW = *hkAddByteOffsetConst(&baseB.getColumn(0), perpZeroAxis2);
    const hkVector4f constraintDofInB = baseB.getColumn(axis);
    ali.minAngle = atom.m_minAngle;
    ali.maxAngle = atom.m_maxAngle;

    const hkSimdFloat32 sinAngle = zeroErrorAxisAinW.dot<3>(negZeroErrorAxisBinW);

    // Form the cross product in cyclic component order for the cosine projection.
    hkVector4f rotatedB;
    rotatedB.setPermutation<hkVectorPermutation::YZXW>(negZeroErrorAxisBinW);
    hkVector4f subtrahend;
    subtrahend.setMul(rotatedB, constraintDofInB);
    hkVector4f rotatedDof;
    rotatedDof.setPermutation<hkVectorPermutation::YZXW>(constraintDofInB);
    hkVector4f difference;
    difference.setMul(rotatedDof, negZeroErrorAxisBinW);
    difference.sub(subtrahend);
    hkVector4f cosCheck;
    cosCheck.setPermutation<hkVectorPermutation::YZXW>(difference);
    const hkSimdFloat32 cosx = cosCheck.dot<3>(zeroErrorAxisAinW);
    hkSimdFloat32 ca = hkVector4UtilImpl<float>::atan2(sinAngle, cosx);

    // Choose the equivalent angle nearest the last solver angle.
    const float la = -1.0f * out->m_constraintRuntime->internalSolverData;
    const hkSimdFloat32 lastAngle = hkSimdFloat32::fromFloat(la);
    const hkSimdFloat32 turn = hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>();
    const hkSimdFloat32 pi = hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
    hkSimdFloat32 revolutions;
    hkVector4UtilImpl<float>::toRange(ca - lastAngle, pi, turn, revolutions);
    ali.angle = (ca - revolutions * turn).getReal();
    return HK_SUCCESS;
  }
  return HK_FAILURE;
}
} // namespace NpJacobianBuilder
}   // namespace f4m_1419d8e80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

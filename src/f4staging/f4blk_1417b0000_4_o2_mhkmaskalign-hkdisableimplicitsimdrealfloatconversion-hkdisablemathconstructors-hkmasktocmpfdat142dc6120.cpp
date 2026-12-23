// src/f4staging/f4blk_1417b0000_4_o2_mhkmaskalign-hkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors-hkmasktocmpfdat142dc6120.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dc6120
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417b4ac0
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417b4ac0 {
#define g_vectorfConstants DAT_143828450
#define HK_MASKTOCMP_F DAT_142dc6120
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpManifoldCollisionCache;
struct hknpContactJacobianTypes {
    struct HeaderData {
        hkUint32 m_solverVelIdA, m_solverVelIdB, m_bodyIdA, m_bodyIdB;
        hkUint32 m_shapeKeyA, m_shapeKeyB;
        hkUint8 m_cellIndexA, m_cellIndexB, m_manifoldType, m_isLinkFlipped;
        hkUint8 m_numContactPoints, m_frictionEnabled, m_fractionOfClippedImpulseToApply, m_padding;
        hkUint32 m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache *m_collisionCacheInMainMemory;
    };
    template <int N>
    struct __declspec(align(16)) ContactPointData {
        hkHalf m_angular[N][8];
        float m_effectiveMass[N], m_rhs[N];
    };
};
template <int N>
struct hknpMxContactJacobianBase {
    hknpContactJacobianTypes::HeaderData m_manifoldData[N];
    hkUint8 m_disableNegImpulseClip, m_useIncreasedIterations, m_maxNumContactPoints,
        m_executeLastIterationOnly;
    float m_maxImpulsePerStep[N];
    __declspec(align(16)) float m_massChangerData[N];
    hkVector4f m_linear0[N];
    hknpContactJacobianTypes::ContactPointData<N> m_contactPointData[4];

    void unpackContactPointAngular(int contactPointIdx, hkVector4f &angularA, hkVector4f &angularB) const {
        const hkHalf *packed = m_contactPointData[contactPointIdx].m_angular[0];
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(packed, &angularA, &angularB);
    }
};
struct hknpContactSolverTemp {
    float m_impulseApplied[4][1];
};
template <int N, int DynamicB>
struct VelocitiesForContactPoints {
    const hknpMxContactJacobianBase<N> *m_jac;
    int m_jacobianId;
    hknpContactSolverTemp *m_temps;
    hkMxVector<N> m_linear0, m_linearVelocityA, m_angularVelocityA, m_invInertiaA;
    hkMxVector<N> m_linearVelocityB, m_angularVelocityB, m_invInertiaB;
    hkSimdFloat32 m_sumImpulses, m_sumImpulsesUnclipped;

    __forceinline hkSimdFloat32 getLinearDv0ForBatch(int contactPointIdx, hkVector4f &angularA, hkVector4f &angularB) const {
        hkMxVector<N> angularJacA, angularJacB, relativeLinear, spinA, spinB, linear;
        m_jac->unpackContactPointAngular(contactPointIdx, angularA, angularB);
        angularJacA.setVector<0>(angularA);
        angularJacB.setVector<0>(angularB);
        relativeLinear.setSub(m_linearVelocityA, m_linearVelocityB);
        spinB.setMul(angularJacB, m_angularVelocityB);
        spinA.setMul(angularJacA, m_angularVelocityA);
        spinA.add(spinB);
        linear = m_linear0;
        linear.mul(relativeLinear);
        spinA.add(linear);
        hkVector4f relative = spinA.getVector<0>();
        return relative.horizontalAdd<3>();
    }
    __forceinline void clipImpulse(hkSimdFloat32 &impulse) {
        const hknpMxContactJacobianBase<N> *jac = m_jac;
        hkSimdFloat32 sum = m_sumImpulsesUnclipped;
        sum.add(impulse);
        m_sumImpulsesUnclipped = sum;
        hkSimdFloat32 threshold;
        threshold.load<1>(jac->m_maxImpulsePerStep);
        hkVector4fComparison clipped = impulse.greater(threshold);
        if (clipped.anyIsSet()) {
            hkSimdFloat32 fraction =
                hkSimdFloat32::fromInt32(jac->m_manifoldData[0].m_fractionOfClippedImpulseToApply) *
                hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
            impulse.setSelect(clipped, fraction * threshold, impulse);
        }
        m_sumImpulses.add(impulse);
    }
    __forceinline void applyImpulseBatch(const hkVector4f &angularA, const hkVector4f &angularB, hkSimdFloat32 impulse) {
        hkMxRealf<N> applied;
        applied.setBroadcast(impulse);
        hkMxVector<N> a, b, massA, massB, jacA, jacB, linearA, linearB, spinA, spinB;
        jacA.setVector<0>(angularA);
        jacB.setVector<0>(angularB);
        a.setMul(applied, m_invInertiaA);
        b.setMul(applied, m_invInertiaB);
        massA.setScalarBroadcast<3>(a);
        massB.setScalarBroadcast<3>(b);
        linearA.setMul(massA, m_linear0);
        linearB.setMul(massB, m_linear0);
        spinA.setMul(a, jacA);
        spinB.setMul(b, jacB);
        m_linearVelocityA.add(linearA);
        m_linearVelocityB.sub(linearB);
        m_angularVelocityA.add(spinA);
        m_angularVelocityB.add(spinB);
    }
    template <int Filter, int Track>
    void calculateAndApplyNormalForces(int contactPointIdx, const hkVector4fComparison *__restrict filter,
                                       hkVector4f *__restrict maxDv);
};

// src: PC_PDB_2019 0x1417b4ac0
template <>
template <>
void VelocitiesForContactPoints<1, 1>::calculateAndApplyNormalForces<1, 1>(
    int contactPointIdx, const hkVector4fComparison *__restrict filter, hkVector4f *__restrict maxDv) {
    hkVector4f angularA, angularB;
    hkSimdFloat32 rhs, impulseApplied, maxcheck;
    hkSimdFloat32 dv = getLinearDv0ForBatch(contactPointIdx, angularA, angularB);
    rhs.load<1>(m_jac->m_contactPointData[contactPointIdx].m_rhs);
    rhs.sub(dv);
    impulseApplied.load<1>(m_temps->m_impulseApplied[contactPointIdx]);
    maxcheck.setMax(rhs, impulseApplied);
    if (maxcheck.isGreaterZero()) {
        hkVector4f dv;
        dv.setAll(rhs);
        maxDv->setMax(*maxDv, dv);
        hkVector4fComparison disableClip;
        disableClip.set(static_cast<hkVector4ComparisonMask::Mask>(-m_jac->m_disableNegImpulseClip & 15));
        hkSimdFloat32 lower, effMass, impulse;
        lower.setSelect(disableClip, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), -impulseApplied);
        effMass.load<1>(m_jac->m_contactPointData[contactPointIdx].m_effectiveMass);
        impulse.setMax(lower, effMass * rhs);
        clipImpulse(impulse);
        applyImpulseBatch(angularA, angularB, impulse);
        (impulseApplied + impulse).store<1>(m_temps->m_impulseApplied[contactPointIdx]);
    }
}
}   // namespace f4m_1417b4ac0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")

// src/f4staging/f4blk_141990000_8_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"

// @f4 0x1419982e0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace f4m_1419982e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

class hknpManifoldCollisionCache;

namespace hknpContactJacobianTypes
{
    struct HeaderData
    {
        unsigned int m_solverVelIdA;
        unsigned int m_solverVelIdB;
        unsigned int m_bodyIdA;
        unsigned int m_bodyIdB;
        unsigned int m_shapeKeyA;
        unsigned int m_shapeKeyB;
        unsigned char m_cellIndexA;
        unsigned char m_cellIndexB;
        unsigned char m_manifoldType;
        unsigned char m_isLinkFlipped;
        unsigned char m_numContactPoints;
        unsigned char m_frictionEnabled;
        unsigned char m_fractionOfClippedImpulseToApply;
        unsigned int m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    };

    template <int M>
    struct __declspec(align(16)) ContactPointData
    {
        hkHalf m_angular[M][8];
        float m_effectiveMass[M];
        float m_rhs[M];
    };
}

template <int M>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[M];
    unsigned char m_disableNegImpulseClip;
    unsigned char m_useIncreasedIterations;
    unsigned char m_maxNumContactPoints;
    unsigned char m_executeLastIterationOnly;
    float m_maxImpulsePerStep[M];
    __declspec(align(16)) float m_massChangerData[M];
    hkVector4f m_linear0[M];
    hknpContactJacobianTypes::ContactPointData<M> m_contactPointData[4];
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
};

struct hkcdManifold4
{
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    __declspec(align(16)) float m_distances[4];
    hkVector4f m_positions[4];
};

namespace hknpMxContactJacobianUtil
{
    void calculateContactPointsPosition(const hknpSolverInfo& solverInfo,
        const hknpMxContactJacobianBase<1>* mxJac, const hknpMotion& motionA,
        const hknpMotion& motionB, hkcdManifold4* __restrict manifoldOut);
}

// src: PC_PDB_2019 0x1419982e0
void hknpMxContactJacobianUtil::calculateContactPointsPosition(
    const hknpSolverInfo& solverInfo, const hknpMxContactJacobianBase<1>* mxJac,
    const hknpMotion& motionA, const hknpMotion& motionB, hkcdManifold4* __restrict manifoldOut)
{
    typedef hknpContactJacobianTypes::ContactPointData<1> ContactPointData;
    const int numContactPoints = mxJac->m_manifoldData[0].m_numContactPoints;
    int indexOfSmallerBody = 1;
    manifoldOut->m_numPoints = numContactPoints;

    hkMxVectorf<2> squaredAngularJacobian;
    squaredAngularJacobian.setZero();
    for (int point = 0; point < numContactPoints; ++point)
    {
        hkMxVectorf<2> angularJacobian;
        angularJacobian.loadUnpack<4 * sizeof(hkHalf), 4, HK_IO_NATIVE_ALIGNED>(
            mxJac->m_contactPointData[point].m_angular[0]);
        squaredAngularJacobian.addMul(angularJacobian, angularJacobian);
    }

    const hkVector4f normal = mxJac->m_linear0[0];
    hkSimdFloat32 contactPointMinusComA_DotNormal;
    contactPointMinusComA_DotNormal.setFromFloat(
        mxJac->m_manifoldData[0].m_contactPointMinusComA_DotNormal);
    hkVector4f angularLengths;
    squaredAngularJacobian.horizontalAdd<3>(angularLengths);
    if (angularLengths.getComponent<0>() < angularLengths.getComponent<1>())
        indexOfSmallerBody = 0;
    manifoldOut->m_normal = normal;

    const hknpMotion& motion = indexOfSmallerBody == 1 ? motionB : motionA;
    hkVector4f comMinusComA;
    comMinusComA.setSub(motion.m_centerOfMassAndMassFactor, motionA.m_centerOfMassAndMassFactor);
    const hkSimdFloat32 contactPointMinusCom_DotNormal =
        contactPointMinusComA_DotNormal - comMinusComA.dot<3>(normal);
    hkVector4f shift;
    shift.setAddMul(motion.m_centerOfMassAndMassFactor, normal, contactPointMinusCom_DotNormal);

    hkMxVectorf<4> allAngJac;
    if (indexOfSmallerBody == 0)
        hkMxVectorUtil::gatherUnpackFirst<4, sizeof(ContactPointData)>(
            mxJac->m_contactPointData[0].m_angular[0], allAngJac);
    else
        hkMxVectorUtil::gatherUnpackSecond<4, sizeof(ContactPointData)>(
            mxJac->m_contactPointData[0].m_angular[0], allAngJac);

    hkMxQuaternionf<4> rotation;
    rotation.gather<0>(&motion.m_orientation);
    hkMxVectorf<4> allAngJacWs;
    allAngJacWs.setRotatedDir(rotation, allAngJac);

    hkVector4f sign;
    sign.m_quad = g_vectorfConstants[HK_QUADREAL_0 - indexOfSmallerBody];
    hkVector4f signedNormal;
    signedNormal.setFlipSign(normal, sign);
    hkMxSinglef<4> mxNormal;
    mxNormal.setVector(signedNormal);
    hkMxSinglef<4> mxShift;
    mxShift.setVector(shift);
    hkMxVectorf<4> positions;
    positions.setCross(mxNormal, allAngJacWs);
    positions.setAdd(positions, mxShift);
    positions.store<sizeof(hkVector4f), 4, HK_IO_SIMD_ALIGNED>(
        manifoldOut->m_positions[0].m_quad.m128_f32);

    hkSimdFloat32 dampDivTau;
    dampDivTau.setFromFloat(solverInfo.m_dampDivTau);
    hkSimdFloat32 rhsFactorInv;
    rhsFactorInv.setZero();
    rhsFactorInv = rhsFactorInv - dampDivTau * solverInfo.m_subStepDeltaTime;

    hkVector4f rhs;
    rhs.set(mxJac->m_contactPointData[0].m_rhs[0], mxJac->m_contactPointData[1].m_rhs[0],
        mxJac->m_contactPointData[2].m_rhs[0], mxJac->m_contactPointData[3].m_rhs[0]);
    hkVector4f distances;
    distances.setMul(rhsFactorInv, rhs);
    distances.store<4, HK_IO_SIMD_ALIGNED>(manifoldOut->m_distances);
}
}   // namespace f4m_1419982e0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

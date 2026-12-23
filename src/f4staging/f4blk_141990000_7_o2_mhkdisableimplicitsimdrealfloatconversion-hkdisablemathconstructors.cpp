// src/f4staging/f4blk_141990000_7_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141997e10
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace f4m_141997e10 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

class hknpManifoldCollisionCache;

// Handle of a body in the physics world (hkHandle<unsigned int, 2147483647, ...>).
struct hknpBodyId
{
    unsigned int m_value;
};

namespace hknpContactJacobianTypes
{
    // Per-manifold header of a contact jacobian.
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
        unsigned char m_padding[1];
        unsigned int m_enabledModifiers;
        float m_contactPointMinusComA_DotNormal;
        hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
    };

    // One contact point: eight halves of angular jacobian for each body, the
    // effective mass and the right hand side.
    template <int M>
    struct __declspec(align(16)) ContactPointData
    {
        hkHalf m_angular[M][8];
        float m_effectiveMass[M];
        float m_rhs[M];
    };
}

// Friction part of a manifold: angular and linear jacobian halves of the two
// friction directions, plus the friction impulse and mass data.
struct hknpContactFrictionJacobian
{
    float m_frictionEffMass[3];
    float m_frictionRadius[1];
    float m_frictionRhs[3];
    float m_maxFrictionImpulse[1];
    hkHalf m_deltaFictionRhs[3];
    hkHalf m_padding;
    __declspec(align(16)) hkHalf m_friction01Lin0[8];
    hkHalf m_friction0Ang01[8];
    hkHalf m_friction1Ang01[8];
    hkHalf m_frictionAngularAng01[8];
};

// Contact jacobian of a manifold of M contact points.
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
    hknpContactFrictionJacobian m_friction[M];
};

namespace hknpMxContactJacobianUtil
{
    void scaleAngularPart(hknpMxContactJacobianBase<1>* mxJac, int mxId, hknpBodyId bodyId,
        const hkVector4f& scale, float frictionScale);
}

// Scales the angular jacobian of contact point mxId of a one point manifold, and
// the friction jacobian of the same point, by the friction scale. The angular
// jacobian halves of the body the point is written for (bodyB, else bodyA) are
// scaled, the other body's halves are stored back unscaled.
// src: PC_PDB_2019 0x141997e10
void hknpMxContactJacobianUtil::scaleAngularPart(hknpMxContactJacobianBase<1>* mxJac, int mxId,
    hknpBodyId bodyId, const hkVector4f& scale, float frictionScale)
{
    hkMxVectorf<4> angA;
    hkMxVectorf<4> angB;
    hkMxRealf<4> scaleAng;
    hknpContactFrictionJacobian* fj;
    hkSimdFloat32 fs;
    hkVector4f ang0;
    hkVector4f ang1;
    hkVector4f ang2;
    hkHalf* angularOut;
    hkMxHalf8<4> packedAngular;
    int offset = 0;
    hkMxVectorf<4>* ang = &angA;
    if (mxJac->m_manifoldData[mxId].m_bodyIdB == bodyId.m_value)
    {
        offset = 4;
        ang = &angB;
    }

    // Unpack the eight halves of each of the four contact points into the two
    // bodies' angular jacobians.
    angularOut = mxJac->m_contactPointData[0].m_angular[mxId];
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(
        angularOut + 0, &angA.m_vec.v[0], &angB.m_vec.v[0]);
    angularOut = mxJac->m_contactPointData[0].m_angular[mxId];
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(
        angularOut + 16, &angA.m_vec.v[1], &angB.m_vec.v[1]);
    angularOut = mxJac->m_contactPointData[0].m_angular[mxId];
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(
        angularOut + 32, &angA.m_vec.v[2], &angB.m_vec.v[2]);
    angularOut = mxJac->m_contactPointData[0].m_angular[mxId];
    hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(
        angularOut + 48, &angA.m_vec.v[3], &angB.m_vec.v[3]);

    // Scale every row of the jacobian of the body the point is stored for.
    scaleAng.setBroadcast(scale);
    ang->mul(scaleAng);

    // Pack both bodies' rows back into the eight halves per contact point.
    angularOut = mxJac->m_contactPointData[0].m_angular[mxId];
    packedAngular.pack(angA, angB);
    packedAngular.scatter<sizeof(hknpContactJacobianTypes::ContactPointData<1>)>(angularOut);

    // Scale the two friction directions' angular jacobians as well.
    fj = &mxJac->m_friction[mxId];
    ang2.load<4, HK_IO_SIMD_ALIGNED>(&fj->m_frictionAngularAng01[offset]);
    ang0.load<4, HK_IO_SIMD_ALIGNED>(&fj->m_friction0Ang01[offset]);
    ang1.load<4, HK_IO_SIMD_ALIGNED>(&fj->m_friction1Ang01[offset]);
    fs.setFromFloat(frictionScale);
    ang2.mul(fs);
    ang1.mul(fs);
    ang0.mul(fs);
    ang2.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(&fj->m_frictionAngularAng01[offset]);
    ang0.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(&fj->m_friction0Ang01[offset]);
    ang1.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(&fj->m_friction1Ang01[offset]);
}
}   // namespace f4m_141997e10
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

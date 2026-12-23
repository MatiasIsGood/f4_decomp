// src/f4staging/f4blk_141750000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"

// @f4 0x141753b90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141753b90 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


// src: PC_PDB_2019 0x141753b90
void FUN_141753b90(hkMxQuaternionf<1>* self, const hkMxQuaternionf<1>& p, const hkMxQuaternionf<1>& q)
{
    self->setMulQ(p, q);
}
}   // namespace f4m_141753b90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141753d10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141753d10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;

// src: PC_PDB_2019 0x141753d10
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hkUint32 m_id;
    hkUint32 m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    // Preserve the packed center of mass when updating the world transform.
    __forceinline void setTransform(const hkTransformf& transform, hkUint16 distance)
    {
        const hkTransformf previous = m_transform;
        __m128 zw[4];
        // Q14: Statement order, mixed previous/m_transform reads, and getTranslation/getColumn(3) preserve the scheduler's exact instruction order and alias sets.
        zw[1] = _mm_unpackhi_ps(transform.getColumn<1>().m_quad, previous.getColumn(1).m_quad);
        zw[2] = _mm_unpackhi_ps(transform.getColumn<2>().m_quad, previous.getColumn(2).m_quad);
        m_maxTimDistance = distance;
        zw[3] = _mm_unpackhi_ps(transform.getTranslation().m_quad, m_transform.getTranslation().m_quad);
        zw[0] = _mm_unpackhi_ps(transform.getColumn<0>().m_quad, m_transform.getColumn(0).m_quad);
        __m128 cols[4];
        cols[0] = _mm_shuffle_ps(transform.getColumn<0>().m_quad, zw[0], _MM_SHUFFLE(3, 0, 1, 0));
        cols[2] = _mm_shuffle_ps(transform.getColumn<2>().m_quad, zw[2], _MM_SHUFFLE(3, 0, 1, 0));
        cols[3] = _mm_shuffle_ps(transform.getTranslation().m_quad, zw[3], _MM_SHUFFLE(3, 0, 1, 0));
        cols[1] = _mm_shuffle_ps(transform.getColumn<1>().m_quad, zw[1], _MM_SHUFFLE(3, 0, 1, 0));
        // Q14: Store column 1 through a local pointer so the scheduler orders the column 1 write before columns 0, 2, and 3.
        __m128* pC1 = &m_transform.getColumn(1).m_quad;
        *pC1 = cols[1];
        m_transform.getColumn(0).m_quad = cols[0];
        m_transform.getColumn(2).m_quad = cols[2];
        m_transform.getColumn(3).m_quad = cols[3];
    }
};

// src: PC_PDB_2019 0x141753d10
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
};

struct hknpInternalMotionUtilFunctions2
{
    template <int M>
    static void updateBodyTransforms(const hknpSolverInfo* __restrict solverInfo, hknpBody* __restrict* const body,
                                     const hknpShape* __restrict* const shapes, const hknpMotion* __restrict* const motions,
                                     const hkMxVector<M>& linVel, const hkMxVector<M>& angVel);
};

// src: PC_PDB_2019 0x141753d10
extern const hkUint32 DAT_142dc4250[4]; // Packed unit vector bias.
extern const hkVector4f DAT_142dc4220; // hknpMotionUtil_piTo512
extern const hkVector4f DAT_142dc4230; // hknpMotionUtil_nearlyOne
extern const hkVector4f DAT_142dc4240; // hknpMotionUtil_max255
extern const hkIntVector DAT_142dccd70; // Maximum encoded linear distance.

// src: PC_PDB_2019 0x141753d10
template <>
void hknpInternalMotionUtilFunctions2::updateBodyTransforms<1>(
    const hknpSolverInfo* __restrict solverInfo, hknpBody* __restrict* const body,
    const hknpShape* __restrict* const shapes, const hknpMotion* __restrict* const motions,
    const hkMxVector<1>& linVel, const hkMxVector<1>& angVel)
{
    hkVector4f angularDisplacement;
    angularDisplacement.setMul(angVel.getVector<0>(), solverInfo->m_deltaTime);
    hknpBody* const b = body[0];
    hkVector4f radius;
    radius.m_quad = _mm_castsi128_ps(
        _mm_cvtsi32_si128(b->m_radiusOfComCenteredBoundingSphere.getStorage() * 65536));

    hkMxRealf<1> velSqrdMx;
    velSqrdMx.m_real.r[0] = angularDisplacement.lengthSquared<3>();
    hkVector4f velSqrd;
    velSqrd.setZero();
    velSqrdMx.storePacked(velSqrd);
    velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f velInv;
    velInv.setSqrtInverse(velSqrd);
    hkVector4f vel;
    vel.setMul(velSqrd, velInv);

    hkVector4f deltaDist;
    deltaDist.setMul(vel, radius);
    hkVector4f angle;
    angle.setMul(vel, DAT_142dc4220);
    angle.add(DAT_142dc4230);
    angle.setMin(angle, DAT_142dc4240);
    hkIntVector angDeltaU8;
    angDeltaU8.setConvertF32toU32(angle);

    velSqrdMx.m_real.r[0] = linVel.getVector<0>().lengthSquared<3>();
    velSqrd.setZero();
    velSqrdMx.storePacked(velSqrd);
    velSqrd.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    velInv.setSqrtInverse(velSqrd);
    vel.setMul(velSqrd, velInv);

    deltaDist.addMul(vel, solverInfo->m_deltaTime);
    deltaDist.mul(solverInfo->m_distanceToLinearTim);
    deltaDist.add(DAT_142dc4230);
    hkIntVector distanceInt;
    distanceInt.setConvertF32toS32(deltaDist);
    __m128i negative = _mm_cmpgt_epi32(_mm_setzero_si128(), distanceInt.m_quad);
    __m128i nonnegative = _mm_or_si128(_mm_and_si128(negative, _mm_setzero_si128()), _mm_andnot_si128(negative, distanceInt.m_quad));
    __m128i overflow = _mm_cmpgt_epi32(nonnegative, DAT_142dccd70.m_quad);
    hkIntVector deltaDistInt;
    deltaDistInt.m_quad = _mm_or_si128(_mm_andnot_si128(overflow, nonnegative), _mm_and_si128(overflow, DAT_142dccd70.m_quad));

    hkTransformf transforms[1];
    hkMxVectorf<1> massCenterInBodySpace;
    hkMxVectorf<1> centerShift;
    hkMxQuaternionf<1> motionToBody;
    hkMxQuaternionf<1> worldQmotion;

    hkMxVectorf<1> centerOfMass;
    worldQmotion.m_vec.v[0] = motions[0]->m_orientation.m_vec;
    centerOfMass.m_vec.v[0] = motions[0]->m_centerOfMassAndMassFactor;
    // Decode four biased 16-bit components using the motion unit's packed-vector bias.
    hkIntVector zero, packed, components, bias;
    zero.setZero();
    packed.loadNotAligned<2>(reinterpret_cast<const hkUint32*>(&b->m_motionToBodyRotation));
    components.setCombineHead16To32(packed, zero);
    bias.load<4>(DAT_142dc4250);
    components.setAddU32(components, bias);
    hkVector4f unpacked;
    components.convertS32ToF32(unpacked);
    motionToBody.m_vec.v[0].setMul(hkVector4f::getConstant<HK_QUADREAL_UNPACK16_UNIT_VEC>(), unpacked);
    const hkSimdFloat32 mcX = b->m_transform.getColumn<0>().getComponent<3>();
    motionToBody.normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    const hkSimdFloat32 mcY = b->m_transform.getColumn<1>().getComponent<3>();
    hkMxQuaternionf<1> worldQbody;
    worldQbody.setMulInverseQ(worldQmotion, motionToBody);
    const __m128 mcZ = _mm_shuffle_ps(b->m_transform.getColumn<2>().m_quad, b->m_transform.getColumn<2>().m_quad, 0xff);
    massCenterInBodySpace.m_vec.v[0].m_quad = _mm_movelh_ps(_mm_unpacklo_ps(mcX.m_real, mcY.m_real), _mm_unpacklo_ps(mcZ, mcZ));
    worldQbody.convertAndScatter<sizeof(hkTransformf)>(&transforms[0].getRotation());
    hkMxVectorUtil::rotateDirection(transforms, massCenterInBodySpace, centerShift);
    transforms[0].getTranslation().setSub(centerOfMass.getVector<0>(), centerShift.getVector<0>());

    if (shapes[0])
    {
        b->m_timAngle = angDeltaU8.getU8<0>();
        b->setTransform(transforms[0], deltaDistInt.m_quad.m128i_u16[0]);
    }
}
}   // namespace f4m_141753d10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

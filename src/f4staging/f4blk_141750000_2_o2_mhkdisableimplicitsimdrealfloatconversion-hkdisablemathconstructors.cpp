// src/f4staging/f4blk_141750000_2_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"

// @f4 0x141752840
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141752840 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 0x141752840
// hknpInternalMotionUtil::integrateBodyAndMotionfterSolverAfterSubStep: integrates a motion's position and orientation
// from the solver's summed velocities for one sub-step and rebuilds its body's transform and look-ahead (TIM) values.

extern const hkQuadReal DAT_142dc4220;
extern const hkQuadReal DAT_142dc4230;
extern const hkQuadReal DAT_142dc4240;
extern const hkQuadUint DAT_142dccd70;   // largest TIM distance in every lane
extern const hkQuadReal DAT_142c67d70;   // 2^31 in every lane: hkIntVector::setConvertF32toS32's overflow limit
extern const hkQuadReal DAT_142dbc420;   // 2^31 in every lane: hkIntVector::setConvertF32toU32's overflow limit
extern const hkUint32 DAT_142dc4250[4];  // hkPackedUnitVector's offset
extern const hkQuadReal DAT_142dba810;   // sign mask of y, z and w
extern const hkQuadReal DAT_142dba820;   // sign mask of x, z and w

// Q14: hkIntVector::setConvertF32toS32, using the game's copy of its limit constant
__forceinline void convertF32toS32(hkIntVector& out, const hkVector4f& v)
{
    const __m128 overflow = _mm_cmpge_ps(v.m_quad, DAT_142c67d70);
    out.m_quad = _mm_xor_si128(_mm_cvttps_epi32(v.m_quad), _mm_castps_si128(overflow));
}

// Q14: hkIntVector::setConvertF32toU32, using the game's copy of its limit constant
__forceinline void convertF32toU32(hkIntVector& out, const hkVector4f& vIn)
{
    __m128 two32 = _mm_add_ps(DAT_142dbc420, DAT_142dbc420);
    const __m128 v = vIn.m_quad;
    __m128 overflow = _mm_cmpge_ps(v, DAT_142dbc420);
    __m128 overflow2 = _mm_cmpge_ps(v, two32);
    __m128 subval = _mm_and_ps(overflow, DAT_142dbc420);
    hkQuadUint addval = _mm_slli_epi32(_mm_castps_si128(overflow), 31);
    __m128 f = _mm_sub_ps(v, subval);
    f = _mm_max_ps(f, _mm_setzero_ps());
    hkQuadUint result = _mm_cvttps_epi32(f);
    result = _mm_add_epi32(result, addval);
    out.m_quad = _mm_or_si128(result, _mm_castps_si128(overflow2));
}

// Q14: hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation, using the game's copies of its sign masks
__forceinline void convertQuaternionToRotation(hkQuaternionfParameter qi, hkRotationf& rotationOut)
{
    const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
    const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);

    hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(1, 0, 0, 1));
    hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(2, 2, 1, 1));
    tmp2 = _mm_mul_ps(tmp2, tmp3);

    hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(3, 3, 3, 2));
    hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(0, 1, 2, 2));
    tmp4 = _mm_mul_ps(tmp4, tmp5);

    hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);

    hkQuadFloat32 tmp6 = g_vectorfConstants[HK_QUADREAL_1000];
    tmp6 = _mm_sub_ss(tmp6, tmp1);
    tmp6 = _mm_sub_ss(tmp6, tmp2);

    tmp2 = _mm_xor_ps(tmp2, DAT_142dba810);
    tmp4 = _mm_xor_ps(tmp4, DAT_142dba820);
    tmp4 = _mm_add_ss(tmp4, g_vectorfConstants[HK_QUADREAL_1000]);
    tmp3 = _mm_sub_ps(tmp4, tmp2);
    rotationOut.setColumn<0>((const hkVector4f&)tmp3);

    tmp2 = _mm_move_ss(tmp2, tmp1);
    tmp4 = _mm_xor_ps(tmp4, DAT_142dba810);
    tmp4 = _mm_sub_ps(tmp4, tmp2);
    tmp4 = _mm_shuffle_ps(tmp4, tmp4, _MM_SHUFFLE(2, 3, 0, 1));
    rotationOut.setColumn<1>((const hkVector4f&)tmp4);

    tmp3 = _mm_movehl_ps(tmp3, tmp4);
    tmp3 = _mm_shuffle_ps(tmp3, tmp6, _MM_SHUFFLE(2, 0, 3, 1));
    rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

// Q14: hkPackedUnitVector<4>::unpack, using the game's copy of its offset constant
__forceinline void unpackUnitVector(const hkPackedUnitVector<4>& packed, hkVector4f* __restrict vecOut)
{
    hkIntVector zero; zero.setZero();
    hkIntVector iv16; iv16.loadNotAligned<2>((const hkUint32*)&packed);
    hkIntVector iv32; iv32.setCombineHead16To32(iv16, zero);
    hkIntVector packedOffset; packedOffset.load<4>(DAT_142dc4250);
    iv32.setAddU32(iv32, packedOffset);
    hkVector4f v; iv32.convertS32ToF32(v);
    vecOut->setMul(hkVector4f::getConstant<HK_QUADREAL_UNPACK16_UNIT_VEC>(), v);
}

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
};

class hknpShape;

class hknpBody
{
public:
    // the local center of mass sits in the w components of the rotation columns
    __forceinline void getCenterOfMassLocal(hkVector4f& comOut) const
    {
        comOut.set(m_transform.getColumn<0>().getComponent<3>(), m_transform.getColumn<1>().getComponent<3>(),
                   m_transform.getColumn<2>().getComponent<3>(), m_transform.getColumn<2>().getComponent<3>());
    }

    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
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
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkUint32 m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hkUint16 m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class __declspec(align(16)) hknpSolverSumVelocity
{
public:
    __forceinline void getVelocities(hkMxVector<1>& linVel, hkMxVector<1>& angVel) const
    {
        linVel.m_vec.v[0].load<4>(m_linearVelocity);
        angVel.m_vec.v[0].load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
        angVel.m_vec.v[0].zeroComponent<3>();
    }

    hkFloat32 m_linearVelocity[3];
    hkFloat32 m_angularVelocity[3];
};

class hknpInternalMotionUtil
{
public:
    static void integrateBodyAndMotionfterSolverAfterSubStep(hknpBody* body, const hknpShape* __restrict shape,
        hknpMotion* motion, const hknpSolverInfo* __restrict solverInfo, const hkSimdFloat32& sumVelFactor,
        const hknpSolverSumVelocity* solverSumVel);
};

// Q14: body and motion are plain pointers here (the PDB declares them __restrict): with __restrict the compiler moves the
// body reads above the motion stores, which the original does not do
void hknpInternalMotionUtil::integrateBodyAndMotionfterSolverAfterSubStep(hknpBody* body, const hknpShape* __restrict shape,
    hknpMotion* motion, const hknpSolverInfo* __restrict solverInfo, const hkSimdFloat32& sumVelFactor,
    const hknpSolverSumVelocity* solverSumVel)
{
    hkMxVector<1> linVel, angVel;
    const hknpSolverSumVelocity* const* pSumVel = &solverSumVel;
    (*pSumVel)->getVelocities(linVel, angVel);
    hkMxSinglef<1> factor; factor.setSimdReal(sumVelFactor);
    linVel.mul(factor);
    angVel.mul(factor);

    const hkSimdFloat32 deltaTime = solverInfo->m_deltaTime;
    hknpMotion* motions[1] = { motion };
    hkVector4f com = motion->m_centerOfMassAndMassFactor;

    // integrate the orientation and the position
    {
        hkQuaternionf dq; dq.m_vec = angVel.getVector<0>();
        hkMxSinglef<1> halfDt; halfDt.setSimdReal(deltaTime * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        dq.m_vec.mul(halfDt.getVector());
        dq.m_vec.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkMxQuaternionf<1> qIn; qIn.gatherWithOffset<16>((const void**)motions);
        hkQuaternionf q; q.m_vec = qIn.m_vec.v[0];
        q.setMul(q, dq);
        q.m_vec.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();
        hkMxQuaternionf<1> qMx; qMx.m_vec.v[0] = q.m_vec;
        qMx.scatterWithOffset<16>((void**)motions);
        com.addMul(linVel.getVector<0>(), solverInfo->m_deltaTime);
        motion->m_centerOfMassAndMassFactor = com;
    }

    // angle and distance the body may travel in one step
    hkVector4f radius; radius.m_quad = _mm_castsi128_ps(_mm_cvtsi32_si128(body->m_radiusOfComCenteredBoundingSphere.getStorage() << 16));
    hkVector4f angVelDt; angVelDt.setMul(deltaTime, angVel.getVector<0>());
    hkMxVectorf<1> angVelDtMx; angVelDtMx.m_vec.v[0] = angVelDt;
    hkMxRealf<1> angLenSq; angVelDtMx.lengthSquared<3>(angLenSq);

    hkVector4f angle;
    {
        hkVector4f z; z.m_quad = _mm_move_ss(_mm_setzero_ps(), angLenSq.getReal<0>().m_real);
        z.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
        hkVector4f inv; inv.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(z);
        angle.setMul(z, inv);
    }

    hkVector4f angularDistance; angularDistance.setMul(angle, radius);

    const hkSimdFloat32 linLenSq = linVel.getVector<0>().lengthSquared<3>();
    hkVector4f timAngleF; timAngleF.setMul(angle, (const hkVector4f&)DAT_142dc4220);
    timAngleF.add((const hkVector4f&)DAT_142dc4230);
    timAngleF.setMin(timAngleF, (const hkVector4f&)DAT_142dc4240);
    hkIntVector timAngle; convertF32toU32(timAngle, timAngleF);

    hkVector4f linLen; linLen.m_quad = _mm_move_ss(_mm_setzero_ps(), linLenSq.m_real);
    linLen.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
    hkVector4f linLenInv; linLenInv.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(linLen);
    linLen.mul(linLenInv);

    hkVector4f timDistanceF; timDistanceF.setMul(linLen, deltaTime);
    timDistanceF.add(angularDistance);
    timDistanceF.mul(solverInfo->m_distanceToLinearTim);
    timDistanceF.add((const hkVector4f&)DAT_142dc4230);
    hkIntVector timDistance; convertF32toS32(timDistance, timDistanceF);
    hkIntVector zero; zero.m_quad = _mm_setzero_si128();
    timDistance.setMaxS32(zero, timDistance);
    timDistance.setMinS32((const hkIntVector&)DAT_142dccd70, timDistance);

    // body transform from the motion
    hkMxQuaternionf<1> motionOrientMx; motionOrientMx.gatherWithOffset<16>((const void**)motions);
    hkQuaternionf motionOrient; motionOrient.m_vec = motionOrientMx.m_vec.v[0];
    hkQuaternionf motionToBody; unpackUnitVector(body->m_motionToBodyRotation, &motionToBody.m_vec);
    motionToBody.m_vec.normalize<4, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    hkQuaternionf orientation;
    {
        hkVector4f q1Real; q1Real.setBroadcast<3>(motionToBody.m_vec);
        hkVector4f q0Real; q0Real.setBroadcast<3>(motionOrient.m_vec);
        hkVector4f v;
        v.setCross(motionToBody.m_vec, motionOrient.m_vec);
        v.subMul(q0Real, motionToBody.m_vec);
        v.addMul(q1Real, motionOrient.m_vec);
        hkSimdFloat32 w = motionToBody.m_vec.dot<4>(motionOrient.m_vec);
        v.setComponent<3>(w);
        orientation.m_vec = v;
    }
    const void* bodyBases[1] = { body };
    hkMxVectorf<1> massCenterInBodySpace;
    enum { transformOffset = offsetof(hknpBody, m_transform) };
    hkMxVectorUtil::gather3WComponents<1, transformOffset>(bodyBases, massCenterInBodySpace);
    hkRotationf rotation; convertQuaternionToRotation(orientation, rotation);
    hkVector4f comOffset; comOffset._setRotatedDir(rotation, massCenterInBodySpace.getVector<0>());
    hkVector4f translation; translation.setSub(com, comOffset);

    if (body->m_shape)
    {
        body->m_timAngle = hkUint8(timAngle.getU32(0));
        hkVector4f c1 = rotation.getColumn<1>(); c1.setW(body->m_transform.getRotation().getColumn<1>());
        hkVector4f c2 = rotation.getColumn<2>(); c2.setW(body->m_transform.getRotation().getColumn<2>());
        body->m_maxTimDistance = hkUint16(timDistance.getU32(0));
        hkVector4f c3 = translation; c3.setW(body->m_transform.getTranslation());
        hkVector4f c0 = rotation.getColumn(0); c0.setW(body->m_transform.getRotation().getColumn<0>());
        body->m_transform.setColumn<0>(c0);
        body->m_transform.setColumn<1>(c1);
        body->m_transform.setColumn<2>(c2);
        body->m_transform.setColumn<3>(c3);
    }
}
}   // namespace f4m_141752840
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

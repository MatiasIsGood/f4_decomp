// src/f4staging/f4blk_1414d0000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x1414d01e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414d01e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkUint32 DAT_142dc4250[4];

typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> hknpMotionId;
typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> hknpBodyQualityId;
typedef hkFlags<void, int> hknpCollisionFlags;

class hknpBody
{
public:
    enum SpuFlagsEnum : int;

    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;

    __forceinline void unpackMotionToBodyRotation(hkVector4f* __restrict vecOut) const
    {
        hkIntVector zero;
        zero.setZero();
        hkIntVector iv16;
        iv16.loadNotAligned<2>(reinterpret_cast<const hkUint32*>(&m_motionToBodyRotation));
        hkIntVector iv32;
        iv32.setCombineHead16To32(iv16, zero);
        hkIntVector packedOffset;
        packedOffset.load<4>(DAT_142dc4250);
        iv32.setAddU32(iv32, packedOffset);
        hkVector4f v;
        iv32.convertS32ToF32(v);
        vecOut->setMul(hkVector4f::getConstant<HK_QUADREAL_UNPACK16_UNIT_VEC>(), v);
    }

    __forceinline hkVector4f getLocalCenterOfMass() const
    {
        hkVector4f com;
        com.set(m_transform.getRotation().getColumn<0>()(3),
                m_transform.getRotation().getColumn<1>()(3),
                m_transform.getRotation().getColumn<2>()(3), 0.0f);
        return com;
    }
};

class hknpMotionUtil
{
public:
    static __forceinline void applyMotionToBodyTransform(
        hkQuaternionf& motionToBody, const hkQuaternionf& motionOrientation,
        const hkVector4f& motionCom, const hkVector4f& localCom,
        hkTransformf* __restrict worldFromBodyOut)
    {
        motionToBody.normalize();

        hkQuaternionf bodyOrientation;
        bodyOrientation.setMulInverse(motionOrientation, motionToBody);

        hkRotationf bodyRotation;
        hkVector4fUtil::convertQuaternionToRotation(bodyOrientation, bodyRotation);
        worldFromBodyOut->setRotation(bodyRotation);

        hkVector4f rotatedCom;
        rotatedCom._setRotatedDir(bodyRotation, localCom);
        worldFromBodyOut->getTranslation().setSub(motionCom, rotatedCom);
    }

    static void _calculateBodyTransform(const hknpBody& body, const hkVector4f& motionCom,
        const hkQuaternionf& motionOrientation, hkTransformf* __restrict worldFromBodyOut);
};

// src: PC_PDB_2019 0x1414d01e0
void hknpMotionUtil::_calculateBodyTransform(const hknpBody& body, const hkVector4f& motionCom,
    const hkQuaternionf& motionOrientation, hkTransformf* __restrict worldFromBodyOut)
{
    hkQuaternionf motionToBody;
    body.unpackMotionToBodyRotation(&motionToBody.m_vec);

    // Q14: Unpack m_motionToBodyRotation against DAT_142dc4250 (hkPackedUnitVector_m_offset is unmapped),
    // extract local COM by value, and finalize through an inlined helper with a local hkRotationf so codegen
    // matches the game's xmm4/xmm3/xmm7 allocation and paddd/mulps operand order.
    hkVector4f localCom = body.getLocalCenterOfMass();
    applyMotionToBodyTransform(motionToBody, motionOrientation, motionCom, localCom, worldFromBodyOut);
}
}   // namespace f4m_1414d01e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

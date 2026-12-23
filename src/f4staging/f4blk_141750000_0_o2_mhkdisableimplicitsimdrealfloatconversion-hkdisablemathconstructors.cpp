// src/f4staging/f4blk_141750000_0_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"

// @f4 0x141750d10
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141750d10 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hknpShape;
struct hknpBodyIdDiscriminant;
struct hknpMotionIdDiscriminant;
struct hknpSolverIdDiscriminant;
struct hknpMaterialIdDiscriminant;
struct hknpBodyQualityIdDiscriminant;
struct hknpMotionPropertiesIdDiscriminant;

// src: PC_PDB_2019 0x141750d10
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> hknpMotionId;
typedef hkHandle<hkUint32, 0x7fffffff, hknpSolverIdDiscriminant> hknpSolverId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkHandle<hkUint8, 0xff, hknpBodyQualityIdDiscriminant> hknpBodyQualityId;
typedef hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdDiscriminant> hknpMotionPropertiesId;

// src: PC_PDB_2019 0x141750d10
class hknpBody
{
public:
    enum SpuFlagsEnum : int;

    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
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
};

// src: PC_PDB_2019 0x141750d10
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hknpSolverId m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    hkUint8 m_cellIndex;
    hkUint8 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

extern const float DAT_142d83834; // src: Rounding factor for approximate speeds.

class hknpMotionUtil
{
public:
    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
        const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
        hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
        hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut);
};

// src: PC_PDB_2019 0x141750d10
void hknpMotionUtil::calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
    const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
    hkVector4f* linExpansion0Out, hkVector4f* __restrict linExpansion1Out,
    hkSimdFloat32* anyDirectionExpansionOut, hkSimdFloat32* linearDirectionExpansionOut)
{
    const hkSimdFloat32 halfTolerance = collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();

    hkSimdFloat32 extraExpansion;
    extraExpansion.setFromFloat(body->m_transform.getTranslation()(3));
    extraExpansion.setMax(extraExpansion, halfTolerance);

    hkVector4f linearExpansion;
    linearExpansion.load<3>(motion.m_linearVelocityCage);

    hkSimdFloat32 linearSpeed = motion.m_linearVelocity.lengthSquared<3>();

    hkSimdFloat32 angularSpeed = motion.m_angularVelocity.lengthSquared<3>();
    hkSimdFloat32 cageLen = linearExpansion.lengthSquared<3>();

    // Q14: Compute the angular zero mask before the linear length.
    const hkVector4fComparison noAngularSpeed = angularSpeed.lessEqualZero();
    linearSpeed = linearSpeed.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    angularSpeed = angularSpeed.sqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
    angularSpeed.zeroIfTrue(noAngularSpeed);
    cageLen = cageLen.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    const float roundUpFactor = DAT_142d83834;
    hkSimdFloat32 roundUp;
    roundUp.setFromFloat(roundUpFactor);

    const hkSimdFloat32 deltaTime = solverInfo.m_deltaTime;
    float radius;
    body->m_radiusOfComCenteredBoundingSphere.store(&radius);

    linExpansion0Out->setMul(deltaTime, motion.m_linearVelocity);
    hkVector4f cageExpansion;
    cageExpansion.setMul(deltaTime, linearExpansion);

    angularSpeed.mul(roundUp);
    linearSpeed.setMax(roundUp * linearSpeed, cageLen);

    hkSimdFloat32 deltaAngle = deltaTime * angularSpeed;
    deltaAngle.setMin(deltaAngle, hkSimdFloat32::getConstant<HK_QUADREAL_1>());

    // Q14: Broadcast the radius when applying the angular expansion.
    hkSimdFloat32 objectRadius;
    objectRadius.setFromFloat(radius);

    *linExpansion1Out = cageExpansion;
    *anyDirectionExpansionOut = deltaAngle * objectRadius + extraExpansion;
    *linearDirectionExpansionOut = deltaTime * linearSpeed;
}
}   // namespace f4m_141750d10
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

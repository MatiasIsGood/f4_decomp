// src/f4staging/f4blk_141750000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"

// @f4 0x141754200
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141754200 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpMotion;

// src: reasoned names (members at the offsets the code reads: m_timAngle 0x73, m_maxContactDistance 0x76)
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
};

class hknpBodyQuality
{
public:
    int m_priority;
    hkUint32 m_supportedFlags;
    hkUint32 m_requestedFlags;
};

class hknpMotionUtil
{
public:
    static void calcSweepExpansion(const hknpBody* __restrict body, const hknpMotion& motion,
        const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
        hkVector4f* expandLin0, hkVector4f* __restrict expandLin1,
        hkSimdFloat32* anyDirectionExpansion, hkSimdFloat32* linearDirectionExpansion);
    static void calcFutureAabb(const hknpBody& body, const hknpShape* shape, const hknpMotion& motion,
        const hkSimdFloat32& deltaTime, hkAabb* aabbOut);
    static void _sweepBodyAndCalcAabb(hknpBody* body, const hknpShape* shape, const hknpMotion& motion,
        const hknpBodyQuality& quality, const hkSimdFloat32& collisionTolerance,
        const hknpSolverInfo& solverInfo, const hkAabb& shapeAabb, hkAabb* aabbOut);
};

// src: PC_PDB_2019 0x141754200
void hknpMotionUtil::_sweepBodyAndCalcAabb(hknpBody* body, const hknpShape* shape, const hknpMotion& motion,
    const hknpBodyQuality& quality, const hkSimdFloat32& collisionTolerance, const hknpSolverInfo& solverInfo,
    const hkAabb& shapeAabb, hkAabb* aabbOut)
{
    hkVector4f expandLin1;
    hkSimdFloat32 linearDirectionExpansion;
    hkSimdFloat32 anyDirectionExpansion;
    // Q14: expandLin0 lives in its own block and is copied out (the game's frame gives its slot to futureAabb below);
    // without the block the frame grows by 0x10 and the circle branch is scheduled differently.
    hkVector4f motionStart;
    {
        hkVector4f expandLin0;
        calcSweepExpansion(body, motion, collisionTolerance, solverInfo, &expandLin0, &expandLin1,
            &anyDirectionExpansion, &linearDirectionExpansion);

        motionStart = expandLin0;
    }
    const hkUint32 flags = quality.m_requestedFlags;
    ((anyDirectionExpansion + linearDirectionExpansion) * solverInfo.m_distanceToLinearTim).storeSaturateUint16(&body->m_maxContactDistance);

    // The sphere bound (flag 0x80) is written and then replaced by the swept bound below, as the game does.
    hkVector4f lower;
    if (flags & 0x80)
    {
        const hkSimdFloat32 radius = motionStart.length<3>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        hkVector4f center;
        center.setMul(motionStart, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        hkVector4f upper;
        hkVector4f minimum;
        minimum.setSub(center, radius);
        upper.setAdd(center, radius);
        upper.setMax(upper, expandLin1);
        minimum.setMin(minimum, expandLin1);
        hkVector4f expansion;
        expansion.setAll(anyDirectionExpansion);
        upper.add(expansion);
        minimum.sub(expansion);
        upper.add(shapeAabb.m_max);
        minimum.add(shapeAabb.m_min);
        aabbOut->m_max = upper;
        aabbOut->m_min = minimum;
    }
    else if ((flags & 0x20000) && body->m_timAngle > 0x12)
    {
        hkSimdFloat32 maxContactDistance;
        maxContactDistance.load<1>(&body->m_transform.getTranslation()(3));
        maxContactDistance.setMax(maxContactDistance,
            collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        hkAabb futureAabb;
        calcFutureAabb(*body, shape, motion, solverInfo.m_deltaTime, &futureAabb);
        hkVector4f upper;
        upper.setMax(shapeAabb.m_max, futureAabb.m_max);
        hkVector4f expansion;
        expansion.setAll(maxContactDistance);
        upper.add(expansion);
        aabbOut->m_max = upper;
        hkVector4f minimum;
        minimum.setMin(shapeAabb.m_min, futureAabb.m_min);
        minimum.setSub(minimum, maxContactDistance);
        aabbOut->m_min = minimum;
        return;
    }
    {
        hkVector4f upper;
        upper.setZero();
        lower = upper;
        lower.setMin(lower, motionStart);
        upper.setMax(upper, motionStart);
        lower.setMin(lower, expandLin1);
        upper.setMax(upper, expandLin1);
        hkVector4f expansion;
        expansion.setAll(anyDirectionExpansion);
        upper.add(expansion);
        upper.add(shapeAabb.m_max);
        lower.sub(expansion);
        aabbOut->m_max = upper;
        lower.add(shapeAabb.m_min);
    }

    aabbOut->m_min = lower;
}
}   // namespace f4m_141754200
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141754b10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141754b10 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


// src: PC_PDB_2019 0x141754b10
void FUN_141754b10(hkMxQuaternionf<1>* self, const hkMxQuaternionf<1>& p, const hkMxQuaternionf<1>& q)
{
    self->setMulQ(p, q);
}
}   // namespace f4m_141754b10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

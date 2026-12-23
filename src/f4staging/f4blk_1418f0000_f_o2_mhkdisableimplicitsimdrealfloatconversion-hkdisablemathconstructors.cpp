// src/f4staging/f4blk_1418f0000_f_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418ff660
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418ff660 {
// hkcdWeldingUtil::motionWeldCvxVsCvx  // src: PC_PDB_2019 0x1418ff660
// Written after the Havok 2014.1.0 SDK (Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h).
// Motion welding of a convex shape against a convex shape: casts the shape along the relative velocity in steps (at most
// six GJK queries), moving the cast distance by the remaining gap divided by the approach speed along the welded normal,
// and stops when the shapes are within the tolerance, the gap stops shrinking, the cast reaches its limit or the query
// fails; it then removes the part of the normal along the velocity direction and renormalises it, and reports failure
// when not even one step was taken.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 0x1418ff660 (type names and layouts); private stand-ins until include/ has these types
class hkcdVertex;

namespace hkcdGsk
{
    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    enum GetClosestPointStatus
    {
        STATUS_OK_NOT_PENTRATING = 0,
        STATUS_OK_PENETRATING = 1,
        STATUS_PD_HEURISTIC_SAMPLING,
        STATUS_PD_OUT_OF_MEMORY,
        STATUS_OK_FLAG,
        STATUS_PD_DISTANCE_TOO_BIG,
        STATUS_PENETRATING,
        STATUS_PD_UNSOLVABLE,
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointInput
    {
        GetClosestPointInput()
            : m_handlePenetration(true)
            , m_terminationGrowthRate(1.4f)
        {
            m_coreCollisionTolerance = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        }

        hkTransformf m_aTb;
        hkPadSpu<hkUint32> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGsk.h
    GetClosestPointStatus getClosestPoint(const void* shapeA, const hkcdVertex* vertsA, int numVertsA, const void* shapeB, const hkcdVertex* vertsB, int numVertsB, const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h (MotionWeldConfig, getClosestPountsFunc and the
// motionWeldCvxVsCvx declarations)
struct hkcdWeldingUtil
{
    struct MotionWeldConfig
    {
        hkTransformf m_transformA;
        const hkcdVertex* m_verticesA;
        int m_numVerticesA;
        const void* m_shapeA;

        hkVector4f m_velocityDirection;
        hkVector4f m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity;

        hkSimdFloat32 m_maxAllowedTotalCastDistance;
        hkSimdFloat32 m_gskDistance;
        hkSimdFloat32 m_extraConvexRadius;
        hkSimdFloat32 m_allowedApproachingVelocity;

        hkTransformf m_aTb;

        const hkcdVertex* m_verticesB;
        int m_numVerticesB;
        const void* m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };

    typedef hkcdGsk::GetClosestPointStatus (*getClosestPountsFunc)(
        const void* shapeA, const hkcdVertex* vertsA, int numVertsA,
        const void* shapeB, const hkcdVertex* vertsB, int numVertsB,
        const hkcdGsk::GetClosestPointInput& input, hkcdGsk::Cache* __restrict cache,
        hkcdGsk::GetClosestPointOutput& output);

    static hkResult motionWeldCvxVsCvx(const MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut);
};

// src: PC_PDB_2019 0x1418ffd80 (function name)
// @f4-second-body 0x1418ffd80
// The shared body the game inlines here, written as its own function
__forceinline hkResult hkcdWeldingUtil_motionWeldCvxVsCvxImpl(hkcdWeldingUtil::getClosestPountsFunc gCPFunc, const hkcdWeldingUtil::MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut)
{
    int iteration = 0;
    hkcdGsk::GetClosestPointInput input;
    input.m_aTb = config.m_aTb;
    hkSimdReal castDistance;
    castDistance.setZero();
    hkVector4f weldedNormal = *weldedNormalInOut;

    {
        hkSimdReal gskDistance = config.m_gskDistance - config.m_extraConvexRadius;
        while (iteration < 6)
        {
            hkcdGsk::Cache cache = gskCacheBlueprint;
            hkSimdReal projection = -config.m_velocityDirection.dot<3>(weldedNormal);
            if ((projection * config.m_relLinearVelocity).isLess(config.m_allowedApproachingVelocity))
            {
                break;
            }

            {
                hkSimdReal projectionInv;
                projectionInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(projection);

                hkSimdReal newCastDistance;
                newCastDistance = castDistance + config.m_allowedPenetration;
                newCastDistance = newCastDistance + gskDistance * projectionInv;
                newCastDistance.setMin(newCastDistance, config.m_maxAllowedTotalCastDistance);
                castDistance = newCastDistance;
            }

            input.m_aTb.getTranslation().setSubMul(config.m_aTb.getTranslation(), config.m_velocityDirectionA, castDistance);

            hkcdGsk::GetClosestPointOutput output;
            hkcdGsk::GetClosestPointStatus status = gCPFunc(config.m_shapeA, config.m_verticesA, config.m_numVerticesA, config.m_shapeB, config.m_verticesB, config.m_numVerticesB, input, &cache, output);
            if (status > hkcdGsk::STATUS_OK_FLAG)
            {
                break;
            }

            iteration++;
            weldedNormal._setRotatedDir(config.m_transformA.getRotation(), output.m_normalInA);
            hkSimdReal newGskDistance = output.m_distance - config.m_extraConvexRadius;
            hkSimdReal smallTolerance = hkSimdReal::getConstant<HK_QUADREAL_0>();

            if (newGskDistance.isLessEqual(smallTolerance))
            {
                break;
            }
            if (newGskDistance.isGreater(gskDistance - smallTolerance))
            {
                break;
            }
            if (castDistance.isGreaterEqual(config.m_maxAllowedTotalCastDistance))
            {
                break;
            }
            gskDistance = newGskDistance;
        }
    }

    if (iteration > 0)
    {
        {
            hkSimdReal normDotDir = weldedNormal.dot<3>(config.m_velocityDirection);
            if (normDotDir.isGreaterZero())
            {
                weldedNormal.subMul(normDotDir, config.m_velocityDirection);

                {
                    hkSimdReal length2 = weldedNormal.lengthSquared<3>();
                    hkVector4fComparison lengthLessEps = length2.less(hkSimdReal::fromFloat(0.001f));
                    hkSimdReal invLength = length2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
                    hkVector4f normalizeV;
                    normalizeV.setMul(weldedNormal, invLength);
                    hkVector4f fallBackNormal = *weldedNormalInOut;
                    weldedNormal.setSelect(lengthLessEps, fallBackNormal, normalizeV);
                }
            }
        }
        *weldedNormalInOut = weldedNormal;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkResult hkcdWeldingUtil::motionWeldCvxVsCvx(const MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut)
{
    return hkcdWeldingUtil_motionWeldCvxVsCvxImpl(hkcdGsk::getClosestPoint, config, gskCacheBlueprint, weldedNormalInOut);
}
}   // namespace f4m_1418ff660
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418ff960
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418ff960 {
// hkcdWeldingUtil::motionWeldCvxVsCvx  // src: PC_PDB_2019 0x1418ff960
// Written after the Havok 2014.1.0 SDK (Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h).
// Motion welding of a convex shape against a convex shape: casts the shape along the relative velocity in steps (at most
// six GJK queries), moving the cast distance by the remaining gap divided by the approach speed along the welded normal,
// and stops when the shapes are within the tolerance, the gap stops shrinking, the cast reaches its limit or the query
// fails; it then removes the part of the normal along the velocity direction and renormalises it, and reports failure
// when not even one step was taken.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 0x1418ff960 (type names and layouts); private stand-ins until include/ has these types
class hkcdVertex;

namespace hkcdGsk
{
    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    enum GetClosestPointStatus
    {
        STATUS_OK_NOT_PENTRATING = 0,
        STATUS_OK_PENETRATING = 1,
        STATUS_PD_HEURISTIC_SAMPLING,
        STATUS_PD_OUT_OF_MEMORY,
        STATUS_OK_FLAG,
        STATUS_PD_DISTANCE_TOO_BIG,
        STATUS_PENETRATING,
        STATUS_PD_UNSOLVABLE,
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointInput
    {
        GetClosestPointInput()
            : m_handlePenetration(true)
            , m_terminationGrowthRate(1.4f)
        {
            m_coreCollisionTolerance = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        }

        hkTransformf m_aTb;
        hkPadSpu<hkUint32> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGsk.h
    GetClosestPointStatus getClosestPoint(const void* shapeA, const hkcdVertex* vertsA, int numVertsA, const void* shapeB, const hkcdVertex* vertsB, int numVertsB, const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h (MotionWeldConfig, getClosestPountsFunc and the
// motionWeldCvxVsCvx declarations)
struct hkcdWeldingUtil
{
    struct MotionWeldConfig
    {
        hkTransformf m_transformA;
        const hkcdVertex* m_verticesA;
        int m_numVerticesA;
        const void* m_shapeA;

        hkVector4f m_velocityDirection;
        hkVector4f m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity;

        hkSimdFloat32 m_maxAllowedTotalCastDistance;
        hkSimdFloat32 m_gskDistance;
        hkSimdFloat32 m_extraConvexRadius;
        hkSimdFloat32 m_allowedApproachingVelocity;

        hkTransformf m_aTb;

        const hkcdVertex* m_verticesB;
        int m_numVerticesB;
        const void* m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };

    typedef hkcdGsk::GetClosestPointStatus (*getClosestPountsFunc)(
        const void* shapeA, const hkcdVertex* vertsA, int numVertsA,
        const void* shapeB, const hkcdVertex* vertsB, int numVertsB,
        const hkcdGsk::GetClosestPointInput& input, hkcdGsk::Cache* __restrict cache,
        hkcdGsk::GetClosestPointOutput& output);

    static hkResult motionWeldCvxVsCvx(getClosestPountsFunc func, const MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut);
};

// src: PC_PDB_2019 0x1418ffd80 (function name)
// @f4-second-body 0x1418ffd80
// The shared body the game inlines here, written as its own function
__forceinline hkResult hkcdWeldingUtil_motionWeldCvxVsCvxImpl(hkcdWeldingUtil::getClosestPountsFunc gCPFunc, const hkcdWeldingUtil::MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut)
{
    int iteration = 0;
    hkcdGsk::GetClosestPointInput input;
    input.m_aTb = config.m_aTb;
    hkSimdReal castDistance;
    castDistance.setZero();
    hkVector4f weldedNormal = *weldedNormalInOut;

    {
        hkSimdReal gskDistance = config.m_gskDistance - config.m_extraConvexRadius;
        while (iteration < 6)
        {
            hkcdGsk::Cache cache = gskCacheBlueprint;
            hkSimdReal projection = -config.m_velocityDirection.dot<3>(weldedNormal);
            if ((projection * config.m_relLinearVelocity).isLess(config.m_allowedApproachingVelocity))
            {
                break;
            }

            {
                hkSimdReal projectionInv;
                projectionInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(projection);

                hkSimdReal newCastDistance;
                newCastDistance = castDistance + config.m_allowedPenetration;
                newCastDistance = newCastDistance + gskDistance * projectionInv;
                newCastDistance.setMin(newCastDistance, config.m_maxAllowedTotalCastDistance);
                castDistance = newCastDistance;
            }

            input.m_aTb.getTranslation().setSubMul(config.m_aTb.getTranslation(), config.m_velocityDirectionA, castDistance);

            hkcdGsk::GetClosestPointOutput output;
            hkcdGsk::GetClosestPointStatus status = gCPFunc(config.m_shapeA, config.m_verticesA, config.m_numVerticesA, config.m_shapeB, config.m_verticesB, config.m_numVerticesB, input, &cache, output);
            if (status > hkcdGsk::STATUS_OK_FLAG)
            {
                break;
            }

            iteration++;
            weldedNormal._setRotatedDir(config.m_transformA.getRotation(), output.m_normalInA);
            hkSimdReal newGskDistance = output.m_distance - config.m_extraConvexRadius;
            hkSimdReal smallTolerance = hkSimdReal::getConstant<HK_QUADREAL_0>();

            if (newGskDistance.isLessEqual(smallTolerance))
            {
                break;
            }
            if (newGskDistance.isGreater(gskDistance - smallTolerance))
            {
                break;
            }
            if (castDistance.isGreaterEqual(config.m_maxAllowedTotalCastDistance))
            {
                break;
            }
            gskDistance = newGskDistance;
        }
    }

    if (iteration > 0)
    {
        {
            hkSimdReal normDotDir = weldedNormal.dot<3>(config.m_velocityDirection);
            if (normDotDir.isGreaterZero())
            {
                weldedNormal.subMul(normDotDir, config.m_velocityDirection);

                {
                    hkSimdReal length2 = weldedNormal.lengthSquared<3>();
                    hkVector4fComparison lengthLessEps = length2.less(hkSimdReal::fromFloat(0.001f));
                    hkSimdReal invLength = length2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
                    hkVector4f normalizeV;
                    normalizeV.setMul(weldedNormal, invLength);
                    hkVector4f fallBackNormal = *weldedNormalInOut;
                    weldedNormal.setSelect(lengthLessEps, fallBackNormal, normalizeV);
                }
            }
        }
        *weldedNormalInOut = weldedNormal;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkResult hkcdWeldingUtil::motionWeldCvxVsCvx(getClosestPountsFunc func, const MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut)
{
    return hkcdWeldingUtil_motionWeldCvxVsCvxImpl(func, config, gskCacheBlueprint, weldedNormalInOut);
}
}   // namespace f4m_1418ff960
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418ffd80
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418ffd80 {
// hkcdWeldingUtil_motionWeldCvxVsCvxImpl  // src: PC_PDB_2019 0x1418ffd80
// Written after the Havok 2014.1.0 SDK (Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h).
// Motion welding of a convex shape against a convex shape: casts the shape along the relative velocity in steps (at most
// six GJK queries), moving the cast distance by the remaining gap divided by the approach speed along the welded normal,
// and stops when the shapes are within the tolerance, the gap stops shrinking, the cast reaches its limit or the query
// fails; it then removes the part of the normal along the velocity direction and renormalises it, and reports failure
// when not even one step was taken.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 0x1418ffd80 (type names and layouts); private stand-ins until include/ has these types
class hkcdVertex;

namespace hkcdGsk
{
    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    enum GetClosestPointStatus
    {
        STATUS_OK_NOT_PENTRATING = 0,
        STATUS_OK_PENETRATING = 1,
        STATUS_PD_HEURISTIC_SAMPLING,
        STATUS_PD_OUT_OF_MEMORY,
        STATUS_OK_FLAG,
        STATUS_PD_DISTANCE_TOO_BIG,
        STATUS_PENETRATING,
        STATUS_PD_UNSOLVABLE,
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointInput
    {
        GetClosestPointInput()
            : m_handlePenetration(true)
            , m_terminationGrowthRate(1.4f)
        {
            m_coreCollisionTolerance = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        }

        hkTransformf m_aTb;
        hkPadSpu<hkUint32> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGsk.h
    GetClosestPointStatus getClosestPoint(const void* shapeA, const hkcdVertex* vertsA, int numVertsA, const void* shapeB, const hkcdVertex* vertsB, int numVertsB, const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h (MotionWeldConfig, getClosestPountsFunc and the
// motionWeldCvxVsCvx declarations)
struct hkcdWeldingUtil
{
    struct MotionWeldConfig
    {
        hkTransformf m_transformA;
        const hkcdVertex* m_verticesA;
        int m_numVerticesA;
        const void* m_shapeA;

        hkVector4f m_velocityDirection;
        hkVector4f m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity;

        hkSimdFloat32 m_maxAllowedTotalCastDistance;
        hkSimdFloat32 m_gskDistance;
        hkSimdFloat32 m_extraConvexRadius;
        hkSimdFloat32 m_allowedApproachingVelocity;

        hkTransformf m_aTb;

        const hkcdVertex* m_verticesB;
        int m_numVerticesB;
        const void* m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };

    typedef hkcdGsk::GetClosestPointStatus (*getClosestPountsFunc)(
        const void* shapeA, const hkcdVertex* vertsA, int numVertsA,
        const void* shapeB, const hkcdVertex* vertsB, int numVertsB,
        const hkcdGsk::GetClosestPointInput& input, hkcdGsk::Cache* __restrict cache,
        hkcdGsk::GetClosestPointOutput& output);

};

hkResult hkcdWeldingUtil_motionWeldCvxVsCvxImpl(hkcdWeldingUtil::getClosestPountsFunc gCPFunc, const hkcdWeldingUtil::MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut)
{
    int iteration = 0;
    hkcdGsk::GetClosestPointInput input;
    input.m_aTb = config.m_aTb;
    hkSimdReal castDistance;
    castDistance.setZero();
    hkVector4f weldedNormal = *weldedNormalInOut;

    {
        hkSimdReal gskDistance = config.m_gskDistance - config.m_extraConvexRadius;
        while (iteration < 6)
        {
            hkcdGsk::Cache cache = gskCacheBlueprint;
            hkSimdReal projection = -config.m_velocityDirection.dot<3>(weldedNormal);
            if ((projection * config.m_relLinearVelocity).isLess(config.m_allowedApproachingVelocity))
            {
                break;
            }

            {
                hkSimdReal projectionInv;
                projectionInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(projection);

                hkSimdReal newCastDistance;
                newCastDistance = castDistance + config.m_allowedPenetration;
                newCastDistance = newCastDistance + gskDistance * projectionInv;
                newCastDistance.setMin(newCastDistance, config.m_maxAllowedTotalCastDistance);
                castDistance = newCastDistance;
            }

            input.m_aTb.getTranslation().setSubMul(config.m_aTb.getTranslation(), config.m_velocityDirectionA, castDistance);

            hkcdGsk::GetClosestPointOutput output;
            hkcdGsk::GetClosestPointStatus status = gCPFunc(config.m_shapeA, config.m_verticesA, config.m_numVerticesA, config.m_shapeB, config.m_verticesB, config.m_numVerticesB, input, &cache, output);
            if (status > hkcdGsk::STATUS_OK_FLAG)
            {
                break;
            }

            iteration++;
            weldedNormal._setRotatedDir(config.m_transformA.getRotation(), output.m_normalInA);
            hkSimdReal newGskDistance = output.m_distance - config.m_extraConvexRadius;
            hkSimdReal smallTolerance = hkSimdReal::getConstant<HK_QUADREAL_0>();

            if (newGskDistance.isLessEqual(smallTolerance))
            {
                break;
            }
            if (newGskDistance.isGreater(gskDistance - smallTolerance))
            {
                break;
            }
            if (castDistance.isGreaterEqual(config.m_maxAllowedTotalCastDistance))
            {
                break;
            }
            gskDistance = newGskDistance;
        }
    }

    if (iteration > 0)
    {
        {
            hkSimdReal normDotDir = weldedNormal.dot<3>(config.m_velocityDirection);
            if (normDotDir.isGreaterZero())
            {
                weldedNormal.subMul(normDotDir, config.m_velocityDirection);

                {
                    hkSimdReal length2 = weldedNormal.lengthSquared<3>();
                    hkVector4fComparison lengthLessEps = length2.less(hkSimdReal::fromFloat(0.001f));
                    hkSimdReal invLength = length2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
                    hkVector4f normalizeV;
                    normalizeV.setMul(weldedNormal, invLength);
                    hkVector4f fallBackNormal = *weldedNormalInOut;
                    weldedNormal.setSelect(lengthLessEps, fallBackNormal, normalizeV);
                }
            }
        }
        *weldedNormalInOut = weldedNormal;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace f4m_1418ffd80
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

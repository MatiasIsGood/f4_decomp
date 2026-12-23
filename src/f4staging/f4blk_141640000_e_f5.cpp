// src/f4staging/f4blk_141640000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14164e260
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
namespace f4m_14164e260 {
// The Havok trigonometric tables used by this unit have no mapped names.
#define hkSse_sinCoeff0 DAT_142db9da0
#define hkSse_sinCoeff1 DAT_142db9db0
#define hkSse_sinCoeff2 DAT_142db9dc0
#define hkSse_cosCoeff0 DAT_142db9dd0
#define hkSse_cosCoeff1 DAT_142db9de0
#define hkSse_cosCoeff2 DAT_142db9df0
#define hkSse_signMask DAT_142db9e00
#define hkSse_fourOverPi DAT_142db9e40
#define hkSse_DP1 DAT_142db9e50
#define hkSse_DP2 DAT_142db9e60
#define hkSse_DP3 DAT_142db9e70
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_intOne DAT_142db9ec0

struct hkStridedVertices
{
    hkStridedVertices(const hkReal* vertices, int numVertices, int striding)
        : m_vertices(vertices), m_numVertices(numVertices), m_striding(striding)
    {}

    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hknpConvexShape
{
public:
    struct BuildConfig
    {
        hkReal m_convexHullSimplificationTolerance;
        bool m_shrinkByConvexRadius;
        int m_convexHullFlags;
        bool m_buildConvexHull;
        bool m_buildMassProperties;
        int m_massQuality;
        hkReal m_inertiaFactor;
        hkReal m_massOrNegativeDensity;
        const hkTransformf* m_extraTransform;
        int m_sizeOfBaseClass;
        int m_maxNumVertices;
        bool m_fallbackToConvexShape;
        bool m_warnOnInvalidHull;
    };

    static hknpConvexShape* createFromVertices(
        const hkStridedVertices& vertices, hkReal convexRadius, const BuildConfig& config);
    static hknpConvexShape* createFromCylinder(
        const hkVector4f& halfExtents, int numVertices, hkReal convexRadius, const BuildConfig& config);
};

// src: PC_PDB_2019 0x14164e260
hknpConvexShape* hknpConvexShape::createFromCylinder(
    const hkVector4f& halfExtents, int numVertices, hkReal convexRadius, const BuildConfig& config)
{
    hkArray<hkVector4f> vertices;
    vertices.reserve(numVertices);

    extern const hkReal DAT_142c54430; // Full turn in radians.
    const hkReal halfHeight = halfExtents(1);
    const int numSides = numVertices / 2;
    for (int side = 0; side < numSides; ++side) {
        const hkReal x = hkMath::sin((static_cast<hkReal>(side) * DAT_142c54430) / numSides)
            * (halfExtents(0) - convexRadius);
        const hkReal z = hkMath::cos((static_cast<hkReal>(side) * DAT_142c54430) / numSides)
            * (halfExtents(2) - convexRadius);
        vertices.expandByUnchecked(1)->set(x, convexRadius - halfHeight, z);
        vertices.expandByUnchecked(1)->set(x, halfHeight - convexRadius, z);
    }

    // The generated vertices already account for the convex margin.
    BuildConfig cylinderConfig = config;
    cylinderConfig.m_shrinkByConvexRadius = false;
    return createFromVertices(
        hkStridedVertices(reinterpret_cast<const hkReal*>(vertices.begin()), vertices.getSize(), sizeof(hkVector4f)),
        convexRadius,
        cylinderConfig);
}
}   // namespace f4m_14164e260
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")

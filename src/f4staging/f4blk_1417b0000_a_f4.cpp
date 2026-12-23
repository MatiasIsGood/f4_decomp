// src/f4staging/f4blk_1417b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417baa50
#pragma push_macro("g_vectorfConstants")
namespace f4m_1417baa50 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;

    private:
        hkBool m_sourceIndexOption;
        hkReal m_planeAngleTolerance;
        hkBool m_planeOption;
        hkBool m_buildIndices;

    public:
        hkBool m_buildMassProperties;

    private:
        hkBool m_otherOptions[4];
    };

    struct AbsoluteScaleConfig
    {
        AbsoluteScaleConfig();

    private:
        int m_method;
        hkReal m_tolerance;
        hkReal m_minimumScale;
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);
    hkReal absoluteScale(hkReal offset, const AbsoluteScaleConfig& config);
    hkBool hasValidMassProperties() const;
    void getLocalInertia(hkTransformf& transform, hkVector4f& diagonal) const;
    hkSimdFloat32 getVolume() const;

private:
    hkgpConvexHullImpl* m_impl;
    void* m_userData;
    hkBaseObject* m_userObject;
};

class hknpShape
{
public:
    struct MassConfig
    {
        int m_quality;
        hkReal m_inertiaFactor;
        hkReal m_massOrNegativeDensity;

        hkReal calcMassFromVolume(hkReal volume) const
        {
            return m_massOrNegativeDensity >= 0.0f ? m_massOrNegativeDensity : -(m_massOrNegativeDensity * volume);
        }
    };
};

struct hkDiagonalizedMassProperties
{
    hkReal m_volume;
    hkReal m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

class hknpShapeUtil
{
public:
    static hkResult buildSphereMassProperties(const hknpShape::MassConfig&, const hkVector4f&, hkReal,
                                             hkDiagonalizedMassProperties&);
    static hkResult buildCapsuleMassProperties(const hknpShape::MassConfig&, const hkVector4f&, const hkVector4f&,
                                              hkReal, hkDiagonalizedMassProperties&);
    static hkResult buildTriangleMassProperties(const hknpShape::MassConfig&, const hkVector4f*, hkReal,
                                               hkDiagonalizedMassProperties&);
    static hkResult buildQuadMassProperties(const hknpShape::MassConfig&, const hkVector4f*, hkReal,
                                           hkDiagonalizedMassProperties&);
    static hkResult buildPolygonMassProperties(const hknpShape::MassConfig&, const hkVector4f*, int, hkReal,
                                              hkDiagonalizedMassProperties&);
    static hkResult buildHullMassProperties(const hknpShape::MassConfig&, const hkVector4f*, int, hkReal,
                                           hkDiagonalizedMassProperties&);
};

// src: shared symbol map, 0x1417baa50
hkResult hknpShapeUtil::buildHullMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f* vertices,
                                               int numVertices, hkReal convexRadius,
                                               hkDiagonalizedMassProperties& massPropertiesOut)
{
    switch (numVertices) {
    case 1:
        return buildSphereMassProperties(massConfig, vertices[0], convexRadius, massPropertiesOut);
    case 2:
        return buildCapsuleMassProperties(massConfig, vertices[0], vertices[1], convexRadius, massPropertiesOut);
    case 3:
        return buildTriangleMassProperties(massConfig, vertices, convexRadius, massPropertiesOut);
    }

    hkgpConvexHull hull;
    hkgpConvexHull::BuildConfig buildConfig;
    buildConfig.m_allowLowerDimensions = true;
    buildConfig.m_buildMassProperties = true;

    switch (hull.build(vertices, numVertices, buildConfig)) {
    case 0:
        return buildSphereMassProperties(massConfig, vertices[0], convexRadius, massPropertiesOut);

    case 1: {
        hkAabb bounds;
        bounds.setEmpty();
        for (int vertex = 0; vertex < numVertices; ++vertex) {
            bounds.includePoint(vertices[vertex]);
        }
        return buildCapsuleMassProperties(massConfig, bounds.m_max, bounds.m_min, convexRadius, massPropertiesOut);
    }

    case 2:
        if (numVertices == 4) {
            return buildQuadMassProperties(massConfig, vertices, convexRadius, massPropertiesOut);
        }
        return buildPolygonMassProperties(massConfig, vertices, numVertices, convexRadius, massPropertiesOut);

    case 3: {
        if (convexRadius > 0.0f) {
            hull.absoluteScale(convexRadius, hkgpConvexHull::AbsoluteScaleConfig());
        }
        if (hull.hasValidMassProperties()) {
            hkDiagonalizedMassProperties massProperties;
            hkTransformf inertiaTransform;
            hull.getLocalInertia(inertiaTransform, massProperties.m_inertiaTensor);
            massProperties.m_centerOfMass = inertiaTransform.getTranslation();
            massProperties.m_majorAxisSpace.set(inertiaTransform.getRotation());
            massProperties.m_volume = hull.getVolume().getReal();
            massProperties.m_mass = massConfig.calcMassFromVolume(massProperties.m_volume);
            hkSimdFloat32 inertiaScale;
            inertiaScale.setFromFloat(massProperties.m_mass * massConfig.m_inertiaFactor);
            massProperties.m_inertiaTensor.mul(inertiaScale);
            massPropertiesOut = massProperties;
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    default:
        return HK_FAILURE;
    }
}
}   // namespace f4m_1417baa50
#pragma pop_macro("g_vectorfConstants")

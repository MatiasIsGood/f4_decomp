// src/f4staging/f4blk_1417b0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417bb1e0
namespace f4m_1417bb1e0 {
struct hkGeometry;
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;
        hkUint8 m_inputOptions[3];
        hkReal m_planeMergeCosine;
        hkUint8 m_outputOptions[7];
    };

    enum Inputs
    {
        SOURCE_VERTICES = 0
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkStridedVertices& vertices, const BuildConfig& config);
    hkBool expandByPlanarMargin(hkReal margin);
    void generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool append) const;

private:
    hkgpConvexHullImpl* m_impl;
    void* m_auxiliaryData;
    void* m_userObject;
};

class hknpShape
{
public:
    enum ConvexRadiusDisplayMode
    {
        CONVEX_RADIUS_DISPLAY_NONE,
        CONVEX_RADIUS_DISPLAY_PLANAR,
        CONVEX_RADIUS_DISPLAY_ROUNDED
    };
};

class hknpShapeUtil
{
public:
    static hkResult createConvexHullGeometry(const hkVector4f* vertices, int numVertices, hkReal convexRadius,
                                              hknpShape::ConvexRadiusDisplayMode displayMode, hkGeometry* geometry,
                                              int material);
};

struct ShapeDisplayData
{
    hkUint8 m_triangleTemplate[0x100];
    hkArrayBase<hkVector4f> m_sphereDirections;
};

extern "C" const ShapeDisplayData* DAT_145b070c8;

// src: PC_PDB_2019 0x1417bb1e0
hkResult hknpShapeUtil::createConvexHullGeometry(const hkVector4f* vertices, int numVertices, hkReal convexRadius,
                                                hknpShape::ConvexRadiusDisplayMode displayMode, hkGeometry* geometry,
                                                int material)
{
    hkArray<hkVector4f, hkContainerTempAllocator> hullVertices;
    if (displayMode == hknpShape::CONVEX_RADIUS_DISPLAY_ROUNDED && convexRadius > 0.0f) {
        const hkArrayBase<hkVector4f>& directions = DAT_145b070c8->m_sphereDirections;
        const int numDirections = directions.getSize();
        hullVertices.reserve(numVertices * numDirections);

        hkVector4f radius;
        radius.setAll(hkSimdFloat32::fromFloat(convexRadius));
        for (int vertexIndex = 0; vertexIndex < numVertices; ++vertexIndex) {
            // The expanded vertices are stored separately from both input arrays.
            hkVector4f* __restrict expanded = hullVertices.expandBy(numDirections);
            const hkVector4f& vertex = vertices[vertexIndex];
            for (int directionIndex = 0; directionIndex < numDirections; ++directionIndex) {
                expanded[directionIndex].setAddMul(vertex, directions[directionIndex], radius);
            }
        }
    } else {
        hullVertices.setDataUserFree(const_cast<hkVector4f*>(vertices), numVertices, numVertices);
    }

    hkgpConvexHull hull;
    hkgpConvexHull::BuildConfig config;
    config.m_allowLowerDimensions = true;

    const hkStridedVertices input = {
        reinterpret_cast<const hkReal*>(hullVertices.begin()), hullVertices.getSize(), sizeof(hkVector4f)
    };
    if (hull.build(input, config) == -1) {
        return HK_FAILURE;
    }

    if (displayMode == hknpShape::CONVEX_RADIUS_DISPLAY_PLANAR && convexRadius > 0.0f) {
        hull.expandByPlanarMargin(convexRadius);
    }
    hull.generateGeometry(hkgpConvexHull::SOURCE_VERTICES, *geometry, material, true);
    return HK_SUCCESS;
}
}   // namespace f4m_1417bb1e0

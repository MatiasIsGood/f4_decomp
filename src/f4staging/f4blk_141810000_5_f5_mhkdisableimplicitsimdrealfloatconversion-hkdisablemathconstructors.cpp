// src/f4staging/f4blk_141810000_5_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141815ec0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141815ec0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok hkStridedVertices (vertex stream view)
struct hkStridedVertices
{
    hkStridedVertices() {}
    hkStridedVertices(const hkArrayBase<hkVector4f>& vertices) { set(vertices.begin(), vertices.getSize()); }

    void set(const hkVector4f* vertices, int numVertices)
    {
        m_vertices = reinterpret_cast<const float*>(vertices);
        m_numVertices = numVertices;
        m_striding = sizeof(hkVector4f);
    }

    const float* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHullImpl;

// src: PC_PDB_2019 (class, base, members and size)
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };

    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };

    struct Vertex;
    struct Triangle;
    struct IUserObject;

    int build(const hkStridedVertices& points, const BuildConfig& config);
    // Q14: inline array overload; its scoped strided view lets every case share one stack slot
    inline int build(const hkArrayBase<hkVector4f>& points, const BuildConfig& config)
    {
        hkStridedVertices stridedPoints;
        stridedPoints.set(points.begin(), points.getSize());
        return build(stridedPoints, config);
    }
    void buildIndices(float weldTolerance, hkBool keepPositions);
    hkResult buildMassProperties();
    int getDimensions() const;
    const hkVector4f& getProjectionPlane() const;
    int getNumVertices() const;
    Vertex* getFirstVertex() const;
    Vertex* getNext(const Vertex* vertex) const;
    const hkVector4f& getSourcePosition(const Vertex* vertex) const;
    int getNumTriangles() const;
    Triangle* getFirstTriangle() const;
    Triangle* getNext(const Triangle* triangle) const;
    hkVector4f getPlaneEquation(const Triangle* triangle) const;
    Vertex* getVertex(const Triangle* triangle, int index) const;
    const hkVector4f& getCentroid() const;
    void fetchPositions(Inputs inputs, hkArray<hkVector4f, hkContainerHeapAllocator>& positionsOut) const;
    hkBool expandByPlanarMargin(float margin);

    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// Stand-in for the hull implementation: the vertex list head and the cached state flags.
struct hkgpConvexHullImplVertex
{
    hkgpConvexHullImplVertex* m_prev;
    hkgpConvexHullImplVertex* m_next;
    hkVector4f m_source;
};

struct hkgpConvexHullImplList
{
    void* m_allocator;
    hkgpConvexHullImplVertex* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

struct hkgpConvexHullImplMesh : public hkReferencedObject
{
    hkgpConvexHullImplList m_vertices;
    hkgpConvexHullImplList m_triangles;
};

class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};

class hkgpConvexHullImpl
{
public:
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    hkgpConvexHullImplMesh m_mesh;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    hkInt32 m_dimensions;
    hkInt32 m_pid;
    hkUint32 m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

static_assert(sizeof(hkgpConvexHull::BuildConfig) == 16, "BuildConfig layout");
static_assert(sizeof(hkgpConvexHull) == 40, "hkgpConvexHull layout");
static_assert(offsetof(hkgpConvexHullImpl, m_mesh) == 0x18, "impl mesh");
static_assert(offsetof(hkgpConvexHullImpl, m_dimensions) == 0x1e0, "impl dimensions");
static_assert(offsetof(hkgpConvexHullImpl, m_hasMassProperties) == 0x1ec, "impl mass flag");
static_assert(offsetof(hkgpConvexHullImpl, m_hasIndexing) == 0x1ee, "impl indexing flag");

// Q14: same-unit accessor bodies (each equal to the game's own 8-11 byte accessor); knowing they only read lets the
// caller keep the fresh array's capacity and the impl pointer across the calls
int hkgpConvexHull::getDimensions() const
{
    return m_data->m_dimensions;
}

int hkgpConvexHull::getNumVertices() const
{
    return m_data->m_mesh.m_vertices.m_numUsed;
}

int hkgpConvexHull::getNumTriangles() const
{
    return m_data->m_mesh.m_triangles.m_numUsed;
}

// src: PC_PDB_2019 0x141815ec0
hkBool hkgpConvexHull::expandByPlanarMargin(float margin)
{
    // Q14: the cached state goes through a named impl pointer; the single-point case reads m_data again
    hkgpConvexHullImpl* data = m_data;
    const BuildConfig config = data->m_config;
    const bool hasIndexing = data->m_hasIndexing;
    const bool hasMassProperties = data->m_hasMassProperties;
    const hkSimdFloat32 halfMargin = hkSimdFloat32::fromFloat(margin) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    switch (getDimensions())
    {
    case 0:
        {
            hkArray<hkVector4f> vertices;
            const hkVector4f center = m_data->m_mesh.m_vertices.m_used->m_source;
            vertices.setSize(6);
            vertices[0].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_1000>(), halfMargin);
            vertices[1].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_1000>(), -halfMargin);
            vertices[2].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_0100>(), halfMargin);
            vertices[3].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_0100>(), -halfMargin);
            vertices[4].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_0010>(), halfMargin);
            vertices[5].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_0010>(), -halfMargin);
            build(vertices, config);
        }
        break;
    case 1:
        {
            hkArray<hkVector4f> vertices;
            vertices.reserve(10);
            fetchPositions(SOURCE_VERTICES, vertices);
            hkVector4f a = vertices[0];
            hkVector4f b = vertices[1];
            hkVector4f axis; axis.setSub(b, a);
            hkVector4f p0; hkVector4Util::calculatePerpendicularVector(axis, p0);
            hkVector4f p1; p1.setCross(axis, p0);
            p0.normalize<3>();
            p0.mul(halfMargin);
            p1.normalize<3>();
            p1.mul(halfMargin);
            vertices.expandOne().setAdd(a, p0);
            vertices.expandOne().setSub(a, p0);
            vertices.expandOne().setAdd(a, p1);
            vertices.expandOne().setSub(a, p1);
            vertices.expandOne().setAdd(b, p0);
            vertices.expandOne().setSub(b, p0);
            vertices.expandOne().setAdd(b, p1);
            vertices.expandOne().setSub(b, p1);
            build(vertices, config);
        }
        break;
    case 2:
        {
            hkArray<hkVector4f> vertices;
            const hkVector4f centroid = getCentroid();
            const hkVector4f plane = getProjectionPlane();
            vertices.reserve(getNumVertices() * 3);
            fetchPositions(SOURCE_VERTICES, vertices);
            const hkSimdFloat32 sMargin = hkSimdFloat32::fromFloat(margin);
            for (const Vertex* vertex = getFirstVertex(); vertex; vertex = getNext(vertex))
            {
                const hkVector4f& position = getSourcePosition(vertex);
                vertices.expandOne().setAddMul(position, plane, sMargin);
                vertices.expandOne().setAddMul(position, plane, -sMargin);
            }
            if (build(vertices, config) != 3)
            {
                vertices.clear();
                vertices.pushBack(centroid);
                build(vertices, config);
                return expandByPlanarMargin(margin);
            }
        }
        break;
    case 3:
        {
            hkArray<hkVector4f> vertices;
            vertices.reserve(getNumTriangles() * 3 * 2);
            fetchPositions(SOURCE_VERTICES, vertices);
            const hkSimdFloat32 sMargin = hkSimdFloat32::fromFloat(margin);
            for (const Triangle* triangle = getFirstTriangle(); triangle; triangle = getNext(triangle))
            {
                const hkVector4f plane = getPlaneEquation(triangle);
                if (plane.isNormalized<3>())
                {
                    const hkVector4f& trianglePlane = plane;
                    const hkSimdFloat32& marginStep = sMargin;
                    hkVector4f offset; offset.setMul(trianglePlane, marginStep);
                    for (int i = 0; i < 3; ++i)
                    {
                        const hkVector4f& position = getSourcePosition(getVertex(triangle, i));
                        vertices.expandOne().setAdd(offset, position);
                    }
                }
            }
            build(vertices, config);
        }
        break;
    default:
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid dimemsions for that operation";
            if (hkError::messageError(0x172cdf48, assertBuf, "GeometryProcessing\\ConvexHull\\hkgpConvexHull.cpp", 1304))
            {
                __debugbreak();
            }
        }
    }

    if (getDimensions() == 3)
    {
        if (hasIndexing)
        {
            buildIndices(0.99999f, false);
        }
        if (hasMassProperties)
        {
            buildMassProperties();
        }
        return true;
    }
    return false;
}
}   // namespace f4m_141815ec0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

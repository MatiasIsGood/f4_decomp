// src/f4staging/f4blk_141810000_6_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141816980
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("g_intVectorConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkVAR_UNROLL")
namespace f4m_141816980 {
// The Havok 2014.1.0 build of the game disables the math constructors, the old vector interface and the implicit
// SIMD to float conversions for this unit.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define g_vectorfConstants DAT_143828450
#define g_intVectorConstants DAT_142dcccf0
#undef g_vectorfConstants
#undef g_intVectorConstants

extern "C" const char DAT_142dcb198[];
extern "C" const char DAT_142dcb1b0[];
extern "C" const char DAT_142dcb200[];

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h
#define hkVAR_UNROLL(x, c) do { { const int hkI = 0 % (x); if (0 < (x)) { c; } } { const int hkI = 1 % (x); if (1 < (x)) { c; } } { const int hkI = 2 % (x); if (2 < (x)) { c; } } { const int hkI = 3 % (x); if (3 < (x)) { c; } } } while (0)

namespace hkAabbUtil
{
void calcAabb(const hkVector4f* points, int numPoints, hkAabb& aabbOut);
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    // Q14: forced inline; without it the target is 8690 B, 4204 differing bytes.
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    // Q14: forced inline; without it the target is 8386 B, 7537 differing bytes.
    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/hkStridedVertices.h
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;

    hkStridedVertices(const hkArrayBase<hkVector4>& vertices) { set(vertices); }

    inline void set(const hkArrayBase<hkVector4>& vertices) { set(vertices.begin(), vertices.getSize()); }

    template <typename T>
    inline void set(const T* vertices, int numVertices)
    {
        m_vertices = (const hkReal*)vertices;
        m_numVertices = numVertices;
        m_striding = sizeof(T);
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Sphere/hkSphere.h
class hkSphere
{
public:
    hkSphere() {}

    inline void setPosition(const hkVector4& newPos) { m_pos.setXYZ(newPos); }
    inline void setRadius(hkSimdRealParameter newRadius) { m_pos.setW(newRadius); }

protected:
    hkVector4 m_pos;
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
class hkgpTopology
{
public:
    typedef hkUlong Uid;

    template <typename T>
    static void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    template <typename T>
    static void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }

    public:
        Edge() {}
        Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        TRIANGLE* triangle() const { return (m_triangle); }
        tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h
namespace hkGeometryProcessing
{
template <typename T, const int N, typename ALLOCATOR = hkContainerHeapAllocator>
struct PoolAllocator
{
    struct Pool;

private:
    Pool* m_firstPool;
};
}

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
        public:
            T* next() const { return (m_next); }

            Item() : BASE() {}

        private:
            T* m_next;
            T* m_prev;
        };

        T* getFirst() const { return (m_used); }
        int getSize() const { return (m_numUsed); }

    private:
        ALLOCATOR m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        VERTEX vertex(int i) const { return (m_vertices[i]); }
        VERTEX& vertex(int i) { return (m_vertices[i]); }
        Uid link(int i) const { return (m_links[i]); }
        Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    virtual ~hkgpAbstractMesh();
    virtual void reset();

    hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase> m_vertices;
    hkgpAbstractMeshDefinitions::List<TRIANGLE, typename TRIANGLE::tBase> m_triangles;
};

class hkgpConvexHullImpl;
class hkFourTransposedPointsf;

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        hkReal m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };

    struct AbsoluteScaleConfig
    {
        enum Method
        {
            SKM_VERTICES,
            SKM_PLANES,
            SKM_CLAMPED_PLANES,
            NUM_METHODS
        };

        Method m_method;
        hkReal m_minComDistance;
        hkReal m_featurePreservationFactor;
    };

    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };

    struct IUserObject;

    struct Vertex
    {
    };

    struct Triangle
    {
    };

    virtual ~hkgpConvexHull();

    int build(const hkVector4* points, int numPoints, const BuildConfig& config);
    int buildPlanar(const hkVector4* points, int numPoints, const hkVector4& plane, const BuildConfig& config);
    int buildFromPlanes(const hkVector4* planes, int numPlanes, const BuildConfig& config);
    int buildFromPlanes(const hkVector4* planes, int numPlanes, const hkVector4& projectionPlane, const BuildConfig& config);
    int buildFromDiscs(const hkVector4* planes, hkSphere* boundingSpheres, int numPlanes, const BuildConfig& config);
    hkReal absoluteScale(const hkReal offset, const AbsoluteScaleConfig& config);
    void buildIndices(hkReal minCosAngle, hkBool forceRebuild);
    hkResult buildMassProperties();
    int getNumPlanes() const;
    const hkVector4& getPlane(int index) const;
    int getIndex(const Vertex* vertex) const;
    Triangle* getNext(const Triangle* triangle) const;
    int getPlaneIndex(const Triangle* triangle) const;
    Vertex* getVertex(const Triangle* triangle, int index) const;
    hkSimdReal getMinimumDistanceFromPlane(const hkVector4& plane) const;
    const hkVector4& getCentroid() const;
    const hkVector4& getCenterOfMass() const;
    void fetchPositions(Inputs inputs, hkArray<hkVector4>& positions) const;

    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// The members of hkgpConvexHull that this file carries as second bodies, under their addresses.
int FUN_141811b90(hkgpConvexHull* self, const hkStridedVertices& points, const hkgpConvexHull::BuildConfig& config); // build
int FUN_141811d50(hkgpConvexHull* self, const hkStridedVertices& points, const hkVector4& plane, const hkgpConvexHull::BuildConfig& config); // buildPlanar
hkgpConvexHull::BuildConfig& FUN_141818f50(hkgpConvexHull* self); // getConfiguration
int FUN_141818f60(const hkgpConvexHull* self); // getDimensions
const hkVector4& FUN_141819290(const hkgpConvexHull* self); // getProjectionPlane
int FUN_141819440(const hkgpConvexHull* self); // getNumVertices
hkgpConvexHull::Vertex* FUN_141819450(const hkgpConvexHull* self); // getFirstVertex
hkgpConvexHull::Vertex* FUN_141819520(const hkgpConvexHull* self, const hkgpConvexHull::Vertex* vertex); // getNext
const hkVector4& FUN_141819590(const hkgpConvexHull* self, const hkgpConvexHull::Vertex* vertex); // getSourcePosition
hkgpConvexHull::Triangle* FUN_1418195b0(const hkgpConvexHull* self); // getFirstTriangle

// src: PDB 1.10.155 (class and members)
class hkgpConvexHullImpl
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle> tBase;
        Edge() {}
        Edge(Triangle* t, int i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid id) : tBase(id) {}
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        typedef hkgpConvexHull::Vertex tBase;
        hkVector4 m_source;
        int m_x[3];
        hkReal m_scratch;
        int m_refs;
        int m_index;
    };

    struct Plane
    {
        int m_c[3];
        hkInt64 m_d;
        int m_index;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        typedef hkgpConvexHull::Triangle tBase;
        Plane m_plane;
        int m_pid;
        int m_index;
    };

    // Q14: forced inline; without it the target is 8706 B, 8327 differing bytes.
    __forceinline void mustHaveIndex() const
    {
        if (!m_hasIndexing)
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << DAT_142dcb198 << m_uid << DAT_142dcb1b0;
            if (hkError::messageError(0x79f9d886, assertBuf, DAT_142dcb200, 358))
                __debugbreak();
        }
    }

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    hkgpAbstractMesh<Edge, Vertex, Triangle> m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4 m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4 m_projectionAxis;
    hkVector4 m_projectionPlane;
    hkVector4 m_origin;
    hkVector4 m_scale;
    hkVector4 m_scaleInv;
    hkTransform m_localTransform;
    hkVector4 m_inertia;
    hkMatrix3 m_inertiaMatrix;
    hkSimdReal m_volume;
    hkSimdReal m_surface;
    int m_dimensions;
    int m_pid;
    hkUint32 m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};
static_assert(offsetof(hkgpConvexHullImpl, m_projectionPlane) == 0x100, "m_projectionPlane");
static_assert(offsetof(hkgpConvexHullImpl, m_dimensions) == 0x1e0, "m_dimensions");
static_assert(offsetof(hkgpConvexHullImpl, m_hasIndexing) == 0x1ee, "m_hasIndexing");
static_assert(sizeof(hkgpConvexHullImpl) == 0x1f0, "hkgpConvexHullImpl");
static_assert(sizeof(hkgpConvexHullImpl::Vertex) == 0x40, "Vertex");
static_assert(sizeof(hkgpConvexHullImpl::Triangle) == 0x68, "Triangle");

namespace
{
// src: PDB 1.10.155 (class and members)
struct VertexInfo
{
    VertexInfo()
        : m_numPlanes(0)
        , m_determinant(hkSimdReal::getConstant<HK_QUADREAL_0>())
    {
    }

    // Q14: forced inline; without it the target is 8082 B, 6672 differing bytes.
    __forceinline void calculateDeterminant(const hkgpConvexHull* __restrict hull)
    {
        hkVector4 cross;
        cross.setCross(hull->getPlane(m_planeIndices[0]), hull->getPlane(m_planeIndices[1]));
        m_determinant = cross.dot<3>(hull->getPlane(m_planeIndices[2]));
        m_absDeterminant.setAbs(m_determinant);
    }

    // Q14: forced inline; without it the target is 7058 B, 6664 differing bytes.
    template <int INDEX>
    __forceinline void tryMaximizeDeterminant(const hkgpConvexHull* __restrict hull, const int planeIndex)
    {
        VertexInfo variantInfo = *this;
        variantInfo.m_planeIndices[INDEX] = planeIndex;
        variantInfo.calculateDeterminant(hull);
        if (variantInfo.m_absDeterminant > m_absDeterminant)
        {
            *this = variantInfo;
        }
    }

    int m_numPlanes;
    int m_planeIndices[3];
    hkSimdReal m_determinant;
    hkSimdReal m_absDeterminant;
};

// Q14: forced inline; without it the target is 6059 B, 5705 differing bytes.
// Q14: grows a box given its two corners; the helper and its name are ours. With hkAabb::includePoint the maximum is
// loaded before the minimum is stored.
inline void _includePoint(hkVector4& minimum, hkVector4& maximum, const hkVector4& point)
{
    minimum.setMin(minimum, point);
    maximum.setMax(maximum, point);
}

template <int I, int N>
__forceinline void _calcSideInfo(const hkgpConvexHull* __restrict hull, hkgpConvexHull::Triangle* __restrict triangle,
                                 hkMxVector<N>& sides, hkVector4& edgeMask, VertexInfo* __restrict vertexInfos)
{
    const hkgpConvexHullImpl::Edge halfEdge(static_cast<hkgpConvexHullImpl::Triangle*>(triangle), I);

    hkVector4 span;
    span.setSub(FUN_141819590(hull, halfEdge.end()), FUN_141819590(hull, halfEdge.start()));
    sides.template setVector<I>(span);

    const hkgpConvexHull::Triangle* adjacent = halfEdge.link().triangle();
    const int facePlane = hull->getPlaneIndex(triangle);
    const int startIndex = halfEdge.start()->m_index;

    const int adjacentPlane = hull->getPlaneIndex(adjacent);
    if (adjacentPlane != facePlane)
    {
        edgeMask.template setComponent<I>(hkSimdReal::getConstant<HK_QUADREAL_1>());
    }

    VertexInfo& startInfo = vertexInfos[startIndex];
    switch (startInfo.m_numPlanes)
    {
    case 2:
        if (startInfo.m_planeIndices[0] == facePlane || startInfo.m_planeIndices[1] == facePlane)
        {
            break;
        }
        startInfo.m_planeIndices[startInfo.m_numPlanes++] = facePlane;
        startInfo.calculateDeterminant(hull);
        break;

    case 1:
        if (startInfo.m_planeIndices[0] == facePlane)
        {
            break;
        }
        // fall through
    case 0:
        startInfo.m_planeIndices[startInfo.m_numPlanes++] = facePlane;
        break;

    default:
        if (startInfo.m_planeIndices[0] == facePlane || startInfo.m_planeIndices[1] == facePlane
            || startInfo.m_planeIndices[2] == facePlane)
        {
            break;
        }
        hkVAR_UNROLL(3, startInfo.tryMaximizeDeterminant<hkI>(hull, facePlane));
        break;
    }
}
}

// src: PC_PDB_2019 0x141811b90 (hkgpConvexHull::build)
// @f4-second-body 0x141811b90
int FUN_141811b90(hkgpConvexHull* self, const hkStridedVertices& points, const hkgpConvexHull::BuildConfig& config)
{
    const bool isStridingReal = points.m_striding == sizeof(hkVector4);
    const bool isAlignedReal = (hkUlong(points.m_vertices) & 15) == 0;
    if (isStridingReal && isAlignedReal)
    {
        return self->build((const hkVector4*)points.m_vertices, points.m_numVertices, config);
    }
    else
    {
        const hkReal* pointer = points.m_vertices;
        hkArray<hkVector4> set;
        set.setSize(points.m_numVertices);
        for (int i = 0; i < points.m_numVertices; ++i, pointer = hkAddByteOffsetConst(pointer, points.m_striding))
        {
            set[i].load<3, HK_IO_NATIVE_ALIGNED>(pointer);
            set[i].zeroComponent<3>();
        }
        return self->build(set.getSize() ? &set[0] : 0, set.getSize(), config);
    }
}

// src: PC_PDB_2019 0x141811d50 (hkgpConvexHull::buildPlanar)
// @f4-second-body 0x141811d50
int FUN_141811d50(hkgpConvexHull* self, const hkStridedVertices& points, const hkVector4& plane, const hkgpConvexHull::BuildConfig& config)
{
    if (points.m_striding == sizeof(hkVector4))
    {
        return self->buildPlanar((const hkVector4*)points.m_vertices, points.m_numVertices, plane, config);
    }
    else
    {
        const hkReal* pointer = points.m_vertices;
        hkArray<hkVector4> set;
        set.setSize(points.m_numVertices);
        for (int i = 0; i < points.m_numVertices; ++i, pointer = hkAddByteOffsetConst(pointer, points.m_striding))
        {
            set[i].load<3, HK_IO_NATIVE_ALIGNED>(pointer);
            set[i].zeroComponent<3>();
        }
        return self->buildPlanar(set.getSize() ? &set[0] : 0, set.getSize(), plane, config);
    }
}

// src: PC_PDB_2019 0x141816980
hkReal hkgpConvexHull::absoluteScale(const hkReal offset, const AbsoluteScaleConfig& config)
{
    m_data->mustHaveIndex();

    const hkVector4 center = m_data->m_hasMassProperties ? getCenterOfMass() : getCentroid();
    const hkSimdReal minDistance = hkSimdReal::fromFloat(config.m_minComDistance);
    hkSimdReal margin;
    margin.setZero();
    hkSimdReal scale;
    scale.setFromFloat(offset);

    hkArray<hkVector4> originalVertices;
    fetchPositions(INTERNAL_VERTICES, originalVertices);
    hkAabb originalAabb;
    hkAabbUtil::calcAabb(originalVertices.begin(), originalVertices.getSize(), originalAabb);

    switch (config.m_method)
    {
    case AbsoluteScaleConfig::SKM_VERTICES:
    {
        if (scale.isLessZero())
        {
            for (Vertex* vertex = FUN_141819450(this); vertex; vertex = FUN_141819520(this, vertex))
            {
                const hkSimdReal distance = FUN_141819590(this, vertex).distanceTo(center);
                if (distance.isLess(-scale))
                {
                    scale = -distance;
                }
            }
        }

        hkArray<hkVector4> newVertices;
        newVertices.reserveExactly(FUN_141819440(this));
        for (Vertex* vertex = FUN_141819450(this); vertex; vertex = FUN_141819520(this, vertex))
        {
            hkVector4 direction;
            direction.setSub(FUN_141819590(this, vertex), center);
            const hkSimdReal length = direction.length<3>();
            if (length.isGreater(minDistance))
            {
                hkSimdReal newLength = length + scale;
                if (newLength.isLess(minDistance))
                {
                    newLength = minDistance;
                }
                hkSimdReal ratio;
                ratio.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(newLength, length);
                direction.mul(ratio);
                direction.add(center);
                newVertices.pushBack(direction);
            }
            else
            {
                newVertices.pushBack(FUN_141819590(this, vertex));
            }
        }
        if (FUN_141818f60(this) == 2)
        {
            FUN_141811d50(this, newVertices, FUN_141819290(this), FUN_141818f50(this));
        }
        else
        {
            FUN_141811b90(this, newVertices, FUN_141818f50(this));
        }
    }
    break;

    case AbsoluteScaleConfig::SKM_CLAMPED_PLANES:
    {
        margin = minDistance;

        hkSimdReal preservation;
        preservation.setClampedZeroOne(hkSimdReal::fromFloat(config.m_featurePreservationFactor));

        hkSimdReal planeDepth = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        if (scale.isLessZero())
        {
            for (int i = 0, n = getNumPlanes(); i < n; ++i)
            {
                const hkSimdReal depth = -getMinimumDistanceFromPlane(getPlane(i));
                planeDepth.setMin(planeDepth, depth);
            }
            planeDepth.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_4>());
        }

        const hkBool32 limitByEdges = scale.isLess(-planeDepth);
        const hkBool32 limitByVertices = preservation.isGreaterZero();
        if (limitByEdges || limitByVertices)
        {
            const hkSimdReal minArea = hkSimdReal::fromFloat(hkReal(1e-5f));
            hkVector4 maxVector;
            maxVector.setAll(hkSimdReal::getConstant<HK_QUADREAL_MAX>());
            const int vertexCount = FUN_141819440(this);

            hkLocalArray<VertexInfo> vertexInfos(vertexCount);
            vertexInfos.setSize(vertexCount);

            hkSimdReal edgeLimit;
            edgeLimit.setAbs(scale);
            for (Triangle* triangle = FUN_1418195b0(this); triangle; triangle = getNext(triangle))
            {
                hkMxVector<4> edgeVectors;
                edgeVectors.setZero();
                hkVector4 boundaryMask;
                boundaryMask.setZero();
                hkVAR_UNROLL(3, (_calcSideInfo<hkI, 4>(this, triangle, edgeVectors, boundaryMask, &vertexInfos[0])));

                if (limitByEdges)
                {
                    const int boundaryCount = int(boundaryMask.horizontalAdd<3>().getReal());
                    if (boundaryCount)
                    {
                        hkMxReal<4> lengths;
                        edgeVectors.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(lengths);
                        hkVector4 sideLengths = hkVector4::getZero();
                        hkVAR_UNROLL(3, sideLengths.setComponent<hkI>(lengths.getReal<hkI>()));

                        hkSimdReal semiperimeter;
                        semiperimeter.setMul(sideLengths.horizontalAdd<3>(), hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
                        hkSimdReal triangleArea;
                        {
                            hkVector4 remainder;
                            remainder.setAll(semiperimeter);
                            remainder.sub(sideLengths);
                            triangleArea = remainder.horizontalMul<4>();
                            triangleArea = triangleArea.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
                        }
                        if (triangleArea.isLess(minArea))
                        {
                            continue;
                        }

                        const hkVector4Comparison isBoundary = boundaryMask.greaterZero();
                        switch (boundaryCount)
                        {
                        case 3:
                        {
                            hkSimdReal discRadius;
                            discRadius.setDiv(triangleArea, semiperimeter);
                            edgeLimit.setMin(edgeLimit, discRadius);
                            break;
                        }
                        case 2:
                        {
                            sideLengths.zeroIfFalse(isBoundary);
                            hkSimdReal altitude;
                            altitude.setDiv(triangleArea, sideLengths.horizontalMax<3>());
                            edgeLimit.setMin(edgeLimit, altitude);
                            break;
                        }
                        case 1:
                        {
                            sideLengths.setSelect(isBoundary, sideLengths, maxVector);
                            const hkSimdReal shortest = sideLengths.horizontalMin<3>();
                            edgeLimit.setMin(edgeLimit, shortest);
                            break;
                        }
                        }
                    }
                }
            }

            if (limitByEdges)
            {
                const hkVector4Comparison isDeeper = planeDepth.greater(edgeLimit);
                scale.setSelect(isDeeper, -planeDepth, -edgeLimit);
            }

            if (limitByVertices)
            {
                hkSimdReal vertexLimit = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
                for (Vertex* vertex = FUN_141819450(this); vertex; vertex = FUN_141819520(this, vertex))
                {
                    const int index = getIndex(vertex);
                    const VertexInfo vertexInfo = vertexInfos[index];
                    if (vertexInfo.m_numPlanes < 3)
                    {
                        continue;
                    }

                    hkMxVector<3> planes;
                    hkVAR_UNROLL(3, planes.setVector<hkI>(getPlane(vertexInfo.m_planeIndices[hkI])));
                    if (vertexInfo.m_absDeterminant.isGreater(hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
                    {
                        hkVector4 position;
                        position.setXYZ_W(FUN_141819590(this, vertex), hkSimdReal::getConstant<HK_QUADREAL_1>());

                        hkMxVector<3> crosses;
                        {
                            hkMxVector<3> next;
                            next.setVectorPermutation<hkMxVectorPermutation::SHIFT_LEFT_CYCLIC>(planes);
                            hkMxVector<3> previous;
                            previous.setVectorPermutation<hkMxVectorPermutation::SHIFT_RIGHT_CYCLIC>(planes);
                            crosses.setCross(next, previous);
                        }

                        hkVector4 direction;
                        {
                            hkMxVector<3> weighted;
                            {
                                hkVector4 offsets;
                                offsets.setZero();
                                hkVAR_UNROLL(3, offsets.setComponent<hkI>(planes.getVector<hkI>().getW()));
                                weighted.setAsBroadcast(offsets);
                                weighted.mul(crosses);
                            }
                            hkVector4 crossSum;
                            crosses.reduceAdd(crossSum);
                            hkVector4 weightedSum;
                            weighted.reduceAdd(weightedSum);
                            hkVector4 scaledPosition;
                            scaledPosition.setMul(position, vertexInfo.m_determinant);
                            weightedSum.add(scaledPosition);
                            direction.setSub(crossSum, weightedSum);
                        }

                        {
                            hkSimdReal factor = direction.lengthSquared<3>();
                            factor.setMul(factor.sqrtInverse(), hkSimdReal::fromFloat(offset));
                            direction.mul(factor);
                            direction.add(position);
                            direction.setW(hkSimdReal::getConstant<HK_QUADREAL_1>());
                        }
                        hkSimdReal distance;
                        distance = direction.dot<4>(planes.getVector<0>());
                        distance.setAbs(distance);
                        vertexLimit.setMin(vertexLimit, distance);
                    }
                }

                hkSimdReal magnitude;
                magnitude.setAbs(scale);
                vertexLimit.setInterpolate(magnitude, vertexLimit, preservation);
                const hkVector4Comparison isSmaller = vertexLimit.less(magnitude);
                vertexLimit.setFlipSign(vertexLimit, scale);
                scale.setSelect(isSmaller, vertexLimit, scale);
            }

            if (scale.isEqualZero())
            {
                return 0.0f;
            }
        }
    }
    // fall through
    case AbsoluteScaleConfig::SKM_PLANES:
    {
        if (scale.isLessZero())
        {
            for (int i = 0; i < getNumPlanes(); ++i)
            {
                const hkVector4 facet = getPlane(i);
                const hkSimdReal distance = margin + facet.dot4xyz1(center);
                scale.setMax(distance, scale);
            }
            if (scale.isGreaterEqualZero())
            {
                return 0.0f;
            }
        }

        hkLocalArray<hkVector4> newPlanes(getNumPlanes());
        for (int i = 0, n = getNumPlanes(); i < n; ++i)
        {
            hkVector4 facet = getPlane(i);
            const hkSimdReal distance = minDistance + facet.dot4xyz1(center);
            hkSimdReal planeOffset;
            planeOffset.setMax(scale, distance);
            facet.setW(facet.getW() - planeOffset);
            newPlanes.pushBack(facet);
        }

        if (FUN_141818f60(this) == 2)
        {
            buildFromPlanes(&newPlanes[0], newPlanes.getSize(), FUN_141819290(this), FUN_141818f50(this));
        }
        else
        {
            const int shiftedCount = newPlanes.getSize();
            if (shiftedCount > 16 && scale.isLessZero())
            {
                hkAabb noBounds;
                noBounds.setEmpty();
                hkArray<hkAabb>::Temp faceBounds(shiftedCount, noBounds);
                for (Triangle* triangle = FUN_1418195b0(this); triangle; triangle = getNext(triangle))
                {
                    const int facePlane = getPlaneIndex(triangle);
                    // Q14: the three named points and the box reference below fix operand orders (compiler symbol numbering).
                    const hkVector4& point0 = FUN_141819590(this, getVertex(triangle, 0));
                    _includePoint(faceBounds[facePlane].m_min, faceBounds[facePlane].m_max, point0);
                    const hkVector4& point1 = FUN_141819590(this, getVertex(triangle, 1));
                    _includePoint(faceBounds[facePlane].m_min, faceBounds[facePlane].m_max, point1);
                    const hkVector4& point2 = FUN_141819590(this, getVertex(triangle, 2));
                    _includePoint(faceBounds[facePlane].m_min, faceBounds[facePlane].m_max, point2);
                }

                hkArray<hkSphere>::Temp discs(shiftedCount);
                for (int i = 0; i < shiftedCount; ++i)
                {
                    hkVector4 faceCenter;
                    const hkAabb& bounds = faceBounds[i];
                    bounds.getCenter(faceCenter);
                    const hkSimdReal distance = newPlanes[i].dot4xyz1(faceCenter);
                    faceCenter.setAddMul(faceCenter, newPlanes[i], -distance);
                    discs[i].setPosition(faceCenter);
                    hkVector4 halfSize;
                    bounds.getHalfExtents(halfSize);
                    const hkSimdReal discRadius = halfSize.length<3>();
                    discs[i].setRadius(discRadius + hkSimdReal::getConstant<HK_QUADREAL_EPS>());
                }
                buildFromDiscs(&newPlanes[0], &discs[0], shiftedCount, FUN_141818f50(this));
            }
            else
            {
                buildFromPlanes(&newPlanes[0], shiftedCount, FUN_141818f50(this));
            }
        }
    }
    break;
    }

    bool isOutside = false;
    if (scale.isLessZero())
    {
        hkArray<hkVector4> newVertices;
        fetchPositions(INTERNAL_VERTICES, newVertices);
        for (int i = 0; i < newVertices.getSize(); ++i)
        {
            if (!originalAabb.containsPoint(newVertices[i]))
            {
                isOutside = true;
                break;
            }
        }
        if (isOutside)
        {
            FUN_141811b90(this, originalVertices, FUN_141818f50(this));
        }
        if (FUN_141819440(this) == 0)
        {
            FUN_141811b90(this, originalVertices, FUN_141818f50(this));
        }
    }

    if (!isOutside && scale.isLessZero() && FUN_141819440(this) > originalVertices.getSize())
    {
        hkArray<hkVector4> newVertices;
        fetchPositions(INTERNAL_VERTICES, newVertices);
        const hkIntVector increment = hkIntVector::getConstant<HK_QUADINT_1>();
        hkArray<int>::Temp validVertexIndices;
        for (int i = 0; i < originalVertices.getSize(); ++i)
        {
            hkSimdReal bestDistance = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
            hkIntVector bestIndex;
            bestIndex.splatImmediate32<-1>();
            hkIntVector candidate;
            candidate.setZero();
            int vertexIndex = -1;
            for (int j = 0; j < newVertices.getSize(); ++j)
            {
                hkVector4 difference;
                difference.setSub(originalVertices[i], newVertices[j]);
                const hkSimdReal distance = difference.lengthSquared<3>();
                const hkVector4Comparison isCloser = distance.less(bestDistance);
                bestDistance.setSelect(isCloser, distance, bestDistance);
                bestIndex.setSelect(isCloser, candidate, bestIndex);
                candidate.setAddS32(candidate, increment);
            }
            bestIndex.store<1, HK_IO_NATIVE_ALIGNED>((hkUint32*)&vertexIndex);
            if (validVertexIndices.indexOf(vertexIndex) == -1)
            {
                validVertexIndices.pushBack(vertexIndex);
            }
        }
        {
            hkArray<hkVector4>::Temp validVertices(validVertexIndices.getSize());
            for (int i = 0; i < validVertexIndices.getSize(); ++i)
            {
                validVertices[i] = newVertices[validVertexIndices[i]];
            }
            FUN_141811b90(this, validVertices, FUN_141818f50(this));
        }
    }

    buildMassProperties();
    buildIndices(0.99999f, false);
    return scale.getReal();
}

// src: PC_PDB_2019 0x141818f50 (hkgpConvexHull::getConfiguration)
// @f4-second-body 0x141818f50
hkgpConvexHull::BuildConfig& FUN_141818f50(hkgpConvexHull* self)
{
    return self->m_data->m_config;
}

// src: PC_PDB_2019 0x141818f60 (hkgpConvexHull::getDimensions)
// @f4-second-body 0x141818f60
int FUN_141818f60(const hkgpConvexHull* self)
{
    return self->m_data->m_dimensions;
}

// src: PC_PDB_2019 0x141819290 (hkgpConvexHull::getProjectionPlane)
// @f4-second-body 0x141819290
const hkVector4& FUN_141819290(const hkgpConvexHull* self)
{
    return self->m_data->m_projectionPlane;
}

// src: PC_PDB_2019 0x141819440 (hkgpConvexHull::getNumVertices)
// @f4-second-body 0x141819440
int FUN_141819440(const hkgpConvexHull* self)
{
    return self->m_data->m_mesh.m_vertices.getSize();
}

// src: PC_PDB_2019 0x141819450 (hkgpConvexHull::getFirstVertex)
// @f4-second-body 0x141819450
hkgpConvexHull::Vertex* FUN_141819450(const hkgpConvexHull* self)
{
    return self->m_data->m_mesh.m_vertices.getFirst();
}

// src: PC_PDB_2019 0x141819520 (hkgpConvexHull::getNext)
// @f4-second-body 0x141819520
hkgpConvexHull::Vertex* FUN_141819520(const hkgpConvexHull* self, const hkgpConvexHull::Vertex* vertex)
{
    return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->next();
}

// src: PC_PDB_2019 0x141819590 (hkgpConvexHull::getSourcePosition)
// @f4-second-body 0x141819590
const hkVector4& FUN_141819590(const hkgpConvexHull* self, const hkgpConvexHull::Vertex* vertex)
{
    return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->m_source;
}

// src: PC_PDB_2019 0x1418195b0 (hkgpConvexHull::getFirstTriangle)
// @f4-second-body 0x1418195b0
hkgpConvexHull::Triangle* FUN_1418195b0(const hkgpConvexHull* self)
{
    return self->m_data->m_mesh.m_triangles.getFirst();
}
}   // namespace f4m_141816980
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("g_intVectorConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkVAR_UNROLL")

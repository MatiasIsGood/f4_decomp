// src/f4staging/f4blk_141810000_4_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141814820
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("hkVAR_UNROLL")
namespace f4m_141814820 {
// The game's Havok build has no math constructors and no implicit SIMD to float conversions, and its hkSimdFloat32
// compares through members.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h
#define hkVAR_UNROLL(x, c) do { { const int hkI = 0 % (x); if (0 < (x)) { c; } } { const int hkI = 1 % (x); if (1 < (x)) { c; } } { const int hkI = 2 % (x); if (2 < (x)) { c; } } { const int hkI = 3 % (x); if (3 < (x)) { c; } } } while (0)

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb/hkAabbUtil.h
namespace hkAabbUtil
{
void calcAabb(const hkVector4f* points, int numPoints, hkAabb& aabbOut);
}

namespace hkAlgorithm
{
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
template <typename T>
class less
{
public:
    hkBool32 operator()(const T& a, const T& b) { return (a < b); }
};

template <typename T, typename L>
void __cdecl explicitStackQuickSort(T* pArr, int iSize, L cmpLess);

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
template <typename T>
// Q14: forced inline, kept for the bytes; 5778 B with it (exact), 5762 B without it with 3521 bytes differing
__forceinline void __cdecl explicitStackQuickSort(T* pArr, int iSize)
{
    explicitStackQuickSort(pArr, iSize, less<T>());
}
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    T* begin() { return m_data; }
    const T* begin() const { return m_data; }

protected:
    hkFixedArray() {}

    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalBuffer.h
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what = 0)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_size = capacity;
    }

    // Q14: forced inline, kept for the bytes; 5778 B with it (exact), 5778 B without it with 316 bytes differing
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size); }

    int getSize() const { return this->m_size; }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
template <class Storage>
struct hkBitFieldStorage
{
    // Q14: forced inline, kept for the bytes; 5778 B with it (exact), 5618 B without it with 4680 bytes differing
    __forceinline hkBitFieldStorage(int startBit, int numBits)
        : m_words((numBits + 31) >> 5)
        , m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }

    int getOffset() const { return 0; }

    Storage m_words;
    int m_numBits;
};

typedef hkBitFieldStorage<hkArray<hkUint32> > hkBitFieldArrayStorage;

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
struct hkBitFieldValue
{
    enum Initialized
    {
        ZERO = 0,
        ONE = 1
    };
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h and hkBitField.inl
template <class Storage>
class hkBitFieldBase
{
public:
    // Q14: forced inline, kept for the bytes; 5778 B with it (exact), 5586 B without it with 4672 bytes differing
    __forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue)
        : m_storage(0, numBits)
    {
        assignAll(initialValue);
    }

    inline ~hkBitFieldBase() {}

    void assignAll(int bitVal)
    {
        hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
    }

    int get(int index) const
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
    }

    void set(int index)
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[wordIdx] |= (1 << (index & 31));
    }

protected:
    Storage m_storage;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
class hkBitField : public hkBitFieldBase<hkBitFieldArrayStorage>
{
public:
    typedef hkBitFieldBase<hkBitFieldArrayStorage> Base;

    // Q14: forced inline, kept for the bytes; 5778 B with it (exact), 5586 B without it with 4672 bytes differing
    __forceinline hkBitField(int numBits, hkBitFieldValue::Initialized initialValue) : Base(numBits, initialValue) {}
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
        t = reinterpret_cast<T*>(uid);
    }

    template <typename T>
    static void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef TRIANGLE tTriangle;

        Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        TRIANGLE* triangle() const { return (m_triangle); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

namespace hkGeometryProcessing
{
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h
template <typename T, const int POOL_SIZE, typename ALLOC = hkContainerHeapAllocator>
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

    template <typename T, typename BASE, typename ALLOC = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
        public:
            T* next() const { return (m_next); }

        private:
            T* m_next;
            T* m_prev;
        };

        T* getFirst() const { return (m_used); }

    private:
        ALLOC m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        VERTEX vertex(int i) const { return (m_vertices[i]); }
        Uid link(int i) const { return (m_links[i]); }
        Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOC = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    virtual ~hkgpAbstractMesh();
    virtual void reset();

    hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase> m_vertices;
    hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase> m_triangles;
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

    struct IUserObject;

    struct Vertex
    {
    };

    struct Triangle
    {
    };

    virtual ~hkgpConvexHull();

    int build(const hkVector4* points, int numPoints, const BuildConfig& config);
    int buildFromDiscs(const hkVector4* planes, hkSphere* boundingSpheres, int numPlanes, const BuildConfig& config);
    hkReal mergePlanes(const hkReal tolerance);
    hkResult buildMassProperties();
    hkBool hasMassProperties() const;
    BuildConfig& getConfiguration();
    int getDimensions() const;
    int getNumPlanes() const;
    const hkVector4& getPlane(int index) const;
    int getNumVertices() const;
    int getNumTriangles() const;
    int getIndex(const Vertex* vertex) const;
    const hkVector4& getSourcePosition(const Vertex* vertex) const;
    Triangle* getFirstTriangle() const;
    Triangle* getNext(const Triangle* triangle) const;
    int getPlaneIndex(const Triangle* triangle) const;
    Vertex* getVertex(const Triangle* triangle, int index) const;
    // hkgpConvexHull::getMinWidth (PDB 1.10.155); the shared map names this address getMaxWidth.
    hkSimdReal FUN_141819940() const;
    hkSimdReal getSphericity() const;

protected:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PDB 1.10.155 (class and members)
class hkgpConvexHullImpl
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle> tBase;
        Edge(Triangle* t, int i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid id) : tBase(id) {}
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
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
        Plane m_plane;
        int m_pid;
        int m_index;
    };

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
static_assert(sizeof(hkgpConvexHullImpl) == 0x1f0, "hkgpConvexHullImpl");
static_assert(sizeof(hkgpConvexHullImpl::Vertex) == 0x40, "Vertex");
static_assert(sizeof(hkgpConvexHullImpl::Triangle) == 0x68, "Triangle");

namespace
{
// src: PDB 1.10.155 (class and members)
struct EdgeData
{
    EdgeData()
    {
        m_dist.setZero();
        m_cost = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
    }

    void addNeighboringVertex(const hkgpConvexHull* hull, const hkVector4& plane, const hkVector4& pt)
    {
        m_dist.setMax(m_dist, -plane.dot4xyz1(pt));
    }

    void computeCost(const hkgpConvexHull* hull, const hkVector4* planes, hkUint32 edge, const hkSimdReal& tol)
    {
        if (m_dist.isGreater(tol))
        {
            m_cost = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
        }
        else
        {
            const int firstPlane = edge >> 16;
            const int secondPlane = edge & 0xffff;

            hkVector4 first = planes[firstPlane];
            hkVector4 second = planes[secondPlane];

            const hkSimdReal cosAngle = first.dot<3>(second);
            if (cosAngle.isGreater(hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
            {
                m_cost.setReciprocal(cosAngle);
                m_cost.mul(m_dist);
            }
            else
            {
                m_cost = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
            }
        }
    }

    hkSimdReal m_dist;
    hkSimdReal m_cost;
};

// src: PDB 1.10.155 (name and parameters)
template <int INDEX>
inline void _insertUniqueFaceEdge(const hkgpConvexHull* hull, hkgpConvexHull::Triangle* triangle,
                                  const hkVector4* vertices, const hkUint32* faceVertices,
                                  const int* faceVerticesOffset, hkArray<hkUint32>::Temp& edgesOut,
                                  hkArray<EdgeData>::Temp& edgeDataOut, hkArray<hkSphere>::Temp& boundingSpheres,
                                  hkArray<hkVector4>::Temp& boundingPlanes)
{
    const hkgpConvexHullImpl::Edge side(static_cast<hkgpConvexHullImpl::Triangle*>(triangle), INDEX);
    hkgpConvexHullImpl::Triangle* adjacent = side.link().triangle();

    if (hull->getPlaneIndex(triangle) != hull->getPlaneIndex(adjacent))
    {
        hkUint32 firstPlane = hull->getPlaneIndex(triangle);
        hkUint32 secondPlane = hull->getPlaneIndex(adjacent);
        hkUint32 packedEdge = (firstPlane << 16) | (secondPlane & 0xffff);
        if (edgesOut.indexOf(packedEdge) == -1)
        {
            edgesOut.pushBackUnchecked(packedEdge);
            EdgeData& data = edgeDataOut.expandOne();
            for (int i = faceVerticesOffset[firstPlane]; i < faceVerticesOffset[firstPlane + 1]; ++i)
            {
                data.addNeighboringVertex(hull, hull->getPlane(secondPlane), vertices[faceVertices[i] & 0xffff]);
            }
        }
    }
}
}

// src: PC_PDB_2019 0x141814820
hkReal hkgpConvexHull::mergePlanes(const hkReal tolerance)
{
    if (tolerance < 0.0f || getDimensions() != 3)
    {
        return 0.0f;
    }

    if (!hasMassProperties())
    {
        buildMassProperties();
    }

    hkSimdReal maxDistance;
    maxDistance = FUN_141819940() * getSphericity();
    hkSimdReal maxCost;
    maxCost.setMin(hkSimdReal::fromFloat(tolerance) * hkSimdReal::getConstant<HK_QUADREAL_2>(), maxDistance);

    const int numPlanes = getNumPlanes();
    const int numTriangles = getNumTriangles();
    const int numVertices = getNumVertices();

    hkLocalBuffer<hkVector4> hullPlanes(numPlanes);
    for (int i = 0; i < numPlanes; ++i)
    {
        hullPlanes[i] = getPlane(i);
    }

    hkBitField orphanedPlanes(numPlanes, hkBitFieldValue::ZERO);

    hkArray<hkSphere>::Temp boundingSpheres;
    boundingSpheres.reserve(numPlanes);
    hkArray<hkVector4>::Temp boundingPlanes;
    boundingPlanes.reserve(numPlanes);

    hkArray<hkUint32>::Temp edges;
    edges.reserve(numTriangles * 3);
    hkArray<EdgeData>::Temp edgeData;
    edgeData.reserve(numTriangles * 3);
    hkLocalBuffer<hkVector4> positions(numVertices);

    {
        hkArray<hkUint32>::Temp faceVertices;
        faceVertices.reserve(numPlanes * 4);
        hkArray<int>::Temp faceStarts(numPlanes + 1, 0);

        for (Triangle* triangle = getFirstTriangle(); triangle; triangle = getNext(triangle))
        {
            const hkUint32 faceIndex = getPlaneIndex(triangle);
            const hkUint32 planeKey = faceIndex << 16;
            hkVAR_UNROLL(3, {
                const Vertex* corner = getVertex(triangle, hkI);
                const int cornerIndex = getIndex(corner);
                const int faceVertex = (cornerIndex & 0xffff) | planeKey;
                if (faceVertices.indexOf(faceVertex) == -1)
                {
                    positions[cornerIndex] = getSourcePosition(corner);
                    faceVertices.pushBack(faceVertex);
                    faceStarts[faceIndex + 1]++;
                }
            });
        }

        hkAlgorithm::explicitStackQuickSort(faceVertices.begin(), faceVertices.getSize());

        for (int i = 1; i < numPlanes; ++i)
        {
            faceStarts[i + 1] += faceStarts[i];
        }

        for (Triangle* triangle = getFirstTriangle(); triangle; triangle = getNext(triangle))
        {
            hkVAR_UNROLL(3, (_insertUniqueFaceEdge<hkI>(this, triangle, positions.begin(), faceVertices.begin(),
                                                        faceStarts.begin(), edges, edgeData, boundingSpheres,
                                                        boundingPlanes)));
        }
    }

    int bestEdge = -1;
    hkSimdReal bestCost = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
    for (int i = 0; i < edges.getSize(); ++i)
    {
        edgeData[i].computeCost(this, hullPlanes.begin(), edges[i], maxDistance);
        if (edgeData[i].m_cost < bestCost)
        {
            bestEdge = i;
            bestCost = edgeData[i].m_cost;
        }
    }

    if (bestCost >= maxCost)
    {
        return 0.0f;
    }

    while (bestCost < maxCost)
    {
        const hkUint32 mergedPair = edges[bestEdge];
        const int keptPlane = mergedPair >> 16;
        const int orphanedPlane = mergedPair & 0xffff;

        const hkUint32 oppositePair = (orphanedPlane << 16) | (keptPlane & 0xffff);
        const int oppositeIndex = edges.indexOf(oppositePair);

        {
            hkSimdReal inverseSum;
            inverseSum.setAdd(edgeData[oppositeIndex].m_dist, edgeData[bestEdge].m_dist);
            inverseSum.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverseSum);
            hkSimdReal keptWeight;
            keptWeight.setMul(edgeData[bestEdge].m_dist, inverseSum);
            hkSimdReal orphanedWeight;
            orphanedWeight.setSub(hkSimdReal::getConstant<HK_QUADREAL_1>(), keptWeight);

            hkVector4& mergedPlane = hullPlanes[keptPlane];
            mergedPlane.mul(keptWeight);
            mergedPlane.addMul(hullPlanes[orphanedPlane], orphanedWeight);
            mergedPlane.normalize<3>();

            hkSimdReal distance = -hkSimdReal::getConstant<HK_QUADREAL_MAX>();
            for (int i = 0; i < numVertices; ++i)
            {
                distance.setMax(distance, mergedPlane.dot<3>(positions[i]));
            }
            distance.setMin(distance, -mergedPlane.getW());
            mergedPlane.setW(-distance);
        }

        orphanedPlanes.set(orphanedPlane);
        edgeData[bestEdge].m_dist = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        edgeData[oppositeIndex].m_dist = hkSimdReal::getConstant<HK_QUADREAL_MAX>();

        for (int i = edges.getSize() - 1; i >= 0; --i)
        {
            const int firstPlane = edges[i] >> 16;
            const int secondPlane = edges[i] & 0xffff;

            if (firstPlane == keptPlane || secondPlane == keptPlane)
            {
                // Already an edge of the merged plane: only its cost changes.
            }
            else if (firstPlane == orphanedPlane)
            {
                edges[i] = (keptPlane << 16) | (secondPlane & 0xffff);
            }
            else if (secondPlane == orphanedPlane)
            {
                edges[i] = (firstPlane << 16) | (keptPlane & 0xffff);
            }
            else
            {
                continue;
            }

            if (edges.lastIndexOf(edges[i]) == i)
            {
                edgeData[i].m_dist.add(bestCost);
                edgeData[i].computeCost(this, hullPlanes.begin(), edges[i], maxDistance);
            }
            else
            {
                edges.removeAt(i);
                edgeData.removeAt(i);
            }
        }

        bestEdge = 0;
        bestCost = edgeData[0].m_cost;
        for (int i = 1; i < edges.getSize(); ++i)
        {
            if (edgeData[i].m_cost < bestCost)
            {
                bestCost = edgeData[i].m_cost;
                bestEdge = i;
            }
        }
    }

    {
        hkSimdReal diagonal;
        hkAabb invalidBox;
        invalidBox.setEmpty();
        hkArray<hkAabb>::Temp faceBoxes(numPlanes, invalidBox);
        for (Triangle* triangle = getFirstTriangle(); triangle; triangle = getNext(triangle))
        {
            const int faceIndex = getPlaneIndex(triangle);
            hkVAR_UNROLL(3, faceBoxes[faceIndex].includePoint(getSourcePosition(getVertex(triangle, hkI))));
        }

        {
            hkVector4 boxSize;
            hkAabb aabb;
            aabb.setEmpty();
            hkAabbUtil::calcAabb(positions.begin(), positions.getSize(), aabb);
            aabb.getExtents(boxSize);
            diagonal = boxSize.length<3>();
        }

        for (int i = 0; i < numPlanes; ++i)
        {
            if (!orphanedPlanes.get(i) && faceBoxes[i].isValid())
            {
                const hkVector4& plane = hullPlanes[i];
                boundingPlanes.pushBack(plane);

                hkSphere& disc = boundingSpheres.expandOne();
                hkVector4 boxCenter;
                faceBoxes[i].getCenter(boxCenter);
                const hkSimdReal distance = plane.dot4xyz1(boxCenter);
                boxCenter.setAddMul(boxCenter, plane, -distance);
                disc.setPosition(boxCenter);
                disc.setRadius(diagonal);
            }
        }
    }

    const int numKept = boundingPlanes.getSize();
    if (numKept >= 4
        && buildFromDiscs(boundingPlanes.begin(), boundingSpheres.begin(), numKept, getConfiguration()) >= 2)
    {
        return maxCost.getReal();
    }
    else
    {
        build(positions.begin(), positions.getSize(), getConfiguration());
        return 0.0f;
    }
}

// @f4-second-body
// src: PC_PDB_2019 0x141818f50
hkgpConvexHull::BuildConfig& hkgpConvexHull::getConfiguration()
{
    return m_data->m_config;
}

// @f4-second-body
// src: PC_PDB_2019 0x141819590
const hkVector4& hkgpConvexHull::getSourcePosition(const Vertex* vertex) const
{
    return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->m_source;
}

// @f4-second-body
// src: PC_PDB_2019 0x1418195b0
hkgpConvexHull::Triangle* hkgpConvexHull::getFirstTriangle() const
{
    return m_data->m_mesh.m_triangles.getFirst();
}

// @f4-second-body
// src: PC_PDB_2019 0x141819680
hkgpConvexHull::Triangle* hkgpConvexHull::getNext(const Triangle* triangle) const
{
    return static_cast<const hkgpConvexHullImpl::Triangle*>(triangle)->next();
}

// @f4-second-body
// src: PC_PDB_2019 0x1418198a0
hkgpConvexHull::Vertex* hkgpConvexHull::getVertex(const Triangle* triangle, int index) const
{
    return static_cast<const hkgpConvexHullImpl::Triangle*>(triangle)->vertex(index);
}
}   // namespace f4m_141814820
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("hkVAR_UNROLL")

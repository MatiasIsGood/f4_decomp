// src/f4staging/f4blk_141950000_1_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141951840
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("TRIANGULATOR_HDR")
#pragma push_macro("TRIANGULATOR_TYP")
namespace f4m_141951840 {
// The game's Havok build has no math constructors, and its hkSimdFloat32 compares through members.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

namespace hkAlgorithm
{
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
template <typename T>
inline void __cdecl swap(T& x, T& y)
{
    T t = x;
    x = y;
    y = t;
}
}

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

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h and hkgpTopology.inl
class hkgpTopology
{
public:
    typedef hkUlong Uid;

    static hkUlong uid2ulong(void* t, hkUint32 i) { return reinterpret_cast<hkUlong>(t) + i; }

    template <typename T>
    static void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = reinterpret_cast<T*>(uid);
    }

    static Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }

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
        static unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        Edge() {}
        Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        EDGE master() const
        {
            if (isMaster())
                return (EDGE(m_triangle, m_index));
            else
                return (link());
        }
        TRIANGLE* triangle() const { return (m_triangle); }
        int index() const { return ((int)m_index); }
        Uid uid() const { return packUid(m_triangle, m_index); }
        tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        bool isValid() const { return (triangle() != 0); }
        bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }
        bool isNaked() const { return (!link().isValid()); }
        bool isBound() const { return (!isNaked()); }
        void bind(const Edge& edge) const;
        EDGE flip() const;

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
inline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::bind(const Edge& edge) const
{
    m_triangle->link(m_index) = edge.uid();
    if (edge.isValid())
        edge.m_triangle->link(edge.m_index) = uid();
}

// Q14: forced inline, kept for the bytes; 7564 B with it (exact), 7335 B with plain inline with 6650 bytes differing
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline EDGE hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::flip() const
{
    const Edge lk = link();
    const Edge ep = prev();
    const Edge lp = lk.prev();
    start() = lp.start();
    lk.start() = ep.start();
    lk.bind(ep.link());
    bind(lp.link());
    ep.bind(lp);
    return (prev());
}

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h
struct hkGeometryProcessing
{
    template <typename ENTRY, typename ALLOC = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        hkArray<ENTRY, ALLOC>& lookupBucket(int hash)
        {
            return (m_buckets[((unsigned)hash) % m_buckets.getSize()]);
        }

        ENTRY* find(int hash, const ENTRY& value);
        ENTRY* find(const ENTRY& value) { return (find((int)value.getHash(), value)); }

        hkArray<hkArray<ENTRY, ALLOC>, ALLOC> m_buckets;
        int m_numItems;
    };

    template <typename T, const int POOL_ITEMS, typename ALLOC = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

        inline PoolAllocator() : m_firstPool(0) {}
        inline ~PoolAllocator();

    private:
        Pool* m_firstPool;
    };

    static void octahedronToNormal(const hkVector4& uv, hkVector4& normal);

    template <typename FIRST, typename SECOND>
    static hkUlong makeHash(FIRST a, SECOND b);
};

// Q14: forced inline, kept for the bytes of the overload above: the target is 7564 B (exact) either way, but with plain inline
// that overload's own copy is 11 B (a jump to this one) with 7 of those 11 bytes differing, against the game's 110 B
template <typename ENTRY, typename ALLOC>
__forceinline ENTRY* hkGeometryProcessing::HashTable<ENTRY, ALLOC>::find(int hash, const ENTRY& value)
{
    hkArray<ENTRY, ALLOC>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index == -1)
        return (0);
    else
        return (&values[index]);
}

template <typename FIRST, typename SECOND>
inline hkUlong hkGeometryProcessing::makeHash(FIRST ia, SECOND ib)
{
    hkUlong va = 3424933;
    (*(FIRST*)&va) = ia;
    hkUlong vb = 1661161;
    (*(SECOND*)&vb) = ib;
    return ((va * 3424933) ^ (vb * 1661161));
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
            T*& next() { return (m_next); }

        public:
            Item() : BASE() {}

        private:
            T* m_next;
            T* m_prev;
        };

        List() : m_used(0), m_numUsed(0) {}
        inline ~List();
        inline void reset();
        inline T* allocate();
        inline void release(T* item);
        T* getFirst() const { return (m_used); }
        int getSize() const { return (m_numUsed); }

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

        static bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0)
                return (true);
            if (c > 0)
                return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;
        typedef const VERTEX& vParm;

        void setVertices(vParm a, vParm b, vParm c)
        {
            m_vertices[0] = a;
            m_vertices[1] = b;
            m_vertices[2] = c;
        }
        VERTEX& vertex(int i) { return (m_vertices[i]); }
        Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename T, typename BASE, typename ALLOC>
inline hkgpAbstractMeshDefinitions::List<T, BASE, ALLOC>::~List()
{
    reset();
}

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOC = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    virtual inline ~hkgpAbstractMesh();
    virtual inline void reset();

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOC> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOC> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOC>
inline hkgpAbstractMesh<EDGE, VERTEX, TRIANGLE, ALLOC>::~hkgpAbstractMesh()
{
}

class hkgpConvexHullImpl;

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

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

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkStridedVertices& points, const BuildConfig& config);
    int getDimensions() const;
    hkVector4 getBestProjectionPlane() const;

protected:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PDB 1.10.155 (class and members)
class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename EDGEDATA>
    struct EdgeDataPolicy
    {
    };

    template <typename ALLOC>
    struct DefaultEdgeData
    {
        DefaultEdgeData(hkUlong tag) { m_tags.pushBack(tag); }

        hkInplaceArray<hkUlong, 2, ALLOC> m_tags;
    };

    template <typename EDGEDATA, typename ALLOC>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<EDGEDATA>
    {
        struct TriangleExtras
        {
        };

        struct EdgeDataBox
        {
            template <typename EDGE>
            EdgeDataBox(EDGE edge) : m_data(0)
            {
                m_vertices[0] = edge.start();
                m_vertices[1] = edge.end();
                m_hash = hkGeometryProcessing::makeHash(edge.start()->pack(), edge.end()->pack());
            }

            hkUlong getHash() const { return m_hash; }
            hkBool32 operator==(const EdgeDataBox& other) const
            {
                return m_vertices[0] == other.m_vertices[0] && m_vertices[1] == other.m_vertices[1];
            }

            void* m_vertices[2];
            hkUlong m_hash;
            EDGEDATA* m_data;
        };

        typedef hkGeometryProcessing::HashTable<EdgeDataBox, ALLOC> EdgeDataHashTable;

        SparseEdgeDataPolicy() : m_edgeData(0) {}
        ~SparseEdgeDataPolicy();

        template <typename EDGE>
        inline const EDGEDATA* getEdgeData(const EDGE& edge) const;

        EdgeDataHashTable* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EDGEDATA, 32, ALLOC> m_edgeDataAllocator;
    };
};

template <typename EDGEDATA, typename ALLOC>
template <typename EDGE>
inline const EDGEDATA*
hkgpTriangulatorBase::SparseEdgeDataPolicy<EDGEDATA, ALLOC>::getEdgeData(const EDGE& edge) const
{
    if (edge.isValid() && m_edgeData)
    {
        EdgeDataBox box(edge);
        const EdgeDataBox* item = m_edgeData->find(box);
        return item ? item->m_data : 0;
    }
    return 0;
}

// src: PDB 1.10.155 (class and members)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (bodies)
template <typename ALLOC, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEDATAPOLICY,
          int ORIENTATION, int ROOTS, int BITS, int FLAGS>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef int tExtInt;
    typedef EDGEDATA EdgeData;

    enum
    {
        cfgBoundary = (1 << BITS) - 1,
        cfgTotalRoots = 1 << (ROOTS + ROOTS)
    };

    enum Status
    {
        STATUS_OK,
        STATUS_OUT_OF_MEMORY
    };

    struct Vertex;
    struct Triangle;

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle> tBase;

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid id) : tBase(id) {}

        hkBool32 isConstrained() const;
        void setConstrained() const;
        hkBool32 getAndClearConstraint() const;
        hkBool32 canFlip() const;
        Edge flip() const;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TRIANGLEBASE, Vertex*>,
                      public EDGEDATAPOLICY::TriangleExtras
    {
        hkUint16 m_constraints : 3;
        hkUint16 m_root : 1;
        hkUint16 m_marker : 1;
        hkUint16 m_region : 11;
        hkUint16 m_sets;
    };

    struct Location
    {
        enum eType
        {
            IN_TRIANGLE,
            ON_EDGE,
            ON_VERTEX,
            NOT_FOUND,
            CYCLE
        };


        hkEnum<eType, int> m_type;
        Edge m_edge;
    };

    struct Insertion
    {
        enum eType
        {
            SUCCESS,
            ALREADY_PRESENT,
            ON_CONSTRAINED_EDGE,
            CROSSING_CONSTRAINED_EDGE,
            CROSSING_CONSTRAINED_VERTEX,
            CANNOT_RESOLVE_CROSSING,
            CANNOT_LOCATE_ORIGIN,
            CANNOT_LOCATE_DESTINATION,
            INVALID_ORIENTATION,
            EDGE_IS_VERTEX,
            OUT_OF_MEMORY,
            FAILED
        };

        Insertion() {}

        hkEnum<eType, int> m_type;
        Edge m_edge;
    };

    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, ALLOC> Mesh;

    hkgpTriangulatorType();
    virtual ~hkgpTriangulatorType();

    void reset(bool createDomainTriangulation = true);
    inline void setDomain(const hkVector4& dmin, const hkVector4& dmax, hkReal angle, bool margin);
    inline void setDomainFromPlanarPoints(const hkStridedVertices& points, hkVector4Parameter planeNormal, bool margin,
                                          bool keepRatio, bool useMainAxis);
    void transform(hkVector4Parameter v, Vertex& result) const;
    void transformUnquantized(hkVector4Parameter v, hkVector4& x) const;
    void quantize(hkVector4Parameter v, Vertex& result) const;
    inline Insertion insertVertex(const Vertex& v, bool conform);
    inline Insertion insertVertex(int x, int y, bool conform);
    Insertion insertVertex(int x, int y, bool conform, const Location& location, bool edgeSplit);
    inline Insertion insertEdge(const Vertex& v0, const Vertex& v1, bool conform, const EdgeData& data);
    inline Insertion insertEdge(const Vertex& v0, const Vertex& v1, bool conform, const EdgeData* data);
    inline Insertion insertEdge(int x0, int y0, int x1, int y1, bool conform, const EdgeData* data);
    Location locateVertex(int x, int y) const;
    inline void conformEdges();
    inline hkBool32 getEdgeDataOrientation() const;
    inline int partition();
    const EdgeData* getEdgeData(const Edge& edge) const;

    static tExtInt orientation(const Vertex* a, const Vertex* b, const Vertex* c);
    static tExtInt orientation(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy);

    Mesh m_mesh;
    hkInplaceArray<Edge, 64, ALLOC> m_stack;
    EDGEDATAPOLICY m_edgeDataPolicy;
    Triangle* m_roots[cfgTotalRoots];
    int m_margin;
    hkEnum<Status, hkUint8> m_status;
    hkMatrix4 m_localToWorld;
    hkMatrix4 m_worldToLocal;
};

template <typename ALLOC, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEDATAPOLICY,
          int ORIENTATION, int ROOTS, int BITS, int FLAGS>
struct hkgpTriangulatorType<ALLOC, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEDATAPOLICY, ORIENTATION, ROOTS, BITS,
                            FLAGS>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VERTEXBASE>
{
    Vertex() {}

    int compare(const Vertex& v) const
    {
        if (m_x < v.m_x)
            return (-1);
        else if (m_x > v.m_x)
            return (+1);
        else if (m_y < v.m_y)
            return (-1);
        else if (m_y > v.m_y)
            return (+1);
        else
            return (0);
    }

    hkUlong pack() const { return (hkUlong)((m_x << BITS) + m_y); }

    int m_x;
    int m_y;
    hkUint64 m_constraint : 1;
    hkUint64 m_marker : 1;
    hkUint64 m_data : 62;
};

#define TRIANGULATOR_HDR template <typename ALLOC, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEDATAPOLICY, int ORIENTATION, int ROOTS, int BITS, int FLAGS>
#define TRIANGULATOR_TYP hkgpTriangulatorType<ALLOC, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEDATAPOLICY, ORIENTATION, ROOTS, BITS, FLAGS>

TRIANGULATOR_HDR
inline TRIANGULATOR_TYP::hkgpTriangulatorType()
{
    m_status = STATUS_OK;

    hkVector4 dmin, dmax;
    dmin.set(-1, -1, 0, 0);
    dmax.set(+1, +1, 0, 0);
    setDomain(dmin, dmax, 0, true);
}

// Q14: forced inline, kept for the bytes; 7564 B with it (exact), 7387 B with plain inline with 3695 bytes differing
TRIANGULATOR_HDR
__forceinline TRIANGULATOR_TYP::~hkgpTriangulatorType()
{
    reset();
}

TRIANGULATOR_HDR
inline hkBool32 TRIANGULATOR_TYP::Edge::isConstrained() const
{
    const Edge owner(tBase::master());
    return (owner.triangle()->m_constraints & (1 << owner.index()));
}

TRIANGULATOR_HDR
inline void TRIANGULATOR_TYP::Edge::setConstrained() const
{
    const Edge owner(tBase::master());
    owner.triangle()->m_constraints |= (1 << owner.index());
}

TRIANGULATOR_HDR
inline hkBool32 TRIANGULATOR_TYP::Edge::getAndClearConstraint() const
{
    const Edge e(tBase::master());
    const hkUint32 m(1 << e.index());
    const hkUint32 v(e.triangle()->m_constraints & m);
    e.triangle()->m_constraints &= ~v;
    return v;
}

// Q14: forced inline, kept for the bytes; 7564 B with it (exact), 7256 B with plain inline with 6561 bytes differing
TRIANGULATOR_HDR
__forceinline hkBool32 TRIANGULATOR_TYP::Edge::canFlip() const
{
    if (!tBase::isNaked() && !isConstrained())
    {
        const Edge lk = tBase::link();
        const Edge ep = tBase::prev();
        const Edge lp = lk.prev();
        return ((orientation(ep.start(), tBase::start(), lp.start()) > 0)
                && (orientation(lp.start(), lk.start(), ep.start()) > 0));
    }
    return (false);
}

// Q14: forced inline, kept for the bytes; 7564 B with it (exact), 6903 B with plain inline with 6311 bytes differing
TRIANGULATOR_HDR
__forceinline typename TRIANGULATOR_TYP::Edge TRIANGULATOR_TYP::Edge::flip() const
{
    const hkBool32 c0 = tBase::prev().getAndClearConstraint();
    const hkBool32 c1 = tBase::link().prev().getAndClearConstraint();
    Edge edge = tBase::flip();
    if (c0)
        edge.link().next().setConstrained();
    if (c1)
        edge.next().setConstrained();
    return (edge);
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::tExtInt TRIANGULATOR_TYP::orientation(hkInt32 ax, hkInt32 ay, hkInt32 bx,
                                                                              hkInt32 by, hkInt32 cx, hkInt32 cy)
{
    tExtInt bbx = bx - ax;
    tExtInt bby = by - ay;
    tExtInt ccx = cx - ax;
    tExtInt ccy = cy - ay;
    return (tExtInt(ORIENTATION) * (bby * ccx - bbx * ccy));
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::tExtInt TRIANGULATOR_TYP::orientation(const Vertex* a, const Vertex* b,
                                                                              const Vertex* c)
{
    return (orientation(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y));
}

TRIANGULATOR_HDR
inline void TRIANGULATOR_TYP::transformUnquantized(hkVector4Parameter v, hkVector4& x) const
{
    m_worldToLocal.transformPosition(v, x);
}

TRIANGULATOR_HDR
inline void TRIANGULATOR_TYP::quantize(hkVector4Parameter v, typename TRIANGULATOR_TYP::Vertex& result) const
{
    const int bmi = m_margin;
    const int bmx = cfgBoundary - m_margin;
    {
        hkVector4 negRound;
        negRound.setSub(v, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        hkVector4 posRound;
        posRound.setAdd(v, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        hkVector4 rounded;
        rounded.setSelect(v.lessZero(), negRound, posRound);

        hkIntVector roundedInt;
        roundedInt.setConvertF32toS32(rounded);
        result.m_x = hkMath::clamp((int)(roundedInt.getU32<0>()), bmi, bmx);
        result.m_y = hkMath::clamp((int)(roundedInt.getU32<1>()), bmi, bmx);
    }
}

TRIANGULATOR_HDR
inline void TRIANGULATOR_TYP::transform(hkVector4Parameter v, typename TRIANGULATOR_TYP::Vertex& result) const
{
    hkVector4 x;
    transformUnquantized(v, x);
    quantize(x, result);
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::Insertion TRIANGULATOR_TYP::insertVertex(int x, int y, bool conform)
{
    const Location location(locateVertex(x, y));
    return (insertVertex(x, y, conform, location, false));
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::Insertion TRIANGULATOR_TYP::insertVertex(const Vertex& v, bool conform)
{
    return (insertVertex(v.m_x, v.m_y, conform));
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::Insertion TRIANGULATOR_TYP::insertEdge(const Vertex& v0, const Vertex& v1,
                                                                        bool conform, const EdgeData* data)
{
    return (insertEdge(v0.m_x, v0.m_y, v1.m_x, v1.m_y, conform, data));
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::Insertion TRIANGULATOR_TYP::insertEdge(const Vertex& v0, const Vertex& v1,
                                                                        bool conform, const EdgeData& data)
{
    return (insertEdge(v0, v1, conform, &data));
}

TRIANGULATOR_HDR
const typename TRIANGULATOR_TYP::EdgeData* TRIANGULATOR_TYP::getEdgeData(const Edge& edge) const
{
    return m_edgeDataPolicy.getEdgeData(edge);
}

TRIANGULATOR_HDR
inline hkBool32 TRIANGULATOR_TYP::getEdgeDataOrientation() const
{
    int counts[] = {0, 0};
    for (Triangle* t = m_mesh.m_triangles.getFirst(); t; t = t->next())
    {
        if (t->m_region & 1)
        {
            for (int i = 0; i < 3; ++i)
            {
                Edge e(t, i);
                if (e.isBound())
                {
                    const EdgeData* dIn = getEdgeData(e);
                    const EdgeData* dOut = getEdgeData(e.link());
                    if (dIn)
                        ++counts[0];
                    else if (dOut)
                        ++counts[1];
                }
                else
                {
                    if (getEdgeData(e))
                        ++counts[0];
                    else
                        ++counts[1];
                }
            }
        }
    }
    return counts[0] > counts[1];
}

// src: PDB 1.10.155 (class and members)
struct hkgpMeshBase
{
    struct BaseVertex
    {
    };

    struct BaseTriangle
    {
    };

    struct Vertex;
    struct Triangle;

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}

        // The PDB and the library call this function hkgpTopology::Edge::null() (it is the inherited member of this edge type).
        // The shared map names its function-local static hkgpMeshBase::Edge::invalid()'s e, and the static and its guard bind only
        // under that name (as null() 40 bytes of the target differ), so the function is written under the map's name.
        // src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
        static const Edge& invalid()
        {
            static Edge e(0, 0);
            return e;
        }
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, BaseVertex>
    {
        hkVector4 m_source;
        hkVector4 m_position;
        hkVector4 m_normal;
        hkVector4 m_data;
        int m_refs;
        int m_tag;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkVector4& position(int i) { return vertex(i)->m_position; }

        hkVector4 m_plane;
        int m_partId;
        int m_planeId;
        int m_material;
        hkUint64 m_tag;
        hkUint64 m_leafIdx;
    };
};

// src: PDB 1.10.155 (class and members)
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle>
{
public:
    class IConvexOverlap;

    struct HoleFillingConfig
    {
        hkBool32 m_fillRings;
        hkBool32 m_fillAFM;
    };

    virtual ~hkgpMesh();
    virtual void reset();

    bool setPlane(const hkVector4& a, const hkVector4& b, const hkVector4& c, hkVector4& p, bool check);
    void removeTriangle(Triangle* t);
    void bindEdgeList(hkArray<Edge>& edges);
    void fillHoles(const HoleFillingConfig& config);

    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4> m_randSamples;
    hkArray<hkVector4> m_planes;
    hkArray<Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    hkReal m_epsMinEdgeSqLength;
    hkReal m_epsMinTwiceTriangleArea;
};

// src: PDB 1.10.155 (class and members)
struct hkgpMeshInternals : public hkgpMesh
{
    typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
                                 hkgpTriangulatorBase::TriangleBase,
                                 hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                 hkgpTriangulatorBase::SparseEdgeDataPolicy<
                                     hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                     hkContainerHeapAllocator>,
                                 -1, 4, 15, 0>
        Triangulator;

    struct Ring
    {
        static void operator delete(void* p, hk_size_t)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Ring));
            }
        }

        struct Segment
        {
            Edge m_edge;
            hkVector4 m_tranformed;
            Triangulator::Vertex m_projection;
        };

        hkArray<Segment> m_segments;
    };

    static Ring* createRing(Edge edge);
};

static_assert(sizeof(hkgpMesh) == 0x98, "hkgpMesh");
static_assert(sizeof(hkgpMeshBase::Vertex) == 0x60, "Vertex");
static_assert(sizeof(hkgpMeshBase::Triangle) == 0x70, "Triangle");
static_assert(sizeof(hkgpMeshInternals::Ring::Segment) == 0x40, "Segment");
static_assert(sizeof(hkgpMeshInternals::Triangulator) == 0xd00, "Triangulator");

// src: PC_PDB_2019 0x141951840
void hkgpMesh::fillHoles(const HoleFillingConfig& config)
{
    typedef hkgpMeshInternals::Triangulator Triangulator;

    const int initialTriangles = m_triangles.getSize();
    const int initialVertices = m_vertices.getSize();
    int filledRings = 0;
    int filledCorners = 0;
    hkArray<hkVector4> samplingPlanes;

    {
        // Normals over a grid on the unfolded octahedron: the projection planes tried when the hull's own plane fails.
        // Q14: the PDB lists no such local, kept for the bytes; 7564 B with it (exact), 7564 B with the number written in the loops with 2 bytes differing
        int gridSize = 8;
        const hkSimdReal cellSize = hkSimdReal::getConstant<HK_QUADREAL_INV_7>();
        for (int row = 0; row < gridSize; ++row)
        {
            hkVector4 uv;
            uv.setZero();
            uv.setComponent<1>(hkSimdReal::getConstant((hkVectorConstant)(HK_QUADREAL_0 + row)) * cellSize);
            for (int column = 0; column < gridSize; ++column)
            {
                uv.setComponent<0>(hkSimdReal::getConstant((hkVectorConstant)(HK_QUADREAL_0 + column)) * cellSize);
                hkGeometryProcessing::octahedronToNormal(uv, samplingPlanes.expandOne());
            }
        }
    }

    // Close whole boundary rings: project a ring on a plane, triangulate it there and bind the new triangles to the
    // mesh. Start over after each ring, because the mesh has changed.
    if (config.m_fillRings)
    {
        hkArray<Vertex*> vertices;
        for (bool ringFilled = true; ringFilled;)
        {
            ringFilled = false;
            for (Triangle* face = m_triangles.getFirst(); face; face = face->next())
            {
                for (int side = 0; side < 3; ++side)
                {
                    const Edge e(face, side);
                    if (e.isNaked())
                    {
                        hkgpMeshInternals::Ring* boundary = hkgpMeshInternals::createRing(e);
                        if (!boundary || boundary->m_segments.getSize() < 3)
                            continue;
                        vertices.clear();
                        for (int i = 0; i < boundary->m_segments.getSize(); ++i)
                        {
                            vertices.pushBack(boundary->m_segments[i].m_edge.start());
                        }
                        hkgpConvexHull hull;
                        hkArray<hkVector4> positions;
                        positions.setSize(vertices.getSize());
                        for (int i = 0; i < vertices.getSize(); ++i)
                        {
                            positions[i] = vertices[i]->m_position;
                        }
                        hkgpConvexHull::BuildConfig hconfig;
                        hconfig.m_allowLowerDimensions = true;
                        hull.build(positions, hconfig);
                        if (hull.getDimensions() >= 2)
                        {
                            hkVector4 plane = hull.getBestProjectionPlane();
                            for (int tryIndex = 0; !ringFilled && tryIndex < samplingPlanes.getSize() + 1; ++tryIndex)
                            {
                                Triangulator triangulator;
                                Triangulator::Insertion inserted;
                                bool valid = true;
                                triangulator.setDomainFromPlanarPoints(positions, plane, true, true, false);
                                for (int i = 0; i < vertices.getSize(); ++i)
                                {
                                    Triangulator::Vertex gridVertex;
                                    triangulator.transform(vertices[i]->m_position, gridVertex);
                                    inserted = triangulator.insertVertex(gridVertex, true);
                                    if (inserted.m_type == Triangulator::Insertion::SUCCESS)
                                        inserted.m_edge.start()->m_data = i;
                                    else
                                        valid = false;
                                }
                                hkArray<Edge> forbidenInternalEdges;
                                for (int i = 0; i < boundary->m_segments.getSize(); ++i)
                                {
                                    forbidenInternalEdges.pushBack(boundary->m_segments[i].m_edge);
                                    forbidenInternalEdges.pushBack(boundary->m_segments[i].m_edge.next());
                                    forbidenInternalEdges.pushBack(boundary->m_segments[i].m_edge.prev());

                                    Triangulator::EdgeData data(i);
                                    const Edge segmentEdge = boundary->m_segments[i].m_edge;
                                    Triangulator::Vertex gridStart, gridEnd;
                                    triangulator.transform(segmentEdge.start()->m_position, gridStart);
                                    triangulator.transform(segmentEdge.end()->m_position, gridEnd);
                                    inserted = triangulator.insertEdge(gridStart, gridEnd, true, data);
                                    if (inserted.m_type != Triangulator::Insertion::SUCCESS)
                                        valid = false;
                                }

                                if (triangulator.partition() < 2)
                                    valid = false;
                                triangulator.conformEdges();

                                // An inner edge that repeats an edge of the bordering triangles would fold the mesh: flip it, each edge once.
                                hkArray<hkUlong[2]> flipped;
                                flipped.reserve(128);
                                for (int flipPass = 0; flipPass < 1; ++flipPass)
                                {
                                    for (Triangulator::Triangle* patch = triangulator.m_mesh.m_triangles.getFirst();
                                         valid && patch; patch = patch->next())
                                    {
                                        if (patch->m_region != 1)
                                            continue;
                                        for (int i = 0; valid && i < 3; ++i)
                                        {
                                            const Triangulator::Edge innerEdge(patch, i);
                                            const Triangulator::Edge opposite = innerEdge.link();
                                            if (opposite.triangle()->m_region != 1)
                                                continue;
                                            Vertex* startVertex = vertices[(int)innerEdge.start()->m_data];
                                            Vertex* endVertex = vertices[(int)innerEdge.end()->m_data];
                                            for (int f = 0; f < forbidenInternalEdges.getSize(); ++f)
                                            {
                                                if ((forbidenInternalEdges[f].start() == startVertex
                                                     && forbidenInternalEdges[f].end() == endVertex)
                                                    || (forbidenInternalEdges[f].start() == endVertex
                                                        && forbidenInternalEdges[f].end() == startVertex))
                                                {
                                                    if (innerEdge.canFlip())
                                                    {
                                                        bool flippedBefore = false;
                                                        for (int p = 0; p < flipped.getSize(); ++p)
                                                        {
                                                            if ((flipped[p][0] == innerEdge.start()->m_data
                                                                 && flipped[p][1] == innerEdge.end()->m_data)
                                                                || (flipped[p][1] == innerEdge.start()->m_data
                                                                    && flipped[p][0] == innerEdge.end()->m_data))
                                                            {
                                                                flippedBefore = true;
                                                                break;
                                                            }
                                                        }
                                                        if (!flippedBefore)
                                                        {
                                                            hkUlong* pair = flipped.expandOne();
                                                            pair[0] = innerEdge.start()->m_data;
                                                            pair[1] = innerEdge.end()->m_data;
                                                            innerEdge.flip();
                                                            flipPass = -1;
                                                        }
                                                        else
                                                            valid = false;
                                                    }
                                                    else
                                                        valid = false;
                                                }
                                            }
                                        }
                                    }
                                }

                                const hkBool32 wrongSide = triangulator.getEdgeDataOrientation();
                                if (wrongSide)
                                    valid = false;
                                if (valid)
                                {
                                    // Q14: 64 bits wide, kept for the bytes (the library object holds it so); 7564 B with it (exact), 7548 B as an int with 3644 bytes differing
                                    const hkLong oldSize = vertices.getSize();
                                    hkArray<Edge> toBind;
                                    hkArray<Triangle*> newTriangles;
                                    for (Triangulator::Triangle* patch = triangulator.m_mesh.m_triangles.getFirst(); patch;
                                         patch = patch->next())
                                    {
                                        if (patch->m_region == 1)
                                        {
                                            Vertex* corners[3];
                                            corners[0] = vertices[(int)patch->vertex(0)->m_data];
                                            corners[1] = vertices[(int)patch->vertex(1)->m_data];
                                            corners[2] = vertices[(int)patch->vertex(2)->m_data];
                                            // A wrong side has cleared "valid" above, so the swap never runs; the library has it too.
                                            // Q14: kept for the bytes; 7564 B with it (exact), 7548 B without it with 3790 bytes differing.
                                            if (wrongSide)
                                                hkAlgorithm::swap(corners[1], corners[2]);

                                            Triangle* created = m_triangles.allocate();
                                            created->m_partId = e.triangle()->m_partId;
                                            created->link(0) = 0;
                                            created->link(1) = 0;
                                            created->link(2) = 0;
                                            created->m_material = e.triangle()->m_material;
                                            created->setVertices(corners[0], corners[1], corners[2]);
                                            setPlane(created->position(0), created->position(1),
                                                     created->position(2), created->m_plane, true);

                                            for (int i = 0; i < 3; ++i)
                                            {
                                                const Triangulator::EdgeData* data
                                                    = triangulator.getEdgeData(Triangulator::Edge(patch, i).link());
                                                if (data)
                                                {
                                                    Edge(created, i)
                                                        .bind(boundary->m_segments[(int)data->m_tags[0]].m_edge);
                                                }
                                                else
                                                {
                                                    toBind.pushBack(Edge(created, i));
                                                }
                                            }
                                            newTriangles.pushBack(created);
                                        }
                                    }
                                    bindEdgeList(toBind);
                                    if (toBind.getSize() == 0)
                                    {
                                        ++filledRings;
                                        ringFilled = true;
                                    }
                                    else
                                    {
                                        valid = false;
                                        for (int i = 0; i < newTriangles.getSize(); ++i)
                                            removeTriangle(newTriangles[i]);
                                        for (int i = (int)oldSize; i < vertices.getSize(); ++i)
                                            m_vertices.release(vertices[i]);
                                        vertices.setSize((int)oldSize);
                                    }
                                }
                                if (!valid && tryIndex)
                                {
                                    plane = samplingPlanes[tryIndex - 1];
                                }
                            }
                        }
                        delete boundary;
                        if (ringFilled)
                            break;
                    }
                }
                if (ringFilled)
                    break;
            }
        }
    }

    // Advancing front for what is left: put a triangle into the sharpest open corner, first only where both neighbors
    // face the same way.
    if (config.m_fillAFM)
    {
        for (bool again = true, sameSideOnly = true; again;)
        {
            Edge bestPair[2] = {Edge::invalid(), Edge::invalid()};
            hkSimdReal smallestAngle = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
            again = false;

            for (Triangle* face = m_triangles.getFirst(); face; face = face->next())
            {
                for (int i = 0; i < 3; ++i)
                {
                    const Edge e0(face, i);
                    if (e0.isNaked())
                    {
                        Edge e1 = e0.next();
                        while (!e1.isNaked())
                            e1 = e1.link().next();
                        if (e1.triangle() != e0.triangle())
                        {
                            const hkVector4 tip = e0.end()->m_position;
                            hkVector4 toStart = e0.start()->m_position;
                            toStart.sub(tip);
                            hkVector4 toEnd = e1.end()->m_position;
                            toEnd.sub(tip);
                            hkVector4 normal;
                            normal.setCross(toStart, toEnd);
                            if (!sameSideOnly
                                || (normal.dot<3>(e0.triangle()->m_plane).isGreaterZero()
                                    && normal.dot<3>(e1.triangle()->m_plane).isGreaterZero()))
                            {
                                if (toStart.normalizeIfNotZero<3>() && toEnd.normalizeIfNotZero<3>())
                                {
                                    const hkSimdReal openAngle = hkVector4Util::aCos(toStart.dot<3>(toEnd));
                                    if (openAngle < smallestAngle)
                                    {
                                        bestPair[0] = e0;
                                        bestPair[1] = e1;
                                        smallestAngle = openAngle;
                                    }
                                }
                            }
                        }
                    }
                }
            }

            if (bestPair[0].isValid())
            {
                Vertex* sharedVertex = bestPair[0].end();
                Vertex* outerVertices[] = {bestPair[0].start(), bestPair[1].end()};
                Edge front = bestPair[0];
                Triangle* added = m_triangles.allocate();
                added->m_partId = front.triangle()->m_partId;
                added->link(0) = 0;
                added->link(1) = 0;
                added->link(2) = 0;
                added->m_material = front.triangle()->m_material;
                added->setVertices(sharedVertex, outerVertices[0], outerVertices[1]);
                setPlane(added->position(0), added->position(1), added->position(2), added->m_plane, true);
                front.bind(Edge(added, 0));
                front = Edge(added, 2);
                front.bind(bestPair[1]);

                ++filledCorners;
                again = true;
                sameSideOnly = true;
            }
            else if (sameSideOnly)
            {
                again = true;
                sameSideOnly = false;
            }
        }
    }

    m_hasPerVertexNormals = false;
    // The three reports are the library's report macro written out, with its do / while (0).
    // Q14: kept for the bytes; 7564 B with it (exact), 7550 B as plain blocks with 3814 bytes differing.
    do
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << "HOLE FILLING STATS:";
        hkError::messageReport(-1, reportBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 0xadd);
    } while (0);
    do
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << "\tCreated: " << (m_triangles.getSize() - initialTriangles) << " triangles and "
             << (m_vertices.getSize() - initialVertices) << " vertices";
        hkError::messageReport(-1, reportBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 0xade);
    } while (0);
    do
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << "\tRings: " << filledRings << " AFM: " << filledCorners;
        hkError::messageReport(-1, reportBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 0xadf);
    } while (0);
}
}   // namespace f4m_141951840
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("TRIANGULATOR_HDR")
#pragma pop_macro("TRIANGULATOR_TYP")

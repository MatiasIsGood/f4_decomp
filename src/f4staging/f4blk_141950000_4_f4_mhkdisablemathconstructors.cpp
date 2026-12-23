// src/f4staging/f4blk_141950000_4_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141954350
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141954350 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;

    int getSize() const { return m_numVertices; }

    hkStridedVertices(const hkArrayBase<hkVector4>& vertices) { set(vertices); }

    void set(const hkArrayBase<hkVector4>& vertices)
    {
        set(vertices.begin(), vertices.getSize());
    }

    template <typename T>
    void set(const T* vertices, int count)
    {
        m_vertices = reinterpret_cast<const hkReal*>(vertices);
        m_numVertices = count;
        m_striding = sizeof(T);
    }
};

// src: Havok 2014.1.0 SDK
struct hkGeometryProcessing
{
    template <typename T, int N, typename ALLOCATOR>
    struct PoolAllocator
    {
        struct Item
        {
            __declspec(align(16)) hkUint8 m_data[sizeof(T)];
            __declspec(align(16)) void* m_pool;
        };

        struct Pool
        {
            Item m_items[N];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };

        PoolAllocator() : m_firstPool(0) {}
        ~PoolAllocator() { clear(); }

        T* allocate() { return new (allocateItem()) T(); }

        void release(T* object)
        {
            if (object)
            {
                object->~T();
                Item* item((Item*)object);
                Pool* pool((Pool*)item->m_pool);
                if (0 == --pool->m_used)
                    releasePool(pool);
            }
        }

        bool needRelease() const { return false; }

        void clear()
        {
            while (m_firstPool)
                releasePool(m_firstPool);
        }

    private:
        Pool* allocateNewPool();

        Item* allocateItem()
        {
            Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
            if (pool)
            {
                Item* item = pool->m_free;
                pool->m_free = *(Item**)item;
                item->m_pool = pool;
                ++pool->m_used;
                return item;
            }
            else
            {
                return 0;
            }
        }

        void releasePool(Pool* pool)
        {
            ALLOCATOR allocatorType;
            hkMemoryAllocator& allocator(allocatorType.get(0));
            if (pool->m_links[0]) pool->m_links[0]->m_links[1] = pool->m_links[1]; else m_firstPool = pool->m_links[1];
            if (pool->m_links[1]) pool->m_links[1]->m_links[0] = pool->m_links[0];
            pool->~Pool();
            allocator.blockFree(pool, sizeof(Pool));
        }

        Pool* m_firstPool;
    };
};

// src: Havok 2014.1.0 SDK
struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >
    struct List
    {
        struct Item : BASE
        {
            T* m_next;
            T* m_prev;
            Item() : BASE() {}
            T*& next() { return m_next; }
            T*& prev() { return m_prev; }
        };

        ALLOCATOR m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;

        List() : m_used(0), m_numUsed(0) {}
        ~List()
        {
            reset();
        }
        void reset()
        {
            if (m_allocator.needRelease())
            {
                while (m_used) release(m_used);
            }
            else
            {
                m_allocator.clear();
                m_used = 0;
                m_numUsed = 0;
            }
        }
        void release(T* item)
        {
            T* n = item->next();
            T* p = item->prev();
            if (n) n->prev() = p;
            if (p) p->next() = n; else m_used = n;
            m_numUsed--;
            m_allocator.release(item);
        }
        T* getFirst() const { return m_used; }
        T* allocate()
        {
            T* item = m_allocator.allocate();
            if (item)
            {
                item->prev() = 0;
                item->next() = m_used;
                if (m_used)
                    m_used->prev() = item;
                m_used = item;
                m_numUsed++;
            }
            return item;
        }
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : List<TRIANGLE, BASE>::Item
    {
        VERTEX m_vertices[3];
        hkUlong m_links[3];
        VERTEX& vertex(int i) { return m_vertices[i]; }
        hkUlong link(int i) const { return m_links[i]; }
        void setVertices(const VERTEX& a, const VERTEX& b, const VERTEX& c)
        {
            m_vertices[0] = a;
            m_vertices[1] = b;
            m_vertices[2] = c;
        }
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef VERTEX Vertex;
    typedef TRIANGLE Triangle;
    typedef EDGE Edge;
    hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase,
        hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> > m_vertices;
    hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase,
        hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> > m_triangles;
    virtual ~hkgpAbstractMesh() {}
};

// src: Havok 2014.1.0 SDK
struct hkgpTopology
{
    // src: Havok 2014.1.0 SDK hkgpTopology.h (packed Uid: HKGP_TOPOLOGY_UNPACKED_UID 0)
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); t = *(T**)&uid; }
    typedef hkUlong Uid;
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }
    template <typename EDGE, typename TRIANGLE, typename VERTEX>
    struct Edge
    {
        TRIANGLE* m_triangle;
        hkUint32 m_index;

        Edge() {}
        Edge(TRIANGLE* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const hkgpTopology::Uid& id) { hkgpTopology::unpackUid(id, m_triangle, m_index); }
        static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
        TRIANGLE* triangle() const { return m_triangle; }
        // src: Havok 2014.1.0 SDK hkgpTopology.h
        bool isValid() const { return (triangle() != 0); }
        bool isNaked() const { return (!link().isValid()); }
        int index() const { return (int)m_index; }
        VERTEX& start() const { return m_triangle->vertex(m_index); }
        VERTEX& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
    };
};

// src: Havok 2014.1.0 SDK
namespace __hkMatrix4UtilAlgo
{
    hkResult setInverse(const hkMatrix4f& m, hkMatrix4f& out, hkSimdFloat32Parameter epsilon);
}

// src: Havok 2014.1.0 SDK
struct hkgpTriangulatorBase
{
    struct VertexBase {};
    struct TriangleBase {};

    template <typename ALLOCATOR>
    struct DefaultEdgeData
    {
        hkInplaceArray<hkUlong, 2, ALLOCATOR> m_tags;
        explicit DefaultEdgeData(hkUlong tag) { m_tags.pushBack(tag); }
    };

    template <typename EDGEDATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy
    {
        struct EdgeDataHashTable;
        EdgeDataHashTable* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EDGEDATA, 32, ALLOCATOR> m_edgeDataAllocator;
        SparseEdgeDataPolicy() : m_edgeData(0) {}
        ~SparseEdgeDataPolicy();
    };
};

template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE,
          typename EDGEDATA, typename EDGEDATAPOLICY, int ORIENTATION, int ROOT_BITS, int BITS, int SETS>
class hkgpTriangulatorType : public hkReferencedObject
{
public:
    struct Vertex;

    // The low bit of the region determines whether a face is inside.
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, TRIANGLEBASE, Vertex*>
    {
        hkUint16 m_sets;
        hkUint16 m_constraints : 3;
        hkUint16 m_root : 1;
        hkUint16 m_marker : 1;
        hkUint16 m_region : 11;
    };

    struct Edge : hkgpTopology::Edge<Edge, Triangle, Vertex*> {};

    struct Location
    {
        int m_type;
        Edge m_edge;
    };

    struct Insertion
    {
        enum Type { SUCCESS = 0 };
        Type m_type;
        Edge m_edge;
    };

    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, ALLOCATOR> Mesh;
    Mesh m_mesh;
    hkInplaceArray<Edge, 64, ALLOCATOR> m_stack;
    EDGEDATAPOLICY m_edgeDataPolicy;
    Triangle* m_roots[1 << (2 * ROOT_BITS)];
    int m_margin;
    hkUint8 m_status;
    hkMatrix4 m_localToWorld;
    hkMatrix4 m_worldToLocal;

    hkgpTriangulatorType()
    {
        m_status = 0;
        hkVector4 dmin, dmax;
        dmin.set(-1, -1, 0, 0);
        dmax.set(1, 1, 0, 0);
        setDomain(dmin, dmax, 0, true);
    }
    virtual ~hkgpTriangulatorType() { reset(); }

    enum { cfgBoundary = (1 << BITS) - 1 };

    // src: Havok 2014.1.0 SDK
    void setDomain(const hkVector4& dmin, const hkVector4& dmax, hkReal angle, bool margin)
    {
        m_margin = margin ? 1 : 0;
        hkSimdReal invExt;
        invExt.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdReal::fromInt32(cfgBoundary - m_margin * 2));
        hkVector4 scl;
        hkSimdReal s, c;
        hkVector4Util::sinCos(hkSimdReal::fromFloat(angle), s, c);
        scl.setSub(dmax, dmin);
        scl.mul(invExt);

        hkSimdReal zero;
        zero.setZero();
        m_localToWorld.setIdentity();

        m_localToWorld.getColumn(0).set(c * scl.getComponent<0>(), -s * scl.getComponent<0>(), zero, zero);
        m_localToWorld.getColumn(1).set(s * scl.getComponent<1>(), c * scl.getComponent<1>(), zero, zero);
        hkVector4& column = m_localToWorld.getColumn(3);
        column.setSelect<hkVector4ComparisonMask::MASK_XY>(dmin, hkVector4::getConstant<HK_QUADREAL_0001>());

        __hkMatrix4UtilAlgo::setInverse(m_localToWorld, m_worldToLocal, zero);
        reset();
    }

    void setDomainFromPoints(const hkStridedVertices& points, const hkMatrix4& worldToXYPlane, bool margin, bool keepRatio)
    {
        /* Calculate domain bounds */
        hkVector4 dmin;
        dmin.setConstant<HK_QUADREAL_MAX>();
        hkVector4 dmax;
        dmax.setConstant<HK_QUADREAL_MINUS_MAX>();
        for (int i = 0, ni = points.getSize(); i < ni; ++i)
        {
            hkVector4 tp;
            hkVector4 vt;
            vt.load<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(points.m_vertices, i * points.m_striding));
            vt.zeroComponent<3>(); // avoid calc with NaNs
            worldToXYPlane.transformPosition(vt, tp);
            dmin.setMin(dmin, tp);
            dmax.setMax(dmax, tp);
        }
        /* Fixup zero bounds */
        {
            const hkSimdReal minExtend = hkSimdReal::getConstant<HK_QUADREAL_EPS>() * hkSimdReal::fromFloat(100.0f);
            hkVector4 diff;
            diff.setSub(dmax, dmin);
            hkVector4 minExtendV;
            minExtendV.setAll(minExtend);
            const hkVector4Comparison diffLTminExtend = diff.less(minExtendV);
            hkVector4 minSub;
            minSub.setSub(dmin, minExtend);
            hkVector4 maxAdd;
            maxAdd.setAdd(dmax, minExtend);
            dmin.setSelect(diffLTminExtend, minSub, dmin);
            dmax.setSelect(diffLTminExtend, maxAdd, dmax);
        }
        /* Keep ratio */
        hkVector4 extents;
        extents.setSub(dmax, dmin);
        if (keepRatio)
        {
            if (extents.getComponent<0>().isGreater(extents.getComponent<1>()))
            {
                const hkSimdReal half = (extents.getComponent<0>() - extents.getComponent<1>()) * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
                dmin.setComponent<1>(dmin.getComponent<1>() - half);
                dmax.setComponent<1>(dmax.getComponent<1>() + half);
                extents.broadcast<0>();
            }
            else
            {
                const hkSimdReal half = (extents.getComponent<1>() - extents.getComponent<0>()) * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
                dmin.setComponent<0>(dmin.getComponent<0>() - half);
                dmax.setComponent<0>(dmax.getComponent<0>() + half);
                extents.broadcast<1>();
            }
        }
        /* Evaluate transforms */
        m_margin = margin ? 1 : 0;
        hkVector4 ext;
        ext.setAll(hkSimdReal::fromInt32(cfgBoundary - m_margin * 2));
        ext.div<HK_ACC_MID, HK_DIV_SET_ZERO>(extents);
        ext.setComponent<2>(hkSimdReal::getConstant<HK_QUADREAL_1>());
        ext.setComponent<3>(hkSimdReal::getConstant<HK_QUADREAL_1>());
        hkMatrix4 trs;
        trs.setDiagonal(ext);
        hkVector4 offDiag;
        offDiag.setAll(hkSimdReal::fromInt32(m_margin));
        offDiag.subMul(dmin, ext);
        hkVector4 col3;
        col3.setSelect<hkVector4ComparisonMask::MASK_XY>(offDiag, trs.getColumn<3>());
        trs.setColumn<3>(col3);
        m_worldToLocal.setMul(trs, worldToXYPlane);
        __hkMatrix4UtilAlgo::setInverse(m_worldToLocal, m_localToWorld, hkSimdReal::getConstant<HK_QUADREAL_0>());
        reset();
    }

    void setDomainFromPlanarPoints(const hkStridedVertices& points, hkVector4Parameter planeNormal, bool margin, bool keepRatio, bool useMainAxis)
    {
        hkMatrix4 mat;
        mat.setIdentity();
        if (useMainAxis)
        {
            int majorAxis = planeNormal.getIndexOfMaxAbsComponent<3>();
            hkVector4 t = mat.getColumn<2>();
            mat.setColumn<2>(mat.getColumn(majorAxis));
            mat.setColumn(majorAxis, t);
            if (majorAxis < 2 && planeNormal.getComponent(majorAxis).isGreaterZero())
            {
                hkVector4 c0;
                c0.setNeg<4>(mat.getColumn<0>());
                hkVector4 c1;
                c1.setNeg<4>(mat.getColumn<1>());
                mat.setColumn<0>(c0);
                mat.setColumn<1>(c1);
            }
            else if (majorAxis == 2 && planeNormal.getComponent(majorAxis).isLessZero())
            {
                hkVector4 c0;
                c0.setNeg<4>(mat.getColumn<0>());
                mat.setColumn<0>(c0);
            }
        }
        else
        {
            const hkVector4& xyPlane = hkVector4::getConstant<HK_QUADREAL_0010>();
            hkQuaternion rot;
            hkQuaternionUtil::_computeShortestRotation(planeNormal, xyPlane, rot);
            hkTransform trs;
            trs.setRotation(rot);
            trs.setTranslation(hkVector4::getZero());
            mat.set(trs);
        }

        setDomainFromPoints(points, mat, margin, keepRatio);
    }

    void reset(bool createDomainTriangulation = true);
    Location locateVertex(int, int) const;
    Insertion insertVertex(int, int, bool, const Location&, bool);
    Insertion insertEdge(int, int, int, int, bool, const EDGEDATA*);
    Insertion insertEdge(const Vertex& v0, const Vertex& v1, bool conform, const EDGEDATA* data)
    {
        return insertEdge(v0.m_x, v0.m_y, v1.m_x, v1.m_y, conform, data);
    }

    Insertion insertEdge(const Vertex& v0, const Vertex& v1, bool conform, const EDGEDATA& data)
    {
        return insertEdge(v0, v1, conform, &data);
    }

    int partition();
    void conformEdges();

    void quantize(hkVector4Parameter v, Vertex& result) const
    {
        const int bmi = m_margin;
        const int bmx = cfgBoundary - m_margin;
        hkVector4 negRound, posRound, rounded;
        negRound.setSub(v, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        posRound.setAdd(v, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        rounded.setSelect(v.lessZero(), negRound, posRound);
        hkIntVector roundedInt;
        roundedInt.setConvertF32toS32(rounded);
        result.m_x = hkMath::clamp(int(roundedInt.getU32<0>()), bmi, bmx);
        result.m_y = hkMath::clamp(int(roundedInt.getU32<1>()), bmi, bmx);
    }

    void transformUnquantized(hkVector4Parameter v, hkVector4& x) const
    {
        m_worldToLocal.transformPosition(v, x);
    }

    void transform(hkVector4Parameter v, Vertex& result) const
    {
        hkVector4 x;
        transformUnquantized(v, x);
        quantize(x, result);
    }

    Insertion insertVertex(int x, int y, bool conform)
    {
        const Location location(locateVertex(x, y));
        return insertVertex(x, y, conform, location, false);
    }

    Insertion insertVertex(const Vertex& v, bool conform)
    {
        return insertVertex(v.m_x, v.m_y, conform);
    }
};

template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE,
          typename EDGEDATA, typename EDGEDATAPOLICY, int ORIENTATION, int ROOT_BITS, int BITS, int SETS>
struct hkgpTriangulatorType<ALLOCATOR, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEDATAPOLICY,
                            ORIENTATION, ROOT_BITS, BITS, SETS>::Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, VERTEXBASE>
{
    int m_x, m_y;
    hkUlong m_constraint : 1;
    hkUlong m_marker : 1;
    hkUlong m_data : 62;
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> EdgeData;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
    hkgpTriangulatorBase::TriangleBase, EdgeData,
    hkgpTriangulatorBase::SparseEdgeDataPolicy<EdgeData, hkContainerHeapAllocator>,
    -1, 4, 15, 0> Triangulator;

// src: PC_PDB_2019 0x141954350
// Vertex and triangle fields inferred from mesh access and pool allocation.
struct hkgpMeshBase
{
    struct VertexBase {};
    struct TriangleBase {};

    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        int m_index;
        hkVector4 m_position;
    };
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBase, Vertex*>
    {
        // src: Havok 2013.2 SDK hkgpMesh.h
        hkVector4& position(int i) { return (vertex(i)->m_position); }

        hkVector4 m_plane;
        int m_index;
        int m_planeIndex;
        int m_material;
        hkUlong m_data;
    };
    struct Edge : hkgpTopology::Edge<Edge, Triangle, Vertex*>
    {
        Edge(Triangle* t, unsigned i) : hkgpTopology::Edge<Edge, Triangle, Vertex*>(t, i) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Triangle, Vertex*>(id) {}
    };
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle>
{
public:
    struct IConvexOverlap;
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4> m_randSamples;
    hkArray<hkVector4> m_planes;
    hkArray<Triangle*> m_planeRoots;
    class hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;

    void remapPlaneIndex(int, int);
    void removePlaneTriangles(int);
    int removeOrphanVertices();
    void rebuildTrianglesTree(float);
    void retriangulateFromPlanes();
};

// src: PC_PDB_2019 0x141954350
void hkgpMesh::retriangulateFromPlanes()
{
    // Move superseded triangles to a single unused plane index for removal.
    const int retiredPlane = m_planes.getSize();
    if (!retiredPlane)
        return;

    hkArray<hkArray<Edge> > planesBoundaries;
    hkArray<int> planesMaterials;
    planesBoundaries.setSize(m_planes.getSize());
    planesMaterials.setSize(m_planes.getSize(), -1);

    // Keep only edges with no neighbor on the same plane.
    for (Triangle* t = m_triangles.getFirst(); t; t = t->next())
    {
        const int plane = t->m_planeIndex;
        if (plane < 0)
            continue;
        planesMaterials[plane] = t->m_material;
        for (int i = 0; i < 3; ++i)
        {
            Edge e(t, i);
            if (e.isNaked() || e.link().triangle()->m_planeIndex != plane)
                planesBoundaries[plane].pushBack(e);
        }
    }

    for (int plane = 0; plane < planesBoundaries.getSize(); ++plane)
    {
        const hkArray<Edge>& boundary = planesBoundaries[plane];
        hkArray<hkVector4> allVertices;
        allVertices.setSize(boundary.getSize());
        for (int i = 0; i < boundary.getSize(); ++i)
            allVertices[i] = boundary[i].triangle()->position(boundary[i].index());

        Triangulator triangulator;
        triangulator.setDomainFromPlanarPoints(allVertices, m_planes[plane], true, true, false);
        for (int i = 0; i < allVertices.getSize(); ++i)
        {
            Triangulator::Vertex v;
            triangulator.transform(allVertices[i], v);
            Triangulator::Insertion ins = triangulator.insertVertex(v, true);
            if (ins.m_type == Triangulator::Insertion::SUCCESS)
                ins.m_edge.start()->m_data = i;
        }

        for (int i = 0; i < boundary.getSize(); ++i)
        {
            Triangulator::Vertex a, b;
            triangulator.transform(boundary[i].triangle()->position(boundary[i].index()), a);
            triangulator.transform(boundary[i].end()->m_position, b);
            EdgeData data(reinterpret_cast<hkUlong>(&boundary[i]));
            triangulator.insertEdge(a, b, true, data);
        }

        if (triangulator.partition() > 1)
        {
            triangulator.conformEdges();
            remapPlaneIndex(plane, retiredPlane);
            for (Triangulator::Triangle* t = triangulator.m_mesh.m_triangles.getFirst(); t; t = t->next())
            {
                if (!(t->m_region & 1))
                    continue;

                Vertex* a = boundary[int(t->vertex(0)->m_data)].start();
                Vertex* b = boundary[int(t->vertex(1)->m_data)].start();
                Vertex* c = boundary[int(t->vertex(2)->m_data)].start();
                Triangle* replacement = m_triangles.allocate();
                replacement->m_index = -1;
                for (int j = 0; j < 3; ++j)
                    replacement->m_links[j] = 0;
                replacement->m_plane = m_planes[plane];
                replacement->m_planeIndex = plane;
                replacement->m_material = planesMaterials[plane];
                replacement->setVertices(a, b, c);
            }
        }
    }

    removePlaneTriangles(retiredPlane);
    removeOrphanVertices();
    rebuildTrianglesTree(0.0f);
    m_hasPerVertexNormals = false;
}
}   // namespace f4m_141954350
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

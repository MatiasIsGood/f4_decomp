// src/f4staging/f4blk_141800000_7_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418078f0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace f4m_1418078f0 {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkGeometry and hkGeometryProcessing
struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

struct hkGeometryProcessing
{
    template <typename T, int N, typename Allocator>
    struct PoolAllocator
    {
        struct Pool;
        Pool* m_firstPool;
    };

    template <typename T, typename Allocator>
    class HashTable
    {
        hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
        int m_numItems;
    };

    static void computeCurvature(hkGeometry& geometry, hkSimdFloat32& maxCurvature);
};

// src: PC_PDB_2019 hkgpTopology and hkgpAbstractMeshDefinitions
class hkgpTopology
{
public:
    template <typename E, typename V, typename T, typename Handle>
    struct Edge
    {
        T* m_triangle;
        unsigned int m_index;

        // Inferred inline accessors. The shared topology stores two
        // direction bits on the neighbor link and cycles indices 1,2,0.
        bool isValid() const { return m_triangle != 0; }

        const Handle& start() const
        {
            return m_triangle->m_vertices[static_cast<int>(m_index)];
        }

        const Handle& end() const
        {
            const int nextIndex = (9LL >> (2 * m_index)) & 3;
            return m_triangle->m_vertices[nextIndex];
        }

        E next() const
        {
            E edge;
            edge.m_triangle = m_triangle;
            edge.m_index = (9 >> (2 * m_index)) & 3;
            return edge;
        }

        const T* adjacent() const
        {
            const hkUint64 link = m_triangle->m_links[static_cast<int>(m_index)];
            return reinterpret_cast<const T*>(link & ~hkUint64(3));
        }

        // The constructor and next() keep boundaries in either direction.
        bool master() const
        {
            const int order = V::compare(start(), end());
            // Q14: preserve the separate ascending case seen in both iterator helpers.
            if (order < 0)
                return true;
            if (order > 0 && adjacent())
                return false;
            return true; // Boundary edge or equal endpoints.
        }
    };
};

struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename Base, typename Allocator>
    struct List
    {
        struct Item : Base
        {
            T* m_next;
            T* m_prev;
        };
        Allocator m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned int m_uid;
    };

    template <typename V, typename Base>
    struct Vertex : List<V, Base, hkGeometryProcessing::PoolAllocator<V, 32, hkContainerHeapAllocator> >::Item
    {
    };

    template <typename T, typename Base, typename Handle>
    struct Triangle : List<T, Base, hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >::Item
    {
        Handle m_vertices[3];
        hkUint64 m_links[3];
    };
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase {};
    struct BaseTriangle {};
    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        hkUint64 m_index;
        int m_lidx;
        int m_numRefs;

        // Inferred indexed vertex ordering used by the generic topology.
        static int compare(const Vertex* a, const Vertex* b)
        {
            return a->m_index < b->m_index ? -1 : a->m_index > b->m_index;
        }
    };
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUint64 m_index;
        int m_set;
        int m_material;
        int m_flags;
        int m_lidx;
    };
    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> {};
};

template <typename E, typename V, typename T, typename Allocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    struct EdgeIterator
    {
        E m_edge;

        // An end iterator converts to null. The conversion is inferred.
        operator const void*() const
        {
            return m_edge.isValid() ? this : 0;
        }

        // src: PC_PDB_2019 0x14180d1f0
        EdgeIterator& operator++()
        {
            if (m_edge.isValid())
                next();
            return *this;
        }

    private:
        friend class hkgpAbstractMesh;
        // src: PC_PDB_2019 0x14180c200
        EdgeIterator(E first) : m_edge(first)
        {
            if (m_edge.isValid() && !m_edge.master())
                next();
        }

        // src: PC_PDB_2019 0x14180ff80, retained in hkGeometryProcessing.obj.
        // Visit each boundary and one direction of each paired edge.
        void next()
        {
            if (!m_edge.isValid())
                return;
            do
            {
                // Finish this triangle before scanning the head of the next one.
                do
                {
                    m_edge = m_edge.next();
                } while (m_edge.m_index && !m_edge.master());

                if (m_edge.m_index && m_edge.master())
                    return;
                E first;
                first.m_triangle = m_edge.m_triangle->m_next;
                first.m_index = 0;
                m_edge = first;
            } while (m_edge.isValid() && !m_edge.master());
        }
    };

    // src: PC_PDB_2019 0x14180ef10
    EdgeIterator getEdgeIterator() const
    {
        E first;
        first.m_triangle = m_triangles.m_used;
        first.m_index = 0;
        return EdgeIterator(first);
    }

    typedef hkGeometryProcessing::PoolAllocator<V, 32, Allocator> VertexAllocator;
    typedef hkGeometryProcessing::PoolAllocator<T, 32, Allocator> TriangleAllocator;
    typedef typename V::Item Item;
    hkgpAbstractMeshDefinitions::List<V, Item, VertexAllocator> m_vertices;
    hkgpAbstractMeshDefinitions::List<T, Item, TriangleAllocator> m_triangles;
};

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge,
    hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
{
public:
    hkgpIndexedMesh();
    virtual ~hkgpIndexedMesh();
    void appendFromGeometry(const hkGeometry& geometry);

    struct EdgeMatch { hkgpIndexedMeshDefinitions::Edge m_edge; };
    struct SetInfos { hkArray<int> m_links; };
    hkPointerMap<hkUint64, hkgpIndexedMeshDefinitions::Vertex*, hkContainerHeapAllocator> m_vMap;
    hkGeometryProcessing::HashTable<EdgeMatch, hkContainerHeapAllocator> m_eMap;
    hkArray<hkUint64> m_invalidTriangles;
    int m_nakedEdges;
    hkArray<SetInfos> m_sets;
};

static_assert(sizeof(hkGeometry) == 48 && sizeof(hkGeometry::Triangle) == 16, "geometry");
static_assert(offsetof(hkGeometry, m_vertices) == 16 && offsetof(hkGeometry, m_triangles) == 32, "arrays");
static_assert(sizeof(hkgpIndexedMeshDefinitions::Vertex) == 32, "indexed vertex");
static_assert(offsetof(hkgpIndexedMeshDefinitions::Vertex, m_index) == 16, "vertex index");
static_assert(sizeof(hkgpIndexedMeshDefinitions::Triangle) == 88, "indexed triangle");
static_assert(offsetof(hkgpIndexedMeshDefinitions::Triangle, m_vertices) == 16, "vertex pointers");
static_assert(offsetof(hkgpIndexedMeshDefinitions::Triangle, m_links) == 40, "neighbors");
static_assert(offsetof(hkgpIndexedMeshDefinitions::Triangle, m_index) == 64, "triangle index");
static_assert(sizeof(hkgpIndexedMesh::EdgeIterator) == 16, "edge iterator");
static_assert(sizeof(hkgpIndexedMesh) == 144, "mesh");
static_assert(offsetof(hkgpIndexedMesh, m_triangles) == 40, "triangle list");
static_assert(offsetof(hkgpIndexedMesh, m_vMap) == 64, "vertex map");

// src: PC_PDB_2019 0x1418078f0
void hkGeometryProcessing::computeCurvature(hkGeometry& geometry, hkSimdFloat32& maxCurvature)
{
    hkVector4f* vertices = geometry.m_vertices.begin();
    for (int i = 0; i < geometry.m_vertices.getSize(); ++i)
        vertices[i].zeroComponent<3>();

    hkArray<hkVector4f> normals;
    normals.setSize(geometry.m_triangles.getSize());
    for (int i = 0; i < geometry.m_triangles.getSize(); ++i)
    {
        const hkGeometry::Triangle& tri = geometry.m_triangles[i];
        // Q14: bind the destination before computing the normal.
        hkVector4f& normal = normals[i];
        hkVector4f ab, ac, n;
        ab.setSub(vertices[tri.m_b], vertices[tri.m_a]);
        ac.setSub(vertices[tri.m_c], vertices[tri.m_a]);
        n.setCross(ab, ac);
        n.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal = n;
    }

    hkgpIndexedMesh mesh;
    mesh.appendFromGeometry(geometry);
    maxCurvature.setZero();

    for (hkgpIndexedMesh::EdgeIterator ei = mesh.getEdgeIterator(); ei; ++ei)
    {
        const hkgpIndexedMeshDefinitions::Edge& edge = ei.m_edge;
        const hkgpIndexedMeshDefinitions::Triangle* adjacent = edge.adjacent();
        if (adjacent)
        {
            const hkSimdFloat32 angle = hkVector4fUtil::aCos(
                normals[static_cast<int>(adjacent->m_index)].dot<3>(
                    normals[static_cast<int>(edge.m_triangle->m_index)]));
            // Q14: read endpoints in order, reduce B first, then write A first.
            hkgpIndexedMeshDefinitions::Vertex* const& a = edge.start();
            hkSimdFloat32 wa = vertices[a->m_index].getW();
            hkgpIndexedMeshDefinitions::Vertex* const& b = edge.end();
            hkSimdFloat32 wb = vertices[b->m_index].getW();
            wb.setMax(wb, angle);
            wa.setMax(wa, angle);
            vertices[a->m_index].setW(wa);
            vertices[b->m_index].setW(wb);
            maxCurvature.setMax(maxCurvature, vertices[a->m_index].getW());
            maxCurvature.setMax(maxCurvature, vertices[b->m_index].getW());
        }
    }
}
}   // namespace f4m_1418078f0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")

// @f4 0x141807d90
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141807d90 {
// src: PC_PDB_2019 0x141807d90
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
extern "C" void FUN_141696de0(void* self, void* other);

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h and hkBitField.inl (hkBitFieldStorage, hkBitFieldBase get/set)
template <class Storage>
struct hkBitFieldStorage
{
	Storage m_words;
	int m_numBits;
	__forceinline hkBitFieldStorage() : m_numBits(0) {}
	~hkBitFieldStorage() {}
	__forceinline unsigned int getOffset() const { return 0; }
};

template <class Storage>
class hkBitFieldBase
{
public:
	__forceinline hkBitFieldBase() {}
	inline ~hkBitFieldBase() {}
	void setSizeAndFill(int startBit, int numBits, int fillValue);
	__forceinline int get(int index) const
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
	}
	__forceinline void set(int index)
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		m_storage.m_words[wordIdx] |= (1 << (index & 31));
	}
protected:
	Storage m_storage;
};

typedef hkBitFieldStorage< hkArray<hkUint32, hkContainerHeapAllocator> > hkBitFieldArrayStorage;

class hkBitField : public hkBitFieldBase<hkBitFieldArrayStorage>
{
public:
	__forceinline hkBitField() {}
};

// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h (Edge), AbstractMesh/hkgpAbstractMesh.h (List, EdgeIterator, getEdgeIterator), IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)
struct hkGeometry;
struct hkGeometryProcessing
{
	template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
	struct PoolAllocator
	{
		struct Pool;
	private:
		Pool* m_firstPool;
	};
	static void fixTJunctions(hkGeometry& geometry, float maxDistance);
};

class hkgpTopology
{
public:
	typedef hkUlong Uid;
	static __forceinline Uid packUid(void* t, hkUint32 i) { return reinterpret_cast<hkUlong>(t) + (hkUlong)i; }
	template <typename T>
	static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
	{
		i = (hkUint32)(uid & 3);
		uid = hkClearBits(uid, 3);
		t = reinterpret_cast<T*>(uid);
	}
	template <typename T>
	static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

	template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
	struct Edge
	{
		typedef VERTEX tVertex;
		typedef VERTEX_MEMBER tMVertex;
		typedef TRIANGLE tTriangle;
	protected:
		static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
		static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
	public:
		__forceinline Edge() {}
		__forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
		__forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }
		__forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
		__forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
		__forceinline TRIANGLE* triangle() const { return (m_triangle); }
		__forceinline int index() const { return ((int)m_index); }
		__forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
		__forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
		__forceinline tMVertex& apex() const { return (m_triangle->vertex(ip2mod3(m_index))); }
		__forceinline bool isValid() const { return (triangle() != 0); }
		__forceinline bool isNaked() const { return (!link().isValid()); }
		__forceinline bool isMaster() const { const auto& a = start(); return tVertex::isOrdered(a, end()) || isNaked(); }
	protected:
		tTriangle* m_triangle;
		hkUint32 m_index;
	};
};

struct hkgpAbstractMeshDefinitions
{
	typedef hkgpTopology::Uid Uid;
	template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
	struct List
	{
		struct Item : public BASE
		{
			__forceinline T* next() const { return (m_next); }
			__forceinline T* prev() const { return (m_prev); }
		private:
			T* m_next;
			T* m_prev;
		};
		__forceinline T* getFirst() const { return (m_used); }
	private:
		ListAlloc m_allocator;
		T* m_used;
		int m_numUsed;
		hkUint32 m_uid;
	};
	template <typename VERTEX, typename BASE>
	struct Vertex : public List<VERTEX, BASE>::Item
	{
		typedef typename List<VERTEX, BASE>::Item tBase;
		static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
		{
			const int c((*a).compare(*b));
			if (c < 0) return (true);
			if (c > 0) return (false);
			return (true);
		}
	};
	template <typename TRIANGLE, typename BASE, typename VERTEX>
	struct Triangle : public List<TRIANGLE, BASE>::Item
	{
		typedef typename List<TRIANGLE, BASE>::Item tBase;
		__forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
		__forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
		__forceinline Uid link(int i) const { return (m_links[i]); }
		__forceinline Uid& link(int i) { return (m_links[i]); }
	private:
		VERTEX m_vertices[3];
		Uid m_links[3];
	};
};

struct hkgpIndexedMeshDefinitions
{
	struct VertexBase {};
	struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
	{
		__forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
		hkUlong m_index;
		hkInt32 m_lidx;
		hkInt32 m_numRefs;
	};
	struct BaseTriangle {};
	struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
	{
		hkUlong m_index;
		hkInt32 m_set;
		hkInt32 m_material;
		hkInt32 m_flags;
		hkInt32 m_lidx;
	};
	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
	{
		Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>() {}
		Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, e) {}
		Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id) {}
	};
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	typedef TRIANGLE Triangle;
	typedef VERTEX Vertex;
	typedef EDGE Edge;
	typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
	typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;
	typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
	typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename TRIANGLE::tBase, TrianglePoolAllocator> TriangleList;
	struct EdgeIterator
	{
	private:
		friend class hkgpAbstractMesh;
		EdgeIterator() {}
		EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
		Edge m_edge;
	public:
		__forceinline EdgeIterator& operator++() { next(); return (*this); }
		__forceinline EdgeIterator operator++(int) { EdgeIterator i = *this; next(); return (i); }
		__forceinline const Edge& operator()() const { return (m_edge); }
		__forceinline operator const EdgeIterator*() const { return (m_edge.isValid() ? this : 0); }
	private:
		void next();
	};
	__forceinline EdgeIterator getEdgeIterator() const { return (EdgeIterator(EDGE(m_triangles.getFirst(), 0))); }
	VertexList m_vertices;
	TriangleList m_triangles;
};

struct hkGeometry : hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};
	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
{
public:
	hkgpIndexedMesh();
	virtual ~hkgpIndexedMesh();
	void appendFromGeometry(const hkGeometry& geometry);
	hkUint8 m_vMap[0x10];
	hkUint8 m_eMap[0x18];
	hkArray<hkUlong, hkContainerHeapAllocator> m_invalidTriangles;
	int m_nakedEdges;
	hkUint8 unknown07c[4];
	hkUint8 m_sets[0x10];
};

struct hkGeometryUtils
{
	static void weldVertices(hkGeometry& geometry, float maxDistance);
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (TJunctionsQuery layout)
namespace hkGeometryProcessingInternals
{
	struct TJunctionsQuery
	{
		bool m_found;
		hkSimdFloat32 m_distanceSq;
		hkGeometry& m_geometry;
		hkgpIndexedMeshDefinitions::Edge m_edge;
		int m_verticesIndex[3];
		hkVector4f m_verticesPosition[3];
		TJunctionsQuery(const hkSimdFloat32& distanceSq, hkGeometry& geometry, hkgpIndexedMeshDefinitions::Edge edge)
			: m_found(false), m_distanceSq(distanceSq), m_geometry(geometry), m_edge(edge) {}
		bool processLeaf(const struct TJunctionsNodeContext& context);
	};
}

// Dynamic tree stand-ins (layouts as listed for this function's types; the internal template header is not shipped, so these helpers are written plain inline in the class).
namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};
		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}
		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* nodeA, const CODEC* nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);
			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);
			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);
			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};
	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		T getParent() const { return m_parent; }
		void setParent(T p) { m_parent = p; }
		T getChild(int i) const { return m_children[i]; }
		void setChild(int i, T c) { m_children[i] = c; }
		T getData() const { return m_children[1]; }
		void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		void getAabb(hkAabb& out) const { out = m_aabb; }
		void setAabb(const hkAabb& in) { m_aabb = in; }
		void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }
		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};
	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};
	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;
		void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		DynamicStorage() { releaseAll(); }
		~DynamicStorage() {}
		hkResult reserveNodes(int numNodes);
		void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}
		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}
		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}

			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};
	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;
		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;
		Tree() { m_root = 0; m_numLeaves = 0; m_path = 0; }
		Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		const Codec* getNode(Handle i) const { return this->m_nodes.begin() + i; }
		Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }
		int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}
		void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}
		hkUlong getRoot() const { return m_root; }
		bool isEmpty() const { return m_root == 0; }
		hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		__forceinline void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb)
		{
			Codec* newParent = getNode(this->allocateNode());
			Codec* node = getNode(insertionPoint);
			for (;;)
			{
				const Handle child0 = node->getChild(0);
				if (child0 == 0)
				{
					break;
				}
				AnisotropicMetric::MetricData data;
				this->metricInitialize(leafAabb, data);
				Codec* children[2] = { getNode(child0), getNode(node->getChild(1)) };
				node->include(leafAabb);
				node = children[this->metricSelect(data, children[0], children[1])];
			}
			const Handle newParentIndex = getIndex(newParent);
			if (node->getParent() != 0)
			{
				replaceChild(node->getParent(), getIndex(node), newParentIndex);
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent->setParent(node->getParent());
			newParent->setChild(0, getIndex(node));
			newParent->setChild(1, leafIndex);
			node->setParent(newParentIndex);
			getNode(leafIndex)->setParent(newParentIndex);
			hkAabb aabb;
			node->getAabb(aabb);
			aabb.includeAabb(leafAabb);
			newParent->setAabb(aabb);
		}
		hkResult rebuildBranchSAH(unsigned int root, hkBool rebuild, int maxNumLeaves, int minSize);
		template <typename T>
		void copyTo(T& other) const;
	};
	template <typename STORAGE>
	template <typename T>
	__forceinline typename Tree<STORAGE>::Handle Tree<STORAGE>::insert(const hkAabb& aabb, T data)
	{
		const Handle leafIndex = this->allocateNode();
		Codec* leaf = getNode(leafIndex);
		leaf->setData(data);
		leaf->setAabb(aabb);
		hkAabb leafAabb;
		getNode(leafIndex)->getAabb(leafAabb);
		if (m_root != 0)
		{
			internalInsert(leafIndex, m_root, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			getNode(leafIndex)->setParent(0);
		}
		++m_numLeaves;
		return leafIndex;
	}
}

namespace hkGeometryProcessingInternals
{
	struct TJunctionsNodeContext
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		hkAabb m_aabb;
		const hkcdDynamicTree::CodecRawUint* m_node;
		hkUint32 m_index;
	};
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h (constructor, destructor)
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		T* data = hkAllocateStack<T>(capacity);
		this->m_data = data;
		m_localMemory = data;
		this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
	}
	__forceinline ~hkLocalArray()
	{
		if (m_localMemory == this->m_data)
		{
			this->m_size = 0;
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		Dynamic() : m_stack(N) {}
		hkLocalArray<T> m_stack;
	};
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		BaseWrapper(QUERY& q) : m_query(q) {}
	};
	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		AabbOverlapsWithEarlyExitWrapper(QUERY& query) : BaseWrapper<QUERY>(query), m_continue(1) {}
		template <typename NODE_CONTEXT>
		hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, (context.m_aabb.m_max.greaterEqual(m_aabb.m_min)));
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		int select() const { return 0; }
	};
	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

static __forceinline void buildVertexTree(hkGeometry& geometry, hkgpIndexedMesh& mesh, const hkSimdFloat32& maxDist, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& vertexTree)
{
	vertexTree.reserveNodes(geometry.m_vertices.getSize());
	{
		hkBitField processed;
		processed.setSizeAndFill(0, geometry.m_vertices.getSize(), 0);
		for (hkgpIndexedMesh::EdgeIterator ei = mesh.getEdgeIterator(); ei; ++ei)
		{
			if (!ei().isNaked())
			{
				continue;
			}
			const int indices[2] = { (int)ei().start()->m_index, (int)ei().end()->m_index };
			for (int i = 0; i < 2; ++i)
			{
				if (processed.get(indices[i]))
				{
					continue;
				}
				processed.set(indices[i]);
				hkVector4f position; position.load<4, HK_IO_SIMD_ALIGNED>(reinterpret_cast<const hkReal*>(&(geometry.m_vertices[indices[i]])));
				hkAabb aabb;
				aabb.m_min.setSub(position, maxDist);
				aabb.m_max.setAdd(position, maxDist);
				vertexTree.insert(aabb, indices[i]);
			}
		}
	}
	hkResult rebuildResult = vertexTree.rebuildBranchSAH((unsigned int)vertexTree.getRoot(), true, 32, 16);
	if (rebuildResult == HK_SUCCESS && !vertexTree.isEmpty())
	{
		hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> rebuiltTree;
		vertexTree.copyTo(rebuiltTree);
		FUN_141696de0(&rebuiltTree.m_nodes, &vertexTree.m_nodes);
		const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::Handle firstFree = rebuiltTree.m_firstFree;
		rebuiltTree.m_firstFree = vertexTree.m_firstFree;
		vertexTree.m_firstFree = firstFree;
		vertexTree.m_root = 1;
		rebuiltTree.m_nodes.clearAndDeallocate();
	}
}

static __forceinline void testOverlaps(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& vertexTree, const hkAabb& bounds, hkGeometryProcessingInternals::TJunctionsQuery& query)
{
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkGeometryProcessingInternals::TJunctionsQuery> wrapper(query);
	wrapper.m_aabb = bounds;
	hkcdTreeQueriesStacks::Dynamic<64, unsigned int> stack;
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(vertexTree, stack, wrapper);
}

static __forceinline bool splitEdge(hkGeometry& geometry, const hkgpIndexedMesh::Edge& edge, const hkSimdFloat32& maxDistanceSq, const hkSimdFloat32& twiceMaxDist, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& vertexTree)
{
	const hkLong startIndex = (int)edge.start()->m_index;
	const hkLong endIndex = (int)edge.end()->m_index;
	hkVector4f edgeVector;
	edgeVector.setSub(geometry.m_vertices.begin()[startIndex], geometry.m_vertices.begin()[endIndex]);
	hkVector4f sq; sq.setDot<3>(edgeVector, edgeVector);
	const hkVector4f& squared = sq;
	const __m128& zero = _mm_cmple_ps(sq.getQuad(), _mm_setzero_ps());
	hkVector4f inv; inv.m_quad = _mm_rsqrt_ps(squared.m_quad);
	hkVector4f three; three.load<4, HK_IO_SIMD_ALIGNED>(reinterpret_cast<const hkFloat32*>(hkMath::hkSse_floatThree));
	hkVector4f half; half.m_quad = *reinterpret_cast<const hkQuadFloat32*>(hkMath::hkSse_floatHalf);
	hkVector4f correction = sq; correction.mul(inv); correction.mul(inv);
	inv.mul(half);
	three.sub(correction);
	three.mul(inv);
	three.mul(sq);
	three.m_quad = _mm_andnot_ps(zero, three.m_quad);
	if (hkSimdFloat32::convert(three.m_quad) <= twiceMaxDist)
	{
		return false;
	}
	const hkVector4f& a = geometry.m_vertices.begin()[startIndex];
	const hkVector4f& b = geometry.m_vertices.begin()[endIndex];
	hkAabb bounds;
	bounds.m_min.setMin(a, b);
	bounds.m_max.setMax(a, b);
	hkGeometryProcessingInternals::TJunctionsQuery query(maxDistanceSq, geometry, edge);
	query.m_verticesIndex[0] = static_cast<int>(startIndex);
	query.m_verticesIndex[1] = static_cast<int>(endIndex);
	query.m_verticesIndex[2] = (int)edge.apex()->m_index;
	query.m_verticesPosition[0] = geometry.m_vertices[query.m_verticesIndex[0]];
	query.m_verticesPosition[1] = geometry.m_vertices[query.m_verticesIndex[1]];
	query.m_verticesPosition[2] = geometry.m_vertices[query.m_verticesIndex[2]];
	testOverlaps(vertexTree, bounds, query);
	return query.m_found;
}

// src: PC_PDB_2019 0x141807d90
void hkGeometryProcessing::fixTJunctions(hkGeometry& geometry, float maxDistance)
{
	const hkSimdFloat32 distance = hkSimdFloat32::fromFloat(maxDistance);
	hkSimdFloat32 maxDist;
	maxDist.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>(), distance);
	const hkSimdFloat32 maxDistanceSq = maxDist * maxDist;
	const hkSimdFloat32 twiceMaxDist = maxDist + maxDist;
	for (int iteration = 0; iteration < geometry.m_vertices.getSize(); ++iteration)
	{
		bool changed = false;
		hkGeometryUtils::weldVertices(geometry, maxDistance);
		hkgpIndexedMesh mesh;
		mesh.appendFromGeometry(geometry);
		hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> vertexTree;
		buildVertexTree(geometry, mesh, maxDist, vertexTree);
		hkBitField processed;
		processed.setSizeAndFill(0, geometry.m_triangles.getSize(), 0);
		for (hkgpIndexedMesh::EdgeIterator ei = mesh.getEdgeIterator(); ei; ++ei)
		{
			const auto* triangle = ei().triangle();
			if (processed.get((int)triangle->m_index))
			{
				continue;
			}
			if (!ei().isNaked())
			{
				continue;
			}
			if (splitEdge(geometry, ei(), maxDistanceSq, twiceMaxDist, vertexTree))
			{
				processed.set((int)triangle->m_index);
				changed = true;
			}
		}
		if (!changed)
		{
			return;
		}
	}
}
}   // namespace f4m_141807d90
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

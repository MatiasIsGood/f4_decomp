// src/f4staging/f4blk_141940000_b_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14194ba40
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_14194ba40 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK
// Layouts and names follow the Havok 2014.1 geometry-processing headers (hkgpTopology.h,
// hkgpAbstractMesh.h, hkGeometryProcessing.h); only the members this function uses are declared.

namespace hkGeometryProcessing
{
	enum Primes { NEXT_PRIME_AFTER_8192 = 8209 };
	template <typename T, int N, typename ALLOCATOR = hkContainerHeapAllocator>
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

		// src: Havok 2014.1.0 SDK hkGeometryProcessing.h/.inl PoolAllocator::allocate, allocateItem
		__forceinline T* allocate() { return new (allocateItem()) T(); }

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

		// src: Havok 2014.1.0 SDK hkGeometryProcessing.inl PoolAllocator::release, releasePool
		void releasePool(Pool* pool)
		{
			ALLOCATOR allocatorType;
			hkMemoryAllocator& allocator(allocatorType.get(0));
			if (pool->m_links[0]) pool->m_links[0]->m_links[1] = pool->m_links[1]; else m_firstPool = pool->m_links[1];
			if (pool->m_links[1]) pool->m_links[1]->m_links[0] = pool->m_links[0];
			pool->~Pool();
			allocator.blockFree(pool, sizeof(Pool));
		}

		void release(T* object)
		{
			if (object)
			{
				object->~T();
				Item* item((Item*)object);
				Pool* pool((Pool*)item->m_pool);
				if (0 == --pool->m_used) releasePool(pool);
			}
		}

	private:
		Pool* allocateNewPool();

	public:
		Pool* m_firstPool;
	};
}

// src: Havok 2014.1.0 SDK hkgpTopology.h / hkgpTopology.inl (Uid helpers and Edge; only the members used here)
class hkgpTopology
{
public:
	typedef hkUlong Uid;

	static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
	template <typename T>
	static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); t = *(T**)&uid; }

	static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
	template <typename T>
	static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

	template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
	struct Edge
	{
	public:
		typedef VERTEX tVertex;
		typedef VERTEX_MEMBER tMVertex;
		typedef TRIANGLE tTriangle;

		__forceinline Edge() {}
		__forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
		__forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

		__forceinline EDGE link() const { return(EDGE(m_triangle->link(m_index))); }
		__forceinline TRIANGLE* triangle() const { return(m_triangle); }
		__forceinline int index() const { return((int)m_index); }
		__forceinline Uid uid() const { return packUid(m_triangle, m_index); }
		__forceinline bool isValid() const { return(triangle() != 0); }
		__forceinline bool isNaked() const { return(!link().isValid()); }

		__forceinline void bind(const Edge& edge) const;
		__forceinline void unbind() const;

		tTriangle* m_triangle;
		hkUint32 m_index;
	};
};

// src: Havok 2014.1.0 SDK hkgpTopology.inl (Edge::bind, release build)
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::bind(const Edge& edge) const
{
	m_triangle->link(m_index) = edge.uid();
	if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
}

// src: Havok 2014.1.0 SDK hkgpTopology.inl (Edge::unbind)
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::unbind() const
{
	if (!isNaked())
	{
		EDGE l = link();
		l.m_triangle->link(l.m_index) = 0;
	}
	m_triangle->link(m_index) = 0;
}

// src: Havok 2014.1.0 SDK hkgpAbstractMesh.h / hkgpAbstractMesh.inl (List, Vertex, Triangle)
struct hkgpAbstractMeshDefinitions
{
	typedef hkgpTopology::Uid Uid;

	template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
	struct List
	{
		struct Item : public BASE
		{
			__forceinline T* next() const { return(m_next); }
			__forceinline T*& next() { return(m_next); }
			__forceinline T* prev() const { return(m_prev); }
			__forceinline T*& prev() { return(m_prev); }
		public:
			Item() : BASE() {}
			Item& operator=(const Item&) { return(*this); }
		protected:
			Item(const Item& other) : BASE(other) {}
		private:
			T* m_next;
			T* m_prev;
		};

		List() : m_used(0), m_numUsed(0) {}
		inline T* allocate();
		inline void release(T* item);
		__forceinline T* getFirst() const { return(m_used); }
		__forceinline int getSize() const { return(m_numUsed); }
	private:
		List(const List&) {}
		void operator=(const List&) {}
	private:
		ALLOCATOR m_allocator;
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
		typedef const VERTEX& vParm;
		__forceinline void setVertices(vParm a, vParm b, vParm c) { m_vertices[0] = a; m_vertices[1] = b; m_vertices[2] = c; }
		__forceinline VERTEX vertex(int i) const { return(m_vertices[i]); }
		__forceinline VERTEX& vertex(int i) { return(m_vertices[i]); }
		__forceinline Uid link(int i) const { return(m_links[i]); }
		__forceinline Uid& link(int i) { return(m_links[i]); }
	private:
		VERTEX m_vertices[3];
		Uid m_links[3];
	};
};

template <typename T, typename BASE, typename ALLOCATOR>
inline T* hkgpAbstractMeshDefinitions::List<T, BASE, ALLOCATOR>::allocate()
{
	T* item = m_allocator.allocate();
	if (item)
	{
		item->prev() = 0;
		item->next() = m_used;
		if (m_used) m_used->prev() = item;
		m_used = item;
		m_numUsed++;
	}
	return(item);
}

template <typename T, typename BASE, typename ALLOCATOR>
inline void hkgpAbstractMeshDefinitions::List<T, BASE, ALLOCATOR>::release(T* item)
{
	T* n = item->next();
	T* p = item->prev();
	if (n) n->prev() = p;
	if (p) p->next() = n; else m_used = n;
	m_numUsed--;
	m_allocator.release(item);
}

// src: Havok 2013.2 SDK hkgpMesh.h (hkgpMeshBase; layouts confirmed by PC_PDB_2019)
struct hkgpMeshBase
{
	struct BaseVertex {};

	struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, BaseVertex>
	{
		// src: Havok 2013.2 SDK hkgpMesh.h (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR, expanded as in hkMemoryRouter.h)
		__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Vertex)); return obj; }
		__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Vertex)); } }
		__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
		__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
		__forceinline void __cdecl operator delete(void*, void*) {}
		__forceinline void __cdecl operator delete[](void*, void*) {}
		Vertex() : m_refs(-1), m_tag(-1) {}
		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
	};

	struct BaseTriangle {};

	struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
	{
		// src: Havok 2013.2 SDK hkgpMesh.h (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR, expanded as in hkMemoryRouter.h)
		__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Triangle)); return obj; }
		__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Triangle)); } }
		__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
		__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
		__forceinline void __cdecl operator delete(void*, void*) {}
		__forceinline void __cdecl operator delete[](void*, void*) {}
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		hkUlong m_tag;
		hkUlong m_leafIdx;
	};

	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
	{
		// src: Havok 2013.2 SDK hkgpMesh.h (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR, expanded as in hkMemoryRouter.h)
		__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Edge)); return obj; }
		__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Edge)); } }
		__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
		__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
		__forceinline void __cdecl operator delete(void*, void*) {}
		__forceinline void __cdecl operator delete[](void*, void*) {}
		typedef hkgpTopology::Edge<Edge, Vertex, Triangle> tBase;
		Edge() : tBase() {}
		Edge(Triangle* t, unsigned e) : tBase(t, e) {}
		Edge(hkgpTopology::Uid id) : tBase(id) {}

		// src: Havok 2014.1.0 SDK hkgpTopology.h (Edge::null); PC_PDB_2019 0x145b07e60 (its function-local static edge `e`) and 0x145b07e70 (the guard)
		static __forceinline const Edge& null();
	};
};

extern hkUint32 DAT_145b07e70;
extern hkgpMeshBase::Edge DAT_145b07e60;

// Q14: the SDK body is `static const EDGE e(0,0); return(e);` in hkgpTopology::Edge<>. The checker cannot bind a
// function-local static or its guard, so the edge and the guard are the game's data and the first-use test,
// guard set and construction are written out; the compiled code is the same as with the SDK body.
__forceinline const hkgpMeshBase::Edge& hkgpMeshBase::Edge::null()
{
	if (!(DAT_145b07e70 & 1))
	{
		DAT_145b07e70 |= 1;
		new (&DAT_145b07e60) Edge(0, 0);
	}
	return(DAT_145b07e60);
}

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	// src: Havok 2014.1.0 SDK hkgpAbstractMesh.h (both lists take VERTEX::tBase as their base, as the PDB's List<> names show)
	typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> VertexPoolAllocator;
	typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> TrianglePoolAllocator;
	typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
	typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

	virtual ~hkgpAbstractMesh();

	VertexList m_vertices;
	TriangleList m_triangles;
};

struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

// src: Havok 2014.1.0 SDK hkGeometryProcessing.h / hkGeometryProcessing.inl (HashTable, verbatim; same in 2013.2; names confirmed by PC_PDB_2019)
namespace hkGeometryProcessing
{
	template <typename VALUE, typename ALLOCATOR = hkContainerHeapAllocator>
	class HashTable
	{
	public:
		__forceinline HashTable() : m_numItems(0) {}
		__forceinline ~HashTable() {}

		__forceinline void setBucketsCount(int numBuckets);
		__forceinline void clear() { m_buckets.clear(); m_numItems = 0; }

		__forceinline hkArray<VALUE, ALLOCATOR>& lookupBucket(int hash) { return(m_buckets[((unsigned)hash) % m_buckets.getSize()]); }

		__forceinline VALUE* find(int hash, const VALUE& value);
		__forceinline VALUE* insert(int hash, const VALUE& value);

		__forceinline VALUE* find(const VALUE& value) { return(find((int)value.getHash(), value)); }
		__forceinline VALUE* insert(const VALUE& value) { return(insert((int)value.getHash(), value)); }

	public:
		hkArray<hkArray<VALUE, ALLOCATOR>, ALLOCATOR> m_buckets;
		int m_numItems;
	};

	template <typename VALUE, typename ALLOCATOR>
	__forceinline void HashTable<VALUE, ALLOCATOR>::setBucketsCount(int size)
	{
		clear();
		m_buckets.setSize(size);
		for (int i = 0; i < size; ++i)
		{
			m_buckets[i].clear();
		}
	}

	template <typename VALUE, typename ALLOCATOR>
	__forceinline VALUE* HashTable<VALUE, ALLOCATOR>::find(int hash, const VALUE& value)
	{
		hkArray<VALUE, ALLOCATOR>& values = lookupBucket(hash);
		const int index = values.indexOf(value);
		if (index == -1)
			return(0);
		else
			return(&values[index]);
	}

	template <typename VALUE, typename ALLOCATOR>
	__forceinline VALUE* HashTable<VALUE, ALLOCATOR>::insert(int hash, const VALUE& value)
	{
		++m_numItems;
		hkArray<VALUE, ALLOCATOR>& values = lookupBucket(hash);
		values.expandOne() = value;
		return(&values[values.getSize() - 1]);
	}
}

// src: Havok 2013.2 SDK hkSort.h (PC_PDB_2019: hkAlgorithm::swap<hkgpMeshBase::Vertex*> is instantiated in this unit)
namespace hkAlgorithm
{
	template <typename T>
	__forceinline void swap(T& x, T& y)
	{
		T t(x);
		x = y;
		y = t;
	}
}

class hkgpConvexHull;

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
	typedef hkgpMeshBase::Vertex Vertex;
	typedef hkgpMeshBase::Triangle Triangle;
	typedef hkgpMeshBase::Edge Edge;

	struct IConvexOverlap;

	// src: Havok 2013.2 SDK hkgpMesh.h / hkgpMesh.inl (SingleEdge; layout confirmed by PC_PDB_2019)
	struct SingleEdge
	{
		const Vertex* m_a;
		const Vertex* m_b;
		Edge m_e;
		int m_refs;
		SingleEdge() : m_a(0), m_b(0), m_e(0, 0), m_refs(0) {}
		SingleEdge(const Vertex* a, const Vertex* b) : m_a(a), m_b(b), m_e(0, 0), m_refs(0) {}
		__forceinline int hash() const;
		__forceinline bool operator==(const SingleEdge& x) const;
	};

	virtual ~hkgpMesh();

	bool setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& plane, bool normalize);
	bool setPlane(const Triangle* triangle, hkVector4f& plane, bool normalize);
	void invalidateConvexHull();
	int removeOrphanVertices();
	void FUN_141951420(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c);
	void FUN_141951430(const hkVector4f& a, const hkVector4f& b);
	void FUN_141951440(const hkVector4f& a, const hkVector4f& b);
	void FUN_141951450(const hkVector4f& a, const hkVector4f& b);

	void appendFromGeometry(const hkGeometry& geom, const hkMatrix4f& xform, int partId, bool flipOrientation, bool removeInvalidTriangles);

	const IConvexOverlap* m_iconvexoverlap;
	void* m_trianglesTree;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
	hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_planeRoots;
	hkgpConvexHull* m_convexHull;
	bool m_hasErrors;
	bool m_hasPerVertexNormals;
	float m_epsMinEdgeSqLength;
	float m_epsMinTwiceTriangleArea;
};


// src: Havok 2013.2 SDK hkgpMesh.inl (SingleEdge::hash, SingleEdge::operator==)
__forceinline int hkgpMesh::SingleEdge::hash() const
{
	int xy[2] = { *(const int*)&m_a, *(const int*)&m_b };
	if (xy[0] > xy[1]) hkAlgorithm::swap(xy[0], xy[1]);
	return(((xy[0] * 45564901) ^ (xy[1] * 95564881)) % 5564887);
}

__forceinline bool hkgpMesh::SingleEdge::operator==(const SingleEdge& x) const
{
	return(((x.m_a == m_a) && (x.m_b == m_b)) || ((x.m_a == m_b) && (x.m_b == m_a)));
}

// src: PC_PDB_2019 (hkgpMeshInternals::VertexPointer: m_vertex, m_data; constructors VertexPointer() and
// VertexPointer(const hkVector4f*, void*); getHash() const returns unsigned int)
// Q14: the hash and equality bodies are read from the game's listing (the .cpp that defines them is not held).
namespace hkgpMeshInternals
{
	struct VertexPointer
	{
		VertexPointer() {}
		VertexPointer(const hkVector4f* vertex, void* data) : m_vertex(vertex), m_data(data) {}

		hkUint32 getHash() const
		{
			hkFloat32 f[3] = { (*m_vertex)(0), (*m_vertex)(1), (*m_vertex)(2) };
			const hkUint32* u = (const hkUint32*)f;
			return u[0] * 1076768587u ^ u[1] * 1077394133u ^ u[2] * 1921969139u;
		}

		bool operator==(const VertexPointer& other) const
		{
			return m_vertex->equal(*other.m_vertex).allAreSet(hkVector4ComparisonMask::MASK_XYZ) != 0;
		}

		const hkVector4f* m_vertex;
		void* m_data;
	};
}

// src: PC_PDB_2019 0x141951420 (hkgpMesh::reportBadAreaTriangle); body from the game's listing
// @f4-second-body 0x141951420
void hkgpMesh::FUN_141951420(const hkVector4f&, const hkVector4f&, const hkVector4f&)
{
	m_hasErrors = true;
}

// src: PC_PDB_2019 0x141951430 (hkgpMesh::reportBadEdgeLength); body from the game's listing
// @f4-second-body 0x141951430
void hkgpMesh::FUN_141951430(const hkVector4f&, const hkVector4f&)
{
	m_hasErrors = true;
}

// src: PC_PDB_2019 0x141951440 (hkgpMesh::reportDuplicatedEdge); body from the game's listing
// @f4-second-body 0x141951440
void hkgpMesh::FUN_141951440(const hkVector4f&, const hkVector4f&)
{
	m_hasErrors = true;
}

// src: PC_PDB_2019 0x141951450 (hkgpMesh::reportInvalidEdgeWinding); body from the game's listing
// @f4-second-body 0x141951450
void hkgpMesh::FUN_141951450(const hkVector4f&, const hkVector4f&)
{
	m_hasErrors = true;
}

// src: PC_PDB_2019 0x141947bf0 (hkgpMesh::setPlane; params a, b, c, p, check); body from the game's listing
// @f4-second-body 0x141947bf0
bool hkgpMesh::setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& p, bool check)
{
	hkSimdFloat32 minEdgeSqLength; minEdgeSqLength.setFromFloat(m_epsMinEdgeSqLength);
	bool isValid = true;
	hkVector4f ab; ab.setSub(b, a);
	if (check && ab.lengthSquared<3>() <= minEdgeSqLength)
	{
		FUN_141951430(a, b);
		isValid = false;
	}
	hkVector4f ac; ac.setSub(c, a);
	if (check && ac.lengthSquared<3>() <= minEdgeSqLength)
	{
		FUN_141951430(a, c);
		isValid = false;
	}
	hkVector4f bc; bc.setSub(c, b);
	if (check && bc.lengthSquared<3>() <= minEdgeSqLength)
	{
		FUN_141951430(c, b);
		isValid = false;
	}
	p.setCross(ab, ac);
	p.setW(p.length<3>());
	if (check)
	{
		hkSimdFloat32 minTwiceArea; minTwiceArea.setFromFloat(m_epsMinTwiceTriangleArea);
		if (p.getW() < minTwiceArea)
		{
			FUN_141951420(a, b, c);
			isValid = false;
		}
	}
	hkSimdFloat32 invArea; invArea.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(p.getW());
	p.mul(invArea);
	p.setW(-p.dot<3>(a));
	return isValid;
}

// src: PC_PDB_2019 0x14194ba40
void hkgpMesh::appendFromGeometry(const hkGeometry& geom, const hkMatrix4f& xform, int partId, bool flipOrientation, bool removeInvalidTriangles)
{
	hkArray<Vertex*, hkContainerHeapAllocator> v_map;
	hkGeometryProcessing::HashTable<SingleEdge> edgemap;

	v_map.setSize(geom.m_vertices.getSize(), 0);
	edgemap.setBucketsCount(hkGeometryProcessing::NEXT_PRIME_AFTER_8192);

	{
		hkGeometryProcessing::HashTable<hkgpMeshInternals::VertexPointer> v_hash;
		v_hash.setBucketsCount(hkGeometryProcessing::NEXT_PRIME_AFTER_8192);

		const int numVertices = geom.m_vertices.getSize();
		for (int i = 0; i < numVertices; ++i)
		{
			hkVector4f x;
			xform.transformPosition(geom.m_vertices[i], x);
			hkgpMeshInternals::VertexPointer* item = v_hash.find(hkgpMeshInternals::VertexPointer(&x, 0));
			if (item)
			{
				v_map[i] = (Vertex*)item->m_data;
			}
			else
			{
				Vertex* v = m_vertices.allocate();
				v->m_source = geom.m_vertices[i];
				v->m_position = x;
				v->m_data.setZero();
				v_map[i] = v;
				v_hash.insert(hkgpMeshInternals::VertexPointer(&v->m_position, v));
			}
		}
	}

	// Q14: read the vertex indices through a face reference and reload the material after allocation.
	const hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>& triangles = geom.m_triangles;
	for (int i = 0; i < triangles.getSize(); ++i)
	{
		const hkGeometry::Triangle& face = triangles[i];
		Vertex* a = v_map[face.m_a];
		Vertex* b = v_map[face.m_b];
		Vertex* c = v_map[face.m_c];
		if (flipOrientation)
			hkAlgorithm::swap(b, c);
		if (a == b || b == c || c == a)
			continue;

		Triangle* t;
		{
			// Q14: limit the position copies to the plane construction scope.
			hkVector4f positions[3] = { a->m_position, b->m_position, c->m_position };

			t = m_triangles.allocate();
			t->m_partId = partId;
			t->link(0) = 0;
			t->link(1) = 0;
			t->link(2) = 0;
			t->m_tag = 0;
			t->m_material = triangles[i].m_material;
			t->setVertices(a, b, c);
			if (!setPlane(positions[0], positions[1], positions[2], t->m_plane, true))
				t->m_plane.setZero();
		}

		for (int k = 2, j = 0; j < 3; k = j++)
		{
			SingleEdge se(t->vertex(k), t->vertex(j));
			SingleEdge* item = edgemap.find(se.hash(), se);
			if (!item)
				item = edgemap.insert(se.hash(), se);
			switch (++item->m_refs)
			{
			case 1:
				item->m_e = Edge(t, k);
				break;
			case 2:
				if (se.m_a == item->m_b && se.m_b == item->m_a)
				{
					Edge(t, k).bind(item->m_e);
					item->m_e = Edge::null();
				}
				else
				{
					FUN_141951450(se.m_a->m_position, se.m_b->m_position);
				}
				break;
			default:
				FUN_141951440(se.m_a->m_position, se.m_b->m_position);
				break;
			}
		}
	}

	if (removeInvalidTriangles)
	{
		{
			hkArray<Triangle*, hkContainerHeapAllocator> trash;
			for (Triangle* t = m_triangles.getFirst(); t; t = t->next())
			{
				hkVector4f plane;
				if (!setPlane(t, plane, true) || !plane.isNormalized<3>(0.0001f))
					trash.pushBack(t);
			}
			for (int i = 0; i < trash.getSize(); ++i)
			{
				Edge(trash[i], 0).unbind();
				Edge(trash[i], 1).unbind();
				Edge(trash[i], 2).unbind();
			}
			for (int i = 0; i < trash.getSize(); ++i)
				m_triangles.release(trash[i]);
		}
		removeOrphanVertices();
	}

	invalidateConvexHull();
}
}   // namespace f4m_14194ba40
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

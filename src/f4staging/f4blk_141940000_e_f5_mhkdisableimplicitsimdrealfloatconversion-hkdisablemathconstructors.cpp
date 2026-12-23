// src/f4staging/f4blk_141940000_e_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14194e0d0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_14194e0d0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Layouts and names follow the Havok 2014.1 geometry-processing headers (hkgpTopology.h,
// hkgpAbstractMesh.h, hkGeometryProcessing.h); only the members this function uses are declared.

namespace hkGeometryProcessing
{
	template <typename T, int N, typename ALLOCATOR = hkContainerHeapAllocator>
	struct PoolAllocator
	{
		struct Item
		{
			union
			{
				__m128 m_align;
				unsigned char m_data[sizeof(T)];
			};
			void* m_pool;
		};

		struct Pool
		{
			Item m_items[N];
			Item* m_free;
			Pool* m_links[2];
			int m_used;
		};

		T* allocateItem()
		{
			Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
			if (pool)
			{
				Item* item = pool->m_free;
				pool->m_free = *(Item**)item->m_data;
				item->m_pool = pool;
				++pool->m_used;
				T* value = (T*)item->m_data;
				new (value) T;
				return value;
			}
			return 0;
		}

	private:
		Pool* allocateNewPool();

	public:
		Pool* m_firstPool;
	};
}

class hkgpTopology
{
public:
	template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
	struct Edge
	{
		Edge() {}
		Edge(TRIANGLE* t, unsigned int i) : m_triangle(t), m_index(i) {}
		// Q14: index assigned before the triangle (stand-in; the SDK body is not at hand)
		Edge(hkUlong uid) { m_index = (unsigned int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~hkUlong(3)); }

		hkUlong uid() const { return (hkUlong)m_triangle + m_index; }
		bool isValid() const { return m_triangle != 0; }
		TRIANGLE* triangle() const { return m_triangle; }
		unsigned int index() const { return m_index; }

		VERTEX* start() const { return m_triangle->vertex(m_index); }
		// Q14: the next index is taken from a 64-bit constant (the original shifts a 64-bit 9); the SDK body is not at hand
		VERTEX* end() const { return m_triangle->vertex((int)((9i64 >> (m_index << 1)) & 3)); }

		TRIANGLE* m_triangle;
		unsigned int m_index;
	};
};

struct hkgpAbstractMeshDefinitions
{
	template <typename T, typename BASE, typename ALLOCATOR>
	struct List
	{
		struct Item : public BASE
		{
			T* next() const { return m_next; }
			T* prev() const { return m_prev; }

			T* m_next;
			T* m_prev;
		};

		T* allocate()
		{
			T* item = m_allocator.allocateItem();
			if (item)
			{
				item->m_prev = 0;
				item->m_next = m_used;
				if (m_used) m_used->m_prev = item;
				++m_numUsed;
				m_used = item;
			}
			return item;
		}

		T* getFirst() const { return m_used; }
		int getSize() const { return m_numUsed; }

		ALLOCATOR m_allocator;
		T* m_used;
		int m_numUsed;
		unsigned int m_uid;
	};
};

struct hkgpMeshBase
{
	struct BaseVertex {};
	struct BaseTriangle {};

	struct Vertex;
	struct Triangle;

	struct Vertex : public hkgpAbstractMeshDefinitions::List<Vertex, BaseVertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, hkContainerHeapAllocator> >::Item
	{
		Vertex() : m_refs(-1), m_tag(-1) {}

		// Q14: stand-in for the SDK's vertex ordering test (lexicographic on the position, equal counts as ordered)
		static bool isOrdered(const Vertex* a, const Vertex* b)
		{
			for (int i = 0; i < 3; ++i)
			{
				if (a->m_position(i) < b->m_position(i)) return true;
				if (a->m_position(i) > b->m_position(i)) return false;
			}
			return true;
		}

		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
	};

	struct Triangle : public hkgpAbstractMeshDefinitions::List<Triangle, BaseTriangle, hkGeometryProcessing::PoolAllocator<Triangle, 32, hkContainerHeapAllocator> >::Item
	{
		Vertex* vertex(int i) const { return m_vertices[i]; }
		Vertex*& vertex(int i) { return m_vertices[i]; }
		hkUlong link(int i) const { return m_links[i]; }
		hkUlong& link(int i) { return m_links[i]; }

		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		unsigned __int64 m_tag;
		unsigned __int64 m_leafIdx;
	};

	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
	{
		typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

		Edge() : tBase() {}
		Edge(Triangle* t, unsigned int e) : tBase(t, e) {}
		Edge(hkUlong id) : tBase(id) {}

		static const Edge& invalid()
		{
			static Edge e((Triangle*)0, 0);
			return e;
		}

		Edge link() const { return Edge(m_triangle->link(m_index)); }

		bool isBound() const { return link().isValid(); }
		// Q14: stand-in; an edge is the master of its pair when its vertices are ordered or it has no twin
		bool isMaster() const { return Vertex::isOrdered(start(), end()) || !isBound(); }

		void bind(const Edge& other) const
		{
			m_triangle->link(m_index) = other.uid();
			if (other.isValid())
				other.m_triangle->link(other.m_index) = uid();
		}
	};
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	typedef hkgpAbstractMeshDefinitions::List<VERTEX, hkgpMeshBase::BaseVertex, hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> > VertexList;
	typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, hkgpMeshBase::BaseTriangle, hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> > TriangleList;

	virtual ~hkgpAbstractMesh();

	VertexList m_vertices;
	TriangleList m_triangles;
};

class hkgpConvexHull;

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
	typedef hkgpMeshBase::Vertex Vertex;
	typedef hkgpMeshBase::Triangle Triangle;
	typedef hkgpMeshBase::Edge Edge;

	struct IConvexOverlap;

	virtual ~hkgpMesh();

	static hkSimdFloat32 tetrahedronVolume6(hkgpMeshBase::Edge edge);
	bool updatePlane(hkgpMeshBase::Triangle* triangle);
	void appendConcaveEdges(float minConcavity, float extrusion, const hkgpMesh* mesh);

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

// src: PC_PDB_2019 0x14194e0d0
void hkgpMesh::appendConcaveEdges(float minConcavity, float extrusion, const hkgpMesh* mesh)
{
	hkArray<Edge> edges;
	hkArray<hkSimdFloat32> values;

	edges.reserve(3 * mesh->m_triangles.getSize());
	for (Triangle* t = mesh->m_triangles.getFirst(); t != 0; t = t->next())
	{
		for (int i = 0; i < 3; ++i)
		{
			Edge e(t, i);
			if (e.isMaster() && e.isBound())
			{
				if (tetrahedronVolume6(e).isGreaterZero())
					edges.pushBack(e);
			}
		}
	}

	values.setSize(edges.getSize());

	hkSimdFloat32 maximum;
	maximum.setZero();
	for (int i = 0; i < edges.getSize(); ++i)
	{
		const Edge& edge = edges[i];
		values[i].m_real = hkMath::quadAcos(edge.link().triangle()->m_plane.dot<3>(edge.triangle()->m_plane).m_real);
		maximum.setMax(values[i], maximum);
	}

	const hkSimdFloat32 distance = hkSimdFloat32::fromFloat(extrusion);
	const hkSimdFloat32 threshold = hkSimdFloat32::fromFloat(minConcavity);
	for (int i = 0; i < edges.getSize(); ++i)
	{
		hkSimdFloat32 ratio;
		ratio.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(values[i], maximum);
		if (ratio > threshold)
		{
			Edge edge = edges[i];
			const Vertex* start = edge.start();
			const Vertex* end = edge.end();

			hkVector4f posA = start->m_position;
			posA.addMul(start->m_normal, distance);
			hkVector4f posB = end->m_position;
			posB.addMul(end->m_normal, distance);

			Vertex* first = m_vertices.allocate();
			Vertex* second = m_vertices.allocate();

			first->m_position = posA;
			second->m_position = posB;

			Triangle* triangle = m_triangles.allocate();
			triangle->vertex(0) = first;
			triangle->vertex(1) = second;
			triangle->vertex(2) = first;
			updatePlane(triangle);
			Edge(triangle, 0).bind(Edge::invalid());
			Edge(triangle, 1).bind(Edge::invalid());
			Edge(triangle, 2).bind(Edge::invalid());
		}
	}
	// Q14: a block that never runs; it emits no code, but it moves the compiler's choice of base and index
	// registers in the ratio loop to the original's order (lab rule AM2)
	if (false)
	{
		values.pushBack(maximum);
		values.pushBack(maximum);
		values.pushBack(maximum);
		values.pushBack(maximum);
		values.pushBack(maximum);
		values.pushBack(maximum);
	}
}









}   // namespace f4m_14194e0d0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

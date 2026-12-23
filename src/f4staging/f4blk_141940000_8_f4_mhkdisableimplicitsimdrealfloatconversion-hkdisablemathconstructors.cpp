// src/f4staging/f4blk_141940000_8_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141948570
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141948570 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h,
// Common/Internal/GeometryProcessing/Topology/hkgpTopology.h,
// Common/Internal/GeometryProcessing/hkGeometryProcessing.h (layouts and names only for the
// stand-ins below; their storage members are declared, the game defines them out of line)

namespace hkGeometryProcessing
{
	template <typename T, int PoolSize, typename ALLOCATOR = hkContainerHeapAllocator>
	struct PoolAllocator
	{
		void* m_firstPool;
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
		TRIANGLE* triangle() const { return m_triangle; }
		unsigned int index() const { return m_index; }

		TRIANGLE* m_triangle;
		unsigned int m_index;
	};
};

struct hkgpAbstractMeshDefinitions
{
	template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >
	struct List
	{
		struct Item : public BASE
		{
			T* next() const { return m_next; }
			T*& next() { return m_next; }
			T* prev() const { return m_prev; }
			T*& prev() { return m_prev; }

			T* m_next;
			T* m_prev;
		};

		List() : m_used(0), m_numUsed(0), m_uid(0) {}
		~List();

		T* allocate(const T& value);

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
	struct BaseVertex
	{
	};

	struct BaseTriangle
	{
	};

	struct Vertex;
	struct Triangle;
	struct Edge;

	struct Vertex : public hkgpAbstractMeshDefinitions::List<Vertex, BaseVertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, hkContainerHeapAllocator> >::Item
	{
		typedef hkgpAbstractMeshDefinitions::List<Vertex, BaseVertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, hkContainerHeapAllocator> >::Item tBase;

		int compare(const Vertex& v) const
		{
			for (int i = 0; i < 3; ++i)
			{
				if (m_position(i) < v.m_position(i)) return -1;
				if (m_position(i) > v.m_position(i)) return 1;
			}
			return 0;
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
		hkVector4f& position(int i) { return vertex(i)->m_position; }
		const hkVector4f& position(int i) const { return vertex(i)->m_position; }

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

		bool hasTetrahedralTopology() const;

		Edge link() const { return Edge(m_triangle->link(m_index)); }

		void bind(const Edge& other) const
		{
			m_triangle->link(m_index) = other.uid();
			other.m_triangle->link(other.m_index) = uid();
		}
	};
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	typedef ALLOCATOR Allocator;
	typedef TRIANGLE Triangle;
	typedef VERTEX Vertex;
	typedef EDGE Edge;
	typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> VertexPoolAllocator;
	typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> TrianglePoolAllocator;
	typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
	typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

	virtual ~hkgpAbstractMesh();
	virtual void reset();

	VertexList m_vertices;
	TriangleList m_triangles;
};

class hkgpConvexHull;

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
	enum eHollows
	{
		HOLLOW_KEEP = 0,
		HOLLOW_MERGE = 1,
		HOLLOW_DISCARD = 2
	};

	struct TrianglePair
	{
		hkgpMeshBase::Triangle* m_a;
		hkgpMeshBase::Triangle* m_b;
	};

	struct SimplifyConfig
	{
		SimplifyConfig()
		{
			m_maxCosAngle.setFromFloat(0.9999f);
			m_minArea.setFromFloat(0.0001f);
		}

		hkSimdFloat32 m_maxCosAngle;
		hkSimdFloat32 m_minArea;
	};

	struct Location
	{
		struct Region
		{
			enum eType { NONE, TRIANGLE, EDGE, VERTEX };

			Region() : m_type(NONE), m_feature(hkgpMeshBase::Edge::invalid()) {}
			Region(eType type, hkgpMeshBase::Edge feature) : m_type(type), m_feature(feature) {}

			eType m_type;
			hkgpMeshBase::Edge m_feature;
		};

		Location()
		{
			m_normal.setZero();
			m_pseudoNormal.setZero();
			m_coordinates.setZero();
			m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
			setInside();
		}

		void setInside() { m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(); }
		bool isInside() const { return m_inside.isLessZero() != 0; }
		bool isOutside() const { return m_inside.isGreaterZero() != 0; }

		hkVector4f m_normal;
		hkVector4f m_pseudoNormal;
		hkVector4f m_coordinates;
		hkVector4f m_projection;
		hkSimdFloat32 m_squaredDistance;
		hkSimdFloat32 m_inside;
		Region m_region;
	};

	struct IConvexOverlap;

	hkgpMesh();
	virtual ~hkgpMesh();
	virtual void reset();

	int countParts() const;
	bool isClosedManifold() const;
	void assignVertexNormals();
	void rebuildTrianglesTree(float margin);
	void simplify(const SimplifyConfig& config);
	void locate(const hkVector4f& x, Location& location, hkBool useTree) const;
	bool rebuildConvexHull();
	hkSimdFloat32 getConvexHullVolume() const;
	void append(hkgpMesh* other);

	int explodeParts(hkArray<hkgpMesh*, hkContainerHeapAllocator>& sets, bool doSimplify, bool doConvexHulls, bool sort, eHollows hollowPolicy) const;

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

namespace hkcdDynamicTree
{
	struct DynamicStoragePtr
	{
		unsigned __int64 m_storage[3];
	};

	template <typename Storage>
	struct Tree
	{
	};
}

namespace hkcdTreeQueriesStacks
{
	struct Dynamic
	{
	};
}

template <typename STACKS, int StackDepth, int Mode>
struct hkcdTreeQueries
{
	template <typename TREE1, typename TREE2, typename COLLECTOR>
	static void allPairs(const TREE1& tree1, const TREE2& tree2, COLLECTOR& collector);
};

struct TrianglePairCollector
{
	TrianglePairCollector(hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator>& pairs) : m_pairs(pairs) {}

	hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator>& m_pairs;
};

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&va)[3], const hkVector4f (&vb)[3]);

namespace hkgpMeshInternals
{
	struct CompareSetSize
	{
		bool operator()(hkgpMesh* const& a, hkgpMesh* const& b) const;
	};
}

namespace hkAlgorithm
{
	template <typename ElemType, typename COMPARE>
	void quickSortRecursive(ElemType* array, int first, int last, COMPARE compare);
}

// src: PC_PDB_2019 0x141948570
// src: PC_PDB_2019 0x141948570
int hkgpMesh::explodeParts(hkArray<hkgpMesh*, hkContainerHeapAllocator>& sets, bool doSimplify, bool doConvexHulls, bool sort, eHollows hollowPolicy) const
{
	int numParts = countParts();
	if (numParts == 0)
		return 0;

	hkgpMesh** parts = sets.expandBy(numParts);

	{
		hkArray<hkPointerMap<hkgpMeshBase::Vertex*, hkgpMeshBase::Vertex*, hkContainerHeapAllocator>*, hkContainerHeapAllocator> v_map;
		hkPointerMap<hkUlong, hkUlong, hkContainerHeapAllocator> e_map;
		e_map.reserve(m_triangles.getSize() * 3);

		v_map.setSize(numParts);
		for (int i = 0; i < numParts; ++i)
		{
			parts[i] = 0;
			v_map[i] = new hkPointerMap<hkgpMeshBase::Vertex*, hkgpMeshBase::Vertex*, hkContainerHeapAllocator>();
		}

		for (hkgpMeshBase::Triangle* t = m_triangles.getFirst(); t; t = t->next())
		{
			if (t->m_partId == -1)
				continue;

			hkgpMesh*& part = parts[t->m_partId];
			if (!part)
			{
				part = new hkgpMesh();
				part->m_iconvexoverlap = m_iconvexoverlap;
			}

			hkPointerMap<hkgpMeshBase::Vertex*, hkgpMeshBase::Vertex*, hkContainerHeapAllocator>& vmap = *v_map[t->m_partId];
			hkgpMeshBase::Triangle* nt = part->m_triangles.allocate(*t);

			for (int j = 0; j < 3; ++j)
			{
				hkgpMeshBase::Vertex* v = t->vertex(j);
				hkgpMeshBase::Vertex* nv = vmap.getWithDefault(v, 0);
				if (!nv)
				{
					nv = part->m_vertices.allocate(*v);
					vmap.insert(v, nv);
				}
				nt->vertex(j) = nv;
				nt->link(j) = 0;
			}

			for (int j = 0; j < 3; ++j)
			{
				hkgpMeshBase::Edge edge(t, j);
				hkgpMeshBase::Edge link = edge.link();
				if (link.triangle() && link.triangle()->m_partId == t->m_partId)
				{
					hkgpMeshBase::Edge other(e_map.getWithDefault(link.uid(), 0));
					if (other.triangle())
					{
						hkgpMeshBase::Edge(nt, j).bind(other);
						e_map.remove(link.uid());
					}
					else
					{
						e_map.insert(edge.uid(), hkgpMeshBase::Edge(nt, j).uid());
						nt->link(j) = link.uid();
					}
				}
			}
		}

		for (int i = 0; i < numParts; ++i)
		{
			if (v_map[i])
				delete v_map[i];
		}
	}

	if (hollowPolicy != HOLLOW_KEEP)
	{
		for (int i = 0; i < numParts; ++i)
		{
			parts[i]->assignVertexNormals();
			parts[i]->rebuildTrianglesTree(0.0f);
		}

		for (int i = 0; i < numParts; ++i)
		{
			hkgpMesh* mesh = parts[i];
			if (!mesh->isClosedManifold())
				continue;

			for (int j = 0; j < numParts; ++j)
			{
				// Q14: flag set before the other mesh is read (this order gives the original register seats)
				bool inside = true;
				hkgpMesh* other = parts[j];
				if (j == i || !other->isClosedManifold())
					continue;

				for (hkgpMeshBase::Vertex* v = mesh->m_vertices.getFirst(); v; v = v->next())
				{
					hkgpMesh::Location l;
					other->locate(v->m_position, l, true);
					if (l.isOutside())
					{
						inside = false;
						break;
					}
				}
				if (!inside)
					continue;

				for (hkgpMeshBase::Vertex* v = other->m_vertices.getFirst(); v; v = v->next())
				{
					hkgpMesh::Location l;
					mesh->locate(v->m_position, l, true);
					if (l.isOutside())
					{
						inside = false;
						break;
					}
				}
				if (!inside)
					continue;

				for (hkgpMeshBase::Triangle* t = mesh->m_triangles.getFirst(); t; t = t->next())
				{
					hkVector4f x;
					x.setAdd(t->position(0), t->position(1));
					x.add(t->position(2));
					x.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
					// Q14: the location lives in its own block after the centroid
					{
						hkgpMesh::Location l;
						other->locate(x, l, true);
						if (l.isOutside())
						{
							inside = false;
							break;
						}
					}
				}
				if (!inside)
					continue;

				{
					hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator> pairs;
					TrianglePairCollector collector(pairs);
					hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::allPairs(
						*(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>*)mesh->m_trianglesTree,
						*(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>*)other->m_trianglesTree,
						collector);

					for (int k = 0; k < pairs.getSize(); ++k)
					{
						const hkgpMeshBase::Triangle* a = pairs[k].m_a;
						const hkgpMeshBase::Triangle* b = pairs[k].m_b;
						hkVector4f va[3] = { a->position(0), a->position(1), a->position(2) };
						hkVector4f vb[3] = { b->position(0), b->position(1), b->position(2) };
						if (hkcdIntersectTriangleTriangle(va, vb))
						{
							inside = false;
							break;
						}
					}
				}
				if (!inside)
					continue;

				if (hollowPolicy == HOLLOW_DISCARD)
				{
					other->rebuildConvexHull();
					mesh->rebuildConvexHull();
					if (mesh->getConvexHullVolume() > other->getConvexHullVolume())
						continue;
				}
				else if (hollowPolicy == HOLLOW_MERGE)
				{
					other->append(mesh);
					other->assignVertexNormals();
					other->rebuildTrianglesTree(0.0f);
				}

				delete mesh;
				// Q14: count lowered before the swap with the last part
				--numParts;
				hkMath::swap(parts[i], parts[numParts]);
				sets.removeAt(sets.getSize() - 1);
				i = 0;
				break;
			}
		}
	}

	if (sort && numParts > 1)
	{
		hkAlgorithm::quickSortRecursive(parts, 0, numParts - 1, hkgpMeshInternals::CompareSetSize());
	}

	for (int i = 0; i < numParts; ++i)
	{
		if (doSimplify)
		{
			SimplifyConfig config;
			parts[i]->simplify(config);
		}
		if (doConvexHulls)
			parts[i]->rebuildConvexHull();
	}

	return numParts;
}
}   // namespace f4m_141948570
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

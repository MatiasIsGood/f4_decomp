// src/f4staging/f4blk_1419e0000_f_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419efdc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419efdc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/hkGeometry.h
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4f> m_vertices;
	hkArray<Triangle> m_triangles;
};

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
public:
	static void weldVertices(hkGeometry&, float);
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
class hkgpTopology
{
public:
	typedef hkUlong Uid;

	static __forceinline Uid packUid(void* t, hkUint32 i) { return reinterpret_cast<hkUlong>(t) + i; }
	template <typename T>
	static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i)
	{
		i = static_cast<hkUint32>(uid & 3);
		uid = uid & ~hkUlong(3);
		t = reinterpret_cast<T*>(uid);
	}

	template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
	struct Edge
	{
		typedef VERTEX tVertex;
		typedef VERTEX_MEMBER tMVertex;
		typedef TRIANGLE tTriangle;

		static __forceinline unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
		static __forceinline unsigned ip2mod3(unsigned i) { return (0x12 >> (i << 1)) & 3; }

		__forceinline Edge() {}
		__forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
		__forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

		__forceinline EDGE next() const { return EDGE(m_triangle, ip1mod3(m_index)); }
		__forceinline EDGE prev() const { return EDGE(m_triangle, ip2mod3(m_index)); }
		__forceinline EDGE link() const { return EDGE(m_triangle->link(m_index)); }
		__forceinline tTriangle* triangle() const { return m_triangle; }
		__forceinline int index() const { return static_cast<int>(m_index); }
		__forceinline tMVertex& start() const { return m_triangle->vertex(m_index); }
		__forceinline tMVertex& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
		__forceinline tMVertex& apex() const { return m_triangle->vertex(ip2mod3(m_index)); }
		__forceinline bool isValid() const { return triangle() != 0; }
		__forceinline bool isNaked() const { return !link().isValid(); }
		__forceinline bool isMaster() const { return tVertex::isOrdered(start(), end()) || isNaked(); }

	protected:
		tTriangle* m_triangle;
		hkUint32 m_index;
	};
};

// src: Havok 2013.2.0 SDK, hkgpIndexedMesh.h (mesh definitions)
struct hkgpIndexedMeshDefinitions
{
	struct Vertex
	{
		Vertex* m_next;
		Vertex* m_prev;
		hkUlong m_index;
		int m_lidx;
		int m_numRefs;

		__forceinline Vertex* next() const { return m_next; }
		__forceinline int compare(const Vertex& other) const
		{
			return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0);
		}
		static __forceinline bool isOrdered(const Vertex* a, const Vertex* b)
		{
			const int c = a->compare(*b);
			if (c < 0) return true;
			if (c > 0) return false;
			return true;
		}
	};

	struct Triangle
	{
		Triangle* m_next;
		Triangle* m_prev;
		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkUlong m_index;
		int m_set;
		int m_material;
		int m_flags;
		int m_lidx;

		__forceinline Triangle* next() const { return m_next; }
		__forceinline Vertex*& vertex(int i) { return m_vertices[i]; }
		__forceinline Vertex* const& vertex(int i) const { return m_vertices[i]; }
		__forceinline hkUlong& link(int i) { return m_links[i]; }
		__forceinline hkUlong link(int i) const { return m_links[i]; }
	};

	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
	{
		Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>() {}
		Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, e) {}
		Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id) {}
	};
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	typedef ALLOCATOR Allocator;
	typedef TRIANGLE Triangle;
	typedef VERTEX Vertex;
	typedef EDGE Edge;

	struct VertexIterator
	{
	private:
		friend class hkgpAbstractMesh;
		VertexIterator() {}
		VertexIterator(Vertex* first) : m_vertex(first) {}
		Vertex* m_vertex;

	public:
		__forceinline VertexIterator& operator++() { if (m_vertex) m_vertex = m_vertex->next(); return *this; }
		__forceinline Vertex* operator()() const { return m_vertex; }
		operator const VertexIterator*() const { return m_vertex ? this : 0; }
	};

	struct TriangleIterator
	{
	private:
		friend class hkgpAbstractMesh;
		TriangleIterator() {}
		TriangleIterator(Triangle* first) : m_triangle(first) {}
		Triangle* m_triangle;

	public:
		__forceinline TriangleIterator& operator++() { if (m_triangle) m_triangle = m_triangle->next(); return *this; }
		__forceinline Triangle* operator()() const { return m_triangle; }
		__forceinline operator const TriangleIterator*() const { return m_triangle ? this : 0; }
	};

	struct EdgeIterator
	{
	private:
		friend class hkgpAbstractMesh;
		EdgeIterator() {}
		EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
		Edge m_edge;

	public:
		__forceinline EdgeIterator& operator++() { if (m_edge.isValid()) next(); return *this; }
		__forceinline Edge operator()() const { return m_edge; }
		__forceinline operator const EdgeIterator*() const { return m_edge.isValid() ? this : 0; }

	private:
		inline void next();
	};

	struct VertexList
	{
		void* m_firstPool;
		Vertex* m_used;
		int m_numUsed;
		hkUint32 m_uid;
		__forceinline Vertex* getFirst() const { return m_used; }
	};

	struct TriangleList
	{
		void* m_firstPool;
		Triangle* m_used;
		int m_numUsed;
		hkUint32 m_uid;
		__forceinline Triangle* getFirst() const { return m_used; }
	};

	virtual ~hkgpAbstractMesh();
	virtual void reset();

	__forceinline VertexIterator getVertexIterator() const { return VertexIterator(m_vertices.getFirst()); }
	__forceinline TriangleIterator getTriangleIterator() const { return TriangleIterator(m_triangles.getFirst()); }
	__forceinline EdgeIterator getEdgeIterator() const { return EdgeIterator(Edge(m_triangles.getFirst(), 0)); }

	VertexList m_vertices;
	TriangleList m_triangles;
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.inl
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
inline void hkgpAbstractMesh<EDGE, VERTEX, TRIANGLE, ALLOCATOR>::EdgeIterator::next()
{
	for (; m_edge.isValid();)
	{
		do
		{
			m_edge = m_edge.next();
		} while (m_edge.index() && !m_edge.isMaster());
		if (m_edge.index() == 0 || !m_edge.isMaster())
		{
			m_edge = Edge(m_edge.triangle()->next(), 0);
			if (m_edge.isValid() && m_edge.isMaster()) break;
		}
		else break;
	}
}

// src: Havok 2013.2.0 SDK, hkgpIndexedMesh.h
class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
{
public:
	typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator> Parent;

	struct EdgeBarrier
	{
		virtual ~EdgeBarrier() {}
		virtual bool isBlocked(Edge e) const { return false; }
	};

	struct SetInfos
	{
		hkArray<int> m_links;
	};

	void appendFromGeometry(const hkGeometry& geometry);
	void computeSets(const EdgeBarrier& barriers);

	hkUint8 unknown040[0x10];
	hkUint8 unknown050[0x18];
	hkArray<hkUlong> m_invalidTriangles;
	int m_nakedEdges;
	hkArray<SetInfos> m_sets;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
template <class Storage>
struct hkBitFieldStorage
{
	__forceinline hkBitFieldStorage() : m_words(), m_numBits(0) {}
	Storage m_words;
	int m_numBits;
};

typedef hkBitFieldStorage< hkArray<hkUint32> > hkBitFieldArrayStorage;

template <class Storage>
class hkBitFieldBase
{
public:
	__forceinline hkBitFieldBase() : m_storage() {}
	inline ~hkBitFieldBase() {}

	__forceinline int get(int index) const
	{
		const int wordIdx = index >> 5;
		return (m_storage.m_words[wordIdx] >> (index & 31)) & 1;
	}

	__forceinline void set(int index)
	{
		const int wordIdx = index >> 5;
		m_storage.m_words[wordIdx] |= (1 << (index & 31));
	}

	void setSizeAndFill(int startBit, int numBits, int fillValue);

protected:
	Storage m_storage;
};

class hkBitField : public hkBitFieldBase< hkBitFieldArrayStorage >
{
public:
	typedef hkBitFieldBase< hkBitFieldArrayStorage > Base;
	__forceinline hkBitField() : Base() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Tree/hkSortedTree.h
struct hkSortedTreeBase
{
	struct Prng
	{
		__forceinline void reset() { m_x = 123456789; m_y = 234567891; m_z = 345678912; m_w = 456789123; m_c = 0; }
		__forceinline hkUint32 nextUint32()
		{
			m_y ^= (m_y << 5);
			m_y ^= (m_y >> 7);
			m_y ^= (m_y << 22);
			const int t = static_cast<int>(m_z + m_w + m_c);
			m_z = m_w;
			m_c = t < 0 ? 1 : 0;
			m_w = static_cast<hkUint32>(t & 2147483647);
			m_x += 1411392427;
			return m_x + m_y + m_w;
		}
		__forceinline int nextInt32() { return static_cast<int>(nextUint32() >> 1); }

		hkUint32 m_x, m_y, m_z, m_w, m_c;
	};
};

template <typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
	struct Node
	{
		T m_value;
		INDEX m_children[2];
		INDEX m_parent;
	};

	void preAllocateNodes(int count);

	hkArray<Node> m_nodes;
	int m_size;
	INDEX m_root;
	INDEX m_free;
	hkSortedTreeBase::Prng m_prng;
};

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/hkAlgorithm.h (functors and sort entry)
namespace hkAlgorithm
{
	template <typename T>
	class less
	{
	public:
		bool operator()(const T& a, const T& b) const;
	};

	template <typename T>
	class greater
	{
	public:
		bool operator()(const T& a, const T& b) const;
	};

	template <typename T>
	__forceinline void swap(T& a, T& b)
	{
		T t = a;
		a = b;
		b = t;
	}

	template <typename T, typename COMP>
	void quickSortRecursive(T* a, int lo, int hi, COMP comp);

	template <typename T, typename COMP>
	__forceinline void quickSort(T* pArr, int iSize, COMP cmpLess)
	{
		if (iSize > 1)
		{
			quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
		}
	}

	template <typename T>
	__forceinline void quickSort(T* pArr, int iSize)
	{
		quickSort(pArr, iSize, less<T>());
	}
}

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h
struct hkGeometryProcessing
{
	static __forceinline hkSimdFloat32 tetrahedronVolume6(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
	{
		hkMatrix3f m;
		m.getColumn<0>().setSub(b, a);
		m.getColumn<1>().setSub(c, a);
		m.getColumn<2>().setSub(d, a);
		return m.getDeterminant();
	}
};

// src: Havok 2013.2.0 SDK, hkgpCgo.h
struct hkgpCgo
{
	struct Tracker
	{
		virtual ~Tracker() {}
		virtual void edgeFlip(int vertexFrom, int vertexTo) = 0;
		virtual void edgeCollapse(int vertexFrom, int vertexTo, const hkVector4f& position, float error) = 0;
		virtual void setClusterId(const int* triangleIndices, int numTriangles, int cid) {}
	};

	struct Config
	{
		enum VertexSemantic { VS_NONE, VS_WEIGHT, VS_DISTANCE, VS_FACTOR, VS_OFFSET };
		enum VertexCombinator { VC_MIN, VC_MAX, VC_MEAN };
		enum SolverAccuracy { SA_FAST = 4, SA_NORMAL = 8, SA_ACCURATE = 16, SA_HIGH = 64 };

		VertexSemantic m_semantic;
		VertexCombinator m_combinator;
		float m_maxDistance;
		float m_maxShrink;
		float m_maxAngle;
		float m_minEdgeRatio;
		float m_maxAngleDrift;
		float m_weldDistance;
		float m_updateThreshold;
		float m_degenerateTolerance;
		int m_maxVertices;
		hkBool m_inverseOrientation;
		hkBool m_proportionalShrinking;
		hkBool m_multiPass;
		hkBool m_multiThreaded;
		hkBool m_protectNakedBoundaries;
		hkBool m_protectMaterialBoundaries;
		hkBool m_decimateComponents;
		Tracker* m_tracker;
		SolverAccuracy m_solverAccuracy;
		float m_minDistance;
		float m_minConvergence;
		hkBool m_project;
		hkBool m_buildClusters;
		hkBool m_useAccumulatedError;
		hkBool m_useLegacySolver;
	};

protected:
	hkgpCgo() {}
};

struct hkgpCgoInternal : public hkgpCgo
{
	struct ICustomMetric
	{
		virtual ~ICustomMetric();
		virtual void onReset(hkgpCgoInternal*);
		virtual void onBake();
		virtual void onLoad(hkGeometry*);
	};

	struct HTriangle
	{
		hkgpIndexedMeshDefinitions::Triangle* m_triangle;
		HTriangle() : m_triangle(0) {}
		HTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle) : m_triangle(triangle) {}
		bool operator<(const HTriangle& other) const;
		bool operator==(const HTriangle& other) const;
	};

	struct Action
	{
		unsigned m_flip : 1;
		unsigned m_collapse : 1;
		Action() : m_flip(0), m_collapse(0) {}
	};

	struct VertexInfo
	{
		hkArray<int> m_planes;
		hkArray<HTriangle> m_ring;
		hkArray<int> m_cluster;
		float m_error;
		bool m_isFixed;
		bool m_isNaked;
		int m_material;
		~VertexInfo();
	};

	struct EdgeInfo;

	struct TriangleInfo
	{
		hkVector4f m_plane;
		EdgeInfo* m_edges[3];
		int m_planes[3];
		int m_cid;
		bool m_removed;
	};

	struct EdgeInfo
	{
		hkgpIndexedMeshDefinitions::Edge m_edge;
		hkVector4f m_vertex;
		float m_error;
		Action m_action;
		int m_nodeIndex;
		int m_invalidIndex;
		static int compare(const EdgeInfo* a, const EdgeInfo* b);
	};

	struct Set
	{
		float m_error;
		int m_index;
		bool operator>(const Set& other) const;
	};

	Config m_config;
	ICustomMetric* m_cstMetric;
	hkGeometry* m_geometry;
	hkgpIndexedMesh m_topology;
	hkArray<VertexInfo> m_vertices;
	hkArray<TriangleInfo> m_triangles;
	hkArray<EdgeInfo> m_edgesStorage;
	hkSortedTree<EdgeInfo*, EdgeInfo, int, 16> m_edgesTree;
	hkArray<EdgeInfo*> m_invalidEdges;
	hkArray<Set> m_sets;
	hkUint8 unknown170[0xA8];
	hkUint8 unknown218[0x28];

	void load(hkGeometry* geometry);
	void reset();
	bool update();
	void setEdgeInfo(hkgpIndexedMeshDefinitions::Edge, EdgeInfo*);
};

static __forceinline void computeTrianglePlane(hkVector4f a, hkVector4f b, hkVector4f c, bool flip, hkVector4f& plane)
{
	hkVector4f ab; ab.setSub(b, a);
	hkVector4f ac; ac.setSub(c, a);
	hkVector4f n; n.setCross(ab, ac);
	n.normalize3();
	plane.setXYZ_W(n, -a.dot3(n));
	if (flip)
	{
		plane.setNeg<4>(plane);
	}
}

// src: PC_PDB_2019 0x1419efdc0
void hkgpCgoInternal::load(hkGeometry* geometry)
{
	reset();

	hkSimdFloat32 cosMaxAngle;
	cosMaxAngle.setFromFloat(hkMath::cos(m_config.m_maxAngle));

	if (m_cstMetric)
	{
		m_cstMetric->onLoad(geometry);
	}

	if (m_config.m_weldDistance >= 0.0f)
	{
		hkGeometryUtils::weldVertices(*geometry, m_config.m_weldDistance);
	}

	m_geometry = geometry;
	m_topology.appendFromGeometry(*geometry);

	m_vertices.setSize(m_geometry->m_vertices.getSize());
	m_triangles.setSize(m_geometry->m_triangles.getSize());

	for (int count = 0; count < m_vertices.getSize(); ++count)
	{
		m_vertices[count].m_isFixed = false;
		m_vertices[count].m_isNaked = false;
		m_vertices[count].m_material = 0;
		m_vertices[count].m_error = 0.0f;
		m_vertices[count].m_ring.clearAndDeallocate();
		m_vertices[count].m_planes.clearAndDeallocate();
	}

	for (int count = 0; count < m_triangles.getSize(); ++count)
	{
		m_triangles[count].m_plane.setZero();
		m_triangles[count].m_edges[0] = 0;
		m_triangles[count].m_edges[1] = 0;
		m_triangles[count].m_edges[2] = 0;
	}

	for (hkgpIndexedMesh::VertexIterator vi = m_topology.getVertexIterator(); vi; ++vi)
	{
		hkgpIndexedMeshDefinitions::Vertex* vertex = vi();
		m_vertices[static_cast<int>(vertex->m_index)].m_ring.reserve(vertex->m_numRefs);
	}

	{
		hkBitField hasMaterial;
		hasMaterial.setSizeAndFill(0, m_vertices.getSize(), 0);

		int cid = 0;
		for (hkgpIndexedMesh::TriangleIterator ti = m_topology.getTriangleIterator(); ti; ++ti)
		{
			hkgpIndexedMeshDefinitions::Triangle* triangle = ti();
			const int vi[3] = {
				static_cast<int>(triangle->vertex(0)->m_index),
				static_cast<int>(triangle->vertex(1)->m_index),
				static_cast<int>(triangle->vertex(2)->m_index)
			};
			const hkVector4f* verts = m_geometry->m_vertices.begin();
			const hkVector4f v[3] = { verts[vi[0]], verts[vi[1]], verts[vi[2]] };
			TriangleInfo& info = m_triangles[static_cast<int>(triangle->m_index)];
			const int material = m_geometry->m_triangles[static_cast<int>(triangle->m_index)].m_material;

			info.m_edges[0] = 0;
			info.m_edges[1] = 0;
			info.m_edges[2] = 0;
			info.m_planes[0] = -1;
			info.m_planes[1] = -1;
			info.m_planes[2] = -1;
			info.m_cid = cid++;
			info.m_removed = false;

			if (m_config.m_tracker && m_config.m_buildClusters)
			{
				m_config.m_tracker->setClusterId(&info.m_cid, 1, info.m_cid);
			}

			computeTrianglePlane(v[0], v[1], v[2], m_config.m_inverseOrientation, info.m_plane);

			for (int slot = 0; slot < 3; ++slot)
			{
				VertexInfo& vertex = m_vertices[vi[slot]];
				if (m_config.m_protectMaterialBoundaries && hasMaterial.get(vi[slot]) && vertex.m_material != material)
				{
					vertex.m_isFixed = true;
				}
				else
				{
					hasMaterial.set(vi[slot]);
					vertex.m_material = material;
				}
				vertex.m_ring.pushBack(HTriangle(triangle));
			}
		}
	}

	for (hkgpIndexedMesh::EdgeIterator ei = m_topology.getEdgeIterator(); ei; ++ei)
	{
		if (ei().isNaked())
		{
			m_vertices[static_cast<int>(ei().start()->m_index)].m_isNaked = true;
			m_vertices[static_cast<int>(ei().end()->m_index)].m_isNaked = true;

			if (m_config.m_protectNakedBoundaries)
			{
				m_vertices[static_cast<int>(ei().start()->m_index)].m_isFixed = true;
				m_vertices[static_cast<int>(ei().end()->m_index)].m_isFixed = true;
			}
			else
			{
				const hkVector4f tplane = m_triangles[static_cast<int>(ei().triangle()->m_index)].m_plane;
				const hkVector4f p0 = m_geometry->m_vertices[static_cast<int>(ei().start()->m_index)];
				const hkVector4f p1 = m_geometry->m_vertices[static_cast<int>(ei().end()->m_index)];
				hkVector4f d;
				d.setSub(p1, p0);
				hkVector4f plane;
				plane.setCross(d, tplane);
				plane.normalize3();
				plane.setPlaneConstant(p0);

				const int planeIndex = m_triangles.getSize();
				TriangleInfo& info = m_triangles.expandOne();
				info.m_edges[0] = 0;
				info.m_edges[1] = 0;
				info.m_edges[2] = 0;
				info.m_planes[0] = -1;
				info.m_planes[1] = -1;
				info.m_planes[2] = -1;
				info.m_plane = plane;
				info.m_cid = static_cast<int>(ei().triangle()->m_index);
				info.m_removed = false;

				m_triangles[static_cast<int>(ei().triangle()->m_index)].m_planes[ei().index()] = planeIndex;
				m_vertices[static_cast<int>(ei().start()->m_index)].m_planes.pushBack(planeIndex);
				m_vertices[static_cast<int>(ei().end()->m_index)].m_planes.pushBack(planeIndex);
			}
		}
		else if (m_config.m_maxAngle <= 3.1415927f)
		{
			const hkVector4f* positions = m_geometry->m_vertices.begin();
			const hkVector4f v[4] = {
				positions[ei().start()->m_index],
				positions[ei().end()->m_index],
				positions[ei().apex()->m_index],
				positions[ei().link().apex()->m_index]
			};
			const hkSimdFloat32 vol = hkGeometryProcessing::tetrahedronVolume6(v[0], v[1], v[2], v[3]);
			if (vol.isGreaterEqualZero())
			{
				const hkVector4f p0 = m_triangles[static_cast<int>(ei().triangle()->m_index)].m_plane;
				const hkVector4f p1 = m_triangles[static_cast<int>(ei().link().triangle()->m_index)].m_plane;
				if (p0.dot<3>(p1) < cosMaxAngle)
				{
					m_vertices[static_cast<int>(ei().start()->m_index)].m_isFixed = true;
					m_vertices[static_cast<int>(ei().end()->m_index)].m_isFixed = true;
				}
			}
		}
	}

	hkArray<hkgpIndexedMeshDefinitions::Edge> edges;
	edges.reserve(2 * m_triangles.getSize());

	for (hkgpIndexedMesh::EdgeIterator ei = m_topology.getEdgeIterator(); ei; ++ei)
	{
		edges.pushBack(ei());
	}

	for (int count = 0; count < edges.getSize(); ++count)
	{
		hkAlgorithm::swap(edges[count], edges[m_edgesTree.m_prng.nextInt32() % edges.getSize()]);
	}

	m_edgesTree.preAllocateNodes(edges.getSize());

	m_edgesStorage.setSize(edges.getSize());
	m_invalidEdges.setSize(edges.getSize());

	for (int count = 0; count < edges.getSize(); ++count)
	{
		EdgeInfo& info = m_edgesStorage[count];
		m_invalidEdges[count] = &info;
		info.m_edge = edges[count];
		info.m_vertex.setZero();
		info.m_error = 3.40282e38f;
		info.m_invalidIndex = count;
		info.m_nodeIndex = 0;
		setEdgeInfo(info.m_edge, &info);
	}

	for (int count = 0; count < m_vertices.getSize(); ++count)
	{
		hkAlgorithm::quickSort(m_vertices[count].m_planes.begin(), m_vertices[count].m_planes.getSize());
		hkAlgorithm::quickSort(m_vertices[count].m_ring.begin(), m_vertices[count].m_ring.getSize());
	}

	if (m_config.m_decimateComponents)
	{
		m_topology.computeSets(hkgpIndexedMesh::EdgeBarrier());

		hkAabb emptyBounds;
		emptyBounds.setEmpty();

		hkArray<hkAabb> setsAabb;
		setsAabb.setSize(m_topology.m_sets.getSize(), emptyBounds);

		for (hkgpIndexedMesh::TriangleIterator ti = m_topology.getTriangleIterator(); ti; ++ti)
		{
			hkgpIndexedMeshDefinitions::Triangle* triangle = ti();
			const int vi[3] = {
				static_cast<int>(triangle->vertex(0)->m_index),
				static_cast<int>(triangle->vertex(1)->m_index),
				static_cast<int>(triangle->vertex(2)->m_index)
			};
			const hkVector4f* verts = m_geometry->m_vertices.begin();
			const hkVector4f v[3] = { verts[vi[0]], verts[vi[1]], verts[vi[2]] };
			hkAabb triAabb;
			triAabb.setFromTriangle(v[0], v[1], v[2]);
			setsAabb[triangle->m_set].includeAabb(triAabb);
		}

		m_sets.setSize(m_topology.m_sets.getSize());

		for (int count = 0; count < setsAabb.getSize(); ++count)
		{
			(setsAabb[count].m_min.distanceTo(setsAabb[count].m_max) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).store<1>(&m_sets[count].m_error);
			m_sets[count].m_index = count;
		}

		hkAlgorithm::quickSort(m_sets.begin(), m_sets.getSize(), hkAlgorithm::greater<Set>());
	}

	update();

	m_invalidEdges.clearAndDeallocate();
	m_invalidEdges.reserve(256);
}
}   // namespace f4m_1419efdc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

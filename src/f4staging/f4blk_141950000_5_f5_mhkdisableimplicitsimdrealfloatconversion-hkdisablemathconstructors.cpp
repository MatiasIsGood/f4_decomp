// src/f4staging/f4blk_141950000_5_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141955440
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141955440 {
// hkgpMesh::extractAllLoops  // src: PC_PDB_2019 0x141955440
// Written after the Havok 2014.1.0 SDK: hkgpMesh has no shipped header, so the body follows the SDK's own compiled
// hkInternal.lib (statement order, calls and variable names of its debug build); the topology and mesh base types are
// the shapes of the SDK's hkgpTopology.h and hkgpAbstractMesh.h.
// Collects the boundary edges (the edges with no neighbouring triangle) of the triangles of one part (or of all parts when
// partId is -1) into loops of one edge each, joins loops whose end vertex is the next loop's start vertex until nothing
// can be joined, moves the loop with the largest surface measure to the front and appends all loops to the caller's
// array. Returns the number of loops.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h (the uid helpers and Edge); a
// private stand-in until include/ has the class
struct hkgpTopology
{
	typedef hkUlong Uid;

	template <typename TPointee>
	static inline void ulong2uid(hkUlong uid, TPointee*& t, hkUint32& i)
	{
		i = (hkUint32)(uid & 3);
		uid = hkClearBits(uid, 3);
		t = (TPointee*)uid;
	}

	template <typename TPointee>
	static inline void unpackUid(Uid uid, TPointee*& t, hkUint32& i)
	{
		ulong2uid(uid, t, i);
	}

	template <typename TEdge, typename TVert, typename TTri, typename TVertRef>
	struct Edge
	{
		typedef TVertRef tMVertex;
		typedef TTri tTriangle;

		Edge() {}
		Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
		Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

		static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }

		TEdge link() const { return TEdge(m_triangle->link(m_index)); }
		tMVertex& start() const { return m_triangle->vertex(m_index); }
		tMVertex& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
		bool isValid() const { return m_triangle != 0; }
		bool isNaked() const { return !link().isValid(); }

		tTriangle* m_triangle;
		unsigned m_index;
	};
};

// src: PDB 1.10.155 (class, struct and member names, layouts; gaps named by their offset); private stand-ins until
// include/ has the classes
struct hkgpMeshBase
{
	// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (List::Item,
	// Vertex)
	struct Vertex
	{
		Vertex* m_next;
		Vertex* m_prev;
		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
		unsigned char unknown058[0x8];
	};

	// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (List::Item,
	// Triangle)
	struct Triangle
	{
		Triangle* next() const { return m_next; }
		Vertex* vertex(int i) const { return m_vertices[i]; }
		Vertex*& vertex(int i) { return m_vertices[i]; }
		hkUlong link(int i) const { return m_links[i]; }

		Triangle* m_next;
		Triangle* m_prev;
		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		hkUlong m_tag;
		hkUlong m_leafIdx;
	};

	// src: PDB 1.10.155 (base, constructors, parameter names)
	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
	{
		Edge() {}
		Edge(hkUlong id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id) {}
		Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, e) {}
	};
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (List, hkgpAbstractMesh)
struct hkgpAbstractMeshDefinitions
{
	template <typename TItem>
	struct List
	{
		TItem* getFirst() const { return m_used; }

		unsigned char unknown000[0x8];
		TItem* m_used;
		int m_numUsed;
		unsigned int m_uid;
	};
};

// src: PDB 1.10.155 (the class template from its instance, base, virtual slots, the size, 0x40, gaps named by their offset)
template <typename TEdge, typename TVert, typename TTri, typename TMeshAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
	public:

		virtual ~hkgpAbstractMesh();
		virtual void reset();

	protected:

		unsigned char unknown010[0x18];
		hkgpAbstractMeshDefinitions::List<TTri> m_triangles;
};

// src: PDB 1.10.155 (base, constructor, the method extractAllLoops, parameter names, the size, 0x98, gaps named by their offset)
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
	public:

		hkgpMesh();

		int extractAllLoops(hkArray<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>*, hkContainerHeapAllocator>& loops, int partId) const;

	protected:

		unsigned char unknown040[0x58];
};

namespace hkAlgorithm
{
	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h; a private stand-in until include/ has it
	template <typename TSwap>
	inline void swap(TSwap& x, TSwap& y)
	{
		TSwap t(x);
		x = y;
		y = t;
	}
}

namespace hkAabbUtil
{
	// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb/hkAabbUtil.h (calcAabb)
	void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabbOut);
}

// src: Havok 2014.1.0 SDK, hkInternal.lib (hkgpMesh.obj; its symbol records): the file-static loop measure, not named by
// the shared map; the game calls it from here and keeps it at its own address
// @f4-second-body 0x1419572c0
hkSimdFloat32 FUN_1419572c0(const hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& loop)
{
	if (loop.getSize() != 0)
	{
		hkArray<hkVector4f, hkContainerHeapAllocator> vertices;
		vertices.reserve(loop.getSize() * 2);
		for (int i = 0; i < loop.getSize(); i++)
		{
			// Q14: startPos and endPos are not in the PDB; binding the two positions to references first is the form that
			// matches (pushing them straight from the edge does not)
			const hkVector4f& startPos = loop[i].start()->m_position;
			vertices.pushBack(startPos);
			const hkVector4f& endPos = loop[i].end()->m_position;
			vertices.pushBack(endPos);
		}

		hkAabb aabb;
		hkAabbUtil::calcAabb(vertices.begin(), vertices.getSize(), aabb);

		hkVector4f lengths;
		lengths.setSub(aabb.m_max, aabb.m_min);
		return lengths.horizontalAdd<3>();
	}
	return hkSimdReal::getConstant<HK_QUADREAL_0>();
}

int hkgpMesh::extractAllLoops(hkArray<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>*, hkContainerHeapAllocator>& loops, int partId) const
{
	hkArray<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>*, hkContainerHeapAllocator> newLoops;

	for (hkgpMeshBase::Triangle* t = m_triangles.getFirst(); t; t = t->next())
	{
		if (partId == -1 || t->m_partId == partId)
		{
			for (int i = 0; i < 3; i++)
			{
				hkgpMeshBase::Edge e(t, i);
				if (e.isNaked())
				{
					hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>* loop = new hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>();
					loop->pushBack(e);
					newLoops.pushBack(loop);
				}
			}
		}
	}

	if (newLoops.getSize() == 0)
	{
		return 0;
	}

	for (int changed = 0; changed < 1; changed++)
	{
		for (int i = 0; i < newLoops.getSize(); i++)
		{
			for (int j = i + 1; j < newLoops.getSize(); j++)
			{
				hkgpMeshBase::Vertex* endPointsI[2] = { newLoops[i]->begin()->start(), newLoops[i]->back().end() };
				if (endPointsI[0] == endPointsI[1])
				{
					continue;
				}

				hkgpMeshBase::Vertex* endPointsJ[2] = { newLoops[j]->begin()->start(), newLoops[j]->back().end() };
				if (endPointsJ[0] == endPointsJ[1])
				{
					continue;
				}

				if (endPointsJ[0] == endPointsI[1])
				{
					newLoops[i]->append(newLoops[j]->begin(), newLoops[j]->getSize());
					delete newLoops[j];
					newLoops.removeAt(j--);
					changed = -1;
				}
				else if (endPointsI[0] == endPointsJ[1])
				{
					newLoops[j]->append(newLoops[i]->begin(), newLoops[i]->getSize());
					hkAlgorithm::swap(newLoops[i], newLoops[j]);
					delete newLoops[j];
					newLoops.removeAt(j--);
					changed = -1;
				}
			}
		}
	}

	int outerLoop = 0;
	hkSimdFloat32 outerArea = FUN_1419572c0(*newLoops[0]);
	for (int i = 1; i < newLoops.getSize(); i++)
	{
		hkSimdFloat32 area = FUN_1419572c0(*newLoops[i]);
		if (area.isGreater(outerArea))
		{
			outerLoop = i;
			outerArea = area;
		}
	}
	if (outerLoop)
	{
		hkAlgorithm::swap(newLoops[0], newLoops[outerLoop]);
	}

	loops.append(newLoops.begin(), newLoops.getSize());
	return newLoops.getSize();
}
}   // namespace f4m_141955440
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

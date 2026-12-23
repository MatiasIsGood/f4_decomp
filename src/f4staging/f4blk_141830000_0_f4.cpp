// src/f4staging/f4blk_141830000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141830140
namespace f4m_141830140 {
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

class hk1AxisSweep
{
public:
    struct __declspec(align(16)) AabbInt
    {
        hkUint32 m_min[4];
        hkUint32 m_max[4];
    };
};

class hkRadixSort
{
public:
    struct SortData32
    {
        hkUint32 m_key;
        hkUint32 m_data;
    };
};

class hkGeometryUtils
{
public:
    static void weldVertices(hkGeometry& geometry, float threshold);

    static void _weldVertices(hkGeometry& geometry, float threshold, hkBool keepVertexOrder,
                              hkArray<int>& vertexRemap, hkArray<int>& triangleRemap,
                              hkArray<hkVector4f>& weldedVertices, hkArrayBase<hk1AxisSweep::AabbInt>& aabbs,
                              hkArrayBase<hkRadixSort::SortData32>& sortData,
                              hkArrayBase<hk1AxisSweep::AabbInt>& scratchAabbs);
};

namespace
{
class WeldAabbScratch : public hkArrayBase<hk1AxisSweep::AabbInt>
{
public:
    typedef hk1AxisSweep::AabbInt Aabb;

    explicit WeldAabbScratch(int count)
        : hkArrayBase<Aabb>(hkFinishLoadedObjectFlag())
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator().get(this);
        const int size = count;
        Aabb* const buffer = count ? allocator._bufAlloc<Aabb>(count) : nullptr;
        _setDataUnchecked(buffer, size, count ? count : DONT_DEALLOCATE_FLAG);
    }

    ~WeldAabbScratch()
    {
        if (!(getCapacityAndFlags() & DONT_DEALLOCATE_FLAG))
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
            allocator._bufFree<Aabb>(begin(), getCapacity());
        }
    }
};
}

// src: PC_PDB_2019 0x141830140
void hkGeometryUtils::weldVertices(hkGeometry& geometry, float threshold)
{
    hkArray<int> vertexRemap;
    hkArray<int> triangleRemap;
    hkArray<hkVector4f> weldedVertices;

    // The sweep buffers include room for four sentinel entries.
    const int sentinelCount = 4;
    WeldAabbScratch aabbs(geometry.m_vertices.getSize() + sentinelCount);
    hkArray<hkRadixSort::SortData32> sortData(geometry.m_vertices.getSize() + sentinelCount);
    hkArray<hk1AxisSweep::AabbInt> scratchAabbs(geometry.m_vertices.getSize() + sentinelCount);

    _weldVertices(geometry, threshold, false, vertexRemap, triangleRemap, weldedVertices, aabbs, sortData,
                  scratchAabbs);
}
}   // namespace f4m_141830140

// @f4 0x141830430
namespace f4m_141830430 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    virtual ~hkGeometry();

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hk1AxisSweep
{
public:
    struct __declspec(align(16)) AabbInt
    {
        hkUint32 m_min[3];
        int m_key;
        hkUint32 m_max[3];
        hkUint32 m_padding;
    };
};

class hkRadixSort
{
public:
    struct SortData32
    {
        hkUint32 m_key;
        hkUint32 m_userData;
    };
};

class hkGeometryUtils
{
public:
    static void weldVertices(hkGeometry& geometry, float tolerance, hkBool keepVertexOrder,
        hkArray<int>& vertexRemap, hkArray<int>& triangleRemap);

    static void _weldVertices(hkGeometry& geometry, float tolerance, hkBool keepVertexOrder,
        hkArray<int>& vertexRemap, hkArray<int>& triangleRemap, hkArray<hkVector4f>& weldedVertices,
        hkArrayBase<hk1AxisSweep::AabbInt>& aabbs, hkArrayBase<hkRadixSort::SortData32>& sortData,
        hkArrayBase<hk1AxisSweep::AabbInt>& sortScratch);
};

namespace
{
class WeldAabbScratch : public hkArrayBase<hk1AxisSweep::AabbInt>
{
public:
    typedef hk1AxisSweep::AabbInt AabbInt;

    WeldAabbScratch(AabbInt* data, int size, int capacity)
    {
        _setDataUnchecked(data, size, capacity ? capacity : DONT_DEALLOCATE_FLAG);
    }

    // Only the backing buffer needs to be released when this array goes out of scope.
    ~WeldAabbScratch()
    {
        if (!(getCapacityAndFlags() & DONT_DEALLOCATE_FLAG)) {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
            allocator._bufFree<AabbInt>(begin(), getCapacity());
        }
    }
};
}

// src: decorated symbol in the shared registry
void hkGeometryUtils::weldVertices(hkGeometry& geometry, float tolerance, hkBool keepVertexOrder,
    hkArray<int>& vertexRemap, hkArray<int>& triangleRemap)
{
    typedef hk1AxisSweep::AabbInt AabbInt;
    hkArray<hkVector4f> weldedVertices;
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
        int capacity = geometry.m_vertices.getSize() + 4;
        const int size = capacity;
        AabbInt* data = capacity ? allocator._bufAlloc<AabbInt>(capacity) : nullptr;
        WeldAabbScratch aabbs(data, size, capacity);

        hkArray<hkRadixSort::SortData32> sortData(geometry.m_vertices.getSize() + 4);
        hkArray<AabbInt> sortScratch(geometry.m_vertices.getSize() + 4);
        _weldVertices(geometry, tolerance, keepVertexOrder, vertexRemap, triangleRemap, weldedVertices,
            aabbs, sortData, sortScratch);
    }
}
}   // namespace f4m_141830430

// @f4 0x141830ba0
namespace f4m_141830ba0 {
// Havok 2014.1 hkGeometry.h
struct hkGeometry : public hkReferencedObject
{
	public:
		struct Triangle
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			int m_a;
			int m_b;
			int m_c;
			int m_material;
		};

		hkArray<hkVector4> m_vertices;
		hkArray<struct Triangle> m_triangles;
};

// Havok 2014.1 hkGeometryUtils.h
class hkGeometryUtils
{
	public:
		static void __cdecl removeDuplicateTriangles (struct hkGeometry& meshGeometry, hkArray<int>& triangleMapOut, bool ignoreWinding=true);

		struct Node
		{
			Node( hkUint32 vertexIndex );
			Node(const Node& other);
			Node& operator= (const Node& other);

			struct Triangle
			{
				Triangle(hkUint32 a, hkUint32 b, hkUint32 c);

				hkUint32 m_indices[3];
				hkUint32 m_sortedIndices[3];
			};

			struct Edge
			{
				Edge(hkUint32 endpointIndex, const Node::Triangle& triangle, hkUint32 triangleIndex);
				Edge& operator= (const Edge& other);
				Edge(const Edge& other);

				bool hasTriangleSameWinding(const Node::Triangle& triangle, int& triIndex);
				bool hasTriangleIgnoreWinding(const Node::Triangle& triangle, int& triIndex);

				hkUint32 m_endpointIndex;
				hkArray<Node::Triangle> m_triangles;
				hkArray<hkUint32> m_triangleIndices;
				int m_numIncoming;
				int m_numOutgoing;
				bool m_nonManifold;
				bool m_inconsistentWinding;
				bool m_processed;
			};

			hkUint32 m_vertexIndex;
			hkArray<Edge> m_edges;

			void addEdge(hkUint32 endpointIndex, const Node::Triangle& triangle, hkUint32 triangleIndex, bool incoming=false);
			Edge* findEdge(hkUint32 endpointIndex);
		};
};

// src: PC_PDB_2019 0x141830ba0
void __cdecl hkGeometryUtils::removeDuplicateTriangles(struct hkGeometry& meshGeometry, hkArray<int>& triangleMapOut, bool ignoreWinding)
{
	hkArray<hkGeometry::Triangle> newTriangles;
	hkArray<Node>::Temp nodes;

	for (hkUint32 i = 0; i < (hkUint32)meshGeometry.m_vertices.getSize(); i++)
	{
		Node node(i);
		nodes.pushBack(node);
	}

	int numDuplicates = 0;

	if (ignoreWinding)
	{
		for (hkUint32 t = 0; t < (hkUint32)meshGeometry.m_triangles.getSize(); t++)
		{
			const hkGeometry::Triangle& tri = meshGeometry.m_triangles[t];
			int a, b, c;
			{
				Node::Triangle triangle(tri.m_a, tri.m_b, tri.m_c);

				b = tri.m_b;
				a = tri.m_a;
				Node* nodeArray = nodes.begin();
				Node::Edge* e0 = nodeArray[a].findEdge(b);
				c = tri.m_c;
				Node::Edge* e1 = nodeArray[b].findEdge(c);
				Node::Edge* e2 = nodeArray[c].findEdge(a);

				int triIndex;
				if ((e0 && e0->hasTriangleIgnoreWinding(triangle, triIndex)) ||
					(e1 && e1->hasTriangleIgnoreWinding(triangle, triIndex)) ||
					(e2 && e2->hasTriangleIgnoreWinding(triangle, triIndex)))
				{
					triangleMapOut.pushBack(triIndex);
					numDuplicates++;
					continue;
				}
			}
			{
				int indices[3] = { a, b, c };
				int newIndex = newTriangles.getSize();
				Node::Triangle newTriangle(indices[0], indices[1], indices[2]);
				for (int i = 0; i < 3; i++)
				{
					nodes[indices[i]].addEdge(indices[(i + 1) % 3], newTriangle, newIndex, false);
					nodes[indices[(i + 1) % 3]].addEdge(indices[i], newTriangle, newIndex, true);
				}
				triangleMapOut.pushBack(newIndex);
				newTriangles.pushBack(meshGeometry.m_triangles[t]);
			}
		}
	}
	else
	{
		for (hkUint32 t = 0; t < (hkUint32)meshGeometry.m_triangles.getSize(); t++)
		{
			const hkGeometry::Triangle& tri = meshGeometry.m_triangles[t];
			int a, b, c;
			{
				Node::Triangle triangle(tri.m_a, tri.m_b, tri.m_c);

				b = tri.m_b;
				a = tri.m_a;
				Node* nodeArray = nodes.begin();
				Node::Edge* e0 = nodeArray[a].findEdge(b);
				c = tri.m_c;
				Node::Edge* e1 = nodeArray[b].findEdge(c);
				Node::Edge* e2 = nodeArray[c].findEdge(a);

				int triIndex;
				if ((e0 && e0->hasTriangleSameWinding(triangle, triIndex)) ||
					(e1 && e1->hasTriangleSameWinding(triangle, triIndex)) ||
					(e2 && e2->hasTriangleSameWinding(triangle, triIndex)))
				{
					triangleMapOut.pushBack(triIndex);
					numDuplicates++;
					continue;
				}
			}
			{
				int indices[3] = { a, b, c };
				int newIndex = newTriangles.getSize();
				Node::Triangle newTriangle(indices[0], indices[1], indices[2]);
				for (int i = 0; i < 3; i++)
				{
					nodes[indices[i]].addEdge(indices[(i + 1) % 3], newTriangle, newIndex, false);
					nodes[indices[(i + 1) % 3]].addEdge(indices[i], newTriangle, newIndex, true);
				}
				triangleMapOut.pushBack(newIndex);
				newTriangles.pushBack(meshGeometry.m_triangles[t]);
			}
		}
	}

	if (numDuplicates > 0)
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << "Removed " << numDuplicates << " duplicate triangles out of a total of " << meshGeometry.m_triangles.getSize() << " triangles.";
		hkError::messageReport(-1, reportBuf, "Misc\\hkGeometryUtils.cpp", 767);
	}

	meshGeometry.m_triangles = newTriangles;
}
}   // namespace f4m_141830ba0

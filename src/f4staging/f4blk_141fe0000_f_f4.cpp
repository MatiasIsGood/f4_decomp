// src/f4staging/f4blk_141fe0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fef280
namespace f4m_141fef280 {
class hkcdPlanarGeometry
{
public:
	enum
	{
		INVALID_MATERIAL_ID = 0x0fffffff
	};
};

// src: Havok 2013.2.0 SDK, hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
public:
	__forceinline T& operator[](int i) { return m_data[i]; }
	__forceinline const T& operator[](int i) const { return m_data[i]; }
	__forceinline hkFixedArray(T* t, int n) : m_data(t) { (void)n; }
protected:
	__forceinline hkFixedArray() {}
	hkPadSpu<T*> m_data;
	hkPadSpu<int> m_size;
};

// src: Havok 2013.2.0 SDK, hkLocalBuffer.h
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
	__forceinline hkLocalBuffer(int capacity, const char* what = 0)
	{
		(void)what;
		this->m_data = hkAllocateStack<T>(capacity);
		this->m_size = capacity;
	}
	__forceinline ~hkLocalBuffer()
	{
		hkDeallocateStack(this->m_data.val(), this->m_size.val());
	}
	__forceinline int getSize() const { return this->m_size.val(); }
};

class hkUnionFind
{
public:
	hkUnionFind(hkFixedArray<int>& parents, int numElements);
	~hkUnionFind() {}
	__forceinline void beginAddEdges() { m_isCollapsed = 0; }
	void addEdge(int i1, int i2);
	__forceinline void endAddEdges() {}
	hkResult assignGroups(hkArray<int, hkContainerHeapAllocator>& elementsPerGroup);
	hkResult sortByGroupId(const hkArray<int, hkContainerHeapAllocator>& elementsPerGroup, hkArray<int, hkContainerHeapAllocator>& orderedGroups) const;
	hkFixedArray<int>& m_parents;
	int m_numNodes;
	unsigned int m_isCollapsed;
	int m_numRoots;
	hkDebugOnlyMember<unsigned int> m_isAddingEdges;
};

class hkcdVertexGeometry
{
public:
	struct EdgeIdDiscriminant
	{
	};
	struct LineIdDiscriminant
	{
	};
	typedef hkHandle<unsigned int, 4294967295, EdgeIdDiscriminant> EdgeId;
	typedef hkHandle<unsigned int, 4294967295, LineIdDiscriminant> LineId;

	struct Edge
	{
		__forceinline LineId getLineId() const { return LineId(m_data.getComponent<2>()); }
		hkIntVector m_data;
	};
	struct Line
	{
		hkIntVector m_data;
	};
	struct Vertex
	{
		hkIntVector m_planes;
		hkIntVector m_pos;
	};
	struct VPolygon
	{
		inline EdgeId getBoundaryEdgeId(int i) const { return EdgeId((&m_userData)[1 + i] & 0x1fffffff); }
		unsigned int m_materialId;
		unsigned int m_userData;
	};
	class VPolygonCollectionBase
	{
	public:
		struct VPolygonIdDiscriminant
		{
		};
		typedef hkHandle<unsigned int, 0, VPolygonIdDiscriminant> VPolygonId;
		char m_gap0x00[0x10];
		hkArray<int, hkContainerHeapAllocator> m_storage;
	};
	struct VPolygonCollection : public VPolygonCollectionBase
	{
		__forceinline const VPolygon& getPolygon(VPolygonId polyId) const { return *reinterpret_cast<const VPolygon*>(&m_storage[polyId.value()]); }
		__forceinline int getNumBoundaryEdges(VPolygonId polyId) const
		{
			const int* planes = &m_storage[polyId.value() + 1];
			int count = 0;
			while ( !(planes[count++] & 0x20000000) ) {}
			return count - 1;
		}
	};
	typedef VPolygonCollectionBase::VPolygonId VPolygonId;

	__forceinline const VPolygonCollection& getPolygons() const { return m_polys; }
	__forceinline const Edge& getEdge(EdgeId edgeId) const { return m_edges[edgeId.value() & (~0x10000000)]; }

	char m_gap0x00[0x18];
	void* m_planes;
	hkArray<Vertex, hkContainerHeapAllocator> m_vertices;
	hkArray<Line, hkContainerHeapAllocator> m_lines;
	hkArray<Edge, hkContainerHeapAllocator> m_edges;
	VPolygonCollection m_polys;
};

namespace hkAlgorithm
{
	template <typename T, typename L>
	void __cdecl quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	// src: Havok 2013.2.0 SDK, hkSort.inl
	template <typename T, typename L>
	__forceinline void __cdecl quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}
}

namespace hkndPlanarSimplificationImpl
{
	struct EdgePolyPair
	{
		static bool edgeEqual(const EdgePolyPair& pairA, const EdgePolyPair& pairB)
		{
			return (pairA.m_edgeId.valueUnchecked() & (~0x10000000)) == (pairB.m_edgeId.valueUnchecked() & (~0x10000000));
		}
		hkcdVertexGeometry::EdgeId m_edgeId;
		unsigned int m_vPolyIdx;
	};

	struct PolyMtlPair
	{
		unsigned int m_materialId;
		hkcdVertexGeometry::VPolygonId m_vPolyId;
	};

	class Simplifier
	{
	protected:
		void simplifyBoundedGroup(const hkArray<hkcdVertexGeometry::VPolygonId, hkContainerHeapAllocator>& vPolyIds, unsigned int materialId);
	public:
		void simplifyCoplanar(const PolyMtlPair* polyMtlPairs, int numPairs, unsigned int materialId);
		hkcdPlanarGeometry& m_planarGeom;
		const hkcdVertexGeometry& m_vertexGeom;
		hkArray<EdgePolyPair, hkContainerHeapAllocator> m_edgePolyPairs;
		hkArray<hkcdVertexGeometry::VPolygonId, hkContainerHeapAllocator> m_polyGroupIds;
		hkArray<hkcdPlanarGeometryPrimitives::PlaneId, hkContainerHeapAllocator> m_boundaryPlanes;
	};
}

bool __cdecl FUN_141ff0f70(const hkndPlanarSimplificationImpl::EdgePolyPair& pairA, const hkndPlanarSimplificationImpl::EdgePolyPair& pairB); // hkndPlanarSimplificationImpl::EdgePolyPair::polyLess
bool __cdecl FUN_141ff0e10(const hkndPlanarSimplificationImpl::EdgePolyPair& pairA, const hkndPlanarSimplificationImpl::EdgePolyPair& pairB); // hkndPlanarSimplificationImpl::EdgePolyPair::edgeLess

using namespace hkndPlanarSimplificationImpl;

// src: Havok 2013.2.0 SDK, hkcdPlanarGeometrySimplifier.cpp
void Simplifier::simplifyCoplanar(const PolyMtlPair* polyMtlPairs, int numPairs, unsigned int materialId)
{
	if ( (numPairs < 2) || (materialId >= hkcdPlanarGeometry::INVALID_MATERIAL_ID) )
	{
		return;
	}

	const hkcdVertexGeometry::VPolygonCollection& vPolys = m_vertexGeom.getPolygons();

	hkArray<EdgePolyPair, hkContainerHeapAllocator>& edgePairs = m_edgePolyPairs;
	edgePairs.setSize(0);

	for (int k = numPairs - 1; k >= 0; k--)
	{
		const PolyMtlPair& pmPair = polyMtlPairs[k];
		const hkcdVertexGeometry::VPolygonId vPolyId = pmPair.m_vPolyId;
		const hkcdVertexGeometry::VPolygon& vPoly = vPolys.getPolygon(vPolyId);
		const int numBounds = vPolys.getNumBoundaryEdges(vPolyId);

		for (int bi = numBounds - 1; bi >= 0; bi--)
		{
			const hkcdVertexGeometry::EdgeId edgeId = vPoly.getBoundaryEdgeId(bi);
			EdgePolyPair& epPair = edgePairs.expandOne();

			epPair.m_edgeId = hkcdVertexGeometry::EdgeId(edgeId.value() & (~0x10000000));
			epPair.m_vPolyIdx = vPolyId.value();
		}
	}

	const int numEdgePairs = edgePairs.getSize();
	hkAlgorithm::quickSort(edgePairs.begin(), numEdgePairs, FUN_141ff0f70);

	{
		int ia = 0, ib = 0;
		while ( (ia < numPairs) && (ib < numEdgePairs) )
		{
			const PolyMtlPair& pmPair = polyMtlPairs[ia];
			EdgePolyPair& epPair = edgePairs[ib];

			if ( pmPair.m_vPolyId.value() < epPair.m_vPolyIdx ) { ia++; }
			else if ( pmPair.m_vPolyId.value() == epPair.m_vPolyIdx ) { epPair.m_vPolyIdx = ia; ib++; }
		}
	}

	hkAlgorithm::quickSort(edgePairs.begin(), numEdgePairs, FUN_141ff0e10);

	{
		EdgePolyPair& endTerminator = edgePairs.expandOne();
		endTerminator.m_edgeId = hkcdVertexGeometry::EdgeId::invalid();
		endTerminator.m_vPolyIdx = (hkUint32)-1;
	}

	hkLocalBuffer<int> unionFindBuffer(numPairs);
	hkUnionFind unionFind(unionFindBuffer, numPairs);
	{
		hkcdVertexGeometry::EdgeId prevEdgeId = hkcdVertexGeometry::EdgeId::invalid();
		int prevGroupStartIdx = 0;

		unionFind.beginAddEdges();
		for (int k = 0; k <= numEdgePairs; k++)
		{
			const EdgePolyPair& crtPair = edgePairs[k];
			if ( prevEdgeId != crtPair.m_edgeId )
			{
				switch ( k - prevGroupStartIdx )
				{
				case 0:
				case 1:
					break;
				case 2:
					{
						const EdgePolyPair& ep0 = edgePairs[prevGroupStartIdx];
						const EdgePolyPair& ep1 = edgePairs[prevGroupStartIdx + 1];
						unionFind.addEdge(ep0.m_vPolyIdx, ep1.m_vPolyIdx);
					}
					break;
				default:
					return;
				}

				prevGroupStartIdx = k;
				prevEdgeId = crtPair.m_edgeId;
			}
		}

		unionFind.endAddEdges();
	}

	hkArray<int, hkContainerHeapAllocator> numElementsPerGroup;
	unionFind.assignGroups(numElementsPerGroup);
	const int numGroups = numElementsPerGroup.getSize();
	hkArray<int, hkContainerHeapAllocator> partitionedPolyIndices;
	unionFind.sortByGroupId(numElementsPerGroup, partitionedPolyIndices);

	for (int groupIdx = 0, polyIdx = 0; groupIdx < numGroups; groupIdx++)
	{
		const int groupLen = numElementsPerGroup[groupIdx];
		const int polyEnd = polyIdx + groupLen;
		m_polyGroupIds.reserve(groupLen);
		m_polyGroupIds.setSize(0);

		for (; polyIdx < polyEnd; polyIdx++)
		{
			const int ppIdx = partitionedPolyIndices[polyIdx];
			const PolyMtlPair& pmPair = polyMtlPairs[ppIdx];
			m_polyGroupIds.pushBack(pmPair.m_vPolyId);
		}

		simplifyBoundedGroup(m_polyGroupIds, materialId);
	}
}
}   // namespace f4m_141fef280

// @f4 0x141fef7f0
namespace f4m_141fef7f0 {
using hkcdPlanarGeometryPrimitives::PlaneId;

class hkcdVertexGeometry
{
public:
    class VPolygonCollectionBase
    {
    public:
        struct VPolygonIdDiscriminant;
        typedef hkHandle<hkUint32, 0, VPolygonIdDiscriminant> VPolygonId;
    };
};

class hkcdPlanarGeometryPolygonCollection : public hkReferencedObject
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    struct Polygon
    {
        void setMaterialId(int materialId)
        {
            m_materialAndFlags &= ~MATERIAL_MASK;
            m_materialAndFlags |= materialId & MATERIAL_MASK;
        }

    private:
        enum { MATERIAL_MASK = (1 << 29) - 1 };
        hkUint32 m_materialAndFlags;
    };

    Polygon& accessPolygon(PolygonId id)
    {
        return reinterpret_cast<Polygon&>(m_storage[id.value()]);
    }

private:
    hkArray<hkUint32> m_storage;
};

typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
typedef hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId VPolygonId;

// A local array borrows its first buffer from the thread's stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_initialData = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        T* const initialData = m_initialData;
        if (initialData == this->begin()) {
            this->clear();
        }
        hkDeallocateStack(initialData, m_initialCapacity);
    }

private:
    T* m_initialData;
    int m_initialCapacity;
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarEntity();

protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    virtual ~hkcdPlanarGeometry();

    void removePolygons(const hkArray<PolygonId>& polygonIds);
    void appendGeometryPolygons(const hkcdPlanarGeometry& source, const hkArray<PolygonId>& sourceIds,
                                bool flip, hkArray<PolygonId>& appendedIds, int materialOffset);

    hkcdPlanarGeometryPolygonCollection& accessPolygons() { return *m_polygons; }

private:
    struct VertexStorage;
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
    hkRefPtr<VertexStorage> m_vertices;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<hkUint32, 0xffffffff, NodeIdDiscriminant> NodeId;

    enum NodeType { NODE_TYPE_SOLID = 1 };

    struct Node
    {
        NodeId m_parent;
        NodeId m_left;
        NodeId m_right;
        hkUint32 m_userData;
        PlaneId m_plane;
        PolygonId m_polygon;
        hkUint32 m_type;
    };

    struct NodeStorage : public hkReferencedObject
    {
        hkArray<Node> m_nodes;
    };

    virtual ~hkcdPlanarSolid();
    int computeNumNodesWithLabel(hkUint32 label) const;

    const NodeStorage* getNodeStorage() const { return m_nodes.val(); }

private:
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    NodeId m_root;
};

template <typename Cell, typename CellId, typename Geometry>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
public:
    virtual ~hkcdConvexCellsTree();

    Geometry* accessGeometry() { return m_cellGeometry.val(); }

protected:
    hkRefPtr<Geometry> m_cellGeometry;
    hkRefPtr<Geometry> m_boundaryGeometry;
};

class hkcdConvexCellsTree2D
    : public hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, PolygonId, hkcdPlanarGeometry>
{
public:
    void setSupportPlaneId(PlaneId planeId) { m_supportPlaneId = planeId; }
    void buildFromSolid(hkcdPlanarSolid* solid);

private:
    PlaneId m_supportPlaneId;
};

namespace hkndPlanarSimplificationImpl
{
struct EdgePolyPair;

class Simplifier
{
public:
    bool buildSimplifyingSolidForBoundedGroup(hkcdPlanarSolid& solid, const hkArray<VPolygonId>& group,
                                              hkLocalArray<PolygonId>& originalIds, PlaneId& supportPlaneId,
                                              hkUint32 materialId);

protected:
    void simplifyBoundedGroup(const hkArray<VPolygonId>& group, hkUint32 materialId);

private:
    hkcdPlanarGeometry* m_geometry;
    const hkcdVertexGeometry* m_vertexGeometry;
    hkArray<EdgePolyPair> m_boundaryEdges;
    hkArray<PolygonId> m_workingPolygons;
    hkArray<PlaneId> m_boundaryPlanes;
    hkcdPlanarGeometry m_workingGeometry;
    hkcdPlanarSolid m_solid;
    hkcdConvexCellsTree2D m_cellTree;
};

// src: PC_PDB_2019 0x141fef7f0
void Simplifier::simplifyBoundedGroup(const hkArray<VPolygonId>& group, hkUint32 materialId)
{
    const int numPolygons = group.getSize();
    if (numPolygons < 2) {
        return;
    }

    hkLocalArray<PolygonId> originalIds(numPolygons);
    originalIds.setSize(numPolygons);
    PlaneId planeId;
    int numSolidNodes;
    {
        PlaneId supportPlaneId(PlaneId::InvalidValue);
        if (!buildSimplifyingSolidForBoundedGroup(m_solid, group, originalIds, supportPlaneId, materialId)) {
            return;
        }
        numSolidNodes = m_solid.computeNumNodesWithLabel(hkcdPlanarSolid::NODE_TYPE_SOLID);
        planeId = supportPlaneId;
    }
    if (numPolygons <= numSolidNodes) {
        return;
    }

    hkLocalArray<PolygonId> simplifiedIds(numPolygons);
    simplifiedIds.setSize(numPolygons);
    m_cellTree.setSupportPlaneId(planeId);
    m_cellTree.buildFromSolid(&m_solid);

    const hkcdPlanarSolid::NodeStorage* nodeStorage = m_solid.getNodeStorage();
    hkcdPlanarGeometry* simplifiedGeometry = m_cellTree.accessGeometry();
    simplifiedIds.setSize(numSolidNodes);

    int nextPolygon = 0;
    for (int i = nodeStorage->m_nodes.getSize() - 1; i >= 0; --i) {
        const hkcdPlanarSolid::Node& node = nodeStorage->m_nodes[i];
        if (node.m_type == hkcdPlanarSolid::NODE_TYPE_SOLID) {
            const PolygonId id = node.m_polygon;
            simplifiedGeometry->accessPolygons().accessPolygon(id).setMaterialId(materialId);
            simplifiedIds[nextPolygon++] = id;
        }
    }

    m_geometry->removePolygons(originalIds);
    m_geometry->appendGeometryPolygons(*simplifiedGeometry, simplifiedIds, false, originalIds, 0);
}
}
}   // namespace f4m_141fef7f0

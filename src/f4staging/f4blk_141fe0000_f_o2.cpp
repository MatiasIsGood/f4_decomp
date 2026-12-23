// src/f4staging/f4blk_141fe0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141fefbd0
namespace f4m_141fefbd0 {
class hkcdPlanarGeometry;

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

	class Simplifier
	{
	public:
		void collectBoundaryEdges(const hkArray<hkcdVertexGeometry::VPolygonId, hkContainerHeapAllocator>& vPolyIds, hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesOut);
		hkcdPlanarGeometry& m_planarGeom;
		const hkcdVertexGeometry& m_vertexGeom;
	};
}

bool __cdecl FUN_141ff0e10(const hkndPlanarSimplificationImpl::EdgePolyPair& pairA, const hkndPlanarSimplificationImpl::EdgePolyPair& pairB); // hkndPlanarSimplificationImpl::EdgePolyPair::edgeLess

using namespace hkndPlanarSimplificationImpl;

// src: Havok 2013.2.0 SDK, hkcdPlanarGeometrySimplifier.cpp
void Simplifier::collectBoundaryEdges(const hkArray<hkcdVertexGeometry::VPolygonId, hkContainerHeapAllocator>& vPolyIds, hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesOut)
{
	const hkcdVertexGeometry::VPolygonCollection& vPolys = m_vertexGeom.getPolygons();

	for (int k = vPolyIds.getSize() - 1; k >= 0; k--)
	{
		const hkcdVertexGeometry::VPolygonId vPolyId = vPolyIds[k];
		const hkcdVertexGeometry::VPolygon& vPoly = vPolys.getPolygon(vPolyId);
		const int numBounds = vPolys.getNumBoundaryEdges(vPolyId);

		hkcdVertexGeometry::LineId prevLineId = hkcdVertexGeometry::LineId::invalid();
		bool isDegenerate = true;
		for (int bi = numBounds - 1; bi >= 0; bi--)
		{
			const hkcdVertexGeometry::EdgeId edgeId = vPoly.getBoundaryEdgeId(bi);
			const hkcdVertexGeometry::Edge& edge = m_vertexGeom.getEdge(edgeId);
			EdgePolyPair& epPair = boundaryEdgesOut.expandOne();

			if ( !prevLineId.isValid() ) { prevLineId = edge.getLineId(); }
			else if ( prevLineId != edge.getLineId() ) { isDegenerate = false; }

			epPair.m_edgeId = edgeId;
			epPair.m_vPolyIdx = vPolyId.value();
		}

		if ( isDegenerate )
		{
			boundaryEdgesOut.popBack(numBounds);
		}
	}

	const int numEdgePairs = boundaryEdgesOut.getSize();
	hkAlgorithm::quickSort(boundaryEdgesOut.begin(), numEdgePairs, FUN_141ff0e10);

	EdgePolyPair prevEdge;
	{
		prevEdge.m_edgeId = hkcdVertexGeometry::EdgeId::invalid();
		prevEdge.m_vPolyIdx = (hkUint32)-1;
		boundaryEdgesOut.pushBack(prevEdge);
	}

	{
		int prevGroupStartIdx = 0;
		int wi = 0;

		for (int k = 0; k <= numEdgePairs; k++)
		{
			const EdgePolyPair& crtPair = boundaryEdgesOut[k];
			if ( !EdgePolyPair::edgeEqual(prevEdge, crtPair) )
			{
				switch ( k - prevGroupStartIdx )
				{
				case 0:
				case 2:
					break;
				case 1:
					{
						boundaryEdgesOut[wi++] = boundaryEdgesOut[prevGroupStartIdx];
					}
					break;
				default:
					break;
				}

				prevGroupStartIdx = k;
				prevEdge.m_edgeId = crtPair.m_edgeId;
			}
		}

		boundaryEdgesOut.setSize(wi);
	}
}
}   // namespace f4m_141fefbd0

// @f4 0x141fefeb0
namespace f4m_141fefeb0 {
// src: PC_PDB_2019 0x141fefeb0
// hkndPlanarSimplificationImpl::Simplifier::extractBoundaryPlanes
// (Havok/Geometry/Collide/DataStructures/Planar/Utils/hkcdPlanarGeometrySimplifier.cpp): for every boundary
// edge, looks up the edge's polygon and outputs the polygon plane that is not the support plane (flip bit cleared).

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
};

// src: Havok (hkArray<T>, reduced)
template <class T, class Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void reserve(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(T));
        }
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkIntVector, reduced)
class hkIntVector
{
public:
    template <int I>
    int getComponent() const
    {
        if (I == 0)
            return _mm_cvtsi128_si32(m_quad);
        return _mm_cvtsi128_si32(_mm_shuffle_epi32(m_quad, (I << 6) | (I << 4) | (I << 2) | I));
    }

    __m128i m_quad;
};

struct PlaneIdDiscriminant;

// src: Havok (hkHandle: an id with an invalid value; plane ids keep a flip flag in bit 28)
template <class T, T INVALID, class Discriminant>
struct hkHandle
{
    T value() const { return m_value; }

    T m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
    enum
    {
        FLIPPED_PLANE_FLAG = 0x10000000,
    };
}

typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

// src: PC_PDB_2019 (hkcdVertexGeometry, reduced): edges and polygons as 4-int vectors
class hkcdVertexGeometry
{
public:
    char unk00[0x30];
    hkArray<hkIntVector, hkContainerHeapAllocator> m_polys;   // 30: plane ids of the polygon's two sides in x, y
    hkArray<hkIntVector, hkContainerHeapAllocator> m_edges;   // 40: polygon id in z
};

class hkcdPlanarGeometry;

namespace hkndPlanarSimplificationImpl
{
    // src: PC_PDB_2019 (EdgePolyPair, reduced)
    struct EdgePolyPair
    {
        int m_edgeId;   // 00
        int m_polyId;   // 04
    };

    // src: PC_PDB_2019 (Simplifier, reduced)
    class Simplifier
    {
    public:
        void extractBoundaryPlanes(PlaneId supportPlaneId, const hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesIn, hkArray<PlaneId, hkContainerHeapAllocator>& planeIdsOut);

        hkcdPlanarGeometry& m_planarGeom;          // 00
        const hkcdVertexGeometry& m_vertexGeom;    // 08
    };
}

void hkndPlanarSimplificationImpl::Simplifier::extractBoundaryPlanes(PlaneId supportPlaneId, const hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesIn, hkArray<PlaneId, hkContainerHeapAllocator>& planeIdsOut)
{
    const int numEdges = boundaryEdgesIn.getSize();
    planeIdsOut.setSize(numEdges);

    for (int k = numEdges - 1; k >= 0; k--) {
        const int edgeId = boundaryEdgesIn[k].m_edgeId & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG;
        const hkIntVector& edge = m_vertexGeom.m_edges[edgeId];
        const hkIntVector& poly = m_vertexGeom.m_polys[edge.getComponent<2>()];

        PlaneId planeId;
        planeId.m_value = poly.getComponent<0>();
        if (((planeId.m_value ^ supportPlaneId.value()) & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) == 0)
            planeId.m_value = poly.getComponent<1>();
        planeIdsOut[k].m_value = planeId.m_value & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG;
    }
}
}   // namespace f4m_141fefeb0

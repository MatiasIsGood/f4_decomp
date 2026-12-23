// src/f4staging/f4blk_141fe0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fe3f10
namespace f4m_141fe3f10 {
// src: Havok 2014.1.0 SDK, hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
public:
	__forceinline T& operator[] (int i) { return m_data[i]; }
	__forceinline const T& operator[] (int i) const { return m_data[i]; }
	__forceinline T* begin() { return m_data; }
	__forceinline const T* begin() const { return m_data; }
protected:
	hkPadSpu<T*> m_data;
	hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
	__forceinline hkLocalBuffer(int n)
	{
		this->m_data = hkAllocateStack<T>(n);
		this->m_size = n;
	}
	__forceinline ~hkLocalBuffer()
	{
		hkDeallocateStack<T>(this->m_data.val(), this->m_size);
	}
};

// src: Havok 2014.1.0 SDK, hkSort.h
namespace hkAlgorithm
{
	template <typename T, typename L>
	void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	template <typename T, typename L>
	__forceinline void quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
		}
	}
}

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	// src: Havok 2014.1.0 SDK, hkcdPlanarGeometryPlanesCollection.inl
	__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
	{
		const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
		const Plane& p = m_planes[idx];
		if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
		{
			planeOut.setOpposite(p);
		}
		else
		{
			planeOut = p;
		}
	}

	hkVector4 m_offsetAndScale;
	hkArray<Plane, hkContainerHeapAllocator> m_planes;
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
	void* m_debugger;
};

class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
	struct LineIdDiscriminant {};
	typedef hkHandle<hkUint32, 0xFFFFFFFFU, LineIdDiscriminant> LineId;

	struct Vertex
	{
		__forceinline const hkIntVector& getPlanes() const { return m_planes; }
		hkIntVector m_planes;
		hkIntVector m_pos;
	};

	struct Line
	{
		__forceinline const hkIntVector& getPlanes() const { return m_data; }
		hkIntVector m_data;
	};

	struct Edge
	{
		hkIntVector m_data;
	};

	__forceinline const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const { return m_planes; }
	__forceinline const hkArray<Vertex, hkContainerHeapAllocator>& getVertices() const { return m_vertices; }
	__forceinline const Line& getLine(LineId lineId) const { return m_lines[lineId.value()]; }

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkArray<Vertex, hkContainerHeapAllocator> m_vertices;
	hkArray<Line, hkContainerHeapAllocator> m_lines;
	hkArray<Edge, hkContainerHeapAllocator> m_edges;
};

namespace hkcdVertexGeometryImpl
{
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
	typedef hkcdVertexGeometry::Vertex Vertex;
	typedef hkcdVertexGeometry::Line Line;
	typedef hkcdVertexGeometry::LineId LineId;

	struct VertexLinePair
	{
		int m_vtxId;
		LineId m_lineId;
	};

	struct VertexPlanePair
	{
		PlaneId m_planeId;
		int m_vertexIdx;
	};

	struct VertexPlanePairLess
	{
		VertexPlanePairLess(const Plane& edgePlane0, const Plane& edgePlane1, const PlanesCollection* geomPlanes)
			: m_edgePlane0(edgePlane0), m_edgePlane1(edgePlane1), m_geomPlanes(geomPlanes)
		{
		}
		VertexPlanePairLess(const VertexPlanePairLess& other)
			: m_edgePlane0(other.m_edgePlane0), m_edgePlane1(other.m_edgePlane1), m_geomPlanes(other.m_geomPlanes)
		{
		}
		__forceinline hkBool32 operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const
		{
			Plane planeA; m_geomPlanes->getPlane(pairA.m_planeId, planeA);
			Plane planeB; m_geomPlanes->getPlane(pairB.m_planeId, planeB);
			return (hkcdPlanarGeometryPredicates::orientation(m_edgePlane0, m_edgePlane1, planeA, planeB) & hkcdPlanarGeometryPredicates::ORIENTATION_MASK) == hkcdPlanarGeometryPredicates::BEHIND;
		}

		const Plane& m_edgePlane0;
		const Plane& m_edgePlane1;
		const PlanesCollection* m_geomPlanes;
	};

}

// src: PDB 1.10.155 0x141fe3f10
void FUN_141fe3f10(const hkcdVertexGeometry* geomIn, hkcdVertexGeometryImpl::VertexLinePair* colinearVerts, int numColinearVerts)
{
	using namespace hkcdVertexGeometryImpl;
		if (numColinearVerts == 2)
		{
			return;
		}

		hkLocalBuffer<VertexPlanePair> vtxPlanePairs(numColinearVerts);
		const PlanesCollection* geomPlanes = geomIn->getPlanesCollection();
		const hkArray<Vertex>& verticesIn = geomIn->getVertices();

		const LineId lineId = colinearVerts[0].m_lineId;
		const hkIntVector& edge = geomIn->getLine(lineId).getPlanes();
		Plane edgePlane0; geomPlanes->getPlane(PlaneId(edge.getComponent<0>()), edgePlane0);
		Plane edgePlane1; geomPlanes->getPlane(PlaneId(edge.getComponent<1>()), edgePlane1);

		hkInt64Vector4 iNrm0; edgePlane0.getExactNormal(iNrm0);
		hkInt64Vector4 iNrm1; edgePlane1.getExactNormal(iNrm1);
		hkInt128Vector4 vEdgeDir; vEdgeDir.setCross(iNrm0, iNrm1);

		for (int k = 0; k < numColinearVerts; k++)
		{
			const int vtxIdx = colinearVerts[k].m_vtxId;
			const hkIntVector planeIds = verticesIn[vtxIdx].getPlanes();
			PlaneId vtxPlaneId;

			hkSimdInt<256> dir;
			{
				hkInt64Vector4 iVtxPlaneNrm;
				Plane vtxPlane;

				vtxPlaneId = PlaneId(planeIds.getComponent<0>());
				geomPlanes->getPlane(vtxPlaneId, vtxPlane);
				vtxPlane.getExactNormal(iVtxPlaneNrm);
				dir = vEdgeDir.dot<3>(iVtxPlaneNrm);

				if (dir.equalZero().anyIsSet())
				{
					vtxPlaneId = PlaneId(planeIds.getComponent<1>());
					geomPlanes->getPlane(vtxPlaneId, vtxPlane);
					vtxPlane.getExactNormal(iVtxPlaneNrm);
					dir = vEdgeDir.dot<3>(iVtxPlaneNrm);

					if (dir.equalZero().anyIsSet())
					{
						vtxPlaneId = PlaneId(planeIds.getComponent<2>());
						geomPlanes->getPlane(vtxPlaneId, vtxPlane);
						vtxPlane.getExactNormal(iVtxPlaneNrm);
						dir = vEdgeDir.dot<3>(iVtxPlaneNrm);
					}
				}
			}

			vtxPlanePairs[k].m_vertexIdx = vtxIdx;
			PlaneId outPlaneId; // Q14: the selected plane id, kept for the bytes (the PDB lists no such local); 3813 B with it (exact), 3813 B as a direct conditional store but the first candidate-plane expansion allocates different registers (about 300 instructions differ)
			if (dir.lessZero().anyIsSet())
			{
				outPlaneId = hkcdPlanarGeometryPrimitives::getOppositePlaneId(vtxPlaneId);
			}
			else
			{
				outPlaneId = vtxPlaneId;
			}
			vtxPlanePairs[k].m_planeId = outPlaneId;
		}

		{
			VertexPlanePairLess f(edgePlane0, edgePlane1, geomPlanes);
			hkAlgorithm::quickSort(vtxPlanePairs.begin(), numColinearVerts, f);
		}

		for (int k = 0; k < numColinearVerts; k++)
		{
			colinearVerts[k].m_vtxId = (int)vtxPlanePairs[k].m_vertexIdx;
		}
	}
}   // namespace f4m_141fe3f10

// src/f4staging/f4blk_141f10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f10cf0
namespace f4m_141f10cf0 {
class hkcdPlanarEntityDebugger;

// Planar entity base: keeps a debugger reference.
// src: PDB 1.10.155
struct hkcdPlanarEntity : public hkReferencedObject
{
	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

struct hkcdPlanarGeometryPlanesCollection;

// Polygons are kept in one int array: a fixed header, then the boundary planes
// with the approx vertex computed for each corner next to them.
// src: PDB 1.10.155
struct hkcdPlanarGeometryPolygonCollection : public hkReferencedObject
{
	struct PolygonIdDiscriminant {};
	struct VertexIdDiscriminant {};

	typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
	typedef hkHandle<hkUint32, 0x1FFFFFFF, VertexIdDiscriminant> VertexId;

	struct Polygon
	{
		enum
		{
			POSITIVE_CELL_ID_OFFSET = 1,
			NEGATIVE_CELL_ID_OFFSET = 2,
			SUPPORT_PLANE_ID_OFFSET = 3,
			BOUNDARY_PLANES_OFFSET  = 4,
		};

		// Set in the vertex id slot that follows the last boundary plane.
		enum { END_OF_POLYGON_FLAG = 0x20000000 };

		hkcdPlanarGeometryPrimitives::PlaneId getSupportPlaneId() const
		{
			return hkcdPlanarGeometryPrimitives::PlaneId((int)(m_supportId & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		hkcdPlanarGeometryPrimitives::PlaneId getBoundaryPlaneId(int i) const
		{
			return hkcdPlanarGeometryPrimitives::PlaneId((int)((&m_supportId)[2 * i + 1] & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		VertexId getVertexId(int i) const
		{
			return VertexId((int)((&m_supportId)[2 * i + 2] & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
		}

		void setVertexId(int i, VertexId vertexId)
		{
			hkUint32& slot = (&m_supportId)[2 * i + 2];
			slot = (slot & ~(hkUint32)hkcdPlanarGeometryPrimitives::PLANE_ID_MASK) | (vertexId.m_value & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK);
		}

		hkUint32 m_materialId;
		hkUint32 m_posCellId;
		hkUint32 m_negCellId;
		hkUint32 m_supportId;
	};

	hkArray<int, hkContainerHeapAllocator> m_storage;
};

// src: PDB 1.10.155
struct hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	// Returns the plane of the given id, negated when the id has the flipped bit set.
	__forceinline void getPlane(hkcdPlanarGeometryPrimitives::PlaneId planeId, hkcdPlanarGeometryPrimitives::Plane& planeOut) const
	{
		const hkcdPlanarGeometryPrimitives::Plane& plane = m_planes[(int)planeId.m_value & ~(int)hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG];
		if (planeId.m_value & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
		{
			planeOut.setOpposite(plane);
		}
		else
		{
			planeOut = plane;
		}
	}

	hkVector4f m_offsetAndScale;
	hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> m_planes;
	hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
	void* m_criticalAccess;
};

// src: PDB 1.10.155
struct hkcdPlanarGeometry : public hkcdPlanarEntity
{
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
	typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;
	typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d, hkContainerHeapAllocator>
	{
	};

	// Fills in the approx position of every corner of the given polygon.
	void computePolygonApproxVertices(const PolygonId& polyId);

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

// src: PC_PDB_2019 0x141f10cf0
void hkcdPlanarGeometry::computePolygonApproxVertices(const PolygonId& polyId)
{
	Plane planes[3];

	int* const storage = m_polys.val()->m_storage.begin();
	Polygon* const poly = (Polygon*)(storage + (int)polyId.m_value);

	// Each corner of the polygon has its boundary plane id followed by the id of
	// the approx vertex computed for it; the flag in a vertex id slot ends the list.
	// Q14: the slot counter runs in ints and is halved afterwards.
	const int* vertexSlot = storage + ((int)polyId.m_value + Polygon::SUPPORT_PLANE_ID_OFFSET);
	int numBounds = 0;
	while ((*vertexSlot & Polygon::END_OF_POLYGON_FLAG) == 0)
	{
		vertexSlot += 2;
		numBounds += 2;
	}
	numBounds >>= 1;

	const hkcdPlanarGeometryPlanesCollection* const planeCollection = m_planes.val();
	const PlaneId supportPlaneId = poly->getSupportPlaneId();

	// The corner of the last boundary is shared with the first one.
	PlaneId prevPlaneId = poly->getBoundaryPlaneId(numBounds - 1);

	planeCollection->getPlane(supportPlaneId, planes[0]);

	for (int bound = 0; bound < numBounds; ++bound)
	{
		const PlaneId planeId = poly->getBoundaryPlaneId(bound);
		if (poly->getVertexId(bound).m_value == VertexId::InvalidValue)
		{
			planeCollection->getPlane(prevPlaneId, planes[1]);
			planeCollection->getPlane(planeId, planes[2]);

			hkVector4d& approxVertex = m_vertices.val()->expandOne();
			hkcdPlanarGeometryPredicates::approximateIntersectionFast(planes, approxVertex);

			poly->setVertexId(bound, VertexId(m_vertices.val()->getSize() - 1));
		}
		prevPlaneId = planeId;
	}
}
}   // namespace f4m_141f10cf0

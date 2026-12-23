// src/f4staging/f4blk_141fe0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fe21b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fe21b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h and .inl
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPredicates::Orientation Orientation;
	typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

	enum Bounds
	{
		BOUND_POS_X = 0,
		BOUND_NEG_X = 1,
		BOUND_POS_Y = 2,
		BOUND_NEG_Y = 3,
		BOUND_POS_Z = 4,
		BOUND_NEG_Z = 5,
		NUM_BOUNDS = 6,
	};

	__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const;

protected:
	hkVector4f m_offsetAndScale;
	hkArray<Plane> m_planes;
	mutable OrientationCache* m_cache;
	mutable hkCriticalSection* m_criticalAccess;
};

__forceinline void hkcdPlanarGeometryPlanesCollection::getPlane(PlaneId planeId, Plane& planeOut) const
{
	const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
	const Plane& p = m_planes[idx];

	if ( planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG )
	{
		planeOut.setOpposite(p);
	}
	else
	{
		planeOut = p;
	}
}

namespace hkcdVertexGeometryImpl
{
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;

	// src: PDB 1.10.155 0x141fe21b0
	unsigned int verticesCoincide(const PlanesCollection* geomPlanes, const hkIntVector& planeIdsA, const hkIntVector& planeIdsB)
	{
		Plane planesA[3];
		geomPlanes->getPlane(PlaneId(planeIdsA.getComponent<0>()), planesA[0]);
		geomPlanes->getPlane(PlaneId(planeIdsA.getComponent<1>()), planesA[1]);
		geomPlanes->getPlane(PlaneId(planeIdsA.getComponent<2>()), planesA[2]);

		Plane planesB[3];
		geomPlanes->getPlane(PlaneId(planeIdsB.getComponent<0>()), planesB[0]);
		geomPlanes->getPlane(PlaneId(planeIdsB.getComponent<1>()), planesB[1]);
		geomPlanes->getPlane(PlaneId(planeIdsB.getComponent<2>()), planesB[2]);

		return hkcdPlanarGeometryPredicates::coplanar(planesA[0], planesA[1], planesA[2], planesB, 3);
	}
}
}   // namespace f4m_141fe21b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

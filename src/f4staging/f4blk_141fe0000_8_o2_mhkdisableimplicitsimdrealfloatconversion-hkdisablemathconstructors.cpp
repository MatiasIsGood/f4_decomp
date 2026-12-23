// src/f4staging/f4blk_141fe0000_8_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fe87a0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectordConstants")
namespace f4m_141fe87a0 {
// src: PC_PDB_2019 0x141fe87a0 (names, params geomPlanes/edgeA/edgeB, locals planesA/planesB)
// src: Havok 2013.2 source (hkcdVertexGeometry.cpp:130-137, hkcdVertexGeometryImpl::linesCoincide)
// src: Havok 2014.1.0 (hkcdPlanarGeometryPlanesCollection.h:21, .inl:12-25)
#define g_vectordConstants DAT_1438287f0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h:21, .inl:12-25
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

	__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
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

	hkVector4f m_offsetAndScale;
	hkArray<Plane> m_planes;
	mutable OrientationCache* m_cache;
	class hkCriticalSection* m_criticalAccess;
};

namespace hkcdVertexGeometryImpl
{
	typedef hkcdPlanarGeometryPrimitives::Plane		Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId	PlaneId;
	typedef hkcdPlanarGeometryPlanesCollection		PlanesCollection;

	//
	//	Returns true if two lines coincide

	hkBool32 __cdecl linesCoincide(const PlanesCollection* geomPlanes, const hkIntVector& edgeA, const hkIntVector& edgeB)
	{
		Plane planesA[2];	geomPlanes->getPlane(PlaneId(edgeA.getComponent<0>()), planesA[0]);		geomPlanes->getPlane(PlaneId(edgeA.getComponent<1>()), planesA[1]);
		Plane planesB[2];	geomPlanes->getPlane(PlaneId(edgeB.getComponent<0>()), planesB[0]);		geomPlanes->getPlane(PlaneId(edgeB.getComponent<1>()), planesB[1]);

		return	hkcdPlanarGeometryPredicates::edgeOnPlane(planesA[0], planesA[1], planesB[0]) &&
				hkcdPlanarGeometryPredicates::edgeOnPlane(planesA[0], planesA[1], planesB[1]);
	}
}
}   // namespace f4m_141fe87a0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectordConstants")

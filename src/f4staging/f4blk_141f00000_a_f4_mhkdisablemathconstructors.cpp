// src/f4staging/f4blk_141f00000_a_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f0ade0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f0ade0 {
// src: PC_PDB_2019 0x141f0ade0
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkCriticalSection;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPolygonCollection;

// src: Havok 2014.1.0 hkAlgorithm.h (hkSort.h)
namespace hkAlgorithm
{
	template<typename T>
	__forceinline void __cdecl swap(T& x, T& y)
	{
		T t(x);
		x = y;
		y = t;
	}
}

// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h, hkcdPlanarGeometryPlanesCollection.inl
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

		__forceinline OrientationCache* getOrientationCache() const
		{
			if ( !m_cache )
			{
				m_cache = new OrientationCache();
			}

			return m_cache;
		}

	protected:
		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable OrientationCache* m_cache;
		hkCriticalSection* m_criticalAccess;
};

// src: Havok 2014.1.0 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
	protected:
		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2013.2 hkcdPlanarGeometry.h, hkcdPlanarGeometry.inl
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:
		struct VertexStorage;
		typedef hkcdPlanarGeometryPrimitives::Plane Plane;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdPlanarGeometryPlanesCollection::OrientationCache OrientationCache;
		typedef hkcdPlanarGeometryPredicates::Orientation Orientation;

		__forceinline const PlanesCollection* getPlanesCollection() const { return m_planes; }

		hkUint32 clipPolygon(PlaneId supportPlaneId, PlaneId*& boundsIn, PlaneId*& boundsOut, int numBounds, const PlaneId* clippingPlanesIn, int numClippingPlanesIn);

	protected:
		hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
		hkRefPtr<VertexStorage> m_vertices;
};

// src: Havok 2013.2 hkcdPlanarGeometry.cpp (hkcdPlanarGeometry::clipPolygon)
hkUint32 hkcdPlanarGeometry::clipPolygon(PlaneId supportPlaneId, PlaneId*& boundsIn, PlaneId*& boundsOut, int numBounds, const PlaneId* clippingPlanesIn, int numClippingPlanesIn)
{
	const PlanesCollection* planeCollection = getPlanesCollection();
	OrientationCache* orientationCache		= planeCollection->getOrientationCache();

	// Put input data in out, as it will be swapped in the loop
	hkAlgorithm::swap(boundsIn, boundsOut);
	int numNewBounds	= numBounds;
	numBounds			= 0;
	Plane supportPlane;	planeCollection->getPlane(supportPlaneId, supportPlane);

	hkInplaceArray<Orientation, 128> orientations;

	// Split polygon with each clipping plane
	for (int ci = 0; ci < numClippingPlanesIn; ci++)
	{
		// Input data is in polyOut, swap
		hkAlgorithm::swap(boundsIn, boundsOut);
		hkAlgorithm::swap(numNewBounds, numBounds);

		// Reset new polygon
		numNewBounds = 0;
		if ( !numBounds )
		{
			return 0;	// Empty polygon, nothing to do!
		}

		// Clip current polygon with the current plane
		const PlaneId splitPlaneId(clippingPlanesIn[ci].value() & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK);
		if ( hkcdPlanarGeometryPrimitives::coplanarPlaneIds(supportPlaneId, splitPlaneId) )
		{
			// Check if the polygons have similar orientation
			if ( hkcdPlanarGeometryPrimitives::sameOrientationPlaneIds(supportPlaneId, splitPlaneId) )
			{
				hkAlgorithm::swap(boundsIn, boundsOut);
				hkAlgorithm::swap(numNewBounds, numBounds);
				continue;	// Plane does not affect current polygon
			}

			// Polygon is fully clipped, nothing is inside the plane!
			return 0;
		}

		{
			// Compute all orientations
			orientations.setSize(numBounds);
			{
				Plane boundPrev;			planeCollection->getPlane(boundsIn[numBounds - 1], boundPrev);
				Plane splitPlane;			planeCollection->getPlane(splitPlaneId, splitPlane);
				hkIntVector vPlaneIds;		vPlaneIds.set(supportPlaneId.value(), boundsIn[numBounds - 1].value(), 0, splitPlaneId.value());

				for (int crt = 0; crt < numBounds; crt++)
				{
					// Compute orientation predicate
					const PlaneId boundCrtId	= boundsIn[crt];
					Plane boundCrt;				planeCollection->getPlane(boundCrtId, boundCrt);
					vPlaneIds.setComponent<2>	(boundCrtId.value());
					orientations[crt]			= hkcdPlanarGeometryPredicates::orientation(supportPlane, boundPrev, boundCrt, splitPlane, vPlaneIds, orientationCache);
					vPlaneIds.setPermutation<hkVectorPermutation::XZZW>(vPlaneIds);
					boundPrev					= boundCrt;
				}
			}

			PlaneId boundCrtId	= boundsIn[numBounds - 1];
			Orientation oPrev	= orientations[numBounds - 2];
			Orientation oCrt	= orientations[numBounds - 1];
			for (int next = 0; next < numBounds; next++)
			{
				// Compute orientation predicate
				PlaneId boundNextId		= boundsIn[next];
				const Orientation oNext = orientations[next];

				// Add a plane to the boundary based on the orientations
				if ( oCrt == hkcdPlanarGeometryPredicates::BEHIND )
				{
					// Codes *-*
					boundsOut[numNewBounds++] = boundCrtId;
				}
				else if ( oCrt == hkcdPlanarGeometryPredicates::IN_FRONT_OF )
				{
					// Codes *+*
					if ( oNext == hkcdPlanarGeometryPredicates::BEHIND )
					{
						// Code *+-
						boundsOut[numNewBounds++] = splitPlaneId;
						boundsOut[numNewBounds++] = boundCrtId;
					}
				}
				else if ( oNext == hkcdPlanarGeometryPredicates::BEHIND )	// Codes *0*
				{
					// Codes *0-
					if ( oPrev != hkcdPlanarGeometryPredicates::BEHIND )
					{
						// Codes 00-, +0-
						boundsOut[numNewBounds++] = splitPlaneId;
					}
					boundsOut[numNewBounds++] = boundCrtId;
				}

				oPrev	= oCrt;
				oCrt	= oNext;
				boundCrtId	= boundNextId;
			}
		}
	}

	return numNewBounds;
}
}   // namespace f4m_141f0ade0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

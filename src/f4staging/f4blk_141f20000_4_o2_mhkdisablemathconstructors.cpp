// src/f4staging/f4blk_141f20000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f24010
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f24010 {
// src: PC_PDB_2019 0x141f24010
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkCriticalSection;
class hkcdPlanarGeometryPlanesCollection;
namespace hkcdPlanarGeometryPrimitives { struct hkcdPlanarGeometryPrimitives_Plane; }
namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; }
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::hkcdPlanarGeometryPrimitives_Plane,hkContainerHeapAllocator> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;
};
namespace hkcdPlanarGeometryPrimitives {
struct hkcdPlanarGeometryPrimitives_Plane
{
    hkInt64Vector4 m_iEqn;
    hkVector4d m_dEqn;
};
}
// src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.cpp, hkcdPlanarGeometryPlanesCollection::append
enum { NUM_BOUNDS = 6 };   // src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.h (the six boundary planes come first)
void FUN_141f24010(hkcdPlanarGeometryPlanesCollection* self, const hkcdPlanarGeometryPlanesCollection& src, hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>* appendedPlaneIdsOut)
{
    typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkcdPlanarGeometryPrimitives::hkcdPlanarGeometryPrimitives_Plane Plane;
    const hkArray<Plane, hkContainerHeapAllocator>& srcPlanes = src.m_planes;
    const int numSrcPlanes = srcPlanes.getSize();

    // Do not append the boundary planes!
    const int numOldplanes = self->m_planes.getSize();
    const int numNewPlanes = numSrcPlanes - NUM_BOUNDS;
    Plane* newPlanes = self->m_planes.expandBy(numNewPlanes);

    PlaneId* idsOut = 0;   // HK_NULL in the SDK
    if (appendedPlaneIdsOut)
    {
        idsOut = appendedPlaneIdsOut->expandBy(numNewPlanes);
    }

    for (int k = 0; k < numNewPlanes; k++)
    {
        const Plane p = srcPlanes[k + NUM_BOUNDS];
        newPlanes[k] = p;

        if (idsOut)
        {
            idsOut[k] = PlaneId(numOldplanes + k);
        }
    }
}
}   // namespace f4m_141f24010
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

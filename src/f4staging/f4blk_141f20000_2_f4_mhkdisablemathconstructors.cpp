// src/f4staging/f4blk_141f20000_2_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f22a80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f22a80 {
// src: PC_PDB_2019 0x141f22a80
// src: Havok 2014.1 SDK Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h:20-165 (class layout),
// Primitives/hkcdPlanarGeometryPrimitives.inl:207-250 (Plane::computeApproxEquation, HK_FORCE_INLINE; from the shared prelude).
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkCriticalSection
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    hkCriticalSection(int spinCount);
    char m_section[40];
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    hkcdPlanarGeometryPlanesCollection(hkFinishLoadedObjectFlag flag);
    virtual ~hkcdPlanarGeometryPlanesCollection();

    hkVector4f m_offsetAndScale;
    hkArray<Plane,hkContainerHeapAllocator> m_planes;
    void* m_cache;
    hkCriticalSection* m_criticalAccess;
};

hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection(hkFinishLoadedObjectFlag flag)
:   hkReferencedObject(flag)
,   m_planes(flag)
{
    m_cache = 0;
    m_criticalAccess = 0;
    if (flag.m_finishing)
    {
        m_criticalAccess = new hkCriticalSection(0);
        for (int i = m_planes.getSize() - 1; i >= 0; i--)
        {
            m_planes[i].computeApproxEquation();
        }
    }
}
}   // namespace f4m_141f22a80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

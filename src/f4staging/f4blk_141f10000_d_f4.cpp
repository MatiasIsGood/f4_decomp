// src/f4staging/f4blk_141f10000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f1da10
namespace f4m_141f1da10 {
// src: PC_PDB_2019 0x141f1da10

typedef struct
{
    // vptr + refcount (hkReferencedObject) occupy +0x00..+0x10
    char m_base[0x10];
    hkVector4f m_offsetAndScale;                 // +0x10
    char m_planes[0x10];                         // +0x20 (hkArray<Plane>)
    mutable hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;  // +0x30
    void* m_criticalAccess;                      // +0x38

    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* getOrientationCache() const;
} hkcdPlanarGeometryPlanesCollection;

hkcdPlanarGeometryPredicates::OrientationCacheBase<12>*
hkcdPlanarGeometryPlanesCollection::getOrientationCache() const
{
    if (!m_cache)
    {
        m_cache = new hkcdPlanarGeometryPredicates::OrientationCacheBase<12>();
    }
    return m_cache;
}
}   // namespace f4m_141f1da10

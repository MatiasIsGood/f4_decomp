// src/f4staging/f4blk_141f20000_4_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f248e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f248e0 {
// src: PC_PDB_2019 0x141f248e0
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h
// (class declaration; the SDK ships no body for createBoundaryPlanes). The body is the six world boundary planes, each set
// through Plane::setExactEquation (Primitives/hkcdPlanarGeometryPrimitives.inl, in the shared hkPlanarPrelude.h).
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;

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

    virtual ~hkcdPlanarGeometryPlanesCollection();

protected:
    void createBoundaryPlanes();

protected:
    hkVector4f m_offsetAndScale;
    hkArray<Plane> m_planes;
    void* m_cache;
    hkCriticalSection* m_criticalAccess;
};

void hkcdPlanarGeometryPlanesCollection::createBoundaryPlanes()
{
    const int iMax = (1 << 23) - 1;
    hkInt64Vector4 iNrm;
    hkSimdInt<128> iOffset;

    m_planes.setSize(NUM_BOUNDS);

    iNrm.set(1, 0, 0, 0);   iOffset.setFromInt32(-iMax);  m_planes[BOUND_POS_X].setExactEquation(iNrm, iOffset, true);
    iNrm.set(-1, 0, 0, 0);  iOffset.setFromInt32(0);      m_planes[BOUND_NEG_X].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, 1, 0, 0);   iOffset.setFromInt32(-iMax);  m_planes[BOUND_POS_Y].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, -1, 0, 0);  iOffset.setFromInt32(0);      m_planes[BOUND_NEG_Y].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, 0, 1, 0);   iOffset.setFromInt32(-iMax);  m_planes[BOUND_POS_Z].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, 0, -1, 0);  iOffset.setFromInt32(0);      m_planes[BOUND_NEG_Z].setExactEquation(iNrm, iOffset, true);
}
}   // namespace f4m_141f248e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

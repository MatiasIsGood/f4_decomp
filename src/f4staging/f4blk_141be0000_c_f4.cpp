// src/f4staging/f4blk_141be0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141becc40
namespace f4m_141becc40 {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3& operator=(const NiPoint3& pt) throw() { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};
extern NiPoint3 DAT_145c08da0;      // NiPoint3::ZERO
struct NiSegment
{
    NiSegment() throw() { m_kOrigin = DAT_145c08da0; m_kDirection = DAT_145c08da0; }
    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};
struct NiCapsule
{
    NiCapsule() throw() { m_fRadius = 0.0f; }
    NiSegment m_kSegment;
    float m_fRadius;
};
class NiBoundingVolume
{
public:
    NiBoundingVolume() throw() {}
    virtual ~NiBoundingVolume();
};

class NiCapsuleBV : public NiBoundingVolume
{
public:
    NiCapsuleBV(float fRadius, float fExtent, NiPoint3 kCenter, NiPoint3 kAxis);
    virtual ~NiCapsuleBV();

protected:
    void CalculateCapsule();

public:
    NiPoint3 m_kCenter;         // 0x08
    NiPoint3 m_kAxis;           // 0x14
    float m_fExtent;            // 0x20
    NiCapsule m_kCapsule;       // 0x24
};

// src: PC_PDB_2019 0x141becc40
NiCapsuleBV::NiCapsuleBV(float fRadius, float fExtent, NiPoint3 kCenter, NiPoint3 kAxis)
{
    m_kCenter = kCenter;
    m_kAxis = kAxis;
    m_fExtent = fExtent;
    m_kCapsule.m_fRadius = fRadius;
    CalculateCapsule();
}
}   // namespace f4m_141becc40

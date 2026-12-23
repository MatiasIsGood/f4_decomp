// src/f4staging/f4blk_141c70000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c72f70
namespace f4m_141c72f70 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& r) { x = r.x; y = r.y; z = r.z; return *this; }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    bool operator==(const NiPoint3& r) const { return x == r.x && y == r.y && z == r.z; }
    void Unitize();
};

class NiPSysFieldModifier {
protected:
    NiPSysFieldModifier();
    virtual ~NiPSysFieldModifier();
    unsigned long long uiUnknown08;   // meaning unknown
    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    unsigned long long uiUnknown28;   // meaning unknown
    unsigned long long uiUnknown30;   // meaning unknown
    unsigned long long uiUnknown38;   // meaning unknown
    unsigned long long uiUnknown40;   // meaning unknown
    unsigned long long uiUnknown48;   // meaning unknown
};

extern const NiPoint3 DAT_1438487b0;
extern const NiPoint3 DAT_145c08da0;

class NiPSysGravityFieldModifier : public NiPSysFieldModifier {
protected:
    NiPSysGravityFieldModifier();
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
};

// src: PC_PDB_2019 0x141c72f70
NiPSysGravityFieldModifier::NiPSysGravityFieldModifier()
{
    // default direction: negated constant vector (guess: unit axis)
    NiPoint3 kDown = -DAT_1438487b0;
    m_kDirection = kDown;
    m_kUnitDirection = kDown;
    m_kUnitDirection.Unitize();
    if (m_kUnitDirection == DAT_145c08da0)
        m_kUnitDirection = -DAT_1438487b0;
}
}   // namespace f4m_141c72f70

// src/f4staging/f4blk_141c70000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c7cf80
namespace f4m_141c7cf80 {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(fScalar * x, fScalar * y, fScalar * z); }
    float operator*(const NiPoint3& pt) const { return x * pt.x + y * pt.y + z * pt.z; }

    NiPoint3 UnitCross(const NiPoint3& pt) const;

    float x, y, z;
};

// NiPoint3::ZERO
extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x141c7cf80 (Gamebryo/CoreLibs/NiParticle/NiPSysVortexFieldModifier.cpp)
class NiPSysVortexFieldModifier
{
public:
    NiPoint3 VortexDirection(NiPoint3& kVortexPos, NiPoint3& kDirection, NiPoint3& kParticle);
};

// The direction a particle is pushed around the vortex axis: perpendicular to both the axis and the
// particle's offset from it (no push for a particle on the axis).
NiPoint3 NiPSysVortexFieldModifier::VortexDirection(NiPoint3& kVortexPos, NiPoint3& kDirection, NiPoint3& kParticle)
{
    NiPoint3 kOffset = kParticle - kVortexPos;
    NiPoint3 kRadial = kOffset - kDirection * (kDirection * kOffset);
    if (kRadial == DAT_145c08da0)
        return kRadial;
    return kDirection.UnitCross(kRadial);
}
}   // namespace f4m_141c7cf80

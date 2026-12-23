// src/f4staging/f4blk_1400d0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1400ddc30
namespace f4m_1400ddc30 {
// addr: 0x1400ddc30
// src: public symbol NiPoint3 UnitCross, PC_PDB_2019 0x1400ddc30

class NiPoint3_1400ddc30
{
public:
    NiPoint3_1400ddc30() {}
    NiPoint3_1400ddc30(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    float Length() const { return sqrtf(x * x + y * y + z * z); }
    NiPoint3_1400ddc30 operator/(float s) const { float inv = 1.0f / s; return NiPoint3_1400ddc30(x * inv, y * inv, z * inv); }
    NiPoint3_1400ddc30 FUN_1400ddc30(NiPoint3_1400ddc30 const& pt) const;
    float x;    // 0x00
    float y;    // 0x04
    float z;    // 0x08
};

NiPoint3_1400ddc30 NiPoint3_1400ddc30::FUN_1400ddc30(NiPoint3_1400ddc30 const& pt) const
{
    NiPoint3_1400ddc30 cross(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
    float length = cross.Length();
    if (length > 1.0e-6f)
        return cross / length;
    return NiPoint3_1400ddc30(0.0f, 0.0f, 0.0f);
}
}   // namespace f4m_1400ddc30

// src/f4staging/f4blk_140270000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14027ba60
namespace f4m_14027ba60 {
// src: PC_PDB_2019 0x14027ba60
namespace NVFlex {

NiPoint3 NiPoint3Min(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 out;
    out.x = a.x < b.x ? a.x : b.x;
    out.y = a.y < b.y ? a.y : b.y;
    out.z = a.z < b.z ? a.z : b.z;
    return out;
}

} // namespace NVFlex
}   // namespace f4m_14027ba60

// @f4 0x14027bc80
namespace f4m_14027bc80 {
// src: PC_PDB_2019 0x14027bc80

namespace BSRandom {
float Float0To1();
float FloatTwoPi();
}

namespace NVFlex {

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
};

Quaternion RandomQRotation() {
    float a = BSRandom::Float0To1();
    float s0 = sqrtf(a);
    float s1 = sqrtf(1.0f - a);
    float t0 = BSRandom::FloatTwoPi();
    float t1 = BSRandom::FloatTwoPi();
    Quaternion q;
    q.w = cosf(t1) * s0;
    q.x = sinf(t0) * s1;
    q.y = cosf(t0) * s1;
    q.z = sinf(t1) * s0;
    return q;
}

}
}   // namespace f4m_14027bc80

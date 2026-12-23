// src/f4staging/f4blk_1424c0000_4_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1424c4ef0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424c4ef0 {
// BSNavmeshMath::GetFullXYAngle: the angle in the XY plane from aV1 to aV2 around aVCenter, over the full 0-360 degrees
// (the inner angle, or 360 minus it when aV2 lies on the other side than abLeft asks for).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float DAT_1438a3da4;       // degrees per radian (57.29578), a writable global

// src: PC_PDB_2019 (class key)
class BSNavmeshMath {
public:
    static float GetFullXYAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2, bool abLeft);
};

inline float Dot3(const NiPoint3& a, const NiPoint3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Length3(const NiPoint3& a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }



// src: PC_PDB_2019 0x1424c4ef0
float BSNavmeshMath::GetFullXYAngle(const NiPoint3& aVCenter, const NiPoint3& aV1, const NiPoint3& aV2, bool abLeft)
{
    const NiPoint3 kV1(aV1.x - aVCenter.x, aV1.y - aVCenter.y, 0.0f);
    const NiPoint3 kV2(aV2.x - aVCenter.x, aV2.y - aVCenter.y, 0.0f);
    const float fDot = Dot3(kV1, kV2);
    const float fLen = Length3(kV1) * Length3(kV2);
    float fCos = fDot / fLen;
    if (fCos > 1.0f)
        fCos = 1.0f;
    else if (fCos < -1.0f)
        fCos = -1.0f;
    const float fAngle = acosf(fCos) * DAT_1438a3da4;
    const float fCross = kV1.x * kV2.y - kV1.y * kV2.x;
    if ((fCross != 0.0f && abLeft && fCross < 0.0f) || (!abLeft && fCross > 0.0f))
        return 360.0f - fAngle;
    return fAngle;
}
}   // namespace f4m_1424c4ef0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// src/f4staging/f4blk_142550000_c_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14255cbd0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14255cbd0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct NiPoint2
{
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    float Dot(const NiPoint2& aRhs) const { return x * aRhs.x + y * aRhs.y; }
    float SqrLength() const { return x * x + y * y; }
    float x;
    float y;
};

inline NiPoint3 operator/(const NiPoint3& a, float f) { float fInv = 1.0f / f; return a * fInv; }

namespace BSNavmeshObstacleCutter
{
class Segment
{
public:
    void GetClosestPoint(const NiPoint3& arPoint, NiPoint3& arClosestPoint) const;

    NiPoint3 Pos0;
    NiPoint3 Pos1;
};
}

// src: PC_PDB_2019 0x14255cbd0
void BSNavmeshObstacleCutter::Segment::GetClosestPoint(const NiPoint3& arPoint, NiPoint3& arClosestPoint) const
{
    NiPoint2 kPointOffset(arPoint.x - Pos0.x, arPoint.y - Pos0.y);
    NiPoint2 kSegDir(Pos1.x - Pos0.x, Pos1.y - Pos0.y);
    float fDot = kSegDir.Dot(kPointOffset);
    if (fDot > 0.0f)
    {
        float fLengthSqr = kSegDir.SqrLength();
        if (fDot < fLengthSqr)
        {
            arClosestPoint = Pos0 + (Pos1 - Pos0) * fDot / fLengthSqr;
            return;
        }
    }
    arClosestPoint = (fDot <= 0.0f) ? Pos0 : Pos1;
}
}   // namespace f4m_14255cbd0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

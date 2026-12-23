// src/f4staging/f4blk_1408c0000_8_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1408c8a60
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408c8a60 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x1408c8a60, Game/AI/Combat/CombatMathUtilities.cpp
class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

// src: PC_PDB_2019 0x1408c8a60
void CalculateClosestPoint2D(const LineSegment& arSegment, const NiPoint3& arPoint, NiPoint3& arClosestPoint)
{
    const NiPoint3& start = arSegment.Start;
    const NiPoint3& vector = arSegment.Vector;
    const auto dot2D = [](const NiPoint3& left, const NiPoint3& right) {
        return left.x * right.x + left.y * right.y;
    };
    const NiPoint3 offset(arPoint.x - start.x, arPoint.y - start.y, 0.0f);
    const float projection = dot2D(vector, offset);
    const float squaredLength = dot2D(vector, vector);

    if (!(projection > 0.0f)) {
        arClosestPoint.x = start.x;
        arClosestPoint.y = start.y;
        arClosestPoint.z = start.z;
        return;
    }
    if (projection >= squaredLength) {
        NiPoint3 end(vector.x, vector.y, vector.z);
        end += start;
        arClosestPoint = end;
        return;
    }

    const float fraction = projection / squaredLength;
    NiPoint3 scaled = vector * fraction;
    arClosestPoint = start + scaled;
}

} // namespace CombatMathUtilities
}   // namespace f4m_1408c8a60
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

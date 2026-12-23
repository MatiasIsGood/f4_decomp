// src/f4staging/f4blk_1424c0000_7_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424c74d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424c74d0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 BSNavmeshMath (static methods from the map)
class BSNavmeshMath {
public:
    static bool LineSegmentToLine2DIntersection(const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd, const NiPoint3& arLineStart, const NiPoint3& arLineEnd, NiPoint3* apOutIntersection);
};

// src: PC_PDB_2019 0x1424c74d0
bool BSNavmeshMath::LineSegmentToLine2DIntersection(const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd, const NiPoint3& arLineStart, const NiPoint3& arLineEnd, NiPoint3* apOutIntersection)
{
    NiPoint3 kStart = arSegmentStart;   // src: reasoned. Q14: the segment start is read once into a local, the game keeps its x and y in registers
    NiPoint3 kSeg = arSegmentEnd - kStart;   // src: reasoned (segment direction)
    NiPoint3 kLine = arLineEnd - arLineStart;   // src: reasoned (line direction)

    float fDenom = kLine.x * kSeg.y - kLine.y * kSeg.x;   // src: reasoned. Q14: operand order of the 2D cross product as the game multiplies it
    if (fDenom == 0.0f)
        return false;

    NiPoint3 kDiff = kStart - arLineStart;   // src: reasoned
    float fT = (kDiff.x * kLine.y - kDiff.y * kLine.x) / fDenom;   // src: reasoned (position along the segment)
    if (fT < 0.0f || fT > 1.0f)
        return false;

    if (apOutIntersection)
        *apOutIntersection = kStart + kSeg * fT;
    return true;
}
}   // namespace f4m_1424c74d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

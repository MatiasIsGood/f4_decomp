// src/f4staging/f4blk_1401d0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1401d1f10
namespace f4m_1401d1f10 {
class NiPlane {
public:
    NiPoint3 normal;
    float constant;
};

enum PlaneSide { Intersecting, Positive, Negative };

class NiBound {
public:
    PlaneSide WhichSide(const NiPlane& plane) const;
    NiPoint3 center;
    float radius;
};

// src: NiBound and NiPlane layouts, signed center distance and sphere radius.
PlaneSide NiBound::WhichSide(const NiPlane& plane) const
{
    float distance = plane.normal.x * center.x + plane.normal.y * center.y
                   + plane.normal.z * center.z - plane.constant;
    if (distance <= -radius)
        return Negative;
    return distance >= radius ? Positive : Intersecting;
}
}   // namespace f4m_1401d1f10

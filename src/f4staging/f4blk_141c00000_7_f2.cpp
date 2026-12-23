// src/f4staging/f4blk_141c00000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c076a0
namespace f4m_141c076a0 {
extern "C" bool FUN_141c076a0(const float* self, const float* other)
{
    if (self[0] == other[0] &&
        self[1] == other[1] &&
        self[2] == other[2] &&
        self[3] == other[3] &&
        self[4] == other[4] &&
        self[5] == other[5])
    {
        return true;
    }
    return false;
}
}   // namespace f4m_141c076a0

// @f4 0x141c076f0
namespace f4m_141c076f0 {
class NiPoint3 {
public:
    float x, y, z;

    bool operator==(const NiPoint3& rhs) const
    {
        return x == rhs.x && y == rhs.y && z == rhs.z;
    }
};

class NiSegment {
public:
    NiPoint3 origin;
    NiPoint3 direction;

    bool operator==(const NiSegment& rhs) const
    {
        return origin == rhs.origin && direction == rhs.direction;
    }
    bool operator!=(const NiSegment& rhs) const;
};

// src: PC_PDB_2019 0x141c076f0
bool NiSegment::operator!=(const NiSegment& rhs) const
{
    return !(*this == rhs);
}
}   // namespace f4m_141c076f0

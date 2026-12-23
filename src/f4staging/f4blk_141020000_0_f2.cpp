// src/f4staging/f4blk_141020000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410208d0
namespace f4m_1410208d0 {
// Reasoned: whether the value at 0x28 has not passed the limit at 0x2c.
struct FUN_1410208d0_Object
{
    bool FUN_1410208d0() const;

    uint8_t unk00[0x28];
    float   value; // 0x28
    float   limit; // 0x2c
};

bool FUN_1410208d0_Object::FUN_1410208d0() const
{
    return value <= limit;
}
}   // namespace f4m_1410208d0

// @f4 0x141020930
namespace f4m_141020930 {
struct NiPoint3 {
    __forceinline bool operator==(const NiPoint3& other) const {
        return x == other.x && y == other.y && z == other.z;
    }

    float x;
    float y;
    float z;
};

struct MovementTracker {
    bool FUN_141020930() const;

    uint8_t unk00[0x80];
    NiPoint3 previous;
    NiPoint3 current;
};

// Returns whether the position changed.
bool MovementTracker::FUN_141020930() const {
    return !(previous == current);
}
}   // namespace f4m_141020930

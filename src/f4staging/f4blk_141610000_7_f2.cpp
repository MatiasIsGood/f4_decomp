// src/f4staging/f4blk_141610000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141617170
namespace f4m_141617170 {
// True when the four floats of both values are equal, compared in order.
// Written after the matched Skyrim SE source of a function with the same shape (skyrim_decomp, CC0).


// Private stand-in until include/ has the type; the field names are our own words.
struct Float4
{
    float x;
    float y;
    float z;
    float w;
};

bool FUN_141617170(const Float4& left, const Float4& right)
{
    return left.x == right.x && left.y == right.y && left.z == right.z && left.w == right.w;
}
}   // namespace f4m_141617170

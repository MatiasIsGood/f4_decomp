// src/f4staging/f4blk_140ff0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140ff6400
namespace f4m_140ff6400 {
class SquaredLengthSource;

// src: reasoned layout from this function: the owner (the source first)
struct SquaredLengthOwner {
    SquaredLengthSource* source;   // 00
};

float FUN_1410b6b10(SquaredLengthSource* source);   // a squared length

// src: the function's name is not known. Returns the square root of FUN_1410b6b10 for the owner's source.
float FUN_140ff6400(SquaredLengthOwner* owner)
{
    return sqrtf(FUN_1410b6b10(owner->source));
}
}   // namespace f4m_140ff6400

// src/f4staging/f4blk_1416e0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1416ebf90
namespace f4m_1416ebf90 {
// Answers whether two directions (angles in radians) are close enough: their difference, wrapped into -pi..pi, must be
// smaller than the tolerance in DAT_145b031f8.
// Names from the PDB (src: PDB 1.10.155): AreDirectionsCloseEnough and the tolerance global
// fMaxDirectionAngleDifferenceToConsiderForSpeedSC (in a comment; it keeps its placeholder).

extern const float DAT_145b031f8;   // fMaxDirectionAngleDifferenceToConsiderForSpeedSC (src: PDB 1.10.155)

namespace {
bool AreDirectionsCloseEnough(const float direction1, const float direction2)
{
    const float minimum = -3.14159265f;
    const float maximum = 3.14159265f;
    float difference = direction1 - direction2;
    if (difference > maximum)
        difference = fmodf(difference - minimum, maximum - minimum) + minimum;
    else if (difference < minimum)
        difference = fmodf(difference - minimum, maximum - minimum) + maximum;
    return fabsf(difference) < DAT_145b031f8;
}

}
}   // namespace f4m_1416ebf90

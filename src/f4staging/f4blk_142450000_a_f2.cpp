// src/f4staging/f4blk_142450000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14245a380
namespace f4m_14245a380 {
extern const double DAT_14302a3f8;  // 1.0e10
extern const double DAT_142c68000;  // 0.5
extern const double DAT_142db9700;  // 2147483647.0
extern const double DAT_142db9708;  // -2147483648.0

double FUN_142937abc(double);

// Rounded integer reciprocal of val, 0 when it does not fit in an int.
// src: PDB 1.10.155
int png_reciprocal(int val)
{
    double recip = FUN_142937abc(DAT_14302a3f8 / (double)val + DAT_142c68000);

    if (DAT_142db9700 < recip || recip < DAT_142db9708)
        return 0;

    return (int)recip;
}
}   // namespace f4m_14245a380

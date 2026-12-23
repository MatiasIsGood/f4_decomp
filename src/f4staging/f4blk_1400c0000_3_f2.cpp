// src/f4staging/f4blk_1400c0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400c3fb0
namespace f4m_1400c3fb0 {
struct Cmp6 {
    char unk00[0x58];
    float f0;
    float f1;
    float f2;
    float f3;
    float f4;
    float f5;
};

bool FUN_1400c3fb0(const Cmp6* a, const Cmp6* b)
{
    return a->f0 != b->f0 || a->f1 != b->f1 || a->f2 != b->f2
        || a->f3 != b->f3 || a->f4 != b->f4 || a->f5 != b->f5;
}
}   // namespace f4m_1400c3fb0

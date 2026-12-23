// src/f4staging/f4blk_1400c0000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400c8380
namespace f4m_1400c8380 {
struct S {
    char pad00[0x18];
    uint64_t unk18;
    float f20, f24, f28;
};

bool FUN_1400c8380(S* p, S* q)
{
    return q->unk18 != p->unk18
        || q->f20 != p->f20
        || q->f24 != p->f24
        || q->f28 != p->f28;
}
}   // namespace f4m_1400c8380

// src/f4staging/f4blk_140050000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140052fc0
namespace f4m_140052fc0 {
extern float DAT_142c48d68;
extern void FUN_1400531b0(void*, void*, float, float, uint64_t);

struct S {
    char pad[0x30];
    void* f30;
    float f38;
};

void FUN_140052fc0(S* self, void* p)
{
    if (!p)
        return;
    float f = DAT_142c48d68;
    if (!self->f30 && f <= self->f38)
        return;
    FUN_1400531b0(p, self->f30, self->f38, f, 0);
}
}   // namespace f4m_140052fc0

// src/f4staging/f4blk_141140000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141142710
namespace f4m_141142710 {
extern "C" uint32_t FUN_1409b91c0(void* a, void* b);

struct Pair_141142710 {
    void* unk00;
    float unk08;
};

extern "C" uint32_t FUN_141142710(Pair_141142710* self, Pair_141142710* other)
{
    float* selfVal = &self->unk08;
    float* otherVal = &other->unk08;
    bool less = *selfVal < *otherVal;
    float* chosen = less ? otherVal : selfVal;
    self->unk08 = *chosen;
    uint32_t result = FUN_1409b91c0(self->unk00, other->unk00);
    return result | (uint32_t)less;
}
}   // namespace f4m_141142710

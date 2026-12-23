// src/f4staging/f4blk_141040000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14104b040
namespace f4m_14104b040 {
extern "C" float DAT_143722b08;

struct VTable_14104b040 {
    uint64_t unk_field_1[7];
    float (*func38)(void*);
};

struct Obj_14104b040 {
    VTable_14104b040* vtable;
};

struct Self_14104b040 {
    uint64_t unk_field_2[59];
    float unk1d8;
};

extern "C" float FUN_14104b040(Self_14104b040* self, Obj_14104b040* obj)
{
    float result = obj->vtable->func38(obj);
    float limit = DAT_143722b08;
    if (result < limit) {
        limit = result;
    }
    float scaled = result * self->unk1d8;
    if (scaled > limit) {
        return scaled;
    }
    return limit;
}
}   // namespace f4m_14104b040

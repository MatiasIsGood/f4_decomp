// src/f4staging/f4blk_142350000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14235b4b0
namespace f4m_14235b4b0 {
extern "C" int FUN_142357b40(void* self, void* a, void* b, void* c);
extern "C" void FUN_14235a8e0(void* self, void* a, void* b, void* c);

struct Cls_14235b4b0 {
    uint8_t unk00[0x218];
    void* fn218;
};

extern "C" void FUN_14235b4b0(Cls_14235b4b0* self, void* a, void* b, void* c)
{
    if (FUN_142357b40(self, a, b, c) == 0) {
        self->fn218 = reinterpret_cast<void*>(&FUN_14235a8e0);
        FUN_14235a8e0(self, a, b, c);
    }
}
}   // namespace f4m_14235b4b0

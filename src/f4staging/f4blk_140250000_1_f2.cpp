// src/f4staging/f4blk_140250000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140251230
namespace f4m_140251230 {
extern "C" void* FUN_14063baf0(void* self, uint32_t id);
extern "C" float FUN_140205540(void* self);
extern "C" void FUN_14165d110(void* self, void* arg);

struct Cls_140251230 {
    uint8_t unk00[0x90];
    void* ptr90;
    void* ptr98;
};

struct Arg_140251230 {
    uint8_t unk00[0x40];
    uint32_t id40;
};

extern "C" void FUN_140251230(Cls_140251230* self, Arg_140251230* arg)
{
    void* result = FUN_14063baf0(self->ptr98, arg->id40);
    if (result != nullptr && result != self->ptr90) {
        if (FUN_140205540(result) != 0.0f) {
            FUN_14165d110(self, arg);
        }
    }
}
}   // namespace f4m_140251230

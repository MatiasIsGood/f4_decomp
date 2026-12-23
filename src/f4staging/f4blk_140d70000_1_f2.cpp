// src/f4staging/f4blk_140d70000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d71850
namespace f4m_140d71850 {
extern "C" void* FUN_14006b1f0(void* self);

struct Cls_140d71850 {
    uint8_t unk00[0x58];
    void* vtable58;
};

extern "C" bool FUN_140d71850(Cls_140d71850* self)
{
    void* obj = FUN_14006b1f0(self);
    void* vtable = self->vtable58;
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x280);
    float result = reinterpret_cast<float(*)(void*, void*)>(reinterpret_cast<void**>(vtable)[1])(&self->vtable58, arg);
    return result != 0.0f;
}
}   // namespace f4m_140d71850

// src/f4staging/f4blk_140630000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406388a0
namespace f4m_1406388a0 {
struct Target {
    void** vtbl;
};
void FUN_140638900(void* self, Target* target, void* field, void* output, void* value);
void* FUN_140d73a00(Target* target);
void FUN_1406388a0(void* self, Target* target, void* value)
{
    void* output[2];
    FUN_140638900(self, target, reinterpret_cast<char*>(target) + 0xd0, output, value);
    typedef void (__fastcall *Function)(Target*, void*, bool);
    reinterpret_cast<Function>(target->vtbl[202])(target, output, true);
    void* result = FUN_140d73a00(target);
    if (result)
        *reinterpret_cast<int*>(reinterpret_cast<char*>(FUN_140d73a00(target)) + 0x300) &= ~0x20;
}
}   // namespace f4m_1406388a0

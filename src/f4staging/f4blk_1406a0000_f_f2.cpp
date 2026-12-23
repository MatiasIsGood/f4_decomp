// src/f4staging/f4blk_1406a0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406af4c0
namespace f4m_1406af4c0 {
extern "C" float DAT_14371b438;

struct FUN_1406af4c0_Struct {
    uint8_t unk00[0x38];
    float val;
};

struct FUN_1406af4c0_Out {
    uint8_t unk00[0x2c];
    float val;
};

extern "C" void FUN_1406b02a0(FUN_1406af4c0_Struct* self, FUN_1406af4c0_Out* out);

extern "C" void FUN_1406af4c0(FUN_1406af4c0_Struct* self, FUN_1406af4c0_Out* out)
{
    float v = self->val;
    if (v == 0.0f) {
        v = DAT_14371b438;
    }
    out->val = v;
    FUN_1406b02a0((FUN_1406af4c0_Struct*)((uint8_t*)self + 0x20), out);
}
}   // namespace f4m_1406af4c0

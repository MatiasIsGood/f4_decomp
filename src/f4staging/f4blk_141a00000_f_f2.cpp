// src/f4staging/f4blk_141a00000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a0f6e0
namespace f4m_141a0f6e0 {
float FUN_141a53ce0(void* self, int index);
int FUN_141a51f60(void* self, int index);
void FUN_141a103e0(void* self, int index, const char* name);

float FUN_141a0f6e0(void* self, int index)
{
    float value = FUN_141a53ce0(self, index);
    if (value == 0.0f)
    {
        if (FUN_141a51f60(self, index) == 0)
            FUN_141a103e0(self, index, "number");
    }
    return value;
}
}   // namespace f4m_141a0f6e0

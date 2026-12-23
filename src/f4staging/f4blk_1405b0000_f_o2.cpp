// src/f4staging/f4blk_1405b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1405bfe90
namespace f4m_1405bfe90 {
struct TargetObject_1405bfe90 {
    uint8_t unk00[0x2d8];
    float** data_array;
};

extern "C" float FUN_1405bfe90(TargetObject_1405bfe90* self, uint32_t index)
{
    if (self->data_array != nullptr)
    {
        if (index != 5)
        {
            float* array = self->data_array[0];
            return array[index];
        }
    }

    return 0.0f;
}
}   // namespace f4m_1405bfe90

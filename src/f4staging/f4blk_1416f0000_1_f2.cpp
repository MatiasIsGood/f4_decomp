// src/f4staging/f4blk_1416f0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1416f1200
namespace f4m_1416f1200 {
struct FloatArray_1416f1200
{
    char pad00[8];
    float* data;            // 0x08
    char pad10[8];
    uint32_t size;          // 0x18

    uint32_t FUN_1416f1200(const float* value, uint32_t start);
};

uint32_t FloatArray_1416f1200::FUN_1416f1200(const float* value, uint32_t start)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = start; i < size && found == 0xffffffff; ++i)
    {
        if (data[i] == *value)
            found = i;
    }
    return found;
}
}   // namespace f4m_1416f1200

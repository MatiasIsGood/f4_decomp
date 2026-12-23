// src/f4staging/f4blk_141fc0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141fc7150
namespace f4m_141fc7150 {
struct Type_141fc0830
{
    Type_141fc0830(float x, float y, float z, float w);

    float v[4];
};

void FUN_141fc7150(Type_141fc0830* items, int count)
{
    for (int i = 0; i < count; ++i)
        new (&items[i]) Type_141fc0830(0.0f, 0.0f, 0.0f, 0.0f);
}
}   // namespace f4m_141fc7150

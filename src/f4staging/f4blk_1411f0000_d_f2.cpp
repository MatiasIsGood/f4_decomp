// src/f4staging/f4blk_1411f0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1411fd0f0
namespace f4m_1411fd0f0 {
float FUN_1410b6a90(void* a, void* b); // squared distance

// Reasoned: the distance between this object's position (0x08) and another's.
struct FUN_1411fd0f0_Object
{
    float FUN_1411fd0f0(const FUN_1411fd0f0_Object* other) const;

    uint64_t unk00;
    void*    position; // 0x08
};

float FUN_1411fd0f0_Object::FUN_1411fd0f0(const FUN_1411fd0f0_Object* other) const
{
    return sqrtf(FUN_1410b6a90(position, other->position));
}
}   // namespace f4m_1411fd0f0

// src/f4staging/f4blk_140490000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x14049bba0
namespace f4m_14049bba0 {
struct Object
{
    float x;
    float y;
    float z;
    float radius;
    void* target;
};

struct Other
{
    uint8_t unknown000[0xd0];
    __m128 position;
};

bool FUN_14049bba0(Object* object, Other* other)
{
    __m128 objectPosition;
    objectPosition.m128_f32[0] = object->x;
    objectPosition.m128_f32[1] = object->y;
    objectPosition.m128_f32[2] = object->z;
    __m128 difference = _mm_sub_ps(other->position, objectPosition);
    float distanceSquared = difference.m128_f32[0] * difference.m128_f32[0] +
                            difference.m128_f32[1] * difference.m128_f32[1] +
                            difference.m128_f32[2] * difference.m128_f32[2];
    if (distanceSquared < object->radius)
    {
        object->radius = distanceSquared;
        object->target = other;
    }
    return true;
}
}   // namespace f4m_14049bba0

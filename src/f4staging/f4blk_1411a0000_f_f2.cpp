// src/f4staging/f4blk_1411a0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <math.h>
#include <intrin.h>

// @f4 0x1411afeb0
namespace f4m_1411afeb0 {
struct Inner
{
    uint8_t unknown000[0x1c];
    float unknown01c;
};

struct Object
{
    uint8_t unknown000[8];
    Inner* unknown008;
    uint8_t unknown010[0x18];
    float unknown028;
    float unknown02c;
    float unknown030;
    uint8_t unknown034[4];
    float unknown038;
};

struct Source
{
    uint8_t unknown000[0x10];
    float unknown010;
    float unknown014;
    float unknown018;
};

extern "C" __m128 DAT_142c49190;

float FUN_1411afeb0(Object* object, Source* source)
{
    float dy = source->unknown014 - object->unknown02c;
    float dz = source->unknown018 - object->unknown030;
    float dx = source->unknown010 - object->unknown028;
    float distSq = dx * dx + dy * dy + dz * dz;
    float limit = object->unknown038;
    float threshold = object->unknown008->unknown01c;
    if (threshold <= limit)
        threshold = limit;
    if (distSq < 0.0f)
        return _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(sqrtf(distSq)), DAT_142c49190));
    if (distSq > threshold * threshold)
        return sqrtf(distSq) - threshold;
    return 0.0f;
}
}   // namespace f4m_1411afeb0

// @f4 0x1411aff30
namespace f4m_1411aff30 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Target
{
    uint8_t unknown000[0x30];
    float x;
    float y;
    float z;
};

struct Source
{
    uint8_t unknown000[0x10];
    float x;
    float y;
    float z;
};

float FUN_1411aff30(Target* target, Source* source)
{
    if (target->x == DAT_145c08da0 && target->y == DAT_145c08da4 && target->z == DAT_145c08da8)
        return 0.0f;
    float deltaX = source->x - target->x;
    float deltaY = source->y - target->y;
    float deltaZ = source->z - target->z;
    return sqrtf(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
}
}   // namespace f4m_1411aff30

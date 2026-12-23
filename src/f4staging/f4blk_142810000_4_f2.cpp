// src/f4staging/f4blk_142810000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1428140d0
namespace f4m_1428140d0 {
struct Float4_1428140d0
{
    float x;
    float y;
    float z;
    float w;
};

extern uint8_t DAT_145c0a280;
extern __m128 DAT_142c4a520;

class Light_1428140d0
{
public:
    virtual void unk00();
    virtual void unk01();
    virtual void* unk02();

    uint8_t unk08[0x98];
    Float4_1428140d0 center;
    uint8_t unkb0[0x88];
    float radius;
};

static inline bool DistanceWithin_1428140d0(const Float4_1428140d0* bound, const Float4_1428140d0* offset, float radius, Light_1428140d0* light)
{
    __m128 constant = DAT_142c4a520;
    __m128 center = _mm_load_ps(&light->center.x);
    __m128 delta = _mm_sub_ps(center, _mm_load_ps(&bound->x));
    delta = _mm_sub_ps(delta, _mm_load_ps(&offset->x));
    __m128 squared = _mm_mul_ps(delta, delta);
    __m128 temp = _mm_shuffle_ps(squared, squared, 0x66);
    squared = _mm_add_ss(squared, temp);
    temp = _mm_shuffle_ps(temp, temp, 0x55);
    squared = _mm_add_ss(squared, temp);
    squared = _mm_shuffle_ps(squared, squared, 0x00);
    __m128 root = _mm_sqrt_ps(squared);
    __m128 different = _mm_cmpneq_ps(constant, root);
    __m128 distance = _mm_and_ps(different, root);
    float d = _mm_cvtss_f32(distance) - radius;
    return d < light->radius;
}

// src: PC_PDB_2019 0x1428140d0
bool FUN_1428140d0(const Float4_1428140d0* aBoundCenter, float aBoundRadius, const Float4_1428140d0* aLightingOffset, Light_1428140d0* apLight)
{
    bool equal = apLight->unk02() == &DAT_145c0a280;
    if (!equal)
        equal = DistanceWithin_1428140d0(aBoundCenter, aLightingOffset, aBoundRadius, apLight);
    return equal;
}
}   // namespace f4m_1428140d0

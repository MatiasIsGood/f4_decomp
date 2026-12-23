// src/f4staging/f4blk_140dd0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>

// @f4 0x140dd1830
namespace f4m_140dd1830 {
extern const float DAT_1437925d0;
extern const float DAT_142c49dd8;
extern const float DAT_142c49ddc;
extern const float DAT_142c54430;
extern const float DAT_142c48f30;
extern const float DAT_145ac670c;
extern const float DAT_145ac66e4;

extern "C" float fmodf(float value, float divisor);

struct Entry_140dd1830
{
    float angle;                     
    uint32_t unk04;                  
};

struct Array_140dd1830
{
    Entry_140dd1830* entries;        
    uint64_t unk08;                  
    uint32_t count;                  
};


uint32_t FUN_140dd1830(Array_140dd1830* array, const float* target, uint32_t first)
{
    uint32_t best = (uint32_t)-1;
    uint32_t count = array->count;

    if (first < count)
    {
        const float period = DAT_1437925d0;
        const float pi = DAT_142c49dd8;
        const float negPi = DAT_142c49ddc;
        const float twoPi = DAT_142c54430;
        const float zero = 0.0f;
        const float sentinel = DAT_145ac670c;
        const float tolerance = DAT_145ac66e4;

        for (uint32_t index = first; index < count; ++index)
        {
            if (best != (uint32_t)-1)
                break;

            float reference = *target;
            float value = array->entries[index].angle;
            float wrapped;

            wrapped = value;

            if (reference == sentinel)
            {
                if (period >= zero)
                {
                    if (value > period)
                        wrapped = fmodf(value, period);
                    else if (value >= zero)
                        wrapped = value;
                    else
                        wrapped = fmodf(value, period) + period;
                }
            }
            else
            {
                if (value > pi)
                    wrapped = fmodf(value - negPi, twoPi) - pi;
                else if (value >= negPi)
                    wrapped = value;
                else
                    wrapped = fmodf(value - negPi, twoPi) + pi;
            }

            float difference = wrapped - reference;
            float magnitude = fabs(difference);
            if (tolerance > magnitude)
                best = index;
        }
    }

    return best;
}
}   // namespace f4m_140dd1830

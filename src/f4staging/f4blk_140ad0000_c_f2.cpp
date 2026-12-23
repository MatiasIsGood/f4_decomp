// src/f4staging/f4blk_140ad0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140adc170
namespace f4m_140adc170 {
struct Closure140adc0e0
{
    float operator()() const;
};

struct CachedPercentFloat
{
    float value;
    uint8_t initialized;
    uint8_t pad05[3];
    Closure140adc0e0 evaluator;

    float Get()
    {
        if (!initialized)
        {
            value = evaluator();
            if (!initialized)
                initialized = 1;
        }
        return value;
    }
};

// src: PC_PDB_2019 0x140adc170 (<lambda_41816e3cf5b4b1ecf322eecf32d58851>::operator())
struct ClampedPercentLambda
{
    CachedPercentFloat* cachedValue;

    float operator()() const;
};

// src: PC_PDB_2019 0x140adc170
float ClampedPercentLambda::operator()() const
{
    if (0.0f == cachedValue->Get())
        return 0.0f;
    float result = cachedValue->Get() * 100.0f;
    if (result > 100.0f)
        return 100.0f;
    return result >= 1.0f ? result : 1.0f;
}
}   // namespace f4m_140adc170

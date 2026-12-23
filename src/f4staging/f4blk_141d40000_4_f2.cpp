// src/f4staging/f4blk_141d40000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <math.h>
#include <algorithm>

// @f4 0x141d44bb0
namespace f4m_141d44bb0 {
extern "C" const float DAT_142e39a70[257];

// src: PC_PDB_2019 0x141d44bb0
namespace DirectX
{
__m128 _TableEncodeGamma22(const __m128& v)
{
    float f[4];
    _mm_storeu_ps(f, v);

    for (int i = 0; i < 4; ++i)
    {
        float x = sqrtf(f[i]) * 254.0f;
        unsigned int tmp = static_cast<unsigned int>(x);
        unsigned int i2 = std::min(tmp, 254u);
        f[i] = DAT_142e39a70[i2] + (DAT_142e39a70[i2 + 1] - DAT_142e39a70[i2]) * (x - static_cast<float>(i2));
    }

    return _mm_loadu_ps(f);
}
}
}   // namespace f4m_141d44bb0

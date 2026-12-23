// src/f4staging/f4blk_141690000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14169dcb0
namespace f4m_14169dcb0 {
struct hkMatrix3f
{
    float m_col[3][4];
};

struct JacobiRotation
{
    float c;
    float s;
    int p;
    int q;
};

static inline float hkSqrt(float x)
{
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&x)));
}

extern const __m128 DAT_142db9e80;

static inline float hkSqrtInverse(float x)
{
    return _mm_cvtss_f32(_mm_div_ss(DAT_142db9e80, _mm_sqrt_ss(_mm_load_ss(&x))));
}

// src: PC_PDB_2019 0x14169dcb0
void _constructSchurMatrix(const hkMatrix3f& M, int p, int q, JacobiRotation& S)
{
    S.q = q;
    S.p = p;

    float off = M.m_col[q][p];
    if (off != 0.0f)
    {
        float tau = (M.m_col[q][q] - M.m_col[p][p]) / (2.0f * off);
        float root = hkSqrt(1.0f + tau * tau);
        float t;
        if (tau >= 0.0f)
        {
            t = 1.0f / (tau + root);
        }
        else
        {
            t = 1.0f / (tau - root);
        }
        float c = hkSqrtInverse(1.0f + t * t);
        S.c = c;
        S.s = c * t;
    }
    else
    {
        S.c = 1.0f;
        S.s = 0.0f;
    }
}
}   // namespace f4m_14169dcb0

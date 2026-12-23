// src/f4staging/f4blk_141ab0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ab3590
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ab3590 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141ab3590
extern const __m128d DAT_142dba0c0;

struct Schur_141ab3590
{
    hkDouble64 m_c;
    hkDouble64 m_s;
    int m_p;
    int m_q;
};

__forceinline hkDouble64 invSqrt_141ab3590(hkDouble64 r)
{
    const __m128d s = _mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&r));
    return _mm_cvtsd_f64(_mm_div_sd(DAT_142dba0c0, s));
}

void FUN_141ab3590(const hkMatrix3d& M, int p, int q, Schur_141ab3590* S)
{
    S->m_p = p;
    S->m_q = q;

    const hkDouble64 a = M(p, q);
    if (a != 0.0)
    {
        const hkDouble64 t = (M(q, q) - M(p, p)) / (a * 2.0);
        const hkDouble64 h = hkMath::sqrt(t * t + 1.0);
        const hkDouble64 tau = (t >= 0.0) ? (1.0 / (h + t)) : (1.0 / (t - h));
        const hkDouble64 c = invSqrt_141ab3590(tau * tau + 1.0);
        S->m_c = c;
        S->m_s = c * tau;
    }
    else
    {
        S->m_c = 1.0;
        S->m_s = 0.0;
    }
}
}   // namespace f4m_141ab3590
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

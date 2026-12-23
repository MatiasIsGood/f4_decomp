// src/f4staging/f4blk_141e10000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141e17080
namespace f4m_141e17080 {
extern const __m128 DAT_142e9a7e0;
extern const float DAT_142c9bdc0;

struct hkVector4f
{
    __m128 m_quad;
};

class bhkQuadOrientationController
{
public:
    virtual void v0();
    char unk08[8];
    hkVector4f SupportQueryPosA_WS[4];
    hkVector4f SupportQueryPosA_BS[4];
    hkVector4f SupportHeight[4];
    unsigned int SupportHeightCount[4];
    void FUN_141e17080(unsigned int aiIndex, const hkVector4f& arvContactPoint);
};

void bhkQuadOrientationController::FUN_141e17080(unsigned int aiIndex, const hkVector4f& arvContactPoint)
{
    __m128 cur = SupportHeight[aiIndex].m_quad;
    __m128 a = _mm_and_ps(DAT_142e9a7e0, cur);
    a = _mm_or_ps(a, _mm_shuffle_ps(a, a, 0x4e));
    a = _mm_or_ps(a, _mm_shuffle_ps(a, a, 0xb1));
    __m128 nv;
    if (_mm_cvtss_f32(a) != DAT_142c9bdc0)
        nv = _mm_add_ps(arvContactPoint.m_quad, cur);
    else
        nv = arvContactPoint.m_quad;
    SupportHeight[aiIndex].m_quad = nv;
    ++SupportHeightCount[aiIndex];
}
}   // namespace f4m_141e17080

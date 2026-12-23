// src/f4staging/f4blk_1428f0000_f_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1428ffdf0
namespace f4m_1428ffdf0 {
// Target: FUN_1428ffdf0 (151 bytes)

struct Vec4 {
    __m128 m_quad;
    void setSelect(const __m128& mask, const Vec4& t, const Vec4& f)
    {
        m_quad = _mm_or_ps(_mm_and_ps(mask, t.m_quad), _mm_andnot_ps(mask, f.m_quad));
    }
    __m128 dot4(const Vec4& o) const
    {
        const __m128 x2 = _mm_mul_ps(m_quad, o.m_quad);
        const __m128 sum0 = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0)));
        const __m128 sum1 = _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2));
        const __m128 sum2 = _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(3, 3, 3, 3));
        return _mm_add_ps(_mm_add_ps(sum0, sum1), sum2);
    }
};

struct Obj {
    char pad0[0x20];
    Vec4 row0;
    Vec4 row1;
    char pad1[0x340 - 0x40];
    __m128 mask;
};

struct __declspec(align(16)) V2 { float x, y; };

float FUN_1428ffdf0(Obj* self, const Vec4& a, const Vec4& b)
{
    Vec4 v;
    v.setSelect(self->mask, b, a);
    V2 r = { 0.0f, 0.0f };
    _mm_store_ps(&r.x, _mm_unpacklo_ps(self->row0.dot4(v), self->row1.dot4(v)));
    if (r.x <= 0.0f) return 0.0f;
    return r.x / r.y;
}
}   // namespace f4m_1428ffdf0

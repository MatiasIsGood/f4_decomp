// src/f4staging/f4blk_141890000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1418904c0
namespace f4m_1418904c0 {
// src: PC_PDB_2019 0x1418904c0

extern const __m128 DAT_143828470;

struct hkVector4f {
    __m128 m_quad;

    void set(float x, float y, float z, float w = 0.0f) {
        m_quad = _mm_setr_ps(x, y, z, w);
    }
    void setSub(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_sub_ps(a.m_quad, b.m_quad);
    }
    __m128 getW() const {
        return _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(3, 3, 3, 3));
    }
    void setNeg4(const hkVector4f& v) {
        __m128i s = _mm_setzero_si128();
        s = _mm_insert_epi16(s, 0x8000, 1);
        s = _mm_shuffle_epi32(s, 0);
        m_quad = _mm_xor_ps(v.m_quad, _mm_castsi128_ps(s));
    }
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    void setCols(const hkVector4f& c0, const hkVector4f& c1, const hkVector4f& c2) {
        m_col0.m_quad = c0.m_quad;
        m_col1.m_quad = c1.m_quad;
        m_col2.m_quad = c2.m_quad;
    }
    void setInverse(const hkMatrix3f& m);
    void multiplyVector(const hkVector4f& v, hkVector4f& out) const {
        __m128 x = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 y = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 z = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_quad = _mm_add_ps(
            _mm_add_ps(_mm_mul_ps(y, m_col1.m_quad), _mm_mul_ps(x, m_col0.m_quad)),
            _mm_mul_ps(z, m_col2.m_quad));
    }
};

// src: PC_PDB_2019 0x1418904c0
void projectPointOntoThreePlanes(
    const hkVector4f& x,
    const hkVector4f& plane1,
    const hkVector4f& plane2,
    const hkVector4f& plane3,
    hkVector4f& lambdas,
    hkVector4f* __restrict intersectingPointOut)
{
    hkMatrix3f m;
    m.setCols(plane1, plane2, plane3);
    hkMatrix3f mInv;
    mInv.setInverse(m);

    __m128 w0 = plane1.getW();
    __m128 w1 = plane2.getW();
    __m128 w2 = plane3.getW();
    __m128 w01 = _mm_unpacklo_ps(w0, w1);
    __m128 w23 = _mm_unpacklo_ps(w2, DAT_143828470);
    hkVector4f rhs;
    rhs.m_quad = _mm_movelh_ps(w01, w23);
    rhs.setNeg4(rhs);

    hkVector4f intersectingPoint;
    mInv.multiplyVector(rhs, intersectingPoint);

    hkVector4f diff;
    diff.setSub(x, intersectingPoint);
    mInv.multiplyVector(diff, lambdas);
    intersectingPointOut->m_quad = intersectingPoint.m_quad;
}
}   // namespace f4m_1418904c0

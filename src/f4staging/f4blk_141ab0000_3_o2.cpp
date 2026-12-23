// src/f4staging/f4blk_141ab0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ab3470
namespace f4m_141ab3470 {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

struct hkVector4d
{
    __declspec(align(32)) hkQuadDouble64 m_quad;
};

struct hkMatrix3d
{
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;

    void FUN_141ab3470(const hkMatrix3d& aTb, const hkMatrix3d& bTc);  // src: PC_PDB_2019 0x141ab3470
};

void hkMatrix3d::FUN_141ab3470(const hkMatrix3d& aTb, const hkMatrix3d& bTc)
{
    const hkVector4d c0 = aTb.m_col0;
    const hkVector4d c1 = aTb.m_col1;
    const hkVector4d c2 = aTb.m_col2;

    for (int i = 2; i >= 0; --i)
    {
        const hkVector4d& b = (&bTc.m_col0)[i];
        hkVector4d& out = (&m_col0)[i];
        const __m128d b0 = _mm_unpacklo_pd(b.m_quad.xy, b.m_quad.xy);
        const __m128d b1 = _mm_unpackhi_pd(b.m_quad.xy, b.m_quad.xy);
        const __m128d b2 = _mm_unpacklo_pd(b.m_quad.zw, b.m_quad.zw);

        {
            const __m128d r0 = _mm_mul_pd(c0.m_quad.xy, b0);
            const __m128d r1 = _mm_mul_pd(c1.m_quad.xy, b1);
            const __m128d r2 = _mm_mul_pd(c2.m_quad.xy, b2);
            out.m_quad.xy = _mm_add_pd(_mm_add_pd(r0, r1), r2);
        }
        {
            const __m128d r0 = _mm_mul_pd(c0.m_quad.zw, b0);
            const __m128d r1 = _mm_mul_pd(c1.m_quad.zw, b1);
            const __m128d r2 = _mm_mul_pd(c2.m_quad.zw, b2);
            out.m_quad.zw = _mm_add_pd(_mm_add_pd(r0, r1), r2);
        }
    }
}
}   // namespace f4m_141ab3470

// @f4 0x141ab36e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ab36e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141ab36e0
extern const __m128d DAT_142dba0c0;

struct Schur_141ab36e0
{
    hkDouble64 m_c;
    hkDouble64 m_s;
    int m_p;
    int m_q;
};

__forceinline hkDouble64 invSqrt_141ab36e0(hkDouble64 r)
{
    const __m128d s = _mm_sqrt_sd(_mm_setzero_pd(), _mm_load_sd(&r));
    return _mm_cvtsd_f64(_mm_div_sd(DAT_142dba0c0, s));
}

void FUN_141ab36e0(const hkMatrix3d& M, int p, int q, Schur_141ab36e0* S)
{
    S->m_p = p;
    S->m_q = q;

    const hkDouble64 a = M(p, q);
    const hkDouble64 t = (M(q, q) - M(p, p)) / (a * 2.0);
    const hkDouble64 h = hkMath::sqrt(t * t + 1.0);
    const hkDouble64 tau = (t >= 0.0) ? (1.0 / (h + t)) : (1.0 / (t - h));
    const hkDouble64 c = invSqrt_141ab36e0(tau * tau + 1.0);
    S->m_c = c;
    S->m_s = c * tau;
}
}   // namespace f4m_141ab36e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ab3800
namespace f4m_141ab3800 {
// src: PC_PDB_2019 0x141ab3800
class hkSimdDouble64
{
public:
    hkSimdDouble64() {}
    hkSimdDouble64(__m128d v) : m_real(v) {}
    hkSimdDouble64 operator+(const hkSimdDouble64& r) const { return hkSimdDouble64(_mm_add_pd(m_real, r.m_real)); }
    __m128d m_real;
};

class hkSimdDouble64;
class hkVector4d
{
public:
    __m128d xy;
    __m128d zw;
    hkSimdDouble64 lengthSquared3() const
    {
        __m128d xy2 = _mm_mul_pd(xy, xy);
        __m128d zw2 = _mm_mul_pd(zw, zw);
        __m128d s = _mm_add_pd(_mm_unpacklo_pd(xy2, xy2), _mm_unpackhi_pd(xy2, xy2));
        return hkSimdDouble64(_mm_add_pd(s, _mm_unpacklo_pd(zw2, zw2)));
    }
};

class hkMatrix3d
{
public:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

hkSimdDouble64 FUN_141ab3800(const hkMatrix3d& m)
{
    return m.m_col0.lengthSquared3() + m.m_col1.lengthSquared3() + m.m_col2.lengthSquared3();
}
}   // namespace f4m_141ab3800

// @f4 0x141ab3df0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ab3df0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141ab3df0
void FUN_141ab3df0(const hkMatrix3d& mtxA, const hkRotationd& mtxB, hkMatrix3d& mtxOut)
{
    hkMatrix3d invB;
    invB._setTranspose(mtxB);

    hkMatrix3d ret;
    for (int i = 2; i >= 0; --i)
    {
        ret.getColumn(i)._setRotatedDir(mtxA, invB.getColumn(i));
    }

    mtxOut = ret;
}
}   // namespace f4m_141ab3df0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ab3f90
namespace f4m_141ab3f90 {
template<class T> class hkMatrix3UtilImpl {
public:
    typedef typename hkRealTypes<T>::Matrix3 Matrix;
    static void _computeTransposeMul(const Matrix&, const Matrix&, Matrix&);
};

// src: PC_PDB_2019 0x141ab3f90
template<> void hkMatrix3UtilImpl<double>::_computeTransposeMul(const hkMatrix3d& a, const hkMatrix3d& b, hkMatrix3d& aTb) {
    hkVector4d c0, c1, c2;
    hkVector4dUtil::dot3_3vs3(a.getColumn<0>(), b.getColumn<0>(), a.getColumn<1>(), b.getColumn<0>(), a.getColumn<2>(), b.getColumn<0>(), c0);
    hkVector4dUtil::dot3_3vs3(a.getColumn<0>(), b.getColumn<1>(), a.getColumn<1>(), b.getColumn<1>(), a.getColumn<2>(), b.getColumn<1>(), c1);
    hkVector4dUtil::dot3_3vs3(a.getColumn<0>(), b.getColumn<2>(), a.getColumn<1>(), b.getColumn<2>(), a.getColumn<2>(), b.getColumn<2>(), c2);
    aTb.setCols(c0,c1,c2);
}
}   // namespace f4m_141ab3f90

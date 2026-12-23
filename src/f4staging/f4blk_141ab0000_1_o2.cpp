// src/f4staging/f4blk_141ab0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ab1590
namespace f4m_141ab1590 {
// src: PC_PDB_2019 0x141ab1590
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
    hkSimdDouble64 frobeniusNormSqr() const;
};

hkSimdDouble64 hkMatrix3d::frobeniusNormSqr() const
{
    return m_col1.lengthSquared3() + m_col0.lengthSquared3() + m_col2.lengthSquared3();
}
}   // namespace f4m_141ab1590

// @f4 0x141ab1640
namespace f4m_141ab1640 {
// src: PC_PDB_2019 0x141ab1640
void transpose(hkMatrix3d* self)
{
    __m128d firstPair;
    __m128d secondPair;
    const __m128d zero = _mm_setzero_pd();
    firstPair = self->getColumn<1>().m_quad.xy;
    self->getColumn<1>().m_quad.xy = _mm_unpackhi_pd(self->getColumn<0>().m_quad.xy, self->getColumn<1>().m_quad.xy);
    self->getColumn<0>().m_quad.xy = _mm_unpacklo_pd(self->getColumn<0>().m_quad.xy, firstPair);
    self->getColumn<2>().m_quad.zw = _mm_unpacklo_pd(self->getColumn<2>().m_quad.zw, zero);
    firstPair = self->getColumn<0>().m_quad.zw;
    secondPair = self->getColumn<1>().m_quad.zw;
    self->getColumn<0>().m_quad.zw = _mm_unpacklo_pd(self->getColumn<2>().m_quad.xy, zero);
    self->getColumn<1>().m_quad.zw = _mm_unpackhi_pd(self->getColumn<2>().m_quad.xy, zero);
    self->getColumn<2>().m_quad.xy = _mm_unpacklo_pd(firstPair, secondPair);
}
}   // namespace f4m_141ab1640

// @f4 0x141ab1730
namespace f4m_141ab1730 {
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

    void setMul(const hkMatrix3d& aTb, const hkMatrix3d& bTc);  // src: PC_PDB_2019 0x141ab1730
};

void hkMatrix3d::setMul(const hkMatrix3d& aTb, const hkMatrix3d& bTc)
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
}   // namespace f4m_141ab1730

// @f4 0x141ab1e00
namespace f4m_141ab1e00 {
struct __declspec(align(32)) AlignedState_141ab1e00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

void FUN_141ab1840(AlignedState_141ab1e00* state, void* first, void* second);
void FUN_141ab1730(void* first, void* second, AlignedState_141ab1e00* state);

void FUN_141ab1e00(void* first, void* second)
{
    AlignedState_141ab1e00 state;
    FUN_141ab1840(&state, first, second);
    FUN_141ab1730(first, second, &state);
}
}   // namespace f4m_141ab1e00

// @f4 0x141ab1f20
namespace f4m_141ab1f20 {
struct __declspec(align(32)) hkQuadDouble64
{
	__m128d xy;
	__m128d zw;
};

class hkVector4d
{
public:
	hkQuadDouble64 m_quad;
};

class hkMatrix3d
{
public:
	void setMul(const hkMatrix3d& a, const hkMatrix3d& b);
	void mul(const hkMatrix3d& a);

	hkVector4d m_col0;
	hkVector4d m_col1;
	hkVector4d m_col2;
};

// src: PC_PDB_2019 0x141ab1f20
void hkMatrix3d::mul(const hkMatrix3d& a)
{
	hkMatrix3d temp;
	temp.setMul(*this, a);
	*this = temp;
}
}   // namespace f4m_141ab1f20

// @f4 0x141ab1ff0
namespace f4m_141ab1ff0 {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    // True when x, y and z are not NaN.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkBool32 isOk3() const
    {
        return (_mm_movemask_pd(_mm_cmpord_pd(m_quad.xy, m_quad.xy)) == 3) && (_mm_movemask_pd(_mm_cmpord_pd(m_quad.zw, m_quad.zw)) & 1);
    }

    hkQuadDouble64 m_quad;
};

class hkMatrix3d
{
public:
    bool isOk() const;

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

// True when no element of the three columns is NaN.
// src: PC_PDB_2019 0x141ab1ff0
bool hkMatrix3d::isOk() const
{
    const bool col0Ok = m_col0.isOk3() != 0;
    const bool col1Ok = m_col1.isOk3() != 0;
    const bool col2Ok = m_col2.isOk3() != 0;
    return col0Ok && col1Ok && col2Ok;
}
}   // namespace f4m_141ab1ff0

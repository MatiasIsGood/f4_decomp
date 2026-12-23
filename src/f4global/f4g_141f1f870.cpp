#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>

extern __m128 DAT_142ea1b10;

struct hkSimdInt128 {
    __m128i value;
};

struct hkSimdInt256 {
    hkSimdInt128 m_hi;
    hkSimdInt128 m_lo;
};

struct hkVector4fComparison {
    __m128 m_mask;
};

extern "C" void FUN_141f1deb0(hkSimdInt256* obj);

template <int N>
class hkSimdInt;

template <>
class hkSimdInt<256> : public hkSimdInt256 {
public:
    void setFlipSign(hkSimdInt<256> const& a, hkVector4fComparison const& sign);
};

// src: PC_PDB_2019 0x141f1f870
void hkSimdInt<256>::setFlipSign(hkSimdInt<256> const& a, hkVector4fComparison const& sign)
{
    hkSimdInt256 vNeg;
    __m128i mask = _mm_castps_si128(DAT_142ea1b10);
    vNeg.m_hi.value = _mm_andnot_si128(a.m_hi.value, mask);
    vNeg.m_lo.value = _mm_andnot_si128(a.m_lo.value, mask);
    FUN_141f1deb0(&vNeg);
    __m128i s0 = _mm_castps_si128(sign.m_mask);
    __m128i t0 = s0;
    t0 = _mm_and_si128(t0, vNeg.m_hi.value);
    s0 = _mm_andnot_si128(s0, a.m_hi.value);
    t0 = _mm_or_si128(t0, s0);
    this->m_hi.value = t0;
    __m128i s1 = _mm_castps_si128(sign.m_mask);
    __m128i t1 = s1;
    s1 = _mm_andnot_si128(s1, a.m_lo.value);
    t1 = _mm_and_si128(t1, vNeg.m_lo.value);
    t1 = _mm_or_si128(t1, s1);
    this->m_lo.value = t1;
}

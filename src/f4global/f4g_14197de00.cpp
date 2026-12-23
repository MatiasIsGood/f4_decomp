#include "f4_common.h"
#include <xmmintrin.h>

class hkSimdFloat32 {
public:
    __m128 m_real;
};

class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    template <int I, int J>
    const hkSimdFloat32 getElement() const;
};

// src: PC_PDB_2019 0x14197de00
template <>
const hkSimdFloat32 hkMatrix4f::getElement<3, 0>() const {
    hkSimdFloat32 result;
    result.m_real = _mm_shuffle_ps(m_col0.m_quad, m_col0.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
    return result;
}

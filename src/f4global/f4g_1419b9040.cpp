#include "f4_common.h"
#include "hkPlanarPrelude.h"

extern const float DAT_142de8e10;
extern const __m128 DAT_142db9e90;
extern const __m128 DAT_142c68f30;

// src: PC_PDB_2019 0x1419b9040
hkSimdFloat32 hkVectorNf::normalize()
{
    hkSimdFloat32 len = length();
    if (_mm_cvtss_f32(len.m_real) > DAT_142de8e10)
    {
        hkSimdFloat32 invLen;
        __m128 estimate = _mm_rcp_ps(len.m_real);
        invLen.m_real = _mm_mul_ps(_mm_sub_ps(DAT_142db9e90, _mm_mul_ps(len.m_real, estimate)), estimate);
        mul(invLen);
    }
    else
    {
        int numVecs = (m_size + 3) >> 2;
        m_elements[0].m_quad = DAT_142c68f30;
        hkVector4f* end = m_elements + numVecs;
        for (hkVector4f* cur = m_elements + 1; cur < end; ++cur)
        {
            cur->m_quad = _mm_setzero_ps();
        }
    }
    return len;
}

// src/f4staging/f4blk_141bb0000_1_f2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141bb1e80
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141bb1e80 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: reasoned (the unit's zero point, a dynamically set global NiPoint3)
extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 NiBound (PDB class layout)
class NiBound {
public:
    void ComputeFromData(int iQuantity, const NiPoint3A* pkData);

    NiPoint3 m_kCenter;
    union {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// Q14: the vector helpers take const references; by-value helpers or bare intrinsics leave the count in the other spare register
// src: reasoned (lane-wise minimum)
static inline __m128 VecMin(const __m128& a, const __m128& b) { return _mm_min_ps(a, b); }
// src: reasoned (lane-wise maximum)
static inline __m128 VecMax(const __m128& a, const __m128& b) { return _mm_max_ps(a, b); }
// src: reasoned (lane-wise sum)
static inline __m128 VecAdd(const __m128& a, const __m128& b) { return _mm_add_ps(a, b); }
// src: reasoned (lane-wise difference)
static inline __m128 VecSub(const __m128& a, const __m128& b) { return _mm_sub_ps(a, b); }
// src: reasoned (lane-wise product)
static inline __m128 VecMul(const __m128& a, const __m128& b) { return _mm_mul_ps(a, b); }

// src: reasoned (squared length of the x, y and z lanes)
static inline __m128 VecLengthSqr3(const __m128& v)
{
    __m128 vDot = _mm_mul_ps(v, v);
    __m128 vTemp = _mm_shuffle_ps(vDot, vDot, 0x99);
    vDot = _mm_add_ss(vDot, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
    vDot = _mm_add_ss(vDot, vTemp);
    return _mm_shuffle_ps(vDot, vDot, 0);
}

// src: PC_PDB_2019 0x141bb1e80
void NiBound::ComputeFromData(int iQuantity, const NiPoint3A* pkData)
{
    if (iQuantity <= 0) {
        m_kCenter = DAT_145c08da0;
        m_fRadius = 0.0f;
        return;
    }

    __m128 vMin = _mm_load_ps(&pkData[0].x);   // src: reasoned
    __m128 vMax = vMin;   // src: reasoned
    for (int i = 1; i < iQuantity; i++) {   // src: reasoned
        vMin = VecMin(vMin, _mm_load_ps(&pkData[i].x));
        vMax = VecMax(vMax, _mm_load_ps(&pkData[i].x));
    }

    __m128 center = VecMul(VecAdd(vMax, vMin), _mm_set_ps1(0.5f));   // src: PC_PDB_2019 local

    float fMaxSqr = 0.0f;   // src: reasoned
    for (int i = 0; i < iQuantity; i++) {   // src: reasoned
        float fSqr = _mm_cvtss_f32(VecLengthSqr3(VecSub(_mm_load_ps(&pkData[i].x), center)));   // src: reasoned
        if (fSqr > fMaxSqr)
            fMaxSqr = fSqr;
    }

    m_kCenter.x = center.m128_f32[0];
    m_kCenter.y = center.m128_f32[1];
    m_kCenter.z = center.m128_f32[2];
    m_fRadius = sqrtf(fMaxSqr);
}
}   // namespace f4m_141bb1e80
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

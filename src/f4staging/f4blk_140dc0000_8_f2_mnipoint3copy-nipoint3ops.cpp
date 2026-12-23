// src/f4staging/f4blk_140dc0000_8_f2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>

// @f4 0x140dc82d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140dc82d0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


void FUN_14018a1b0(float* sine, float* cosine, float angle);

extern const __m128 DAT_142c5aed0;
extern const __m128 DAT_142c5af30;

namespace MovementUtils
{
    void ComputeRotationFromEulerAngles(float heading, float pitch, float roll, NiMatrix3& rotation);
}

namespace
{
    // src: PC_PDB_2019 0x140dc82d0
    void AdjustPosition(NiPoint3* __restrict apPosition, float afHeading, NiPoint3* __restrict apDelta, float aPitch)
    {
        NiMatrix3 rot;
        if (aPitch == 0.0f)
        {
            // Q14: Fill the perpendicular and vertical axes before the heading axis.
            float fSin;
            float fCos;
            FUN_14018a1b0(&fSin, &fCos, -afHeading);
            __m128 v = _mm_unpacklo_ps(_mm_set_ss(fCos), _mm_set_ss(fSin));
            _mm_store_ps(rot.m_pEntry[1].m_pt, _mm_mul_ps(DAT_142c5af30, _mm_shuffle_ps(v, v, _MM_SHUFFLE(3, 2, 0, 1))));
            _mm_store_ps(rot.m_pEntry[2].m_pt, DAT_142c5aed0);
            _mm_store_ps(rot.m_pEntry[0].m_pt, v);
        }
        else
            MovementUtils::ComputeRotationFromEulerAngles(afHeading, aPitch, 0.0f, rot);

        const NiPoint3 result = rot * *apDelta;
        *apDelta = result;
        *apPosition += *apDelta;
    }
}


}   // namespace f4m_140dc82d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

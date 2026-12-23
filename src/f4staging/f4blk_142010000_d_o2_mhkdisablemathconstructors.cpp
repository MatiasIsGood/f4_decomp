// src/f4staging/f4blk_142010000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201d770
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14201d770 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkaBlender
{
// src: PC_PDB_2019 0x14201d770
void mul(hkQuaternionf* __restrict dst, const hkQuaternionf* __restrict srcL, const hkQuaternionf* __restrict srcR, int n)
{
    for (int index = 0; index < n; ++index)
    {
        dst[index].setMul(srcL[index], srcR[index]);
    }
}
}
}   // namespace f4m_14201d770
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14201d820
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14201d820 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


namespace hkaBlender {
void mul(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201d820
void hkaBlender::mul(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i].setMul(srcL[i], srcR[i]);
}
}   // namespace f4m_14201d820
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201d9f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14201d9f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


namespace hkaBlender {
void mulInv(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201d9f0
void hkaBlender::mulInv(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i].setMulMulInverse(srcL[i], srcR[i]);
}
}   // namespace f4m_14201d9f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

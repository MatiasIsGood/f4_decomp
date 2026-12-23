// src/f4staging/f4blk_142010000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201d5b0
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14201d5b0 {
// src: PC_PDB_2019 0x14201d5b0
#define g_vectorfConstants DAT_143828450
#define g_vectordConstants DAT_1438287f0
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

namespace hkaBlender {

// src: PC_PDB_2019 0x14201d5b0
void mul(hkFloat32* __restrict dst, const hkFloat32* __restrict srcL, const hkFloat32* __restrict srcR, int n) {
    for (int i = 0; i < n; ++i) {
        dst[i] = srcL[i] * srcR[i];
    }
}

} // namespace hkaBlender
}   // namespace f4m_14201d5b0
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201dcd0
namespace f4m_14201dcd0 {
// src: PC_PDB_2019 0x14201dcd0
// hkaBlender::rotate(hkVector4f* dst, hkQuaternionf const* srcL, hkVector4f const* srcR, int n)
extern const hkQuadFloat32 DAT_143828570;

namespace hkaBlender {
void rotate(hkVector4f* __restrict dst, hkQuaternionf const* __restrict srcL, hkVector4f const* __restrict srcR, int n)
{
    for (int i = 0; i < n; ++i) {
        const hkQuaternionf& q = srcL[i];
        const hkVector4f& dir = srcR[i];
        const hkVector4f& imag = q.getImag();
        hkSimdFloat32 qreal = q.m_vec.getComponent<3>();
        hkSimdFloat32 q2minus1 = qreal * qreal - hkSimdFloat32::convert(DAT_143828570);
        hkVector4f ret; ret.setMul(dir, q2minus1);
        hkSimdFloat32 imagDotDir = imag.dot<3>(dir);
        ret.addMul(imag, imagDotDir);
        hkVector4f cross; cross.setCross(imag, dir);
        ret.addMul(cross, qreal);

        dst[i].setAdd(ret, ret);
    }
}
}
}   // namespace f4m_14201dcd0

// @f4 0x14201dd90
namespace f4m_14201dd90 {
// src: PC_PDB_2019 0x14201dd90

extern const __m128 DAT_143828570;

static __forceinline void rotateInvOne(hkVector4f& dst, const hkQuaternionf& quat, const hkVector4f& direction)
{
    hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    hkSimdFloat32 half;
    half.m_real = DAT_143828570;
    hkSimdFloat32 q2minus1 = qreal * qreal - half;

    hkVector4f ret;
    ret.setMul(direction, q2minus1);
    hkSimdFloat32 imagDotDir = quat.getImag().dot<3>(direction);
    ret.addMul(quat.getImag(), imagDotDir);

    hkVector4f imagCrossDir;
    imagCrossDir.setCross(direction, quat.getImag());
    ret.addMul(imagCrossDir, qreal);

    dst.setAdd(ret, ret);
}

namespace hkaBlender {
void rotateInv(hkVector4f* __restrict dst, const hkQuaternionf* __restrict srcL, const hkVector4f* __restrict srcR, int n)
{
    for (int i = 0; i < n; ++i)
    {
        rotateInvOne(dst[i], srcL[i], srcR[i]);
    }
}
}
}   // namespace f4m_14201dd90

// @f4 0x14201de50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14201de50 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


namespace hkaBlender {
void transform(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201de50
void hkaBlender::transform(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i]._setTransformedPos(srcL[i], srcR[i]);
}
}   // namespace f4m_14201de50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201df10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14201df10 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


namespace hkaBlender {
void transformInv(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201df10
void hkaBlender::transformInv(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i]._setTransformedInversePos(srcL[i], srcR[i]);
}
}   // namespace f4m_14201df10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

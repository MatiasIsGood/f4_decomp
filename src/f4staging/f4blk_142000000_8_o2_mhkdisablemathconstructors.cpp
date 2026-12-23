// src/f4staging/f4blk_142000000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142008bc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_142008bc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


namespace BSCustomUtils {
void GetVectorRotation(const hkQuaternionf &arQuat, const hkVector4f &arInVector, hkVector4f &arOutVector);
}

// src: PC_PDB_2019 0x142008bc0
void BSCustomUtils::GetVectorRotation(const hkQuaternionf &arQuat, const hkVector4f &arInVector, hkVector4f &arOutVector) {
    arOutVector.setRotatedDir(arQuat, arInVector);
    arOutVector.normalize<3>();
}
}   // namespace f4m_142008bc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142008d70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_142008d70 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


namespace BSCustomUtils {
float Lerp(float aStart, float aEnd, float aPct);
void Slerp(const hkQuaternionf &aQuat1C, const hkQuaternionf &aQuat2C, float aPct, hkQuaternionf &arResult);
}

// src: PC_PDB_2019 0x142008d70
void BSCustomUtils::Slerp(const hkQuaternionf &aQuat1C, const hkQuaternionf &aQuat2C, float aPct, hkQuaternionf &arResult) {
    arResult.m_vec(0) = Lerp(aQuat1C.m_vec(0), aQuat2C.m_vec(0), aPct);
    arResult.m_vec(1) = Lerp(aQuat1C.m_vec(1), aQuat2C.m_vec(1), aPct);
    arResult.m_vec(2) = Lerp(aQuat1C.m_vec(2), aQuat2C.m_vec(2), aPct);
    arResult.m_vec(3) = Lerp(aQuat1C.m_vec(3), aQuat2C.m_vec(3), aPct);
    arResult.normalize();
}
}   // namespace f4m_142008d70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

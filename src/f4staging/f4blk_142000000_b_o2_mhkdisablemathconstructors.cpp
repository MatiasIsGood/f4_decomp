// src/f4staging/f4blk_142000000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14200b560
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace f4m_14200b560 {
#define HK_DISABLE_MATH_CONSTRUCTORS
// src: Havok SDK constant names, with addresses from this build.
#define hkSse_signMask DAT_142db9e00
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatOne
#undef hkSse_piOver2
#undef hkSse_signMask

namespace
{

// src: PC_PDB_2019 0x14200b560
float GetFwdPlaneAngleToTarget(const hkVector4f& arBoneFwdMSC,
    const hkVector4f& arBoneUpMSC, const hkVector4f& arBoneSideMSC,
    const hkVector4f& arVecToTargetMSC)
{
    // Project the target direction onto the plane perpendicular to the bone's up axis.
    hkVector4f planarTarget;
    planarTarget.setSubMul(arVecToTargetMSC, arBoneUpMSC, arVecToTargetMSC.dot<3>(arBoneUpMSC));
    planarTarget.normalize<3>();

    float angle = hkMath::acos(arBoneFwdMSC.dot<3>(planarTarget).getReal());
    if (arBoneSideMSC.dot<3>(planarTarget).getReal() > 0.0f)
        angle = -angle;
    return angle;
}

}
}   // namespace f4m_14200b560
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")

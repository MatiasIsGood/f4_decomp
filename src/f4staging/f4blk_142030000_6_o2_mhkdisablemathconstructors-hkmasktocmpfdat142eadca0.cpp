// src/f4staging/f4blk_142030000_6_o2_mhkdisablemathconstructors-hkmasktocmpfdat142eadca0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142eadca0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int DAT_142eadca0[64]; }

// @f4 0x142036d00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
namespace f4m_142036d00 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142eadca0

#define hkSse_sinCoeff1 DAT_142db9db0
#define hkSse_sinCoeff2 DAT_142db9dc0
#define hkSse_DP2 DAT_142db9e60
#define hkSse_DP3 DAT_142db9e70
#define hkSse_signMask DAT_142db9e00
#define hkSse_cosCoeff2 DAT_142db9df0
#define hkSse_fourOverPi DAT_142db9e40
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_sinCoeff0 DAT_142db9da0
#define hkSse_cosCoeff0 DAT_142db9dd0
#define hkSse_DP1 DAT_142db9e50
#define hkSse_floatOne DAT_142db9e80
#define hkSse_intOne DAT_142db9ec0
#define hkSse_cosCoeff1 DAT_142db9de0
class hkaLookAtIkSolver : public hkReferencedObject {
public:
    static void cartesianFromSpherical(hkVector4f& sphericalInCartesianOut);
};
// src: PC_PDB_2019 0x142036d00
void hkaLookAtIkSolver::cartesianFromSpherical(hkVector4f& sphericalInCartesianOut) {
    hkVector4f angles; angles.setPermutation<hkVectorPermutation::YYZZ>(sphericalInCartesianOut);
    hkSimdFloat32 radius = sphericalInCartesianOut.getComponent<0>();
    hkVector4f sinCos; hkVector4Util::sinCos(angles, sinCos);
    hkSimdFloat32 horizontalRadius = sinCos.getComponent<3>() * radius;
    hkVector4f factors; factors.set(horizontalRadius, horizontalRadius, radius, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f direction; direction.setPermutation<hkVectorPermutation::YXZW>(sinCos);
    sphericalInCartesianOut.setMul(factors, direction);
}


}   // namespace f4m_142036d00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")

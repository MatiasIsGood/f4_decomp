// src/f4staging/f4blk_141e30000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e37f70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e37f70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const hkVector4f DAT_143828570;

struct hclDualQuaternion {
  hkQuaternionf m_nondualQuaternion;
  hkQuaternionf m_dualQuaternion;
};

// The three input columns form the rotation and the fourth holds the
// translation. src: PC_PDB_2019 0x141e37f70
void _convertTransformToDualQuaternion(
    const hkMatrix4f &boneTransform, hclDualQuaternion &dualQuaternion,
    const hkQuaternionf &firstBoneOrientation) {
  hkRotationf R;
  boneTransform.getCols(R.getColumn<0>(), R.getColumn<1>(), R.getColumn<2>(),
                        dualQuaternion.m_dualQuaternion.m_vec);
  dualQuaternion.m_nondualQuaternion.set(R);
  hkVector4f referenceOrientation;
  referenceOrientation.m_quad = _mm_load_ps(&firstBoneOrientation.m_vec(0));
  hkVector4f alignment;
  alignment.setDot<4>(referenceOrientation,
                      dualQuaternion.m_nondualQuaternion.m_vec);
  hkVector4f opposite;
  opposite.setNeg<4>(dualQuaternion.m_nondualQuaternion.m_vec);
  dualQuaternion.m_nondualQuaternion.m_vec.setSelect(
      alignment.lessZero(), opposite, dualQuaternion.m_nondualQuaternion.m_vec);
  dualQuaternion.m_dualQuaternion.m_vec.mul(DAT_143828570);
  dualQuaternion.m_dualQuaternion.m_vec.zeroComponent<3>();
  dualQuaternion.m_dualQuaternion.mul(dualQuaternion.m_nondualQuaternion);
}
}   // namespace f4m_141e37f70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

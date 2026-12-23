#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x142005790
void hkQTransformf::setMul(const hkTransformf &t1, const hkQTransformf &qt2) {
  hkQTransformf first;
  first.m_rotation.setAndNormalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>(
      t1.getRotation());
  first.m_translation = t1.getTranslation();
  _setMul(first, qt2);
}

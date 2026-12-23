#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#define HK_MASKTOCMP_F DAT_142ea18f0
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// src: PC_PDB_2019 0x141651fc0
template <>
hkBool32 hkVector4f::normalizeIfNotZero<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>() {
  const hkSimdFloat32 lengthSqrd = lengthSquared<3>();
  const hkVector4fComparison less0 = (-lengthSqrd).lessZero();
  hkVector4f normThis;
  normThis.setMul(*this, lengthSqrd.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>());
  setSelect(less0, normThis, *this);
  return less0.anyIsSet();
}

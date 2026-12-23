#include "f4_common.h"
#define hkSse_sinCoeff0 DAT_142db9da0
#define hkSse_sinCoeff1 DAT_142db9db0
#define hkSse_sinCoeff2 DAT_142db9dc0
#define hkSse_cosCoeff0 DAT_142db9dd0
#define hkSse_cosCoeff1 DAT_142db9de0
#define hkSse_cosCoeff2 DAT_142db9df0
#define hkSse_signMask DAT_142db9e00
#define hkSse_fourOverPi DAT_142db9e40
#define hkSse_DP1 DAT_142db9e50
#define hkSse_DP2 DAT_142db9e60
#define hkSse_DP3 DAT_142db9e70
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_intOne DAT_142db9ec0
#include "hkPlanarPrelude.h"
#include "havok_base.h"
// src: PC_PDB_2019 0x14169a0d0
void hkQuaternionf::setAxisAngle(hkVector4fParameter axis,hkSimdFloat32Parameter angle){
 hkSimdFloat32 halfAngle=angle*hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
 hkSimdFloat32 sine,cosine;
 hkVector4fUtil::sinCos(halfAngle,sine,cosine);
 hkVector4f imaginary; imaginary.setMul(axis,sine);
 m_vec.setXYZ_W(imaginary,cosine);
}



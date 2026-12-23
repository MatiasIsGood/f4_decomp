// src: PC_PDB_2019 0x142006570
#define g_vectorfConstants DAT_143828450
#define g_vectordConstants DAT_1438287f0
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#include "hkPlanarPrelude.h"
void hkQTransformf::setMulInverseMul(const hkQTransformf& qt1, const hkTransformf& t2) { hkQTransformf qt2; qt2.m_rotation.setAndNormalize(t2.getRotation()); qt2.m_translation = t2.getTranslation(); _setMulInverseMul(qt1, qt2); }

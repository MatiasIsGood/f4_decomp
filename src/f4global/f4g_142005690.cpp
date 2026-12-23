#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450
#include "hkPlanarPrelude.h"


// src: PC_PDB_2019 0x142005690
void hkQTransformf::setMul(const hkQTransformf& qt1, const hkQTransformf& qt2)
{
    _setMul(qt1, qt2);
}

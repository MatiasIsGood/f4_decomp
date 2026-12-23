#include <emmintrin.h>
#include <smmintrin.h>
#include <tmmintrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <intrin.h>

extern "C" const __m128 DAT_142c4b200;

namespace hkMath
{
	extern "C" __declspec(align(16)) const int DAT_142db9e90[4];
}

#undef _mm_set_ps1
#define _mm_set_ps1(x) (DAT_142c4b200)
#define hkSse_floatTwo DAT_142db9e90

#include "hkPlanarPrelude.h"

#undef hkSse_floatTwo
#undef _mm_set_ps1

// src: PC_PDB_2019 0x140026ef0
void FUN_140026ef0(hkQuadFloat32& self, hkVector4fParameter a)
{
	hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_HIGH>::apply(self, a);
}

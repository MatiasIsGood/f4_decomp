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
#undef _mm_set_ps1
#define _mm_set_ps1(x) (DAT_142c4b200)

#include "hkPlanarPrelude.h"

#undef _mm_set_ps1

// src: PC_PDB_2019 0x141fc0090
void FUN_141fc0090(hkSingleFloat32& self, hkSimdFloat32Parameter a)
{
	hkSimdReal_AdvancedInterface::unrollf_setReciprocal<HK_ACC_12_BIT, HK_DIV_SET_HIGH>::apply(self, a);
}

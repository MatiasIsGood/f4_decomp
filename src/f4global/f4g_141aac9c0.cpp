// src: Havok 2014 hkSseMathFuncs.inl hkMath::twoAcos (Common/Base/Math/Functions/Sse/hkSseMathFuncs.inl:2049-2055) -> twoAsin (same file); constants bound by #define to DAT_ addresses
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define hkSse_D_signMask DAT_142dba0d0
#define hkSse_doubleOne DAT_142dba0c0
#define hkSse_D_piOver2 DAT_142dba050
#define hkSse_D_piOver4 DAT_142dba060
#include "hkPlanarPrelude.h"

__m128d FUN_141aac9c0(const __m128d& xx)
{
	return hkMath::twoAcos(xx);
}

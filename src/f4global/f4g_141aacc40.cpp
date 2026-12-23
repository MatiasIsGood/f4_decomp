// src: Havok 2014 hkSseMathFuncs.inl hkMath::sin(hkDouble64) -> twoSin (Common/Base/Math/Functions/Sse/hkSseMathFuncs.inl, twoSin at 1293, wrapper sin(hkDouble64) at 2115-2120); twoSin body comes from the shared hkPlanarPrelude; constants bound by #define to DAT_ addresses
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define hkSse_D_cosCoeff0 DAT_142db9f30
#define hkSse_D_cosCoeff1 DAT_142db9f40
#define hkSse_D_cosCoeff2 DAT_142db9f50
#define hkSse_D_cosCoeff3 DAT_142db9f60
#define hkSse_D_cosCoeff4 DAT_142db9f70
#define hkSse_D_cosCoeff5 DAT_142db9f80
#define hkSse_D_DP1 DAT_142dba080
#define hkSse_D_DP2 DAT_142dba090
#define hkSse_D_DP3 DAT_142dba0a0
#define hkSse_D_fourOverPi DAT_142dba070
#define hkSse_D_signMask DAT_142dba0d0
#define hkSse_D_sinCoeff0 DAT_142db9ed0
#define hkSse_D_sinCoeff1 DAT_142db9ee0
#define hkSse_D_sinCoeff2 DAT_142db9ef0
#define hkSse_D_sinCoeff3 DAT_142db9f00
#define hkSse_D_sinCoeff4 DAT_142db9f10
#define hkSse_D_sinCoeff5 DAT_142db9f20
#define hkSse_doubleHalf DAT_142dba0b0
#define hkSse_doubleOne DAT_142dba0c0
#include "hkPlanarPrelude.h"

double FUN_141aacc40(const double r)
{
	__m128d rr = _mm_load_sd(&r);
	__m128d s = hkMath::twoSin(rr);
	return _mm_cvtsd_f64(s);
}





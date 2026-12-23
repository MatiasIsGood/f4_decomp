#include "f4_common.h"

#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_signMask DAT_142db9e00
#define hkSse_piOver2 DAT_142db9e30
#include "hkPlanarPrelude.h"

typedef hkSimdFloat32 (*PF_)(hkSimdFloat32 const &);
PF_ volatile keep_fn = &hkVector4UtilImpl<float>::aCos;

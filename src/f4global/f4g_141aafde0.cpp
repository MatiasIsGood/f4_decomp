#include "f4_common.h"
#define hkSse_doubleOne DAT_142dba0c0
#define hkSse_D_signMask DAT_142dba0d0
#define hkSse_D_piOver2 DAT_142dba050
#define hkSse_D_piOver4 DAT_142dba060
#include "hkPlanarPrelude.h"
#undef hkSse_doubleOne
#undef hkSse_D_signMask
#undef hkSse_D_piOver2
#undef hkSse_D_piOver4

// src: PC_PDB_2019 0x141aafde0
typedef hkSimdDouble64 (__cdecl *AcosFunction)(hkSimdDouble64Parameter);
extern AcosFunction const hkVector4UtilAcos = &hkVector4UtilImpl<hkDouble64>::aCos;
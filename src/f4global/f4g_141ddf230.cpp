// src: PC_PDB_2019 0x141ddf230
#define g_vectorfConstants DAT_143828450
#define g_vectordConstants DAT_1438287f0
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#include "hkPlanarPrelude.h"
void (hkMatrix4f::*force_emit)(const hkMatrix4f&, const hkMatrix4f&) = &hkMatrix4f::setMulAffine;

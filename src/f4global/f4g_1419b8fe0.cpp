#include "f4_common.h"
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#include "hkPlanarPrelude.h"
// src: PC_PDB_2019 0x1419b8fe0
hkSimdFloat32 hkVectorNf::length()const{return lengthSquared().sqrt();}

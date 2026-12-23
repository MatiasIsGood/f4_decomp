// src: PC_PDB_2019 0x141f1e5d0
extern "C" {
    extern __declspec(align(16)) const int DAT_142eac0c0[16 * 4];
    extern __declspec(align(16)) const long long DAT_142ea18b0[4 * 2];
}
#define g_vectorfConstants DAT_143828450
#define g_vectordConstants DAT_1438287f0
#include "hkPlanarPrelude.h"

int (__cdecl *force_sameOrientation)(hkcdPlanarGeometryPredicates::PlaneParam, hkcdPlanarGeometryPredicates::PlaneParam) = &hkcdPlanarGeometryPredicates::sameOrientation;

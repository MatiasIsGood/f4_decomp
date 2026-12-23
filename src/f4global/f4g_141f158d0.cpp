// src: PC_PDB_2019 0x141f158d0
extern "C" { extern __declspec(align(16)) const int DAT_142eac0c0[16 * 4]; }
#define g_vectorfConstants DAT_143828450
#define g_vectordConstants DAT_1438287f0
#include "hkPlanarPrelude.h"

void (hkInt128Vector4::*force_setMul3)(const hkInt64Vector4&, const hkInt64Vector4&) = &hkInt128Vector4::setMul<3>;

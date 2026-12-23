extern "C" { extern __declspec(align(16)) const int DAT_142eac0c0[16*4]; }
#include "hkPlanarPrelude.h"
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<256>&, const hkSimdInt<256>&) = &hkSimdInt<512>::setUnsignedMul;

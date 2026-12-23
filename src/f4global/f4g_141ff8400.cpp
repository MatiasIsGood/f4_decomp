extern "C" { extern __declspec(align(16)) const int DAT_142eac0c0[16*4]; }
#include "hkPlanarPrelude.h"
void (hkSimdInt<512>::*force_emit)(const hkSimdInt<512>&) = &hkSimdInt<512>::setShiftRight<256>;

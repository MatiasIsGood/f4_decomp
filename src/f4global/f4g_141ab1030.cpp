// Address names for the two constant objects not yet in the shared symbol map.
#define g_vectordConstants DAT_1438287f0
#define hkSse_floatTwo DAT_142db9e90
#include "hkPlanarPrelude.h"
#undef hkSse_floatTwo
#undef g_vectordConstants

// src: shared symbol map, 0x141ab1030
void hkMatrix3d::setInverse(const hkMatrix3d&)
{
    // This implementation inverts the receiver, not the argument.
    hkMatrix3d inverse;
    inverse.setInverseSymmetric(*this);
    setTranspose(inverse);
}

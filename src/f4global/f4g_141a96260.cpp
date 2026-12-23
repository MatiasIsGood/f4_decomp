// Bind the Havok normalization constants for this unit.
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#include "hkPlanarPrelude.h"
#undef hkSse_floatHalf
#undef hkSse_floatThree

// src: Havok SDK declaration
void hkRotationd::renormalize()
{
    hkQuaterniond rotation;
    rotation.setAndNormalize(*this);
    set(rotation);
}

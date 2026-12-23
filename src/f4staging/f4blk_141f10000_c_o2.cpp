// src/f4staging/f4blk_141f10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f1cf70
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141f1cf70 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

// src: PC_PDB_2019 0x141f1cf70
hkSimdDouble64& hkVector4dDistanceTo(const hkVector4d& point, hkSimdDouble64& result, const hkVector4d& other)
{
    result = point.distanceTo(other);
    return result;
}
}   // namespace f4m_141f1cf70
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

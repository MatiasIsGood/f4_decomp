// src/f4staging/f4blk_141ab0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ab20a0
namespace f4m_141ab20a0 {
// src: PC_PDB_2019 0x141ab20a0
hkSimdDouble64& hkMatrix3dGetDeterminant(const hkMatrix3d& matrix, hkSimdDouble64& result)
{
    hkVector4d first, second, third;
    matrix.getRows(first, second, third);
    hkVector4d normal;
    normal.setCross(second, third);
    result = first.dot<3>(normal);
    return result;
}
}   // namespace f4m_141ab20a0

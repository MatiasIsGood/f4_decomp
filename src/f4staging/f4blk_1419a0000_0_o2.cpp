// src/f4staging/f4blk_1419a0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a0160
namespace f4m_1419a0160 {
// src: PC_PDB_2019 0x1419a0160
void FUN_1419a0160(hkMxVectorf<4>* self, hkVector4f* dst, const int* idx)
{
	self->scatter<128>(dst, idx);
}
}   // namespace f4m_1419a0160

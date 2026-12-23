// src/f4staging/f4blk_141c60000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c623b0
namespace f4m_141c623b0 {
// NiPSysCylinderEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysCylinderEmitter fields are the same.

struct NiPSysCylinderEmitter
{
	char pad00[0x78];
	float field78;  // +0x78
	float field7C;  // +0x7C
};

bool FUN_141c7f6d0(NiPSysCylinderEmitter* self, NiPSysCylinderEmitter* other);

bool FUN_141c623b0(NiPSysCylinderEmitter* self, NiPSysCylinderEmitter* other)
{
	return FUN_141c7f6d0(self, other) && self->field78 == other->field78 && self->field7C == other->field7C;
}
}   // namespace f4m_141c623b0

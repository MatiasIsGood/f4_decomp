// src/f4staging/f4blk_141c60000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c685b0
namespace f4m_141c685b0 {
// NiPSysAirFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysAirFieldModifier fields are the same.

struct NiPSysAirFieldModifier
{
	char pad00[0x60];
	float field60;  // +0x60
	float field64;  // +0x64
	float field68;  // +0x68
};

bool FUN_141c80520(NiPSysAirFieldModifier* self, NiPSysAirFieldModifier* other);

bool FUN_141c685b0(NiPSysAirFieldModifier* self, NiPSysAirFieldModifier* other)
{
	return FUN_141c80520(self, other) && other->field60 == self->field60 && other->field64 == self->field64 && other->field68 == self->field68;
}
}   // namespace f4m_141c685b0

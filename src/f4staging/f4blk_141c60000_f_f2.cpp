// src/f4staging/f4blk_141c60000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiObject.h"


// @f4 0x141c6f230
namespace f4m_141c6f230 {
// NiPSysDragModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the drag object, drag axis, percentage, range and falloff are the same.

struct NiPSysDragModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	float field4C;  // +0x4C
};

bool FUN_141c64ff0(NiPSysDragModifier* self, NiPSysDragModifier* other);

bool FUN_141c6f230(NiPSysDragModifier* self, NiPSysDragModifier* other)
{
	return FUN_141c64ff0(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48
		&& other->field4C == self->field4C;
}
}   // namespace f4m_141c6f230

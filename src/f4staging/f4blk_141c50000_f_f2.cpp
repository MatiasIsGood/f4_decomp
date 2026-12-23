// src/f4staging/f4blk_141c50000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c5f270
namespace f4m_141c5f270 {
// NiPSysGravityModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the gravity object, axis, decay, strength, force type, turbulence and world-aligned flag are the same.

struct NiObject
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiObject* other);  // slot 31
};
struct NiPSysGravityModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	uint32_t field4C;  // +0x4C
	float field50;  // +0x50
	float field54;  // +0x54
	bool field58;  // +0x58
};

bool FUN_141c64ff0(NiPSysGravityModifier* self, NiPSysGravityModifier* other);

bool FUN_141c5f270(NiPSysGravityModifier* self, NiPSysGravityModifier* other)
{
	if (!(FUN_141c64ff0(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48
		&& other->field4C == self->field4C
		&& other->field50 == self->field50
		&& other->field54 == self->field54))
		return false;
	if (other->field58 != self->field58)
		return false;
	return true;
}
}   // namespace f4m_141c5f270

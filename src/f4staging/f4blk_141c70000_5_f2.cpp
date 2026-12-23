// src/f4staging/f4blk_141c70000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c75500
namespace f4m_141c75500 {
// NiPSysPlanarCollider::IsEqual (vtable slot 31): equal when the base class data matches and
// the collider object, width, height and axes are the same.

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
struct NiPSysPlanarCollider
{
	char pad00[0x40];
	NiObject* field40;  // +0x40
	float field48;  // +0x48
	float field4C;  // +0x4C
	float field50;  // +0x50
	float field54;  // +0x54
	float field58;  // +0x58
	float field5C;  // +0x5C
	float field60;  // +0x60
	float field64;  // +0x64
};

bool FUN_141c80f20(NiPSysPlanarCollider* self, NiPSysPlanarCollider* other);

bool FUN_141c75500(NiPSysPlanarCollider* self, NiPSysPlanarCollider* other)
{
	return FUN_141c80f20(self, other) && !(self->field40 && !other->field40 || !self->field40 && other->field40) && (!self->field40 || !other->field40 || self->field40->IsEqual(other->field40))
		&& self->field48 == other->field48
		&& self->field4C == other->field4C
		&& self->field50 == other->field50
		&& self->field54 == other->field54
		&& self->field58 == other->field58
		&& self->field5C == other->field5C
		&& self->field60 == other->field60
		&& self->field64 == other->field64;
}
}   // namespace f4m_141c75500

// src/f4staging/f4blk_141c80000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c80520
namespace f4m_141c80520 {
// NiPSysFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the field object, magnitude, attenuation, max-distance flag and max distance are the same.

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
struct NiPSysFieldModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	bool field40;  // +0x40
	char pad41[0x3];
	float field44;  // +0x44
};

bool FUN_141c64ff0(NiPSysFieldModifier* self, NiPSysFieldModifier* other);

bool FUN_141c80520(NiPSysFieldModifier* self, NiPSysFieldModifier* other)
{
	return FUN_141c64ff0(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44;
}
}   // namespace f4m_141c80520

// @f4 0x141c80f20
namespace f4m_141c80f20 {
// NiPSysCollider::IsEqual (vtable slot 31): equal when the base class data matches and
// the bounce, spawn/die flags, spawn modifier, both colliders in the chain and the collider object match.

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
struct NiPSysCollider
{
	char pad00[0x10];
	float field10;  // +0x10
	bool field14;  // +0x14
	bool field15;  // +0x15
	char pad16[0x2];
	NiObject* field18;  // +0x18
	char pad20[0x10];
	NiObject* field30;  // +0x30
	NiObject* field38;  // +0x38
};

bool FUN_141b94a90(NiPSysCollider* self, NiPSysCollider* other);

bool FUN_141c80f20(NiPSysCollider* self, NiPSysCollider* other)
{
	return FUN_141b94a90(self, other) && self->field10 == other->field10
		&& self->field14 == other->field14
		&& self->field15 == other->field15
		&& !(self->field18 && !other->field18 || !self->field18 && other->field18) && (!self->field18 || !other->field18 || self->field18->IsEqual(other->field18))
		&& !(self->field30 && !other->field30 || !self->field30 && other->field30)
		&& !(self->field38 && !other->field38 || !self->field38 && other->field38) && (!self->field38 || !other->field38 || self->field38->IsEqual(other->field38));
}
}   // namespace f4m_141c80f20

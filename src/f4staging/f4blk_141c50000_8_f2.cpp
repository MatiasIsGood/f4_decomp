// src/f4staging/f4blk_141c50000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c58cc0
namespace f4m_141c58cc0 {
// NiPSysMeshEmitter::IsEqual (vtable slot 31): equal when the base emitter
// data matches, both hold equal emitter meshes, and the velocity type,
// emission type and emission axis are the same.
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
struct NiPSysMeshEmitter
{
	char pad00[0xB8];
	NiObject** meshes;        // +0xB8
	uint16_t meshCapacity;    // +0xC0
	uint16_t meshCount;       // +0xC2
	char padC4[0xE0 - 0xC4];
	uint32_t velocityType;    // +0xE0
	uint32_t emissionType;    // +0xE4
	char padE8[8];
	float axisX;              // +0xF0
	float axisY;              // +0xF4
	float axisZ;              // +0xF8
};

bool FUN_141c63020(NiPSysMeshEmitter* self, NiPSysMeshEmitter* other);

bool FUN_141c58cc0(NiPSysMeshEmitter* self, NiPSysMeshEmitter* other)
{
	if (!FUN_141c63020(self, other))
		return false;
	unsigned int count = self->meshCount;
	if (count != other->meshCount)
		return false;
	for (unsigned int i = 0; i < count; ++i) {
		NiObject* mine = self->meshes[i];
		NiObject* theirs = other->meshes[i];
		if (mine) {
			if (!theirs || !mine->IsEqual(theirs))
				return false;
		} else if (theirs)
			return false;
	}
	if (self->velocityType != other->velocityType)
		return false;
	if (self->emissionType != other->emissionType)
		return false;
	if (self->axisX != other->axisX || self->axisY != other->axisY || self->axisZ != other->axisZ)
		return false;
	return true;
}
}   // namespace f4m_141c58cc0

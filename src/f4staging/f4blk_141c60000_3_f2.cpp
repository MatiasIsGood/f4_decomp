// src/f4staging/f4blk_141c60000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c63020
namespace f4m_141c63020 {
// NiPSysEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the speed, declination, planar angle, color, radius and life span values are the same.

struct NiColorA
{
	float r, g, b, a;
};

bool FUN_141bb03f0(const NiColorA* left, const NiColorA* right);
struct NiPSysEmitter
{
	char pad00[0x34];
	float field34;  // +0x34
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	NiColorA field4C;  // +0x4C
	float field5C;  // +0x5C
	float field60;  // +0x60
	float field64;  // +0x64
	float field68;  // +0x68
};

bool FUN_141c64ff0(NiPSysEmitter* self, NiPSysEmitter* other);

bool FUN_141c63020(NiPSysEmitter* self, NiPSysEmitter* other)
{
	return FUN_141c64ff0(self, other) && other->field34 == self->field34
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48
		&& !FUN_141bb03f0(&other->field4C, &self->field4C)
		&& other->field5C == self->field5C
		&& other->field60 == self->field60
		&& other->field64 == self->field64
		&& other->field68 == self->field68;
}
}   // namespace f4m_141c63020

// @f4 0x141c63fc0
namespace f4m_141c63fc0 {
// NiPSysData::IsEqual (vtable slot 31): equal when the base particles data
// matches, both have or lack rotation speeds, every particle info (and
// rotation speed) is equal, and the max-added and added counts are the same.

struct NiParticleInfo
{
	char data[0x20];
};

bool FUN_141c7fe60(NiParticleInfo* info, NiParticleInfo* other);

struct NiPSysData
{
	char pad00[0x14];
	uint16_t vertexCount;            // +0x14
	char pad16[0x90 - 0x16];
	NiParticleInfo* particleInfo;    // +0x90
	float* rotationSpeeds;           // +0x98
	uint16_t maxAdded;               // +0xA0
	uint16_t numAdded;               // +0xA2
};

bool FUN_141bd2ea0(NiPSysData* self, NiPSysData* other);

bool FUN_141c63fc0(NiPSysData* self, NiPSysData* other)
{
	if (!FUN_141bd2ea0(self, other))
		return false;
	if (self->rotationSpeeds && !other->rotationSpeeds || !self->rotationSpeeds && other->rotationSpeeds)
		return false;
	for (uint16_t i = 0; i < self->vertexCount; ++i) {
		if (!FUN_141c7fe60(&self->particleInfo[i], &other->particleInfo[i]))
			return false;
		if (self->rotationSpeeds && self->rotationSpeeds[i] != other->rotationSpeeds[i])
			return false;
	}
	if (self->maxAdded != other->maxAdded || self->numAdded != other->numAdded)
		return false;
	return true;
}
}   // namespace f4m_141c63fc0

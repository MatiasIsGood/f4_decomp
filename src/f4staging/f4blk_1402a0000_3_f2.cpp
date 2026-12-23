// src/f4staging/f4blk_1402a0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x1402a3060
namespace f4m_1402a3060 {
struct MorphPoint {
  float x, y, z;
};

struct FaceMorphValues {
  MorphPoint position, rotation;
  float scale;
  float extra[2];
};

struct MorphReader {
  const unsigned char *begin;
  unsigned length;
  const unsigned char *cursor;

  void read(float &value) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      bytes[i] = *cursor;
      ++cursor;
    }
  }
};

// src: reasoned from the paired face-morph writer
void ReadFaceMorphValues(FaceMorphValues &morph, MorphReader &reader) {
  reader.read(morph.position.x);
  reader.read(morph.position.y);
  reader.read(morph.position.z);
  reader.read(morph.rotation.x);
  reader.read(morph.rotation.y);
  reader.read(morph.rotation.z);
  reader.read(morph.scale);
  reader.read(morph.extra[0]);
  reader.read(morph.extra[1]);

  if (morph.position.x == FLT_MAX)
    morph.position.x = 0.0f;
  if (morph.position.y == FLT_MAX)
    morph.position.y = 0.0f;
  if (morph.position.z == FLT_MAX)
    morph.position.z = 0.0f;
  if (morph.rotation.x == FLT_MAX)
    morph.rotation.x = 0.0f;
  if (morph.rotation.y == FLT_MAX)
    morph.rotation.y = 0.0f;
  if (morph.rotation.z == FLT_MAX)
    morph.rotation.z = 0.0f;
  if (morph.scale == FLT_MAX)
    morph.scale = 0.0f;
  if (morph.extra[0] == FLT_MAX)
    morph.extra[0] = 0.0f;
  if (morph.extra[1] == FLT_MAX)
    morph.extra[1] = 0.0f;
}
}   // namespace f4m_1402a3060

// @f4 0x1402a3730
namespace f4m_1402a3730 {
struct Arg2;
struct Object;
struct Type2_0;

struct Arg2
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	float f24;
	float f28;
	float f2c;
	float f30;
	float f34;
	float f38;
	float f3c;
	float f40;
	float f44;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	unsigned int u0;
};



unsigned int FUN_1402a3730(Object* apThis, void*, Arg2* apArg2)
{
	if (apArg2)
	{
	if (0.0f != apArg2->f0)
	{
	apThis->p0->u0 = apThis->p0->u0 | 1;
	}
	if (0.0f != apArg2->f24)
	{
	apThis->p0->u0 = apThis->p0->u0 | 1;
	}
	if (0.0f != apArg2->f4)
	{
	apThis->p0->u0 = apThis->p0->u0 | 2;
	}
	if (0.0f != apArg2->f28)
	{
	apThis->p0->u0 = apThis->p0->u0 | 2;
	}
	if (0.0f != apArg2->f8)
	{
	apThis->p0->u0 = apThis->p0->u0 | 4;
	}
	if (0.0f != apArg2->f2c)
	{
	apThis->p0->u0 = apThis->p0->u0 | 4;
	}
	if (0.0f != apArg2->fc)
	{
	apThis->p0->u0 = apThis->p0->u0 | 8;
	}
	if (0.0f != apArg2->f30)
	{
	apThis->p0->u0 = apThis->p0->u0 | 8;
	}
	if (0.0f != apArg2->f10)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x10;
	}
	if (0.0f != apArg2->f34)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x10;
	}
	if (0.0f != apArg2->f14)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x20;
	}
	if (0.0f != apArg2->f38)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x20;
	}
	if (0.0f != apArg2->f18)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x40;
	}
	if (0.0f != apArg2->f3c)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x40;
	}
	if (0.0f != apArg2->f1c)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x80;
	}
	if (0.0f != apArg2->f40)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x80;
	}
	if (0.0f != apArg2->f20)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x100;
	}
	if (0.0f != apArg2->f44)
	{
	apThis->p0->u0 = apThis->p0->u0 | 0x100;
	}
	}
	return 1;
}
}   // namespace f4m_1402a3730

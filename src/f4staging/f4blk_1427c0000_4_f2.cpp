// src/f4staging/f4blk_1427c0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1427c4750
namespace f4m_1427c4750 {
struct Object;
struct Arg1;
struct Type2_58;

struct Object
{
	char pad00[0x3c];
	float f3c;
	float f40;
	float f44;
	float f48;
	float f4c;
	float f50;
	unsigned char u54;
};

struct Arg1
{
	char pad00[0x58];
	Type2_58* p58;
};

struct Type2_58
{
	char pad00[0x94];
	float f94;
	float f98;
	float f9c;
	float fa0;
	float fa4;
	float fa8;
	char padac[0x29];
	unsigned char ud5;
};



void FUN_1427c4750(Object* apThis, Arg1* apArg1)
{
	float v0 = apThis->f3c;
	if (v0 != -1.0f)
	{
	apArg1->p58->f94 = v0;
	}
	float v1 = apThis->f40;
	if (v1 != -1.0f)
	{
	apArg1->p58->f98 = v1;
	}
	float v2 = apThis->f44;
	if (v2 != -1.0f)
	{
	apArg1->p58->f9c = v2;
	}
	float v3 = apThis->f48;
	if (v3 != -1.0f)
	{
	apArg1->p58->fa0 = v3;
	}
	float v4 = apThis->f4c;
	if (v4 != -1.0f)
	{
	apArg1->p58->fa4 = v4;
	}
	float v5 = apThis->f50;
	if (v5 != -1.0f)
	{
	apArg1->p58->fa8 = v5;
	}
	if (apThis->u54 == 1)
	{
	Type2_58* v6 = (Type2_58*)apArg1->p58;
	apArg1->p58->ud5 = 1;
	}
}
}   // namespace f4m_1427c4750

// src/f4staging/f4blk_140390000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140396540
namespace f4m_140396540 {
struct Object;

struct Object
{
	char pad00[0x10];
	float f10;
	char pad14[0x4];
	unsigned __int64 u18;
	float f20;
	char pad24[0x4];
	unsigned __int64 u28;
	char pad30[0x8];
	float f38;
};

void FUN_14039a430(unsigned __int64, float, float, unsigned __int64);

void FUN_140396540(Object* apThis)
{
	if (apThis->f10 > 0.0f || 0.0f < apThis->f38)
	{
	unsigned __int64 v0 = apThis->u28;
	if (v0)
	{
	FUN_14039a430(v0, apThis->f20, apThis->f10, apThis->u18);
	return;
	}
	}
}
}   // namespace f4m_140396540

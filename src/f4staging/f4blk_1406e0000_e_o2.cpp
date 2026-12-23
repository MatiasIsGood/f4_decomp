// src/f4staging/f4blk_1406e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1406eed00
namespace f4m_1406eed00 {
struct Arg1;
struct Type1_8;
struct Type2_58;
class Type3_50;
class Type4_60;
class Type5_68;
struct Type6_70;

struct Arg1
{
	char pad00[0x8];
	Type1_8* p8;
};

struct Type1_8
{
	char pad00[0x50];
	Type3_50* p50;
	Type2_58* p58;
	Type4_60* p60;
	Type5_68* p68;
	Type6_70* p70;
};

struct Type2_58
{
	volatile long u0;
};

class Type3_50
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type4_60
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type5_68
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type6_70
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_14249c4f0(Type2_58*);
void FUN_141b0f450(void*, void*);
void FUN_14000da30(Type6_70*, unsigned int);

void FUN_1406eed00(void*, Arg1* apArg1)
{
	Type1_8* v0 = apArg1->p8;
	Type2_58* v1 = v0->p58;
	if (v1)
	{
	v0->p58 = 0;
	if (!_InterlockedDecrement(&v1->u0))
	{
	FUN_14249c4f0(v1);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v1, false);
	}
	}
	Type3_50* v2 = v0->p50;
	if (v2)
	{
	v0->p50 = 0;
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	Type4_60* v3 = v0->p60;
	if (v3)
	{
	v0->p60 = 0;
	if (!_InterlockedDecrement(&v3->u8))
	{
	v3->V0(1);
	}
	}
	Type5_68* v4 = v0->p68;
	if (v4)
	{
	v0->p68 = 0;
	if (!_InterlockedDecrement(&v4->u8))
	{
	v4->V0(1);
	}
	}
	Type6_70* v5 = v0->p70;
	if (v5)
	{
	v0->p70 = 0;
	if (!_InterlockedDecrement(&v5->u0))
	{
	FUN_14000da30(v5, 1);
	}
	}
}
}   // namespace f4m_1406eed00

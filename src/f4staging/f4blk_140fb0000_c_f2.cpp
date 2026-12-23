// src/f4staging/f4blk_140fb0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fbc0c0
namespace f4m_140fbc0c0 {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x108];
	float f120;
	char pad124[0x24];
	unsigned int u148;
};

extern unsigned __int64 DAT_1458cf080;
extern unsigned __int64 DAT_145ac64f0;
unsigned char FUN_14011b060(unsigned __int64, unsigned int);
void FUN_140d5c990(unsigned __int64, Object*);

void FUN_140fbc0c0(Object* apThis)
{
	unsigned char r0 = FUN_14011b060(DAT_1458cf080, apThis->u14);
	if ((unsigned char)r0)
	{
	if (0.0f <= apThis->f120)
	{
	unsigned int v0 = apThis->u148;
	if (!((unsigned char)(v0 >> 3) & 1))
	{
	apThis->u148 = v0 | 8;
	FUN_140d5c990(DAT_145ac64f0, apThis);
	return;
	}
	}
	}
}
}   // namespace f4m_140fbc0c0

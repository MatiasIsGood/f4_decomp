// src/f4staging/f4blk_1403a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403a1880
namespace f4m_1403a1880 {
struct Object;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
	char pad2c[0x14];
	unsigned __int64 u40;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1403a1fe0(Object*);
void FUN_1403a7be0(unsigned __int64);

unsigned char FUN_1403a1880(Object* apThis)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x69;
	apThis->u28 = apThis->u28 & 0xfffffff7;
	FUN_1403a1fe0(apThis);
	FUN_1403a7be0(apThis->u40);
	apThis->u40 = 0;
	DAT_146a8c9c0 = v0;
	return 1;
}
}   // namespace f4m_1403a1880

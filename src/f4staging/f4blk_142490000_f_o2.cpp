// src/f4staging/f4blk_142490000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14249f280
namespace f4m_14249f280 {
struct Object;
struct Arg1;

struct Member8_Object
{
	char data[0x80];
};

struct Member90_Object
{
	char data[0x1c];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int u88;
	unsigned int u8c;
	Member90_Object k90;
	unsigned char uac;
	unsigned char uad;
};

struct Member8_Arg1
{
	char data[0x80];
};

struct Member90_Arg1
{
	char data[0x1c];
};

struct Arg1
{
	char pad00[0x8];
	Member8_Arg1 k8;
	unsigned int u88;
	unsigned int u8c;
	Member90_Arg1 k90;
	unsigned char uac;
	unsigned char uad;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1424a0a00(void*, void*);
void FUN_1411e95c0(void*, void*);

void FUN_14249f280(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x4a;
	apArg1->u88 = apThis->u88;
	apArg1->u8c = apThis->u8c;
	apArg1->uac = (unsigned char)apThis->uac;
	apArg1->uad = (unsigned char)apThis->uad;
	FUN_1424a0a00(&apThis->k8, &apArg1->k8);
	FUN_1411e95c0(&apThis->k90, &apArg1->k90);
	DAT_146a8c9c0 = v0;
}
}   // namespace f4m_14249f280

// @f4 0x14249f6e0
namespace f4m_14249f6e0 {
uint64_t FUN_1424a2490(float, uint64_t, float, float);

extern float DAT_142c48d68;

float FUN_14249f6e0(uint64_t arg1, float arg2, float arg3)
{
    float outputValue1;
    const float value1 = DAT_142c48d68;
    outputValue1 = value1;
    FUN_1424a2490(value1, reinterpret_cast<uintptr_t>(&outputValue1), arg2, arg3);
    const float value4 = outputValue1;
    return value4;
}
}   // namespace f4m_14249f6e0

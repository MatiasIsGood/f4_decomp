// src/f4staging/f4blk_140120000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14012e470
namespace f4m_14012e470 {
struct Object;

struct Member70_Object
{
	char data[0x104];
};

struct Member174_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x70];
	Member70_Object k70;
	Member174_Object k174;
};

void FUN_14012e4a0(Object*, void*, void*, unsigned int, unsigned char);

void FUN_14012e470(Object* apThis, unsigned int auiArg1, unsigned char auiArg2)
{
	FUN_14012e4a0(apThis, &apThis->k174, &apThis->k70, (unsigned int)auiArg1, (unsigned char)((unsigned char)auiArg2));
}
}   // namespace f4m_14012e470

// @f4 0x14012ed60
namespace f4m_14012ed60 {
struct Object
{
    uint8_t unknown000[0x50];
    uint64_t unknown050;
};

bool FUN_14012ed60(Object* object)
{
    return object->unknown050 != 0;
}
}   // namespace f4m_14012ed60

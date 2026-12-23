// src/f4staging/f4blk_141f40000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f4adc0
namespace f4m_141f4adc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ea2c98[];
void FUN_141f49ae0(void*);

void* FUN_141f4adc0(Object* apArg1)
{
    FUN_141f49ae0(apArg1);
    apArg1->m0 = DAT_142ea2c98;
    return apArg1;
}
}   // namespace f4m_141f4adc0

// src/f4staging/f4blk_142480000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14248e610
namespace f4m_14248e610 {
void FUN_142488da0(void*, void*, void*);
void FUN_1424891c0(void*);
unsigned char FUN_14248e1a0(void*, void*, void*, float, void*, void*, void*, unsigned char);

unsigned char FUN_14248e610(void* apArg1, void* apArg2, void* apArg3, float apArg4, void* apArg5, void* apArg6, unsigned char apArg7)
{
    unsigned char tmp[40];
    FUN_142488da0(tmp, apArg2, apArg3);
    unsigned char result2 = FUN_14248e1a0(apArg1, apArg2, apArg3, apArg4, tmp, apArg5, apArg6, apArg7);
    FUN_1424891c0(tmp);
    return result2;
}
}   // namespace f4m_14248e610

// src/f4staging/f4blk_1417a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417ab030
namespace f4m_1417ab030 {
struct Object;

struct Object
{
    uint8_t pad0[0x8a0];
    int m8a0; // +0x8a0
};


void FUN_1417ab030(void* apArg1, Object* apArg2, int apArg3)
{
    apArg2->m8a0 = apArg3;
}
}   // namespace f4m_1417ab030

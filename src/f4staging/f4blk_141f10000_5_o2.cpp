// src/f4staging/f4blk_141f10000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f15880
namespace f4m_141f15880 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void FUN_141f1ff10(void*, void*, void*);

void FUN_141f15880(Object2* apArg1, void* apArg2, Object* apArg3)
{
    FUN_141f1ff10(apArg1, apArg2, apArg3->m0);
    FUN_141f1ff10(&apArg1->m10, apArg2, apArg3->m8);
    FUN_141f1ff10(&apArg1->m20, apArg2, apArg3->m10);
}
}   // namespace f4m_141f15880

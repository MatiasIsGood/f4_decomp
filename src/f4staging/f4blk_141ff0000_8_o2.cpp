// src/f4staging/f4blk_141ff0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ff86b0
namespace f4m_141ff86b0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void FUN_141f29ed0(void*, void*, void*);

void FUN_141ff86b0(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    FUN_141f29ed0(apArg1, apArg2, apArg3);
    FUN_141f29ed0(&apArg1->m10, &apArg2->m10, &apArg3->m10);
    FUN_141f29ed0(&apArg1->m20, &apArg2->m20, &apArg3->m20);
}
}   // namespace f4m_141ff86b0

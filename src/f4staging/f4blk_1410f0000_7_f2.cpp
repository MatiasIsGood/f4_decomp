// src/f4staging/f4blk_1410f0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410f7a60
namespace f4m_1410f7a60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x158];
    Object2* m158; // +0x158
};

struct Object2
{
    uint8_t pad0[0x68];
    Object3* m68; // +0x68
};

struct Object3
{
    uint8_t pad0[0x50];
    Object4* m50; // +0x50
};

struct Object4
{
    uint8_t pad0[0x1b8];
    float m1b8; // +0x1b8
};

extern "C" __declspec(thread) Object* DAT_146a8c8f0;
extern float DAT_14371ea70;
unsigned char FUN_14103fb50(void*);

int FUN_1410f7a60()
{
    unsigned char value = 0;
    Object4* inventory = DAT_146a8c8f0->m158->m68->m50;
    if (DAT_14371ea70 < inventory->m1b8)
    {
        if (FUN_14103fb50(inventory) != 0)
        {
            value = 1;
        }
    }
    return value;
}
}   // namespace f4m_1410f7a60

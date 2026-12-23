// src/f4staging/f4blk_1420a0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420ab750
namespace f4m_1420ab750 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*, float);
};

void* FUN_1421ad710(void*, void*, void*);

void* FUN_1420ab750(Object* apArg1, void* apArg2, void* apArg3)
{
    // /GS: the game's function checks a stack cookie at [rsp + 0x30]: a local array sits below it
    unsigned char tmp[16];
    void* result = apArg1->mc8->vf8(tmp, 0.0f);
    FUN_1421ad710(apArg3, apArg2, result);
    return apArg2;
}
}   // namespace f4m_1420ab750

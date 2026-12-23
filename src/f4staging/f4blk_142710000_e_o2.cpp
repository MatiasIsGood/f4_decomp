// src/f4staging/f4blk_142710000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14271e3f0
namespace f4m_14271e3f0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    Object2* m10; // +0x10
    unsigned char m18; // +0x18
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
    virtual void* vf8();
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142d8dce0[];
extern unsigned char DAT_14307c360[];
void* FUN_141b41ca0(void*);
void* FUN_141b41e60(void*);
void* FUN_141b41fe0(void*);
void* FUN_14270a120(void*);
void* FUN_14270a140(void*);
void* FUN_14270ab20(void*, void*, void*, int);
unsigned char FUN_14270ded0(void*, void*, int);

int FUN_14271e3f0(Object* apArg1)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    unsigned char result = FUN_14270ded0(&apArg1->m18, apArg1->m10, 0);
    void* value10 = apArg1;
    if (result == 0)
    {
        void* result2 = apArg1->m10->vf8();
        void* result3 = FUN_141b41fe0(result2);
        void* value4 = apArg1->m8;
        FUN_14270a120(&tmp);
        tmp.m0 = DAT_142d8dce0;
        tmp.m8 = DAT_14307c360;
        FUN_141b41ca0(tmp2);
        FUN_14270ab20(value4, &tmp, result3, 2);
        FUN_141b41e60(tmp2);
        FUN_14270a140(&tmp);
        value10 = value4;
    }
    return result;
}
}   // namespace f4m_14271e3f0

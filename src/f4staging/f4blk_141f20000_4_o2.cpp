// src/f4staging/f4blk_141f20000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141f24170
namespace f4m_141f24170 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0xf];
    Object2* m30;
};

struct Object2
{
    void* m0;
    int m8;
    int mc;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

struct StackObj30
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
void* FUN_141f2a7b0(void*, void*);
void* FUN_141ffcd70(void*, void*, void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void FUN_141f24170(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    tmp2.m0 = 0;
    tmp2.m8 = 0;
    tmp2.mc = 0x80000000;
    tmp.m0 = 0;
    tmp.m8 = 0;
    tmp.mc = 0x80000000;
    FUN_141ffcd70(&apArg1->m20, &tmp2, (apArg2 != 0 ? (void*)(apArg2) : (void*)(&tmp)));
    FUN_141f2a7b0(&apArg1->m20, &tmp2);
    Object2* value8 = apArg1->m30;
    if (value8 != 0)
    {
        int value4 = value8->mc;
        (&value8->m8)[0] = 0;
        if (value4 >= 0)
        {
            Object3* allocator = (Object3*)DAT_14382a4d0;
            void* data = value8->m0;
            int bytes = (value4 & 0x3fffffff) * 0x10;
            allocator->vf4(data, bytes);
        }
        (&value8->m0)[0] = 0;
        (&value8->mc)[0] = 0x80000000;
        Object4* result4 = (Object4*)TlsGetValue(DAT_145b02960);
        result4->m58->vf2(value8, 0x30);
        (&apArg1->m30)[0] = 0;
    }
    int remapCount = tmp.mc;
    (&tmp.m8)[0] = 0;
    if (remapCount >= 0)
    {
        Object3* allocator = (Object3*)DAT_14382a4d0;
        void* data = tmp.m0;
        int bytes = (remapCount & 0x3fffffff) * 4;
        allocator->vf4(data, bytes);
    }
    (&tmp.m0)[0] = 0;
    (&tmp.mc)[0] = 0x80000000;
    int weldedCount = tmp2.mc;
    (&tmp2.m8)[0] = 0;
    if (weldedCount >= 0)
    {
        Object3* allocator = (Object3*)DAT_14382a4d0;
        void* data = tmp2.m0;
        int bytes = (weldedCount & 0x3fffffff) * 0x40;
        allocator->vf4(data, bytes);
    }
}
}   // namespace f4m_141f24170

// @f4 0x141f248c0
namespace f4m_141f248c0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void FUN_141ffd2e0(void*, void*, void*, int);

void FUN_141f248c0(Object2* apArg1, Object* apArg2, void* apArg3)
{
    FUN_141ffd2e0(&apArg1->m20, &apArg2->m20, apArg3, 0xfffffff);
}
}   // namespace f4m_141f248c0

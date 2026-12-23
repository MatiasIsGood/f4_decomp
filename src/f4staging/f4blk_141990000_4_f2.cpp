// src/f4staging/f4blk_141990000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141994b40
namespace f4m_141994b40 {
struct Object;
struct Object2;
struct Object4;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int32_t mc;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58;
};

extern int DAT_145b02960;
extern unsigned char DAT_14382a4d0[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);
void FUN_1414b01c0(void*);

Object* FUN_141994b40(Object* apArg1, int apArg2)
{
    int count = apArg1->m8;
    int i = 0;
    if (count > 0)
    {
        int64_t offset = 0;
        do
        {
            float* pf = (float*)((uint8_t*)apArg1->m0 + offset + 0x1c);
            if (*pf >= 0.0f)
            {
                FUN_1414b01c0((uint8_t*)apArg1->m0 + offset);
            }
            i++;
            offset += 0x50;
        } while (i < (&apArg1->m8)[0]);
    }
    (&apArg1->m8)[0] = 0;
    int c = apArg1->mc;
    if (c >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m0, (c & 0x3fffffff) * 0x50);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(DAT_145b02960)->m58->vf2(apArg1, 0x18);
    }
    return apArg1;
}
}   // namespace f4m_141994b40

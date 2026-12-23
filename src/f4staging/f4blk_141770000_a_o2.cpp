// src/f4staging/f4blk_141770000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14177a1f0
namespace f4m_14177a1f0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    const char* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x270];
    void* m278; // +0x278
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x104];
    unsigned char m110; // +0x110
    uint8_t pad111[0x17];
    void* m128; // +0x128
    int m130; // +0x130
    int m134; // +0x134
    void* m138; // +0x138
    int m140; // +0x140
    int m144; // +0x144
    uint8_t pad148[0x8];
    void* m150; // +0x150
};

struct Object5
{
    uint8_t pad0[0x1f0];
    Object6* m1f0; // +0x1f0
    uint8_t pad1f8[0x498];
    unsigned char m690; // +0x690
};

struct Object6
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0x4ff];
    unsigned char ma00; // +0xa00
    uint8_t pada01[0x7];
    int ma08; // +0xa08
    uint8_t pada0c[0xf4];
    unsigned char mb00; // +0xb00
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};


extern int DAT_145b02f18;
extern unsigned char DAT_14382a4d0[];
void* FUN_1414b2500(void*);
void* FUN_1414b2640(void*);
void* FUN_14175dae0(void*, void*);
void* FUN_14175dba0(void*, void*, void*);
void* FUN_14177a400(void*, void*, void*, void*);
void* FUN_14177a9d0(void*, void*, void*, void*);
void* FUN_1418f6ed0(void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* FUN_14177a1f0(Object4* apArg1, Object3* apArg2, void* apArg3)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "LtPostCollide";
        value2->m10 = "StCopyCacheStreams";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m18;
    }
    Object5* value3 = apArg2->m0;
    Object6* value4 = apArg2->m0->m1f0;
    FUN_14177a400(apArg1, apArg3, apArg2->m0->m1f0, apArg1->m150);
    FUN_14177a9d0(apArg1, apArg3, value4, apArg1->m150);
    FUN_1414b2500(&value3->m690);
    FUN_1414b2640(&value3->m690);
    if (value4->ma08 != 0)
    {
        FUN_14175dba0(&value4->m400, apArg2->m278, &value4->ma00);
        FUN_14175dba0(&value4->m500, apArg2->m278, &value4->mb00);
        FUN_14175dae0(&value4->ma00, apArg2->m278);
        FUN_14175dae0(&value4->mb00, apArg2->m278);
    }
    FUN_1418f6ed0(&apArg1->m110);
    int value14 = apArg1->m134;
    apArg1->m130 = 0;
    if (value14 >= 0)
    {
        ((Object7*)DAT_14382a4d0)->vf4(apArg1->m128, ((value14 & 0x3fffffff) + (value14 & 0x3fffffff) * 2) * 4);
    }
    apArg1->m128 = 0;
    apArg1->m134 = 0x80000000;
    int value16 = (&apArg1->m144)[0];
    apArg1->m140 = 0;
    if (value16 >= 0)
    {
        ((Object7*)DAT_14382a4d0)->vf4(apArg1->m138, ((value16 & 0x3fffffff) + (value16 & 0x3fffffff) * 2) * 4);
    }
    apArg1->m138 = 0;
    apArg1->m144 = 0x80000000;
    apArg1->m8 = 3;
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value18 = result->m8;
        result->m8->m0 = "lt";
        value18->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value18->m10;
    }
    return apArg1->m150;
}
}   // namespace f4m_14177a1f0

// @f4 0x14177af40
namespace f4m_14177af40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
    uint8_t pad20[0x38];
    Object3* m58; // +0x58
};

struct Object2
{
    const char* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x184];
    void* m190; // +0x190
};


extern int DAT_145b02960;
extern int DAT_145b02f18;
void* FUN_1418fdc10(void*, void*, void*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_14177af40(Object4* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    Object* result = (Object*)TlsGetValue(DAT_145b02f18);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = "TtPreSolve";
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    Object* result2 = (Object*)TlsGetValue(DAT_145b02960);
    void* result3 = result2->m58->vf1(0xc0);
    void* value7;
    if (result3 != 0)
    {
        void* result4 = FUN_1418fdc10(result3, apArg3, apArg4);
        value7 = result4;
    }
    else
    {
        value7 = 0;
    }
    if (apArg1->m190 != 0 && (void*)apArg1->m190 != (void*)value7)
    {
        HkRemoveReference(apArg1->m190);
    }
    apArg1->m190 = value7;
    apArg1->m8 = 4;
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value8 = result->m8;
        result->m8->m0 = "Et";
        value8->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value8->m10;
    }
}
}   // namespace f4m_14177af40

// src/f4staging/f4blk_140640000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140647230
namespace f4m_140647230 {
struct Moon;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object10;

struct Moon
{
    void* m0;
    Object6* m8;
    Object10* m10;
    Object5* m18;
    Object4* m20;
    Object3* m28;
    Object2* m30;
    uint8_t pad38[0x80];
    uint8_t* strTextures;
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
    uint8_t padc[0x1c];
    Object7* m28;
};

struct Object7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void* vf61(void*);
};

struct Object10
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cbf650[];
extern unsigned char DAT_1438cc980[];
void FUN_140658ba0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void FUN_140647230(Moon* apThis)
{
    apThis->m0 = DAT_142cbf650;
    if (apThis->m30 != 0)
    {
        Object2* value = apThis->m30;
        apThis->m30 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object3* value3 = apThis->m28;
        apThis->m28 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object4* value5 = apThis->m20;
        apThis->m20 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object5* value7 = apThis->m18;
        apThis->m18 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    if (apThis->m8->m28 != 0)
    {
        apThis->m8->m28->vf61(apThis->m8);
    }
    if (apThis->m8 != 0)
    {
        Object6* value10 = apThis->m8;
        apThis->m8 = 0;
        if (_InterlockedDecrement((long*)&value10->m8) == 0)
        {
            value10->vf1();
        }
    }
    uint8_t* cur = (uint8_t*)&apThis->strTextures;
    int count = 7;
    do
    {
        uint8_t* entry = cur - 0x10;
        void* value = *(void**)entry;
        if (value != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value, 0);
            *(void**)entry = 0;
        }
        count--;
        cur = entry;
    } while (count >= 0);
    if (apThis->m30 != 0)
    {
        Object2* value21 = apThis->m30;
        if (_InterlockedDecrement((long*)&apThis->m30->m8) == 0)
        {
            value21->vf1();
        }
    }
    if (apThis->m28 != 0)
    {
        Object3* value23 = apThis->m28;
        if (_InterlockedDecrement((long*)&apThis->m28->m8) == 0)
        {
            value23->vf1();
        }
    }
    if (apThis->m20 != 0)
    {
        Object4* value25 = apThis->m20;
        if (_InterlockedDecrement((long*)&apThis->m20->m8) == 0)
        {
            value25->vf1();
        }
    }
    if (apThis->m18 != 0)
    {
        Object5* value27 = apThis->m18;
        if (_InterlockedDecrement((long*)&apThis->m18->m8) == 0)
        {
            value27->vf1();
        }
    }
    if (apThis->m10 != 0)
    {
        Object10* value29 = apThis->m10;
        if (_InterlockedDecrement((long*)&apThis->m10->m8) == 0)
        {
            value29->vf1();
        }
    }
    FUN_140658ba0(apThis);
}
}   // namespace f4m_140647230

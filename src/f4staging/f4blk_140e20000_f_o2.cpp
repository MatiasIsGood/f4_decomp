// src/f4staging/f4blk_140e20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e2f020
namespace f4m_140e2f020 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0xa4];
    unsigned char mbc; // +0xbc
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    uint8_t pad0[0x300];
    Object4* m300; // +0x300
};

struct Object4
{
    uint8_t pad0[0xe2];
    unsigned char me2; // +0xe2
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* FUN_14000ab60(void*, void*);
float FUN_14040f6f0(void*, void*, int, int, unsigned char);
int FUN_140d73dd0(Object3*);
void* FUN_140d73f20(void*);
unsigned char FUN_140d828a0(void*);
void* FUN_140d9a020(Object3*, void*);
void* FUN_140e2a800(void*, void*, int);
void* FUN_140e2ee10(void*, void*);
void* FUN_140e4ea40(void*, void*, int, int, unsigned char);
void* FUN_140e6fe70(void*, void*);
void* FUN_140e7e530(void*, void*, int, int);

void FUN_140e2f020(Object* apArg1, void* apArg2, int apArg3)
{
    Object2* tmp;
    Object5* value22;
    void* result;
    void* value2;
    void* result2;
    void* result3;
    void* result4;
    Object3* sub;
    void* value7;
    void* result5;
    void* value9;
    int result6;
    unsigned char result7;
    void* result8;
    void* result9;
    float result10;
    void* result11;
    void* result12;
    void* result13;
    void* result14;
    Object6* sub2;
    long result15;
    void* result16;
    tmp = 0;
    result = FUN_14000ab60(&apArg1->mbc, &tmp);
    if (tmp == 0)
    {
        value2 = tmp;
        result2 = FUN_140e6fe70(apArg1, apArg2);
        result3 = FUN_14000ab60(&apArg1->mbc, &tmp);
        if (tmp != 0)
        {
            goto L_7d;
        }
        result4 = FUN_140e2a800(apArg1, apArg2, 0 + 1);
    }
    else
    {
        L_7d: ;
        sub = (Object3*)(tmp->m1a == 0x41 ? tmp : 0);
        void* value21;
        if (sub->m300 != 0 && sub->m300->me2 != 0)
        {
            value7 = tmp;
            result5 = FUN_140d73f20(apArg2);
            value21 = value7;
        }
        else
        {
            value9 = tmp;
            result6 = FUN_140d73dd0(sub);
            if ((int)result6 < 1)
            {
                result7 = FUN_140d828a0(apArg2);
                if (result7 == 0)
                {
                    result8 = FUN_140e2a800(apArg1, apArg2, 2);
                    result9 = FUN_140d9a020(sub, apArg2);
                }
            }
            result10 = FUN_14040f6f0(apArg2, value9, 0, 0, 1);
            void* value19;
            if (result10 > 4e+04f)
            {
                if (apArg1->m10 != 0)
                {
                    result11 = FUN_140e4ea40(apArg1, apArg2, 0, apArg3, 1);
                    value22 = (Object5*)value9;
                    goto L_140;
                }
                if (apArg1->m8 != 0)
                {
                    result12 = FUN_140e7e530(apArg1, apArg2, 0, apArg3);
                    value22 = (Object5*)value9;
                    goto L_140;
                }
                result13 = FUN_140e2ee10(apArg1, apArg2);
                value19 = result13;
            }
            else
            {
                result14 = FUN_140e2a800(apArg1, apArg2, 1);
                value19 = result14;
            }
            value21 = value9;
        }
        value22 = (Object5*)value21;
        L_140: ;
        sub2 = (Object6*)&value22->m20;
        result15 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result15 - 1) & 0x3ff) == 0)
        {
            result16 = sub2->vf1();
        }
    }
}
}   // namespace f4m_140e2f020

// @f4 0x140e2f1a0
namespace f4m_140e2f1a0 {
void FUN_140dfed60(void*, void*, void*);

void FUN_140e2f1a0(void*, void* object, void* object2, void* object3)
{
    FUN_140dfed60(object, object2, object3);
}
}   // namespace f4m_140e2f1a0

// @f4 0x140e2fb20
namespace f4m_140e2fb20 {
void FUN_140e2a800(void*, void*, int);

void FUN_140e2fb20(void* apArg1, void* apArg2)
{
    FUN_140e2a800(apArg1, apArg2, 1);
}
}   // namespace f4m_140e2fb20

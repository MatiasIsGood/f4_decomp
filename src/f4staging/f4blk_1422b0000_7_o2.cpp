// src/f4staging/f4blk_1422b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422b7f60
namespace f4m_1422b7f60 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void FUN_1421aca00(void*);

void FUN_1422b7f60(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m0 != 0)
    {
        ++apArg1->m0->m18;
    }
    Object2* value4 = apArg1->m0;
    if (apArg2->m0 != 0)
    {
        void* value3 = apArg1->m0;
        ++apArg2->m0->m18;
        value4 = (Object2*)value3;
    }
    if (apArg1->m0 != 0)
    {
        void* value5 = apArg1->m0;
        if (--apArg1->m0->m18 == 0)
        {
            FUN_1421aca00(value5);
        }
    }
    apArg1->m0 = (Object2*)apArg2->m0;
    if (value4 != 0)
    {
        ++value4->m18;
    }
    if (apArg2->m0 != 0)
    {
        void* value7 = apArg2->m0;
        if (--apArg2->m0->m18 == 0)
        {
            FUN_1421aca00(value7);
        }
    }
    apArg2->m0 = (Object4*)value4;
    if (value4 != 0)
    {
        if (--value4->m18 == 0)
        {
            FUN_1421aca00(value4);
        }
    }
}
}   // namespace f4m_1422b7f60

// @f4 0x1422b7ff0
namespace f4m_1422b7ff0 {
struct RefCounted_1422b9bd0;

struct RefCounted_1422b7ff0
{
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    int refCount;                
};
void FUN_1421aca00(RefCounted_1422b9bd0*);

void FUN_1422b7ff0(RefCounted_1422b7ff0** left, RefCounted_1422b7ff0** right)
{
    RefCounted_1422b7ff0* a = *left;

    ++a->refCount;

    RefCounted_1422b7ff0* b = *right;

    ++b->refCount;

    RefCounted_1422b7ff0* oldLeft = *left;
    if (--oldLeft->refCount == 0)
        FUN_1421aca00((RefCounted_1422b9bd0*)oldLeft);

    *left = b;

    ++a->refCount;

    RefCounted_1422b7ff0* oldRight = *right;
    if (--oldRight->refCount == 0)
        FUN_1421aca00((RefCounted_1422b9bd0*)oldRight);

    *right = a;

    if (--a->refCount == 0)
        FUN_1421aca00((RefCounted_1422b9bd0*)a);
}
}   // namespace f4m_1422b7ff0

// src/f4staging/f4blk_1422d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422d8270
namespace f4m_1422d8270 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1422d8270(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1422d8270

// @f4 0x1422d82d0
namespace f4m_1422d82d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_14210ec90(void*);

void FUN_1422d82d0(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        FUN_14210ec90(apArg1->m0);
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_1422d82d0

// @f4 0x1422d8300
namespace f4m_1422d8300 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void FUN_1422d8300(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2();
    }
    apArg1->m0 = 0;
}
}   // namespace f4m_1422d8300

// @f4 0x1422d8a60
namespace f4m_1422d8a60 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_1422d8a60()
{
    return false;
}
}   // namespace f4m_1422d8a60

// @f4 0x1422d8a70
namespace f4m_1422d8a70 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d8a70() {
}
}   // namespace f4m_1422d8a70

// @f4 0x1422d8a80
namespace f4m_1422d8a80 {
// Empty stub: returns immediately without touching any state.
void FUN_1422d8a80() {
}
}   // namespace f4m_1422d8a80

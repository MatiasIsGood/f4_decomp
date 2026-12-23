// src/f4staging/f4blk_142170000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14217d760
namespace f4m_14217d760 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x18];
    double m48;
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10;
};

struct Object4
{
    uint8_t pad0[0x208];
    void* m208;
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    uint8_t pad0[0x18];
    int m18;
};

extern "C" int FUN_142192b60(void*, void*);
extern "C" void* FUN_1421a4ea0(void*, uint64_t, double, int, bool, bool, bool);
extern "C" Object5* FUN_1421ac390(void*, void*, void*);
extern "C" void FUN_1421aca00(void*);

void FUN_14217d760(Object* apArg1, Object6* apArg2)
{
    char out[128];
    int localTZA = FUN_142192b60(apArg1, apArg2);
    uint64_t len = (uint64_t)(FUN_1421a4ea0(out, 0x80, apArg1->m48, localTZA, true, false, false));
    Object5* node = FUN_1421ac390(apArg1->m28->m80->m10->m208, out, (void*)len);
    node->m18 += 2;
    Object7* oldNode = apArg2->m0;
    if (--oldNode->m18 == 0)
    {
        FUN_1421aca00(oldNode);
    }
    apArg2->m0 = (Object7*)node;
    if (--node->m18 == 0)
    {
        FUN_1421aca00(node);
    }
}
}   // namespace f4m_14217d760

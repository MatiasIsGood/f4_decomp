// src/f4staging/f4blk_141020000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14102cf50
namespace f4m_14102cf50 {
struct Object
{
    uint8_t pad0[0xc0];
    float mc0;
    float mc4;
    float mc8;
    uint8_t padcc[0x4];
    void* md0;
    float md8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    uint8_t padc[0x4];
    void* m10;
};

extern float DAT_142c4cfe4;
extern float DAT_142c5bf78;

void FUN_14102bf90(Object*);
void FUN_14102c540(Object*);
float FUN_140390da0(StackObj20*, Object*, float);
void FUN_14102d020(Object*);

bool FUN_14102cf50(Object* apArg1)
{
    StackObj20 oldCenter;
    FUN_14102bf90(apArg1);
    float value2 = apArg1->mc0;
    void* value3 = apArg1->md0;
    float value4 = apArg1->mc8;
    oldCenter.m10 = value3;
    float value5 = apArg1->md8;
    oldCenter.m0 = value2;
    float value6 = apArg1->mc4;
    oldCenter.m4 = value6;
    oldCenter.m8 = value4;
    FUN_14102c540(apArg1);
    if (value5 > apArg1->md8 + DAT_142c4cfe4 ||
        value5 < apArg1->md8 - DAT_142c4cfe4 ||
        FUN_140390da0(&oldCenter, (Object*)(&apArg1->mc0), DAT_142c4cfe4) > DAT_142c5bf78)
    {
        FUN_14102d020(apArg1);
        return true;
    }
    return false;
}
}   // namespace f4m_14102cf50

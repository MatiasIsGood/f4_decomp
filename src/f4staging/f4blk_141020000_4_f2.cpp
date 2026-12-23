// src/f4staging/f4blk_141020000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141024ba0
namespace f4m_141024ba0 {
struct Entry_141024ba0 { char pad[8]; float value; };

struct Obj_141024ba0
{
    char pad[0x1c];
    int index;
    float amount;

    float FUN_141024ba0(void* other);
};

extern float DAT_142c4b1f4;
extern float DAT_142c48d68;
extern float DAT_145ac7a08;
extern float DAT_142c4b1f0;
extern float DAT_143723ee8;
extern float DAT_143723f00;
extern Entry_141024ba0* DAT_1437b83e8[];

float FUN_140390da0(void* a, Obj_141024ba0* b);

float Obj_141024ba0::FUN_141024ba0(void* other)
{
    float a = amount;
    float base;
    if (a > DAT_142c4b1f4 && a < DAT_142c48d68)
        base = DAT_1437b83e8[index]->value - (DAT_145ac7a08 - a);
    else
        base = DAT_142c4b1f0;
    float d = FUN_140390da0(other, this);
    float m = DAT_143723ee8 * DAT_143723ee8;
    if (d >= m)
        d = m;
    return base - d / (DAT_143723f00 * DAT_143723f00);
}
}   // namespace f4m_141024ba0

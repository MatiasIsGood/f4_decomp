// src/f4staging/f4blk_1404b0000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404bd8e0
namespace f4m_1404bd8e0 {
extern float DAT_142c48d60;
extern float DAT_142c5442c;

struct Object
{
    uint8_t unknown000[0x5c];
    float value;
};

void FUN_1404bd8e0(Object* object, float value)
{
    if (value > DAT_142c48d60)
    {
        object->value = DAT_142c48d60;
        return;
    }
    if (value < DAT_142c5442c)
    {
        object->value = DAT_142c5442c;
        return;
    }
    object->value = value;
}
}   // namespace f4m_1404bd8e0

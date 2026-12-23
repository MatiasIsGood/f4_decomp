// src/f4staging/f4blk_141960000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141967bb0
namespace f4m_141967bb0 {
struct Vector
{
    uint8_t unknown000[0x20];
    float components[3];
};

int FUN_141967bb0(const Vector* object, const Vector* source)
{
    for (int i = 0; i < 3; ++i)
    {
        if (object->components[i] < source->components[i])
            return -1;
        if (object->components[i] > source->components[i])
            return 1;
    }
    return 0;
}
}   // namespace f4m_141967bb0

// src/f4staging/f4blk_1401f0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1401f5820
namespace f4m_1401f5820 {
struct Callback
{
    virtual void unknown000();
    virtual float unknown008(void* value);
};

struct Object
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* DAT_1458e0560;

bool FUN_1401f5820(Object* object)
{
    void* value = DAT_1458e0560;
    if (value != NULL)
    {
        if (object->unknown058.unknown008(value) != 0.0f)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401f5820

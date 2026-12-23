// src/f4staging/f4blk_140e00000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140e00510
namespace f4m_140e00510 {
struct Object_140e00510
{
    char pad[0x300];
    uint32_t flags;

    bool IsLocked() const { return (flags >> 28) & 1; }
};

Object_140e00510* FUN_140d73a00(void* self);
float FUN_140d7a5d0(void* self);
bool FUN_140d89f00(void* self);

void FUN_140e00510(void* self)
{
    Object_140e00510* object = FUN_140d73a00(self);
    if (object && !object->IsLocked())
    {
        if (FUN_140d7a5d0(self) != 0.0f && !FUN_140d89f00(self))
            object->flags &= ~0x4000;
        else
            object->flags |= 0x4000;
    }
}
}   // namespace f4m_140e00510

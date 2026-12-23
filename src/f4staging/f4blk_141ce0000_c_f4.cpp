// src/f4staging/f4blk_141ce0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141cec570
namespace f4m_141cec570 {
void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);
uint32_t FUN_141cec150(void* self, void* arg, uint8_t flag);

struct ScopedWriteLock_141cec570
{
    ScopedWriteLock_141cec570(void* lock) : held(lock)
    {
        FUN_141b109b0(lock);
    }

    ~ScopedWriteLock_141cec570()
    {
        if (held != 0)
            FUN_141b10c00(held);
    }

    void* held;
};

struct Container_141cec570
{
    char unk00[0x190];
    void* lock;
};

uint32_t FUN_141cec570(Container_141cec570* self, void* arg)
{
    ScopedWriteLock_141cec570 guard(&self->lock);
    return FUN_141cec150(self, arg, 1);
}
}   // namespace f4m_141cec570

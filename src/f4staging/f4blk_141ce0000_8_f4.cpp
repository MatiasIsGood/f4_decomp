// src/f4staging/f4blk_141ce0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ce8fe0
namespace f4m_141ce8fe0 {
void FUN_141b109b0(void* object);
void FUN_141b10c00(void* object);
int FUN_141ce73a0(void* self, void* key, void* keyCopy);

struct ScopedLock_141ce8fe0
{
    ScopedLock_141ce8fe0(void* lock) : held(lock)
    {
        FUN_141b109b0(lock);
    }

    ~ScopedLock_141ce8fe0()
    {
        if (held != 0)
            FUN_141b10c00(held);
    }

    void* held;
};

struct KeyCopy_141ce8fe0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    void* owner;
};

struct Owner_141ce8fe0
{
    char pad00[0x190];
    void* lock;         
};

int FUN_141ce8fe0(Owner_141ce8fe0* self, uint32_t* key)
{
    ScopedLock_141ce8fe0 lock(&self->lock);

    KeyCopy_141ce8fe0 keyCopy;
    keyCopy.unk00 = key[0];
    keyCopy.unk04 = key[1];
    keyCopy.unk08 = key[2];
    keyCopy.owner = self;

    return FUN_141ce73a0(self, key, &keyCopy);
}
}   // namespace f4m_141ce8fe0

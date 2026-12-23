// src/f4staging/f4blk_140430000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140433ab0
namespace f4m_140433ab0 {
// src: Bethesda's BSReadWriteLock (UnlockWrite is a named function)
class BSReadWriteLock
{
public:
    void UnlockWrite();
    uint8_t unk00[8];
};

void FUN_141b109b0(BSReadWriteLock* lock); // LockForWrite
void FUN_1400804c0(void* list, uint8_t flags);

// Holds a write lock for its lifetime.
struct WriteLocker_140433ab0
{
    WriteLocker_140433ab0(BSReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    ~WriteLocker_140433ab0()
    {
        if (lock)
        {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

struct Object_140433ab0
{
    void FUN_140433ab0();

    void*           unk00;
    uint8_t         list[0x18]; // 0x08
    BSReadWriteLock lock;       // 0x20
};

void Object_140433ab0::FUN_140433ab0()
{
    WriteLocker_140433ab0 locker(&lock);
    FUN_1400804c0(list, 0x10);
}
}   // namespace f4m_140433ab0

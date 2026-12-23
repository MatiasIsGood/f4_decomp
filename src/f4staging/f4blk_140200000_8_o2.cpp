// src/f4staging/f4blk_140200000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140208c20
namespace f4m_140208c20 {
struct BSReadWriteLock_140208c20
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140208c20
{
    explicit BSAutoWriteLock_140208c20(BSReadWriteLock_140208c20* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140208c20() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140208c20* lock;
};

struct Table_140208c20
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock_140208c20 lock;     // 0x20
};

struct Target_140208c20
{
    char pad00[0x100];
    Table_140208c20* table;     // 0x100
};

struct Player_140208c20
{
    char pad00[0xb1c];
    uint32_t state;             // 0xb1c
};

struct Found_140208c20
{
    char pad00[0x18];
    char member[8];             // 0x18
};

extern Player_140208c20* DAT_145aa4388;
extern uint32_t DAT_1438cce04;
extern void* DAT_1458dff40;

struct Owner_140208c20
{
    char pad00[0x100];
    void* reference;            // 0x100

    void FUN_140208c20();
};

Target_140208c20* FUN_14008dc80(void* reference, void* type, bool flag) throw();
Found_140208c20* FUN_140080680(void* entries, uint8_t kind) throw();
void FUN_1402233e0(void* member, Owner_140208c20** owner) throw();

void Owner_140208c20::FUN_140208c20()
{
    if (DAT_145aa4388->state == DAT_1438cce04)
    {
        Target_140208c20* target = FUN_14008dc80(reference, DAT_1458dff40, true);
        if (target)
        {
            Table_140208c20* t = target->table;
            Found_140208c20* found;
            {
                BSAutoWriteLock_140208c20 guard(&t->lock);
                found = FUN_140080680(t->entries, 0x51);
            }
            if (found)
            {
                Owner_140208c20* self = this;
                FUN_1402233e0(found->member, &self);
            }
        }
    }
}
}   // namespace f4m_140208c20

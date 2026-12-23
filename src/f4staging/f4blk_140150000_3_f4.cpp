// src/f4staging/f4blk_140150000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140153090
namespace f4m_140153090 {
struct BSReadWriteLock_140153090
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140153090
{
    explicit BSAutoWriteLock_140153090(BSReadWriteLock_140153090* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_140153090() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_140153090* lock;
};

struct HashEntry_140153090
{
    uint32_t key;                     // 0x00
    char pad04[4];
    HashEntry_140153090* next;        // 0x08: null when the slot is empty
};

extern BSReadWriteLock_140153090 DAT_1458d4140;
extern HashEntry_140153090* DAT_1436d7760;   // entries
extern uint32_t DAT_1436d7744;               // capacity
extern HashEntry_140153090* DAT_1436d7750;   // sentinel

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry_140153090* Find_140153090(HashEntry_140153090* entries, uint32_t hash, uint32_t key)
{
    HashEntry_140153090* result = 0;
    if (entries)
    {
        HashEntry_140153090* entry = &entries[hash & (DAT_1436d7744 - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != DAT_1436d7750);
        }
    }
    return result;
}

bool FUN_140153090(uint32_t id)
{
    BSAutoWriteLock_140153090 guard(&DAT_1458d4140);
    uint32_t hash;
    FUN_141b107a0(&hash, id, 0);
    HashEntry_140153090* entry = Find_140153090(DAT_1436d7760, hash, id);
    return entry != 0;
}
}   // namespace f4m_140153090

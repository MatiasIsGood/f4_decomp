// src/f4staging/f4blk_140480000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1404851a0
namespace f4m_1404851a0 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t threadID;      // 00
    volatile int32_t lockCount; // 04
};

void FUN_141b109b0(BSReadWriteLock* lock);

struct BSAutoWriteLock_1404851a0
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock_1404851a0(BSReadWriteLock* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock_1404851a0()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct Entry_1401cd540;
void* FUN_141cade40(void* memory);

struct Map_1401cd540_1404851a0
{
    Entry_1401cd540** entries;  // 00
    uint64_t capacity;          // 08
    uint32_t size;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry_1401cd540* FUN_1404851a0(const void* key);
};

int FUN_141b969f0(Map_1401cd540_1404851a0* map, const void* key);
void FUN_1401cd450(Map_1401cd540_1404851a0* map, Entry_1401cd540* entry);
void FUN_141b96e80(Map_1401cd540_1404851a0* map);

Entry_1401cd540* Map_1401cd540_1404851a0::FUN_1404851a0(const void* key)
{
    BSAutoWriteLock_1404851a0 locker(&lock);
    Entry_1401cd540* result;
    int index = FUN_141b969f0(this, key);
    if (index >= 0) {
        result = entries[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry_1401cd540*)FUN_141cade40(memory) : 0;
        if (result) {
            FUN_1401cd450(this, result);
            FUN_141b96e80(this);
        }
    }
    return result;
}
}   // namespace f4m_1404851a0

// src/f4staging/f4blk_140ce0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ce2ca0
namespace f4m_140ce2ca0 {
struct Key {
    uint32_t value;
};

struct HashTable {
    char field_00[0x20];
    void* field_20;
};

struct SaveLoadReferencesMap {
    char field_00[0x8];
    HashTable table;
    char field_30[0x60];
    BSSpinLock lock;
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

void FUN_141b107a0(Key* result, uint32_t id, uint32_t seed);
bool FUN_1400345a0(HashTable* table, void* first, uint32_t hash, uint32_t* key, uint32_t* value, void* extra);
void FUN_1400363d0(HashTable* table);

void FUN_140ce2ca0(SaveLoadReferencesMap* map, uint32_t id)
{
    uint8_t previous;
    Key key;
    uint32_t entry = id;
    LockGuard guard(&map->lock);
    HashTable* table = &map->table;
    FUN_141b107a0(&key, entry, 0);
    uint32_t hash = key.value;
    while (!FUN_1400345a0(table, table->field_20, hash, &id, &id, &previous))
        FUN_1400363d0(table);
}


}   // namespace f4m_140ce2ca0

// @f4 0x140ce2d70
namespace f4m_140ce2d70 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        FUN_1400244d0(lock, 0);
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct DetectionData;
void FUN_140cfc9f0(DetectionData* data, uint32_t a, uint32_t b);

struct DetectionManager {
    void FUN_140ce2d70(uint32_t a, uint32_t b);

    uint8_t unk00[0x30];
    uint8_t data[0x60];
    BSSpinLock lock;
};

// Forwards to the detection data under the lock.
void DetectionManager::FUN_140ce2d70(uint32_t a, uint32_t b) {
    BSAutoLock locker(&lock);
    FUN_140cfc9f0(reinterpret_cast<DetectionData*>(data), a, b);
}
}   // namespace f4m_140ce2d70

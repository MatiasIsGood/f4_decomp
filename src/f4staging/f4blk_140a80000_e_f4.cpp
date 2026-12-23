// src/f4staging/f4blk_140a80000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a8e940
namespace f4m_140a8e940 {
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


struct PendingList;
void FUN_140a8cf50(PendingList* list, void* item);

struct PendingQueue {
    void FUN_140a8e940(void* item);

    uint64_t unk00;
    uint8_t list[0xc0];
    bool dirty;
    uint8_t unkc9[7];
    BSSpinLock lock;
};

// Queues the item under the lock.
void PendingQueue::FUN_140a8e940(void* item) {
    BSAutoLock guard(&lock);
    FUN_140a8cf50(reinterpret_cast<PendingList*>(list), item);
    dirty = true;
}
}   // namespace f4m_140a8e940

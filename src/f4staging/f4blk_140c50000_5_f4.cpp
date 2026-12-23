// src/f4staging/f4blk_140c50000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140c55970
namespace f4m_140c55970 {
// Takes the owner's spin lock, forwards the argument to the member at 0x118, then releases the lock.

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
void FUN_140c558d0(void* member, void* arg);

struct LockScope {
    BSSpinLock* lock;
    explicit LockScope(BSSpinLock* a_lock) : lock(a_lock) { FUN_1400244d0(lock, 0); }
    ~LockScope()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

void FUN_140c55970(char* self, void* arg)
{
    LockScope guard((BSSpinLock*)(self + 0x130));
    FUN_140c558d0(self + 0x118, arg);
}
}   // namespace f4m_140c55970

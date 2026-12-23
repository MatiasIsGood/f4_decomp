// src/f4staging/f4blk_1405e0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1405ea7c0
namespace f4m_1405ea7c0 {
void FUN_1400244d0(BSSpinLock* lock, int spinCount);
int FUN_1405f02a0(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int FUN_1405ea7c0(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = FUN_1405f02a0(context, item);
    }
    return result;
}
}   // namespace f4m_1405ea7c0

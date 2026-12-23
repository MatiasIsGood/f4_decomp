// src/f4staging/f4blk_140100000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140103da0
namespace f4m_140103da0 {
// FUN_140103da0: under the owner's spin lock, hands the owner's items to FUN_1401077c0 with the visitor, last item
// first, stopping when it returns anything but 1 (continue); returns the last result. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock) and BSTArray header; the owner and visitor are private stand-ins.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Visitor;

uint32_t FUN_1401077c0(Visitor& visitor, void* item);

struct LockedItemList
{
    uint32_t FUN_140103da0(Visitor& visitor);

    uint8_t unknown000[0x70];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint8_t unknown084[0x3c];
    BSSpinLock lock;
};

uint32_t LockedItemList::FUN_140103da0(Visitor& visitor)
{
    AutoLock guard(lock);
    uint32_t result = 1;
    for (int32_t i = base.size - 1; i >= 0 && result == 1; --i)
    {
        void* item = static_cast<void**>(allocator.data)[i];
        result = FUN_1401077c0(visitor, item);
    }
    return result;
}
}   // namespace f4m_140103da0

// @f4 0x140103e40
namespace f4m_140103e40 {
void FUN_1400244d0(BSSpinLock* lock, int spinCount);
int FUN_140107970(void* context, void* item);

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
int FUN_140103e40(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = FUN_140107970(context, item);
    }
    return result;
}
}   // namespace f4m_140103e40

// @f4 0x140103f80
namespace f4m_140103f80 {
void FUN_1400244d0(BSSpinLock* lock, int spinCount);
int FUN_140107da0(void* context, void* item);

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
int FUN_140103f80(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = FUN_140107da0(context, item);
    }
    return result;
}
}   // namespace f4m_140103f80

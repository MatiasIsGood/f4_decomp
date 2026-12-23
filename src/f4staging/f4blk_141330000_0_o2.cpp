// src/f4staging/f4blk_141330000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141330810
namespace f4m_141330810 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_141330810
{
    explicit ScopedMemoryContext_141330810(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141330810() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_141330810
{
    explicit BSAutoLock_141330810(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_141330810() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Owner_141330810
{
    void FUN_141330810(void* a, void* b, void* c, void* d, void* e);
    void FUN_1413311d0(void* a, void* b, void* c, void* d, void* e, bool flag) throw();

    char pad00[0x18];
    BSSpinLock lock;            // 0x18
};

void Owner_141330810::FUN_141330810(void* a, void* b, void* c, void* d, void* e)
{
    ScopedMemoryContext_141330810 memoryContext(0x12);
    BSAutoLock_141330810 guard(&lock);
    FUN_1413311d0(a, b, c, d, e, false);
}
}   // namespace f4m_141330810

// @f4 0x1413309d0
namespace f4m_1413309d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_1400244d0(BSSpinLock* lock, const char* owner);

struct Entry;

struct EntryVisitor
{
    Entry* const& entry;
    void*& first;
    void*& second;
};

struct EntryArray
{
    Entry** data;      // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10

    void FUN_141333890(const EntryVisitor& visitor, bool arg2);
};

struct SavedContext
{
    uint32_t value;
};

struct SpinLockScope
{
    BSSpinLock* lock;
};

struct EntryOwner
{
    uint8_t unk00[0x18];
    BSSpinLock lock;     // 18
    EntryArray entries;  // 20

    void FUN_1413309d0(Entry* const& entry, void* first, void* second);
};

// Visits the entry list under the owner's spin lock with the memory context set to 0x12.
void EntryOwner::FUN_1413309d0(Entry* const& entry, void* first, void* second)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x12;
    SpinLockScope scope = { &lock };
    FUN_1400244d0(scope.lock, 0);
    EntryVisitor visitor = { entry, first, second };
    entries.FUN_141333890(visitor, true);
    if (scope.lock)
    {
        scope.lock->Unlock();
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_1413309d0

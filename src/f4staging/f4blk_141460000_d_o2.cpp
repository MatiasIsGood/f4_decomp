// src/f4staging/f4blk_141460000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14146de50
namespace f4m_14146de50 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14146de50
{
    explicit ScopedMemoryContext_14146de50(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14146de50() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_14146de50
{
    explicit BSAutoLock_14146de50(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_14146de50() throw()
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

struct Request_14146de50
{
    void* object;               // 0x00
    uint32_t id;                // 0x08
    uint8_t flag;               // 0x0c
};

struct Table_14146de50
{
    void FUN_141471b80(Request_14146de50* request) throw();
};

struct Owner_14146de50
{
    char pad00[0x70];
    BSSpinLock lock;            // 0x70
    Table_14146de50 table;      // 0x78

    void FUN_14146de50(uint32_t id, void** object);
};

void Owner_14146de50::FUN_14146de50(uint32_t id, void** object)
{
    if (*object)
    {
        ScopedMemoryContext_14146de50 memoryContext(0x12);
        BSAutoLock_14146de50 guard(&lock);
        Request_14146de50 request;
        request.object = *object;
        request.id = id;
        request.flag = 0;
        table.FUN_141471b80(&request);
    }
}
}   // namespace f4m_14146de50

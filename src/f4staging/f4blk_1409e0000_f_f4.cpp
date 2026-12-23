// src/f4staging/f4blk_1409e0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1409efe70
namespace f4m_1409efe70 {
// FUN_1409efe70: under the owner's spin lock, hands the owner's container and the visitor to FUN_1409eefb0 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            FUN_1400244d0(lock, 0);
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

class Owner;
class Container;

class Visitor;

BSSpinLock* FUN_140e7ace0(Owner* owner);
Container* FUN_140e7ad00(Owner* owner);
uint32_t FUN_1409eefb0(Container* container, Visitor& visitor);

uint32_t FUN_1409efe70(Owner* owner, Visitor& visitor)
{
    AutoLock guard(FUN_140e7ace0(owner));
    Container* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        result = FUN_1409eefb0(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1409efe70

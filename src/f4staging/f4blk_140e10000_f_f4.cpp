// src/f4staging/f4blk_140e10000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e1fd50
namespace f4m_140e1fd50 {
// FUN_140e1fd50: under the owner's spin lock, hands the owner's container and the visitor to FUN_140e1f260 and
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
uint32_t FUN_140e1f260(Container* container, Visitor& visitor);

uint32_t FUN_140e1fd50(Owner* owner, Visitor& visitor)
{
    AutoLock guard(FUN_140e7ace0(owner));
    Container* container = FUN_140e7ad00(owner);
    uint32_t result;
    if (container)
    {
        result = FUN_140e1f260(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_140e1fd50

// @f4 0x140e1fe90
namespace f4m_140e1fe90 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_140e1f7d0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_140e1fbb0(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_140e1fe90(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_140e1f7d0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_140e1fbb0(manager, &pair);
        }
    }
}
}   // namespace f4m_140e1fe90

// src/f4staging/f4blk_1409c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1409c7760
namespace f4m_1409c7760 {
// FUN_1409c7760: looks up the entry with key 0xa9 in the table at +0x8 of the container at +0x100 (FUN_140080680,
// under the container's read lock) and, when there is one, has the entry's part at +0x18 (FUN_1409c7060) pass its
// elements to the given visitor through a small forwarder, under the global spin lock DAT_1458d0658. Lock scopes
// after CommonLibF4 BSLock.h (BSAutoReadLock, BSAutoLock) over include/BSSpinLock.h; the owner, container and entry
// are private stand-ins named by offset.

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

struct BSReadWriteLock
{
    uint8_t unknown000[8];
};

void FUN_141b10930(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void FUN_141b10bf0(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        FUN_141b10930(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

private:
    BSReadWriteLock* lock;
};

extern BSSpinLock DAT_1458d0658;

class Visitor;

// Passes each element on to the visitor it holds.
struct VisitorForwarder
{
    const Visitor& visitor;
};

struct EntryPart
{
    uint32_t FUN_1409c7060(const VisitorForwarder& forwarder);
};

struct Entry
{
    uint8_t unknown000[0x18];
    EntryPart unknown018;
};

struct EntryTable
{
    Entry* FUN_140080680(uint8_t key);
};

struct Container
{
    uint8_t unknown000[0x8];
    EntryTable unknown008;
    uint8_t unknown009[0x17];
    BSReadWriteLock unknown020;
};

class Owner
{
public:
    void FUN_1409c7760(const Visitor& visitor);

    uint8_t unknown000[0x100];
    Container* unknown100;
};

void Owner::FUN_1409c7760(const Visitor& visitor)
{
    Container* container = unknown100;
    Entry* entry;
    {
        BSAutoReadLock lock(&container->unknown020);
        entry = container->unknown008.FUN_140080680(0xa9);
    }
    if (entry)
    {
        VisitorForwarder forwarder = { visitor };
        AutoLock guard(DAT_1458d0658);
        entry->unknown018.FUN_1409c7060(forwarder);
    }
}
}   // namespace f4m_1409c7760

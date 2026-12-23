// src/f4staging/f4blk_140a00000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>

// @f4 0x140a0cb60
namespace f4m_140a0cb60 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_140a0cb60
{
    explicit BSAutoLock_140a0cb60(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140a0cb60() throw()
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

// Event payload copy with a presence flag.
struct OptionalEvent_140a0cb60
{
    uint64_t storage[4];
    bool hasValue;

    OptionalEvent_140a0cb60() throw() : hasValue(false) {}
    OptionalEvent_140a0cb60(const OptionalEvent_140a0cb60& o) throw()
    {
        hasValue = false;
        memcpy_s(storage, sizeof(storage), o.storage, sizeof(storage));
        hasValue = true;
    }
};

class EventSink_140a0cb60
{
public:
    virtual void Dummy0();
    virtual void Receive(const OptionalEvent_140a0cb60& ev, void* source);
};

// src: RTTI (BSTValueEventSource<PlayerActiveEffectIconsEvent>, virtual slot 1)
class ValueEventSource_140a0cb60
{
public:
    virtual void Dummy0();
    virtual int FUN_140a0cb60(EventSink_140a0cb60** sink);

    OptionalEvent_140a0cb60 value;
    BSSpinLock lock;
};

int ValueEventSource_140a0cb60::FUN_140a0cb60(EventSink_140a0cb60** sinkPtr)
{
    BSAutoLock_140a0cb60 guard(&lock);
    EventSink_140a0cb60* sink = *sinkPtr;
    sink->Receive(value.hasValue ? OptionalEvent_140a0cb60(value) : OptionalEvent_140a0cb60(), 0);
    return 0;
}
}   // namespace f4m_140a0cb60

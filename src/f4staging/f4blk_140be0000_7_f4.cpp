// src/f4staging/f4blk_140be0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140be76f0
namespace f4m_140be76f0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent_140b30f10_140be76f0 {
    uint8_t value;
    bool valid;

    ValueEvent_140b30f10_140be76f0() : valid(false) {}
    explicit ValueEvent_140b30f10_140be76f0(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink_140b30f10_140be76f0 {
    virtual ~ValueSink_140b30f10_140be76f0();
    virtual int ProcessEvent(const ValueEvent_140b30f10_140be76f0& event, void* source);
};

struct ValueSource_140b30f10_140be76f0 {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope_140b30f10_140be76f0 {
    BSSpinLock* lock;
    explicit LockScope_140b30f10_140be76f0(BSSpinLock* a_lock) : lock(a_lock) { FUN_1400244d0(lock, 0); }
    ~LockScope_140b30f10_140be76f0()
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

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int FUN_140be76f0(ValueSource_140b30f10_140be76f0* self, ValueSink_140b30f10_140be76f0** sink)
{
    LockScope_140b30f10_140be76f0 guard(&self->lock);
    ValueSink_140b30f10_140be76f0* target = *sink;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent_140b30f10_140be76f0(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent_140b30f10_140be76f0(), 0);
    }
    return 0;
}
}   // namespace f4m_140be76f0

// src/f4staging/f4blk_140ee0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ee1170
namespace f4m_140ee1170 {
// FUN_140ee1170: under the object's spin lock, sends an event to the event source (created on first use): the value
// and true when the object's flag is set, otherwise just false. The object, the event and the event source are
// private stand-ins in own words; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { FUN_1400244d0(this->lock, 0); }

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

struct Event
{
    Event() : active(false) {}
    Event(uint32_t value, bool active) : value(value), active(active) {}

    uint32_t value;
    bool active;
};

struct EventDispatcher
{
    void FUN_140eecdf0(const Event* event);   // sends the event
};

struct EventSource
{
    uint8_t unknown000[0x10];
    EventDispatcher dispatcher;
};

struct Owner;

struct OwnerHolder
{
    uint8_t unknown000[0x10];
    Owner* owner;
};

extern OwnerHolder* DAT_1458cec18;
extern uint8_t DAT_145a64710[];          // the event source's storage
extern EventSource* DAT_145a64330;       // the event source, once created
EventSource* FUN_140a576f0(void* storage, Owner** owner);

static inline EventSource* GetEventSource()
{
    if (!DAT_145a64330)
        DAT_145a64330 = FUN_140a576f0(DAT_145a64710, &DAT_1458cec18->owner);
    return DAT_145a64330;
}

struct Notifier
{
    void FUN_140ee1170();

    uint8_t unknown000[0x8];
    uint32_t value;
    bool enabled;
    BSSpinLock lock;
};

void Notifier::FUN_140ee1170()
{
    AutoLock guard(lock);
    if (enabled)
    {
        Event event(value, true);
        GetEventSource()->dispatcher.FUN_140eecdf0(&event);
    }
    else
    {
        Event event;
        GetEventSource()->dispatcher.FUN_140eecdf0(&event);
    }
}
}   // namespace f4m_140ee1170

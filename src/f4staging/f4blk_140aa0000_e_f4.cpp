// src/f4staging/f4blk_140aa0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140aae920
namespace f4m_140aae920 {
// FUN_140aae920: under the object's spin lock, sends an event to the event source (created on first use): the value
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
    void FUN_140aaf110(const Event* event);   // sends the event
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
extern uint8_t DAT_145a66080[];          // the event source's storage
extern EventSource* DAT_145a66008;       // the event source, once created
EventSource* FUN_140aad3f0(void* storage, Owner** owner);

static inline EventSource* GetEventSource()
{
    if (!DAT_145a66008)
        DAT_145a66008 = FUN_140aad3f0(DAT_145a66080, &DAT_1458cec18->owner);
    return DAT_145a66008;
}

struct Notifier
{
    void FUN_140aae920();

    uint8_t unknown000[0x8];
    uint32_t value;
    bool enabled;
    BSSpinLock lock;
};

void Notifier::FUN_140aae920()
{
    AutoLock guard(lock);
    if (enabled)
    {
        Event event(value, true);
        GetEventSource()->dispatcher.FUN_140aaf110(&event);
    }
    else
    {
        Event event;
        GetEventSource()->dispatcher.FUN_140aaf110(&event);
    }
}
}   // namespace f4m_140aae920

// @f4 0x140aae9f0
namespace f4m_140aae9f0 {
struct CurrentRadsDisplayMagnitude {
    CurrentRadsDisplayMagnitude() : hasValue(false) {}
    explicit CurrentRadsDisplayMagnitude(const float& a_magnitude) : magnitude(a_magnitude), hasValue(true) {}

    float magnitude;
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>* DAT_145a65ed8;
extern uint8_t DAT_145a65f50[];
extern uint8_t* DAT_1458cec18;

inline BSTEventSource<CurrentRadsDisplayMagnitude>* GetEventSource_140aae9f0()
{
    if (!DAT_145a65ed8) {
        DAT_145a65ed8 = new (DAT_145a65f50) BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>(DAT_1458cec18 + 0x10);
    }
    return &DAT_145a65ed8->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    float value;                 // +0x08
    bool hasValue;               // +0x0c
    uint8_t pad0d[3];
    BSSpinLock lock;             // +0x10
};

// src: PC_PDB_2019 0x140aae9f0
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<CurrentRadsDisplayMagnitude>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource_140aae9f0()->Notify(CurrentRadsDisplayMagnitude(value));
    } else {
        GetEventSource_140aae9f0()->Notify(CurrentRadsDisplayMagnitude());
    }
}
}   // namespace f4m_140aae9f0

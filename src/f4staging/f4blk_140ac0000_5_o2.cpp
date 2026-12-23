// src/f4staging/f4blk_140ac0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140ac5310
namespace f4m_140ac5310 {
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void FUN_140ac5310(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        FUN_141b41e60(&optional->third);
        FUN_141b41e60(&optional->second);
        FUN_141b41e60(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140ac5310

// @f4 0x140ac5360
namespace f4m_140ac5360 {
extern "C" void* DAT_142d19698;
extern "C" void* DAT_142d19680;
extern "C" void* DAT_1458e3c58;
extern "C" void FUN_140ad3790(void* self, void* sink);
extern "C" void FUN_141b427e0(void* self);

struct BSTValueEventSink_140ac5360 {
    void* vtable;
    uint64_t unk08;
    uint8_t unk10[8];
    uint8_t flag18;
};

extern "C" void FUN_140ac5360(BSTValueEventSink_140ac5360* self)
{
    self->vtable = &DAT_142d19698;
    void* p = DAT_1458e3c58;
    if (p != nullptr) {
        FUN_140ad3790(reinterpret_cast<uint8_t*>(p) + 0x10, self);
    }
    if (self->flag18 != 0) {
        FUN_141b427e0(&self->unk10);
        self->flag18 = 0;
    }
    self->vtable = &DAT_142d19680;
}
}   // namespace f4m_140ac5360

// @f4 0x140ac53b0
namespace f4m_140ac53b0 {
// BSTValueEventSink<HUDReinitializedEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_HUDReinitializedEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<HUDReinitializedEvent> and of its base BSTEventSink<HUDReinitializedEvent> (src: RTTI)
extern const void* const DAT_142d19668[];
extern const void* const DAT_142d19650[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66358;
// BSTEventSource<HUDReinitializedEvent>::UnregisterSink
void FUN_140ad3930(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<HUDReinitializedEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_HUDReinitializedEvent(BSTValueEventSink_HUDReinitializedEvent* sink)
{
    sink->vtable = DAT_142d19668;
    if (DAT_145a66358) {
        FUN_140ad3930(DAT_145a66358 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d19650;
}
}   // namespace f4m_140ac53b0

// @f4 0x140ac5400
namespace f4m_140ac5400 {
// BSTValueEventSink<PickRefStateChangedEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PickRefStateChangedEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PickRefStateChangedEvent> and of its base BSTEventSink<PickRefStateChangedEvent> (src: RTTI)
extern const void* const DAT_142d19638[];
extern const void* const DAT_142d19620[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_1458d42c0;
// BSTEventSource<PickRefStateChangedEvent>::UnregisterSink
void FUN_140ad3ad0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PickRefStateChangedEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PickRefStateChangedEvent(BSTValueEventSink_PickRefStateChangedEvent* sink)
{
    sink->vtable = DAT_142d19638;
    if (DAT_1458d42c0) {
        FUN_140ad3ad0(DAT_1458d42c0 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d19620;
}
}   // namespace f4m_140ac5400

// @f4 0x140ac5450
namespace f4m_140ac5450 {
// BSTValueEventSink<CompanionMenuEnabled>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CompanionMenuEnabled {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CompanionMenuEnabled> and of its base BSTEventSink<CompanionMenuEnabled> (src: RTTI)
extern const void* const DAT_142d196f8[];
extern const void* const DAT_142d196e0[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60070;
// BSTEventSource<CompanionMenuEnabled>::UnregisterSink
void FUN_140ad4490(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CompanionMenuEnabled> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CompanionMenuEnabled(BSTValueEventSink_CompanionMenuEnabled* sink)
{
    sink->vtable = DAT_142d196f8;
    if (DAT_145a60070) {
        FUN_140ad4490(DAT_145a60070 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d196e0;
}
}   // namespace f4m_140ac5450

// @f4 0x140ac54a0
namespace f4m_140ac54a0 {
// BSTValueEventSink<InventoryUpdateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_InventoryUpdateEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<InventoryUpdateEvent> and of its base BSTEventSink<InventoryUpdateEvent> (src: RTTI)
extern const void* const DAT_142d19728[];
extern const void* const DAT_142d19710[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66380;
// BSTEventSource<InventoryUpdateEvent>::UnregisterSink
void FUN_140ad4630(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<InventoryUpdateEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_InventoryUpdateEvent(BSTValueEventSink_InventoryUpdateEvent* sink)
{
    sink->vtable = DAT_142d19728;
    if (DAT_145a66380) {
        FUN_140ad4630(DAT_145a66380 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d19710;
}
}   // namespace f4m_140ac54a0

// @f4 0x140ac54f0
namespace f4m_140ac54f0 {
// BSTValueEventSink<PlayerCommandTypeEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PlayerCommandTypeEvent {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PlayerCommandTypeEvent> and of its base BSTEventSink<PlayerCommandTypeEvent> (src: RTTI)
extern const void* const DAT_142d196c8[];
extern const void* const DAT_142d196b0[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a66370;
// BSTEventSource<PlayerCommandTypeEvent>::UnregisterSink
void FUN_140ad47d0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PlayerCommandTypeEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PlayerCommandTypeEvent(BSTValueEventSink_PlayerCommandTypeEvent* sink)
{
    sink->vtable = DAT_142d196c8;
    if (DAT_145a66370) {
        FUN_140ad47d0(DAT_145a66370 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d196b0;
}
}   // namespace f4m_140ac54f0

// @f4 0x140ac5540
namespace f4m_140ac5540 {
// BSTValueEventSink<QuickContainerStateRequiresUpdate>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_QuickContainerStateRequiresUpdate {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<QuickContainerStateRequiresUpdate> and of its base BSTEventSink<QuickContainerStateRequiresUpdate> (src: RTTI)
extern const void* const DAT_142d19758[];
extern const void* const DAT_142d19740[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65b10;
// BSTEventSource<QuickContainerStateRequiresUpdate>::UnregisterSink
void FUN_140ad4970(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<QuickContainerStateRequiresUpdate> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_QuickContainerStateRequiresUpdate(BSTValueEventSink_QuickContainerStateRequiresUpdate* sink)
{
    sink->vtable = DAT_142d19758;
    if (DAT_145a65b10) {
        FUN_140ad4970(DAT_145a65b10 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d19740;
}
}   // namespace f4m_140ac5540

// @f4 0x140ac5590
namespace f4m_140ac5590 {
// BSTValueEventSink<RolloverSuppressedEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_RolloverSuppressedEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<RolloverSuppressedEvent> and of its base BSTEventSink<RolloverSuppressedEvent> (src: RTTI)
extern const void* const DAT_142d19788[];
extern const void* const DAT_142d19770[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a65b38;
// BSTEventSource<RolloverSuppressedEvent>::UnregisterSink
void FUN_140ad4b10(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<RolloverSuppressedEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_RolloverSuppressedEvent(BSTValueEventSink_RolloverSuppressedEvent* sink)
{
    sink->vtable = DAT_142d19788;
    if (DAT_145a65b38) {
        FUN_140ad4b10(DAT_145a65b38 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d19770;
}
}   // namespace f4m_140ac5590

// @f4 0x140ac55e0
namespace f4m_140ac55e0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (HUDCommmandModeEvent): the event; its value is one byte.
struct HUDCommmandModeEvent {
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<HUDCommmandModeEvent>>* DAT_145a66398;  // where requests come from

void FUN_140ad3c70(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140acada0(BSTValueEventSource<HUDCommmandModeEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<HUDCommmandModeEvent>::~BSTValueEventSource()
{
    if (DAT_145a66398) {
        FUN_140ad3c70(DAT_145a66398->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140acada0(this);
    }
}

// src: RTTI (BSTValueEventSource<HUDCommmandModeEvent>'s destructor, written out as a free function).
void FUN_140ac55e0(BSTValueEventSource<HUDCommmandModeEvent>* source)
{
    source->BSTValueEventSource<HUDCommmandModeEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140ac55e0

// @f4 0x140ac5670
namespace f4m_140ac5670 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (HUDRolloverIsCrime): the event; its value is one byte.
struct HUDRolloverIsCrime {
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<HUDRolloverIsCrime>>* DAT_145a60d48;  // where requests come from

void FUN_140ad3e10(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140acae70(BSTValueEventSource<HUDRolloverIsCrime>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<HUDRolloverIsCrime>::~BSTValueEventSource()
{
    if (DAT_145a60d48) {
        FUN_140ad3e10(DAT_145a60d48->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140acae70(this);
    }
}

// src: RTTI (BSTValueEventSource<HUDRolloverIsCrime>'s destructor, written out as a free function).
void FUN_140ac5670(BSTValueEventSource<HUDRolloverIsCrime>* source)
{
    source->BSTValueEventSource<HUDRolloverIsCrime>::~BSTValueEventSource();
}
}   // namespace f4m_140ac5670

// @f4 0x140ac5780
namespace f4m_140ac5780 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (PlayerActivatePickRefEvent): the event; its value is 4 bytes.
class PlayerActivatePickRefEvent {
public:
    uint8_t value[4];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<PlayerActivatePickRefEvent>>* DAT_145a64340;  // where requests come from

void FUN_140ad4150(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140acb080(BSTValueEventSource<PlayerActivatePickRefEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<PlayerActivatePickRefEvent>::~BSTValueEventSource()
{
    if (DAT_145a64340) {
        FUN_140ad4150(DAT_145a64340->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140acb080(this);
    }
}

// src: RTTI (BSTValueEventSource<PlayerActivatePickRefEvent>'s destructor, written out as a free function).
void FUN_140ac5780(BSTValueEventSource<PlayerActivatePickRefEvent>* source)
{
    source->BSTValueEventSource<PlayerActivatePickRefEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140ac5780

// @f4 0x140ac5810
namespace f4m_140ac5810 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: reasoned name. An optional value of an event: the value and whether there is one; destroying or resetting
// it clears the flag.
template <class Event>
struct OptionalSourceValue {
    ~OptionalSourceValue() { Reset(); }
    void Reset()
    {
        if (present) {
            present = false;
        }
    }

    Event value;   // 00
    bool present;  // 01
};

// src: RTTI (BSTValueRequestEvent<Event>): a request for the current value of an event.
template <class Event>
class BSTValueRequestEvent {
public:
    void* requester;  // 00
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (PlayerCrosshairModeEvent): the event; its value is 4 bytes.
class PlayerCrosshairModeEvent {
public:
    uint8_t value[4];
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<PlayerCrosshairModeEvent>>* DAT_145a60588;  // where requests come from

void FUN_140ad42f0(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140acb150(BSTValueEventSource<PlayerCrosshairModeEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<PlayerCrosshairModeEvent>::~BSTValueEventSource()
{
    if (DAT_145a60588) {
        FUN_140ad42f0(DAT_145a60588->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140acb150(this);
    }
}

// src: RTTI (BSTValueEventSource<PlayerCrosshairModeEvent>'s destructor, written out as a free function).
void FUN_140ac5810(BSTValueEventSource<PlayerCrosshairModeEvent>* source)
{
    source->BSTValueEventSource<PlayerCrosshairModeEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140ac5810

// @f4 0x140ac58a0
namespace f4m_140ac58a0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a663a0;

struct EventSource140ac58a0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140ac58a0();
};
// BSTEventSource destructor.
void FUN_140ac46d0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ac58a0::FUN_140ac58a0()
{
    FUN_140ac46d0(source);
    vftable = DAT_142c4b900;
    DAT_145a663a0 = NULL;
}
}   // namespace f4m_140ac58a0

// @f4 0x140ac58d0
namespace f4m_140ac58d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a66358;

struct EventSource140ac58d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140ac58d0();
};
// BSTEventSource destructor.
void FUN_140ac4770(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ac58d0::FUN_140ac58d0()
{
    FUN_140ac4770(source);
    vftable = DAT_142c4b900;
    DAT_145a66358 = NULL;
}
}   // namespace f4m_140ac58d0

// @f4 0x140ac5900
namespace f4m_140ac5900 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a66368;

struct EventSource140ac5900 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140ac5900();
};
// BSTEventSource destructor.
void FUN_140ac4810(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ac5900::FUN_140ac5900()
{
    FUN_140ac4810(source);
    vftable = DAT_142c4b900;
    DAT_145a66368 = NULL;
}
}   // namespace f4m_140ac5900

// @f4 0x140ac5930
namespace f4m_140ac5930 {
struct RegisteredObject140ac5930 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140ac48b0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66398;

void FUN_140ac5930(RegisteredObject140ac5930* self)
{
    FUN_140ac48b0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66398 = nullptr;
}
}   // namespace f4m_140ac5930

// @f4 0x140ac5960
namespace f4m_140ac5960 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a66360;

struct EventSource140ac5960 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140ac5960();
};
// BSTEventSource destructor.
void FUN_140ac4950(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ac5960::FUN_140ac5960()
{
    FUN_140ac4950(source);
    vftable = DAT_142c4b900;
    DAT_145a66360 = NULL;
}
}   // namespace f4m_140ac5960

// @f4 0x140ac5990
namespace f4m_140ac5990 {
struct RegisteredObject140ac5990 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140ac49f0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66350;

void FUN_140ac5990(RegisteredObject140ac5990* self)
{
    FUN_140ac49f0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66350 = nullptr;
}
}   // namespace f4m_140ac5990

// @f4 0x140ac59c0
namespace f4m_140ac59c0 {
struct RegisteredObject140ac59c0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140ac4a90(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66378;

void FUN_140ac59c0(RegisteredObject140ac59c0* self)
{
    FUN_140ac4a90(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66378 = nullptr;
}
}   // namespace f4m_140ac59c0

// @f4 0x140ac59f0
namespace f4m_140ac59f0 {
struct RegisteredObject140ac59f0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140ac4b30(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66388;

void FUN_140ac59f0(RegisteredObject140ac59f0* self)
{
    FUN_140ac4b30(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66388 = nullptr;
}
}   // namespace f4m_140ac59f0

// @f4 0x140ac5a20
namespace f4m_140ac5a20 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>  // src: PDB 1.10.155
struct EventSourcePlayerCommand
{
    const void* vftable;         // 0x00  BSTEventSink<KillSDMEvent> vftable
    char singletonPad[8];        // 0x08  BSTSingletonSDM empty base
    char eventSourceBase[8];     // 0x10  BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>
};

// BSTGlobalEvent::EventSource<...>::vftable  // src: PDB 1.10.155
extern const unsigned char DAT_142c4b900[];
// QInstancePtr::pinstanceS  // src: PDB 1.10.155
extern unsigned __int64 DAT_145a66348;

// BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::~BSTEventSource  // src: PDB 1.10.155
void FUN_140ac4bd0(void* aThis);

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent>>::~EventSource  // src: PDB 1.10.155
void FUN_140ac5a20(EventSourcePlayerCommand* this_)
{
    FUN_140ac4bd0(&this_->eventSourceBase);
    this_->vftable = (const void*)DAT_142c4b900;
    DAT_145a66348 = 0;
}
}   // namespace f4m_140ac5a20

// @f4 0x140ac5a50
namespace f4m_140ac5a50 {
struct RegisteredObject140ac5a50 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140ac4c70(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66390;

void FUN_140ac5a50(RegisteredObject140ac5a50* self)
{
    FUN_140ac4c70(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66390 = nullptr;
}
}   // namespace f4m_140ac5a50

// @f4 0x140ac5a80
namespace f4m_140ac5a80 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a66380;

struct EventSource140ac5a80 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140ac5a80();
};
// BSTEventSource destructor.
void FUN_140ac4d10(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ac5a80::FUN_140ac5a80()
{
    FUN_140ac4d10(source);
    vftable = DAT_142c4b900;
    DAT_145a66380 = NULL;
}
}   // namespace f4m_140ac5a80

// @f4 0x140ac5ab0
namespace f4m_140ac5ab0 {
struct RegisteredObject140ac5ab0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140ac4db0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66340;

void FUN_140ac5ab0(RegisteredObject140ac5ab0* self)
{
    FUN_140ac4db0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66340 = nullptr;
}
}   // namespace f4m_140ac5ab0

// @f4 0x140ac5ae0
namespace f4m_140ac5ae0 {
struct RegisteredObject140ac5ae0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140ac4e50(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a66370;

void FUN_140ac5ae0(RegisteredObject140ac5ae0* self)
{
    FUN_140ac4e50(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a66370 = nullptr;
}
}   // namespace f4m_140ac5ae0

// @f4 0x140ac5b10
namespace f4m_140ac5b10 {
// src: reasoned name. A resource embedded at +8.
class EmbeddedResource {
public:
    void FUN_141b427e0();  // releases it
};

// src: reasoned name. Owns a resource at +8 that is released once, tracked by a flag at +0x10.
class ResourceOwner {
public:
    void FUN_140ac5b10();

    void* unk00;                // 00
    EmbeddedResource resource;  // 08
    char unk09[7];
    bool held;  // 10
};

// Releases the resource if it is held and clears the flag.
void ResourceOwner::FUN_140ac5b10()
{
    if (held) {
        resource.FUN_141b427e0();
        held = false;
    }
}
}   // namespace f4m_140ac5b10

// @f4 0x140ac5bd0
namespace f4m_140ac5bd0 {
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional value of three BSFixedStrings with its flag at +0x28.
struct OptionalThreeStringsF28 {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

// src: reasoned name (one instance of an optional reset template). Releases the strings last to first and clears
// the flag.
void FUN_140ac5bd0(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        FUN_141b41e60(&optional->third);
        FUN_141b41e60(&optional->second);
        FUN_141b41e60(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140ac5bd0

// @f4 0x140ac5c80
namespace f4m_140ac5c80 {
uint64_t FUN_141b427e0(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141b42770(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_141b42850(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_140ac5c80(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg2 == arg1)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
        if (!(value1 == 0)) {
            const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
            *reinterpret_cast<uint32_t*>(arg1) = value2;
            if (!(value3 == 0)) {
                const uint64_t callResult1 = FUN_141b42850((arg1 + 8), (arg2 + 8), arg3, arg4);
                return arg1;
            }
            const uint64_t callResult1 = FUN_141b42770((arg1 + 8), (arg2 + 8), arg3, arg4);
            *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
            return arg1;
        }
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x10);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = FUN_141b427e0((arg1 + 8), arg2, arg3, arg4);
            *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 0;
            return arg1;
        }
        return arg1;
    }
    return arg1;
}
}   // namespace f4m_140ac5c80

// @f4 0x140ac5cf0
namespace f4m_140ac5cf0 {
// An optional interned string: the string and a "has value" flag.
// src: reasoned name (bnet Optional<BSFixedString>)
struct OptionalString {
    void* m_pValue;             // 0x00
    bool m_bHasValue;           // 0x08
};

// Replaces the contents with another string's (both present).  src: traced callee
extern "C" void FUN_141b42850(void* self, const void* other);

// Builds the string in place from another one.  src: traced callee
extern "C" void FUN_141b42770(void* self, const void* other);

// Destroys the string.  src: traced callee
extern "C" void FUN_141b427e0(void* self);

// Assigns another optional string, building, replacing or clearing the value.
// src: reasoned name
OptionalString* FUN_140ac5cf0(OptionalString* self, const OptionalString* other)
{
    if (other == self)
        return self;

    if (other->m_bHasValue)
    {
        if (self->m_bHasValue)
            FUN_141b42850(&self->m_pValue, &other->m_pValue);
        else
        {
            FUN_141b42770(&self->m_pValue, &other->m_pValue);
            self->m_bHasValue = true;
        }
    }
    else if (self->m_bHasValue)
    {
        FUN_141b427e0(&self->m_pValue);
        self->m_bHasValue = false;
    }

    return self;
}
}   // namespace f4m_140ac5cf0

// @f4 0x140ac5d80
namespace f4m_140ac5d80 {
void FUN_141b42850(void* apThis, void* apOther);

char* FUN_140ac5d80(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	FUN_141b42850(apThis + 8, apOther + 8);
	return apThis;
}
}   // namespace f4m_140ac5d80

// @f4 0x140ac5e70
namespace f4m_140ac5e70 {
extern "C" void FUN_1409e4d20(void* self);

struct Cls_140ac5e70 {
    uint8_t unk00[0x30];
    uint8_t b30;
    uint8_t unk31[0x7];
    uint8_t b38;
    uint8_t unk39[0x7];
    uint8_t b40;
};

extern "C" Cls_140ac5e70* FUN_140ac5e70(Cls_140ac5e70* self, Cls_140ac5e70* other)
{
    if (other != self) {
        if (other->b38 != 0) {
            FUN_1409e4d20(self);
        } else if (self->b38 != 0) {
            if (self->b30 != 0) {
                self->b30 = 0;
            }
            self->b38 = 0;
        }
    }
    self->b40 = other->b40;
    return self;
}
}   // namespace f4m_140ac5e70

// @f4 0x140ac5ef0
namespace f4m_140ac5ef0 {
// A holder whose first member is the character data.  src: reasoned name
struct StringHolder {
    const char* data;   // +0x00
};

extern "C" char DAT_142c4bb83[];

// Tells whether the holder's string equals the given text, ignoring case.
// A null argument only matches a holder with no string.
bool FUN_140ac5ef0(StringHolder* self, const char* other)
{
    int diff = 0;
    const char* text = self->data ? self->data : DAT_142c4bb83;
    if (other != NULL)
        diff = _stricmp(text, other);
    else
        diff = (self->data != NULL);

    return diff == 0;
}
}   // namespace f4m_140ac5ef0

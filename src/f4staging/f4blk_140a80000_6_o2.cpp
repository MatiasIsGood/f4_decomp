// src/f4staging/f4blk_140a80000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140a860f0
namespace f4m_140a860f0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a860f0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a860f0

// @f4 0x140a86190
namespace f4m_140a86190 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140a86190(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140a86190

// @f4 0x140a86300
namespace f4m_140a86300 {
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

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDObjectiveDisplayEvent): the event, seen only as its 0x10 bytes.
class HUDObjectiveDisplayEvent {
public:
    char unk[0x10];
};

extern BSTValueEventSourceSingleton<HUDObjectiveDisplayEvent>* DAT_145a64c30;  // the event's value source

void FUN_140a89ab0(void* eventSource, void* sink) throw();  // removes the sink from the event source
void FUN_141b427e0(HUDObjectiveDisplayEvent* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDObjectiveDisplayEvent {
    ~KeptValueRelease_HUDObjectiveDisplayEvent()
    {
        if (*present) {
            FUN_141b427e0(value);
            *present = false;
        }
    }

    HUDObjectiveDisplayEvent* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDObjectiveDisplayEvent>::~BSTValueEventSink()
{
    KeptValueRelease_HUDObjectiveDisplayEvent release = { &value, &hasValue };
    if (DAT_145a64c30) {
        FUN_140a89ab0(DAT_145a64c30->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDObjectiveDisplayEvent>'s destructor, written out as a free function).
void FUN_140a86300(BSTValueEventSink<HUDObjectiveDisplayEvent>* sink)
{
    sink->BSTValueEventSink<HUDObjectiveDisplayEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140a86300

// @f4 0x140a86360
namespace f4m_140a86360 {
// BSTValueEventSink<ShowingExperienceEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingExperienceEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingExperienceEvent> and of its base BSTEventSink<ShowingExperienceEvent> (src: RTTI)
extern const void* const DAT_142d18208[];
extern const void* const DAT_142d181f0[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a64c40;
// BSTEventSource<ShowingExperienceEvent>::UnregisterSink
void FUN_140a89c50(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingExperienceEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingExperienceEvent(BSTValueEventSink_ShowingExperienceEvent* sink)
{
    sink->vtable = DAT_142d18208;
    if (DAT_145a64c40) {
        FUN_140a89c50(DAT_145a64c40 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d181f0;
}
}   // namespace f4m_140a86360

// @f4 0x140a863b0
namespace f4m_140a863b0 {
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

// src: RTTI (CanDisplayNextHUDObjective): the event; its value is one byte.
class CanDisplayNextHUDObjective {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CanDisplayNextHUDObjective>>* DAT_145a64c20;  // where requests come from

void FUN_140a895d0(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140a86f80(BSTValueEventSource<CanDisplayNextHUDObjective>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CanDisplayNextHUDObjective>::~BSTValueEventSource()
{
    if (DAT_145a64c20) {
        FUN_140a895d0(DAT_145a64c20->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140a86f80(this);
    }
}

// src: RTTI (BSTValueEventSource<CanDisplayNextHUDObjective>'s destructor, written out as a free function).
void FUN_140a863b0(BSTValueEventSource<CanDisplayNextHUDObjective>* source)
{
    source->BSTValueEventSource<CanDisplayNextHUDObjective>::~BSTValueEventSource();
}
}   // namespace f4m_140a863b0

// @f4 0x140a86440
namespace f4m_140a86440 {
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

// src: RTTI (ObjectivesInWayOfXP): the event; its value is one byte.
class ObjectivesInWayOfXP {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ObjectivesInWayOfXP>>* DAT_145a65700;  // where requests come from

void FUN_140a89770(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140a87050(BSTValueEventSource<ObjectivesInWayOfXP>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ObjectivesInWayOfXP>::~BSTValueEventSource()
{
    if (DAT_145a65700) {
        FUN_140a89770(DAT_145a65700->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140a87050(this);
    }
}

// src: RTTI (BSTValueEventSource<ObjectivesInWayOfXP>'s destructor, written out as a free function).
void FUN_140a86440(BSTValueEventSource<ObjectivesInWayOfXP>* source)
{
    source->BSTValueEventSource<ObjectivesInWayOfXP>::~BSTValueEventSource();
}
}   // namespace f4m_140a86440

// @f4 0x140a864d0
namespace f4m_140a864d0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a65700;

struct EventSource140a864d0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a864d0();
};
// BSTEventSource destructor.
void FUN_140a860f0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a864d0::FUN_140a864d0()
{
    FUN_140a860f0(source);
    vftable = DAT_142c4b900;
    DAT_145a65700 = NULL;
}
}   // namespace f4m_140a864d0

// @f4 0x140a86500
namespace f4m_140a86500 {
struct RegisteredObject140a86500 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a86190(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a65708;

void FUN_140a86500(RegisteredObject140a86500* self)
{
    FUN_140a86190(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a65708 = nullptr;
}
}   // namespace f4m_140a86500

// @f4 0x140a86530
namespace f4m_140a86530 {
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140a86530(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        FUN_141b427e0((arg0 + 0x8));
        FUN_141b427e0(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140a86530

// @f4 0x140a86560
namespace f4m_140a86560 {
extern "C" void FUN_141b427e0(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void FUN_140a86560(TargetObject* self) {
    if (self->flag_10 != 0) {
        FUN_141b427e0(self);
        self->flag_10 = 0;
    }
}
}   // namespace f4m_140a86560

// @f4 0x140a865b0
namespace f4m_140a865b0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringPair {
    void* first;   // 00 (a BSFixedString)
    void* second;  // 08 (a BSFixedString)
};

void FUN_141b42850(void* string, const void* other);  // BSFixedString::operator=
void FUN_141b42770(void* string, const void* other);  // BSFixedString's copy constructor
void FUN_141b427e0(void* string);                     // BSFixedString's destructor

// src: reasoned name. An optional pair of strings: the value and whether there is one.
struct OptionalStringPair {
    PooledStringPair value;  // 00
    bool present;            // 10
};

// src: reasoned name (the copy assignment of an optional two-string event value, one instance of the template).
// Copies or constructs both strings from the other value, or destroys them (second first) when the other is
// empty; returns this.
OptionalStringPair* FUN_140a865b0(OptionalStringPair* self, const OptionalStringPair* other)
{
    if (other != self) {
        if (other->present) {
            if (self->present) {
                FUN_141b42850(&self->value.first, &other->value.first);
                FUN_141b42850(&self->value.second, &other->value.second);
            } else {
                FUN_141b42770(&self->value.first, &other->value.first);
                FUN_141b42770(&self->value.second, &other->value.second);
                self->present = true;
            }
        } else if (self->present) {
            FUN_141b427e0(&self->value.second);
            FUN_141b427e0(&self->value.first);
            self->present = false;
        }
    }
    return self;
}
}   // namespace f4m_140a865b0

// @f4 0x140a86640
namespace f4m_140a86640 {
// src: reasoned name. An optional value (0x10 bytes) with its flag at +0x10.
struct AssignedOptional10 {
    char value[0x10];  // 00
    bool present;        // 10
};

void FUN_140a74e30(AssignedOptional10* optional, const AssignedOptional10* other);  // takes the other's value
void FUN_141b427e0(AssignedOptional10* optional);  // destroys the value

// src: reasoned name (one instance of an optional assignment template, written out). Takes the other's value when it
// has one; otherwise destroys ours and marks the optional empty. Returns it.
AssignedOptional10* FUN_140a86640(AssignedOptional10* optional, const AssignedOptional10* other)
{
    if (other != optional) {
        if (other->present) {
            FUN_140a74e30(optional, other);
        } else if (optional->present) {
            FUN_141b427e0(optional);
            optional->present = false;
        }
    }
    return optional;
}
}   // namespace f4m_140a86640

// @f4 0x140a867d0
namespace f4m_140a867d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d18160[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a867d0(void** self, uint32_t flags) {
    *self = DAT_142d18160;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a867d0

// @f4 0x140a86820
namespace f4m_140a86820 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d18190[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a86820(void** self, uint32_t flags) {
    *self = DAT_142d18190;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a86820

// @f4 0x140a86870
namespace f4m_140a86870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HUDNotificationDisplayEvent;

// src: RTTI (BSTEventSink<HUDNotificationDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a86870(unsigned int flags);
};

template <>
void* BSTEventSink<HUDNotificationDisplayEvent>::FUN_140a86870(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a86870

// @f4 0x140a868c0
namespace f4m_140a868c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HUDObjectiveDisplayEvent;

// src: RTTI (BSTEventSink<HUDObjectiveDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a868c0(unsigned int flags);
};

template <>
void* BSTEventSink<HUDObjectiveDisplayEvent>::FUN_140a868c0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a868c0

// @f4 0x140a86910
namespace f4m_140a86910 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ShowingExperienceEvent;

// src: RTTI (BSTEventSink<ShowingExperienceEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a86910(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingExperienceEvent>::FUN_140a86910(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a86910

// @f4 0x140a86ab0
namespace f4m_140a86ab0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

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

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (ShowingExperienceEvent): the event; its value is one byte.
class ShowingExperienceEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingExperienceEvent>* DAT_145a64c40;  // the event's value source

void FUN_140a89c50(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingExperienceEvent>::~BSTValueEventSink()
{
    if (DAT_145a64c40) {
        FUN_140a89c50(DAT_145a64c40->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingExperienceEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingExperienceEvent>* FUN_140a86ab0(BSTValueEventSink<ShowingExperienceEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingExperienceEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a86ab0

// @f4 0x140a86b40
namespace f4m_140a86b40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a863b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a86b40(void* apArg1, int apArg2)
{
    FUN_140a863b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a86b40

// @f4 0x140a86ba0
namespace f4m_140a86ba0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a86440(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a86ba0(void* apArg1, int apArg2)
{
    FUN_140a86440(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a86ba0

// @f4 0x140a86c00
namespace f4m_140a86c00 {
extern void* DAT_145a65700;
extern const void* const DAT_142c4b900[];
void FUN_140a860f0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventObjectivesInWayOfXP; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventObjectivesInWayOfXP(void* object, uint32_t flags) {
    FUN_140a860f0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65700 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a86c00

// @f4 0x140a86c70
namespace f4m_140a86c70 {
extern void* DAT_145a65708;
extern const void* const DAT_142c4b900[];
void FUN_140a86190(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfObjectivesInWayOfXP; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfObjectivesInWayOfXP(void* object, uint32_t flags) {
    FUN_140a86190(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65708 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a86c70

// @f4 0x140a86ce0
namespace f4m_140a86ce0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a841a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a86ce0(void* apArg1, int apArg2)
{
    FUN_140a841a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a86ce0

// @f4 0x140a86d40
namespace f4m_140a86d40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a848a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a86d40(void* apArg1, int apArg2)
{
    FUN_140a848a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a86d40

// @f4 0x140a86da0
namespace f4m_140a86da0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a83bc0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a86da0(void* apArg1, int apArg2)
{
    FUN_140a83bc0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a86da0

// @f4 0x140a86e00
namespace f4m_140a86e00 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a86e00(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a86e00

// @f4 0x140a86e60
namespace f4m_140a86e60 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a86e60(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140a86e60

// @f4 0x140a86ec0
namespace f4m_140a86ec0 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*));
}
}   // namespace f4m_140a86ec0

// @f4 0x140a86f00
namespace f4m_140a86f00 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkObjectivesInWayOfXPPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkObjectivesInWayOfXP*));
}
}   // namespace f4m_140a86f00

// @f4 0x140a86f40
namespace f4m_140a86f40 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x40 bytes inline (count after the inline space).
struct SmallArray40 : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_140a86f40(SmallArray40* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace f4m_140a86f40

// @f4 0x140a86f80
namespace f4m_140a86f80 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a64c18;
extern char DAT_145a64ef0;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a6bb10(void* table, char* name);
void FUN_140a88000(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140a86f80(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a64c18)
            DAT_145a64c18 = FUN_140a6bb10(&DAT_145a64ef0, DAT_1458cec18 + 0x10);
        FUN_140a88000(&DAT_145a64c18->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a64c18)
            DAT_145a64c18 = FUN_140a6bb10(&DAT_145a64ef0, DAT_1458cec18 + 0x10);
        FUN_140a88000(&DAT_145a64c18->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140a86f80

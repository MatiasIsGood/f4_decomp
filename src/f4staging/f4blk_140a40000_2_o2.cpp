// src/f4staging/f4blk_140a40000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140a42010
namespace f4m_140a42010 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a42010();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a42010()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a42010

// @f4 0x140a420b0
namespace f4m_140a420b0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a420b0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a420b0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a420b0

// @f4 0x140a42150
namespace f4m_140a42150 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a42150();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a42150()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a42150

// @f4 0x140a421f0
namespace f4m_140a421f0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a421f0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a421f0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a421f0

// @f4 0x140a42290
namespace f4m_140a42290 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a42290();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a42290()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a42290

// @f4 0x140a42330
namespace f4m_140a42330 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140a42330();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140a42330()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a42330

// @f4 0x140a423d0
namespace f4m_140a423d0 {
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void FUN_140a423d0(OptionalStringPairF18* optional)
{
    if (optional->present) {
        FUN_141b41e60(&optional->second);
        FUN_141b41e60(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140a423d0

// @f4 0x140a42400
namespace f4m_140a42400 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a42400(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a42400

// @f4 0x140a42630
namespace f4m_140a42630 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

class HUDMessageDisplayDataEvent {
public:
    BSFixedString text;
    BSFixedString icon;
    uint64_t extra;
};

void FUN_140a47fd0(void* source, void* sink) throw();

struct ValueEventSourceSingleton {
    void* pad00[2];
    char source[1];     // BSTEventSource<...> at +0x10
};

extern ValueEventSourceSingleton* DAT_145a61b90;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event* event, void* source) { return 0; }
};

inline void UnregisterValueSink(BSTEventSink<HUDMessageDisplayDataEvent>* sink) {
    if (DAT_145a61b90)
        FUN_140a47fd0(DAT_145a61b90->source, sink);
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    struct Optional {
        uint64_t storage[sizeof(Event) / 8];
        bool hasValue;
        Optional() throw() {}
        ~Optional() throw() {
            if (hasValue) {
                ((Event*)storage)->~Event();
                hasValue = false;
            }
        }
    };

    virtual ~BSTValueEventSink() throw() { UnregisterValueSink(this); }
    virtual int ProcessEvent(const Event* event, void* source) { return 0; }

    Optional value;
};

template class BSTValueEventSink<HUDMessageDisplayDataEvent>;
}   // namespace f4m_140a42630

// @f4 0x140a42690
namespace f4m_140a42690 {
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

// src: RTTI (HUDQuestVaultBoySwfName): the event, seen only as its 0x8 bytes.
class HUDQuestVaultBoySwfName {
public:
    char unk[0x8];
};

extern BSTValueEventSourceSingleton<HUDQuestVaultBoySwfName>* DAT_145a61b80;  // the event's value source

void FUN_140a48170(void* eventSource, void* sink) throw();  // removes the sink from the event source
void FUN_141b41e60(HUDQuestVaultBoySwfName* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDQuestVaultBoySwfName {
    ~KeptValueRelease_HUDQuestVaultBoySwfName()
    {
        if (*present) {
            FUN_141b41e60(value);
            *present = false;
        }
    }

    HUDQuestVaultBoySwfName* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDQuestVaultBoySwfName>::~BSTValueEventSink()
{
    KeptValueRelease_HUDQuestVaultBoySwfName release = { &value, &hasValue };
    if (DAT_145a61b80) {
        FUN_140a48170(DAT_145a61b80->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDQuestVaultBoySwfName>'s destructor, written out as a free function).
void FUN_140a42690(BSTValueEventSink<HUDQuestVaultBoySwfName>* sink)
{
    sink->BSTValueEventSink<HUDQuestVaultBoySwfName>::~BSTValueEventSink();
}
}   // namespace f4m_140a42690

// @f4 0x140a426f0
namespace f4m_140a426f0 {
// BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> and of its base BSTEventSink<ShowingFeaturedItemVaultBoyEvent> (src: RTTI)
extern const void* const DAT_142d167a8[];
extern const void* const DAT_142d16790[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a61ba0;
// BSTEventSource<ShowingFeaturedItemVaultBoyEvent>::UnregisterSink
void FUN_140a48310(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingFeaturedItemVaultBoyEvent(BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent* sink)
{
    sink->vtable = DAT_142d167a8;
    if (DAT_145a61ba0) {
        FUN_140a48310(DAT_145a61ba0 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d16790;
}
}   // namespace f4m_140a426f0

// @f4 0x140a42740
namespace f4m_140a42740 {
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

// src: RTTI (CanDisplayNextHUDMessage): the event; its value is one byte.
class CanDisplayNextHUDMessage {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CanDisplayNextHUDMessage>>* DAT_145a61b78;  // where requests come from

void FUN_140a47c90(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140a44090(BSTValueEventSource<CanDisplayNextHUDMessage>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CanDisplayNextHUDMessage>::~BSTValueEventSource()
{
    if (DAT_145a61b78) {
        FUN_140a47c90(DAT_145a61b78->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140a44090(this);
    }
}

// src: RTTI (BSTValueEventSource<CanDisplayNextHUDMessage>'s destructor, written out as a free function).
void FUN_140a42740(BSTValueEventSource<CanDisplayNextHUDMessage>* source)
{
    source->BSTValueEventSource<CanDisplayNextHUDMessage>::~BSTValueEventSource();
}
}   // namespace f4m_140a42740

// @f4 0x140a427d0
namespace f4m_140a427d0 {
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

// src: RTTI (HasHUDMessagesEvent): the event; its value is one byte.
class HasHUDMessagesEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<HasHUDMessagesEvent>>* DAT_145a61b70;  // where requests come from

void FUN_140a47e30(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140a44160(BSTValueEventSource<HasHUDMessagesEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<HasHUDMessagesEvent>::~BSTValueEventSource()
{
    if (DAT_145a61b70) {
        FUN_140a47e30(DAT_145a61b70->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140a44160(this);
    }
}

// src: RTTI (BSTValueEventSource<HasHUDMessagesEvent>'s destructor, written out as a free function).
void FUN_140a427d0(BSTValueEventSource<HasHUDMessagesEvent>* source)
{
    source->BSTValueEventSource<HasHUDMessagesEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140a427d0

// @f4 0x140a42860
namespace f4m_140a42860 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61b68;

struct EventSource140a42860 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a42860();
};
// BSTEventSource destructor.
void FUN_140a41cf0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a42860::FUN_140a42860()
{
    FUN_140a41cf0(source);
    vftable = DAT_142c4b900;
    DAT_145a61b68 = NULL;
}
}   // namespace f4m_140a42860

// @f4 0x140a42890
namespace f4m_140a42890 {
struct RegisteredObject140a42890 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a41d90(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61b78;

void FUN_140a42890(RegisteredObject140a42890* self)
{
    FUN_140a41d90(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61b78 = nullptr;
}
}   // namespace f4m_140a42890

// @f4 0x140a428c0
namespace f4m_140a428c0 {
struct RegisteredObject140a428c0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a41e30(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61b98;

void FUN_140a428c0(RegisteredObject140a428c0* self)
{
    FUN_140a41e30(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61b98 = nullptr;
}
}   // namespace f4m_140a428c0

// @f4 0x140a428f0
namespace f4m_140a428f0 {
struct RegisteredObject140a428f0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a41ed0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61b88;

void FUN_140a428f0(RegisteredObject140a428f0* self)
{
    FUN_140a41ed0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61b88 = nullptr;
}
}   // namespace f4m_140a428f0

// @f4 0x140a42920
namespace f4m_140a42920 {
struct RegisteredObject140a42920 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a41f70(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61b70;

void FUN_140a42920(RegisteredObject140a42920* self)
{
    FUN_140a41f70(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61b70 = nullptr;
}
}   // namespace f4m_140a42920

// @f4 0x140a42950
namespace f4m_140a42950 {
template <class Event>
class BSTEventSource;

// Receiver of events of one type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Global engine events.  src: RTTI
struct BSTGlobalEvent
{
    struct KillSDMEvent;
};

// Singleton that listens for the global kill-singletons event; the instance pointer is cleared on destruction.
class KillSDMListener : public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    void FUN_140a42950();

    uint64_t unk08;
    uint8_t managed[0x10];  // 0x10
};

extern KillSDMListener* DAT_145a61ba8;

void FUN_140a42010(void* managed);

// Destructor body: tears down the managed part, then the sink base, then clears the instance pointer.
void KillSDMListener::FUN_140a42950()
{
    FUN_140a42010(managed);
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    DAT_145a61ba8 = 0;
}
}   // namespace f4m_140a42950

// @f4 0x140a42980
namespace f4m_140a42980 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61bb0;

struct EventSource140a42980 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a42980();
};
// BSTEventSource destructor.
void FUN_140a420b0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a42980::FUN_140a42980()
{
    FUN_140a420b0(source);
    vftable = DAT_142c4b900;
    DAT_145a61bb0 = NULL;
}
}   // namespace f4m_140a42980

// @f4 0x140a429b0
namespace f4m_140a429b0 {
struct EventSinkDispatch;
struct ShutdownListener
{
    const EventSinkDispatch* dispatch;
    void* registry;
};

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    ShutdownListener listener;
    EventSource source;

    void FUN_140a429b0();
};

extern const EventSinkDispatch DAT_142c4b900;
extern EventRegistry* DAT_145a61b90;

void FUN_140a42150(EventSource* source);

void EventRegistry::FUN_140a429b0()
{
    FUN_140a42150(&source);
    listener.dispatch = &DAT_142c4b900;
    DAT_145a61b90 = 0;
}
}   // namespace f4m_140a429b0

// @f4 0x140a429e0
namespace f4m_140a429e0 {
struct RegisteredObject140a429e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a421f0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61b80;

void FUN_140a429e0(RegisteredObject140a429e0* self)
{
    FUN_140a421f0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61b80 = nullptr;
}
}   // namespace f4m_140a429e0

// @f4 0x140a42a10
namespace f4m_140a42a10 {
struct RegisteredObject140a42a10 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a42290(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61bb8;

void FUN_140a42a10(RegisteredObject140a42a10* self)
{
    FUN_140a42290(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61bb8 = nullptr;
}
}   // namespace f4m_140a42a10

// @f4 0x140a42a40
namespace f4m_140a42a40 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61ba0;

struct EventSource140a42a40 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a42a40();
};
// BSTEventSource destructor.
void FUN_140a42330(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a42a40::FUN_140a42a40()
{
    FUN_140a42330(source);
    vftable = DAT_142c4b900;
    DAT_145a61ba0 = NULL;
}
}   // namespace f4m_140a42a40

// @f4 0x140a42a90
namespace f4m_140a42a90 {
uint64_t FUN_140a41b80(uint64_t);
uint64_t FUN_1420b9c80(uint64_t, uint64_t, uint64_t);

uint32_t FUN_140a42a90(uint64_t arg1)
{
    FUN_140a41b80((arg1 + 0x20));
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if (!((static_cast<uint8_t>((value2 >> 6)) & 1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
        FUN_1420b9c80(value4, arg1, value3);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    return 0;
}
}   // namespace f4m_140a42a90

// @f4 0x140a42af0
namespace f4m_140a42af0 {
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void FUN_140a42af0(OptionalStringPairF18* optional)
{
    if (optional->present) {
        FUN_141b41e60(&optional->second);
        FUN_141b41e60(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140a42af0

// @f4 0x140a42b20
namespace f4m_140a42b20 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void FUN_141b41e60(NiAVObject* object);

void FUN_140a42b20(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        FUN_141b41e60(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace f4m_140a42b20

// @f4 0x140a42b70
namespace f4m_140a42b70 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_140a42b70(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_140a42b70

// @f4 0x140a42ba0
namespace f4m_140a42ba0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

struct Pair_140a42ba0
{
    BSFixedString_FUN_141b41e60 first;      // 0x00
    BSFixedString_FUN_141b41e60 second;     // 0x08
};

struct Optional_140a42ba0
{
    Optional_140a42ba0* FUN_140a42ba0(const Optional_140a42ba0* other);
    void FUN_140a478c0(const Optional_140a42ba0* other);

    Pair_140a42ba0 pair;    // 0x00
    char pad10[8];
    bool engaged;           // 0x18
};

Optional_140a42ba0* Optional_140a42ba0::FUN_140a42ba0(const Optional_140a42ba0* other)
{
    if (other != this)
    {
        if (other->engaged)
        {
            FUN_140a478c0(other);
            return this;
        }
        if (engaged)
        {
            pair.second.~BSFixedString_FUN_141b41e60();
            pair.first.~BSFixedString_FUN_141b41e60();
            engaged = false;
        }
    }
    return this;
}
}   // namespace f4m_140a42ba0

// @f4 0x140a42bf0
namespace f4m_140a42bf0 {
extern "C" void FUN_141b41ed0(void* self);
extern "C" void FUN_141b41d70(void* self);
extern "C" void FUN_141b41e60(void* self);

struct Cls_140a42bf0 {
    uint8_t unk00[8];
    uint8_t flag08;
};

extern "C" Cls_140a42bf0* FUN_140a42bf0(Cls_140a42bf0* self, Cls_140a42bf0* other)
{
    if (other != self) {
        if (other->flag08 != 0) {
            if (self->flag08 != 0) {
                FUN_141b41ed0(self);
            } else {
                FUN_141b41d70(self);
                self->flag08 = 1;
            }
        } else if (self->flag08 != 0) {
            FUN_141b41e60(self);
            self->flag08 = 0;
        }
    }
    return self;
}
}   // namespace f4m_140a42bf0

// @f4 0x140a42c50
namespace f4m_140a42c50 {
// src: reasoned name. Two strings followed by three bytes.
struct TwoNamesThreeBytes {
    void* first;     // 00  string
    void* second;    // 08  string
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void FUN_141b41ed0(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings and
// the three bytes; returns the copy.
TwoNamesThreeBytes* FUN_140a42c50(TwoNamesThreeBytes* record, const TwoNamesThreeBytes* other)
{
    FUN_141b41ed0(&record->first, &other->first);
    FUN_141b41ed0(&record->second, &other->second);
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace f4m_140a42c50

// @f4 0x140a42f20
namespace f4m_140a42f20 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct ClearHUDMessagesEvent;

// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}

    BSTEventSink* FUN_140a42f20(uint32_t flags);
};

// Deleting destructor of the ClearHUDMessagesEvent sink: runs the destructor and frees the object when asked to.
template <>
BSTEventSink<ClearHUDMessagesEvent>* BSTEventSink<ClearHUDMessagesEvent>::FUN_140a42f20(uint32_t flags)
{
    this->BSTEventSink<ClearHUDMessagesEvent>::~BSTEventSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a42f20

// @f4 0x140a42f70
namespace f4m_140a42f70 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142d16700[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140a42f70 {
    const void* const* vftable;

    EventSink140a42f70* FUN_140a42f70(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140a42f70* EventSink140a42f70::FUN_140a42f70(uint32_t flags)
{
    vftable = DAT_142d16700;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140a42f70

// @f4 0x140a42fc0
namespace f4m_140a42fc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d166d0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a42fc0(void** self, uint32_t flags) {
    *self = DAT_142d166d0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a42fc0

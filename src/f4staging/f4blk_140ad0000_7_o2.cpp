// src/f4staging/f4blk_140ad0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140ad7070
namespace f4m_140ad7070 {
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

// src: RTTI (ShowingWideSubtitleEvent): the event; its value is one byte.
class ShowingWideSubtitleEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ShowingWideSubtitleEvent>>* DAT_145a601c8;  // where requests come from

void FUN_140ad9530(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void FUN_140ad7a40(BSTValueEventSource<ShowingWideSubtitleEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ShowingWideSubtitleEvent>::~BSTValueEventSource()
{
    if (DAT_145a601c8) {
        FUN_140ad9530(DAT_145a601c8->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        FUN_140ad7a40(this);
    }
}

// src: RTTI (BSTValueEventSource<ShowingWideSubtitleEvent>'s destructor, written out as a free function).
void FUN_140ad7070(BSTValueEventSource<ShowingWideSubtitleEvent>* source)
{
    source->BSTValueEventSource<ShowingWideSubtitleEvent>::~BSTValueEventSource();
}
}   // namespace f4m_140ad7070

// @f4 0x140ad7100
namespace f4m_140ad7100 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a66960;

struct EventSource140ad7100 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140ad7100();
};
// BSTEventSource destructor.
void FUN_140ad6db0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ad7100::FUN_140ad7100()
{
    FUN_140ad6db0(source);
    vftable = DAT_142c4b900;
    DAT_145a66960 = NULL;
}
}   // namespace f4m_140ad7100

// @f4 0x140ad7130
namespace f4m_140ad7130 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a66968;

struct EventSource140ad7130 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140ad7130();
};
// BSTEventSource destructor.
void FUN_140ad6e50(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140ad7130::FUN_140ad7130()
{
    FUN_140ad6e50(source);
    vftable = DAT_142c4b900;
    DAT_145a66968 = NULL;
}
}   // namespace f4m_140ad7130

// @f4 0x140ad7160
namespace f4m_140ad7160 {
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ad7160(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        FUN_141b427e0((arg0 + 0x8));
        FUN_141b427e0(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140ad7160

// @f4 0x140ad7190
namespace f4m_140ad7190 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b427e0(Object* obj);

void FUN_140ad7190(Object* obj)
{
    FUN_141b427e0(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b427e0(obj);
}
}   // namespace f4m_140ad7190

// @f4 0x140ad7280
namespace f4m_140ad7280 {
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
OptionalStringPair* FUN_140ad7280(OptionalStringPair* self, const OptionalStringPair* other)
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
}   // namespace f4m_140ad7280

// @f4 0x140ad7310
namespace f4m_140ad7310 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_141b42850(NiObject* object1, NiObject* object2);

NiObject* FUN_140ad7310(NiObject* object1, NiObject* object2)
{
    FUN_141b42850(object1, object2);
    FUN_141b42850(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_140ad7310

// @f4 0x140ad7420
namespace f4m_140ad7420 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19a80[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ad7420(void** self, uint32_t flags) {
    *self = DAT_142d19a80;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ad7420

// @f4 0x140ad7470
namespace f4m_140ad7470 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19ab0[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140ad7470(void** self, uint32_t flags) {
    *self = DAT_142d19ab0;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ad7470

// @f4 0x140ad74c0
namespace f4m_140ad74c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HUDSubtitleDisplayEvent;

// src: RTTI (BSTEventSink<HUDSubtitleDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ad74c0(unsigned int flags);
};

template <>
void* BSTEventSink<HUDSubtitleDisplayEvent>::FUN_140ad74c0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ad74c0

// @f4 0x140ad75c0
namespace f4m_140ad75c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ad6fe0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ad75c0(void* apArg1, int apArg2)
{
    FUN_140ad6fe0(apArg1, apArg2);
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
}   // namespace f4m_140ad75c0

// @f4 0x140ad7620
namespace f4m_140ad7620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ad7070(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ad7620(void* apArg1, int apArg2)
{
    FUN_140ad7070(apArg1, apArg2);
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
}   // namespace f4m_140ad7620

// @f4 0x140ad7680
namespace f4m_140ad7680 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a66960;

struct EventSource140ad7680 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140ad7680* FUN_140ad7680(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140ad6db0(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140ad7680* EventSource140ad7680::FUN_140ad7680(uint32_t flags)
{
    FUN_140ad6db0(source);
    vftable = DAT_142c4b900;
    DAT_145a66960 = NULL;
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
}   // namespace f4m_140ad7680

// @f4 0x140ad76f0
namespace f4m_140ad76f0 {
extern void* DAT_145a66968;
extern const void* const DAT_142c4b900[];
void FUN_140ad6e50(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDSubtitleDisplayEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDSubtitleDisplayEvent(void* object, uint32_t flags) {
    FUN_140ad6e50(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66968 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ad76f0

// @f4 0x140ad7760
namespace f4m_140ad7760 {
// FUN_140ad7760  // src: reasoned name from the call pattern (unregister/lock release)
void FUN_141b427e0(void* object);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, int c);

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

struct TaskObject {
    int unk00;
    int unk04;
    int unk08;
};

TaskObject* FUN_140ad7760(TaskObject* self, int flags)
{
    FUN_141b427e0(&self->unk08);
    FUN_141b427e0(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140ad7760

// @f4 0x140ad77d0
namespace f4m_140ad77d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ad71b0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ad77d0(void* apArg1, int apArg2)
{
    FUN_140ad71b0(apArg1, apArg2);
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
}   // namespace f4m_140ad77d0

// @f4 0x140ad7830
namespace f4m_140ad7830 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140ad7830(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140ad7830

// @f4 0x140ad7890
namespace f4m_140ad7890 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140ad7890(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140ad7890

// @f4 0x140ad78f0
namespace f4m_140ad78f0 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*));
}
}   // namespace f4m_140ad78f0

// @f4 0x140ad7930
namespace f4m_140ad7930 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDSubtitleDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDSubtitleDisplayEvent*));
}
}   // namespace f4m_140ad7930

// @f4 0x140ad7970
namespace f4m_140ad7970 {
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

extern Manager* DAT_145a60a38;
extern char DAT_145a60a50;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a1e4f0(void* table, char* name);
void FUN_140ad8220(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140ad7970(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a60a38)
            DAT_145a60a38 = FUN_140a1e4f0(&DAT_145a60a50, DAT_1458cec18 + 0x10);
        FUN_140ad8220(&DAT_145a60a38->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a60a38)
            DAT_145a60a38 = FUN_140a1e4f0(&DAT_145a60a50, DAT_1458cec18 + 0x10);
        FUN_140ad8220(&DAT_145a60a38->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140ad7970

// @f4 0x140ad7a40
namespace f4m_140ad7a40 {
// BSTOptional<bool>  // src: PDB 1.10.155
struct BSTOptionalBool {
    char value;      // +0x00
    bool hasValue;   // +0x01
};

// ShowingWideSubtitleEvent : BSTValueEvent<bool>  // src: PDB 1.10.155
struct ShowingWideSubtitleEvent {
    BSTOptionalBool OptionalValue;   // +0x00
};

// BSTValueEventSource<ShowingWideSubtitleEvent>  // src: PDB 1.10.155
struct ShowingWideSubtitleEventSource {
    void* vftable;                        // +0x00
    BSTOptionalBool OptionalValue;        // +0x08
    BSSpinLock DataLock;                  // +0x0C
};

extern unsigned __int64 DAT_1458cec18;
extern unsigned __int64 DAT_145a601c0;
extern unsigned char DAT_145a60240[];

void FUN_1400244d0(BSSpinLock* lock, bool wait);                       // BSSpinLock::Lock
unsigned __int64 FUN_140a04960(unsigned char* buffer, unsigned __int64 killer); // BSTGlobalEvent::EventSource ctor
void FUN_140ad8520(unsigned __int64 source, const ShowingWideSubtitleEvent* event); // BSTEventSource::Notify

// BSTValueEventSource<ShowingWideSubtitleEvent>::BroadcastEvent  // src: PDB 1.10.155
void FUN_140ad7a40(ShowingWideSubtitleEventSource* source)
{
    BSSpinLock* lock = &source->DataLock;
    FUN_1400244d0(lock, false);
    if (source->OptionalValue.hasValue) {
        ShowingWideSubtitleEvent event;
        event.OptionalValue.hasValue = true;
        event.OptionalValue.value = source->OptionalValue.value;
        unsigned __int64 sender = DAT_145a601c0;
        if (sender == 0) {
            sender = FUN_140a04960(DAT_145a60240, DAT_1458cec18 + 0x10);
            DAT_145a601c0 = sender;
        }
        FUN_140ad8520(sender + 0x10, &event);
    } else {
        ShowingWideSubtitleEvent event;
        event.OptionalValue.hasValue = false;
        unsigned __int64 sender = DAT_145a601c0;
        if (sender == 0) {
            sender = FUN_140a04960(DAT_145a60240, DAT_1458cec18 + 0x10);
            DAT_145a601c0 = sender;
        }
        FUN_140ad8520(sender + 0x10, &event);
    }
    if (lock != 0) {
        uint32_t count = lock->lockCount;
        uint32_t updated = count - 1;
        if (updated == 0) {
            lock->owningThread = updated;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount,
                                        static_cast<long>(updated), static_cast<long>(count));
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140ad7a40

// @f4 0x140ad7b10
namespace f4m_140ad7b10 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ad7b10

// @f4 0x140ad7b40
namespace f4m_140ad7b40 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDSubtitleDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ad7b40

// @f4 0x140ad7b70
namespace f4m_140ad7b70 {
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ad7b70(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x10));
    if (value1 != 0) {
        FUN_141b427e0((arg0 + 0x8));
        FUN_141b427e0(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140ad7b70

// @f4 0x140ad7ba0
namespace f4m_140ad7ba0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void FUN_140ad7970(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140ad7ba0(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140ad7970(source);
}
}   // namespace f4m_140ad7ba0

// @f4 0x140ad7c00
namespace f4m_140ad7c00 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void FUN_140ad7a40(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140ad7c00(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140ad7a40(source);
}
}   // namespace f4m_140ad7c00

// @f4 0x140ad7d40
namespace f4m_140ad7d40 {
struct FixedString140ad7d40 {
    const char* data;
};
// BSFixedString copy constructor.
void FUN_141b42770(FixedString140ad7d40* string, const FixedString140ad7d40* source);

// A pair of names and a "set" flag.
struct NamePair140ad7d40 {
    FixedString140ad7d40 first;   // 00
    FixedString140ad7d40 second;  // 08
    bool set;                     // 10
};

// Copy-construct the names of `source` into `pair` (when there is storage) and mark it set.
void FUN_140ad7d40(NamePair140ad7d40* pair, const NamePair140ad7d40* source)
{
    if (pair != NULL)
    {
        FUN_141b42770(&pair->first, &source->first);
        FUN_141b42770(&pair->second, &source->second);
    }
    pair->set = true;
}
}   // namespace f4m_140ad7d40

// @f4 0x140ad7dd0
namespace f4m_140ad7dd0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringValue {
    void* handle;  // 00
};

// src: reasoned name. An optional value made of two BSFixedStrings, and whether there is one.
struct OptionalPooledStringPair10 {
    PooledStringValue first;   // 00
    PooledStringValue second;  // 08
    bool present;              // 10
};

void FUN_141b427e0(PooledStringValue* string);  // BSFixedString's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases both
// strings (last first) and marks the optional empty.
void FUN_140ad7dd0(OptionalPooledStringPair10* optional)
{
    FUN_141b427e0(&optional->second);
    FUN_141b427e0(&optional->first);
    optional->present = false;
}
}   // namespace f4m_140ad7dd0

// @f4 0x140ad7e00
namespace f4m_140ad7e00 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent* g_145a66960;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDM::KillSDM()
{
    if (g_145a66960) {
        g_145a66960->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
        g_145a66960 = nullptr;
    }
}
}   // namespace f4m_140ad7e00

// @f4 0x140ad7e30
namespace f4m_140ad7e30 {
// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent* g_145a66968;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDM::KillSDM()
{
    if (g_145a66968) {
        g_145a66968->~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
        g_145a66968 = nullptr;
    }
}
}   // namespace f4m_140ad7e30

// @f4 0x140ad7e60
namespace f4m_140ad7e60 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent* g_145a66960;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEventSDMBase::KillSDM()
{
    if (g_145a66960) {
        g_145a66960->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDSubtitleDisplayEvent();
        g_145a66960 = nullptr;
    }
}
}   // namespace f4m_140ad7e60

// @f4 0x140ad7e90
namespace f4m_140ad7e90 {
// BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
};

extern BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent* g_145a66968;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDSubtitleDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDSubtitleDisplayEventSDMBase::KillSDM()
{
    if (g_145a66968) {
        g_145a66968->~BSTGlobalEvent_EventSourceHUDSubtitleDisplayEvent();
        g_145a66968 = nullptr;
    }
}
}   // namespace f4m_140ad7e90

// @f4 0x140ad7ec0
namespace f4m_140ad7ec0 {
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDSubtitleDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDSubtitleDisplayEvent*));
}
}   // namespace f4m_140ad7ec0

// @f4 0x140ad7ef0
namespace f4m_140ad7ef0 {
struct BSTEventSinkHUDSubtitleDisplayEvent;  // BSTEventSink<HUDSubtitleDisplayEvent>

// BSTArray<BSTEventSink<HUDSubtitleDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDSubtitleDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDSubtitleDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDSubtitleDisplayEvent*));
}
}   // namespace f4m_140ad7ef0

// @f4 0x140ad7f20
namespace f4m_140ad7f20 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ad7f20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140ad7f20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140ad7f20;
class Unknown140ad7f20;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ad7f20 {
public:
    virtual ~UnknownSink140ad7f20();
    virtual int ProcessEvent(const UnknownEvent140ad7f20* event, Unknown140ad7f20* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ad7f20 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ad7f20*> sinks;
    BSTArray<UnknownSink140ad7f20*> pendingRegisters;
    BSTArray<UnknownSink140ad7f20*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ad7f20(const UnknownEvent140ad7f20* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ad7f20::FUN_140ad7f20(const UnknownEvent140ad7f20* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140ad7f20

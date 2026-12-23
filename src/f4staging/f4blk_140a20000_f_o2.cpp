// src/f4staging/f4blk_140a20000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a2f010
namespace f4m_140a2f010 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a2f010 {
public:
    BSTEventSource_140a2f010();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a2f010::BSTEventSource_140a2f010() : notifying(false)
{
}
}   // namespace f4m_140a2f010

// @f4 0x140a2f080
namespace f4m_140a2f080 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140a2f080 {
public:
    BSTEventSource_140a2f080();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a2f080::BSTEventSource_140a2f080() : notifying(false)
{
}
}   // namespace f4m_140a2f080

// @f4 0x140a2f210
namespace f4m_140a2f210 {
// vtable of BSTValueEventSink<ExperienceMeterDisplayEvent> (src: RTTI)
extern const void* const DAT_142d156e0[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a2f210 {
    const void* const* vtable;
    SinkVtableSlot140a2f210() : vtable(DAT_142d156e0) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a2f210 {
    bool value;
    SinkFlag140a2f210() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a2f210 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a2f210() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<ExperienceMeterDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ExperienceMeterDisplayEvent {
public: // members
    BSTValueEventSink_ExperienceMeterDisplayEvent();

    SinkVtableSlot140a2f210 vtable;
    uint8_t value[12];
    SinkFlag140a2f210 hasValue;
    uint8_t pad15[3];
    SinkFlag140a2f210 pending;
    uint8_t pad19[3];
    SinkLock140a2f210 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a61110;
extern char* DAT_145a61118;
extern uint8_t DAT_145a61120[];
extern uint8_t DAT_145a61190[];
extern char* DAT_1458cec18;
char* FUN_140a2f380(void* storage, void* heap);
char* FUN_140a2f2d0(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a30400(void* source, BSTValueEventSink_ExperienceMeterDisplayEvent* sink);
void FUN_140a2fe80(void* source, BSTValueEventSink_ExperienceMeterDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ExperienceMeterDisplayEvent> (registers with the value event source)
BSTValueEventSink_ExperienceMeterDisplayEvent::BSTValueEventSink_ExperienceMeterDisplayEvent()
{
    char* source = DAT_145a61110;
    if (!source) {
        source = FUN_140a2f380(DAT_145a61120, DAT_1458cec18 + 0x10);
        DAT_145a61110 = source;
    }
    FUN_140a30400(source + 0x10, this);
    BSTValueEventSink_ExperienceMeterDisplayEvent* self = this;
    char* requests = DAT_145a61118;
    if (!requests) {
        requests = FUN_140a2f2d0(DAT_145a61190, DAT_1458cec18 + 0x10);
        DAT_145a61118 = requests;
    }
    FUN_140a2fe80(requests + 0x10, &self);
}
}   // namespace f4m_140a2f210

// @f4 0x140a2f490
namespace f4m_140a2f490 {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a2f490();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::FUN_140a2f490()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a2f490

// @f4 0x140a2f4d0
namespace f4m_140a2f4d0 {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a2f4d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkExperienceMeterDisplayEventPtrArray::FUN_140a2f4d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a2f4d0

// @f4 0x140a2f540
namespace f4m_140a2f540 {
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
    void FUN_140a2f540();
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

void ObjectStub::FUN_140a2f540()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a2f540

// @f4 0x140a2f5e0
namespace f4m_140a2f5e0 {
extern void FUN_141b10fc0(BSTArrayBase* base) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator* allocator) throw();

struct HeapArray140a2f5e0 {
    ~HeapArray140a2f5e0()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ArrayOwner140a2f5e0 {
public:
    ~ArrayOwner140a2f5e0() throw();

    void* unk00;
    HeapArray140a2f5e0 first;
    HeapArray140a2f5e0 second;
    HeapArray140a2f5e0 third;
};

// src: reasoned name (destroys the three member arrays)
ArrayOwner140a2f5e0::~ArrayOwner140a2f5e0() throw()
{
}
}   // namespace f4m_140a2f5e0

// @f4 0x140a2f6f0
namespace f4m_140a2f6f0 {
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

// src: RTTI (ExperienceMeterDisplayEvent): the event, seen only as its 0xc bytes.
class ExperienceMeterDisplayEvent {
public:
    char unk[0xc];
};

struct LazyResult;
extern LazyResult* DAT_145a61110;  // the event's value source (declared as elsewhere in this unit)

void FUN_140a306a0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// src: reasoned name. Forgets a sink's kept value as it goes out of scope.
struct KeptValueForget {
    ~KeptValueForget()
    {
        if (*present) {
            *present = false;
        }
    }

    bool* present;
};

// Takes the sink off the value source; the kept value is forgotten last.
template <>
inline BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink()
{
    KeptValueForget forget = { &hasValue };
    if (DAT_145a61110) {
        FUN_140a306a0(reinterpret_cast<BSTValueEventSourceSingleton<ExperienceMeterDisplayEvent>*>(DAT_145a61110)->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<ExperienceMeterDisplayEvent>'s destructor, written out as a free function).
void FUN_140a2f6f0(BSTValueEventSink<ExperienceMeterDisplayEvent>* sink)
{
    sink->BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink();
}
}   // namespace f4m_140a2f6f0

// @f4 0x140a2f740
namespace f4m_140a2f740 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61118;

struct EventSource140a2f740 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a2f740();
};
// BSTEventSource destructor.
void FUN_140a2f540(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a2f740::FUN_140a2f740()
{
    FUN_140a2f540(source);
    vftable = DAT_142c4b900;
    DAT_145a61118 = NULL;
}
}   // namespace f4m_140a2f740

// @f4 0x140a2f770
namespace f4m_140a2f770 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a61110;

struct EventSource140a2f770 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a2f770();
};
// BSTEventSource destructor.
void FUN_140a2f5e0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a2f770::FUN_140a2f770()
{
    FUN_140a2f5e0(source);
    vftable = DAT_142c4b900;
    DAT_145a61110 = NULL;
}
}   // namespace f4m_140a2f770

// @f4 0x140a2f870
namespace f4m_140a2f870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ExperienceMeterDisplayEvent;

// src: RTTI (BSTEventSink<ExperienceMeterDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a2f870(unsigned int flags);
};

template <>
void* BSTEventSink<ExperienceMeterDisplayEvent>::FUN_140a2f870(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a2f870

// @f4 0x140a2f8c0
namespace f4m_140a2f8c0 {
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

// src: RTTI (ExperienceMeterDisplayEvent): the event, seen only as its 0xc bytes.
class ExperienceMeterDisplayEvent {
public:
    char unk[0xc];
};

struct LazyResult;
extern LazyResult* DAT_145a61110;  // the event's value source (declared as elsewhere in this unit)

void FUN_140a306a0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink()
{
    if (DAT_145a61110) {
        FUN_140a306a0(reinterpret_cast<BSTValueEventSourceSingleton<ExperienceMeterDisplayEvent>*>(DAT_145a61110)->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ExperienceMeterDisplayEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ExperienceMeterDisplayEvent>* FUN_140a2f8c0(BSTValueEventSink<ExperienceMeterDisplayEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ExperienceMeterDisplayEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a2f8c0

// @f4 0x140a2f950
namespace f4m_140a2f950 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a61118;

struct EventSource140a2f950 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a2f950* FUN_140a2f950(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a2f540(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a2f950* EventSource140a2f950::FUN_140a2f950(uint32_t flags)
{
    FUN_140a2f540(source);
    vftable = DAT_142c4b900;
    DAT_145a61118 = NULL;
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
}   // namespace f4m_140a2f950

// @f4 0x140a2f9c0
namespace f4m_140a2f9c0 {
extern void* DAT_145a61110;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a2f5e0(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a2f9c0(EventSinkObject* object, uint32_t flags)
{
    FUN_140a2f5e0(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a61110 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a2f9c0

// @f4 0x140a2fa30
namespace f4m_140a2fa30 {
void FUN_140a2e510(void* object);
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: reasoned name (scalar deleting destructor: runs the destructor, then returns the block to the pool)
void* PooledObject140a2fa30_DeletingDestructor(void* object, unsigned int flags)
{
    FUN_140a2e510(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a2fa30

// @f4 0x140a2fa90
namespace f4m_140a2fa90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a2fa90(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a2fa90

// @f4 0x140a2faf0
namespace f4m_140a2faf0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a2faf0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a2faf0

// @f4 0x140a2fb50
namespace f4m_140a2fb50 {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent*));
}
}   // namespace f4m_140a2fb50

// @f4 0x140a2fb90
namespace f4m_140a2fb90 {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkExperienceMeterDisplayEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkExperienceMeterDisplayEvent*));
}
}   // namespace f4m_140a2fb90

// @f4 0x140a2fbd0
namespace f4m_140a2fbd0 {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2fbd0

// @f4 0x140a2fc00
namespace f4m_140a2fc00 {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkExperienceMeterDisplayEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a2fc00

// @f4 0x140a2fd60
namespace f4m_140a2fd60 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent* g_145a61118;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSingleton::KillSDM()
{
    if (g_145a61118) {
        g_145a61118->~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
        g_145a61118 = nullptr;
    }
}
}   // namespace f4m_140a2fd60

// @f4 0x140a2fd90
namespace f4m_140a2fd90 {
// BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent* g_145a61110;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSingleton::KillSDM()
{
    if (g_145a61110) {
        g_145a61110->~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
        g_145a61110 = nullptr;
    }
}
}   // namespace f4m_140a2fd90

// @f4 0x140a2fdc0
namespace f4m_140a2fdc0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent* g_145a61118;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEventSDMBase::KillSDM()
{
    if (g_145a61118) {
        g_145a61118->~BSTGlobalEvent_EventSourceBSTValueRequestEventExperienceMeterDisplayEvent();
        g_145a61118 = nullptr;
    }
}
}   // namespace f4m_140a2fdc0

// @f4 0x140a2fdf0
namespace f4m_140a2fdf0 {
// BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
};

extern BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent* g_145a61110;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExperienceMeterDisplayEvent>>>>
struct BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExperienceMeterDisplayEventSDMBase::KillSDM()
{
    if (g_145a61110) {
        g_145a61110->~BSTGlobalEvent_EventSourceExperienceMeterDisplayEvent();
        g_145a61110 = nullptr;
    }
}
}   // namespace f4m_140a2fdf0

// @f4 0x140a2fe20
namespace f4m_140a2fe20 {
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent;  // BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExperienceMeterDisplayEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventExperienceMeterDisplayEvent*));
}
}   // namespace f4m_140a2fe20

// @f4 0x140a2fe50
namespace f4m_140a2fe50 {
struct BSTEventSinkExperienceMeterDisplayEvent;  // BSTEventSink<ExperienceMeterDisplayEvent>

// BSTArray<BSTEventSink<ExperienceMeterDisplayEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExperienceMeterDisplayEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkExperienceMeterDisplayEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkExperienceMeterDisplayEvent*));
}
}   // namespace f4m_140a2fe50

// @f4 0x140a2fe80
namespace f4m_140a2fe80 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a2fe80Functor {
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
        Unknown140a2fe80Functor functor;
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

class UnknownEvent140a2fe80;
class Unknown140a2fe80;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a2fe80 {
public:
    virtual ~UnknownSink140a2fe80();
    virtual int ProcessEvent(const UnknownEvent140a2fe80* event, Unknown140a2fe80* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a2fe80 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a2fe80*> sinks;
    BSTArray<UnknownSink140a2fe80*> pendingRegisters;
    BSTArray<UnknownSink140a2fe80*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a2fe80(const UnknownEvent140a2fe80* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a2fe80::FUN_140a2fe80(const UnknownEvent140a2fe80* event)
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
}   // namespace f4m_140a2fe80

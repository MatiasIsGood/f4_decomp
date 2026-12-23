// src/f4staging/f4blk_140a30000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x140a35020
namespace f4m_140a35020 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a35020(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a35020

// @f4 0x140a35070
namespace f4m_140a35070 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a35070(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a35070

// @f4 0x140a350c0
namespace f4m_140a350c0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a356b0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a613b0;   // the static object
extern LazyResult* DAT_145a61338;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a350c0(LazyArgument* argument)
{
    if (!DAT_145a61338) {
        DAT_145a61338 = FUN_140a356b0(&DAT_145a613b0, argument);
    }
}
}   // namespace f4m_140a350c0

// @f4 0x140a350f0
namespace f4m_140a350f0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a35760(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61340;   // the static object
extern LazyResult* DAT_145a61330;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a350f0(LazyArgument* argument)
{
    if (!DAT_145a61330) {
        DAT_145a61330 = FUN_140a35760(&DAT_145a61340, argument);
    }
}
}   // namespace f4m_140a350f0

// @f4 0x140a35120
namespace f4m_140a35120 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a356b0(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a613b0;   // the static object
extern LazyResult* DAT_145a61338;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a35120(LazyArgument* argument)
{
    if (!DAT_145a61338) {
        DAT_145a61338 = FUN_140a356b0(&DAT_145a613b0, argument);
    }
}
}   // namespace f4m_140a35120

// @f4 0x140a35150
namespace f4m_140a35150 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a35760(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a61340;   // the static object
extern LazyResult* DAT_145a61330;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a35150(LazyArgument* argument)
{
    if (!DAT_145a61330) {
        DAT_145a61330 = FUN_140a35760(&DAT_145a61340, argument);
    }
}
}   // namespace f4m_140a35150

// @f4 0x140a35180
namespace f4m_140a35180 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a35180(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a35180

// @f4 0x140a351e0
namespace f4m_140a351e0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a351e0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a351e0

// @f4 0x140a35240
namespace f4m_140a35240 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a35240(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a35240

// @f4 0x140a352a0
namespace f4m_140a352a0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a352a0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a352a0

// @f4 0x140a35300
namespace f4m_140a35300 {
struct Manager140a35300 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a35300 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a35300* DAT_145a61338;
extern Source140a35300* DAT_1458cec18;
extern char DAT_145a613b0[];
Manager140a35300* FUN_140a356b0(void* storage, void* source);
void FUN_140a36260(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a35300(void* item)
{
    Manager140a35300* manager = DAT_145a61338;
    if (manager == NULL)
    {
        manager = FUN_140a356b0(DAT_145a613b0, DAT_1458cec18->data);
        DAT_145a61338 = manager;
    }
    FUN_140a36260(manager->items, item);
}
}   // namespace f4m_140a35300

// @f4 0x140a353c0
namespace f4m_140a353c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a353c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a353c0

// @f4 0x140a353e0
namespace f4m_140a353e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a353e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a353e0

// @f4 0x140a35430
namespace f4m_140a35430 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A35430 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A35430();
};

// Starts unlocked with empty lists.
LockedLists140A35430::LockedLists140A35430() : flag(false)
{
}
}   // namespace f4m_140a35430

// @f4 0x140a354a0
namespace f4m_140a354a0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A354A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A354A0();
};

// Starts unlocked with empty lists.
LockedLists140A354A0::LockedLists140A354A0() : flag(false)
{
}
}   // namespace f4m_140a354a0

// @f4 0x140a355f0
namespace f4m_140a355f0 {
// Value event DisplayFatigueWarningEvent.  src: RTTI
class DisplayFatigueWarningEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a61330;
extern GlobalEventSourceHolder* DAT_145a61338;
extern char DAT_145a61340[];
extern char DAT_145a613b0[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a35760(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a356b0(void* buffer, void* manager);
void FUN_140a36750(void* source, BSTEventSink<DisplayFatigueWarningEvent>* sink);
void FUN_140a36260(void* source, BSTValueRequestEvent<DisplayFatigueWarningEvent>* event);

template <>
BSTValueEventSink<DisplayFatigueWarningEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a61330;
    if (!holder) {
        holder = FUN_140a35760(DAT_145a61340, DAT_1458cec18 + 0x10);
        DAT_145a61330 = holder;
    }
    FUN_140a36750(holder->source, this);

    BSTValueRequestEvent<DisplayFatigueWarningEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a61338;
    if (!requestHolder) {
        requestHolder = FUN_140a356b0(DAT_145a613b0, DAT_1458cec18 + 0x10);
        DAT_145a61338 = requestHolder;
    }
    FUN_140a36260(requestHolder->source, &request);
}
}   // namespace f4m_140a355f0

// @f4 0x140a35840
namespace f4m_140a35840 {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a35840();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::FUN_140a35840()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a35840

// @f4 0x140a35880
namespace f4m_140a35880 {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a35880();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDisplayFatigueWarningEventPtrArray::FUN_140a35880()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a35880

// @f4 0x140a358f0
namespace f4m_140a358f0 {
void FUN_141b111f0(BSTArrayHeapAllocator* storage);
void FUN_141b10fc0(BSTArrayBase* count);
void FUN_141b11250(BSTArrayHeapAllocator* storage);

struct Array
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;

    void Release()
    {
        if (storage.data)
        {
            FUN_141b111f0(&storage);
            count.size = 0;
        }
        FUN_141b10fc0(&count);
        FUN_141b11250(&storage);
    }
};

struct ArraySet
{
    const void* dispatch;
    Array primary;
    Array secondary;
    Array tertiary;

    void FUN_140a358f0();
};

void ArraySet::FUN_140a358f0()
{
    tertiary.Release();
    secondary.Release();
    primary.Release();
}
}   // namespace f4m_140a358f0

// @f4 0x140a35990
namespace f4m_140a35990 {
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
    void FUN_140a35990();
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

void ObjectStub::FUN_140a35990()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a35990

// @f4 0x140a35a90
namespace f4m_140a35a90 {
// BSTValueEventSink<DisplayFatigueWarningEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_DisplayFatigueWarningEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<DisplayFatigueWarningEvent> and of its base BSTEventSink<DisplayFatigueWarningEvent> (src: RTTI)
extern const void* const DAT_142d15a78[];
extern const void* const DAT_142d15a60[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a61330;
// BSTEventSource<DisplayFatigueWarningEvent>::UnregisterSink
void FUN_140a369c0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<DisplayFatigueWarningEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_DisplayFatigueWarningEvent(BSTValueEventSink_DisplayFatigueWarningEvent* sink)
{
    sink->vtable = DAT_142d15a78;
    if (DAT_145a61330) {
        FUN_140a369c0(DAT_145a61330 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d15a60;
}
}   // namespace f4m_140a35a90

// @f4 0x140a35ae0
namespace f4m_140a35ae0 {
struct RegisteredObject140a35ae0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a358f0(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61338;

void FUN_140a35ae0(RegisteredObject140a35ae0* self)
{
    FUN_140a358f0(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61338 = nullptr;
}
}   // namespace f4m_140a35ae0

// @f4 0x140a35b10
namespace f4m_140a35b10 {
struct RegisteredObject140a35b10 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140a35990(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a61330;

void FUN_140a35b10(RegisteredObject140a35b10* self)
{
    FUN_140a35990(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a61330 = nullptr;
}
}   // namespace f4m_140a35b10

// @f4 0x140a35ca0
namespace f4m_140a35ca0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class DisplayFatigueWarningEvent;

// src: RTTI (BSTEventSink<DisplayFatigueWarningEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a35ca0(unsigned int flags);
};

template <>
void* BSTEventSink<DisplayFatigueWarningEvent>::FUN_140a35ca0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a35ca0

// @f4 0x140a35cf0
namespace f4m_140a35cf0 {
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

// src: RTTI (DisplayFatigueWarningEvent): the event; its value is one byte.
class DisplayFatigueWarningEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<DisplayFatigueWarningEvent>* DAT_145a61330;  // the event's value source

void FUN_140a369c0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<DisplayFatigueWarningEvent>::~BSTValueEventSink()
{
    if (DAT_145a61330) {
        FUN_140a369c0(DAT_145a61330->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<DisplayFatigueWarningEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<DisplayFatigueWarningEvent>* FUN_140a35cf0(BSTValueEventSink<DisplayFatigueWarningEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<DisplayFatigueWarningEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a35cf0

// @f4 0x140a35d80
namespace f4m_140a35d80 {
extern void* DAT_145a61338;
extern const void* const DAT_142c4b900[];
void FUN_140a358f0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventDisplayFatigueWarningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventDisplayFatigueWarningEvent(void* object, uint32_t flags) {
    FUN_140a358f0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61338 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a35d80

// @f4 0x140a35df0
namespace f4m_140a35df0 {
extern void* DAT_145a61330;
extern const void* const DAT_142c4b900[];
void FUN_140a35990(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfDisplayFatigueWarningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfDisplayFatigueWarningEvent(void* object, uint32_t flags) {
    FUN_140a35990(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61330 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a35df0

// @f4 0x140a35e60
namespace f4m_140a35e60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a35b50(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a35e60(void* apArg1, int apArg2)
{
    FUN_140a35b50(apArg1, apArg2);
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
}   // namespace f4m_140a35e60

// @f4 0x140a35ec0
namespace f4m_140a35ec0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a35ec0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a35ec0

// @f4 0x140a35f20
namespace f4m_140a35f20 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a35f20(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a35f20

// @f4 0x140a35f80
namespace f4m_140a35f80 {
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent;  // BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DisplayFatigueWarningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventDisplayFatigueWarningEvent*));
}
}   // namespace f4m_140a35f80

// @f4 0x140a35fc0
namespace f4m_140a35fc0 {
struct BSTEventSinkDisplayFatigueWarningEvent;  // BSTEventSink<DisplayFatigueWarningEvent>

// BSTArray<BSTEventSink<DisplayFatigueWarningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisplayFatigueWarningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDisplayFatigueWarningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDisplayFatigueWarningEvent*));
}
}   // namespace f4m_140a35fc0

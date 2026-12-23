// src/f4staging/f4blk_140a80000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include <new>

// @f4 0x140a8d120
namespace f4m_140a8d120 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a8d120(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a8d120

// @f4 0x140a8d170
namespace f4m_140a8d170 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ControlsRemappedEvent;

// src: RTTI (BSTEventSink<ControlsRemappedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a8d170(unsigned int flags);
};

template <>
void* BSTEventSink<ControlsRemappedEvent>::FUN_140a8d170(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a8d170

// @f4 0x140a8d1c0
namespace f4m_140a8d1c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class QuickContainerStateEvent;

// src: RTTI (BSTEventSink<QuickContainerStateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a8d1c0(unsigned int flags);
};

template <>
void* BSTEventSink<QuickContainerStateEvent>::FUN_140a8d1c0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a8d1c0

// @f4 0x140a8d210
namespace f4m_140a8d210 {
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

// src: RTTI (ControlsRemappedEvent): the event; its value is one byte.
class ControlsRemappedEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ControlsRemappedEvent>* DAT_145a65870;  // the event's value source

void FUN_140a8f3e0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ControlsRemappedEvent>::~BSTValueEventSink()
{
    if (DAT_145a65870) {
        FUN_140a8f3e0(DAT_145a65870->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ControlsRemappedEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ControlsRemappedEvent>* FUN_140a8d210(BSTValueEventSink<ControlsRemappedEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ControlsRemappedEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a8d210

// @f4 0x140a8d2a0
namespace f4m_140a8d2a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a8cca0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a8d2a0(void* apArg1, int apArg2)
{
    FUN_140a8cca0(apArg1, apArg2);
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
}   // namespace f4m_140a8d2a0

// @f4 0x140a8d300
namespace f4m_140a8d300 {
extern void* DAT_145a65878;
extern const void* const DAT_142c4b900[];
void FUN_140a8c860(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventControlsRemappedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventControlsRemappedEvent(void* object, uint32_t flags) {
    FUN_140a8c860(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65878 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a8d300

// @f4 0x140a8d370
namespace f4m_140a8d370 {
extern void* DAT_145a65860;
extern const void* const DAT_142c4b900[];
void FUN_140a8c900(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventQuickContainerStateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventQuickContainerStateEvent(void* object, uint32_t flags) {
    FUN_140a8c900(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65860 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a8d370

// @f4 0x140a8d3e0
namespace f4m_140a8d3e0 {
extern void* DAT_145a65870;
extern const void* const DAT_142c4b900[];
void FUN_140a8c9a0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfControlsRemappedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfControlsRemappedEvent(void* object, uint32_t flags) {
    FUN_140a8c9a0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65870 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a8d3e0

// @f4 0x140a8d450
namespace f4m_140a8d450 {
extern void* DAT_145a65868;
extern const void* const DAT_142c4b900[];
void FUN_140a8ca40(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfQuickContainerStateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfQuickContainerStateEvent(void* object, uint32_t flags) {
    FUN_140a8ca40(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65868 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a8d450

// @f4 0x140a8d550
namespace f4m_140a8d550 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a8a4d0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a8d550(void* apArg1, int apArg2)
{
    FUN_140a8a4d0(apArg1, apArg2);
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
}   // namespace f4m_140a8d550

// @f4 0x140a8d5b0
namespace f4m_140a8d5b0 {
// Scalar deleting destructor shape: runs the destructor and, when bit 0 of the flags is set, returns the object's
// memory to the pooled heap.

struct DeletePool140a8d5b0
{
	void FUN_141b0f450(int32_t* a_initState);
	void FUN_141b0f2e0(void* a_memory, int32_t a_flags);
};

extern DeletePool140a8d5b0 DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct PooledObject140a8d5b0
{
	void FUN_141b427e0();
	PooledObject140a8d5b0* FUN_140a8d5b0(uint32_t a_flags);

	uint64_t unk00;  // 00
};

PooledObject140a8d5b0* PooledObject140a8d5b0::FUN_140a8d5b0(uint32_t a_flags)
{
	FUN_141b427e0();
	if (a_flags & 1) {
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(this, 0);
	}
	return this;
}
}   // namespace f4m_140a8d5b0

// @f4 0x140a8d610
namespace f4m_140a8d610 {
extern "C" void FUN_141b427e0(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_140a8c770(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140a8d610 {
    virtual ~Cls_140a8d610();
    void operator delete(void* ptr);
};

extern "C" void* FUN_140a8d610(Cls_140a8d610* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_141b427e0(p + 0xA0);
    FUN_141b41e60(p + 0x98);
    FUN_141b427e0(p + 0x90);
    FUN_140a8c770(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140a8d610

// @f4 0x140a8d690
namespace f4m_140a8d690 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a8d690(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a8d690

// @f4 0x140a8d6f0
namespace f4m_140a8d6f0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a8d6f0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a8d6f0

// @f4 0x140a8d750
namespace f4m_140a8d750 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a8d750(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a8d750

// @f4 0x140a8d7b0
namespace f4m_140a8d7b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a8d7b0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a8d7b0

// @f4 0x140a8d810
namespace f4m_140a8d810 {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventControlsRemappedEvent*));
}
}   // namespace f4m_140a8d810

// @f4 0x140a8d850
namespace f4m_140a8d850 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventQuickContainerStateEvent*));
}
}   // namespace f4m_140a8d850

// @f4 0x140a8d890
namespace f4m_140a8d890 {
struct BSTEventSinkControlsRemappedEvent;  // BSTEventSink<ControlsRemappedEvent>

// BSTArray<BSTEventSink<ControlsRemappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkControlsRemappedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkControlsRemappedEvent*));
}
}   // namespace f4m_140a8d890

// @f4 0x140a8d8d0
namespace f4m_140a8d8d0 {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkQuickContainerStateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkQuickContainerStateEvent*));
}
}   // namespace f4m_140a8d8d0

// @f4 0x140a8d910
namespace f4m_140a8d910 {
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

// A small array keeping up to 0x118 bytes inline (count after the inline space).
struct SmallArray118 : public BSTSmallArrayHeapAllocator<0x118>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x38-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_140a8d910(SmallArray118* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x118>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x38);
}
}   // namespace f4m_140a8d910

// @f4 0x140a8d950
namespace f4m_140a8d950 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140a8d950(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 280); }
}   // namespace f4m_140a8d950

// @f4 0x140a8d960
namespace f4m_140a8d960 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_140a8d960(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x118);
}
}   // namespace f4m_140a8d960

// @f4 0x140a8d970
namespace f4m_140a8d970 {
struct BSTEventSinkBSTValueRequestEventControlsRemappedEvent;  // BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ControlsRemappedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventControlsRemappedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a8d970

// @f4 0x140a8d9a0
namespace f4m_140a8d9a0 {
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEvent;  // BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventQuickContainerStateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a8d9a0

// @f4 0x140a8d9d0
namespace f4m_140a8d9d0 {
struct BSTEventSinkControlsRemappedEvent;  // BSTEventSink<ControlsRemappedEvent>

// BSTArray<BSTEventSink<ControlsRemappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkControlsRemappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkControlsRemappedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a8d9d0

// @f4 0x140a8da00
namespace f4m_140a8da00 {
struct BSTEventSinkQuickContainerStateEvent;  // BSTEventSink<QuickContainerStateEvent>

// BSTArray<BSTEventSink<QuickContainerStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkQuickContainerStateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a8da00

// @f4 0x140a8da30
namespace f4m_140a8da30 {
// FUN_140a8da30: clears a small array (inline buffer of 0x118 bytes): destroys all elements,
// frees a heap block when asked, and sets the size to zero.

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* Buffer() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(storage.local) : storage.heap; }
    void FUN_141b11be0();

    uint32_t capacityAndFlag;
    unsigned char pad04[0x4];
    union
    {
        void* heap;
        unsigned char local[N];
    } storage;
};

struct SmallRecordArray
{
    void FUN_140a8da30(bool a_freeMemory);
    void FUN_140a8de90(uint32_t a_first, uint32_t a_count);

    BSTSmallArrayHeapAllocator<0x118> allocator;
    BSTArrayBase base;
};

void SmallRecordArray::FUN_140a8da30(bool a_freeMemory)
{
    void* buffer = allocator.Buffer();
    if (buffer) {
        FUN_140a8de90(0, base.size);
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140a8da30

// @f4 0x140a8da90
namespace f4m_140a8da90 {
extern "C" {
void FUN_141b427e0(void* elem);
void FUN_141b11be0(void* arr);
}

struct _Elem_140a8da90 {
    uint8_t raw[0x18];
    ~_Elem_140a8da90() { FUN_141b427e0(this); }
};

struct _SmallArr_140a8da90 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x78];
    };
    uint32_t size;

    _Elem_140a8da90* Data() {
        return local ? (_Elem_140a8da90*)inlineBuf : (_Elem_140a8da90*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140a8da90* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140a8da90();
            ++p;
        }
    }

    void ClearElements_140a8da90(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140a8da90::ClearElements_140a8da90(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140a8da90* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            FUN_141b11be0(this);
        }
        size = 0;
    }
}
}   // namespace f4m_140a8da90

// @f4 0x140a8db20
namespace f4m_140a8db20 {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct OptionalStringRecord {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool present;      // B8
};

void FUN_141b427e0(void* string);  // BSFixedString's destructor
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)
void FUN_140a8c770(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's reset, written out as a free function). When it holds a value,
// destroys the three strings (last first) and the base part, then marks it empty.
void FUN_140a8db20(OptionalStringRecord* optional)
{
    if (optional->present) {
        FUN_141b427e0(&optional->stringA0);
        FUN_141b41e60(&optional->string98);
        FUN_141b427e0(&optional->string90);
        FUN_140a8c770(optional);
        optional->present = false;
    }
}
}   // namespace f4m_140a8db20

// @f4 0x140a8db70
namespace f4m_140a8db70 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink_140a8db70<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink_140a8db70 {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink_140a8db70::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    FUN_1400244d0(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a8db70

// @f4 0x140a8dd10
namespace f4m_140a8dd10 {
struct QuickContainerStateData
{
    QuickContainerStateData() throw() {}
    QuickContainerStateData(const QuickContainerStateData& rhs);
    void* data[0x17];
};

template <class T>
class BSTOptional
{
public:
    BSTOptional() throw() : bHasValue(false) {}
    BSTOptional(const BSTOptional& aRhs) throw() : bHasValue(false)
    {
        if (aRhs.bHasValue)
        {
            new (&Value) T(aRhs.Value);
            bHasValue = true;
        }
    }

    T Value;
    bool bHasValue;
};

struct QuickContainerStateEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event>
{
public:
    class BSTEventValueData
    {
    public:
        BSTOptional<QuickContainerStateData> OptionalValue;
        bool EventReceived;
    };

    BSTEventValueData CopyEventData() const;

    BSTEventValueData EventDataStruct;  // 0x08
    BSSpinLock DataLock;                // 0xd0
};

// src: PC_PDB_2019 0x140a8dd10
template <>
BSTValueEventSink<QuickContainerStateEvent>::BSTEventValueData BSTValueEventSink<QuickContainerStateEvent>::CopyEventData() const
{
    BSAutoLock<BSSpinLock> lock(const_cast<BSSpinLock&>(DataLock));
    BSTEventValueData data = EventDataStruct;
    return data;
}
}   // namespace f4m_140a8dd10

// @f4 0x140a8ddb0
namespace f4m_140a8ddb0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct OptionalPlacedFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void FUN_140a8f960(OptionalPlacedFb8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void FUN_140a8ddb0(OptionalPlacedFb8* optional)
{
    if (optional) {
        FUN_140a8f960(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140a8ddb0

// @f4 0x140a8dde0
namespace f4m_140a8dde0 {
class ForwardTarget;

void* FUN_141b11be0(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* FUN_140a8dde0(ForwardOwner8* owner)
{
    return FUN_141b11be0(owner->target);
}
}   // namespace f4m_140a8dde0

// @f4 0x140a8ddf0
namespace f4m_140a8ddf0 {
void FUN_141b11be0();

void FUN_140a8ddf0(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140a8ddf0

// @f4 0x140a8de00
namespace f4m_140a8de00 {
void FUN_141b11be0();

void FUN_140a8de00(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140a8de00

// @f4 0x140a8de10
namespace f4m_140a8de10 {
struct Object_140a8de10
{
    virtual void Call(uint32_t flags); // slot 0

    void FUN_140a8de10();
};

// Calls virtual function 0 with 0.
void Object_140a8de10::FUN_140a8de10()
{
    Call(0);
}
}   // namespace f4m_140a8de10

// @f4 0x140a8de20
namespace f4m_140a8de20 {
// FUN_140a8de20: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140a8de20 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140a8de20();
};

void Object_140a8de20::FUN_140a8de20()
{
    Unk00(0);
}
}   // namespace f4m_140a8de20

// @f4 0x140a8de30
namespace f4m_140a8de30 {
// FUN_140a8de30: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140a8de30 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140a8de30();
};

void Object_140a8de30::FUN_140a8de30()
{
    Unk00(0);
}
}   // namespace f4m_140a8de30

// @f4 0x140a8de40
namespace f4m_140a8de40 {
// FUN_140a8de40: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140a8de40 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140a8de40();
};

void Object_140a8de40::FUN_140a8de40()
{
    Unk00(0);
}
}   // namespace f4m_140a8de40

// @f4 0x140a8de50
namespace f4m_140a8de50 {
// Does nothing (an empty override or callback).
void FUN_140a8de50()
{
}
}   // namespace f4m_140a8de50

// @f4 0x140a8de60
namespace f4m_140a8de60 {
// Does nothing (an empty override or callback).
void FUN_140a8de60()
{
}
}   // namespace f4m_140a8de60

// @f4 0x140a8de70
namespace f4m_140a8de70 {
// Does nothing (an empty override or callback).
void FUN_140a8de70()
{
}
}   // namespace f4m_140a8de70

// @f4 0x140a8de80
namespace f4m_140a8de80 {
// Does nothing (an empty override or callback).
void FUN_140a8de80()
{
}
}   // namespace f4m_140a8de80

// @f4 0x140a8de90
namespace f4m_140a8de90 {
struct VObject {
    virtual void Unk_00(int);
};

void FUN_141b10fc0(__int64);
void FUN_141b111f0(__int64);
void FUN_141b11250(__int64);
void FUN_1420b9c80(__int64, __int64, __int64);

void FUN_140a8de90(__int64 obj, int value, int value2)
{
    __int64 value3;
    __int64 count;
    __int64 cursor2;
    __int64 cursor3;
    unsigned int value4;
    __int64 count2;
    __int64 ptr;
    if ((*(int*)obj & (-2147483647 - 1)) != 0) {
        value3 = obj + 8;
    } else {
        value3 = *(__int64*)((char*)obj + 8);
    }
    __int64 cursor = (__int64)(unsigned int)value * 56 + value3;
    if (value2 != (unsigned int)0) {
        count = (unsigned int)value2;
        cursor2 = cursor + 32;
        do {
            cursor3 = *(__int64*)cursor2;
            if (cursor3 != 0) {
                value4 = *(int*)((char*)cursor2 + 0x10);
                if (value4 != 0) {
                    count2 = value4;
                    do {
                        ptr = *(__int64*)cursor3;
                        if (ptr != 0) {
                            ((VObject*)ptr)->Unk_00(1);
                        }
                        cursor3 += 8;
                        --count2;
                    } while (count2 != 0);
                }
                FUN_141b111f0(cursor2);
                *(int*)((char*)cursor2 + 0x10) = (unsigned int)(__int64)(unsigned int)0;
            }
            FUN_141b10fc0(cursor2 + 16);
            FUN_141b11250(cursor2);
            if (((unsigned char)((unsigned int)*(int*)((char*)cursor2 - 0x18) >> 6) & 1) != 0) {
                FUN_1420b9c80(*(__int64*)cursor, cursor, *(__int64*)((char*)cursor2 - 0x10));
                *(__int64*)cursor = 0;
            }
            *(int*)((char*)cursor2 - 0x18) = (unsigned int)(__int64)(unsigned int)0;
            cursor2 += 56;
            cursor += 56;
            --count;
        } while (count != 0);
    }
}
}   // namespace f4m_140a8de90

// @f4 0x140a8df80
namespace f4m_140a8df80 {
class BSFixedStringCS {
    const char* data;
};
extern void FUN_141b427e0(BSFixedStringCS* itemName);

class InventoryItemDisplayData {
public:
    BSFixedStringCS itemName;
    unsigned int itemCount;
    unsigned int equipState;
    unsigned int filterFlag;
    bool isLegendary;
    bool isFavorite;
    bool isTaggedForSearch;
    bool isBetterThanEquippedItem;
};

template <unsigned int N> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>
    : public BSTSmallArrayHeapAllocator<120>, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140a8df80
void BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef InventoryItemDisplayData Item;
    void* data = (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        FUN_141b427e0(&item[i].itemName);
}
}   // namespace f4m_140a8df80

// @f4 0x140a8dfd0
namespace f4m_140a8dfd0 {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct OptionalStringRecord {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool present;      // B8
};

void FUN_141b427e0(void* string);  // BSFixedString's destructor
void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)
void FUN_140a8c770(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Destroys the
// three strings (last first) and the base part, then marks the optional empty.
void FUN_140a8dfd0(OptionalStringRecord* optional)
{
    FUN_141b427e0(&optional->stringA0);
    FUN_141b41e60(&optional->string98);
    FUN_141b427e0(&optional->string90);
    FUN_140a8c770(optional);
    optional->present = false;
}
}   // namespace f4m_140a8dfd0

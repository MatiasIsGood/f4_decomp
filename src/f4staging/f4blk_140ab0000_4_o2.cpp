// src/f4staging/f4blk_140ab0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140ab4040
namespace f4m_140ab4040 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HUDRolloverStateEvent;

// src: RTTI (BSTEventSink<HUDRolloverStateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ab4040(unsigned int flags);
};

template <>
void* BSTEventSink<HUDRolloverStateEvent>::FUN_140ab4040(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ab4040

// @f4 0x140ab4090
namespace f4m_140ab4090 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MultiActivateUseRolloverEvent;

// src: RTTI (BSTEventSink<MultiActivateUseRolloverEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140ab4090(unsigned int flags);
};

template <>
void* BSTEventSink<MultiActivateUseRolloverEvent>::FUN_140ab4090(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140ab4090

// @f4 0x140ab40e0
namespace f4m_140ab40e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ab3ab0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ab40e0(void* apArg1, int apArg2)
{
    FUN_140ab3ab0(apArg1, apArg2);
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
}   // namespace f4m_140ab40e0

// @f4 0x140ab4140
namespace f4m_140ab4140 {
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

// src: RTTI (MultiActivateUseRolloverEvent): the event; its value is four bytes.
class MultiActivateUseRolloverEvent {
public:
    uint32_t value;
};

extern BSTValueEventSourceSingleton<MultiActivateUseRolloverEvent>* DAT_145a66100;  // the event's value source

void FUN_140ab5db0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<MultiActivateUseRolloverEvent>::~BSTValueEventSink()
{
    if (DAT_145a66100) {
        FUN_140ab5db0(DAT_145a66100->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<MultiActivateUseRolloverEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<MultiActivateUseRolloverEvent>* FUN_140ab4140(BSTValueEventSink<MultiActivateUseRolloverEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<MultiActivateUseRolloverEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140ab4140

// @f4 0x140ab41d0
namespace f4m_140ab41d0 {
extern void* DAT_145a660f8;
extern const void* const DAT_142c4b900[];
void FUN_140ab3720(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDRolloverStateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDRolloverStateEvent(void* object, uint32_t flags) {
    FUN_140ab3720(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a660f8 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ab41d0

// @f4 0x140ab4240
namespace f4m_140ab4240 {
class RolloverEventSource;
class RolloverEventListeners;
class MemoryManager;

extern RolloverEventSource* DAT_145a66108;
extern const void* const DAT_142c4b900[];
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_140ab37c0(RolloverEventListeners* listeners);
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* pointer, bool aligned);

// src: RTTI (MultiActivateUseRolloverEvent source) and the clearing of its global registration.
RolloverEventSource* DestroyMultiActivateRolloverSource(RolloverEventSource* source, uint32_t flags)
{
    unsigned char* storage = reinterpret_cast<unsigned char*>(source);
    FUN_140ab37c0(reinterpret_cast<RolloverEventListeners*>(storage + 0x10));
    *reinterpret_cast<const void* const**>(storage) = DAT_142c4b900;
    DAT_145a66108 = nullptr;

    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, source, false);
    }
    return source;
}
}   // namespace f4m_140ab4240

// @f4 0x140ab42b0
namespace f4m_140ab42b0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a660f0;

struct EventSource140ab42b0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140ab42b0* FUN_140ab42b0(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140ab3860(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140ab42b0* EventSource140ab42b0::FUN_140ab42b0(uint32_t flags)
{
    FUN_140ab3860(source);
    vftable = DAT_142c4b900;
    DAT_145a660f0 = NULL;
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
}   // namespace f4m_140ab42b0

// @f4 0x140ab4320
namespace f4m_140ab4320 {
extern void* DAT_145a66100;
extern const void* const DAT_142c4b900[];
void FUN_140ab3900(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfMultiActivateUseRolloverEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfMultiActivateUseRolloverEvent(void* object, uint32_t flags) {
    FUN_140ab3900(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66100 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140ab4320

// @f4 0x140ab4390
namespace f4m_140ab4390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ab3c80(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140ab4390(void* apArg1, int apArg2)
{
    FUN_140ab3c80(apArg1, apArg2);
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
}   // namespace f4m_140ab4390

// @f4 0x140ab43f0
namespace f4m_140ab43f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_140ab43f0(Object* apArg1, int apArg2)
{
    FUN_141b41e60(&apArg1->m10);
    FUN_141b41e60(&apArg1->m8);
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_140ab43f0

// @f4 0x140ab4460
namespace f4m_140ab4460 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140ab4460(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140ab4460

// @f4 0x140ab44c0
namespace f4m_140ab44c0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140ab44c0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140ab44c0

// @f4 0x140ab4520
namespace f4m_140ab4520 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140ab4520(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140ab4520

// @f4 0x140ab4580
namespace f4m_140ab4580 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140ab4580(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140ab4580

// @f4 0x140ab45e0
namespace f4m_140ab45e0 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent*));
}
}   // namespace f4m_140ab45e0

// @f4 0x140ab4620
namespace f4m_140ab4620 {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent*));
}
}   // namespace f4m_140ab4620

// @f4 0x140ab4660
namespace f4m_140ab4660 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDRolloverStateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDRolloverStateEvent*));
}
}   // namespace f4m_140ab4660

// @f4 0x140ab46a0
namespace f4m_140ab46a0 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMultiActivateUseRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMultiActivateUseRolloverEvent*));
}
}   // namespace f4m_140ab46a0

// @f4 0x140ab46e0
namespace f4m_140ab46e0 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ab46e0

// @f4 0x140ab4710
namespace f4m_140ab4710 {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ab4710

// @f4 0x140ab4740
namespace f4m_140ab4740 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDRolloverStateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ab4740

// @f4 0x140ab4770
namespace f4m_140ab4770 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMultiActivateUseRolloverEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140ab4770

// @f4 0x140ab47a0
namespace f4m_140ab47a0 {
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
void FUN_140ab47a0(OptionalThreeStringsF28* optional)
{
    if (optional->present) {
        FUN_141b41e60(&optional->third);
        FUN_141b41e60(&optional->second);
        FUN_141b41e60(&optional->first);
        optional->present = false;
    }
}
}   // namespace f4m_140ab47a0

// @f4 0x140ab48c0
namespace f4m_140ab48c0 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x28.
struct OptionalPlacedF28 {
    char value[0x28];  // 00
    bool present;       // 28
};

void FUN_140ab3550(OptionalPlacedF28* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void FUN_140ab48c0(OptionalPlacedF28* optional)
{
    if (optional) {
        FUN_140ab3550(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140ab48c0

// @f4 0x140ab4980
namespace f4m_140ab4980 {
// src: reasoned name. An optional value of three BSFixedStrings (flag at +0x28).
struct OptionalThreeStrings {
    void* first;    // 00
    void* second;   // 08
    void* third;    // 10
    char unk18[0x10];
    bool present;   // 28
};

void FUN_141b41e60(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Releases the three
// strings (last first) and marks the optional empty.
void FUN_140ab4980(OptionalThreeStrings* optional)
{
    FUN_141b41e60(&optional->third);
    FUN_141b41e60(&optional->second);
    FUN_141b41e60(&optional->first);
    optional->present = false;
}
}   // namespace f4m_140ab4980

// @f4 0x140ab49c0
namespace f4m_140ab49c0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent* g_145a660f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDM::KillSDM()
{
    if (g_145a660f8) {
        g_145a660f8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
        g_145a660f8 = nullptr;
    }
}
}   // namespace f4m_140ab49c0

// @f4 0x140ab49f0
namespace f4m_140ab49f0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent* g_145a66108;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDM::KillSDM()
{
    if (g_145a66108) {
        g_145a66108->~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
        g_145a66108 = nullptr;
    }
}
}   // namespace f4m_140ab49f0

// @f4 0x140ab4a20
namespace f4m_140ab4a20 {
// BSTGlobalEvent::EventSource<HUDRolloverStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceHUDRolloverStateEvent* g_145a660f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDRolloverStateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDRolloverStateEventSDM::KillSDM()
{
    if (g_145a660f0) {
        g_145a660f0->~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
        g_145a660f0 = nullptr;
    }
}
}   // namespace f4m_140ab4a20

// @f4 0x140ab4a50
namespace f4m_140ab4a50 {
// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent* g_145a66100;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDM::KillSDM()
{
    if (g_145a66100) {
        g_145a66100->~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
        g_145a66100 = nullptr;
    }
}
}   // namespace f4m_140ab4a50

// @f4 0x140ab4a80
namespace f4m_140ab4a80 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent* g_145a660f8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEventSDMBase::KillSDM()
{
    if (g_145a660f8) {
        g_145a660f8->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDRolloverStateEvent();
        g_145a660f8 = nullptr;
    }
}
}   // namespace f4m_140ab4a80

// @f4 0x140ab4ab0
namespace f4m_140ab4ab0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent* g_145a66108;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEventSDMBase::KillSDM()
{
    if (g_145a66108) {
        g_145a66108->~BSTGlobalEvent_EventSourceBSTValueRequestEventMultiActivateUseRolloverEvent();
        g_145a66108 = nullptr;
    }
}
}   // namespace f4m_140ab4ab0

// @f4 0x140ab4ae0
namespace f4m_140ab4ae0 {
// BSTGlobalEvent::EventSource<HUDRolloverStateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDRolloverStateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
};

extern BSTGlobalEvent_EventSourceHUDRolloverStateEvent* g_145a660f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDRolloverStateEvent>>>>
struct BSTGlobalEvent_EventSourceHUDRolloverStateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDRolloverStateEventSDMBase::KillSDM()
{
    if (g_145a660f0) {
        g_145a660f0->~BSTGlobalEvent_EventSourceHUDRolloverStateEvent();
        g_145a660f0 = nullptr;
    }
}
}   // namespace f4m_140ab4ae0

// @f4 0x140ab4b10
namespace f4m_140ab4b10 {
// BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
};

extern BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent* g_145a66100;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<MultiActivateUseRolloverEvent>>>>
struct BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceMultiActivateUseRolloverEventSDMBase::KillSDM()
{
    if (g_145a66100) {
        g_145a66100->~BSTGlobalEvent_EventSourceMultiActivateUseRolloverEvent();
        g_145a66100 = nullptr;
    }
}
}   // namespace f4m_140ab4b10

// @f4 0x140ab4b40
namespace f4m_140ab4b40 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDRolloverStateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventHUDRolloverStateEvent*));
}
}   // namespace f4m_140ab4b40

// @f4 0x140ab4b70
namespace f4m_140ab4b70 {
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent;  // BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventMultiActivateUseRolloverEvent*));
}
}   // namespace f4m_140ab4b70

// @f4 0x140ab4ba0
namespace f4m_140ab4ba0 {
struct BSTEventSinkHUDRolloverStateEvent;  // BSTEventSink<HUDRolloverStateEvent>

// BSTArray<BSTEventSink<HUDRolloverStateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverStateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDRolloverStateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDRolloverStateEvent*));
}
}   // namespace f4m_140ab4ba0

// @f4 0x140ab4bd0
namespace f4m_140ab4bd0 {
struct BSTEventSinkMultiActivateUseRolloverEvent;  // BSTEventSink<MultiActivateUseRolloverEvent>

// BSTArray<BSTEventSink<MultiActivateUseRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMultiActivateUseRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMultiActivateUseRolloverEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMultiActivateUseRolloverEvent*));
}
}   // namespace f4m_140ab4bd0

// @f4 0x140ab4c00
namespace f4m_140ab4c00 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ab4c00Functor {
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
        Unknown140ab4c00Functor functor;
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

class UnknownEvent140ab4c00;
class Unknown140ab4c00;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ab4c00 {
public:
    virtual ~UnknownSink140ab4c00();
    virtual int ProcessEvent(const UnknownEvent140ab4c00* event, Unknown140ab4c00* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ab4c00 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ab4c00*> sinks;
    BSTArray<UnknownSink140ab4c00*> pendingRegisters;
    BSTArray<UnknownSink140ab4c00*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ab4c00(const UnknownEvent140ab4c00* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ab4c00::FUN_140ab4c00(const UnknownEvent140ab4c00* event)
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
}   // namespace f4m_140ab4c00

// @f4 0x140ab4f00
namespace f4m_140ab4f00 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140ab4f00Functor {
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
        Unknown140ab4f00Functor functor;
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

class UnknownEvent140ab4f00;
class Unknown140ab4f00;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140ab4f00 {
public:
    virtual ~UnknownSink140ab4f00();
    virtual int ProcessEvent(const UnknownEvent140ab4f00* event, Unknown140ab4f00* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140ab4f00 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140ab4f00*> sinks;
    BSTArray<UnknownSink140ab4f00*> pendingRegisters;
    BSTArray<UnknownSink140ab4f00*> pendingUnregisters;
    int8_t notifying;

    void FUN_140ab4f00(const UnknownEvent140ab4f00* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140ab4f00::FUN_140ab4f00(const UnknownEvent140ab4f00* event)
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
}   // namespace f4m_140ab4f00

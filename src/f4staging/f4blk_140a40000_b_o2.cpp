// src/f4staging/f4blk_140a40000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a4b090
namespace f4m_140a4b090 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct HUDInventoryChangeMessageEvent;

// src: RTTI (BSTEventSink<HUDInventoryChangeMessageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a4b090(unsigned int flags);
};

template <>
void* BSTEventSink<HUDInventoryChangeMessageEvent>::FUN_140a4b090(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a4b090

// @f4 0x140a4b0e0
namespace f4m_140a4b0e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct ShowHUDMessageEvent;

// src: RTTI (BSTEventSink<ShowHUDMessageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a4b0e0(unsigned int flags);
};

template <>
void* BSTEventSink<ShowHUDMessageEvent>::FUN_140a4b0e0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a4b0e0

// @f4 0x140a4b130
namespace f4m_140a4b130 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
void FUN_141b0f450(void* a, uint32_t* b);
void FUN_141b0f2e0(void* a, void* sink, uint32_t c);
}

class HUDMessageDisplayDataEvent {};
template <class T> class BSTValueRequestEvent {};

template <class T>
class BSTEventSink {
public:
    virtual void Unk0() {}
    BSTEventSink(uint8_t flags);
};

// src: RTTI
template <>
BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>::BSTEventSink(uint8_t flags)
{
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}

template class BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>;
}   // namespace f4m_140a4b130

// @f4 0x140a4b180
namespace f4m_140a4b180 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class CanDisplayNextHUDMessage;

// src: RTTI (BSTEventSink<CanDisplayNextHUDMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a4b180(unsigned int flags);
};

template <>
void* BSTEventSink<CanDisplayNextHUDMessage>::FUN_140a4b180(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a4b180

// @f4 0x140a4b1d0
namespace f4m_140a4b1d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class HasHUDMessagesEvent;

// src: RTTI (BSTEventSink<HasHUDMessagesEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a4b1d0(unsigned int flags);
};

template <>
void* BSTEventSink<HasHUDMessagesEvent>::FUN_140a4b1d0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a4b1d0

// @f4 0x140a4b220
namespace f4m_140a4b220 {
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

// src: RTTI (CanDisplayNextHUDMessage): the event; its value is one byte.
class CanDisplayNextHUDMessage {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<CanDisplayNextHUDMessage>* DAT_145a61bb0;  // the event's value source

void FUN_140a4de30(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CanDisplayNextHUDMessage>::~BSTValueEventSink()
{
    if (DAT_145a61bb0) {
        FUN_140a4de30(DAT_145a61bb0->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CanDisplayNextHUDMessage>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CanDisplayNextHUDMessage>* FUN_140a4b220(BSTValueEventSink<CanDisplayNextHUDMessage>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CanDisplayNextHUDMessage>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a4b220

// @f4 0x140a4b2b0
namespace f4m_140a4b2b0 {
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

// src: RTTI (HasHUDMessagesEvent): the event; its value is one byte.
class HasHUDMessagesEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<HasHUDMessagesEvent>* DAT_145a61bb8;  // the event's value source

void FUN_140a4dfd0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<HasHUDMessagesEvent>::~BSTValueEventSink()
{
    if (DAT_145a61bb8) {
        FUN_140a4dfd0(DAT_145a61bb8->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<HasHUDMessagesEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<HasHUDMessagesEvent>* FUN_140a4b2b0(BSTValueEventSink<HasHUDMessagesEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<HasHUDMessagesEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a4b2b0

// @f4 0x140a4b340
namespace f4m_140a4b340 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a4ae70(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a4b340(void* apArg1, int apArg2)
{
    FUN_140a4ae70(apArg1, apArg2);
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
}   // namespace f4m_140a4b340

// @f4 0x140a4b3a0
namespace f4m_140a4b3a0 {
extern const void* DAT_142c4b900[];
extern void* DAT_145a620d0;
extern unsigned int DAT_1438cce00;
extern unsigned char DAT_1438cc980;

struct ShutdownEventSinkStorage
{
    const void* vtable;
    void* eventState;
    void* ownedState;
};

extern void FUN_140a4a9f0(void* state);
extern void FUN_141b0f450(void* allocator, unsigned int* state);
extern void FUN_141b0f2e0(void* allocator, void* memory, bool aligned);

// src: RTTI BSTEventSink<BSTGlobalEvent::KillSDMEvent>; reasoned deleting-destructor name.
ShutdownEventSinkStorage* DestroyShutdownEventSink(
    ShutdownEventSinkStorage* object, unsigned int flags)
{
    FUN_140a4a9f0(&object->ownedState);
    object->vtable = DAT_142c4b900;
    DAT_145a620d0 = 0;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a4b3a0

// @f4 0x140a4b410
namespace f4m_140a4b410 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a620d8;

struct EventSource140a4b410 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a4b410* FUN_140a4b410(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a4aa90(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a4b410* EventSource140a4b410::FUN_140a4b410(uint32_t flags)
{
    FUN_140a4aa90(source);
    vftable = DAT_142c4b900;
    DAT_145a620d8 = NULL;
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
}   // namespace f4m_140a4b410

// @f4 0x140a4b480
namespace f4m_140a4b480 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a48970(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a4b480(void* apArg1, int apArg2)
{
    FUN_140a48970(apArg1, apArg2);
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
}   // namespace f4m_140a4b480

// @f4 0x140a4b4e0
namespace f4m_140a4b4e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140a4b4e0(void* apArg1, int apArg2)
{
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_140a4b4e0

// @f4 0x140a4b540
namespace f4m_140a4b540 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a4b540(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a4b540

// @f4 0x140a4b5a0
namespace f4m_140a4b5a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a4b5a0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a4b5a0

// @f4 0x140a4b600
namespace f4m_140a4b600 {
extern "C" void* FUN_140a4d790(void* self);
extern "C" void FUN_141b41d70(void* self, const void* other);

struct Cls_140a4b600 {
    uint8_t unk00[0x30];
    uint32_t unk30;
};

struct Elem_140a4b600 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
};

extern "C" uint32_t FUN_140a4b600(Cls_140a4b600* self, const Elem_140a4b600* src)
{
    Elem_140a4b600* dst = static_cast<Elem_140a4b600*>(FUN_140a4d790(self));
    if (dst != nullptr) {
        FUN_141b41d70(dst, src);
        FUN_141b41d70(dst->unk08, src->unk08);
        dst->unk10 = src->unk10;
        dst->unk11 = src->unk11;
        dst->unk12 = src->unk12;
    }
    return self->unk30 - 1;
}
}   // namespace f4m_140a4b600

// @f4 0x140a4b6d0
namespace f4m_140a4b6d0 {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDInventoryChangeMessageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDInventoryChangeMessageEvent*));
}
}   // namespace f4m_140a4b6d0

// @f4 0x140a4b710
namespace f4m_140a4b710 {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowHUDMessageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowHUDMessageEvent*));
}
}   // namespace f4m_140a4b710

// @f4 0x140a4b890
namespace f4m_140a4b890 {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDInventoryChangeMessageEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a4b890

// @f4 0x140a4b8c0
namespace f4m_140a4b8c0 {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowHUDMessageEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a4b8c0

// @f4 0x140a4ba40
namespace f4m_140a4ba40 {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem_140a4ba40 {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage_140a4ba40 {
    QueueElem_140a4ba40 items[8];
    QueuePage_140a4ba40* next;
};

struct PagedQueue_140a4ba40 {
    QueuePage_140a4ba40* headPage;
    QueuePage_140a4ba40** tailNextPtr;
    QueuePage_140a4ba40* tailPage;
    QueuePage_140a4ba40* freePages;
    QueueElem_140a4ba40* writePtr;
    QueueElem_140a4ba40* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_140a4ba40* queue, QueuePage_140a4ba40* page);

inline void PagedQueue_140a4ba40::ReleaseHeadPage(bool freeMem) {
    QueuePage_140a4ba40* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear BSFixedString-keyed paged queue entries and optionally release page pool)
void ClearPagedQueue_140a4ba40(PagedQueue_140a4ba40* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_140a4ba40();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 8) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_140a4ba40* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_140a4ba40

// @f4 0x140a4bb80
namespace f4m_140a4bb80 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void FUN_141b41e60(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x18-byte entry of the stack: two names at +0x8 and +0x0.
struct NamedStackEntry18 {
    PooledStringHandle name00;  // 00
    PooledStringHandle name08;  // 08
    char unk10[0x8];
};

// src: reasoned name. A stack of entries kept in 0xc0-byte blocks: the block at +0x0, the top at +0x28 and
// the count at +0x30.
struct NamedEntryStack18 {
    char* block;  // 00
    char unk08[0x20];
    NamedStackEntry18* top;  // 28
    uint32_t count;  // 30
};

void FUN_140a4d690(NamedEntryStack18* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's names, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void FUN_140a4bb80(NamedEntryStack18* stack, bool flag)
{
    NamedStackEntry18* entry = stack->top;
    FUN_141b41e60(&entry->name08);
    FUN_141b41e60(&entry->name00);
    stack->top = reinterpret_cast<NamedStackEntry18*>(reinterpret_cast<char*>(stack->top) + 0x18);
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0xc0) {
        FUN_140a4d690(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_140a4bb80

// @f4 0x140a4bbe0
namespace f4m_140a4bbe0 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void FUN_141b41e60(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x18-byte entry of the stack: a name first.
struct NameStackEntry18 {
    PooledStringHandle name;  // 00
    char unk08[0x10];
};

// src: reasoned name. A stack of entries kept in 0xc0-byte blocks: the block, the top at +0x28 and the count at +0x30.
struct NameEntryStack18 {
    char* block;              // 00
    char unk08[0x20];
    NameStackEntry18* top;    // 28
    uint32_t count;           // 30
};

void FUN_140a4d710(NameEntryStack18* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's name, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void FUN_140a4bbe0(NameEntryStack18* stack, bool flag)
{
    FUN_141b41e60(&stack->top->name);
    ++stack->top;
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0xc0) {
        FUN_140a4d710(stack, flag);
    }
    --stack->count;
}
}   // namespace f4m_140a4bbe0

// @f4 0x140a4bcc0
namespace f4m_140a4bcc0 {
struct LockedSpinLock : BSSpinLock
{
	void FUN_1400244d0(const char* a_name) throw();  // lock

	void Unlock()
	{
		uint32_t expected = lockCount;
		uint32_t desired = expected - 1;
		if (desired == 0) {
			owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&lockCount, desired, expected);
		} else {
			_InterlockedDecrement((long*)&lockCount);
		}
	}
};

// Holds a spin lock for the lifetime of the guard.
struct SpinLockGuard
{
	explicit SpinLockGuard(LockedSpinLock* a_lock) :
		lock(a_lock)
	{
		lock->FUN_1400244d0(0);
	}

	~SpinLockGuard()
	{
		if (lock)
			lock->Unlock();
	}

	LockedSpinLock* lock;
};

struct BSFixedString
{
	~BSFixedString() throw();

	const char* data;  // 00
};

struct NamePair
{
	BSFixedString first;   // 00
	BSFixedString second;  // 08
	uint64_t      unk10;   // 10
};

struct OptionalNames
{
	NamePair value;  // 00
	bool     has;    // 18

	void Reset()
	{
		if (has) {
			value.~NamePair();
			has = false;
		}
	}
};

// src: reasoned
struct NamedEntry
{
	void FUN_140a4b750() throw();
	void FUN_140a4bcc0();

	uint64_t       unk00;    // 00
	OptionalNames  names;    // 08
	LockedSpinLock lock;     // 28
};

void NamedEntry::FUN_140a4bcc0()
{
	SpinLockGuard guard(&lock);
	if (names.has) {
		names.Reset();
		FUN_140a4b750();
	}
}
}   // namespace f4m_140a4bcc0

// @f4 0x140a4bd80
namespace f4m_140a4bd80 {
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

// src: reasoned name. An optional event value: the value and whether there is one.
template <class Event>
struct OptionalEventValue {
    // Takes the other value, or becomes empty when the other is empty (an optional-style assignment).
    OptionalEventValue& operator=(const OptionalEventValue& other)
    {
        if (&other != this) {
            if (other.present) {
                if (present) {
                    value = other.value;
                } else {
                    value = other.value;
                    present = true;
                }
            } else if (present) {
                present = false;
            }
        }
        return *this;
    }

    Event value;   // 00
    bool present;  // 01
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool FUN_140a4bd80(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a4bd80

// @f4 0x140a4be00
namespace f4m_140a4be00 {
struct FUN_140a4be00_Object {
    uint8_t base[8];
    uint8_t value;
    uint8_t hasValue;
    uint8_t pad[2];
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, int spins);

// Compares the optional byte with another value while holding the object's lock.
bool FUN_140a4be00(FUN_140a4be00_Object* object, const uint8_t* other)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    bool equal = false;
    if (object->hasValue) {
        equal = object->value == *other;
    }
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return equal;
}
}   // namespace f4m_140a4be00

// @f4 0x140a4be80
namespace f4m_140a4be80 {
// BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
};

extern BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent* g_145a620d0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSingleton::KillSDM()
{
    if (g_145a620d0) {
        g_145a620d0->~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
        g_145a620d0 = nullptr;
    }
}
}   // namespace f4m_140a4be80

// @f4 0x140a4beb0
namespace f4m_140a4beb0 {
// BSTGlobalEvent::EventSource<ShowHUDMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowHUDMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
};

extern BSTGlobalEvent_EventSourceShowHUDMessageEvent* g_145a620d8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowHUDMessageEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowHUDMessageEventSingleton::KillSDM()
{
    if (g_145a620d8) {
        g_145a620d8->~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
        g_145a620d8 = nullptr;
    }
}
}   // namespace f4m_140a4beb0

// @f4 0x140a4bee0
namespace f4m_140a4bee0 {
// BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
};

extern BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent* g_145a620d0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>
struct BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSDMBase::KillSDM()
{
    if (g_145a620d0) {
        g_145a620d0->~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
        g_145a620d0 = nullptr;
    }
}
}   // namespace f4m_140a4bee0

// @f4 0x140a4bf10
namespace f4m_140a4bf10 {
// BSTGlobalEvent::EventSource<ShowHUDMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowHUDMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
};

extern BSTGlobalEvent_EventSourceShowHUDMessageEvent* g_145a620d8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>>>
struct BSTGlobalEvent_EventSourceShowHUDMessageEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowHUDMessageEventSDMBase::KillSDM()
{
    if (g_145a620d8) {
        g_145a620d8->~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
        g_145a620d8 = nullptr;
    }
}
}   // namespace f4m_140a4bf10

// @f4 0x140a4bf40
namespace f4m_140a4bf40 {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDInventoryChangeMessageEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkHUDInventoryChangeMessageEvent*));
}
}   // namespace f4m_140a4bf40

// @f4 0x140a4bf70
namespace f4m_140a4bf70 {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowHUDMessageEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkShowHUDMessageEvent*));
}
}   // namespace f4m_140a4bf70

// @f4 0x140a4bfa0
namespace f4m_140a4bfa0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a4bfa0Functor {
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
        Unknown140a4bfa0Functor functor;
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

class UnknownEvent140a4bfa0;
class Unknown140a4bfa0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a4bfa0 {
public:
    virtual ~UnknownSink140a4bfa0();
    virtual int ProcessEvent(const UnknownEvent140a4bfa0* event, Unknown140a4bfa0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a4bfa0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a4bfa0*> sinks;
    BSTArray<UnknownSink140a4bfa0*> pendingRegisters;
    BSTArray<UnknownSink140a4bfa0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a4bfa0(const UnknownEvent140a4bfa0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a4bfa0::FUN_140a4bfa0(const UnknownEvent140a4bfa0* event)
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
}   // namespace f4m_140a4bfa0

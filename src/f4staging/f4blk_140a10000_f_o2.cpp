// src/f4staging/f4blk_140a10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140a1f140
namespace f4m_140a1f140 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class ShowingLongSubtitleEvent;

// src: RTTI (BSTEventSink<ShowingLongSubtitleEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_140a1f140(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingLongSubtitleEvent>::FUN_140a1f140(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140a1f140

// @f4 0x140a1f190
namespace f4m_140a1f190 {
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

// src: RTTI (ShowingLongSubtitleEvent): the event; its value is one byte.
class ShowingLongSubtitleEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingLongSubtitleEvent>* DAT_145a60a38;  // the event's value source

void FUN_140a20c40(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingLongSubtitleEvent>::~BSTValueEventSink()
{
    if (DAT_145a60a38) {
        FUN_140a20c40(DAT_145a60a38->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingLongSubtitleEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingLongSubtitleEvent>* FUN_140a1f190(BSTValueEventSink<ShowingLongSubtitleEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingLongSubtitleEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a1f190

// @f4 0x140a1f220
namespace f4m_140a1f220 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a60a40;

struct EventSource140a1f220 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140a1f220* FUN_140a1f220(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140a1e9c0(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140a1f220* EventSource140a1f220::FUN_140a1f220(uint32_t flags)
{
    FUN_140a1e9c0(source);
    vftable = DAT_142c4b900;
    DAT_145a60a40 = NULL;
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
}   // namespace f4m_140a1f220

// @f4 0x140a1f290
namespace f4m_140a1f290 {
extern void* DAT_145a60a38;
extern const void* const DAT_142c4b900[];
void FUN_140a1ea60(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingLongSubtitleEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingLongSubtitleEvent(void* object, uint32_t flags) {
    FUN_140a1ea60(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a60a38 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a1f290

// @f4 0x140a1f300
namespace f4m_140a1f300 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* FUN_140a1f300(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a1f300

// @f4 0x140a1f370
namespace f4m_140a1f370 {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class OwnedPolymorphicObject {
public:
    virtual ~OwnedPolymorphicObject();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    OwnedPolymorphicObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* FUN_140a1f370(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140a1f370

// @f4 0x140a1f3e0
namespace f4m_140a1f3e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a1ed80(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a1f3e0(void* apArg1, int apArg2)
{
    FUN_140a1ed80(apArg1, apArg2);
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
}   // namespace f4m_140a1f3e0

// @f4 0x140a1f440
namespace f4m_140a1f440 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a1edf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a1f440(void* apArg1, int apArg2)
{
    FUN_140a1edf0(apArg1, apArg2);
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
}   // namespace f4m_140a1f440

// @f4 0x140a1f4a0
namespace f4m_140a1f4a0 {
struct Node;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_140a1edf0(Node* node);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

Node* FUN_140a1f4a0(Node* node, uint32_t deletionFlags)
{
    FUN_140a1edf0(node);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
    return node;
}
}   // namespace f4m_140a1f4a0

// @f4 0x140a1f500
namespace f4m_140a1f500 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a1f500(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a1f500

// @f4 0x140a1f560
namespace f4m_140a1f560 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a1f560(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a1f560

// @f4 0x140a1f5c0
namespace f4m_140a1f5c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t FUN_140a1f5c0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_140a1f5c0

// @f4 0x140a1f620
namespace f4m_140a1f620 {
struct Head {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

struct Entry {
    Head head;
    uint64_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
    uint32_t i;
    uint32_t j;
    uint32_t k;
    uint32_t l;
    uint8_t m;
    uint8_t n;
};

struct Container {
    uint8_t data[0x38];
    int32_t count;
};

Entry* FUN_140a20bb0(Container* c);

int FUN_140a1f620(Container* self, Entry* src)
{
    Entry* dst = FUN_140a20bb0(self);
    if (dst) {
        dst->head = src->head;
        dst->e = src->e;
        dst->f = src->f;
        dst->g = src->g;
        dst->h = src->h;
        dst->i = src->i;
        dst->j = src->j;
        dst->k = src->k;
        dst->l = src->l;
        dst->m = src->m;
        dst->n = src->n;
    }
    return self->count - 1;
}
}   // namespace f4m_140a1f620

// @f4 0x140a1f6b0
namespace f4m_140a1f6b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a1f6b0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f6b0

// @f4 0x140a1f6f0
namespace f4m_140a1f6f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a1f6f0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f6f0

// @f4 0x140a1f730
namespace f4m_140a1f730 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140a1f730(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f730

// @f4 0x140a1f770
namespace f4m_140a1f770 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140a1f770(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f770

// @f4 0x140a1f7b0
namespace f4m_140a1f7b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a1f7b0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f7b0

// @f4 0x140a1f7f0
namespace f4m_140a1f7f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a1f7f0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1f7f0

// @f4 0x140a1f830
namespace f4m_140a1f830 {
struct Page
{
    uint8_t unknown000[0xa80];
    void* next;
};

struct BufferRange
{
    BufferRange(void* first, void* second) : first(first), second(second) {}

    void* first;
    void* second;
};

struct File
{
    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    void* position;
    void* end;
};

BufferRange* FUN_140a1f830(File* file, BufferRange* range)
{
    void* end = file->end;
    void* position = file->position;

    *range = end == position
        ? BufferRange(
            file->page
                ? (position >= (void*)&file->page->next
                    ? (file->page->next ? file->page->next : position)
                    : position)
                : position,
            0)
        : BufferRange(file->owner ? end : 0, file->owner);

    return range;
}
}   // namespace f4m_140a1f830

// @f4 0x140a1f8a0
namespace f4m_140a1f8a0 {
struct Page
{
    void* firstEntry;
};

struct PagePool
{
    std::aligned_storage<0xa80, 8>::type poolState;
    Page endPage;
};

struct EntryIterator
{
    void* entry;
    void* owner;
};

struct EntryRange
{
    void* poolAllocator;
    void* owner;
    void* poolControl;
    PagePool* pool;
    Page* firstPage;
    Page* begin;
    Page* end;

    EntryIterator FUN_140a1f8a0() const;
};

EntryIterator EntryRange::FUN_140a1f8a0() const
{
    Page* endEntry = end;
    Page* beginEntry = begin;
    EntryIterator empty;
    EntryIterator nonempty;
    const EntryIterator* selected;
    if (endEntry == beginEntry)
    {
        void* entry = beginEntry;
        if (pool && beginEntry >= &pool->endPage)
        {
            void* firstEntry = pool->endPage.firstEntry;
            if (firstEntry)
                entry = firstEntry;
        }

        empty.entry = entry;
        empty.owner = 0;
        selected = &empty;
    }
    else
    {
        nonempty.owner = owner;
        nonempty.entry = nonempty.owner ? endEntry : 0;
        selected = &nonempty;
    }
    return *selected;
}
}   // namespace f4m_140a1f8a0

// @f4 0x140a1f910
namespace f4m_140a1f910 {
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingLongSubtitleEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingLongSubtitleEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a1f910

// @f4 0x140a1f940
namespace f4m_140a1f940 {
struct BSTEventSinkShowingLongSubtitleEvent;  // BSTEventSink<ShowingLongSubtitleEvent>

// BSTArray<BSTEventSink<ShowingLongSubtitleEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingLongSubtitleEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingLongSubtitleEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a1f940

// @f4 0x140a1f970
namespace f4m_140a1f970 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140a1f970(bool enable);
};

void NiCamera::FUN_140a1f970(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140a1f970

// @f4 0x140a1f9a0
namespace f4m_140a1f9a0 {
struct ScrapBuffer {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t count;
};

void FUN_141b114b0(ScrapBuffer* buffer);

// Empties the buffer when it holds data; frees the block too when release is set.
void FUN_140a1f9a0(ScrapBuffer* buffer, bool release) {
    if (buffer->data) {
        if (release) {
            FUN_141b114b0(buffer);
        }
        buffer->count = 0;
    }
}
}   // namespace f4m_140a1f9a0

// @f4 0x140a1f9d0
namespace f4m_140a1f9d0 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void FUN_140a1f9d0(OwnedItemArray* array, bool freeMemory)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140a1f9d0

// @f4 0x140a1fa50
namespace f4m_140a1fa50 {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class OwnedArrayItem {
public:
    virtual ~OwnedArrayItem();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void FUN_140a1fa50(OwnedItemArray* array, bool freeMemory)
{
    OwnedArrayItem** items = static_cast<OwnedArrayItem**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace f4m_140a1fa50

// @f4 0x140a1fad0
namespace f4m_140a1fad0 {
extern "C" void FUN_141b138c0(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[56];
    };

    struct Page {
        Elem items[48];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void FUN_140a1fad0(bool freePages);
};

void BSTObjectArena::FUN_140a1fad0(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 48) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                FUN_141b138c0(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            FUN_141b138c0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_140a1fad0

// @f4 0x140a1fc20
namespace f4m_140a1fc20 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b138c0(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// class key unknown (no RTTI)
class HUDMarkerData {
public:
    uint8_t bytes[0x38];  // src: reasoned (the page holds 48 items)
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<HUDMarkerData, BSTObjectArenaScrapAlloc, 48>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<HUDMarkerData*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            FUN_141b138c0(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_140a1fc20

// @f4 0x140a1fd10
namespace f4m_140a1fd10 {
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class OwnedSlotObject {
public:
    virtual ~OwnedSlotObject();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    OwnedSlotObject** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void FUN_140a1fd10(OwnedSlotArray* array, uint32_t index, uint32_t count)
{
    OwnedSlotObject** slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a1fd10

// @f4 0x140a1fd60
namespace f4m_140a1fd60 {
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class OwnedSlotObject {
public:
    virtual ~OwnedSlotObject();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    OwnedSlotObject** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void FUN_140a1fd60(OwnedSlotArray* array, uint32_t index, uint32_t count)
{
    OwnedSlotObject** slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140a1fd60

// @f4 0x140a1fe60
namespace f4m_140a1fe60 {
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
bool FUN_140a1fe60(ValueEventSinkFields<uint8_t>* sink, const uint8_t* value)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *value;
    }
    return same;
}
}   // namespace f4m_140a1fe60

// @f4 0x140a1fee0
namespace f4m_140a1fee0 {
extern "C" {
void FUN_141b10d50(void* self, void* functor, uint32_t count, uint32_t itemSize);
}

class BSScrapArrayAllocator {};

// FUN_140a1fee0: grow a BSTArray using a scrap-array allocator functor.
void FUN_140a1fee0(BSScrapArrayAllocator* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    FUN_141b10d50((char*)self + 0x18, &functor, count, 8);
}
}   // namespace f4m_140a1fee0

// @f4 0x140a1ff20
namespace f4m_140a1ff20 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140a1ff20 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140a1ff20(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140a1ff20::FUN_140a1ff20(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a1ff20

// @f4 0x140a1ff60
namespace f4m_140a1ff60 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void FUN_140a1ff60(HeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x8);
}
}   // namespace f4m_140a1ff60

// @f4 0x140a1ffa0
namespace f4m_140a1ffa0 {
class HeapArray_140a1ffa0 : public BSTArrayHeapAllocator
{
public:
    void FUN_140a1ffa0(uint32_t count);

    BSTArrayBase base;      // 0x10
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

void HeapArray_140a1ffa0::FUN_140a1ffa0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_140a1ffa0

// @f4 0x140a1fff0
namespace f4m_140a1fff0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent* g_145a60a40;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingLongSubtitleEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEventSingleton::KillSDM()
{
    if (g_145a60a40) {
        g_145a60a40->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingLongSubtitleEvent();
        g_145a60a40 = nullptr;
    }
}
}   // namespace f4m_140a1fff0

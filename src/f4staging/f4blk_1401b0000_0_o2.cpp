// src/f4staging/f4blk_1401b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1401b0020
namespace f4m_1401b0020 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1401b0020(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401b0020

// @f4 0x1401b0080
namespace f4m_1401b0080 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401b0080 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401b0080* FUN_1401b0080();
};

extern void FUN_141b10d00(void*);

Cls1401b0080* Cls1401b0080::FUN_1401b0080()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1401b0080

// @f4 0x1401b00b0
namespace f4m_1401b00b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401b00b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401b00b0

// @f4 0x1401b00d0
namespace f4m_1401b00d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401b00d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401b00d0* FUN_1401b00d0();
};

extern void FUN_141b10d00(void*);

Cls1401b00d0* Cls1401b00d0::FUN_1401b00d0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1401b00d0

// @f4 0x1401b0100
namespace f4m_1401b0100 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401b0100(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401b0100

// @f4 0x1401b0150
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1401b0150 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* FUN_1401b0150(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1401b0150
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401b0320
namespace f4m_1401b0320 {
struct BGSInventoryItem_Stack;  // BGSInventoryItem::Stack
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSInventoryItem::Stack*, BSScrapArrayAllocator>
struct BGSInventoryItem_StackPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1401b0320();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSInventoryItem_StackPtrArrayScrap::FUN_1401b0320()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1401b0320

// @f4 0x1401b0350
namespace f4m_1401b0350 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401b0350();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::FUN_1401b0350()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401b0350

// @f4 0x1401b0390
namespace f4m_1401b0390 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1401b0390();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1401b0390()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1401b0390

// @f4 0x1401b03c0
namespace f4m_1401b03c0 {
extern void FUN_1401a5f50(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_1401b03c0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_1401a5f50(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_1401b03c0

// @f4 0x1401b0460
namespace f4m_1401b0460 {
struct BGSInventoryListEvent_EventSink;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BGSInventoryListEvent_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSInventoryListEvent::Event>
struct BGSInventoryListEvent_EventSource {
    BSSpinLock lock;
    BGSInventoryListEvent_EventSinkPtrArray sinks;
    BGSInventoryListEvent_EventSinkPtrArray pendingRegisters;
    BGSInventoryListEvent_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_1401b0460();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSInventoryListEvent_EventSource::FUN_1401b0460()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1401b0460

// @f4 0x1401b05a0
namespace f4m_1401b05a0 {
void FUN_1401a65e0(void*, void*);

int FUN_1401b05a0(void* apArg1, void* apArg2)
{
    FUN_1401a65e0(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace f4m_1401b05a0

// @f4 0x1401b05c0
namespace f4m_1401b05c0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401a5f50(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401b05c0(void* object, uint32_t flags)
{
    FUN_1401a5f50(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401b05c0

// @f4 0x1401b0620
namespace f4m_1401b0620 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1401b0620(BSTEventSinkBGSInventoryListEvent_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSInventoryListEvent_EventPtrArray::FUN_1401b0620(BSTEventSinkBGSInventoryListEvent_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSInventoryListEvent_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(data)[index]) BSTEventSinkBGSInventoryListEvent_Event*(item);
    }
    return index;
}
}   // namespace f4m_1401b0620

// @f4 0x1401b0680
namespace f4m_1401b0680 {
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
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1401b0680(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1401b0680

// @f4 0x1401b06e0
namespace f4m_1401b06e0 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_1401b06e0(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_1401b06e0

// @f4 0x1401b0720
namespace f4m_1401b0720 {
struct BGSInventoryItem_Stack;  // BGSInventoryItem::Stack
class ScrapHeap;

// BSTArray<BGSInventoryItem::Stack*, BSScrapArrayAllocator>
struct BGSInventoryItem_StackPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInventoryItem_StackPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSInventoryItem_Stack*));
}
}   // namespace f4m_1401b0720

// @f4 0x1401b0760
namespace f4m_1401b0760 {
struct BSTTupleUintUint;  // BSTTuple<uint,uint>
class ScrapHeap;

// BSTArray<BSTTuple<uint,uint>, BSScrapArrayAllocator>
struct BSTTupleUintUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,uint>) */);
}
}   // namespace f4m_1401b0760

// @f4 0x1401b07a0
namespace f4m_1401b07a0 {
struct BGSInventoryItem;  // BGSInventoryItem

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
struct BGSInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSInventoryItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSInventoryItem) */);
}
}   // namespace f4m_1401b07a0

// @f4 0x1401b07e0
namespace f4m_1401b07e0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401b07e0

// @f4 0x1401b0810
namespace f4m_1401b0810 {
struct ScrapBuffer14035 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern void FUN_141b114b0(ScrapBuffer14035* buffer);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void FUN_1401b0810(ScrapBuffer14035* buffer, bool release)
{
    if (buffer->data) {
        if (release)
            FUN_141b114b0(buffer);
        buffer->size = 0;
    }
}
}   // namespace f4m_1401b0810

// @f4 0x1401b0840
namespace f4m_1401b0840 {
extern "C" void FUN_1401a5f50(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_1401b0840(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1401a5f50(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1401b0840

// @f4 0x1401b08b0
namespace f4m_1401b08b0 {
class AlchemyItem;
class ExtraDataList;

struct Source {
    void* unk00;
    void* unk08;
    void* unk10;
    ExtraDataList* extra;
};

struct Cached {
    void* unk00;
    void* unk08;
    void* unk10;
    void* first;
    AlchemyItem* poison;
};

void* FUN_140098fd0(ExtraDataList* list);
AlchemyItem* GetAppliedPoison(const ExtraDataList* list);

bool FUN_1401b08b0(Cached* self, Source* source)
{
    bool result = false;
    if (!self->first)
        self->first = FUN_140098fd0(source->extra);
    if (!self->poison) {
        self->poison = GetAppliedPoison(source->extra);
        if (self->poison)
            result = true;
    }
    return result;
}
}   // namespace f4m_1401b08b0

// @f4 0x1401b0930
namespace f4m_1401b0930 {
// src: RTTI
//
// The table at 0x142c5ccf0 is the first entry after the object locator at
// 0x1430b75c0, whose type descriptor names class RefMatchFunctor, so this
// function is that class's first virtual.  The table holds one further entry and
// ends there; nothing here says what that one is.
//
// The functor holds one identifier, and this function answers whether the
// identifier of the thing it is given is the same.  It does not read the thing
// itself: it hands the object found inside the argument, at +0x18, to a routine
// that works out and returns the identifier to compare, and then compares the
// value that routine leaves behind with the one the functor holds.  Whether the
// argument is still owned afterwards is not visible here, so it is not claimed.
//
// The argument and the object are modelled only as far as this function uses
// them: the argument is only a container for the object pointer at +0x18, and
// the object is never looked inside at all.  The widths are the ones the code
// uses: the identifiers are four-byte values and the object pointer is a pointer.
struct MatchedObject;

struct MatchArgument
{
    char unknown[0x18];   // the fields before the object are not used here
    MatchedObject* object;
};

extern unsigned int* FUN_14008b620(MatchedObject* object, unsigned int* value);

class RefMatchFunctor
{
public:
    virtual bool IsMatch(MatchArgument* argument);

protected:
    unsigned int id;
};

bool RefMatchFunctor::IsMatch(MatchArgument* argument)
{
    unsigned int value;
    unsigned int* found = FUN_14008b620(argument->object, &value);
    return *found == this->id;
}
}   // namespace f4m_1401b0930

// @f4 0x1401b0980
namespace f4m_1401b0980 {
void FUN_1401a5f50(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void FUN_1401b0980(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_1401a5f50(entry);
        ++entry;
    }
}
}   // namespace f4m_1401b0980

// @f4 0x1401b0a30
namespace f4m_1401b0a30 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1401b0a30(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1401b0a30(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1401b0a30

// @f4 0x1401b0b50
namespace f4m_1401b0b50 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSInventoryListEvent_Event*));
}
}   // namespace f4m_1401b0b50

// @f4 0x1401b0b80
namespace f4m_1401b0b80 {
struct BGSInventoryItem;  // BGSInventoryItem

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
struct BGSInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSInventoryItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSInventoryItem) */);
}
}   // namespace f4m_1401b0b80

// @f4 0x1401b0bb0
namespace f4m_1401b0bb0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401b0bb0Functor {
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
        Unknown1401b0bb0Functor functor;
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

class UnknownEvent1401b0bb0;
class Unknown1401b0bb0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1401b0bb0 {
public:
    virtual ~UnknownSink1401b0bb0();
    virtual int ProcessEvent(const UnknownEvent1401b0bb0* event, Unknown1401b0bb0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1401b0bb0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1401b0bb0*> sinks;
    BSTArray<UnknownSink1401b0bb0*> pendingRegisters;
    BSTArray<UnknownSink1401b0bb0*> pendingUnregisters;
    int8_t notifying;

    void FUN_1401b0bb0(const UnknownEvent1401b0bb0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1401b0bb0::FUN_1401b0bb0(const UnknownEvent1401b0bb0* event)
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
}   // namespace f4m_1401b0bb0

// @f4 0x1401b0ec0
namespace f4m_1401b0ec0 {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0

struct HashEntry_1401b0ec0
{
    unsigned long long key;
    unsigned long long value;
    HashEntry_1401b0ec0* next;
};

struct HashMap_1401b0ec0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry_1401b0ec0* eolPtr;
    unsigned long long unk20;
    HashEntry_1401b0ec0* entries;

    HashEntry_1401b0ec0* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry_1401b0ec0* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry_1401b0ec0* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry_1401b0ec0* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap_1401b0ec0 DAT_143714280;

unsigned long long FUN_1401b0ec0(unsigned long long key)
{
    unsigned long long value = 0;
    DAT_143714280.GetAt(key, value);
    return value;
}
}   // namespace f4m_1401b0ec0

// @f4 0x1401b0f20
namespace f4m_1401b0f20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_1401b0f20(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1401b0f20

// @f4 0x1401b0f30
namespace f4m_1401b0f30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1401b0f30(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1401b0f30

// @f4 0x1401b0f40
namespace f4m_1401b0f40 {
// Returns the object it is given, unchanged.
void* FUN_1401b0f40(void* object)
{
    return object;
}
}   // namespace f4m_1401b0f40

// @f4 0x1401b0f50
namespace f4m_1401b0f50 {
// Returns the object itself.
void* FUN_1401b0f50(void* self) { return self; }
}   // namespace f4m_1401b0f50

// @f4 0x1401b0f60
namespace f4m_1401b0f60 {
// The object this accessor reads from; the float it returns sits at 0x10.
struct Rec1401b0f60 {
    uint64_t unk00;   // 0x00
    uint64_t unk08;   // 0x08
    float unk10;      // 0x10
};

float FUN_1401b0f60(Rec1401b0f60* self)
{
    return self->unk10;
}
}   // namespace f4m_1401b0f60

// @f4 0x1401b0f70
namespace f4m_1401b0f70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1401b0f70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401b0f70

// @f4 0x1401b0f80
namespace f4m_1401b0f80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1401b0f80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401b0f80

// @f4 0x1401b0f90
namespace f4m_1401b0f90 {
// Returns the float stored at offset 0x08 of the object.
float FUN_1401b0f90(float* self)
{
    return self[2];
}
}   // namespace f4m_1401b0f90

// @f4 0x1401b0fa0
namespace f4m_1401b0fa0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401b0fa0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBGSInventoryListEvent_EventPtrArray::FUN_1401b0fa0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBGSInventoryListEvent_Event*));
    size -= count;
}
}   // namespace f4m_1401b0fa0

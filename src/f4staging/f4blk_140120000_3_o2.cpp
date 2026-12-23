// src/f4staging/f4blk_140120000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x140123060
namespace f4m_140123060 {
void FUN_1402f7b50();

void *FUN_140123060(void *object) {
  FUN_1402f7b50();
  return object;
}
}   // namespace f4m_140123060

// @f4 0x140123080
namespace f4m_140123080 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140123080 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140123080* FUN_140123080();
};

extern void FUN_141b10d00(void*);

Cls140123080* Cls140123080::FUN_140123080()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140123080

// @f4 0x1401230b0
namespace f4m_1401230b0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1401230b0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1401230b0* FUN_1401230b0();
};

extern void FUN_141b10d00(void*);

Cls1401230b0* Cls1401230b0::FUN_1401230b0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1401230b0

// @f4 0x1401230e0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401230e0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1401230e0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401230e0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140123150
namespace f4m_140123150 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140123150 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140123150* FUN_140123150();
};

extern void FUN_141b10d00(void*);

Cls140123150* Cls140123150::FUN_140123150()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140123150

// @f4 0x140123180
namespace f4m_140123180 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140123180 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140123180* FUN_140123180();
};

extern void FUN_141b10d00(void*);

Cls140123180* Cls140123180::FUN_140123180()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140123180

// @f4 0x140123200
namespace f4m_140123200 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140123200 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140123200* FUN_140123200();
};

extern void FUN_141b10d00(void*);

Cls140123200* Cls140123200::FUN_140123200()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140123200

// @f4 0x140123230
namespace f4m_140123230 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140123230(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140123230

// @f4 0x140123250
namespace f4m_140123250 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140123250(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140123250

// @f4 0x140123270
namespace f4m_140123270 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140123270 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140123270* FUN_140123270();
};

extern void FUN_141b10d00(void*);

Cls140123270* Cls140123270::FUN_140123270()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140123270

// @f4 0x1401232a0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1401232a0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1401232a0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_1401232a0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140123310
namespace f4m_140123310 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140123310(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140123310

// @f4 0x140123330
namespace f4m_140123330 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140123330 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140123330* FUN_140123330();
};

extern void FUN_141b10d00(void*);

Cls140123330* Cls140123330::FUN_140123330()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140123330

// @f4 0x140123360
namespace f4m_140123360 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140123360 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140123360* FUN_140123360();
};

extern void FUN_141b10d00(void*);

Cls140123360* Cls140123360::FUN_140123360()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140123360

// @f4 0x140123390
namespace f4m_140123390 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140123390(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140123390

// @f4 0x1401233b0
namespace f4m_1401233b0 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_1401233b0(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1401233b0

// @f4 0x140123510
namespace f4m_140123510 {
void FUN_140123770(void* apThis);

void* FUN_140123510(void* apThis)
{
	FUN_140123770(apThis);
	return apThis;
}
}   // namespace f4m_140123510

// @f4 0x140123550
namespace f4m_140123550 {
extern const char DAT_1436d5500[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_140123550(Entry* entry)
{
    entry->field_10 = DAT_1436d5500;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140123550

// @f4 0x1401235e0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1401235e0 {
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
EventSourceState* FUN_1401235e0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1401235e0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140123650
namespace f4m_140123650 {
void FUN_140123770(void*);

void* FUN_140123650(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140123770(ptr);
    return apArg1;
}
}   // namespace f4m_140123650

// @f4 0x140123690
namespace f4m_140123690 {
void FUN_140123770(void*);

void* FUN_140123690(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140123770(ptr);
    return apArg1;
}
}   // namespace f4m_140123690

// @f4 0x1401236b0
namespace f4m_1401236b0 {
struct MemoryManager;
struct TableAllocator;
struct TableEntry;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const TableEntry DAT_1436d5500;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
TableAllocator* FUN_141b0e470(MemoryManager* manager);

struct ScatterTable
{
    void* dispatch;
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const TableEntry* chainEnd;
    TableAllocator* allocator;
    TableEntry* volatile entries;
};

ScatterTable* FUN_1401236b0(ScatterTable* table)
{
    table->chainEnd = &DAT_1436d5500;
    table->capacity = 0;
    table->freeCount = 0;
    table->freeHint = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    table->allocator = FUN_141b0e470(&DAT_1438cc980);
    table->entries = 0;
    return table;
}
}   // namespace f4m_1401236b0

// @f4 0x140123730
namespace f4m_140123730 {
void FUN_140123770(void* apThis);

void* FUN_140123730(void* apThis)
{
	FUN_140123770(apThis);
	return apThis;
}
}   // namespace f4m_140123730

// @f4 0x140123770
namespace f4m_140123770 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_1436d5504;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(void* heap, int* state);
extern void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* FUN_140123770(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1436d5504);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(FUN_141b0efd0(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_140123770

// @f4 0x140123850
namespace f4m_140123850 {
extern const char DAT_1436d5500[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_140123850(Entry* entry)
{
    entry->field_10 = DAT_1436d5500;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140123850

// @f4 0x1401238f0
namespace f4m_1401238f0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1401238f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1401238f0

// @f4 0x140123920
namespace f4m_140123920 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    void* data;
};

struct TESForm {
    __forceinline void IncRefCount() {
        long current = refFlags;
        for (;;) {
            long expected = current;
            current = _InterlockedCompareExchange(&refFlags, expected + 0x1000, expected);
            if (current == expected) {
                break;
            }
        }
    }

    uint8_t unk00[0xc];
    volatile long refFlags;
};

struct NamedFormRef {
    __forceinline NamedFormRef(const BSFixedString& name, TESForm* const& form) : name(name), form(form) {
        if (form) {
            form->IncRefCount();
        }
    }

    NamedFormRef* FUN_140123920(const BSFixedString& name, TESForm* const& form);

    BSFixedString name;
    TESForm* form;
};

// Constructs the entry in place.
NamedFormRef* NamedFormRef::FUN_140123920(const BSFixedString& name, TESForm* const& form) {
    this->NamedFormRef::NamedFormRef(name, form);
    return this;
}
}   // namespace f4m_140123920

// @f4 0x1401239b0
namespace f4m_1401239b0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1401239b0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1401239b0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1401239b0

// @f4 0x1401239f0
namespace f4m_1401239f0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_1401239f0 {
    void* data;
    void* refPtr;
    void* unk10;
};

struct RefCounted_1401239f0 {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" BSFixedString_1401239f0* FUN_1401239f0(BSFixedString_1401239f0* self, const void* other, void* a3, void** a4)
{
    FUN_141b41d70(self, a3);
    self->refPtr = *a4;
    RefCounted_1401239f0* r8 = static_cast<RefCounted_1401239f0*>(*a4);
    if (r8 != nullptr) {
        long eax = r8->refCount;
        long edx;
        do {
            edx = eax;
            eax = _InterlockedCompareExchange(&r8->refCount, edx + 0x1000, edx);
        } while (eax != edx);
    }
    self->unk10 = const_cast<void*>(other);
    return self;
}
}   // namespace f4m_1401239f0

// @f4 0x140123b10
namespace f4m_140123b10 {
struct NodePool;

struct Object
{
    void* unknown000;
};

extern NodePool DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(NodePool* pool, int* initState);
void* FUN_141b0e470(NodePool* pool);

Object* FUN_140123b10(Object* object)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    object->unknown000 = FUN_141b0e470(&DAT_1438cc980);
    return object;
}
}   // namespace f4m_140123b10

// @f4 0x140123b50
namespace f4m_140123b50 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1436d5500;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_140123b50(InitObject* self)
{
    self->vtable = &DAT_1436d5500;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140123b50

// @f4 0x140123cd0
namespace f4m_140123cd0 {
// NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>> (Gamebryo array of 8-byte BGSAddonNode* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_BGSAddonNode {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>> (src: RTTI)
extern const void* const DAT_142c564a8[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>>(maxSize, growBy)
NiTArray_BGSAddonNode* ConstructNiTArray_BGSAddonNode(NiTArray_BGSAddonNode* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142c564a8;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_140123cd0

// @f4 0x140123d20
namespace f4m_140123d20 {
// NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> (Gamebryo array of 8-byte TESObjectCELL* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_TESObjectCELL {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> (src: RTTI)
extern const void* const DAT_142c56488[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>>(maxSize, growBy)
NiTArray_TESObjectCELL* ConstructNiTArray_TESObjectCELL(NiTArray_TESObjectCELL* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142c56488;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace f4m_140123d20

// @f4 0x140123da0
namespace f4m_140123da0 {
// NiTPrimitiveArray<BGSAddonNode*>, a NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_BGSAddonNode {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>> base and of NiTPrimitiveArray<BGSAddonNode*> (src: RTTI)
extern const void* const DAT_142c564a8[];
extern const void* const DAT_142c564b8[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<BGSAddonNode*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_BGSAddonNode* ConstructNiTPrimitiveArray_BGSAddonNode(NiTPrimitiveArray_BGSAddonNode* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142c564a8;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142c564b8;
    return array;
}
}   // namespace f4m_140123da0

// @f4 0x140123e00
namespace f4m_140123e00 {
// NiTPrimitiveArray<TESObjectCELL*>, a NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_TESObjectCELL {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> base and of NiTPrimitiveArray<TESObjectCELL*> (src: RTTI)
extern const void* const DAT_142c56488[];
extern const void* const DAT_142c56498[];
// NiTMallocInterface allocation
void* FUN_141b3d6c0(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<TESObjectCELL*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_TESObjectCELL* ConstructNiTPrimitiveArray_TESObjectCELL(NiTPrimitiveArray_TESObjectCELL* array, uint16_t maxSize, uint16_t growBy)
{
    array->vtable = DAT_142c56488;
    array->m_usMaxSize = maxSize;
    array->m_usGrowBy = growBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (maxSize) {
        array->m_pBase = (void**)FUN_141b3d6c0(sizeof(void*) * maxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = DAT_142c56498;
    return array;
}
}   // namespace f4m_140123e00

// @f4 0x140123f00
namespace f4m_140123f00 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
void FUN_140d069a0(Object* apThis);
void FUN_140d06340(void* apThis);
extern void* DAT_142c56c68[];

Object* FUN_140123f00(Object* apThis)
{
	FUN_140d069a0(apThis);
	FUN_140d06340(&apThis->k28);
	apThis->pVtable = DAT_142c56c68;
	return apThis;
}
}   // namespace f4m_140123f00

// @f4 0x140123fa0
namespace f4m_140123fa0 {
struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	unsigned int u20;
	char pad24[0x1c];
	Member40 k40;
};
void FUN_140151e30(Object* apThis);
extern void* DAT_142c56748[];
void FUN_14072aa00(void* apThis);
void FUN_1407f1d80(Object* apThis);

Object* FUN_140123fa0(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->u20 = 0;
	apThis->pVtable = DAT_142c56748;
	FUN_14072aa00(&apThis->k40);
	FUN_1407f1d80(apThis);
	return apThis;
}
}   // namespace f4m_140123fa0

// @f4 0x140123fe0
namespace f4m_140123fe0 {
// The constructor of BGSStoryManagerTreeForm: builds the base part, sets its own vtable and clears the 32-bit value at +0x20.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x140151e30, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_140123fe0 {
public:
    Base_140123fe0() { FUN_140151e30(); }
    virtual ~Base_140123fe0();

    void FUN_140151e30();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// src: RTTI
class BGSStoryManagerTreeForm : public Base_140123fe0 {
public:
    BGSStoryManagerTreeForm();
    virtual ~BGSStoryManagerTreeForm();

    uint32_t value;  // 20
};

BGSStoryManagerTreeForm::BGSStoryManagerTreeForm() : value(0)
{
}
}   // namespace f4m_140123fe0

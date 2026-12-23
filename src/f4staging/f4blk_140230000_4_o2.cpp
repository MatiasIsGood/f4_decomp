// src/f4staging/f4blk_140230000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x140234030
namespace f4m_140234030 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140234030 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140234030* FUN_140234030();
};

extern void FUN_141b10d00(void*);

Cls140234030* Cls140234030::FUN_140234030()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140234030

// @f4 0x140234060
namespace f4m_140234060 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140234060(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140234060

// @f4 0x140234080
namespace f4m_140234080 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140234080(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140234080

// @f4 0x1402340a0
namespace f4m_1402340a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402340a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402340a0

// @f4 0x1402340c0
namespace f4m_1402340c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402340c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402340c0

// @f4 0x1402340e0
namespace f4m_1402340e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402340e0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402340e0* FUN_1402340e0();
};

extern void FUN_141b10d00(void*);

Cls1402340e0* Cls1402340e0::FUN_1402340e0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1402340e0

// @f4 0x140234110
namespace f4m_140234110 {
struct ArrayEntry
{
    void* key;
    void* value;
};

class BSTArrayHeapAllocator
{
public:
    ArrayEntry* storage;
    uint32_t capacity;
};

struct BSTArrayCount
{
    uint32_t count;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor
{
    virtual bool Reserve(uint32_t count, uint32_t elementSize);
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* heap) : allocator(heap) {}
};

struct EntryArray : BSTArrayHeapAllocator
{
    BSTArrayCount count;
    EntryArray* FUN_140234110(uint32_t capacity);
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayCount* count);
bool FUN_141b10d50(BSTArrayCount* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

EntryArray* EntryArray::FUN_140234110(uint32_t capacity)
{
    FUN_141b10fd0(this);
    FUN_141b10d00(&count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(this);
    FUN_141b10d50(&count, &reserve, capacity, sizeof(ArrayEntry));
    return this;
}
}   // namespace f4m_140234110

// @f4 0x140234170
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_140234170 {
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
ArrayStorage<BSScrapArrayAllocator>* FUN_140234170(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_140234170
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402341e0
namespace f4m_1402341e0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1402341e0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1402341e0* FUN_1402341e0();
};

extern void FUN_141b10d00(void*);

Cls1402341e0* Cls1402341e0::FUN_1402341e0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1402341e0

// @f4 0x140234210
namespace f4m_140234210 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140234210(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140234210

// @f4 0x140234230
namespace f4m_140234230 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140234230(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140234230

// @f4 0x140234250
namespace f4m_140234250 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140234250 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140234250* FUN_140234250();
};

extern void FUN_141b10d00(void*);

Cls140234250* Cls140234250::FUN_140234250()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140234250

// @f4 0x140234280
namespace f4m_140234280 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140234280 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140234280* FUN_140234280();
};

extern void FUN_141b10d00(void*);

Cls140234280* Cls140234280::FUN_140234280()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140234280

// @f4 0x1402342b0
namespace f4m_1402342b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1402342b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1402342b0

// @f4 0x140234680
namespace f4m_140234680 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_140234680(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140234680

// @f4 0x1402346d0
namespace f4m_1402346d0 {
struct ArenaAllocator
{
    void* arena;
};

struct TableStorage
{
    uint64_t allocationWord00;
    uint64_t allocationWord08;
    uint64_t allocationWord10;
    uint64_t allocationWord18;
    uint64_t allocationWord20;
    uint64_t allocationWord28;
    void* firstEntry;
    uint64_t storageWord38;
    uint64_t storageWord40;
    uint64_t storageWord48;
    uint64_t storageWord50;
    uint64_t storageWord58;
    uint64_t storageWord60;
    uint32_t entryCount;
};

struct ArenaTable
{
    ArenaAllocator allocator;
    uint32_t entryCount;
    uint32_t bucketShift;
    TableStorage* storage;
    void* lastEntry;
};

ArenaAllocator* FUN_141b13830(ArenaAllocator* allocator);
TableStorage* FUN_141b138a0(ArenaAllocator* allocator, uint32_t size);

ArenaTable* FUN_1402346d0(ArenaTable* table)
{
    FUN_141b13830(&table->allocator);
    table->bucketShift = 6;
    table->entryCount = 0;
    table->storage = 0;
    table->lastEntry = 0;
    TableStorage* storage = FUN_141b138a0(&table->allocator, 128);
    storage->entryCount = 0;
    storage->firstEntry = 0;
    table->storage = storage;
    return table;
}
}   // namespace f4m_1402346d0

// @f4 0x1402347b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1402347b0 {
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
EventSourceState* FUN_1402347b0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1402347b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234820
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234820 {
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
EventSourceState* FUN_140234820(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234820
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234890
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234890 {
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
EventSourceState* FUN_140234890(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234890
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234900
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234900 {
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
EventSourceState* FUN_140234900(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234900
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234970
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234970 {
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
EventSourceState* FUN_140234970(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234970
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1402349e0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1402349e0 {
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
EventSourceState* FUN_1402349e0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1402349e0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234a50
namespace f4m_140234a50 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140234a50 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140234a50() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140234a50 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140234a50() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140234a50 {
    EventLock_140234a50 lock;
    SinkArray_140234a50 sinks;
    SinkArray_140234a50 addBuffer;
    SinkArray_140234a50 removeBuffer;
    bool notifying;

    BSTEventSource_140234a50();
};

BSTEventSource_140234a50::BSTEventSource_140234a50() {
    notifying = false;
}
}   // namespace f4m_140234a50

// @f4 0x140234ac0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234ac0 {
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
EventSourceState* FUN_140234ac0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234ac0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234b30
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234b30 {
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
EventSourceState* FUN_140234b30(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234b30
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234ba0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234ba0 {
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
EventSourceState* FUN_140234ba0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234ba0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234c10
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234c10 {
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
EventSourceState* FUN_140234c10(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234c10
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234c80
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140234c80 {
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
EventSourceState* FUN_140234c80(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140234c80
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140234d50
namespace f4m_140234d50 {
struct PooledBlock {
    char pad00[0x30];
    PooledBlock* next; // 30
    char pad38[0x30];
    uint32_t used;     // 68
};

struct PooledBlockAllocator {
    char pad00[8];
    uint32_t blockCount;   // 08
    uint32_t growShift;    // 0c
    PooledBlock* current;  // 10
    PooledBlock* freeList; // 18
};

void FUN_141b13830(PooledBlockAllocator* allocator);
PooledBlock* FUN_141b138a0(PooledBlockAllocator* allocator, uint32_t size);

// src: reasoned name (sets up the allocator and its first empty block)
PooledBlockAllocator* InitPooledBlockAllocator(PooledBlockAllocator* allocator)
{
    FUN_141b13830(allocator);
    allocator->growShift = 6;
    allocator->blockCount = 0;
    allocator->current = 0;
    allocator->freeList = 0;
    PooledBlock* block = FUN_141b138a0(allocator, 0x80);
    block->used = 0;
    block->next = 0;
    allocator->current = block;
    return allocator;
}
}   // namespace f4m_140234d50

// @f4 0x140234dc0
namespace f4m_140234dc0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140234dc0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140234dc0

// @f4 0x140234e00
namespace f4m_140234e00 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140234e00(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140234e00

// @f4 0x140234e40
namespace f4m_140234e40 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140234e40(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140234e40

// @f4 0x140234e80
namespace f4m_140234e80 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140234e80(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140234e80

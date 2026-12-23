// src/f4staging/f4blk_140020000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14002d0b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14002d0b0 {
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
EventSourceState* FUN_14002d0b0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_14002d0b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14002d120
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_14002d120 {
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
EventSourceState* FUN_14002d120(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_14002d120
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14002d210
namespace f4m_14002d210 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_14002d210(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14002d210

// @f4 0x14002d240
namespace f4m_14002d240 {
extern "C" void FUN_141b41d70(void*, uint64_t, uint64_t, void*);

struct S {
    uint64_t f0, f8, f10;
};

void* FUN_14002d240(void* self, void* a2, void* a3, void** a4)
{
    FUN_141b41d70(self, (uint64_t)a3, (uint64_t)a3, a4);
    ((S*)self)->f8 = (uint64_t)*a4;
    ((S*)self)->f10 = (uint64_t)a2;
    return self;
}
}   // namespace f4m_14002d240

// @f4 0x14002d400
namespace f4m_14002d400 {
extern "C" void FUN_14002cec0(void* self);
void* FUN_14002d400(void* self) { FUN_14002cec0(self); return self; }
}   // namespace f4m_14002d400

// @f4 0x14002d420
namespace f4m_14002d420 {
struct S { uint32_t f0; char pad[0xc]; void* f10; };
extern "C" void FUN_141b10d00(void* p);
S* FUN_14002d420(S* self) { self->f0 = 0x80000000u; FUN_141b10d00(&self->f10); return self; }
}   // namespace f4m_14002d420

// @f4 0x14002d5c0
namespace f4m_14002d5c0 {
struct Extra_14002d5c0
{
    uint64_t unk00;                      
};

struct SwapArray_14002d5c0
{
    BSTArrayHeapAllocator allocator;     
    BSTArrayBase count;                  
    Extra_14002d5c0 extra;               
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
void FUN_141b41e40(Extra_14002d5c0* a, Extra_14002d5c0* b);

static inline void swapUint32_14002d5c0(uint32_t& a, uint32_t& b)
{
    uint32_t t = a;
    a = b;
    b = t;
}

static inline void swapPointer_14002d5c0(void*& a, void*& b)
{
    void* t = a;
    a = b;
    b = t;
}

SwapArray_14002d5c0* FUN_14002d5c0(SwapArray_14002d5c0* first, SwapArray_14002d5c0* second)
{
    FUN_141b10fd0(&first->allocator);
    FUN_141b10d00(&first->count);
    FUN_141b41e40(&first->extra, &second->extra);

    swapUint32_14002d5c0(second->count.size, first->count.size);
    swapUint32_14002d5c0(second->allocator.capacity, first->allocator.capacity);
    swapPointer_14002d5c0(second->allocator.data, first->allocator.data);

    return first;
}
}   // namespace f4m_14002d5c0

// @f4 0x14002d630
namespace f4m_14002d630 {
struct S { char pad[0x10]; void* f10; void* f18; };
extern "C" void FUN_141b10fd0(void*);
extern "C" void FUN_141b10d00(void*);
extern "C" void FUN_141b41ca0(void*);
S* FUN_14002d630(S* self) { FUN_141b10fd0(self); FUN_141b10d00(&self->f10); FUN_141b41ca0(&self->f18); return self; }
}   // namespace f4m_14002d630

// @f4 0x14002d670
namespace f4m_14002d670 {
void FUN_141b6efb0(void*, uint32_t, uint32_t);

void* FUN_14002d670(void* self, uint32_t a, uint32_t b, uint32_t c)
{
    FUN_141b6efb0(self, b, c);
    *(uint32_t*)((char*)self + 8) = a;
    return self;
}
}   // namespace f4m_14002d670

// @f4 0x14002d6b0
namespace f4m_14002d6b0 {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14002d6b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAnimationDataCleanupEventPtrArray::FUN_14002d6b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14002d6b0

// @f4 0x14002d6f0
namespace f4m_14002d6f0 {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14002d6f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAnimationDataSetupEventPtrArray::FUN_14002d6f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14002d6f0

// @f4 0x14002d730
namespace f4m_14002d730 {
void FUN_14002e8e0(void*, uint32_t, uint32_t);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

struct S : BSTArrayHeapAllocator {
    uint32_t size;
};

void FUN_14002d730(S* self)
{
    if (self->data) {
        FUN_14002e8e0(self, 0, self->size);
        self->Deallocate();
        self->size = 0;
    }
    FUN_141b10fc0(&self->size);
    FUN_141b11250(self);
}
}   // namespace f4m_14002d730

// @f4 0x14002d770
namespace f4m_14002d770 {
extern "C" {
void FUN_141b41e60(void* elem);
void FUN_141b11be0(void* arr);
void FUN_141b10fc0(void* member);
}

struct _14002d770_Elem {
    uint8_t bytes[8];
};

struct _SmallArr_14002d770 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[8];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear_14002d770();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_14002d770::Clear_14002d770() {
    if (Data()) {
        uint32_t n = size;
        _14002d770_Elem* p = (_14002d770_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            FUN_141b41e60(&p[i]);
        }
        FUN_141b11be0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_14002d770

// @f4 0x14002d870
namespace f4m_14002d870 {
struct AnimationDataCleanupEventSink;  // BSTEventSink<AnimationDataCleanupEvent>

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

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct AnimationDataCleanupEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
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

// BSTEventSource<AnimationDataCleanupEvent>
struct AnimationDataCleanupEventSource {
    BSSpinLock lock;
    AnimationDataCleanupEventSinkPtrArray sinks;
    AnimationDataCleanupEventSinkPtrArray pendingRegisters;
    AnimationDataCleanupEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14002d870();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void AnimationDataCleanupEventSource::FUN_14002d870()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14002d870

// @f4 0x14002d910
namespace f4m_14002d910 {
struct AnimationDataSetupEventSink;  // BSTEventSink<AnimationDataSetupEvent>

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

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct AnimationDataSetupEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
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

// BSTEventSource<AnimationDataSetupEvent>
struct AnimationDataSetupEventSource {
    BSSpinLock lock;
    AnimationDataSetupEventSinkPtrArray sinks;
    AnimationDataSetupEventSinkPtrArray pendingRegisters;
    AnimationDataSetupEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_14002d910();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void AnimationDataSetupEventSource::FUN_14002d910()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_14002d910

// @f4 0x14002d9e0
namespace f4m_14002d9e0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_14002ee70(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_14002d9e0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_14002ee70(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14002d9e0

// @f4 0x14002dba0
namespace f4m_14002dba0 {
extern void* DAT_1458cec80;
void FUN_14002d870(void*);

namespace BSTGlobalEvent { struct KillSDMEvent {}; }
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

typedef BSTEventSink<BSTGlobalEvent::KillSDMEvent> Sink;

void FUN_14002dba0(Sink* self)
{
    FUN_14002d870((char*)self + 0x10);
    self->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::BSTEventSink();
    DAT_1458cec80 = 0;
}
}   // namespace f4m_14002dba0

// @f4 0x14002dbd0
namespace f4m_14002dbd0 {
extern void* DAT_1458cec78;
void FUN_14002d910(void*);

namespace BSTGlobalEvent { struct KillSDMEvent {}; }
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

typedef BSTEventSink<BSTGlobalEvent::KillSDMEvent> Sink;

void FUN_14002dbd0(Sink* self)
{
    FUN_14002d910((char*)self + 0x10);
    self->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::BSTEventSink();
    DAT_1458cec78 = 0;
}
}   // namespace f4m_14002dbd0

// @f4 0x14002dc00
namespace f4m_14002dc00 {
void FUN_141b41e60(void*);
void FUN_14002e8e0(void*, uint32_t, uint32_t);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);

struct S : BSTArrayHeapAllocator {
    uint32_t size;
};

void FUN_14002dc00(S* self)
{
    FUN_141b41e60((char*)self + 0x18);
    if (self->data) {
        FUN_14002e8e0(self, 0, self->size);
        self->Deallocate();
        self->size = 0;
    }
    FUN_141b10fc0(&self->size);
    FUN_141b11250(self);
}
}   // namespace f4m_14002dc00

// @f4 0x14002dc50
namespace f4m_14002dc50 {
void FUN_14002d770(void*);
void FUN_141b41e60(void*);

void FUN_14002dc50(char* self)
{
    FUN_14002d770(self + 8);
    FUN_141b41e60(self);
}
}   // namespace f4m_14002dc50

// @f4 0x14002dd90
namespace f4m_14002dd90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(void*);
void FUN_14002e8e0(void*, uint32_t, uint32_t);
void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

struct S : BSTArrayHeapAllocator {
    uint32_t size;
};

int FUN_14002dd90(void*, void*, S* p)
{
    if (p) {
        FUN_141b41e60((char*)p + 0x18);
        if (p->data) {
            FUN_14002e8e0(p, 0, p->size);
            p->Deallocate();
            p->size = 0;
        }
        FUN_141b10fc0(&p->size);
        FUN_141b11250(p);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, p, 0);
    }
    return true;
}
}   // namespace f4m_14002dd90

// @f4 0x14002de40
namespace f4m_14002de40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14002de40(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14002de40

// @f4 0x14002de90
namespace f4m_14002de90 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4b930;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14002de90(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4b930;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14002de90

// @f4 0x14002dee0
namespace f4m_14002dee0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4b918;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14002dee0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4b918;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14002dee0

// @f4 0x14002df30
namespace f4m_14002df30 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c4b900;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14002df30(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c4b900;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14002df30

// @f4 0x14002df80
namespace f4m_14002df80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14002df80(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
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
}   // namespace f4m_14002df80

// @f4 0x14002dfe0
namespace f4m_14002dfe0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_1458cec80;

struct EventSource14002dfe0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource14002dfe0* FUN_14002dfe0(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_14002d870(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource14002dfe0* EventSource14002dfe0::FUN_14002dfe0(uint32_t flags)
{
    FUN_14002d870(source);
    vftable = DAT_142c4b900;
    DAT_1458cec80 = NULL;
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
}   // namespace f4m_14002dfe0

// src/f4staging/f4blk_141b10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x141b1b000
namespace f4m_141b1b000 {
class Heap_1458cec18 {
public:
    virtual void Slot00(unsigned int flags);
};

extern Heap_1458cec18* DAT_1458cec18;
extern bool DAT_145b5bc5b;

// src: reasoned; destroys the global heap (slot 0 with 0) and clears it, once it was created. Name unknown.
void FUN_141b1b000()
{
    if (DAT_145b5bc5b) {
        if (DAT_1458cec18) {
            DAT_1458cec18->Slot00(0);
            DAT_1458cec18 = 0;
        }
        DAT_145b5bc5b = false;
    }
}
}   // namespace f4m_141b1b000

// @f4 0x141b1b040
namespace f4m_141b1b040 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b1b040: construct the array allocator and base, then return it.
void* FUN_141b1b040(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b1b040

// @f4 0x141b1b080
namespace f4m_141b1b080 {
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
struct LockedLists141B1B080 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B1B080();
};

// Starts unlocked with empty lists.
LockedLists141B1B080::LockedLists141B1B080() : flag(false)
{
}
}   // namespace f4m_141b1b080

// @f4 0x141b1b160
namespace f4m_141b1b160 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes the one object of a class reachable through a global.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
template <class T, T** Instance>
struct BSTSingletonSDM {
    BSTSingletonSDM() { *Instance = static_cast<T*>(this); }

    uint64_t unknown00;
};

class BSTGlobalEvent;
// The one BSTGlobalEvent.  src: reasoned (.data)
extern BSTGlobalEvent* DAT_1458cec18;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// Sends events of one type to the sinks registered for them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTEventSourceData {
    BSTEventSourceData() : notifying(false) {}

    BSReadWriteLock lock;
    BSTArray sinks;
    BSTArray pendingRegisters;
    BSTArray pendingUnregisters;
    bool notifying;
};

// Keeps the event sources that anyone can reach.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, &DAT_1458cec18> {
public:
    BSTGlobalEvent();

    virtual ~BSTGlobalEvent();
    BSTEventSourceData sources;
};

// src: modding community (Buffout 4 PDB)
BSTGlobalEvent::BSTGlobalEvent()
{
}
}   // namespace f4m_141b1b160

// @f4 0x141b1b1f0
namespace f4m_141b1b1f0 {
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
struct LockedLists141B1B1F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B1B1F0();
};

// Starts unlocked with empty lists.
LockedLists141B1B1F0::LockedLists141B1B1F0() : flag(false)
{
}
}   // namespace f4m_141b1b1f0

// @f4 0x141b1b260
namespace f4m_141b1b260 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b1b260();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::FUN_141b1b260()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b1b260

// @f4 0x141b1b2c0
namespace f4m_141b1b2c0 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141b1b2c0(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141b1b2c0

// @f4 0x141b1b390
namespace f4m_141b1b390 {
extern void* DAT_142e0b348[]; // ??_7BSTGlobalEvent@@6B@
extern void* DAT_1458cec18; // the singleton

// A flag passed by address.
struct Flag_141b1b390
{
    bool value;
};

void FUN_141b1b5b0(void* sinks, Flag_141b1b390* flag);
void FUN_141b1b2c0(void* sinks);

// src: RTTI
struct BSTGlobalEvent_141b1b390
{
    void FUN_141b1b390(); // destructor

    void**  vtable; // 0x00
    void*   unk08;
    uint8_t sinks[8]; // 0x10
};

void BSTGlobalEvent_141b1b390::FUN_141b1b390()
{
    vtable = DAT_142e0b348;
    Flag_141b1b390 flag = Flag_141b1b390();
    FUN_141b1b5b0(sinks, &flag);
    FUN_141b1b2c0(sinks);
    DAT_1458cec18 = NULL;
}
}   // namespace f4m_141b1b390

// @f4 0x141b1b410
namespace f4m_141b1b410 {
extern const void* const DAT_142e0b348[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void* DAT_1458cec18;

struct KillSDMEvent_141b1b410
{
    uint8_t state;
};

struct EventSource_141b1b410
{
    uint64_t unk00;
};

struct GlobalEvent_141b1b410
{
    const void* const* vtable;
    uint64_t unk08;
    EventSource_141b1b410 source;
};

extern "C" void FUN_141b1b5b0(EventSource_141b1b410* source, const KillSDMEvent_141b1b410* event);
extern "C" void FUN_141b1b2c0(EventSource_141b1b410* source);
extern "C" void FUN_141b0f450(char* heap, int* state);
extern "C" void FUN_141b0f2e0(char* heap, void* object, bool aligned);

// src: PC_PDB_2019 0x141b1b410
GlobalEvent_141b1b410* FUN_141b1b410(GlobalEvent_141b1b410* event, uint32_t flags)
{
    event->vtable = DAT_142e0b348;

    KillSDMEvent_141b1b410 killEvent = KillSDMEvent_141b1b410();
    FUN_141b1b5b0(&event->source, &killEvent);
    FUN_141b1b2c0(&event->source);

    DAT_1458cec18 = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, event, false);
    }

    return event;
}
}   // namespace f4m_141b1b410

// @f4 0x141b1b4a0
namespace f4m_141b1b4a0 {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b1b4a0

// @f4 0x141b1b4f0
namespace f4m_141b1b4f0 {
extern unsigned char DAT_145b5bc60[];
extern void* DAT_1458cec18;
void* FUN_141b1b160(void*);

void FUN_141b1b4f0()
{
    if (DAT_1458cec18 == 0)
    {
        DAT_1458cec18 = FUN_141b1b160(DAT_145b5bc60);
    }
}
}   // namespace f4m_141b1b4f0

// @f4 0x141b1b520
namespace f4m_141b1b520 {
extern unsigned char DAT_145b5bc60[];
extern void* DAT_1458cec18;
void* FUN_141b1b160(void*);

void FUN_141b1b520()
{
    if (DAT_1458cec18 == 0)
    {
        DAT_1458cec18 = FUN_141b1b160(DAT_145b5bc60);
    }
}
}   // namespace f4m_141b1b520

// @f4 0x141b1b550
namespace f4m_141b1b550 {
// BSTGlobalEvent: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent {
public:
    virtual ~BSTGlobalEvent();
};

extern BSTGlobalEvent* g_1458cec18;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEventSDM::KillSDM()
{
    if (g_1458cec18) {
        g_1458cec18->~BSTGlobalEvent();
        g_1458cec18 = nullptr;
    }
}
}   // namespace f4m_141b1b550

// @f4 0x141b1b580
namespace f4m_141b1b580 {
// BSTGlobalEvent: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent {
public:
    virtual ~BSTGlobalEvent();
};

extern BSTGlobalEvent* g_1458cec18;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent>>>
struct BSTGlobalEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEventSDMBase::KillSDM()
{
    if (g_1458cec18) {
        g_1458cec18->~BSTGlobalEvent();
        g_1458cec18 = nullptr;
    }
}
}   // namespace f4m_141b1b580

// @f4 0x141b1b5b0
namespace f4m_141b1b5b0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b1b5b0Functor {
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
        Unknown141b1b5b0Functor functor;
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

class UnknownEvent141b1b5b0;
class Unknown141b1b5b0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b1b5b0 {
public:
    virtual ~UnknownSink141b1b5b0();
    virtual int ProcessEvent(const UnknownEvent141b1b5b0* event, Unknown141b1b5b0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b1b5b0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b1b5b0*> sinks;
    BSTArray<UnknownSink141b1b5b0*> pendingRegisters;
    BSTArray<UnknownSink141b1b5b0*> pendingUnregisters;
    int8_t notifying;

    void FUN_141b1b5b0(const UnknownEvent141b1b5b0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b1b5b0::FUN_141b1b5b0(const UnknownEvent141b1b5b0* event)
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
}   // namespace f4m_141b1b5b0

// @f4 0x141b1b910
namespace f4m_141b1b910 {
struct Member_141b1b910
{
    uint8_t unk00;
};

struct Owner_141b1b910
{
    uint8_t unk00[0x1FE0];
    Member_141b1b910 member; // 0x1FE0
};

// The owner of the member (the member lives at 0x1FE0).
Owner_141b1b910* FUN_141b1b910(Member_141b1b910* member)
{
    return reinterpret_cast<Owner_141b1b910*>(reinterpret_cast<uint8_t*>(member) - 0x1FE0);
}
}   // namespace f4m_141b1b910

// @f4 0x141b1b920
namespace f4m_141b1b920 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* FUN_141b1b920(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_141b1b920

// @f4 0x141b1b940
namespace f4m_141b1b940 {
// Does nothing (an empty override or callback).
void FUN_141b1b940()
{
}
}   // namespace f4m_141b1b940

// @f4 0x141b1b950
namespace f4m_141b1b950 {
struct ListNode_141b1b950 {
    ListNode_141b1b950* prev;     
    ListNode_141b1b950* next;     
    uint16_t unk10;     
    uint16_t unk12;     
    uint16_t unk14;     
    uint16_t unk16;     
    uint16_t unk18;     
    uint16_t unk1a;     
};

struct ListHead_141b1b950 {
    ListNode_141b1b950* head;     
    ListNode_141b1b950* tail;     
    uint32_t unk10;     
    uint32_t unk14;     
    uint32_t unk18;     
};

void FUN_141b1b950(ListHead_141b1b950* list, ListNode_141b1b950* node)
{
    ListNode_141b1b950* next = node->next;

    if (next == node) {
        list->head = 0;
    } else {
        if (node == list->head)
            list->head = next;
        next->prev = node->prev;
        node->prev->next = next;
    }

    if (node == list->tail)
        list->tail = 0;

    uint16_t end = node->unk1a;
    list->unk10 -= end;
    uint16_t start = node->unk18;
    list->unk18 += 0xffffe000;
    list->unk14 += (uint32_t)(end - start);

    node->next = 0;
    node->prev = 0;
}
}   // namespace f4m_141b1b950

// @f4 0x141b1b9b0
namespace f4m_141b1b9b0 {
struct Page_141b1b9b0 {
    Page_141b1b9b0* next;       // 0x00
    Page_141b1b9b0* prev;       // 0x08
    void* freeList;             // 0x10
    uint16_t count;             // 0x18
    uint16_t total;             // 0x1a
};

struct Pool_141b1b9b0 {
    Page_141b1b9b0* head;       // 0x00
    Page_141b1b9b0* tail;       // 0x08
    uint32_t freeCount;         // 0x10
    uint32_t usedCount;         // 0x14
    uint32_t totalBytes;        // 0x18
    uint32_t elementSize;       // 0x1c
};

// FUN_141b1b9b0
void FUN_141b1b9b0(Pool_141b1b9b0* pool, Page_141b1b9b0* page)
{
    page->next = 0;
    page->prev = 0;
    uint32_t size = pool->elementSize;
    uint32_t remaining = 0x1fe0;
    char* element = (char*)page - 0x1fe0;
    void* last = 0;
    uint16_t count = 0;
    while (size <= remaining) {
        remaining -= size;
        *(void**)element = last;
        last = element;
        element += size;
        ++count;
    }
    page->count = count;
    page->total = count;
    page->freeList = last;
    pool->freeCount += count;
    pool->usedCount += page->count - count;
    pool->totalBytes += 0x2000;
    if (pool->head) {
        page->prev = pool->head;
        page->next = pool->head->next;
        pool->head->next->prev = page;
        pool->head->next = page;
    } else {
        page->prev = page;
        page->next = page;
    }
    pool->head = page;
    if (!pool->tail)
        pool->tail = page;
}
}   // namespace f4m_141b1b9b0

// @f4 0x141b1bb40
namespace f4m_141b1bb40 {
// Fixed-size item block: a free list of items and its link in the owner's block ring.
struct PoolBlock {
    PoolBlock* prev;
    PoolBlock* next;
    void** freeList;
    uint16_t capacity;
    uint16_t freeCount;
};

// Ring of item blocks with running item and byte totals.
struct PoolBlockList {
    PoolBlock* head;
    PoolBlock* cursor;
    int32_t freeItems;
    int32_t usedItems;
    int32_t size;

    void Remove(PoolBlock* block) {
        PoolBlock* next = block->next;
        if (next == block) {
            head = 0;
        } else {
            if (block == head)
                head = next;
            next->prev = block->prev;
            block->prev->next = next;
        }
        if (block == cursor)
            cursor = 0;
        uint32_t free = block->freeCount;
        freeItems -= free;
        usedItems -= block->capacity - free;
        size -= 0x2000;
        block->next = 0;
        block->prev = 0;
    }

    void Add(PoolBlock* block) {
        uint32_t free = block->freeCount;
        freeItems += free;
        usedItems += block->capacity - free;
        size += 0x2000;
        if (head) {
            block->next = head;
            block->prev = head->prev;
            head->prev->next = block;
            head->prev = block;
        } else {
            block->next = block;
            block->prev = block;
            head = block;
        }
    }

    void* FUN_141b1bb40(PoolBlock* block);
};

void* PoolBlockList::FUN_141b1bb40(PoolBlock* block) {
    void** item = block->freeList;
    block->freeList = static_cast<void**>(*item);
    --block->freeCount;
    --freeItems;
    ++usedItems;
    if (block->freeCount == 0) {
        Remove(block);
        Add(block);
    } else {
        cursor = block;
    }
    return item;
}
}   // namespace f4m_141b1bb40

// @f4 0x141b1bc20
namespace f4m_141b1bc20 {
struct PoolBlock_141b1bc20 {
    PoolBlock_141b1bc20* next;      // 0x00
    PoolBlock_141b1bc20* prev;      // 0x08
    void* freeList;                 // 0x10
    uint16_t capacity;              // 0x18
    uint16_t freeCount;             // 0x1a
};

struct Pool_141b1bc20 {
    PoolBlock_141b1bc20* head;      // 0x00
    PoolBlock_141b1bc20* tail;      // 0x08
    int32_t freeTotal;              // 0x10
    int32_t usedTotal;              // 0x14
    int32_t bytes;                  // 0x18

    bool FUN_141b1bc20(PoolBlock_141b1bc20* block, void** item);
};

bool Pool_141b1bc20::FUN_141b1bc20(PoolBlock_141b1bc20* block, void** item)
{
    *item = block->freeList;
    ++block->freeCount;
    block->freeList = item;
    --usedTotal;
    ++freeTotal;
    bool result = false;
    if (block->freeCount != 1 || block == head)
        result = block->freeCount == block->capacity;
    else {
    PoolBlock_141b1bc20* prev = block->prev;
    PoolBlock_141b1bc20* null = 0;
    if (prev == block) {
        head = null;
    } else {
        prev->next = block->next;
        block->next->prev = prev;
    }
    if (block == tail)
        tail = null;
    int32_t n = block->freeCount;
    freeTotal -= n;
    usedTotal += n - block->capacity;
    bytes -= 0x2000;
    block->prev = null;
    block->next = null;
    n = block->freeCount;
    freeTotal += n;
    usedTotal += block->capacity - n;
    bytes += 0x2000;
    if (head) {
        block->prev = head;
        block->next = head->next;
        head->next->prev = block;
        head->next = block;
    } else {
        block->prev = block;
        block->next = block;
    }
    head = block;
    if (tail == null)
        tail = block;
    }
    return result;
}
}   // namespace f4m_141b1bc20

// @f4 0x141b1bd00
namespace f4m_141b1bd00 {
struct Chunk_141b1bd00
{
    Chunk_141b1bd00* next;               
    Chunk_141b1bd00* prev;               
    void* block;                         
    uint16_t count;                      
    uint16_t used;                       
    uint16_t blockSize;                  
    uint16_t magic;                      
};

struct Pool_141b1bd00
{
    Chunk_141b1bd00* tail;               
    Chunk_141b1bd00* head;               
    uint32_t count;                      
    uint32_t freeCount;                  
    uint32_t totalSize;                  
    uint32_t blockSize;                  
};

void FUN_141b1bd00(Pool_141b1bd00* pool, Chunk_141b1bd00* chunk, uint8_t* memory)
{
    uint32_t blockSize = pool->blockSize;
    void* previous = 0;

    (&chunk->magic)[0] = 0xdeaf;
    (&chunk->blockSize)[0] = (uint16_t)blockSize;
    chunk->next = 0;
    chunk->prev = 0;

    uint32_t remaining = 0x2000;
    uint16_t count = 0;
    uint8_t* block = memory;
    while (remaining >= blockSize)
    {
        *(void**)block = previous;
        remaining -= blockSize;
        previous = block;
        block += blockSize;
        ++count;
    }

    chunk->count = count;
    chunk->used = count;
    chunk->block = previous;

    pool->count += count;
    pool->freeCount += chunk->count - count;
    pool->totalSize += 0x2000;

    if (pool->tail != 0)
    {
        chunk->prev = pool->tail;
        chunk->next = pool->tail->next;
        pool->tail->next->prev = chunk;
        pool->tail->next = chunk;
    }
    else
    {
        chunk->prev = chunk;
        chunk->next = chunk;
    }

    pool->tail = chunk;
    if (pool->head == 0)
        pool->head = chunk;
}
}   // namespace f4m_141b1bd00

// @f4 0x141b1be00
namespace f4m_141b1be00 {
namespace BSSmallBlockAllocatorUtil {
class UserPoolBase;
}

class BSSmallBlockAllocator;

extern const void* const DAT_142e0b398[];

void FUN_141b1c710(BSSmallBlockAllocator* owner, BSSmallBlockAllocatorUtil::UserPoolBase* pool, unsigned int reserve);

namespace BSSmallBlockAllocatorUtil {

class UserPoolBase {
public:
    struct Pool {
        unsigned __int64 Word0;
        unsigned __int64 Word1;
        unsigned __int64 Word2;
        union {
            unsigned __int64 Word3;
            struct {
                unsigned int Reserved24;
                unsigned int BlockStride;
            };
        };
    };

    UserPoolBase(BSSmallBlockAllocator* apOwner, unsigned __int64 aElemSize, unsigned int aInitialReserve);

    virtual ~UserPoolBase() {}

    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    unsigned int InitialReserve;
    unsigned int BatchModeEnableCount;
};

}

// src: PC_PDB_2019 0x141b1be00
BSSmallBlockAllocatorUtil::UserPoolBase::UserPoolBase(BSSmallBlockAllocator* apOwner, unsigned __int64 aElemSize, unsigned int aInitialReserve)
    : MyPool(), pOwner(apOwner), InitialReserve(aInitialReserve)
{
    MyPool.BlockStride = ((unsigned int)aElemSize + 7u) & ~7u;
    if (apOwner) {
        FUN_141b1c710(apOwner, this, aInitialReserve);
    }
}
}   // namespace f4m_141b1be00

// @f4 0x141b1be60
namespace f4m_141b1be60 {
// The destructor of BSSmallBlockAllocatorUtil::UserPoolBase: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSSmallBlockAllocatorUtil {
// src: RTTI
class UserPoolBase {
public:
    virtual ~UserPoolBase();
};
}

BSSmallBlockAllocatorUtil::UserPoolBase::~UserPoolBase()
{
}
}   // namespace f4m_141b1be60

// @f4 0x141b1be80
namespace f4m_141b1be80 {
void* FUN_141b1c640(void* owner, void* part, bool flag);

// src: reasoned layout: a part at +8 and its owner at +0x28
struct Object_141b1be80 {
    void* unk00;     // 00
    char part[0x20]; // 08
    void* owner;     // 28
};

// src: reasoned; FUN_141b1c640 on the owner with the +8 part and true. Name unknown.
void* FUN_141b1be80(Object_141b1be80* object)
{
    return FUN_141b1c640(object->owner, object->part, true);
}
}   // namespace f4m_141b1be80

// @f4 0x141b1bea0
namespace f4m_141b1bea0 {
void* FUN_141b1c7b0(void* owner, void* object, void* value);

// src: reasoned layout: the owner at +0x28
struct Object_141b1bea0 {
    char unk00[0x28];
    void* owner;     // 28
};

// src: reasoned; FUN_141b1c7b0 on the owner with this object and the value. Name unknown.
void* FUN_141b1bea0(Object_141b1bea0* object, void* value)
{
    return FUN_141b1c7b0(object->owner, object, value);
}
}   // namespace f4m_141b1bea0

// @f4 0x141b1bec0
namespace f4m_141b1bec0 {
struct CriticalSection {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owner;
  void *semaphore;
  size_t spinCount;
};
extern "C" __declspec(dllimport) void
InitializeCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void *
VirtualAlloc(void *, size_t, unsigned long, unsigned long);
enum { MEM_RESERVE = 0x2000, MEM_COMMIT = 0x1000, PAGE_READWRITE = 4 };
struct SmallBlockPage {
  unsigned char storage[0x1fffe0];
  SmallBlockPage *previous, *next;
  void *freeBlocks;
  unsigned short freeCount, nextUnused;
  unsigned char sizeClass;
};
struct SizeClassPool {
  void *active;
  void *retired;
  void *freeList;
  unsigned freeCount, blockSize;
  CriticalSection lock;
  SizeClassPool()
      : active(0), retired(0), freeList(0), freeCount(0), blockSize(0) {
    InitializeCriticalSection(&lock);
  }
};
struct IMemoryStore;
extern void FUN_141b1dfc0(IMemoryStore *);
struct __declspec(novtable) IMemoryStore {
  IMemoryStore() { FUN_141b1dfc0(this); }
  virtual ~IMemoryStore() {}
  virtual size_t Size(const void *) const = 0;
  virtual void GetMemoryStats(struct MemoryStats *) = 0;
  virtual bool ContainsBlockImpl(const void *) const = 0;
  virtual void *AllocateAlignImpl(size_t, unsigned) = 0;
  virtual void DeallocateAlignImpl(void *&) = 0;
  virtual void *TryAllocateImpl(size_t, unsigned) = 0;
};
struct BSSmallBlockAllocator : IMemoryStore {
  BSSmallBlockAllocator(unsigned capacityBytes, unsigned initialBytes);
  virtual ~BSSmallBlockAllocator();
  virtual size_t Size(const void *) const;
  virtual void GetMemoryStats(MemoryStats *);
  virtual bool ContainsBlockImpl(const void *) const;
  virtual void *AllocateAlignImpl(size_t, unsigned);
  virtual void DeallocateAlignImpl(void *&);
  virtual void *TryAllocateImpl(size_t, unsigned);
  SizeClassPool pools[64];
  CriticalSection lock;
  unsigned capacity;
  SmallBlockPage *base, *nextPage, *committedEnd, *available, *current;
  unsigned freeCount;
  bool enabled;
};

static size_t pageBytes(unsigned size) {
  return size < sizeof(SmallBlockPage)
             ? sizeof(SmallBlockPage)
             : (static_cast<size_t>(size) + sizeof(SmallBlockPage) - 1) &
                   ~(sizeof(SmallBlockPage) - 1);
}
// src: RTTI identifies the allocator initialized here.
BSSmallBlockAllocator::BSSmallBlockAllocator(unsigned capacityBytes,
                                             unsigned initial) {

  InitializeCriticalSection(&lock);
  capacity = capacityBytes;
  base = 0;
  nextPage = 0;
  committedEnd = 0;
  available = 0;
  current = 0;
  freeCount = 0;
  enabled = true;
  size_t reserve = pageBytes(capacityBytes), commit = pageBytes(initial);
  base = static_cast<SmallBlockPage *>(
      VirtualAlloc(0, reserve, MEM_RESERVE, PAGE_READWRITE));
  if (base && VirtualAlloc(base, commit, MEM_COMMIT, PAGE_READWRITE)) {
    const unsigned short pageCapacity = 255;
    SmallBlockPage *page = base;
    page->previous = page->next = page;
    page->freeBlocks = 0;
    page->freeCount = pageCapacity;
    page->nextUnused = 0;
    page->sizeClass = 0;
    freeCount += page->freeCount;
    available = page;
    nextPage = committedEnd = reinterpret_cast<SmallBlockPage *>(
        reinterpret_cast<char *>(base) + commit);
    for (++page; page < committedEnd; ++page) {
      page->freeBlocks = 0;
      page->freeCount = pageCapacity;
      page->nextUnused = 0;
      page->sizeClass = 0;
      freeCount += page->freeCount;
      page->next = available;
      page->previous = available->previous;
      available->previous->next = page;
      available->previous = page;
    }
    current = available;
  }
  for (unsigned i = 0; i < 64; ++i)
    pools[i].blockSize = (i + 1) * 8;
}
}   // namespace f4m_141b1bec0

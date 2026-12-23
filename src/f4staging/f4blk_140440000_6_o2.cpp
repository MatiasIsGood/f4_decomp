// src/f4staging/f4blk_140440000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140446000
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140446000 {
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
EventSourceState* FUN_140446000(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140446000
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446070
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140446070 {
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
EventSourceState* FUN_140446070(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140446070
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404460e0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404460e0 {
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
EventSourceState* FUN_1404460e0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1404460e0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446150
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140446150 {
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
EventSourceState* FUN_140446150(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140446150
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404461c0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404461c0 {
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
EventSourceState* FUN_1404461c0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1404461c0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446230
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140446230 {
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
EventSourceState* FUN_140446230(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140446230
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404462a0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404462a0 {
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
EventSourceState* FUN_1404462a0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1404462a0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446310
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140446310 {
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
EventSourceState* FUN_140446310(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140446310
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446380
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140446380 {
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
EventSourceState* FUN_140446380(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140446380
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404463f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404463f0 {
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
EventSourceState* FUN_1404463f0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1404463f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446460
namespace f4m_140446460 {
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
struct LockedLists140446460 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446460();
};

// Starts unlocked with empty lists.
LockedLists140446460::LockedLists140446460() : flag(false)
{
}
}   // namespace f4m_140446460

// @f4 0x1404464d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404464d0 {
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
EventSourceState* FUN_1404464d0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1404464d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446540
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140446540 {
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
EventSourceState* FUN_140446540(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140446540
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404465b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404465b0 {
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
EventSourceState* FUN_1404465b0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1404465b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446620
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140446620 {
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
EventSourceState* FUN_140446620(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140446620
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446690
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140446690 {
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
EventSourceState* FUN_140446690(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_140446690
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140446700
namespace f4m_140446700 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Thread-safe event source constructor initializing lock state and three sink arrays.
// src: reasoned name
struct SpinLockState_140446700 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    SpinLockState_140446700() : owningThread(0), lockCount(0) {}
};

struct EventSinkArray_140446700 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    EventSinkArray_140446700() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140446700 {
    SpinLockState_140446700 lock;
    EventSinkArray_140446700 sinks;
    EventSinkArray_140446700 addBuffer;
    EventSinkArray_140446700 removeBuffer;
    bool notifying;

    BSTEventSource_140446700();
};

BSTEventSource_140446700::BSTEventSource_140446700() {
    notifying = false;
}
}   // namespace f4m_140446700

// @f4 0x140446770
namespace f4m_140446770 {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct QueueLock
{
    uint32_t owner;
    volatile uint32_t depth;

    QueueLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    QueueLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArraySize* FUN_141b10d00(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    FUN_141b10fd0(&array.storage);
    FUN_141b10d00(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* FUN_140446770(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace f4m_140446770

// @f4 0x1404467e0
namespace f4m_1404467e0 {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct QueueLock
{
    uint32_t owner;
    volatile uint32_t depth;

    QueueLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    QueueLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArraySize* FUN_141b10d00(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    FUN_141b10fd0(&array.storage);
    FUN_141b10d00(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* FUN_1404467e0(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace f4m_1404467e0

// @f4 0x140446850
namespace f4m_140446850 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t size;
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage) throw();
ArrayCount* FUN_141b10d00(ArrayCount* count) throw();

struct GuardedArrays
{
    struct Lock
    {
        struct State
        {
            uint32_t owner;
            uint32_t depth;
        };

        union
        {
            volatile State state;
            volatile uint64_t status;
        };

        Lock()
        {
            state.owner = 0;
            state.depth = 0;
            (void)status;
        }
    };

    struct Array
    {
        ArrayStorage storage;
        ArrayCount count;

        Array() throw()
        {
            FUN_141b10fd0(&storage);
            FUN_141b10d00(&count);
        }
    };

    Lock lock;
    Array pending;
    Array active;
    Array completed;
    bool processing;

    __forceinline GuardedArrays() throw() : processing(false) {}
    GuardedArrays* FUN_140446850();
};

GuardedArrays* GuardedArrays::FUN_140446850()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace f4m_140446850

// @f4 0x1404468c0
namespace f4m_1404468c0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_1404468c0 {
public:
    BSTEventSource_1404468c0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_1404468c0::BSTEventSource_1404468c0() : notifying(false)
{
}
}   // namespace f4m_1404468c0

// @f4 0x140446930
namespace f4m_140446930 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140446930 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140446930() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140446930 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140446930() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140446930 {
    EventLock_140446930 lock;
    SinkArray_140446930 sinks;
    SinkArray_140446930 addBuffer;
    SinkArray_140446930 removeBuffer;
    bool notifying;

    BSTEventSource_140446930();
};

BSTEventSource_140446930::BSTEventSource_140446930() {
    notifying = false;
}
}   // namespace f4m_140446930

// @f4 0x1404469a0
namespace f4m_1404469a0 {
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
struct LockedLists1404469A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404469A0();
};

// Starts unlocked with empty lists.
LockedLists1404469A0::LockedLists1404469A0() : flag(false)
{
}
}   // namespace f4m_1404469a0

// @f4 0x140446a10
namespace f4m_140446a10 {
struct ArrayStorage {
    void* entries;
    uint32_t capacity;
};

struct ArraySize {
    uint32_t count;
};

extern "C" {
    void FUN_141b10fd0(ArrayStorage*);
    void FUN_141b10d00(ArraySize*);
}

struct WorkArray {
    ArrayStorage storage;
    ArraySize size;

    void Initialize()
    {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&size);
    }
};

union QueueLock {
    struct {
        volatile uint32_t owner;
        volatile uint32_t depth;
    } counters;
    uint64_t state;

    uint64_t Read() const volatile { return state; }

    void Initialize()
    {
        counters.owner = 0;
        counters.depth = 0;
        (void)Read();
    }
};

struct WorkQueues {
    QueueLock lock;
    WorkArray pending;
    WorkArray active;
    WorkArray completed;
    bool stopped;
};

WorkQueues* FUN_140446a10(WorkQueues* queues)
{
    queues->lock.Initialize();
    queues->pending.Initialize();
    queues->active.Initialize();
    queues->completed.Initialize();
    queues->stopped = false;
    return queues;
}
}   // namespace f4m_140446a10

// @f4 0x140446a80
namespace f4m_140446a80 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140446a80 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140446a80() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140446a80 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140446a80() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140446a80 {
    EventLock_140446a80 lock;
    SinkArray_140446a80 sinks;
    SinkArray_140446a80 addBuffer;
    SinkArray_140446a80 removeBuffer;
    bool notifying;

    BSTEventSource_140446a80();
};

BSTEventSource_140446a80::BSTEventSource_140446a80() {
    notifying = false;
}
}   // namespace f4m_140446a80

// @f4 0x140446af0
namespace f4m_140446af0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t size;
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage) throw();
ArrayCount* FUN_141b10d00(ArrayCount* count) throw();

struct GuardedArrays
{
    struct Lock
    {
        struct State
        {
            uint32_t owner;
            uint32_t depth;
        };

        union
        {
            volatile State state;
            volatile uint64_t status;
        };

        Lock()
        {
            state.owner = 0;
            state.depth = 0;
            (void)status;
        }
    };

    struct Array
    {
        ArrayStorage storage;
        ArrayCount count;

        Array() throw()
        {
            FUN_141b10fd0(&storage);
            FUN_141b10d00(&count);
        }
    };

    Lock lock;
    Array pending;
    Array active;
    Array completed;
    bool processing;

    __forceinline GuardedArrays() throw() : processing(false) {}
    GuardedArrays* FUN_140446af0();
};

GuardedArrays* GuardedArrays::FUN_140446af0()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace f4m_140446af0

// @f4 0x140446b60
namespace f4m_140446b60 {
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
struct LockedLists140446B60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446B60();
};

// Starts unlocked with empty lists.
LockedLists140446B60::LockedLists140446B60() : flag(false)
{
}
}   // namespace f4m_140446b60

// @f4 0x140446bd0
namespace f4m_140446bd0 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140446bd0 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140446bd0() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140446bd0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140446bd0() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140446bd0 {
    EventLock_140446bd0 lock;
    SinkArray_140446bd0 sinks;
    SinkArray_140446bd0 addBuffer;
    SinkArray_140446bd0 removeBuffer;
    bool notifying;

    BSTEventSource_140446bd0();
};

BSTEventSource_140446bd0::BSTEventSource_140446bd0() {
    notifying = false;
}
}   // namespace f4m_140446bd0

// @f4 0x140446c40
namespace f4m_140446c40 {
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
struct LockedLists140446C40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446C40();
};

// Starts unlocked with empty lists.
LockedLists140446C40::LockedLists140446C40() : flag(false)
{
}
}   // namespace f4m_140446c40

// @f4 0x140446cb0
namespace f4m_140446cb0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140446cb0 {
public:
    BSTEventSource_140446cb0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140446cb0::BSTEventSource_140446cb0() : notifying(false)
{
}
}   // namespace f4m_140446cb0

// @f4 0x140446d20
namespace f4m_140446d20 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140446d20 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140446d20() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140446d20 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140446d20() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140446d20 {
    EventLock_140446d20 lock;
    SinkArray_140446d20 sinks;
    SinkArray_140446d20 addBuffer;
    SinkArray_140446d20 removeBuffer;
    bool notifying;

    BSTEventSource_140446d20();
};

BSTEventSource_140446d20::BSTEventSource_140446d20() {
    notifying = false;
}
}   // namespace f4m_140446d20

// @f4 0x140446d90
namespace f4m_140446d90 {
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
struct LockedLists140446D90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446D90();
};

// Starts unlocked with empty lists.
LockedLists140446D90::LockedLists140446D90() : flag(false)
{
}
}   // namespace f4m_140446d90

// @f4 0x140446e00
namespace f4m_140446e00 {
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
struct LockedLists140446E00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446E00();
};

// Starts unlocked with empty lists.
LockedLists140446E00::LockedLists140446E00() : flag(false)
{
}
}   // namespace f4m_140446e00

// @f4 0x140446e70
namespace f4m_140446e70 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140446e70 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140446e70() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140446e70 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140446e70() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140446e70 {
    EventLock_140446e70 lock;
    SinkArray_140446e70 sinks;
    SinkArray_140446e70 addBuffer;
    SinkArray_140446e70 removeBuffer;
    bool notifying;

    BSTEventSource_140446e70();
};

BSTEventSource_140446e70::BSTEventSource_140446e70() {
    notifying = false;
}
}   // namespace f4m_140446e70

// @f4 0x140446ee0
namespace f4m_140446ee0 {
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
struct LockedLists140446EE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140446EE0();
};

// Starts unlocked with empty lists.
LockedLists140446EE0::LockedLists140446EE0() : flag(false)
{
}
}   // namespace f4m_140446ee0

// @f4 0x140446f50
namespace f4m_140446f50 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140446f50 {
public:
    BSTEventSource_140446f50();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140446f50::BSTEventSource_140446f50() : notifying(false)
{
}
}   // namespace f4m_140446f50

// @f4 0x140446fc0
namespace f4m_140446fc0 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140446fc0 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140446fc0() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140446fc0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140446fc0() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140446fc0 {
    EventLock_140446fc0 lock;
    SinkArray_140446fc0 sinks;
    SinkArray_140446fc0 addBuffer;
    SinkArray_140446fc0 removeBuffer;
    bool notifying;

    BSTEventSource_140446fc0();
};

BSTEventSource_140446fc0::BSTEventSource_140446fc0() {
    notifying = false;
}
}   // namespace f4m_140446fc0

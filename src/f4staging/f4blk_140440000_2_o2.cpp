// src/f4staging/f4blk_140440000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x140442050
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442050 {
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

extern EventSourceState DAT_1459d79c0;
extern uint32_t DAT_1459d7a18;
extern void FUN_142b6a630();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442050()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7a18 & initialized) == 0) {
        DAT_1459d7a18 |= initialized;
        DAT_1459d79c0.Initialize();
        FUN_142936bcc(&FUN_142b6a630);
    }
    return &DAT_1459d79c0;
}
}   // namespace f4m_140442050
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404420f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404420f0 {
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

extern EventSourceState DAT_1459d7a20;
extern uint32_t DAT_1459d7a78;
extern void FUN_142b6a640();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404420f0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7a78 & initialized) == 0) {
        DAT_1459d7a78 |= initialized;
        DAT_1459d7a20.Initialize();
        FUN_142936bcc(&FUN_142b6a640);
    }
    return &DAT_1459d7a20;
}
}   // namespace f4m_1404420f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442190
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442190 {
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

extern EventSourceState DAT_1459d7de0;
extern uint32_t DAT_1459d7e38;
extern void FUN_142b6a650();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442190()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7e38 & initialized) == 0) {
        DAT_1459d7e38 |= initialized;
        DAT_1459d7de0.Initialize();
        FUN_142936bcc(&FUN_142b6a650);
    }
    return &DAT_1459d7de0;
}
}   // namespace f4m_140442190
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442230
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442230 {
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

extern EventSourceState DAT_1459d7e40;
extern uint32_t DAT_1459d7e98;
extern void FUN_142b6a660();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442230()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7e98 & initialized) == 0) {
        DAT_1459d7e98 |= initialized;
        DAT_1459d7e40.Initialize();
        FUN_142936bcc(&FUN_142b6a660);
    }
    return &DAT_1459d7e40;
}
}   // namespace f4m_140442230
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404422d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404422d0 {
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

extern EventSourceState DAT_1459d7ea0;
extern uint32_t DAT_1459d7ef8;
extern void FUN_142b6a670();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404422d0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7ef8 & initialized) == 0) {
        DAT_1459d7ef8 |= initialized;
        DAT_1459d7ea0.Initialize();
        FUN_142936bcc(&FUN_142b6a670);
    }
    return &DAT_1459d7ea0;
}
}   // namespace f4m_1404422d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442370
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442370 {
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

extern EventSourceState DAT_1459d7f00;
extern uint32_t DAT_1459d7f58;
extern void FUN_142b6a680();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442370()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7f58 & initialized) == 0) {
        DAT_1459d7f58 |= initialized;
        DAT_1459d7f00.Initialize();
        FUN_142936bcc(&FUN_142b6a680);
    }
    return &DAT_1459d7f00;
}
}   // namespace f4m_140442370
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442410
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442410 {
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

extern EventSourceState DAT_1459d8fe0;
extern uint32_t DAT_1459d9038;
extern void FUN_142b6a690();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442410()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9038 & initialized) == 0) {
        DAT_1459d9038 |= initialized;
        DAT_1459d8fe0.Initialize();
        FUN_142936bcc(&FUN_142b6a690);
    }
    return &DAT_1459d8fe0;
}
}   // namespace f4m_140442410
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404424b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404424b0 {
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

extern EventSourceState DAT_1459d7a80;
extern uint32_t DAT_1459d7ad8;
extern void FUN_142b6a6a0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404424b0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7ad8 & initialized) == 0) {
        DAT_1459d7ad8 |= initialized;
        DAT_1459d7a80.Initialize();
        FUN_142936bcc(&FUN_142b6a6a0);
    }
    return &DAT_1459d7a80;
}
}   // namespace f4m_1404424b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442550
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442550 {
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

extern EventSourceState DAT_1459d7ba0;
extern uint32_t DAT_1459d7bf8;
extern void FUN_142b6a6b0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442550()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7bf8 & initialized) == 0) {
        DAT_1459d7bf8 |= initialized;
        DAT_1459d7ba0.Initialize();
        FUN_142936bcc(&FUN_142b6a6b0);
    }
    return &DAT_1459d7ba0;
}
}   // namespace f4m_140442550
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404425f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404425f0 {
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

extern EventSourceState DAT_1459d7b40;
extern uint32_t DAT_1459d7b98;
extern void FUN_142b6a6c0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404425f0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7b98 & initialized) == 0) {
        DAT_1459d7b98 |= initialized;
        DAT_1459d7b40.Initialize();
        FUN_142936bcc(&FUN_142b6a6c0);
    }
    return &DAT_1459d7b40;
}
}   // namespace f4m_1404425f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442690
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442690 {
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

extern EventSourceState DAT_1459d7c00;
extern uint32_t DAT_1459d7c58;
extern void FUN_142b6a6d0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442690()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7c58 & initialized) == 0) {
        DAT_1459d7c58 |= initialized;
        DAT_1459d7c00.Initialize();
        FUN_142936bcc(&FUN_142b6a6d0);
    }
    return &DAT_1459d7c00;
}
}   // namespace f4m_140442690
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442730
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442730 {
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

extern EventSourceState DAT_1459d7c60;
extern uint32_t DAT_1459d7cb8;
extern void FUN_142b6a6e0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442730()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7cb8 & initialized) == 0) {
        DAT_1459d7cb8 |= initialized;
        DAT_1459d7c60.Initialize();
        FUN_142936bcc(&FUN_142b6a6e0);
    }
    return &DAT_1459d7c60;
}
}   // namespace f4m_140442730
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404427d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404427d0 {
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

extern EventSourceState DAT_1459d7cc0;
extern uint32_t DAT_1459d7d18;
extern void FUN_142b6a6f0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404427d0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7d18 & initialized) == 0) {
        DAT_1459d7d18 |= initialized;
        DAT_1459d7cc0.Initialize();
        FUN_142936bcc(&FUN_142b6a6f0);
    }
    return &DAT_1459d7cc0;
}
}   // namespace f4m_1404427d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442870
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442870 {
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

extern EventSourceState DAT_1459d7f60;
extern uint32_t DAT_1459d7fb8;
extern void FUN_142b6a700();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442870()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7fb8 & initialized) == 0) {
        DAT_1459d7fb8 |= initialized;
        DAT_1459d7f60.Initialize();
        FUN_142936bcc(&FUN_142b6a700);
    }
    return &DAT_1459d7f60;
}
}   // namespace f4m_140442870
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442910
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442910 {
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

extern EventSourceState DAT_1459d7d20;
extern uint32_t DAT_1459d7d78;
extern void FUN_142b6a710();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442910()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7d78 & initialized) == 0) {
        DAT_1459d7d78 |= initialized;
        DAT_1459d7d20.Initialize();
        FUN_142936bcc(&FUN_142b6a710);
    }
    return &DAT_1459d7d20;
}
}   // namespace f4m_140442910
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404429b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404429b0 {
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

extern EventSourceState DAT_1459d7d80;
extern uint32_t DAT_1459d7dd8;
extern void FUN_142b6a720();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404429b0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7dd8 & initialized) == 0) {
        DAT_1459d7dd8 |= initialized;
        DAT_1459d7d80.Initialize();
        FUN_142936bcc(&FUN_142b6a720);
    }
    return &DAT_1459d7d80;
}
}   // namespace f4m_1404429b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442a50
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442a50 {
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

extern EventSourceState DAT_1459d7780;
extern uint32_t DAT_1459d77d8;
extern void FUN_142b6a730();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442a50()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d77d8 & initialized) == 0) {
        DAT_1459d77d8 |= initialized;
        DAT_1459d7780.Initialize();
        FUN_142936bcc(&FUN_142b6a730);
    }
    return &DAT_1459d7780;
}
}   // namespace f4m_140442a50
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442af0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442af0 {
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

extern EventSourceState DAT_1459d7fc0;
extern uint32_t DAT_1459d8018;
extern void FUN_142b6a740();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442af0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8018 & initialized) == 0) {
        DAT_1459d8018 |= initialized;
        DAT_1459d7fc0.Initialize();
        FUN_142936bcc(&FUN_142b6a740);
    }
    return &DAT_1459d7fc0;
}
}   // namespace f4m_140442af0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442b90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442b90 {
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

extern EventSourceState DAT_1459d8020;
extern uint32_t DAT_1459d8078;
extern void FUN_142b6a750();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442b90()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8078 & initialized) == 0) {
        DAT_1459d8078 |= initialized;
        DAT_1459d8020.Initialize();
        FUN_142936bcc(&FUN_142b6a750);
    }
    return &DAT_1459d8020;
}
}   // namespace f4m_140442b90
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442c30
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442c30 {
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

extern EventSourceState DAT_1459d8080;
extern uint32_t DAT_1459d80d8;
extern void FUN_142b6a760();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442c30()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d80d8 & initialized) == 0) {
        DAT_1459d80d8 |= initialized;
        DAT_1459d8080.Initialize();
        FUN_142936bcc(&FUN_142b6a760);
    }
    return &DAT_1459d8080;
}
}   // namespace f4m_140442c30
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442cd0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442cd0 {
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

extern EventSourceState DAT_1459d80e0;
extern uint32_t DAT_1459d8138;
extern void FUN_142b6a770();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442cd0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8138 & initialized) == 0) {
        DAT_1459d8138 |= initialized;
        DAT_1459d80e0.Initialize();
        FUN_142936bcc(&FUN_142b6a770);
    }
    return &DAT_1459d80e0;
}
}   // namespace f4m_140442cd0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442d70
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442d70 {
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

extern EventSourceState DAT_1459d82c0;
extern uint32_t DAT_1459d8318;
extern void FUN_142b6a780();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442d70()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8318 & initialized) == 0) {
        DAT_1459d8318 |= initialized;
        DAT_1459d82c0.Initialize();
        FUN_142936bcc(&FUN_142b6a780);
    }
    return &DAT_1459d82c0;
}
}   // namespace f4m_140442d70
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442e10
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442e10 {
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

extern EventSourceState DAT_1459d9040;
extern uint32_t DAT_1459d9098;
extern void FUN_142b6a790();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442e10()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9098 & initialized) == 0) {
        DAT_1459d9098 |= initialized;
        DAT_1459d9040.Initialize();
        FUN_142936bcc(&FUN_142b6a790);
    }
    return &DAT_1459d9040;
}
}   // namespace f4m_140442e10
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442eb0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442eb0 {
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

extern EventSourceState DAT_1459d83e0;
extern uint32_t DAT_1459d8438;
extern void FUN_142b6a7a0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442eb0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8438 & initialized) == 0) {
        DAT_1459d8438 |= initialized;
        DAT_1459d83e0.Initialize();
        FUN_142936bcc(&FUN_142b6a7a0);
    }
    return &DAT_1459d83e0;
}
}   // namespace f4m_140442eb0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140442f50
namespace f4m_140442f50 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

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
class BSTEventSource_140442f50 {
public:
    BSTEventSource_140442f50() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_1459d8378;
extern BSTEventSource_140442f50 DAT_1459d8320;
void DAT_142b6a7b0();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140442f50* GetEventSource_140442f50()
{
    if (!(DAT_1459d8378 & 1)) {
        DAT_1459d8378 |= 1;
        DAT_1459d8320.BSTEventSource_140442f50::BSTEventSource_140442f50();
        FUN_142936bcc(DAT_142b6a7b0);
    }
    return &DAT_1459d8320;
}
}   // namespace f4m_140442f50

// @f4 0x140442ff0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140442ff0 {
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

extern EventSourceState DAT_1459d8380;
extern uint32_t DAT_1459d83d8;
extern void FUN_142b6a7c0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140442ff0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d83d8 & initialized) == 0) {
        DAT_1459d83d8 |= initialized;
        DAT_1459d8380.Initialize();
        FUN_142936bcc(&FUN_142b6a7c0);
    }
    return &DAT_1459d8380;
}
}   // namespace f4m_140442ff0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

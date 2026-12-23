// src/f4staging/f4blk_140440000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140443090
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443090 {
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

extern EventSourceState DAT_1459d8440;
extern uint32_t DAT_1459d8498;
extern void FUN_142b6a7d0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443090()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8498 & initialized) == 0) {
        DAT_1459d8498 |= initialized;
        DAT_1459d8440.Initialize();
        FUN_142936bcc(&FUN_142b6a7d0);
    }
    return &DAT_1459d8440;
}
}   // namespace f4m_140443090
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443130
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443130 {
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

extern EventSourceState DAT_1459d84a0;
extern uint32_t DAT_1459d84f8;
extern void FUN_142b6a7e0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443130()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d84f8 & initialized) == 0) {
        DAT_1459d84f8 |= initialized;
        DAT_1459d84a0.Initialize();
        FUN_142936bcc(&FUN_142b6a7e0);
    }
    return &DAT_1459d84a0;
}
}   // namespace f4m_140443130
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404431d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404431d0 {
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

extern EventSourceState DAT_1459d8500;
extern uint32_t DAT_1459d8558;
extern void FUN_142b6a7f0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404431d0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8558 & initialized) == 0) {
        DAT_1459d8558 |= initialized;
        DAT_1459d8500.Initialize();
        FUN_142936bcc(&FUN_142b6a7f0);
    }
    return &DAT_1459d8500;
}
}   // namespace f4m_1404431d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443270
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443270 {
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

extern EventSourceState DAT_1459d8c80;
extern uint32_t DAT_1459d8cd8;
extern void FUN_142b6a800();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443270()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8cd8 & initialized) == 0) {
        DAT_1459d8cd8 |= initialized;
        DAT_1459d8c80.Initialize();
        FUN_142936bcc(&FUN_142b6a800);
    }
    return &DAT_1459d8c80;
}
}   // namespace f4m_140443270
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443310
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443310 {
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

extern EventSourceState DAT_1459d9100;
extern uint32_t DAT_1459d9158;
extern void FUN_142b6a810();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443310()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9158 & initialized) == 0) {
        DAT_1459d9158 |= initialized;
        DAT_1459d9100.Initialize();
        FUN_142936bcc(&FUN_142b6a810);
    }
    return &DAT_1459d9100;
}
}   // namespace f4m_140443310
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404433b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404433b0 {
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

extern EventSourceState DAT_1459d8560;
extern uint32_t DAT_1459d85b8;
extern void FUN_142b6a820();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404433b0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d85b8 & initialized) == 0) {
        DAT_1459d85b8 |= initialized;
        DAT_1459d8560.Initialize();
        FUN_142936bcc(&FUN_142b6a820);
    }
    return &DAT_1459d8560;
}
}   // namespace f4m_1404433b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443450
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443450 {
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

extern EventSourceState DAT_1459d85c0;
extern uint32_t DAT_1459d8618;
extern void FUN_142b6a830();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443450()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8618 & initialized) == 0) {
        DAT_1459d8618 |= initialized;
        DAT_1459d85c0.Initialize();
        FUN_142936bcc(&FUN_142b6a830);
    }
    return &DAT_1459d85c0;
}
}   // namespace f4m_140443450
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404434f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404434f0 {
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

extern EventSourceState DAT_1459d8620;
extern uint32_t DAT_1459d8678;
extern void FUN_142b6a840();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404434f0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8678 & initialized) == 0) {
        DAT_1459d8678 |= initialized;
        DAT_1459d8620.Initialize();
        FUN_142936bcc(&FUN_142b6a840);
    }
    return &DAT_1459d8620;
}
}   // namespace f4m_1404434f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443590
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443590 {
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

extern EventSourceState DAT_1459d90a0;
extern uint32_t DAT_1459d90f8;
extern void FUN_142b6a850();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443590()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d90f8 & initialized) == 0) {
        DAT_1459d90f8 |= initialized;
        DAT_1459d90a0.Initialize();
        FUN_142936bcc(&FUN_142b6a850);
    }
    return &DAT_1459d90a0;
}
}   // namespace f4m_140443590
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443630
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443630 {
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

extern EventSourceState DAT_1459d8680;
extern uint32_t DAT_1459d86d8;
extern void FUN_142b6a860();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443630()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d86d8 & initialized) == 0) {
        DAT_1459d86d8 |= initialized;
        DAT_1459d8680.Initialize();
        FUN_142936bcc(&FUN_142b6a860);
    }
    return &DAT_1459d8680;
}
}   // namespace f4m_140443630
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404436d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404436d0 {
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

extern EventSourceState DAT_1459d86e0;
extern uint32_t DAT_1459d8738;
extern void FUN_142b6a870();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404436d0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8738 & initialized) == 0) {
        DAT_1459d8738 |= initialized;
        DAT_1459d86e0.Initialize();
        FUN_142936bcc(&FUN_142b6a870);
    }
    return &DAT_1459d86e0;
}
}   // namespace f4m_1404436d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443770
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443770 {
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

extern EventSourceState DAT_1459d8740;
extern uint32_t DAT_1459d8798;
extern void FUN_142b6a880();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443770()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8798 & initialized) == 0) {
        DAT_1459d8798 |= initialized;
        DAT_1459d8740.Initialize();
        FUN_142936bcc(&FUN_142b6a880);
    }
    return &DAT_1459d8740;
}
}   // namespace f4m_140443770
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443810
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443810 {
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

extern EventSourceState DAT_1459d87a0;
extern uint32_t DAT_1459d87f8;
extern void FUN_142b6a890();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443810()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d87f8 & initialized) == 0) {
        DAT_1459d87f8 |= initialized;
        DAT_1459d87a0.Initialize();
        FUN_142936bcc(&FUN_142b6a890);
    }
    return &DAT_1459d87a0;
}
}   // namespace f4m_140443810
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404438b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404438b0 {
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

extern EventSourceState DAT_1459d8800;
extern uint32_t DAT_1459d8858;
extern void FUN_142b6a8a0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404438b0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8858 & initialized) == 0) {
        DAT_1459d8858 |= initialized;
        DAT_1459d8800.Initialize();
        FUN_142936bcc(&FUN_142b6a8a0);
    }
    return &DAT_1459d8800;
}
}   // namespace f4m_1404438b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443950
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443950 {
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

extern EventSourceState DAT_1459d8860;
extern uint32_t DAT_1459d88b8;
extern void FUN_142b6a8b0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443950()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d88b8 & initialized) == 0) {
        DAT_1459d88b8 |= initialized;
        DAT_1459d8860.Initialize();
        FUN_142936bcc(&FUN_142b6a8b0);
    }
    return &DAT_1459d8860;
}
}   // namespace f4m_140443950
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404439f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404439f0 {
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

extern EventSourceState DAT_1459d88c0;
extern uint32_t DAT_1459d8918;
extern void FUN_142b6a8c0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404439f0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8918 & initialized) == 0) {
        DAT_1459d8918 |= initialized;
        DAT_1459d88c0.Initialize();
        FUN_142936bcc(&FUN_142b6a8c0);
    }
    return &DAT_1459d88c0;
}
}   // namespace f4m_1404439f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443a90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443a90 {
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

extern EventSourceState DAT_1459d8980;
extern uint32_t DAT_1459d89d8;
extern void FUN_142b6a8d0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443a90()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d89d8 & initialized) == 0) {
        DAT_1459d89d8 |= initialized;
        DAT_1459d8980.Initialize();
        FUN_142936bcc(&FUN_142b6a8d0);
    }
    return &DAT_1459d8980;
}
}   // namespace f4m_140443a90
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443b30
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443b30 {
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

extern EventSourceState DAT_1459d8920;
extern uint32_t DAT_1459d8978;
extern void FUN_142b6a8e0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443b30()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8978 & initialized) == 0) {
        DAT_1459d8978 |= initialized;
        DAT_1459d8920.Initialize();
        FUN_142936bcc(&FUN_142b6a8e0);
    }
    return &DAT_1459d8920;
}
}   // namespace f4m_140443b30
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443bd0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443bd0 {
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

extern EventSourceState DAT_1459d89e0;
extern uint32_t DAT_1459d8a38;
extern void FUN_142b6a8f0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443bd0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8a38 & initialized) == 0) {
        DAT_1459d8a38 |= initialized;
        DAT_1459d89e0.Initialize();
        FUN_142936bcc(&FUN_142b6a8f0);
    }
    return &DAT_1459d89e0;
}
}   // namespace f4m_140443bd0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443c70
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443c70 {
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

extern EventSourceState DAT_1459d8a40;
extern uint32_t DAT_1459d8a98;
extern void FUN_142b6a900();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443c70()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8a98 & initialized) == 0) {
        DAT_1459d8a98 |= initialized;
        DAT_1459d8a40.Initialize();
        FUN_142936bcc(&FUN_142b6a900);
    }
    return &DAT_1459d8a40;
}
}   // namespace f4m_140443c70
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443d10
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443d10 {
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

extern EventSourceState DAT_1459d8aa0;
extern uint32_t DAT_1459d8af8;
extern void FUN_142b6a910();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443d10()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8af8 & initialized) == 0) {
        DAT_1459d8af8 |= initialized;
        DAT_1459d8aa0.Initialize();
        FUN_142936bcc(&FUN_142b6a910);
    }
    return &DAT_1459d8aa0;
}
}   // namespace f4m_140443d10
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443db0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443db0 {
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

extern EventSourceState DAT_1459d8b00;
extern uint32_t DAT_1459d8b58;
extern void FUN_142b6a920();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443db0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8b58 & initialized) == 0) {
        DAT_1459d8b58 |= initialized;
        DAT_1459d8b00.Initialize();
        FUN_142936bcc(&FUN_142b6a920);
    }
    return &DAT_1459d8b00;
}
}   // namespace f4m_140443db0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443e50
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443e50 {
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

extern EventSourceState DAT_1459d8b60;
extern uint32_t DAT_1459d8bb8;
extern void FUN_142b6a930();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443e50()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8bb8 & initialized) == 0) {
        DAT_1459d8bb8 |= initialized;
        DAT_1459d8b60.Initialize();
        FUN_142936bcc(&FUN_142b6a930);
    }
    return &DAT_1459d8b60;
}
}   // namespace f4m_140443e50
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443ef0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443ef0 {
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

extern EventSourceState DAT_1459d8f80;
extern uint32_t DAT_1459d8fd8;
extern void FUN_142b6a940();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443ef0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8fd8 & initialized) == 0) {
        DAT_1459d8fd8 |= initialized;
        DAT_1459d8f80.Initialize();
        FUN_142936bcc(&FUN_142b6a940);
    }
    return &DAT_1459d8f80;
}
}   // namespace f4m_140443ef0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140443f90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140443f90 {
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

extern EventSourceState DAT_1459d8bc0;
extern uint32_t DAT_1459d8c18;
extern void FUN_142b6a950();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140443f90()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8c18 & initialized) == 0) {
        DAT_1459d8c18 |= initialized;
        DAT_1459d8bc0.Initialize();
        FUN_142936bcc(&FUN_142b6a950);
    }
    return &DAT_1459d8bc0;
}
}   // namespace f4m_140443f90
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

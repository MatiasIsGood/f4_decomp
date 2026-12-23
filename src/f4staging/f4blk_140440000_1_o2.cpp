// src/f4staging/f4blk_140440000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140441050
namespace f4m_140441050 {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TerminalMenuItemRunEvent>*, BSTEventSink<TerminalMenuItemRunEvent>*>: tells whether two items are the same.
struct BSTEventSinkTerminalMenuItemRunEventEqualFunctor {
    bool operator()(const BSTEventSinkTerminalMenuItemRunEvent* a, const BSTEventSinkTerminalMenuItemRunEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140441050(BSTEventSinkTerminalMenuItemRunEventPtrArray& array, BSTEventSinkTerminalMenuItemRunEvent*& key, BSTEventSinkTerminalMenuItemRunEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140441050

// @f4 0x1404410b0
namespace f4m_1404410b0 {
struct BSTEventSinkTerminalMenuItemRunEvent;  // BSTEventSink<TerminalMenuItemRunEvent>

// BSTArray<BSTEventSink<TerminalMenuItemRunEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTerminalMenuItemRunEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1404410b0(BSTEventSinkTerminalMenuItemRunEventPtrArray& array, BSTEventSinkTerminalMenuItemRunEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTerminalMenuItemRunEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404410b0

// @f4 0x140441110
namespace f4m_140441110 {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<WorkshopNPCTransferEvent>*, BSTEventSink<WorkshopNPCTransferEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshopNPCTransferEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshopNPCTransferEvent* a, const BSTEventSinkWorkshopNPCTransferEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_140441110(BSTEventSinkWorkshopNPCTransferEventPtrArray& array, BSTEventSinkWorkshopNPCTransferEvent*& key, BSTEventSinkWorkshopNPCTransferEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140441110

// @f4 0x140441170
namespace f4m_140441170 {
struct BSTEventSinkWorkshopNPCTransferEvent;  // BSTEventSink<WorkshopNPCTransferEvent>

// BSTArray<BSTEventSink<WorkshopNPCTransferEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshopNPCTransferEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140441170(BSTEventSinkWorkshopNPCTransferEventPtrArray& array, BSTEventSinkWorkshopNPCTransferEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshopNPCTransferEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140441170

// @f4 0x1404411d0
namespace f4m_1404411d0 {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESHitEvent>*, BSTEventSink<TESHitEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESHitEventEqualFunctor {
    bool operator()(const BSTEventSinkTESHitEvent* a, const BSTEventSinkTESHitEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1404411d0(BSTEventSinkTESHitEventPtrArray& array, BSTEventSinkTESHitEvent*& key, BSTEventSinkTESHitEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTESHitEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1404411d0

// @f4 0x140441230
namespace f4m_140441230 {
struct BSTEventSinkTESHitEvent;  // BSTEventSink<TESHitEvent>

// BSTArray<BSTEventSink<TESHitEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHitEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_140441230(BSTEventSinkTESHitEventPtrArray& array, BSTEventSinkTESHitEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESHitEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140441230

// @f4 0x140441290
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441290 {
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

extern EventSourceState DAT_1459d7660;
extern uint32_t DAT_1459d76b8;
extern void FUN_142b6a4d0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441290()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d76b8 & initialized) == 0) {
        DAT_1459d76b8 |= initialized;
        DAT_1459d7660.Initialize();
        FUN_142936bcc(&FUN_142b6a4d0);
    }
    return &DAT_1459d7660;
}
}   // namespace f4m_140441290
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441330
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441330 {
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

extern EventSourceState DAT_1459d7ae0;
extern uint32_t DAT_1459d7b38;
extern void FUN_142b6a4e0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441330()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7b38 & initialized) == 0) {
        DAT_1459d7b38 |= initialized;
        DAT_1459d7ae0.Initialize();
        FUN_142936bcc(&FUN_142b6a4e0);
    }
    return &DAT_1459d7ae0;
}
}   // namespace f4m_140441330
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404413d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404413d0 {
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

extern EventSourceState DAT_1459d9220;
extern uint32_t DAT_1459d9278;
extern void FUN_142b6a4f0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404413d0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9278 & initialized) == 0) {
        DAT_1459d9278 |= initialized;
        DAT_1459d9220.Initialize();
        FUN_142936bcc(&FUN_142b6a4f0);
    }
    return &DAT_1459d9220;
}
}   // namespace f4m_1404413d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441470
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441470 {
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

extern EventSourceState DAT_1459d9340;
extern uint32_t DAT_1459d9398;
extern void FUN_142b6a500();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441470()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9398 & initialized) == 0) {
        DAT_1459d9398 |= initialized;
        DAT_1459d9340.Initialize();
        FUN_142936bcc(&FUN_142b6a500);
    }
    return &DAT_1459d9340;
}
}   // namespace f4m_140441470
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441510
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441510 {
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

extern EventSourceState DAT_1459d94c0;
extern uint32_t DAT_1459d9518;
extern void FUN_142b6a510();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441510()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9518 & initialized) == 0) {
        DAT_1459d9518 |= initialized;
        DAT_1459d94c0.Initialize();
        FUN_142936bcc(&FUN_142b6a510);
    }
    return &DAT_1459d94c0;
}
}   // namespace f4m_140441510
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404415b0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404415b0 {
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

extern EventSourceState DAT_1459d9280;
extern uint32_t DAT_1459d92d8;
extern void FUN_142b6a520();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404415b0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d92d8 & initialized) == 0) {
        DAT_1459d92d8 |= initialized;
        DAT_1459d9280.Initialize();
        FUN_142936bcc(&FUN_142b6a520);
    }
    return &DAT_1459d9280;
}
}   // namespace f4m_1404415b0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441650
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441650 {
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

extern EventSourceState DAT_1459d9400;
extern uint32_t DAT_1459d9458;
extern void FUN_142b6a530();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441650()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9458 & initialized) == 0) {
        DAT_1459d9458 |= initialized;
        DAT_1459d9400.Initialize();
        FUN_142936bcc(&FUN_142b6a530);
    }
    return &DAT_1459d9400;
}
}   // namespace f4m_140441650
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404416f0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404416f0 {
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

extern EventSourceState DAT_1459d91c0;
extern uint32_t DAT_1459d9218;
extern void FUN_142b6a540();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404416f0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9218 & initialized) == 0) {
        DAT_1459d9218 |= initialized;
        DAT_1459d91c0.Initialize();
        FUN_142936bcc(&FUN_142b6a540);
    }
    return &DAT_1459d91c0;
}
}   // namespace f4m_1404416f0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441790
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441790 {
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

extern EventSourceState DAT_1459d92e0;
extern uint32_t DAT_1459d9338;
extern void FUN_142b6a550();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441790()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9338 & initialized) == 0) {
        DAT_1459d9338 |= initialized;
        DAT_1459d92e0.Initialize();
        FUN_142936bcc(&FUN_142b6a550);
    }
    return &DAT_1459d92e0;
}
}   // namespace f4m_140441790
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441830
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441830 {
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

extern EventSourceState DAT_1459d93a0;
extern uint32_t DAT_1459d93f8;
extern void FUN_142b6a560();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441830()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d93f8 & initialized) == 0) {
        DAT_1459d93f8 |= initialized;
        DAT_1459d93a0.Initialize();
        FUN_142936bcc(&FUN_142b6a560);
    }
    return &DAT_1459d93a0;
}
}   // namespace f4m_140441830
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404418d0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1404418d0 {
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

extern EventSourceState DAT_1459d9460;
extern uint32_t DAT_1459d94b8;
extern void FUN_142b6a570();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_1404418d0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d94b8 & initialized) == 0) {
        DAT_1459d94b8 |= initialized;
        DAT_1459d9460.Initialize();
        FUN_142936bcc(&FUN_142b6a570);
    }
    return &DAT_1459d9460;
}
}   // namespace f4m_1404418d0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441970
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441970 {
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

extern EventSourceState DAT_1459d9520;
extern uint32_t DAT_1459d9578;
extern void FUN_142b6a580();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441970()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d9578 & initialized) == 0) {
        DAT_1459d9578 |= initialized;
        DAT_1459d9520.Initialize();
        FUN_142936bcc(&FUN_142b6a580);
    }
    return &DAT_1459d9520;
}
}   // namespace f4m_140441970
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441a10
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441a10 {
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

extern EventSourceState DAT_1459d9580;
extern uint32_t DAT_1459d95d8;
extern void FUN_142b6a590();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441a10()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d95d8 & initialized) == 0) {
        DAT_1459d95d8 |= initialized;
        DAT_1459d9580.Initialize();
        FUN_142936bcc(&FUN_142b6a590);
    }
    return &DAT_1459d9580;
}
}   // namespace f4m_140441a10
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441ab0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441ab0 {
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

extern EventSourceState DAT_1459d9160;
extern uint32_t DAT_1459d91b8;
extern void FUN_142b6a5a0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441ab0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d91b8 & initialized) == 0) {
        DAT_1459d91b8 |= initialized;
        DAT_1459d9160.Initialize();
        FUN_142936bcc(&FUN_142b6a5a0);
    }
    return &DAT_1459d9160;
}
}   // namespace f4m_140441ab0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441b50
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441b50 {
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

extern EventSourceState DAT_1459d81a0;
extern uint32_t DAT_1459d81f8;
extern void FUN_142b6a5b0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441b50()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d81f8 & initialized) == 0) {
        DAT_1459d81f8 |= initialized;
        DAT_1459d81a0.Initialize();
        FUN_142936bcc(&FUN_142b6a5b0);
    }
    return &DAT_1459d81a0;
}
}   // namespace f4m_140441b50
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441bf0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441bf0 {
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

extern EventSourceState DAT_1459d8200;
extern uint32_t DAT_1459d8258;
extern void FUN_142b6a5c0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441bf0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d8258 & initialized) == 0) {
        DAT_1459d8258 |= initialized;
        DAT_1459d8200.Initialize();
        FUN_142936bcc(&FUN_142b6a5c0);
    }
    return &DAT_1459d8200;
}
}   // namespace f4m_140441bf0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441c90
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441c90 {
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

extern EventSourceState DAT_1459d7720;
extern uint32_t DAT_1459d7778;
extern void FUN_142b6a5d0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441c90()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7778 & initialized) == 0) {
        DAT_1459d7778 |= initialized;
        DAT_1459d7720.Initialize();
        FUN_142936bcc(&FUN_142b6a5d0);
    }
    return &DAT_1459d7720;
}
}   // namespace f4m_140441c90
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441d30
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441d30 {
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

extern EventSourceState DAT_1459d77e0;
extern uint32_t DAT_1459d7838;
extern void FUN_142b6a5e0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441d30()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7838 & initialized) == 0) {
        DAT_1459d7838 |= initialized;
        DAT_1459d77e0.Initialize();
        FUN_142936bcc(&FUN_142b6a5e0);
    }
    return &DAT_1459d77e0;
}
}   // namespace f4m_140441d30
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441dd0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441dd0 {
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

extern EventSourceState DAT_1459d7840;
extern uint32_t DAT_1459d7898;
extern void FUN_142b6a5f0();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441dd0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7898 & initialized) == 0) {
        DAT_1459d7898 |= initialized;
        DAT_1459d7840.Initialize();
        FUN_142936bcc(&FUN_142b6a5f0);
    }
    return &DAT_1459d7840;
}
}   // namespace f4m_140441dd0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441e70
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441e70 {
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

extern EventSourceState DAT_1459d78a0;
extern uint32_t DAT_1459d78f8;
extern void FUN_142b6a600();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441e70()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d78f8 & initialized) == 0) {
        DAT_1459d78f8 |= initialized;
        DAT_1459d78a0.Initialize();
        FUN_142936bcc(&FUN_142b6a600);
    }
    return &DAT_1459d78a0;
}
}   // namespace f4m_140441e70
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441f10
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441f10 {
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

extern EventSourceState DAT_1459d7900;
extern uint32_t DAT_1459d7958;
extern void FUN_142b6a610();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441f10()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d7958 & initialized) == 0) {
        DAT_1459d7958 |= initialized;
        DAT_1459d7900.Initialize();
        FUN_142936bcc(&FUN_142b6a610);
    }
    return &DAT_1459d7900;
}
}   // namespace f4m_140441f10
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140441fb0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_140441fb0 {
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

extern EventSourceState DAT_1459d7960;
extern uint32_t DAT_1459d79b8;
extern void FUN_142b6a620();
extern int FUN_142936bcc(void (*cleanup)());

EventSourceState* FUN_140441fb0()
{
    const uint32_t initialized = 1;
    if ((DAT_1459d79b8 & initialized) == 0) {
        DAT_1459d79b8 |= initialized;
        DAT_1459d7960.Initialize();
        FUN_142936bcc(&FUN_142b6a620);
    }
    return &DAT_1459d7960;
}
}   // namespace f4m_140441fb0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// src/f4staging/f4blk_140a40000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a40000
namespace f4m_140a40000 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a40000(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a40000

// @f4 0x140a40020
namespace f4m_140a40020 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a40020(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a40020

// @f4 0x140a40040
namespace f4m_140a40040 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* array);

// Heap-allocated array: allocator block, then the element count.
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArray* FUN_140a40040();
};

HeapArray* HeapArray::FUN_140a40040() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&base);
    return this;
}
}   // namespace f4m_140a40040

// @f4 0x140a40060
namespace f4m_140a40060 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a40060(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a40060

// @f4 0x140a40080
namespace f4m_140a40080 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a40080(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a40080

// @f4 0x140a400a0
namespace f4m_140a400a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a400a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a400a0

// @f4 0x140a400c0
namespace f4m_140a400c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a400c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a400c0

// @f4 0x140a400e0
namespace f4m_140a400e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a400e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a400e0

// @f4 0x140a40100
namespace f4m_140a40100 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a40100(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a40100

// @f4 0x140a40120
namespace f4m_140a40120 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a40120(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a40120

// @f4 0x140a40240
namespace f4m_140a40240 {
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
struct LockedLists140A40240 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40240();
};

// Starts unlocked with empty lists.
LockedLists140A40240::LockedLists140A40240() : flag(false)
{
}
}   // namespace f4m_140a40240

// @f4 0x140a402b0
namespace f4m_140a402b0 {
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
struct LockedLists140A402B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A402B0();
};

// Starts unlocked with empty lists.
LockedLists140A402B0::LockedLists140A402B0() : flag(false)
{
}
}   // namespace f4m_140a402b0

// @f4 0x140a40320
namespace f4m_140a40320 {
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
class BSTEventSource_140a40320 {
public:
    BSTEventSource_140a40320();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a40320::BSTEventSource_140a40320() : notifying(false)
{
}
}   // namespace f4m_140a40320

// @f4 0x140a40390
namespace f4m_140a40390 {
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
struct LockedLists140A40390 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40390();
};

// Starts unlocked with empty lists.
LockedLists140A40390::LockedLists140A40390() : flag(false)
{
}
}   // namespace f4m_140a40390

// @f4 0x140a40400
namespace f4m_140a40400 {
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
class BSTEventSource_140a40400 {
public:
    BSTEventSource_140a40400();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a40400::BSTEventSource_140a40400() : notifying(false)
{
}
}   // namespace f4m_140a40400

// @f4 0x140a40470
namespace f4m_140a40470 {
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
struct LockedLists140A40470 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40470();
};

// Starts unlocked with empty lists.
LockedLists140A40470::LockedLists140A40470() : flag(false)
{
}
}   // namespace f4m_140a40470

// @f4 0x140a404e0
namespace f4m_140a404e0 {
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
struct LockedLists140A404E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A404E0();
};

// Starts unlocked with empty lists.
LockedLists140A404E0::LockedLists140A404E0() : flag(false)
{
}
}   // namespace f4m_140a404e0

// @f4 0x140a40550
namespace f4m_140a40550 {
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
struct LockedLists140A40550 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40550();
};

// Starts unlocked with empty lists.
LockedLists140A40550::LockedLists140A40550() : flag(false)
{
}
}   // namespace f4m_140a40550

// @f4 0x140a405c0
namespace f4m_140a405c0 {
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
class BSTEventSource_140a405c0 {
public:
    BSTEventSource_140a405c0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a405c0::BSTEventSource_140a405c0() : notifying(false)
{
}
}   // namespace f4m_140a405c0

// @f4 0x140a40630
namespace f4m_140a40630 {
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
struct LockedLists140A40630 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40630();
};

// Starts unlocked with empty lists.
LockedLists140A40630::LockedLists140A40630() : flag(false)
{
}
}   // namespace f4m_140a40630

// @f4 0x140a406a0
namespace f4m_140a406a0 {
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
struct LockedLists140A406A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A406A0();
};

// Starts unlocked with empty lists.
LockedLists140A406A0::LockedLists140A406A0() : flag(false)
{
}
}   // namespace f4m_140a406a0

// @f4 0x140a40780
namespace f4m_140a40780 {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalCopiedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b41d70(OptionalCopiedF8* optional, const OptionalCopiedF8* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF8* FUN_140a40780(OptionalCopiedF8* optional, const OptionalCopiedF8* other)
{
    optional->present = false;
    if (other->present) {
        FUN_141b41d70(optional, other);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140a40780

// @f4 0x140a40c90
namespace f4m_140a40c90 {
// vtable of BSTValueEventSink<HUDMessageDisplayDataEvent> (src: RTTI)
extern const void* const DAT_142d16778[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a40c90 {
    const void* const* vtable;
    SinkVtableSlot140a40c90() : vtable(DAT_142d16778) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a40c90 {
    bool value;
    SinkFlag140a40c90() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a40c90 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a40c90() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDMessageDisplayDataEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDMessageDisplayDataEvent {
public: // members
    BSTValueEventSink_HUDMessageDisplayDataEvent();

    SinkVtableSlot140a40c90 vtable;
    uint8_t value[24];
    SinkFlag140a40c90 hasValue;
    uint8_t pad21[7];
    SinkFlag140a40c90 pending;
    uint8_t pad29[7];
    SinkLock140a40c90 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a61b90;
extern char* DAT_145a61b98;
extern uint8_t DAT_145a61df0[];
extern uint8_t DAT_145a61e60[];
extern char* DAT_1458cec18;
char* FUN_140a41480(void* storage, void* heap);
char* FUN_140a41110(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a46f90(void* source, BSTValueEventSink_HUDMessageDisplayDataEvent* sink);
void FUN_140a450c0(void* source, BSTValueEventSink_HUDMessageDisplayDataEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDMessageDisplayDataEvent> (registers with the value event source)
BSTValueEventSink_HUDMessageDisplayDataEvent::BSTValueEventSink_HUDMessageDisplayDataEvent()
{
    char* source = DAT_145a61b90;
    if (!source) {
        source = FUN_140a41480(DAT_145a61df0, DAT_1458cec18 + 0x10);
        DAT_145a61b90 = source;
    }
    FUN_140a46f90(source + 0x10, this);
    BSTValueEventSink_HUDMessageDisplayDataEvent* self = this;
    char* requests = DAT_145a61b98;
    if (!requests) {
        requests = FUN_140a41110(DAT_145a61e60, DAT_1458cec18 + 0x10);
        DAT_145a61b98 = requests;
    }
    FUN_140a450c0(requests + 0x10, &self);
}
}   // namespace f4m_140a40c90

// @f4 0x140a40d40
namespace f4m_140a40d40 {
// vtable of BSTValueEventSink<HUDQuestVaultBoySwfName> (src: RTTI)
extern const void* const DAT_142d16748[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot140a40d40 {
    const void* const* vtable;
    SinkVtableSlot140a40d40() : vtable(DAT_142d16748) {}
};

// A false-initialised flag byte.  src: reasoned
struct SinkFlag140a40d40 {
    bool value;
    SinkFlag140a40d40() : value(false) {}
};

// Spin lock of the sink: two words zeroed by its constructor.  src: shared BSSpinLock layout
struct SinkLock140a40d40 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SinkLock140a40d40() : owningThread(0), lockCount(0) {}
};

// BSTValueEventSink<HUDQuestVaultBoySwfName>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDQuestVaultBoySwfName {
public: // members
    BSTValueEventSink_HUDQuestVaultBoySwfName();

    SinkVtableSlot140a40d40 vtable;
    uint8_t value[8];
    SinkFlag140a40d40 hasValue;
    uint8_t pad11[7];
    SinkFlag140a40d40 pending;
    uint8_t pad19[7];
    SinkLock140a40d40 lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* DAT_145a61b80;
extern char* DAT_145a61b88;
extern uint8_t DAT_145a61d10[];
extern uint8_t DAT_145a61d80[];
extern char* DAT_1458cec18;
char* FUN_140a41530(void* storage, void* heap);
char* FUN_140a411c0(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void FUN_140a47140(void* source, BSTValueEventSink_HUDQuestVaultBoySwfName* sink);
void FUN_140a453c0(void* source, BSTValueEventSink_HUDQuestVaultBoySwfName** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDQuestVaultBoySwfName> (registers with the value event source)
BSTValueEventSink_HUDQuestVaultBoySwfName::BSTValueEventSink_HUDQuestVaultBoySwfName()
{
    char* source = DAT_145a61b80;
    if (!source) {
        source = FUN_140a41530(DAT_145a61d10, DAT_1458cec18 + 0x10);
        DAT_145a61b80 = source;
    }
    FUN_140a47140(source + 0x10, this);
    BSTValueEventSink_HUDQuestVaultBoySwfName* self = this;
    char* requests = DAT_145a61b88;
    if (!requests) {
        requests = FUN_140a411c0(DAT_145a61d80, DAT_1458cec18 + 0x10);
        DAT_145a61b88 = requests;
    }
    FUN_140a453c0(requests + 0x10, &self);
}
}   // namespace f4m_140a40d40

// @f4 0x140a40df0
namespace f4m_140a40df0 {
// Value event ShowingFeaturedItemVaultBoyEvent.  src: RTTI
class ShowingFeaturedItemVaultBoyEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// The cached value and its flags.
template <class T>
struct BSTValueState {
    BSTValueState() : hasValue(false), requested(false) {}

    T value;
    bool hasValue;
    bool requested;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

// The global event source holder: a header followed by the event source itself.
struct GlobalEventSourceHolder {
    void* vtable;
    void* owner;
    char source[1];
};

extern GlobalEventSourceHolder* DAT_145a61ba0;
extern GlobalEventSourceHolder* DAT_145a61ba8;
extern char DAT_145a61ed0[];
extern char DAT_145a61f40[];
extern char* DAT_1458cec18;

GlobalEventSourceHolder* FUN_140a41690(void* buffer, void* manager);
GlobalEventSourceHolder* FUN_140a41320(void* buffer, void* manager);
void FUN_140a472f0(void* source, BSTEventSink<ShowingFeaturedItemVaultBoyEvent>* sink);
void FUN_140a456c0(void* source, BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>* event);

template <>
BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = DAT_145a61ba0;
    if (!holder) {
        holder = FUN_140a41690(DAT_145a61ed0, DAT_1458cec18 + 0x10);
        DAT_145a61ba0 = holder;
    }
    FUN_140a472f0(holder->source, this);

    BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = DAT_145a61ba8;
    if (!requestHolder) {
        requestHolder = FUN_140a41320(DAT_145a61f40, DAT_1458cec18 + 0x10);
        DAT_145a61ba8 = requestHolder;
    }
    FUN_140a456c0(requestHolder->source, &request);
}
}   // namespace f4m_140a40df0

// @f4 0x140a40ea0
namespace f4m_140a40ea0 {
// Payload of the "can display next HUD message" event.  Empty value type; its
// sole contribution to the source layout is a one-byte slot.
// src: RTTI (?$BSTValueEventSource@VCanDisplayNextHUDMessage@@)
class CanDisplayNextHUDMessage
{
};

// The spin lock's inline construction clears both state words with two stores
// and leaves the cleared value in the result register.  src: RTTI (vtable of
// the enclosing event source; every value event source shares this lock).
struct BSSpinLockInit
{
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    BSSpinLockInit() : owningThread(0), lockCount(0) {}
};

// The "has a value" flag, cleared when the source is constructed.
// src: reasoned name (the notification path tests it before dispatching).
struct ValueFlag
{
    bool value;
    ValueFlag() : value(false) {}
};

// Distributes the last value of an event to the sinks registered with it.
// src: RTTI (?$BSTValueEventSource@VCanDisplayNextHUDMessage@@)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    BSTValueEventSource();

    T value;              // 0x08
    ValueFlag hasValue;   // 0x09
    BSSpinLockInit lock;  // 0x0c
};

// The global source this source registers itself with and its lazy pointer.
extern char DAT_145a61ca0;
extern char* DAT_1458cec18;
extern void* DAT_145a61b78;

extern void* FUN_140a41060(void* storage, char* owner);
extern void FUN_140a46c30(char* source, void* sink);
extern void FUN_140a44090(void* source);

// Clears the flag and the lock, registers the source with the global event
// source (creating that source on first use), then publishes the value.
template <class T>
BSTValueEventSource<T>::BSTValueEventSource() : lock()
{
    void* source = DAT_145a61b78;
    if (!source)
    {
        source = FUN_140a41060(&DAT_145a61ca0, DAT_1458cec18 + 0x10);
        DAT_145a61b78 = source;
    }
    FUN_140a46c30((char*)source + 0x10, this);
    FUN_140a44090(this);
}

template BSTValueEventSource<CanDisplayNextHUDMessage>::BSTValueEventSource();
}   // namespace f4m_140a40ea0

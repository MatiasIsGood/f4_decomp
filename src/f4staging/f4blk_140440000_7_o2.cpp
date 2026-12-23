// src/f4staging/f4blk_140440000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140447030
namespace f4m_140447030 {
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
struct LockedLists140447030 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447030();
};

// Starts unlocked with empty lists.
LockedLists140447030::LockedLists140447030() : flag(false)
{
}
}   // namespace f4m_140447030

// @f4 0x1404470a0
namespace f4m_1404470a0 {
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
struct LockedLists1404470A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404470A0();
};

// Starts unlocked with empty lists.
LockedLists1404470A0::LockedLists1404470A0() : flag(false)
{
}
}   // namespace f4m_1404470a0

// @f4 0x140447110
namespace f4m_140447110 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140447110 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140447110() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140447110 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140447110() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140447110 {
    EventLock_140447110 lock;
    SinkArray_140447110 sinks;
    SinkArray_140447110 addBuffer;
    SinkArray_140447110 removeBuffer;
    bool notifying;

    BSTEventSource_140447110();
};

BSTEventSource_140447110::BSTEventSource_140447110() {
    notifying = false;
}
}   // namespace f4m_140447110

// @f4 0x140447180
namespace f4m_140447180 {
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
class BSTEventSource_140447180 {
public:
    BSTEventSource_140447180();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140447180::BSTEventSource_140447180() : notifying(false)
{
}
}   // namespace f4m_140447180

// @f4 0x1404471f0
namespace f4m_1404471f0 {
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
struct LockedLists1404471F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404471F0();
};

// Starts unlocked with empty lists.
LockedLists1404471F0::LockedLists1404471F0() : flag(false)
{
}
}   // namespace f4m_1404471f0

// @f4 0x140447260
namespace f4m_140447260 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140447260 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140447260() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140447260 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140447260() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140447260 {
    EventLock_140447260 lock;
    SinkArray_140447260 sinks;
    SinkArray_140447260 addBuffer;
    SinkArray_140447260 removeBuffer;
    bool notifying;

    BSTEventSource_140447260();
};

BSTEventSource_140447260::BSTEventSource_140447260() {
    notifying = false;
}
}   // namespace f4m_140447260

// @f4 0x1404472d0
namespace f4m_1404472d0 {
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
struct LockedLists1404472D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404472D0();
};

// Starts unlocked with empty lists.
LockedLists1404472D0::LockedLists1404472D0() : flag(false)
{
}
}   // namespace f4m_1404472d0

// @f4 0x140447340
namespace f4m_140447340 {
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
struct LockedLists140447340 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447340();
};

// Starts unlocked with empty lists.
LockedLists140447340::LockedLists140447340() : flag(false)
{
}
}   // namespace f4m_140447340

// @f4 0x1404473b0
namespace f4m_1404473b0 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_1404473b0 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_1404473b0() : owningThread(0), lockCount(0) {}
};

struct SinkArray_1404473b0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_1404473b0() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_1404473b0 {
    EventLock_1404473b0 lock;
    SinkArray_1404473b0 sinks;
    SinkArray_1404473b0 addBuffer;
    SinkArray_1404473b0 removeBuffer;
    bool notifying;

    BSTEventSource_1404473b0();
};

BSTEventSource_1404473b0::BSTEventSource_1404473b0() {
    notifying = false;
}
}   // namespace f4m_1404473b0

// @f4 0x140447420
namespace f4m_140447420 {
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
class BSTEventSource_140447420 {
public:
    BSTEventSource_140447420();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140447420::BSTEventSource_140447420() : notifying(false)
{
}
}   // namespace f4m_140447420

// @f4 0x140447490
namespace f4m_140447490 {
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
struct LockedLists140447490 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447490();
};

// Starts unlocked with empty lists.
LockedLists140447490::LockedLists140447490() : flag(false)
{
}
}   // namespace f4m_140447490

// @f4 0x140447500
namespace f4m_140447500 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140447500 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140447500() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140447500 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140447500() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140447500 {
    EventLock_140447500 lock;
    SinkArray_140447500 sinks;
    SinkArray_140447500 addBuffer;
    SinkArray_140447500 removeBuffer;
    bool notifying;

    BSTEventSource_140447500();
};

BSTEventSource_140447500::BSTEventSource_140447500() {
    notifying = false;
}
}   // namespace f4m_140447500

// @f4 0x140447570
namespace f4m_140447570 {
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
struct LockedLists140447570 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447570();
};

// Starts unlocked with empty lists.
LockedLists140447570::LockedLists140447570() : flag(false)
{
}
}   // namespace f4m_140447570

// @f4 0x1404475e0
namespace f4m_1404475e0 {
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
class BSTEventSource_1404475e0 {
public:
    BSTEventSource_1404475e0();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_1404475e0::BSTEventSource_1404475e0() : notifying(false)
{
}
}   // namespace f4m_1404475e0

// @f4 0x140447650
namespace f4m_140447650 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140447650 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140447650() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140447650 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140447650() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140447650 {
    EventLock_140447650 lock;
    SinkArray_140447650 sinks;
    SinkArray_140447650 addBuffer;
    SinkArray_140447650 removeBuffer;
    bool notifying;

    BSTEventSource_140447650();
};

BSTEventSource_140447650::BSTEventSource_140447650() {
    notifying = false;
}
}   // namespace f4m_140447650

// @f4 0x1404476c0
namespace f4m_1404476c0 {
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
struct LockedLists1404476C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404476C0();
};

// Starts unlocked with empty lists.
LockedLists1404476C0::LockedLists1404476C0() : flag(false)
{
}
}   // namespace f4m_1404476c0

// @f4 0x140447730
namespace f4m_140447730 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};
struct ArraySize
{
    uint32_t count;
};

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArraySize* FUN_141b10d00(ArraySize* size);

struct GuardedArrayStorage
{
    ArrayStorage storage;
    ArraySize size;

    __forceinline GuardedArrayStorage()
    {
        FUN_141b10fd0(&storage);
        FUN_141b10d00(&size);
    }
};

union ArrayLock
{
    struct
    {
        volatile uint32_t owner;
        volatile uint32_t depth;
    } parts;
    uint64_t combined;

    uint64_t Read() const volatile { return combined; }

    ArrayLock()
    {
        parts.owner = 0;
        parts.depth = 0;
        (void)Read();
    }
};

struct GuardedArrays
{
    ArrayLock lock;
    GuardedArrayStorage pending;
    GuardedArrayStorage active;
    GuardedArrayStorage completed;
    bool updating;

    __forceinline GuardedArrays() : updating(false) {}
    GuardedArrays* FUN_140447730();
};

GuardedArrays* GuardedArrays::FUN_140447730()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace f4m_140447730

// @f4 0x1404477a0
namespace f4m_1404477a0 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_1404477a0 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_1404477a0() : owningThread(0), lockCount(0) {}
};

struct SinkArray_1404477a0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_1404477a0() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_1404477a0 {
    EventLock_1404477a0 lock;
    SinkArray_1404477a0 sinks;
    SinkArray_1404477a0 addBuffer;
    SinkArray_1404477a0 removeBuffer;
    bool notifying;

    BSTEventSource_1404477a0();
};

BSTEventSource_1404477a0::BSTEventSource_1404477a0() {
    notifying = false;
}
}   // namespace f4m_1404477a0

// @f4 0x140447810
namespace f4m_140447810 {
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
class BSTEventSource_140447810 {
public:
    BSTEventSource_140447810();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140447810::BSTEventSource_140447810() : notifying(false)
{
}
}   // namespace f4m_140447810

// @f4 0x140447880
namespace f4m_140447880 {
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
struct LockedLists140447880 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447880();
};

// Starts unlocked with empty lists.
LockedLists140447880::LockedLists140447880() : flag(false)
{
}
}   // namespace f4m_140447880

// @f4 0x1404478f0
namespace f4m_1404478f0 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_1404478f0 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_1404478f0() : owningThread(0), lockCount(0) {}
};

struct SinkArray_1404478f0 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_1404478f0() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_1404478f0 {
    EventLock_1404478f0 lock;
    SinkArray_1404478f0 sinks;
    SinkArray_1404478f0 addBuffer;
    SinkArray_1404478f0 removeBuffer;
    bool notifying;

    BSTEventSource_1404478f0();
};

BSTEventSource_1404478f0::BSTEventSource_1404478f0() {
    notifying = false;
}
}   // namespace f4m_1404478f0

// @f4 0x140447960
namespace f4m_140447960 {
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
struct LockedLists140447960 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447960();
};

// Starts unlocked with empty lists.
LockedLists140447960::LockedLists140447960() : flag(false)
{
}
}   // namespace f4m_140447960

// @f4 0x1404479d0
namespace f4m_1404479d0 {
struct DispatchLock
{
    union
    {
        struct
        {
            volatile uint32_t owner;
            volatile uint32_t depth;
        };
        volatile uint64_t state;
    };

    void Reset()
    {
        owner = 0;
        depth = 0;
        (void)state;
    }
};

struct ListenerStorage
{
    void* entries;
    uint32_t capacity;
};

struct ListenerArray
{
    ListenerStorage storage;
    uint32_t count;
};

struct EventSource
{
    DispatchLock lock;
    ListenerArray listeners;
    ListenerArray pendingAdds;
    ListenerArray pendingRemoves;
    bool dispatching;
};

void FUN_141b10fd0(ListenerStorage* storage);
void FUN_141b10d00(uint32_t* count);

inline void InitializeListeners(ListenerArray& listeners)
{
    FUN_141b10fd0(&listeners.storage);
    FUN_141b10d00(&listeners.count);
}

EventSource* FUN_1404479d0(EventSource* source)
{
    source->lock.Reset();
    InitializeListeners(source->listeners);
    InitializeListeners(source->pendingAdds);
    InitializeListeners(source->pendingRemoves);
    source->dispatching = false;
    return source;
}
}   // namespace f4m_1404479d0

// @f4 0x140447a40
namespace f4m_140447a40 {
extern "C" void* FUN_141b10fd0(BSTArrayHeapAllocator* alloc);
extern "C" void* FUN_141b10d00(BSTArrayBase* base);

// Initializes a thread-safe event source with a spin lock, three sink arrays, and notifying flag.
// src: reasoned name
struct EventLock_140447a40 {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    EventLock_140447a40() : owningThread(0), lockCount(0) {}
};

struct SinkArray_140447a40 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    SinkArray_140447a40() {
        FUN_141b10fd0(&alloc);
        FUN_141b10d00(&base);
    }
};

struct BSTEventSource_140447a40 {
    EventLock_140447a40 lock;
    SinkArray_140447a40 sinks;
    SinkArray_140447a40 addBuffer;
    SinkArray_140447a40 removeBuffer;
    bool notifying;

    BSTEventSource_140447a40();
};

BSTEventSource_140447a40::BSTEventSource_140447a40() {
    notifying = false;
}
}   // namespace f4m_140447a40

// @f4 0x140447ab0
namespace f4m_140447ab0 {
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
struct LockedLists140447AB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447AB0();
};

// Starts unlocked with empty lists.
LockedLists140447AB0::LockedLists140447AB0() : flag(false)
{
}
}   // namespace f4m_140447ab0

// @f4 0x140447b20
namespace f4m_140447b20 {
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
struct LockedLists140447B20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447B20();
};

// Starts unlocked with empty lists.
LockedLists140447B20::LockedLists140447B20() : flag(false)
{
}
}   // namespace f4m_140447b20

// @f4 0x140447b90
namespace f4m_140447b90 {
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
struct LockedLists140447B90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447B90();
};

// Starts unlocked with empty lists.
LockedLists140447B90::LockedLists140447B90() : flag(false)
{
}
}   // namespace f4m_140447b90

// @f4 0x140447c00
namespace f4m_140447c00 {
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
struct LockedLists140447C00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447C00();
};

// Starts unlocked with empty lists.
LockedLists140447C00::LockedLists140447C00() : flag(false)
{
}
}   // namespace f4m_140447c00

// @f4 0x140447c70
namespace f4m_140447c70 {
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
struct LockedLists140447C70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447C70();
};

// Starts unlocked with empty lists.
LockedLists140447C70::LockedLists140447C70() : flag(false)
{
}
}   // namespace f4m_140447c70

// @f4 0x140447ce0
namespace f4m_140447ce0 {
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
struct LockedLists140447CE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447CE0();
};

// Starts unlocked with empty lists.
LockedLists140447CE0::LockedLists140447CE0() : flag(false)
{
}
}   // namespace f4m_140447ce0

// @f4 0x140447d50
namespace f4m_140447d50 {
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
struct LockedLists140447D50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447D50();
};

// Starts unlocked with empty lists.
LockedLists140447D50::LockedLists140447D50() : flag(false)
{
}
}   // namespace f4m_140447d50

// @f4 0x140447dc0
namespace f4m_140447dc0 {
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
struct LockedLists140447DC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447DC0();
};

// Starts unlocked with empty lists.
LockedLists140447DC0::LockedLists140447DC0() : flag(false)
{
}
}   // namespace f4m_140447dc0

// @f4 0x140447e30
namespace f4m_140447e30 {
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
struct LockedLists140447E30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447E30();
};

// Starts unlocked with empty lists.
LockedLists140447E30::LockedLists140447E30() : flag(false)
{
}
}   // namespace f4m_140447e30

// @f4 0x140447ea0
namespace f4m_140447ea0 {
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
struct LockedLists140447EA0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447EA0();
};

// Starts unlocked with empty lists.
LockedLists140447EA0::LockedLists140447EA0() : flag(false)
{
}
}   // namespace f4m_140447ea0

// @f4 0x140447f10
namespace f4m_140447f10 {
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
struct LockedLists140447F10 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447F10();
};

// Starts unlocked with empty lists.
LockedLists140447F10::LockedLists140447F10() : flag(false)
{
}
}   // namespace f4m_140447f10

// @f4 0x140447f80
namespace f4m_140447f80 {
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
struct LockedLists140447F80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447F80();
};

// Starts unlocked with empty lists.
LockedLists140447F80::LockedLists140447F80() : flag(false)
{
}
}   // namespace f4m_140447f80

// @f4 0x140447ff0
namespace f4m_140447ff0 {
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
struct LockedLists140447FF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140447FF0();
};

// Starts unlocked with empty lists.
LockedLists140447FF0::LockedLists140447FF0() : flag(false)
{
}
}   // namespace f4m_140447ff0

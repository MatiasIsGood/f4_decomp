// src/f4staging/f4blk_140a10000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a11010
namespace f4m_140a11010 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a11010(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a11010

// @f4 0x140a11070
namespace f4m_140a11070 {
struct PointerArray
{
    void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t Find(void* const& key) const
    {
        uint32_t position = UINT32_MAX;
        const uint32_t length = count;
        for (uint32_t index = 0; index < length; ++index)
        {
            if (position != UINT32_MAX)
                break;
            if (entries[index] == key)
                position = index;
        }
        return position;
    }

    bool FUN_140a11070(void* const& key) const;
};

bool PointerArray::FUN_140a11070(void* const& key) const
{
    return Find(key) != UINT32_MAX;
}
}   // namespace f4m_140a11070

// @f4 0x140a110d0
namespace f4m_140a110d0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a110d0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a110d0

// @f4 0x140a11130
namespace f4m_140a11130 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a11130(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a11130

// @f4 0x140a11190
namespace f4m_140a11190 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a11190(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a11190

// @f4 0x140a111f0
namespace f4m_140a111f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a111f0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a111f0

// @f4 0x140a11250
namespace f4m_140a11250 {
struct Form;

struct FormArray
{
    Form** entries;
    uint64_t capacity;
    uint32_t count;

    bool FUN_140a11250(Form* const& form) const;
};

bool FormArray::FUN_140a11250(Form* const& form) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (entries[index] == form)
            found = index;
    }
    return found != UINT32_MAX;
}
}   // namespace f4m_140a11250

// @f4 0x140a112b0
namespace f4m_140a112b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool FUN_140a112b0(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a112b0

// @f4 0x140a11310
namespace f4m_140a11310 {
// 0x140a11310: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60568;
extern "C" char DAT_145a60680;
extern "C" void* DAT_1458cec18;
extern "C" void* FUN_140a127c0(void*, void*);
extern "C" void FUN_140a16930(void*, void*);

void FUN_140a11310(void* self) {
    void* p = DAT_145a60568;
    if (!p) {
        p = FUN_140a127c0(&DAT_145a60680, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60568 = p;
    }
    FUN_140a16930((char*)p + 0x10, self);
}
}   // namespace f4m_140a11310

// @f4 0x140a11360
namespace f4m_140a11360 {
// 0x140a11360: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60588;
extern "C" char DAT_145a60840;
extern "C" void* DAT_1458cec18;
extern "C" void* FUN_140a12870(void*, void*);
extern "C" void FUN_140a16c30(void*, void*);

void FUN_140a11360(void* self) {
    void* p = DAT_145a60588;
    if (!p) {
        p = FUN_140a12870(&DAT_145a60840, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60588 = p;
    }
    FUN_140a16c30((char*)p + 0x10, self);
}
}   // namespace f4m_140a11360

// @f4 0x140a113b0
namespace f4m_140a113b0 {
struct Manager140a113b0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a113b0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a113b0* DAT_145a60598;
extern Source140a113b0* DAT_1458cec18;
extern char DAT_145a60920[];
Manager140a113b0* FUN_140a12920(void* storage, void* source);
void FUN_140a16f30(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a113b0(void* item)
{
    Manager140a113b0* manager = DAT_145a60598;
    if (manager == NULL)
    {
        manager = FUN_140a12920(DAT_145a60920, DAT_1458cec18->data);
        DAT_145a60598 = manager;
    }
    FUN_140a16f30(manager->items, item);
}
}   // namespace f4m_140a113b0

// @f4 0x140a11400
namespace f4m_140a11400 {
// 0x140a11400: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* DAT_145a60578;
extern "C" char DAT_145a60760;
extern "C" void* DAT_1458cec18;
extern "C" void* FUN_140a129d0(void*, void*);
extern "C" void FUN_140a17230(void*, void*);

void FUN_140a11400(void* self) {
    void* p = DAT_145a60578;
    if (!p) {
        p = FUN_140a129d0(&DAT_145a60760, (char*)DAT_1458cec18 + 0x10);
        DAT_145a60578 = p;
    }
    FUN_140a17230((char*)p + 0x10, self);
}
}   // namespace f4m_140a11400

// @f4 0x140a116d0
namespace f4m_140a116d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a116d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a116d0

// @f4 0x140a116f0
namespace f4m_140a116f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a116f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a116f0

// @f4 0x140a11710
namespace f4m_140a11710 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a11710(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a11710

// @f4 0x140a11730
namespace f4m_140a11730 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a11730(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a11730

// @f4 0x140a11750
namespace f4m_140a11750 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a11750(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a11750

// @f4 0x140a11770
namespace f4m_140a11770 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a11770(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a11770

// @f4 0x140a11790
namespace f4m_140a11790 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a11790(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a11790

// @f4 0x140a117b0
namespace f4m_140a117b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a117b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a117b0

// @f4 0x140a117d0
namespace f4m_140a117d0 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
};

struct ArrayHeader
{
    ArrayStorage storage;
    uint32_t count;
};

void FUN_141b10fd0(ArrayStorage* storage);
void FUN_141b10d00(uint32_t* count);

ArrayHeader* FUN_140a117d0(ArrayHeader* array)
{
    FUN_141b10fd0(&array->storage);
    FUN_141b10d00(&array->count);
    return array;
}
}   // namespace f4m_140a117d0

// @f4 0x140a11b40
namespace f4m_140a11b40 {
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
struct LockedLists140A11B40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11B40();
};

// Starts unlocked with empty lists.
LockedLists140A11B40::LockedLists140A11B40() : flag(false)
{
}
}   // namespace f4m_140a11b40

// @f4 0x140a11bb0
namespace f4m_140a11bb0 {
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
struct LockedLists140A11BB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11BB0();
};

// Starts unlocked with empty lists.
LockedLists140A11BB0::LockedLists140A11BB0() : flag(false)
{
}
}   // namespace f4m_140a11bb0

// @f4 0x140a11c20
namespace f4m_140a11c20 {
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
struct LockedLists140A11C20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11C20();
};

// Starts unlocked with empty lists.
LockedLists140A11C20::LockedLists140A11C20() : flag(false)
{
}
}   // namespace f4m_140a11c20

// @f4 0x140a11c90
namespace f4m_140a11c90 {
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

WorkQueues* FUN_140a11c90(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace f4m_140a11c90

// @f4 0x140a11d00
namespace f4m_140a11d00 {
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
class BSTEventSource_140a11d00 {
public:
    BSTEventSource_140a11d00();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
BSTEventSource_140a11d00::BSTEventSource_140a11d00() : notifying(false)
{
}
}   // namespace f4m_140a11d00

// @f4 0x140a11d70
namespace f4m_140a11d70 {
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
struct LockedLists140A11D70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11D70();
};

// Starts unlocked with empty lists.
LockedLists140A11D70::LockedLists140A11D70() : flag(false)
{
}
}   // namespace f4m_140a11d70

// @f4 0x140a11de0
namespace f4m_140a11de0 {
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
struct LockedLists140A11DE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11DE0();
};

// Starts unlocked with empty lists.
LockedLists140A11DE0::LockedLists140A11DE0() : flag(false)
{
}
}   // namespace f4m_140a11de0

// @f4 0x140a11e50
namespace f4m_140a11e50 {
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
struct LockedLists140A11E50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11E50();
};

// Starts unlocked with empty lists.
LockedLists140A11E50::LockedLists140A11E50() : flag(false)
{
}
}   // namespace f4m_140a11e50

// @f4 0x140a11ec0
namespace f4m_140a11ec0 {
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
struct LockedLists140A11EC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A11EC0();
};

// Starts unlocked with empty lists.
LockedLists140A11EC0::LockedLists140A11EC0() : flag(false)
{
}
}   // namespace f4m_140a11ec0

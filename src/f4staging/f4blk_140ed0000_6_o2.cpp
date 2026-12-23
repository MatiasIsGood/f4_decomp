// src/f4staging/f4blk_140ed0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ed6020
namespace f4m_140ed6020 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed6020(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed6020

// @f4 0x140ed6040
namespace f4m_140ed6040 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed6040(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed6040

// @f4 0x140ed6060
namespace f4m_140ed6060 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed6060(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed6060

// @f4 0x140ed6080
namespace f4m_140ed6080 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed6080(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed6080

// @f4 0x140ed60a0
namespace f4m_140ed60a0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_140ed60a0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed60a0

// @f4 0x140ed60d0
namespace f4m_140ed60d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed60d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed60d0

// @f4 0x140ed60f0
namespace f4m_140ed60f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ed60f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ed60f0

// @f4 0x140ed6860
namespace f4m_140ed6860 {
void FUN_140ed7de0(void* apThis);

void* FUN_140ed6860(void* apThis)
{
	FUN_140ed7de0(apThis);
	return apThis;
}
}   // namespace f4m_140ed6860

// @f4 0x140ed68b0
namespace f4m_140ed68b0 {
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
struct LockedLists140ED68B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED68B0();
};

// Starts unlocked with empty lists.
LockedLists140ED68B0::LockedLists140ED68B0() : flag(false)
{
}
}   // namespace f4m_140ed68b0

// @f4 0x140ed6920
namespace f4m_140ed6920 {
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
struct LockedLists140ED6920 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6920();
};

// Starts unlocked with empty lists.
LockedLists140ED6920::LockedLists140ED6920() : flag(false)
{
}
}   // namespace f4m_140ed6920

// @f4 0x140ed6990
namespace f4m_140ed6990 {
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
struct LockedLists140ED6990 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6990();
};

// Starts unlocked with empty lists.
LockedLists140ED6990::LockedLists140ED6990() : flag(false)
{
}
}   // namespace f4m_140ed6990

// @f4 0x140ed6a00
namespace f4m_140ed6a00 {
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
struct LockedLists140ED6A00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6A00();
};

// Starts unlocked with empty lists.
LockedLists140ED6A00::LockedLists140ED6A00() : flag(false)
{
}
}   // namespace f4m_140ed6a00

// @f4 0x140ed6a70
namespace f4m_140ed6a70 {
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
struct LockedLists140ED6A70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6A70();
};

// Starts unlocked with empty lists.
LockedLists140ED6A70::LockedLists140ED6A70() : flag(false)
{
}
}   // namespace f4m_140ed6a70

// @f4 0x140ed6ae0
namespace f4m_140ed6ae0 {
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
struct LockedLists140ED6AE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6AE0();
};

// Starts unlocked with empty lists.
LockedLists140ED6AE0::LockedLists140ED6AE0() : flag(false)
{
}
}   // namespace f4m_140ed6ae0

// @f4 0x140ed6b50
namespace f4m_140ed6b50 {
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
struct LockedLists140ED6B50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6B50();
};

// Starts unlocked with empty lists.
LockedLists140ED6B50::LockedLists140ED6B50() : flag(false)
{
}
}   // namespace f4m_140ed6b50

// @f4 0x140ed6bc0
namespace f4m_140ed6bc0 {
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
struct LockedLists140ED6BC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6BC0();
};

// Starts unlocked with empty lists.
LockedLists140ED6BC0::LockedLists140ED6BC0() : flag(false)
{
}
}   // namespace f4m_140ed6bc0

// @f4 0x140ed6c30
namespace f4m_140ed6c30 {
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
struct LockedLists140ED6C30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6C30();
};

// Starts unlocked with empty lists.
LockedLists140ED6C30::LockedLists140ED6C30() : flag(false)
{
}
}   // namespace f4m_140ed6c30

// @f4 0x140ed6ca0
namespace f4m_140ed6ca0 {
// FUN_140ed6ca0: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140ed6ca0 {
    Array_140ed6ca0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_140ed6ca0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140ed6ca0 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140ed6ca0 {
    Object_140ed6ca0* FUN_140ed6ca0();

    Lock_140ed6ca0  lock;    // 00
    Array_140ed6ca0 first;   // 08
    Array_140ed6ca0 second;  // 20
    Array_140ed6ca0 third;   // 38
    bool            flag;    // 50
};

Object_140ed6ca0* Object_140ed6ca0::FUN_140ed6ca0()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140ed6ca0::Array_140ed6ca0();
    second.Array_140ed6ca0::Array_140ed6ca0();
    third.Array_140ed6ca0::Array_140ed6ca0();
    flag = false;
    return this;
}
}   // namespace f4m_140ed6ca0

// @f4 0x140ed6d10
namespace f4m_140ed6d10 {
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
struct LockedLists140ED6D10 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6D10();
};

// Starts unlocked with empty lists.
LockedLists140ED6D10::LockedLists140ED6D10() : flag(false)
{
}
}   // namespace f4m_140ed6d10

// @f4 0x140ed6d80
namespace f4m_140ed6d80 {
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
struct LockedLists140ED6D80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6D80();
};

// Starts unlocked with empty lists.
LockedLists140ED6D80::LockedLists140ED6D80() : flag(false)
{
}
}   // namespace f4m_140ed6d80

// @f4 0x140ed6df0
namespace f4m_140ed6df0 {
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
struct LockedLists140ED6DF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6DF0();
};

// Starts unlocked with empty lists.
LockedLists140ED6DF0::LockedLists140ED6DF0() : flag(false)
{
}
}   // namespace f4m_140ed6df0

// @f4 0x140ed6e60
namespace f4m_140ed6e60 {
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
struct LockedLists140ED6E60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6E60();
};

// Starts unlocked with empty lists.
LockedLists140ED6E60::LockedLists140ED6E60() : flag(false)
{
}
}   // namespace f4m_140ed6e60

// @f4 0x140ed6ed0
namespace f4m_140ed6ed0 {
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
struct LockedLists140ED6ED0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6ED0();
};

// Starts unlocked with empty lists.
LockedLists140ED6ED0::LockedLists140ED6ED0() : flag(false)
{
}
}   // namespace f4m_140ed6ed0

// @f4 0x140ed6f40
namespace f4m_140ed6f40 {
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
struct LockedLists140ED6F40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6F40();
};

// Starts unlocked with empty lists.
LockedLists140ED6F40::LockedLists140ED6F40() : flag(false)
{
}
}   // namespace f4m_140ed6f40

// @f4 0x140ed6fb0
namespace f4m_140ed6fb0 {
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
struct LockedLists140ED6FB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED6FB0();
};

// Starts unlocked with empty lists.
LockedLists140ED6FB0::LockedLists140ED6FB0() : flag(false)
{
}
}   // namespace f4m_140ed6fb0

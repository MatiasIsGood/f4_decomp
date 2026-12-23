// src/f4staging/f4blk_140ed0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ed7020
namespace f4m_140ed7020 {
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
struct LockedLists140ED7020 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7020();
};

// Starts unlocked with empty lists.
LockedLists140ED7020::LockedLists140ED7020() : flag(false)
{
}
}   // namespace f4m_140ed7020

// @f4 0x140ed7090
namespace f4m_140ed7090 {
// FUN_140ed7090: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140ed7090 {
    Array_140ed7090()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_140ed7090();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140ed7090 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140ed7090 {
    Object_140ed7090* FUN_140ed7090();

    Lock_140ed7090  lock;    // 00
    Array_140ed7090 first;   // 08
    Array_140ed7090 second;  // 20
    Array_140ed7090 third;   // 38
    bool            flag;    // 50
};

Object_140ed7090* Object_140ed7090::FUN_140ed7090()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140ed7090::Array_140ed7090();
    second.Array_140ed7090::Array_140ed7090();
    third.Array_140ed7090::Array_140ed7090();
    flag = false;
    return this;
}
}   // namespace f4m_140ed7090

// @f4 0x140ed7100
namespace f4m_140ed7100 {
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
struct LockedLists140ED7100 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7100();
};

// Starts unlocked with empty lists.
LockedLists140ED7100::LockedLists140ED7100() : flag(false)
{
}
}   // namespace f4m_140ed7100

// @f4 0x140ed7170
namespace f4m_140ed7170 {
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
struct LockedLists140ED7170 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7170();
};

// Starts unlocked with empty lists.
LockedLists140ED7170::LockedLists140ED7170() : flag(false)
{
}
}   // namespace f4m_140ed7170

// @f4 0x140ed71e0
namespace f4m_140ed71e0 {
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
struct LockedLists140ED71E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED71E0();
};

// Starts unlocked with empty lists.
LockedLists140ED71E0::LockedLists140ED71E0() : flag(false)
{
}
}   // namespace f4m_140ed71e0

// @f4 0x140ed7250
namespace f4m_140ed7250 {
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
struct LockedLists140ED7250 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7250();
};

// Starts unlocked with empty lists.
LockedLists140ED7250::LockedLists140ED7250() : flag(false)
{
}
}   // namespace f4m_140ed7250

// @f4 0x140ed72c0
namespace f4m_140ed72c0 {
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
struct LockedLists140ED72C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED72C0();
};

// Starts unlocked with empty lists.
LockedLists140ED72C0::LockedLists140ED72C0() : flag(false)
{
}
}   // namespace f4m_140ed72c0

// @f4 0x140ed7330
namespace f4m_140ed7330 {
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
struct LockedLists140ED7330 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7330();
};

// Starts unlocked with empty lists.
LockedLists140ED7330::LockedLists140ED7330() : flag(false)
{
}
}   // namespace f4m_140ed7330

// @f4 0x140ed73a0
namespace f4m_140ed73a0 {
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
struct LockedLists140ED73A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED73A0();
};

// Starts unlocked with empty lists.
LockedLists140ED73A0::LockedLists140ED73A0() : flag(false)
{
}
}   // namespace f4m_140ed73a0

// @f4 0x140ed7410
namespace f4m_140ed7410 {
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
struct LockedLists140ED7410 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7410();
};

// Starts unlocked with empty lists.
LockedLists140ED7410::LockedLists140ED7410() : flag(false)
{
}
}   // namespace f4m_140ed7410

// @f4 0x140ed7480
namespace f4m_140ed7480 {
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
struct LockedLists140ED7480 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7480();
};

// Starts unlocked with empty lists.
LockedLists140ED7480::LockedLists140ED7480() : flag(false)
{
}
}   // namespace f4m_140ed7480

// @f4 0x140ed74f0
namespace f4m_140ed74f0 {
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
struct LockedLists140ED74F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED74F0();
};

// Starts unlocked with empty lists.
LockedLists140ED74F0::LockedLists140ED74F0() : flag(false)
{
}
}   // namespace f4m_140ed74f0

// @f4 0x140ed7560
namespace f4m_140ed7560 {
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
struct LockedLists140ED7560 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7560();
};

// Starts unlocked with empty lists.
LockedLists140ED7560::LockedLists140ED7560() : flag(false)
{
}
}   // namespace f4m_140ed7560

// @f4 0x140ed75d0
namespace f4m_140ed75d0 {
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
struct LockedLists140ED75D0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED75D0();
};

// Starts unlocked with empty lists.
LockedLists140ED75D0::LockedLists140ED75D0() : flag(false)
{
}
}   // namespace f4m_140ed75d0

// @f4 0x140ed7640
namespace f4m_140ed7640 {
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
struct LockedLists140ED7640 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7640();
};

// Starts unlocked with empty lists.
LockedLists140ED7640::LockedLists140ED7640() : flag(false)
{
}
}   // namespace f4m_140ed7640

// @f4 0x140ed76b0
namespace f4m_140ed76b0 {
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
struct LockedLists140ED76B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED76B0();
};

// Starts unlocked with empty lists.
LockedLists140ED76B0::LockedLists140ED76B0() : flag(false)
{
}
}   // namespace f4m_140ed76b0

// @f4 0x140ed7720
namespace f4m_140ed7720 {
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
struct LockedLists140ED7720 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7720();
};

// Starts unlocked with empty lists.
LockedLists140ED7720::LockedLists140ED7720() : flag(false)
{
}
}   // namespace f4m_140ed7720

// @f4 0x140ed7790
namespace f4m_140ed7790 {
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
struct LockedLists140ED7790 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7790();
};

// Starts unlocked with empty lists.
LockedLists140ED7790::LockedLists140ED7790() : flag(false)
{
}
}   // namespace f4m_140ed7790

// @f4 0x140ed7800
namespace f4m_140ed7800 {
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
struct LockedLists140ED7800 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7800();
};

// Starts unlocked with empty lists.
LockedLists140ED7800::LockedLists140ED7800() : flag(false)
{
}
}   // namespace f4m_140ed7800

// @f4 0x140ed7870
namespace f4m_140ed7870 {
// FUN_140ed7870: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140ed7870 {
    Array_140ed7870()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_140ed7870();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140ed7870 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140ed7870 {
    Object_140ed7870* FUN_140ed7870();

    Lock_140ed7870  lock;    // 00
    Array_140ed7870 first;   // 08
    Array_140ed7870 second;  // 20
    Array_140ed7870 third;   // 38
    bool            flag;    // 50
};

Object_140ed7870* Object_140ed7870::FUN_140ed7870()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140ed7870::Array_140ed7870();
    second.Array_140ed7870::Array_140ed7870();
    third.Array_140ed7870::Array_140ed7870();
    flag = false;
    return this;
}
}   // namespace f4m_140ed7870

// @f4 0x140ed78e0
namespace f4m_140ed78e0 {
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
struct LockedLists140ED78E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED78E0();
};

// Starts unlocked with empty lists.
LockedLists140ED78E0::LockedLists140ED78E0() : flag(false)
{
}
}   // namespace f4m_140ed78e0

// @f4 0x140ed7950
namespace f4m_140ed7950 {
// FUN_140ed7950: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140ed7950 {
    Array_140ed7950()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_140ed7950();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140ed7950 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140ed7950 {
    Object_140ed7950* FUN_140ed7950();

    Lock_140ed7950  lock;    // 00
    Array_140ed7950 first;   // 08
    Array_140ed7950 second;  // 20
    Array_140ed7950 third;   // 38
    bool            flag;    // 50
};

Object_140ed7950* Object_140ed7950::FUN_140ed7950()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140ed7950::Array_140ed7950();
    second.Array_140ed7950::Array_140ed7950();
    third.Array_140ed7950::Array_140ed7950();
    flag = false;
    return this;
}
}   // namespace f4m_140ed7950

// @f4 0x140ed79c0
namespace f4m_140ed79c0 {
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
struct LockedLists140ED79C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED79C0();
};

// Starts unlocked with empty lists.
LockedLists140ED79C0::LockedLists140ED79C0() : flag(false)
{
}
}   // namespace f4m_140ed79c0

// @f4 0x140ed7a30
namespace f4m_140ed7a30 {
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
struct LockedLists140ED7A30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140ED7A30();
};

// Starts unlocked with empty lists.
LockedLists140ED7A30::LockedLists140ED7A30() : flag(false)
{
}
}   // namespace f4m_140ed7a30

// @f4 0x140ed7c20
namespace f4m_140ed7c20 {
void FUN_140ed7de0(void*);

void* FUN_140ed7c20(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140ed7de0(ptr);
    return apArg1;
}
}   // namespace f4m_140ed7c20

// @f4 0x140ed7de0
namespace f4m_140ed7de0 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1437962e8;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_140ed7de0 {
    uint64_t payload[2];
    ScrapEntry_140ed7de0* next;
};

struct ScrapStorage_140ed7de0 {
    ScrapHeap* heap;
    ScrapEntry_140ed7de0* entries;

    ScrapStorage_140ed7de0() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_140ed7de0 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_140ed7de0 storage;

    void ClearEntries() {
        ScrapEntry_140ed7de0* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_140ed7de0(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_140ed7de0(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_140ed7de0::ScrapTable_140ed7de0(uint32_t initialSize)
    : capacity(CalcPow2Cap_140ed7de0(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1437962e8),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_140ed7de0*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_140ed7de0), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_140ed7de0

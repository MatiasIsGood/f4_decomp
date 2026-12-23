// src/f4staging/f4blk_140ac0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ac16b0
namespace f4m_140ac16b0 {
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
struct LockedLists140AC16B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC16B0();
};

// Starts unlocked with empty lists.
LockedLists140AC16B0::LockedLists140AC16B0() : flag(false)
{
}
}   // namespace f4m_140ac16b0

// @f4 0x140ac1720
namespace f4m_140ac1720 {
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
struct LockedLists140AC1720 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1720();
};

// Starts unlocked with empty lists.
LockedLists140AC1720::LockedLists140AC1720() : flag(false)
{
}
}   // namespace f4m_140ac1720

// @f4 0x140ac1790
namespace f4m_140ac1790 {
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
struct LockedLists140AC1790 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1790();
};

// Starts unlocked with empty lists.
LockedLists140AC1790::LockedLists140AC1790() : flag(false)
{
}
}   // namespace f4m_140ac1790

// @f4 0x140ac1800
namespace f4m_140ac1800 {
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
struct LockedLists140AC1800 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1800();
};

// Starts unlocked with empty lists.
LockedLists140AC1800::LockedLists140AC1800() : flag(false)
{
}
}   // namespace f4m_140ac1800

// @f4 0x140ac1870
namespace f4m_140ac1870 {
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
struct LockedLists140AC1870 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1870();
};

// Starts unlocked with empty lists.
LockedLists140AC1870::LockedLists140AC1870() : flag(false)
{
}
}   // namespace f4m_140ac1870

// @f4 0x140ac18e0
namespace f4m_140ac18e0 {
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
struct LockedLists140AC18E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC18E0();
};

// Starts unlocked with empty lists.
LockedLists140AC18E0::LockedLists140AC18E0() : flag(false)
{
}
}   // namespace f4m_140ac18e0

// @f4 0x140ac1950
namespace f4m_140ac1950 {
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
struct LockedLists140AC1950 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1950();
};

// Starts unlocked with empty lists.
LockedLists140AC1950::LockedLists140AC1950() : flag(false)
{
}
}   // namespace f4m_140ac1950

// @f4 0x140ac19c0
namespace f4m_140ac19c0 {
// FUN_140ac19c0: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_140ac19c0 {
    Array_140ac19c0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_140ac19c0();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_140ac19c0 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_140ac19c0 {
    Object_140ac19c0* FUN_140ac19c0();

    Lock_140ac19c0  lock;    // 00
    Array_140ac19c0 first;   // 08
    Array_140ac19c0 second;  // 20
    Array_140ac19c0 third;   // 38
    bool            flag;    // 50
};

Object_140ac19c0* Object_140ac19c0::FUN_140ac19c0()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_140ac19c0::Array_140ac19c0();
    second.Array_140ac19c0::Array_140ac19c0();
    third.Array_140ac19c0::Array_140ac19c0();
    flag = false;
    return this;
}
}   // namespace f4m_140ac19c0

// @f4 0x140ac1a30
namespace f4m_140ac1a30 {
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
struct LockedLists140AC1A30 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1A30();
};

// Starts unlocked with empty lists.
LockedLists140AC1A30::LockedLists140AC1A30() : flag(false)
{
}
}   // namespace f4m_140ac1a30

// @f4 0x140ac1aa0
namespace f4m_140ac1aa0 {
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
struct LockedLists140AC1AA0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1AA0();
};

// Starts unlocked with empty lists.
LockedLists140AC1AA0::LockedLists140AC1AA0() : flag(false)
{
}
}   // namespace f4m_140ac1aa0

// @f4 0x140ac1b10
namespace f4m_140ac1b10 {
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
struct LockedLists140AC1B10 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1B10();
};

// Starts unlocked with empty lists.
LockedLists140AC1B10::LockedLists140AC1B10() : flag(false)
{
}
}   // namespace f4m_140ac1b10

// @f4 0x140ac1b80
namespace f4m_140ac1b80 {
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
struct LockedLists140AC1B80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1B80();
};

// Starts unlocked with empty lists.
LockedLists140AC1B80::LockedLists140AC1B80() : flag(false)
{
}
}   // namespace f4m_140ac1b80

// @f4 0x140ac1bf0
namespace f4m_140ac1bf0 {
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
struct LockedLists140AC1BF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140AC1BF0();
};

// Starts unlocked with empty lists.
LockedLists140AC1BF0::LockedLists140AC1BF0() : flag(false)
{
}
}   // namespace f4m_140ac1bf0

// @f4 0x140ac1ca0
namespace f4m_140ac1ca0 {
void FUN_141b42770(void* string, const void* other);  // copies one string

// src: reasoned name. An optional {id, string}: the value is set when the flag at +0x10 is.
struct OptionalIdString {
    uint32_t id;      // 00
    char unk04[4];
    void* string;     // 08
    bool hasValue;    // 10
};

// src: reasoned name (an optional's copy constructor, written out). Copies the value when the other one has it.
OptionalIdString* FUN_140ac1ca0(OptionalIdString* optional, const OptionalIdString* other)
{
    optional->hasValue = false;
    if (other->hasValue) {
        optional->id = other->id;
        FUN_141b42770(&optional->string, &other->string);
        optional->hasValue = true;
    }
    return optional;
}
}   // namespace f4m_140ac1ca0

// @f4 0x140ac1d20
namespace f4m_140ac1d20 {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalCopiedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void FUN_141b42770(OptionalCopiedF8* optional, const OptionalCopiedF8* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF8* FUN_140ac1d20(OptionalCopiedF8* optional, const OptionalCopiedF8* other)
{
    optional->present = false;
    if (other->present) {
        FUN_141b42770(optional, other);
        optional->present = true;
    }
    return optional;
}
}   // namespace f4m_140ac1d20

// @f4 0x140ac1db0
namespace f4m_140ac1db0 {
extern "C" {
    void FUN_140ab3550(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint8_t flag;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint32_t unk_field_12;
    uint16_t unk_field_13;
    uint8_t unk_field_14;
};

TargetObject* FUN_140ac1db0(TargetObject* self) {
    ((uint8_t*)self)[0x28] = 0;
    FUN_140ab3550(self);
    ((uint8_t*)self)[0x28] = 1;
    return self;
}
}   // namespace f4m_140ac1db0

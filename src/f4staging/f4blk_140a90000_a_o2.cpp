// src/f4staging/f4blk_140a90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x140a9a000
namespace f4m_140a9a000 {
// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown140a9a000Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140a9a000Functor& functor, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown140a9a000Iterator {
public:
    explicit Unknown140a9a000Iterator(const uint16_t* item) : item(item) {}
    const uint16_t& operator*() const { return *item; }
    Unknown140a9a000Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140a9a000Iterator& other) const { return item != other.item; }

    const uint16_t* item;
};

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x140a9a000
class Unknown140a9a000Array {
public:
    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<uint16_t*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }
    const uint16_t* GetData() const
    {
        const uint16_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<const uint16_t*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }

    Unknown140a9a000Iterator begin() const
    {
        const uint16_t* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown140a9a000Iterator(first);
    }
    Unknown140a9a000Iterator end() const
    {
        const uint16_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown140a9a000Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140a9a000Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(uint16_t));
    }

    void Add(const uint16_t& item)
    {
        Unknown140a9a000Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(uint16_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint16_t(item);
        }
    }

    // Copies aCopy.
    Unknown140a9a000Array* FUN_140a9a000(const Unknown140a9a000Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        uint16_t* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

Unknown140a9a000Array* Unknown140a9a000Array::FUN_140a9a000(const Unknown140a9a000Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace f4m_140a9a000

// @f4 0x140a9a120
namespace f4m_140a9a120 {
void FUN_141b10d00(void*);

void* FUN_140a9a120(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    FUN_141b10d00((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140a9a120

// @f4 0x140a9a150
namespace f4m_140a9a150 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a9a150(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a9a150

// @f4 0x140a9a170
namespace f4m_140a9a170 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a9a170(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a9a170

// @f4 0x140a9a190
namespace f4m_140a9a190 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a9a190(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a9a190

// @f4 0x140a9a1b0
namespace f4m_140a9a1b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a9a1b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a9a1b0

// @f4 0x140a9a1d0
namespace f4m_140a9a1d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a9a1d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a9a1d0

// @f4 0x140a9a1f0
namespace f4m_140a9a1f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a9a1f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a9a1f0

// @f4 0x140a9a210
namespace f4m_140a9a210 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a9a210(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a9a210

// @f4 0x140a9a230
namespace f4m_140a9a230 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a9a230(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a9a230

// @f4 0x140a9a250
namespace f4m_140a9a250 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a9a250(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a9a250

// @f4 0x140a9a270
namespace f4m_140a9a270 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a9a270 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a9a270* FUN_140a9a270();
};

extern void FUN_141b10d00(void*);

Cls140a9a270* Cls140a9a270::FUN_140a9a270()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140a9a270

// @f4 0x140a9a2a0
namespace f4m_140a9a2a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140a9a2a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140a9a2a0* FUN_140a9a2a0();
};

extern void FUN_141b10d00(void*);

Cls140a9a2a0* Cls140a9a2a0::FUN_140a9a2a0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140a9a2a0

// @f4 0x140a9a2d0
namespace f4m_140a9a2d0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

void FUN_141b10d00(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray80* FUN_140a9a2d0(SmallArray80* array)
{
    array->capacityAndFlag = 0x80000000;
    FUN_141b10d00(array);
    return array;
}
}   // namespace f4m_140a9a2d0

// @f4 0x140a9a430
namespace f4m_140a9a430 {
extern "C" {
    void FUN_141b10d00(void* param);
}

void* FUN_140a9a430(void* self) {
    *(int32_t*)self = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x80);
    return self;
}
}   // namespace f4m_140a9a430

// @f4 0x140a9a460
namespace f4m_140a9a460 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140a9a460(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140a9a460

// @f4 0x140a9ac40
namespace f4m_140a9ac40 {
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
struct LockedLists140A9AC40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AC40();
};

// Starts unlocked with empty lists.
LockedLists140A9AC40::LockedLists140A9AC40() : flag(false)
{
}
}   // namespace f4m_140a9ac40

// @f4 0x140a9acb0
namespace f4m_140a9acb0 {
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
struct LockedLists140A9ACB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9ACB0();
};

// Starts unlocked with empty lists.
LockedLists140A9ACB0::LockedLists140A9ACB0() : flag(false)
{
}
}   // namespace f4m_140a9acb0

// @f4 0x140a9ad20
namespace f4m_140a9ad20 {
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
struct LockedLists140A9AD20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AD20();
};

// Starts unlocked with empty lists.
LockedLists140A9AD20::LockedLists140A9AD20() : flag(false)
{
}
}   // namespace f4m_140a9ad20

// @f4 0x140a9ad90
namespace f4m_140a9ad90 {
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
struct LockedLists140A9AD90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AD90();
};

// Starts unlocked with empty lists.
LockedLists140A9AD90::LockedLists140A9AD90() : flag(false)
{
}
}   // namespace f4m_140a9ad90

// @f4 0x140a9ae00
namespace f4m_140a9ae00 {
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
struct LockedLists140A9AE00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AE00();
};

// Starts unlocked with empty lists.
LockedLists140A9AE00::LockedLists140A9AE00() : flag(false)
{
}
}   // namespace f4m_140a9ae00

// @f4 0x140a9ae70
namespace f4m_140a9ae70 {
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
struct LockedLists140A9AE70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AE70();
};

// Starts unlocked with empty lists.
LockedLists140A9AE70::LockedLists140A9AE70() : flag(false)
{
}
}   // namespace f4m_140a9ae70

// @f4 0x140a9aee0
namespace f4m_140a9aee0 {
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
struct LockedLists140A9AEE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AEE0();
};

// Starts unlocked with empty lists.
LockedLists140A9AEE0::LockedLists140A9AEE0() : flag(false)
{
}
}   // namespace f4m_140a9aee0

// @f4 0x140a9af50
namespace f4m_140a9af50 {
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
struct LockedLists140A9AF50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AF50();
};

// Starts unlocked with empty lists.
LockedLists140A9AF50::LockedLists140A9AF50() : flag(false)
{
}
}   // namespace f4m_140a9af50

// @f4 0x140a9afc0
namespace f4m_140a9afc0 {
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
struct LockedLists140A9AFC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AFC0();
};

// Starts unlocked with empty lists.
LockedLists140A9AFC0::LockedLists140A9AFC0() : flag(false)
{
}
}   // namespace f4m_140a9afc0

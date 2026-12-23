// src/f4staging/f4blk_141300000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x141301020
namespace f4m_141301020 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412ff870(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141301020(void* apArg1, int apArg2)
{
    FUN_1412ff870(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141301020

// @f4 0x141301080
namespace f4m_141301080 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8eab8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141301080(void** self, uint32_t flags) {
    *self = DAT_142d8eab8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141301080

// @f4 0x1413010d0
namespace f4m_1413010d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8eaf8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1413010d0(void** self, uint32_t flags) {
    *self = DAT_142d8eaf8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1413010d0

// @f4 0x141301120
namespace f4m_141301120 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8eb38[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141301120(void** self, uint32_t flags) {
    *self = DAT_142d8eb38;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141301120

// @f4 0x141301170
namespace f4m_141301170 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141301170(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141301170

// @f4 0x1413011c0
namespace f4m_1413011c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8eaf8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1413011c0(void** self, uint32_t flags) {
    *self = DAT_142d8eaf8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1413011c0

// @f4 0x141301210
namespace f4m_141301210 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d8eab8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141301210(void** self, uint32_t flags) {
    *self = DAT_142d8eab8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141301210

// @f4 0x141301260
namespace f4m_141301260 {
extern const unsigned char DAT_142d8eb38[];  // base vtable (_Func_base)
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;           // MemoryManager initFence

extern void FUN_141b0f450(void *cbuffer, unsigned int *fence);  // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// std::_Func_impl<...>::`scalar deleting destructor'  // src: PDB 1.10.155
void *FUN_141301260(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = DAT_142d8eb38;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_141301260

// @f4 0x1413012b0
namespace f4m_1413012b0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1413012b0(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1413012b0

// @f4 0x141301300
namespace f4m_141301300 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141301300(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141301300

// @f4 0x141301350
namespace f4m_141301350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1412ea580(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141301350(void* apArg1, int apArg2)
{
    FUN_1412ea580(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141301350

// @f4 0x1413013b0
namespace f4m_1413013b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1413013b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1413013b0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_1413013b0
{
public:
    void* FUN_1413013b0(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_1413013b0<void*> items;    // 0x08
};

void* Holder_1413013b0::FUN_1413013b0(uint32_t flags)
{
    this->Holder_1413013b0::~Holder_1413013b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1413013b0

// @f4 0x141301440
namespace f4m_141301440 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1413033b0(void* member);
void FUN_1412f9b80(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_141301440(ManagedObject* object, uint32_t flags)
{
    FUN_1412f9b80(object->members, FUN_1413033b0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141301440

// @f4 0x1413014b0
namespace f4m_1413014b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1413014b0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1413014b0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_1413014b0
{
public:
    void* FUN_1413014b0(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, false);
    }

    void* unknown00;                    // 0x00
    BSTArray_1413014b0<void*> items;    // 0x08
};

void* Holder_1413014b0::FUN_1413014b0(uint32_t flags)
{
    this->Holder_1413014b0::~Holder_1413014b0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1413014b0

// @f4 0x141301540
namespace f4m_141301540 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1413033c0(void* member);
void FUN_1412f9d00(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_141301540(ManagedObject* object, uint32_t flags)
{
    FUN_1412f9d00(object->members, FUN_1413033c0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141301540

// @f4 0x1413015b0
namespace f4m_1413015b0 {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1413033a0(void* member);
void FUN_1412f9a60(void* members, void (*destroy)(void*), bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

void* FUN_1413015b0(ManagedObject* object, uint32_t flags)
{
    FUN_1412f9a60(object->members, FUN_1413033a0, true);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1413015b0

// @f4 0x141301670
namespace f4m_141301670 {
// GameScript::`anonymous_namespace'::HitFilter
struct GameScript_Anonymous_namespace_HitFilter {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t value3;
    uint64_t value4;
};

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Anonymous_namespace_HitFilter& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Anonymous_namespace_HitFilterArray::Add(const GameScript_Anonymous_namespace_HitFilter& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Anonymous_namespace_HitFilter));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Anonymous_namespace_HitFilter*>(data)[index]) GameScript_Anonymous_namespace_HitFilter(item);
    }
    return index;
}
}   // namespace f4m_141301670

// @f4 0x141301700
namespace f4m_141301700 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_141301700(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_141301700

// @f4 0x141301780
namespace f4m_141301780 {
struct GameScript_Anonymous_namespace_HitFilter;  // GameScript::`anonymous_namespace'::HitFilter

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_HitFilterArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(GameScript::`anonymous_namespace'::HitFilter) */);
}
}   // namespace f4m_141301780

// @f4 0x1413017c0
namespace f4m_1413017c0 {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::`anonymous_namespace'::MagicEffectApplyFilter) */);
}
}   // namespace f4m_1413017c0

// @f4 0x141301800
namespace f4m_141301800 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141301800(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141301800

// @f4 0x141301850
namespace f4m_141301850 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141301850(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141301850

// @f4 0x1413018a0
namespace f4m_1413018a0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1413018a0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1413018a0

// @f4 0x1413018f0
namespace f4m_1413018f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1413018f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1413018f0

// @f4 0x141301940
namespace f4m_141301940 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141301940(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141301940

// @f4 0x141301990
namespace f4m_141301990 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141301990(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141301990

// @f4 0x141301cc0
namespace f4m_141301cc0 {
struct GameScript_Anonymous_namespace_HitFilter;  // GameScript::`anonymous_namespace'::HitFilter

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GameScript_Anonymous_namespace_HitFilterArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141301cc0

// @f4 0x141301cf0
namespace f4m_141301cf0 {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141301cf0

// @f4 0x141301de0
namespace f4m_141301de0 {
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141301de0(char* arg0, char* arg1, char* arg2)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(arg0) = value1;
        char* value2 = *reinterpret_cast<char**>(arg2);
        if (value2 != 0) {
            FUN_1426ed160(value2);
        }
        *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
    }
}
}   // namespace f4m_141301de0

// @f4 0x141301e20
namespace f4m_141301e20 {
struct TargetObject
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

void FUN_1426ed160(void* ptr);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_141301e20(TargetObject* object, void* value, void** source, void** refCount)
{
    if (object == NULL)
        return;
    object->unknown000 = *source;
    if (*source != NULL)
        FUN_1426ed160(*source);
    object->unknown008 = *refCount;
    if (*refCount != NULL)
        _InterlockedIncrement((long*)*refCount);
    object->unknown010 = value;
}
}   // namespace f4m_141301e20

// @f4 0x141301e80
namespace f4m_141301e80 {
struct Resource;
struct CallbackTarget;

void FUN_1426ed160(Resource* resource);

struct ResourceRef
{
    Resource* resource;

    void CopyFrom(const ResourceRef& source)
    {
        resource = source.resource;
        if (source.resource)
            FUN_1426ed160(source.resource);
    }
};

struct CallbackRefCount
{
    long references;
};

struct CallbackLifetime
{
    CallbackRefCount* count;

    void CopyFrom(const CallbackLifetime& source)
    {
        count = source.count;
        if (source.count)
            _InterlockedIncrement(&source.count->references);
    }
};

struct ResourceCallback
{
    ResourceRef resource;
    CallbackLifetime lifetime;
    CallbackTarget* target;
};

void FUN_141301e80(ResourceCallback* destination, CallbackTarget* target, const ResourceRef& resource, const CallbackLifetime& lifetime)
{
    if (destination)
    {
        destination->resource.CopyFrom(resource);
        destination->lifetime.CopyFrom(lifetime);
        destination->target = target;
    }
}
}   // namespace f4m_141301e80

// @f4 0x141301f70
namespace f4m_141301f70 {
void FUN_1412f1560(void* apThis);

void* FUN_141301f70(void* apThis)
{
	FUN_1412f1560(apThis);
	return apThis;
}
}   // namespace f4m_141301f70

// @f4 0x141301f90
namespace f4m_141301f90 {
void FUN_1412f1790(void* apThis);

void* FUN_141301f90(void* apThis)
{
	FUN_1412f1790(apThis);
	return apThis;
}
}   // namespace f4m_141301f90

// @f4 0x141301fb0
namespace f4m_141301fb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141301fb0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141301fb0

// @f4 0x141301ff0
namespace f4m_141301ff0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141301ff0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141301ff0

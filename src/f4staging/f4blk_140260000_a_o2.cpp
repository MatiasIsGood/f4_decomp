// src/f4staging/f4blk_140260000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include <new>
#include <atomic>

// @f4 0x14026a040
namespace f4m_14026a040 {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14026a040();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SpawnExplosionEventArray::FUN_14026a040()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14026a040

// @f4 0x14026a100
namespace f4m_14026a100 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int FUN_14026a100(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace f4m_14026a100

// @f4 0x14026a110
namespace f4m_14026a110 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int FUN_14026a110(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace f4m_14026a110

// @f4 0x14026a120
namespace f4m_14026a120 {
uint64_t FUN_141b159c0(uint64_t);

uint64_t FUN_14026a120(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value3)));
    return FUN_141b159c0(arg1);
}
}   // namespace f4m_14026a120

// @f4 0x14026a160
namespace f4m_14026a160 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_14026a160(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_14026a160

// @f4 0x14026a2b0
namespace f4m_14026a2b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    void* m60; // +0x60
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b159c0(void*);

void* FUN_14026a2b0(Object* apArg1, int apArg2)
{
    CloseHandle(apArg1->m60);
    CloseHandle(apArg1->m58);
    FUN_141b159c0(apArg1);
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
}   // namespace f4m_14026a2b0

// @f4 0x14026a320
namespace f4m_14026a320 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14026b780(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14026a320(void* object, uint32_t flags)
{
    FUN_14026b780(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14026a320

// @f4 0x14026a380
namespace f4m_14026a380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_14026a380(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x18);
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
}   // namespace f4m_14026a380

// @f4 0x14026a3e0
namespace f4m_14026a3e0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_14026a3e0(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_14026a3e0

// @f4 0x14026a4e0
namespace f4m_14026a4e0 {
uint64_t FUN_1402699c0(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t FUN_14026a4e0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x40));
    if (!(callResult571 == 0xffffffffu)) {
        FUN_1402699c0(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace f4m_14026a4e0

// @f4 0x14026a550
namespace f4m_14026a550 {
// One element of the array: two pointers followed by seven words.
// src: reasoned name
struct Item
{
    void* p0;        // 0x00
    void* p8;        // 0x08
    uint32_t d10;    // 0x10
    uint32_t d14;    // 0x14
    uint32_t d18;    // 0x18
    uint32_t d1c;    // 0x1c
    uint32_t d20;    // 0x20
    uint32_t d24;    // 0x24
    uint32_t d28;    // 0x28
};

// The array: the heap allocator followed by the shared base with its size.
// src: reasoned name
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Appends a copy of the item and returns its index, or -1 when the array could
// not grow.  src: reasoned name
uint32_t FUN_14026a550(ItemArray* self, const Item* item)
{
    uint32_t capacity = self->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, capacity, sizeof(Item));
    if (index != 0xffffffff) {
        Item* dst = (Item*)self->allocator.data + index;
        if (dst != 0) {
            dst->p0 = item->p0;
            dst->p8 = item->p8;
            dst->d10 = item->d10;
            dst->d14 = item->d14;
            dst->d18 = item->d18;
            dst->d1c = item->d1c;
            dst->d20 = item->d20;
            dst->d24 = item->d24;
            dst->d28 = item->d28;
        }
    }
    return index;
}
}   // namespace f4m_14026a550

// @f4 0x14026a5f0
namespace f4m_14026a5f0 {
struct NVFlex_Simulation;  // NVFlex::Simulation

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SimulationPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_Simulation*));
}
}   // namespace f4m_14026a5f0

// @f4 0x14026a630
namespace f4m_14026a630 {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnCreatureEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(NVFlex::SpawnCreatureEvent) */);
}
}   // namespace f4m_14026a630

// @f4 0x14026a670
namespace f4m_14026a670 {
struct NVFlex_SpawnDebrisEvent;  // NVFlex::SpawnDebrisEvent

// BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnDebrisEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnDebrisEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(NVFlex::SpawnDebrisEvent) */);
}
}   // namespace f4m_14026a670

// @f4 0x14026a6b0
namespace f4m_14026a6b0 {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnExplosionEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(NVFlex::SpawnExplosionEvent) */);
}
}   // namespace f4m_14026a6b0

// @f4 0x14026a6f0
namespace f4m_14026a6f0 {
struct NVFlex_Simulation;  // NVFlex::Simulation

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SimulationPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026a6f0

// @f4 0x14026a720
namespace f4m_14026a720 {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SpawnCreatureEventArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026a720

// @f4 0x14026a750
namespace f4m_14026a750 {
extern "C" void FUN_141b41e60(void* member);

struct _14026a750_Elem {
    uint8_t pad00[0x18];
    uint8_t member[0x28];
    ~_14026a750_Elem() { FUN_141b41e60(member); }
};

struct _ElementArray_14026a750 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_14026a750_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_14026a750_Elem();
            ++p;
        }
    }

    void ClearElements_14026a750(bool dealloc);
};

// Destroys all array elements via FUN_141b41e60 and optionally frees the buffer.
// src: reasoned name
void _ElementArray_14026a750::ClearElements_14026a750(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_14026a750_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026a750

// @f4 0x14026a7c0
namespace f4m_14026a7c0 {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SpawnExplosionEventArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14026a7c0

// @f4 0x14026a7f0
namespace f4m_14026a7f0 {
struct Object_14026a7f0 {
    virtual void unk00();
    virtual void unk08();

    uint32_t refCount;
};

void FUN_141b0f450(void* lock, int* state);
void* FUN_141b0efd0(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
Object_14026a7f0* FUN_140263af0(void* memory);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
extern Object_14026a7f0* DAT_1458e1310;

Object_14026a7f0* FUN_14026a7f0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x50, 0, 0);
    Object_14026a7f0* created = memory ? FUN_140263af0(memory) : 0;

    Object_14026a7f0* previous = DAT_1458e1310;
    if (previous != created)
    {
        if (created)
            _InterlockedIncrement(reinterpret_cast<long*>(&created->refCount));
        DAT_1458e1310 = created;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0)
            previous->unk08();
    }

    return DAT_1458e1310;
}
}   // namespace f4m_14026a7f0

// @f4 0x14026a8b0
namespace f4m_14026a8b0 {
// Does nothing (an empty override or callback).
void FUN_14026a8b0()
{
}
}   // namespace f4m_14026a8b0

// @f4 0x14026a8c0
namespace f4m_14026a8c0 {
// Does nothing (an empty override or callback).
void FUN_14026a8c0()
{
}
}   // namespace f4m_14026a8c0

// @f4 0x14026a8d0
namespace f4m_14026a8d0 {
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) ~BSFixedString();
};

struct Self
{
    char* m_p0;  // 0x00
};

struct Elem
{
    char m_a[0x18];       // 0x00
    BSFixedString m_str;  // 0x18
    char m_b[0x20];       // 0x20
};

void FUN_14026a8d0(Self* self, unsigned int index, unsigned int count)
{
    Elem* e = (Elem*)self->m_p0 + index;
    for (unsigned int i = 0; i < count; ++i)
    {
        e->m_str.~BSFixedString();
        ++e;
    }
}
}   // namespace f4m_14026a8d0

// @f4 0x14026a910
namespace f4m_14026a910 {
// Does nothing (an empty override or callback).
void FUN_14026a910()
{
}
}   // namespace f4m_14026a910

// @f4 0x14026a920
namespace f4m_14026a920 {
struct Obj {
    char m_pad_0x0[0x11c];
    float m_value;
};

float FUN_14026a920(Obj* self) { return self->m_value; }
}   // namespace f4m_14026a920

// @f4 0x14026a930
namespace f4m_14026a930 {
struct Obj {
    char m_pad_0x0[0xc8];
    float m_value;
};

float FUN_14026a930(Obj* self) { return self->m_value; }
}   // namespace f4m_14026a930

// @f4 0x14026a940
namespace f4m_14026a940 {
extern void* DAT_1458e1160;
void* FUN_14026a7f0();

void FUN_14026a940()
{
    if (DAT_1458e1160 == 0)
    {
        DAT_1458e1160 = FUN_14026a7f0();
    }
}
}   // namespace f4m_14026a940

// @f4 0x14026a960
namespace f4m_14026a960 {
extern void* DAT_1458e1160;
void* FUN_14026a7f0();

void FUN_14026a960()
{
    if (DAT_1458e1160 == 0)
    {
        DAT_1458e1160 = FUN_14026a7f0();
    }
}
}   // namespace f4m_14026a960

// @f4 0x14026a980
namespace f4m_14026a980 {
namespace NVFlex {
class DebrisInstanceManager;
template <class T>
struct SingletonSDMOpShared;
}

// Reference counted object held by the debris instance manager: its second
// vtable slot releases the object once the count reaches zero.
// src: PDB 1.10.155
class NVFlex::DebrisInstanceManager
{
public:
    virtual void Unused();     // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1 // src: PDB 1.10.155
    long m_uiRefCount;         // src: PDB 1.10.155
};

template <class T, class Op>
struct BSTSDMTraits;

// Holds the instance pointer of a singleton. // src: PDB 1.10.155
template <class Traits>
struct BSTSingletonSDMBase
{
    static void* pinstanceS; // src: PDB 1.10.155
};

// src: PDB 1.10.155
template <class T, class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op> >
{
    static void KillSDM(); // src: PDB 1.10.155
};

// Instance pointer of the singleton. // src: PDB 1.10.155
extern unsigned __int64 DAT_1458e1160;

// Shared object pointer of the singleton op. // src: PDB 1.10.155
extern unsigned __int64 DAT_1458e1310;

// Clears the instance pointer and releases the object the singleton shares
// with it.
template <class T, class Op>
void BSTSingletonSDM<T, Op>::KillSDM()
{
    unsigned __int64 instance = DAT_1458e1160;

    if (!instance)
        return;

    T* object = (T*)DAT_1458e1310;
    if ((unsigned __int64)object == instance && object)
    {
        DAT_1458e1310 = 0;
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }
    DAT_1458e1160 = 0;
}

template void BSTSingletonSDM<NVFlex::DebrisInstanceManager,
                              NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager> >::KillSDM();
}   // namespace f4m_14026a980

// @f4 0x14026a9d0
namespace f4m_14026a9d0 {
class DispatchInterface14026a9d0_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t DAT_1458e1160;
extern uint64_t DAT_1458e1310;

void FUN_14026a9d0()
{
    const uint64_t value1 = DAT_1458e1160;
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = DAT_1458e1310;
    if (value2 != value1) {
        DAT_1458e1160 = 0;
        return;
    }
    if (value2 == 0) {
        DAT_1458e1160 = 0;
        return;
    }
    DAT_1458e1310 = 0;
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        DAT_1458e1160 = 0;
        return;
    }
    reinterpret_cast<DispatchInterface14026a9d0_35*>(value2)->Invoke();
    DAT_1458e1160 = 0;
    return;
}
}   // namespace f4m_14026a9d0

// @f4 0x14026aa80
namespace f4m_14026aa80 {
typedef void* HANDLE;
typedef unsigned long DWORD;

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE event, DWORD milliseconds);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lock);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE semaphore, long count, long* previousCount);

struct FlexContext;
struct FlexSolver;

extern "C" void flexAcquireContext(FlexContext* context);

struct SolverArray {
    FlexSolver** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    FlexSolver** Begin() const {
        return count ? entries : 0;
    }

    FlexSolver** End() const {
        FlexSolver** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

extern SolverArray DAT_1458e1238;
extern CRITICAL_SECTION DAT_1458e1298;
extern float DAT_1458e11d0;
extern bool DAT_1458e11d8;
extern void FUN_14026c370(FlexSolver* solver, float timeStep, bool synchronize);

struct FlexWorker {
    uint8_t workerState[0x50];
    bool stopRequested;
    HANDLE workAvailable;
    HANDLE workFinished;

    DWORD FUN_14026aa80();
};

DWORD FlexWorker::FUN_14026aa80() {
    flexAcquireContext(reinterpret_cast<FlexContext*>(this));
    if (!stopRequested) {
    do {
        WaitForSingleObject(workAvailable, DWORD(-1));
        if (stopRequested)
            break;

        EnterCriticalSection(&DAT_1458e1298);
        FlexSolver** entries = DAT_1458e1238.entries;
        const uint32_t count = DAT_1458e1238.count;
        FlexSolver** end = 0;
        FlexSolver** current = count == 0 ? end : entries;
        if (count)
            end = entries + count;
        for (; current != end; ++current)
            FUN_14026c370(*current, DAT_1458e11d0, DAT_1458e11d8);

        ReleaseSemaphore(workFinished, 1, 0);
        LeaveCriticalSection(&DAT_1458e1298);
    } while (!stopRequested);
    }
    return 0;
}
}   // namespace f4m_14026aa80

// @f4 0x14026ad40
namespace f4m_14026ad40 {
// The game's allocator (import thunk).  src: shared symbol map
extern "C" void* flexAlloc(int aSize);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
    int m_i8;    // 0x08
};

// Allocates the element buffer and records its stride.
// src: reasoned name
bool FUN_14026ad40(Self* self, int a2, int a3)
{
    self->m_p0 = flexAlloc(a2 * a3);
    if (self->m_p0 != NULL)
    {
        self->m_i8 = a2;
        return true;
    }
    return false;
}
}   // namespace f4m_14026ad40

// @f4 0x14026ad90
namespace f4m_14026ad90 {
extern "C" void* flexAlloc(unsigned int size);
extern "C" void flexFree(void* ptr);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

namespace NVFlex
{

class PinnedArrayAllocator
{
public:
    bool Allocate(unsigned int aNewSize, unsigned int aElemSize)
    {
        bool success = false;
        pBuffer = flexAlloc(aNewSize * aElemSize);
        if (pBuffer != 0)
        {
            uiAllocSize = aNewSize;
            success = true;
        }
        return success;
    }

    bool Reallocate(
        unsigned int aMinNewSizeInItems,
        unsigned int aFrontCopyCount,
        unsigned int aShiftCount,
        unsigned int aBackCopyCount,
        unsigned int aElemSize);

    void* pBuffer;
    unsigned int uiAllocSize;
};

}

// src: PC_PDB_2019 0x14026ad90
bool NVFlex::PinnedArrayAllocator::Reallocate(
    unsigned int aMinNewSizeInItems,
    unsigned int aFrontCopyCount,
    unsigned int aShiftCount,
    unsigned int aBackCopyCount,
    unsigned int aElemSize)
{
    unsigned int newSize = aMinNewSizeInItems;
    unsigned int doubled = uiAllocSize * 2;
    if (doubled > aMinNewSizeInItems)
    {
        newSize = doubled;
    }

    bool success;
    if (pBuffer == 0)
    {
        success = Allocate(newSize, aElemSize);
    }
    else
    {
        void* newBuffer = flexAlloc(newSize * aElemSize);
        success = (newBuffer != 0);
        if (success)
        {
            if (aFrontCopyCount != 0)
            {
                unsigned int frontBytes = aFrontCopyCount * aElemSize;
                memmove_s(newBuffer, frontBytes, pBuffer, frontBytes);
            }
            if (aBackCopyCount != 0)
            {
                unsigned int backBytes = aBackCopyCount * aElemSize;
                unsigned int dstOffset = (aFrontCopyCount + aShiftCount) * aElemSize;
                unsigned int srcOffset = aFrontCopyCount * aElemSize;
                memmove_s(
                    static_cast<uint8_t*>(newBuffer) + dstOffset,
                    backBytes,
                    static_cast<uint8_t*>(pBuffer) + srcOffset,
                    backBytes);
            }
            flexFree(pBuffer);
            pBuffer = newBuffer;
            uiAllocSize = newSize;
        }
    }
    return success;
}
}   // namespace f4m_14026ad90

// @f4 0x14026ae90
namespace f4m_14026ae90 {
uint64_t FUN_142937f34(uint64_t);

uint32_t FUN_14026ae90(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        FUN_142937f34(value1);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    return 0;
}
}   // namespace f4m_14026ae90

// @f4 0x14026aee0
namespace f4m_14026aee0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14026aee0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14026aee0

// @f4 0x14026af60
namespace f4m_14026af60 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14026af60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14026af60

// @f4 0x14026aff0
namespace f4m_14026aff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14026aff0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14026aff0

// src/f4staging/f4blk_141b00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <stdlib.h>

// @f4 0x141b0f230
namespace f4m_141b0f230 {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
    size_t Size(const void* memory) const;

protected:
    void* Reallocate(void* memory, size_t size, uint32_t alignment, bool aligned);
};

// src: PC_PDB_2019 0x141b0f230
void* MemoryManager::Reallocate(void* memory, size_t size, uint32_t alignment, bool aligned)
{
    void* newMemory = 0;
    if (size) {
        newMemory = Allocate(size, alignment, aligned);
        if (memory) {
            if (newMemory) {
                size_t oldSize = Size(memory);
                memcpy_s(newMemory, size, memory, oldSize < size ? oldSize : size);
            }
            Deallocate(memory, aligned);
        }
    }
    return newMemory;
}
}   // namespace f4m_141b0f230

// @f4 0x141b0f2e0
namespace f4m_141b0f2e0 {
// src: PC_PDB_2019 0x141b0f2e0
// MemoryManager layout from the PC development-build symbols (fields used here).
class MemoryManager {
    bool bInitialized;                    // 0x000
    unsigned char pad01[0x27];            // 0x001
    void* pAllowOtherContextAllocs;       // 0x028
    unsigned char pad30[0x400];           // 0x030
    void* pSmallBlockAllocator;           // 0x430
    void* pCompactingStore;               // 0x438

protected:
    void Deallocate(void* apMem, bool abAlignmentRequired);
};

struct AllocRange {
    uint64_t unk00;
    uint64_t unk08;
    uintptr_t low;
    uintptr_t unk18;
    uintptr_t high;
};

struct HeapInterface {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void release(void** out) = 0;
};

extern "C" {
extern uint64_t DAT_145b59860;
extern void (*DAT_142c17af8)(void* ptr);
extern void (*DAT_142c17b70)(void* ptr);
void FUN_141b178e0(AllocRange* allocator, uint32_t first, uint32_t second, void* ptr);
bool FUN_141b1c380(void* sub);
HeapInterface* FUN_141b0e9a0(MemoryManager* manager, void* ptr);
}

static inline void releasePointer(void* ptr, bool aligned)
{
    if (aligned)
        DAT_142c17b70(ptr);
    else
        DAT_142c17af8(ptr);
}

void MemoryManager::Deallocate(void* apMem, bool abAlignmentRequired)
{
    if (apMem == 0)
        return;

    if (bInitialized == 0) {
        releasePointer(apMem, abAlignmentRequired);
        return;
    }

    AllocRange* allocator = (AllocRange*)pCompactingStore;
    if (allocator != 0 && (uintptr_t)apMem >= allocator->low && (uintptr_t)apMem <= allocator->high) {
        FUN_141b178e0(allocator, 0, 0, apMem);
        return;
    }

    if (pAllowOtherContextAllocs == 0) {
        releasePointer(apMem, abAlignmentRequired);
        return;
    }

    if (pSmallBlockAllocator != 0) {
        if (FUN_141b1c380(pSmallBlockAllocator)) {
            ((HeapInterface*)pSmallBlockAllocator)->release(&apMem);
            return;
        }
    }

    HeapInterface* other = FUN_141b0e9a0(this, apMem);
    if (other != 0) {
        other->release(&apMem);
        return;
    }

    bool bZero = (uintptr_t)apMem == (DAT_145b59860 ^ 0x10);
    bZero |= (uintptr_t)apMem == DAT_145b59860;
    if (bZero)
        return;

    releasePointer(apMem, abAlignmentRequired);
}
}   // namespace f4m_141b0f2e0

// @f4 0x141b0f450
namespace f4m_141b0f450 {
extern __declspec(thread) uint32_t DAT_146a8c904;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void FUN_141b0ee10(void* object);

// One-time initialization guarded by state (0 = not started, 1 = running, 2 = done).
void FUN_141b0f450(void* object, volatile long* state)
{
    if (DAT_146a8c904 == 0)
    {
        if (_InterlockedCompareExchange(state, 1, 0) == 0)
        {
            DAT_146a8c904 = 1;
            if (object)
                FUN_141b0ee10(object);
            _mm_mfence();
            *state = 2;
        }
        else
        {
            uint32_t spin = 0;
            while (*state == 1)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
            }
        }
    }
}
}   // namespace f4m_141b0f450

// @f4 0x141b0f500
namespace f4m_141b0f500 {
// The destructor of IMemoryManagerFile: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IMemoryManagerFile {
public:
    virtual ~IMemoryManagerFile();
};

IMemoryManagerFile::~IMemoryManagerFile()
{
}
}   // namespace f4m_141b0f500

// @f4 0x141b0f520
namespace f4m_141b0f520 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145ac6420;
extern void* DAT_142d3d9c8[];

void FUN_141b0f520(Object* apThis)
{
	apThis->pVtable = DAT_142d3d9c8;
	DAT_145ac6420 = 0;
}
}   // namespace f4m_141b0f520

// @f4 0x141b0f540
namespace f4m_141b0f540 {
extern char DAT_145b59880;
extern void* DAT_145b59860;

// src: reasoned; points the global at its default block. Name unknown.
void FUN_141b0f540()
{
    DAT_145b59860 = &DAT_145b59880;
}
}   // namespace f4m_141b0f540

// @f4 0x141b0f560
namespace f4m_141b0f560 {
extern uint64_t DAT_145b59860;

// Toggle bit 4 of the flags; returns the old flags.
uint64_t FUN_141b0f560()
{
    uint64_t flags = DAT_145b59860;
    DAT_145b59860 ^= 0x10;
    return flags;
}
}   // namespace f4m_141b0f560

// @f4 0x141b0f580
namespace f4m_141b0f580 {
extern void* DAT_145b59860;

// src: reasoned; 1 when the pointer is the global block or its bit-4 twin. Name unknown.
int FUN_141b0f580(void* block)
{
    return (block == (void*)((unsigned long long)DAT_145b59860 ^ 0x10)) | (block == DAT_145b59860);
}
}   // namespace f4m_141b0f580

// @f4 0x141b0f5b0
namespace f4m_141b0f5b0 {
// Atomically replaces the value when it equals the expected one; returns the previous value.
int64_t FUN_141b0f5b0(volatile int64_t* value, int64_t expected, int64_t replacement)
{
    return _InterlockedCompareExchange64(value, replacement, expected);
}
}   // namespace f4m_141b0f5b0

// @f4 0x141b0f5c0
namespace f4m_141b0f5c0 {
// Atomically replaces the value when it equals the expected one; returns the previous value.
int64_t FUN_141b0f5c0(volatile int64_t* value, int64_t expected, int64_t replacement)
{
    return _InterlockedCompareExchange64(value, replacement, expected);
}
}   // namespace f4m_141b0f5c0

// @f4 0x141b0f5d0
namespace f4m_141b0f5d0 {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void FUN_141b0f5d0(BSTArrayHeapAllocator* block, uint32_t index, uint32_t count, void* const* value)
{
    void** slot = static_cast<void**>(block->data) + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            new (slot) void*(*value);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_141b0f5d0

// @f4 0x141b0f600
namespace f4m_141b0f600 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141b0f600(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b0f600

// @f4 0x141b0f650
namespace f4m_141b0f650 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_141b0f650(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141b0f650

// @f4 0x141b0f6a0
namespace f4m_141b0f6a0 {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MemoryManagement::PMPEvent>*, BSTEventSink<MemoryManagement::PMPEvent>*>: tells whether two items are the same.
struct BSTEventSinkMemoryManagement_PMPEventEqualFunctor {
    bool operator()(const BSTEventSinkMemoryManagement_PMPEvent* a, const BSTEventSinkMemoryManagement_PMPEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMemoryManagement_PMPEventPtrArray& array, BSTEventSinkMemoryManagement_PMPEvent*& key, BSTEventSinkMemoryManagement_PMPEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMemoryManagement_PMPEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141b0f6a0

// @f4 0x141b0f700
namespace f4m_141b0f700 {
struct HeapPointerStorage
{
    void** entries;
    uint32_t capacity;
};

struct PointerArray
{
    HeapPointerStorage storage;
    uint32_t count;

    bool FUN_141b0f700(void* const& value) const;
};

bool PointerArray::FUN_141b0f700(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(storage.entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace f4m_141b0f700

// @f4 0x141b0f760
namespace f4m_141b0f760 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141b0f760: construct the array allocator and base, then return it.
void* FUN_141b0f760(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141b0f760

// @f4 0x141b0f7a0
namespace f4m_141b0f7a0 {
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
struct LockedLists141B0F7A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B0F7A0();
};

// Starts unlocked with empty lists.
LockedLists141B0F7A0::LockedLists141B0F7A0() : flag(false)
{
}
}   // namespace f4m_141b0f7a0

// @f4 0x141b0f820
namespace f4m_141b0f820 {
struct Self141b0f820 {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self141b0f820* FUN_141b0f820(Self141b0f820* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_141b0f820

// @f4 0x141b0f830
namespace f4m_141b0f830 {
// FUN_141b0f830: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_141b0f830 {
    Array_141b0f830()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_141b0f830();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_141b0f830 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_141b0f830 {
    Object_141b0f830* FUN_141b0f830();

    Lock_141b0f830  lock;    // 00
    Array_141b0f830 first;   // 08
    Array_141b0f830 second;  // 20
    Array_141b0f830 third;   // 38
    bool            flag;    // 50
};

Object_141b0f830* Object_141b0f830::FUN_141b0f830()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_141b0f830::Array_141b0f830();
    second.Array_141b0f830::Array_141b0f830();
    third.Array_141b0f830::Array_141b0f830();
    flag = false;
    return this;
}
}   // namespace f4m_141b0f830

// @f4 0x141b0f8a0
namespace f4m_141b0f8a0 {
extern "C" uint32_t FUN_140d0c4f0();
extern "C" void FUN_141b13df0(void* self, uint32_t id, uint32_t flags);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct Cls_141b0f8a0 {
    uint8_t unk00[0x90];
    uint64_t unk90;
    uint32_t unk98;
};

extern "C" Cls_141b0f8a0* FUN_141b0f8a0(Cls_141b0f8a0* self)
{
    uint32_t id = FUN_140d0c4f0();
    FUN_141b13df0(self, id, 0x20000);
    self->unk90 = 0;
    self->unk98 = GetCurrentThreadId();
    return self;
}
}   // namespace f4m_141b0f8a0

// @f4 0x141b0f8e0
namespace f4m_141b0f8e0 {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b0f8e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMemoryManagement_PMPEventPtrArray::FUN_141b0f8e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b0f8e0

// @f4 0x141b0f940
namespace f4m_141b0f940 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_141b0f940(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_141b0f940

// @f4 0x141b0fa50
namespace f4m_141b0fa50 {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkMemoryManagement_PMPEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkMemoryManagement_PMPEventPtrArray::Add(BSTEventSinkMemoryManagement_PMPEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkMemoryManagement_PMPEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkMemoryManagement_PMPEvent**>(data)[index]) BSTEventSinkMemoryManagement_PMPEvent*(item);
    }
    return index;
}
}   // namespace f4m_141b0fa50

// @f4 0x141b0fab0
namespace f4m_141b0fab0 {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMemoryManagement_PMPEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMemoryManagement_PMPEvent*));
}
}   // namespace f4m_141b0fab0

// @f4 0x141b0fb00
namespace f4m_141b0fb00 {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMemoryManagement_PMPEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b0fb00

// @f4 0x141b0fb30
namespace f4m_141b0fb30 {
class Allocator_141b0fb30 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void** pointer);
};

// src: reasoned; frees *pointer through the allocator (slot 5) and clears it. Name unknown.
void FUN_141b0fb30(Allocator_141b0fb30* allocator, void* unused1, void* unused2, void** pointer)
{
    allocator->Slot05(pointer);
    *pointer = 0;
}
}   // namespace f4m_141b0fb30

// @f4 0x141b0fb60
namespace f4m_141b0fb60 {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMemoryManagement_PMPEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMemoryManagement_PMPEvent*));
}
}   // namespace f4m_141b0fb60

// @f4 0x141b0fb90
namespace f4m_141b0fb90 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141b0fb90Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown141b0fb90Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent141b0fb90;
class Unknown141b0fb90;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141b0fb90 {
public:
    virtual ~UnknownSink141b0fb90();
    virtual int ProcessEvent(const UnknownEvent141b0fb90* event, Unknown141b0fb90* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141b0fb90 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141b0fb90*> sinks;
    BSTArray<UnknownSink141b0fb90*> pendingRegisters;
    BSTArray<UnknownSink141b0fb90*> pendingUnregisters;
    int8_t notifying;

    void FUN_141b0fb90(const UnknownEvent141b0fb90* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141b0fb90::FUN_141b0fb90(const UnknownEvent141b0fb90* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_141b0fb90

// @f4 0x141b0ff10
namespace f4m_141b0ff10 {
// src: PC_PDB_2019 0x141b0ff10

extern uint32_t DAT_145b5ae20;
extern uint32_t DAT_145b5ae88;
void FUN_142bfd390();

namespace MemoryManagement {
class PMPEventSource {
public:
    union { volatile uint32_t m_src[2]; volatile uint64_t m_srcQ; };
    BSTArrayHeapAllocator m_allocator1;
    BSTArrayBase m_array1;
    BSTArrayHeapAllocator m_allocator2;
    BSTArrayBase m_array2;
    BSTArrayHeapAllocator m_allocator3;
    BSTArrayBase m_array3;
    uint32_t m_pad;
    uint8_t m_bRegistered;
};
}

using MemoryManagement::PMPEventSource;

extern PMPEventSource DAT_145b5ae30_src;

void FUN_141b10fd0(void* array);
void FUN_141b10d00(void* array);


template <class T> class BSTSingletonImplicit;

template <>
class BSTSingletonImplicit<PMPEventSource>
{
public:
    static PMPEventSource& QInstance();
};

PMPEventSource& BSTSingletonImplicit<PMPEventSource>::QInstance()
{
    uint32_t state = DAT_145b5ae20;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&DAT_145b5ae20, 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            for (;;)
            {
                if (spinCount < 10000)
                {
                    ++spinCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uint32_t observed = DAT_145b5ae20;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((DAT_145b5ae88 & 1) == 0)
    {
        uint32_t flags = DAT_145b5ae88 | 1;
        DAT_145b5ae30_src.m_src[0] = 0;
        void* alloc1 = &DAT_145b5ae30_src.m_allocator1;
        DAT_145b5ae88 = flags;
        DAT_145b5ae30_src.m_src[1] = 0;
        uint64_t source = DAT_145b5ae30_src.m_srcQ;
        (void)source;
        FUN_141b10fd0(&DAT_145b5ae30_src.m_allocator1);
        FUN_141b10d00(&DAT_145b5ae30_src.m_array1);
        FUN_141b10fd0(&DAT_145b5ae30_src.m_allocator2);
        FUN_141b10d00(&DAT_145b5ae30_src.m_array2);
        FUN_141b10fd0(&DAT_145b5ae30_src.m_allocator3);
        FUN_141b10d00(&DAT_145b5ae30_src.m_array3);
        DAT_145b5ae30_src.m_bRegistered = 0;
        atexit(FUN_142bfd390);
    }

    PMPEventSource& result = DAT_145b5ae30_src;
    if (state == 0)
    {
        _mm_mfence();
        DAT_145b5ae20 = 2;
    }
    return result;
}
}   // namespace f4m_141b0ff10

// src/f4staging/f4blk_141960000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x141967050
namespace f4m_141967050 {
// The allocator's interface table: the block-release entry takes the owning
// allocator, the block and its byte count.  src: RTTI
struct AllocatorVtable {
    void* allocate;
    void* deallocate;
    void* allocateCleared;
    void* reallocate;
    void (*freeBlock)(void* owner, void* block, int32_t bytes);
};

// The allocator singleton at 0x14382a4d0; its interface table comes first.  src: RTTI
struct BlockAllocator {
    AllocatorVtable* vtable;
};

extern BlockAllocator DAT_14382a4d0;

// One engine dynamic array: its block, its element count and its capacity
// together with the two high flag bits the allocator records.  src: RTTI
struct ArrayBlock {
    ArrayBlock* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void FUN_141967050(ArrayBlock* list)
{
    ArrayBlock* data = list->data;
    int32_t count = list->size;
    for (int32_t i = count - 1; i >= 0; --i)
    {
        ArrayBlock* block = &data[i];
        int32_t capacityAndFlags = block->capacityAndFlags;
        block->size = 0;
        if (capacityAndFlags >= 0)
        {
            DAT_14382a4d0.vtable->freeBlock(&DAT_14382a4d0, block->data,
                (capacityAndFlags & 0x3fffffff) * 16);
        }
        block->data = 0;
        block->capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
    list->size = 0;
}
}   // namespace f4m_141967050

// @f4 0x1419670f0
namespace f4m_1419670f0 {
class MemoryAllocator_1419670f0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct ItemList_1419670f0 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

struct ListArray_1419670f0 {
    ItemList_1419670f0* data;   
    uint32_t size;              
    uint32_t capacity;          
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_1419670f0* Allocator_1419670f0()
{
    return reinterpret_cast<MemoryAllocator_1419670f0*>(DAT_14382a4d0);
}

void FUN_1419670f0(ListArray_1419670f0* array)
{
    ItemList_1419670f0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_1419670f0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_1419670f0()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    array->size = 0;
}
}   // namespace f4m_1419670f0

// @f4 0x141967190
namespace f4m_141967190 {
class hkMemoryAllocator_141967190
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

extern hkMemoryAllocator_141967190 DAT_14382a4d0;   // container heap allocator

struct Element_141967190
{
    char data[0x28];
};

struct InnerArray_141967190
{
    Element_141967190* data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0C: 0x80000000 = do not deallocate

    void ClearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator_141967190& allocator = DAT_14382a4d0;
            allocator.BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element_141967190));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct OuterArray_141967190
{
    InnerArray_141967190* data;   // 0x00
    int size;                     // 0x08
    int capacityAndFlags;         // 0x0C

    void FUN_141967190();
};

// Deallocates every inner array (last to first) and empties the outer array.
void OuterArray_141967190::FUN_141967190()
{
    InnerArray_141967190* items = data;
    for (__int64 i = size - 1; i >= 0; --i)
        items[i].ClearAndDeallocate();
    size = 0;
}
}   // namespace f4m_141967190

// @f4 0x141967230
namespace f4m_141967230 {
// The allocator's interface table: the block-release entry takes the owning
// allocator, the block and its byte count.  src: RTTI
struct AllocatorVtable {
    void* allocate;
    void* deallocate;
    void* allocateCleared;
    void* reallocate;
    void (*freeBlock)(void* owner, void* block, int32_t bytes);
};

// The allocator singleton at 0x14382a4d0; its interface table comes first.  src: RTTI
struct BlockAllocator {
    AllocatorVtable* vtable;
};

extern BlockAllocator DAT_14382a4d0;

// One engine dynamic array: its block, its element count and its capacity
// together with the two high flag bits the allocator records.  src: RTTI
struct ArrayBlock {
    ArrayBlock* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void FUN_141967230(ArrayBlock* list)
{
    ArrayBlock* data = list->data;
    int32_t count = list->size;
    for (int32_t i = count - 1; i >= 0; --i)
    {
        ArrayBlock* block = &data[i];
        int32_t capacityAndFlags = block->capacityAndFlags;
        block->size = 0;
        if (capacityAndFlags >= 0)
        {
            DAT_14382a4d0.vtable->freeBlock(&DAT_14382a4d0, block->data,
                (capacityAndFlags & 0x3fffffff) * 16);
        }
        block->data = 0;
        block->capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
    list->size = 0;
}
}   // namespace f4m_141967230

// @f4 0x1419672d0
namespace f4m_1419672d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1419672d0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1419672d0

// @f4 0x141967330
namespace f4m_141967330 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_141967330();
};

void BufferStub::FUN_141967330()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141967330

// @f4 0x141967390
namespace f4m_141967390 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_141967390();
};

void BufferStub::FUN_141967390()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141967390

// @f4 0x1419673f0
namespace f4m_1419673f0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_1419673f0();
};

void BufferStub::FUN_1419673f0()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1419673f0

// @f4 0x141967450
namespace f4m_141967450 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char DAT_14382a4d0;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void FUN_141967450();
};

void BufferStub::FUN_141967450()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&DAT_14382a4d0;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141967450

// @f4 0x1419674b0
namespace f4m_1419674b0 {
// Empties an hkArray of 8-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void FUN_1419674b0();

    uint64_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::FUN_1419674b0()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(uint64_t));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace f4m_1419674b0

// @f4 0x141967510
namespace f4m_141967510 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141967510(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141967510

// @f4 0x141967570
namespace f4m_141967570 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator141967570 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item141967570 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray141967570 {
    Item141967570* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_141967570();
};

// hkArray::clearAndDeallocate.
void HavokArray141967570::FUN_141967570()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator141967570*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item141967570)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_141967570

// @f4 0x1419675d0
namespace f4m_1419675d0 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_1419675d0(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_1419675d0

// @f4 0x141967630
namespace f4m_141967630 {
// The heap allocator of Havok containers.
struct ContainerAllocator_141967630
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern ContainerAllocator_141967630 DAT_14382a4d0;

inline ContainerAllocator_141967630& GetAllocator_141967630()
{
    return DAT_14382a4d0;
}

// A Havok-style array of 0x30-byte items: capacityAndFlags is negative when the storage is not owned.
struct Array_141967630
{
    void FUN_141967630();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Empties the array and frees its storage.
void Array_141967630::FUN_141967630()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator_141967630().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 0x20);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141967630

// @f4 0x141967690
namespace f4m_141967690 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141967690(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141967690

// @f4 0x1419676f0
namespace f4m_1419676f0 {
struct _1419676f0_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _1419676f0_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _1419676f0_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_1419676f0_Alloc*)DAT_14382a4d0)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_1419676f0

// @f4 0x141967750
namespace f4m_141967750 {
struct _141967750_Alloc {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void __fastcall Free(void* p, uint32_t bytes) = 0;
};

extern "C" uint8_t DAT_14382a4d0[];

struct _141967750_Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void _141967750_Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((_141967750_Alloc*)DAT_14382a4d0)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x28);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace f4m_141967750

// @f4 0x1419677b0
namespace f4m_1419677b0 {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator1419677b0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char DAT_14382a4d0[];

// A 16-byte element.
struct Item1419677b0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray1419677b0 {
    Item1419677b0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void FUN_1419677b0();
};

// hkArray::clearAndDeallocate.
void HavokArray1419677b0::FUN_1419677b0()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator1419677b0*>(DAT_14382a4d0)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item1419677b0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace f4m_1419677b0

// @f4 0x141967810
namespace f4m_141967810 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* DAT_14382a4d0;

// src: REASONED; Frees owned physics array storage and resets the header.
void FUN_141967810(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        DAT_14382a4d0[4](&DAT_14382a4d0, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace f4m_141967810

// @f4 0x141967870
namespace f4m_141967870 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141967870 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141967870 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141967870 {
    ItemList_141967870* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_141967870* Allocator_141967870()
{
    return reinterpret_cast<MemoryAllocator_141967870*>(DAT_14382a4d0);
}

void FUN_141967870(ListArray_141967870* array)
{
    ItemList_141967870* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141967870& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141967870()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141967870()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141967870

// @f4 0x141967930
namespace f4m_141967930 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141967930 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141967930 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141967930 {
    ItemList_141967930* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_141967930* Allocator_141967930()
{
    return reinterpret_cast<MemoryAllocator_141967930*>(DAT_14382a4d0);
}

void FUN_141967930(ListArray_141967930* array)
{
    ItemList_141967930* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141967930& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141967930()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141967930()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141967930

// @f4 0x1419679f0
namespace f4m_1419679f0 {
class ScrapAllocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Deallocate(void* memory, uint32_t size);
};

extern uint8_t DAT_14382a4d0;

template <class T>
struct ScrapArray {
    void Free() {
        size = 0;
        int32_t current = capacity;
        if (current >= 0) {
            reinterpret_cast<ScrapAllocator*>(&DAT_14382a4d0)->Deallocate(data, (current & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacity = 0x80000000;
    }

    T* data;
    uint32_t size;
    int32_t capacity;
};

struct PathNode {
    uint8_t unk00[0x28];
};

struct PathGroups {
    void FUN_1419679f0();

    ScrapArray<ScrapArray<PathNode> > groups;
};

// Frees every group and then the group list.
void PathGroups::FUN_1419679f0() {
    ScrapArray<PathNode>* items = groups.data;
    for (int32_t i = static_cast<int32_t>(groups.size) - 1; i >= 0; --i) {
        items[i].Free();
    }
    groups.Free();
}
}   // namespace f4m_1419679f0

// @f4 0x141967ab0
namespace f4m_141967ab0 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator_141967ab0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList_141967ab0 {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray_141967ab0 {
    ItemList_141967ab0* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t DAT_14382a4d0[];

static inline MemoryAllocator_141967ab0* Allocator_141967ab0()
{
    return reinterpret_cast<MemoryAllocator_141967ab0*>(DAT_14382a4d0);
}

void FUN_141967ab0(ListArray_141967ab0* array)
{
    ItemList_141967ab0* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList_141967ab0& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator_141967ab0()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator_141967ab0()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace f4m_141967ab0

// @f4 0x141967b70
namespace f4m_141967b70 {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void FUN_141959460(void*);

void FUN_141967b70(Object* apArg1)
{
    FUN_141959460(&apArg1->m460);
}
}   // namespace f4m_141967b70

// @f4 0x141967b80
namespace f4m_141967b80 {
struct Key_141967b80 {
    char unk00[0x10];
    int major;  // 10
    int minor;  // 14
};

// src: reasoned; three-way comparison of two keys (major, then minor). Name unknown.
int FUN_141967b80(const Key_141967b80* a, const Key_141967b80* b)
{
    if (a->major < b->major) {
        return -1;
    }
    if (a->major > b->major) {
        return 1;
    }
    if (a->minor < b->minor) {
        return -1;
    }
    return a->minor > b->minor;
}
}   // namespace f4m_141967b80

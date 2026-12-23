// src/f4staging/f4blk_141d00000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x141d089b0
namespace f4m_141d089b0 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	float f0;
	float f4;
	float f8;
};



unsigned int FUN_141d089b0(Object* apThis, float afArg1, float afArg2, float afArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm48(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm48, v0, 0xc);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f0 = afArg1;
	v1->f4 = afArg2;
	v1->f8 = afArg3;
	}
	}
	return r0;
}
}   // namespace f4m_141d089b0

// @f4 0x141d08a40
namespace f4m_141d08a40 {
// The allocator a scrap array hands to BSTArrayBase.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    uint32_t m_uiUnused00;  // +0x00
    uint32_t m_uiUnused04;  // +0x04
};

// A byte array allocated from the scrap heap.  src: reasoned name
class ScrapByteArray : public BSScrapArrayAllocator
{
public:
    uint8_t* m_pItems;      // +0x08
    uint32_t m_uiCapacity;  // +0x10
    uint32_t m_uiUnused14;  // +0x14
    BSTArrayBase m_base;    // +0x18
};

// Appends one byte and returns its index, or -1 when the array cannot grow.
// src: reasoned name
uint32_t ScrapByteArray_Add(ScrapByteArray* self, uint8_t aValue)
{
    uint32_t capacity = self->m_uiCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(self);
    uint32_t slot = self->m_base.AddUninitialized(allocator, capacity, sizeof(uint8_t));
    if (slot != 0xFFFFFFFF)
    {
        uint8_t* element = &self->m_pItems[slot];
        if (element)
            *element = aValue;
    }
    return slot;
}
}   // namespace f4m_141d08a40

// @f4 0x141d08aa0
namespace f4m_141d08aa0 {
struct Ushort;  // ushort
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<ushort, BSScrapArrayAllocator>
struct UshortArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(UshortArrayScrap& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, 2  /* sizeof(ushort) */);
    }
}
}   // namespace f4m_141d08aa0

// @f4 0x141d08ae0
namespace f4m_141d08ae0 {
uint64_t FUN_141b10f40(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c49db8[];

void FUN_141d08ae0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((value1 + static_cast<uint32_t>(arg2)) <= value2) {
        return;
    }
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c49db8);
    FUN_141b10f40((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, (value1 + static_cast<uint32_t>(arg2)), 12);
    return;
}
}   // namespace f4m_141d08ae0

// @f4 0x141d08be0
namespace f4m_141d08be0 {
// NiColorA
struct NiColorA {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
class ScrapHeap;

// BSTArray<NiColorA, BSScrapArrayAllocator>
struct NiColorAArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const NiColorA& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiColorAArrayScrap::Add(const NiColorA& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiColorA));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiColorA*>(data)[index]) NiColorA(item);
    }
    return index;
}
}   // namespace f4m_141d08be0

// @f4 0x141d08c60
namespace f4m_141d08c60 {
// One element of the array: three 32-bit values, copied one by one.
struct ScrapElement {
    int32_t first;
    int32_t second;
    int32_t third;
};

// The scrap allocator's block: its owner, the element block it grows, and that block's capacity.
// include/ does not model BSScrapArrayAllocator yet.
class BSScrapArrayAllocator {
public:
    void* owner;         // +0x00
    ScrapElement* data;  // +0x08
    uint32_t capacity;   // +0x10
};

// The array itself: allocator first, then the shared element count.
struct ScrapElementArray {
    BSScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x18
};

uint32_t FUN_141d08c60(ScrapElementArray* self, const ScrapElement* source)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, self->allocator.capacity, sizeof(ScrapElement));
    ScrapElement* entry = self->allocator.data + index;
    if (entry) {
        entry->first = source->first;
        entry->second = source->second;
        entry->third = source->third;
    }
    return index;
}
}   // namespace f4m_141d08c60

// @f4 0x141d08cd0
namespace f4m_141d08cd0 {
struct NiColorA;  // NiColorA
class ScrapHeap;

// BSTArray<NiColorA, BSScrapArrayAllocator>
struct NiColorAArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiColorAArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(NiColorA) */);
}
}   // namespace f4m_141d08cd0

// @f4 0x141d08d40
namespace f4m_141d08d40 {
struct Uchar;  // uchar
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<uchar, BSScrapArrayAllocator>
struct UcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void UcharArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 1  /* sizeof(uchar) */);
}
}   // namespace f4m_141d08d40

// @f4 0x141d08d80
namespace f4m_141d08d80 {
struct Uchar;  // uchar
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<uchar, BSScrapArrayAllocator>
struct UcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UcharArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 1  /* sizeof(uchar) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 1  /* sizeof(uchar) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141d08d80

// @f4 0x141d08e10
namespace f4m_141d08e10 {
struct NiPoint3;  // NiPoint3
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool NiPoint3ArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 12  /* sizeof(NiPoint3) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 12  /* sizeof(NiPoint3) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_141d08e10

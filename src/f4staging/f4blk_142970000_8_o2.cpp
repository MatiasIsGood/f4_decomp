// src/f4staging/f4blk_142970000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142978040
namespace f4m_142978040 {
// FUN_142978040: 100 bytes.
// Real name (PC_PDB_2019): BSGeometryListCullingProcess::ResetCollectedGeometryArray
// Declaration: void BSGeometryListCullingProcess::ResetCollectedGeometryArray()
// Decorated: ?ResetCollectedGeometryArray@BSGeometryListCullingProcess@@QEAAXXZ
// Original source file: BSMain/BSGeometryListCullingProcess.cpp
// src: PC_PDB_2019 0x142978040

class NiAVObject;

extern "C" {
    bool FUN_141b10ff0(BSTArrayHeapAllocator* self, unsigned int count, unsigned int itemSize);
    bool FUN_141b11070(BSTArrayHeapAllocator* self, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase {
    void Resize(unsigned int newSize) {
        if (size == newSize || capacity >= newSize) {
            size = newSize;
            return;
        }
        bool ok;
        if (capacity == 0) {
            ok = FUN_141b10ff0(static_cast<Allocator*>(this), newSize, sizeof(T));
        } else {
            ok = FUN_141b11070(static_cast<Allocator*>(this), newSize, size, 0, 0, sizeof(T));
        }
        if (ok) {
            size = newSize;
        }
    }
};

class BSGeometryListCullingProcess {
public:
    char pad0[416];
    BSTArray<NiAVObject*, BSTArrayHeapAllocator> pObjectA;

    // src: PC_PDB_2019 0x142978040
    void ResetCollectedGeometryArray();
};

void BSGeometryListCullingProcess::ResetCollectedGeometryArray()
{
    pObjectA.Resize(500);
}
}   // namespace f4m_142978040

// @f4 0x1429780b0
namespace f4m_1429780b0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1429780b0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1429780b0

// @f4 0x1429781a0
namespace f4m_1429781a0 {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t FUN_1429781a0(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace f4m_1429781a0

// @f4 0x142978200
namespace f4m_142978200 {
struct NiBound;  // NiBound

// BSTArray<NiBound*, BSTArrayHeapAllocator>
struct NiBoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(NiBound* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NiBoundPtrArray::Add(NiBound* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NiBound*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiBound**>(data)[index]) NiBound*(item);
    }
    return index;
}
}   // namespace f4m_142978200

// @f4 0x142978260
namespace f4m_142978260 {
struct FUN_142978260_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a byte to the heap-allocated array and returns its index.
uint32_t FUN_142978260(FUN_142978260_Array* array, const uint8_t* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 1);
    if (index != 0xffffffff) {
        uint8_t* slot = (uint8_t*)array->allocator.data + index;
        if (slot) {
            *slot = *value;
        }
    }
    return index;
}
}   // namespace f4m_142978260

// @f4 0x1429782c0
namespace f4m_1429782c0 {
struct NiBound;  // NiBound

// BSTArray<NiBound*, BSTArrayHeapAllocator>
struct NiBoundPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiBoundPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiBound*));
}
}   // namespace f4m_1429782c0

// @f4 0x142978300
namespace f4m_142978300 {
// BSTArray<bool, BSTArrayHeapAllocator>
struct BoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BoolArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(bool) */);
}
}   // namespace f4m_142978300

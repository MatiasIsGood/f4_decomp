#include "f4_common.h"
#include "BSTArray.h"
struct BSTArrayBase;

// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry_1406fc200
{
    void* value;
};

// BSTArray<PointerEntry_1406fc200, BSTArrayHeapAllocator>
struct PointerEntryArray_1406fc200 : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase*);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray_1406fc200* FUN_1406fc200(PointerEntryArray_1406fc200* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry_1406fc200));
    return array;
}

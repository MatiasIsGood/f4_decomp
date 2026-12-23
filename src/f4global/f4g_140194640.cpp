#include "f4_common.h"
#include "BSTArray.h"
struct BSTArrayBase;
struct IAllocatorFunctor;

// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void* FUN_141b10d00(uint32_t*);
bool FUN_141b10d50(uint32_t*,BSTArrayBase::IAllocatorFunctor*,uint32_t,uint32_t);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_140194640(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((uint32_t*)&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50((uint32_t*)&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}

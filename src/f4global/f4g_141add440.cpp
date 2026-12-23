#include "f4_common.h"
#include "BSTArray.h"
// src: symbol map
struct BSTArrayBase;

struct ArrayPart_141add440
{
    BSTArrayHeapAllocator storage;      
    BSTArrayBase base;                  
};

struct Array_141add440
{
    uint32_t unk00;                     
    ArrayPart_141add440 part;           
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void* FUN_141b10d00(BSTArrayBase*);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t elementSize);

Array_141add440* FUN_141add440(Array_141add440* object, uint32_t capacity)
{
    object->unk00 = 0;
    ArrayPart_141add440* part = &object->part;
    FUN_141b10fd0(&part->storage);
    FUN_141b10d00(&part->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&part->storage);
    FUN_141b10d50(&part->base, &reserve, capacity, sizeof(uint32_t));
    return object;
}

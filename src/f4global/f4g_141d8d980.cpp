#include "f4_common.h"
#include "BSTArray.h"
// src: symbol map
struct BSTArrayBase;
struct IAllocatorFunctor;

struct ScrapAllocator_141d8d980 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

struct Functor_141d8d980 {
    void* vtable;
    ScrapAllocator_141d8d980* allocator;
};

struct LocalState_141d8d980 {
    Functor_141d8d980 functor;
    ScrapAllocator_141d8d980 allocator;
    BSTArrayBase array;
};

extern void* DAT_142c49db8[];
void* FUN_141b10d00(BSTArrayBase*);
bool FUN_141b10d50(BSTArrayBase*,BSTArrayBase::IAllocatorFunctor*,uint32_t,uint32_t);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b114b0(ScrapAllocator_141d8d980* allocator);
void* FUN_141d8f670(void* self, ScrapAllocator_141d8d980* allocator, uint32_t count, uint32_t flags);

void* FUN_141d8d980(void* self, uint32_t count)
{
    uint32_t zero = 0;
    LocalState_141d8d980 state;

    state.allocator.unk00 = zero;
    state.allocator.unk08 = zero;
    state.allocator.unk10 = zero;

    FUN_141b10d00(&state.array);

    state.functor.vtable = DAT_142c49db8;
    state.functor.allocator = &state.allocator;

    state.array.size = zero;

    FUN_141b10d50(&state.array, (BSTArrayBase::IAllocatorFunctor*)&state.functor, zero + 0x20, zero + 0x10);

    void* result = FUN_141d8f670(self, &state.allocator, count, zero);

    if (state.allocator.unk08 != zero) {
        FUN_141b114b0(&state.allocator);
        state.array.size = zero;
    }

    FUN_141b10fc0(&state.array);

    return result;
}

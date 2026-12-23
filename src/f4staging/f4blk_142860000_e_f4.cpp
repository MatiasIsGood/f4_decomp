// src/f4staging/f4blk_142860000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14286e580
namespace f4m_14286e580 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern __declspec(thread) void* DAT_146a8d558;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline void* operator new(size_t size, MemoryManager& manager)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&manager, &DAT_1438cce00);
    }
    return manager.Allocate(size, 0, false);
}

// Sets this thread's allocation context for its lifetime and puts the previous one back afterwards.
struct Unknown14286e580ContextScope {
    Unknown14286e580ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown14286e580ContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14286e580Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown14286e580Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray on the heap allocator whose items are itemSize bytes.
template <uint32_t itemSize>
struct Unknown14286e580Array {
    void Reserve(uint32_t count)
    {
        Unknown14286e580Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10f40(&base, functor, allocator.capacity, count, itemSize);
        functor.vtable = DAT_142c496c8;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The two arrays every list keeps, of 16-byte and of 12-byte items.
struct Unknown14286e580Lists {
    Unknown14286e580Array<0x10> unk00;
    Unknown14286e580Array<0xc> unk18;
};

// An entry of the three-entry table.
struct Unknown14286e580Entry {
    Unknown14286e580Lists lists;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

class Unknown14286e580Object;

Unknown14286e580Object* FUN_141b50290(void* memory, void* unk08, void* unk10, uint32_t unk18, uint32_t unk20, uint32_t unk28, bool unk30, void* unk38, bool unk40) throw();

extern Unknown14286e580Object* DAT_1467326f0;
extern uint8_t DAT_1467326f8;
extern uint8_t DAT_146732700;
extern uint8_t DAT_1438c9a00;
extern Unknown14286e580Lists DAT_1438c9a70;
extern Unknown14286e580Entry DAT_1467327a0[3];

// The size of the object created first.
static const size_t kUnknown14286e580ObjectSize = 8;
// The number of items each list reserves up front.
static const uint32_t kUnknown14286e580Reserve = 0x1000;

// Creates the shared object, publishes this thread's table and reserves room in every list.
void FUN_14286e580()
{
    Unknown14286e580ContextScope context(0x1e);
    void* memory = operator new(kUnknown14286e580ObjectSize, DAT_1438cc980);
    if (memory) {
        DAT_1467326f0 = FUN_141b50290(memory, &DAT_1467326f8, nullptr, 3, 3, 1, false, &DAT_146732700, false);
    } else {
        DAT_1467326f0 = nullptr;
    }
    DAT_146a8d558 = &DAT_1438c9a00;
    DAT_1438c9a70.unk00.Reserve(kUnknown14286e580Reserve);
    DAT_1438c9a70.unk18.Reserve(kUnknown14286e580Reserve);
    for (uint32_t i = 0; i < 3; ++i) {
        DAT_1467327a0[i].lists.unk00.Reserve(kUnknown14286e580Reserve);
        DAT_1467327a0[i].lists.unk18.Reserve(kUnknown14286e580Reserve);
    }
}
}   // namespace f4m_14286e580

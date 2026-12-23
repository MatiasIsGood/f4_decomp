// src/f4staging/f4blk_1401c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1401c80e0
namespace f4m_1401c80e0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BGSObjectInstance {
public:
    // src: PC_PDB_2019
    BGSObjectInstance(const BGSObjectInstance& other);

    uint64_t unk00;
    uint64_t unk08;
};

// src: PC_PDB_2019 0x1401c80e0
template <>
uint32_t BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::Add(const BGSObjectInstance& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSObjectInstance));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSObjectInstance*>(data) + index) BGSObjectInstance(value);
    }
    return index;
}
}   // namespace f4m_1401c80e0

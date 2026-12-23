// src/f4staging/f4blk_1401a0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1401ae910
namespace f4m_1401ae910 {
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
    template <class A1, class A2, class A3>
    uint32_t Add(A1 first, A2 second, A3 third);
};

class ExtraDataList;
class TESBoundObject;

// src: PC_PDB_2019
class BGSInventoryItem {
public:
    // src: PC_PDB_2019
    BGSInventoryItem(TESBoundObject*, ExtraDataList*, unsigned int);

    uint64_t unk00;
    uint64_t unk08;
};

// src: PC_PDB_2019 0x1401ae910
template <>
template <>
uint32_t BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Add<TESBoundObject*, ExtraDataList*, unsigned int>(TESBoundObject* first, ExtraDataList* second, unsigned int third)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSInventoryItem));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSInventoryItem*>(data) + index) BGSInventoryItem(first, second, third);
    }
    return index;
}
}   // namespace f4m_1401ae910

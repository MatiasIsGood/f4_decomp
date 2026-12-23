// src/f4staging/f4blk_1424a0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1424a3370
namespace f4m_1424a3370 {
// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c543e0[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<112 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSVirtualPathingNode {
public:
    // src: PC_PDB_2019
    BSVirtualPathingNode(const BSVirtualPathingNode& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: PC_PDB_2019 0x1424a3370
template <>
uint32_t BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112 >>::Add(const BSVirtualPathingNode& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c543e0;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSVirtualPathingNode));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSVirtualPathingNode*>(GetData()) + index) BSVirtualPathingNode(value);
    }
    return index;
}
}   // namespace f4m_1424a3370

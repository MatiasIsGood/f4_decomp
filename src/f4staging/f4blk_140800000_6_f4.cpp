// src/f4staging/f4blk_140800000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x140806170
namespace f4m_140806170 {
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

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32 >> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c62ea8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32 >>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocator<32 >* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString(const BSFixedString& other);

    uint64_t unk00;
};

// src: PC_PDB_2019 0x140806170
template <>
uint32_t BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<32 >>::Add(const BSFixedString& value)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = DAT_142c62ea8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(GetData()) + index) BSFixedString(value);
    }
    return index;
}
}   // namespace f4m_140806170

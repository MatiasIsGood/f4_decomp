// src/f4staging/f4blk_1402a0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1402a0a70
namespace f4m_1402a0a70 {
// Appends a copy of an entry to a scrap-heap array and returns its index.

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x14029f6b0
    BSTArray(const BSTArray& other);
};

// One entry of the array: a key, a list of ids and a flag.
struct Unknown1402a0a70Entry {
    uint64_t key;
    BSTArray<uint32_t, BSScrapArrayAllocator> ids;
    bool flag;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1402a0a70Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class Unknown1402a0a70Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(const Unknown1402a0a70Entry& value);
};

uint32_t Unknown1402a0a70Array::push_back(const Unknown1402a0a70Entry& value)
{
    Unknown1402a0a70Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown1402a0a70Entry));
    functor.vtable = DAT_142c496c8;
    if (index != 0xFFFFFFFF) {
        new (static_cast<Unknown1402a0a70Entry*>(data) + index) Unknown1402a0a70Entry(value);
    }
    return index;
}
}   // namespace f4m_1402a0a70

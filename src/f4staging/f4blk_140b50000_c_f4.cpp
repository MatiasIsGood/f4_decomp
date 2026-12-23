// src/f4staging/f4blk_140b50000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b5ca50
namespace f4m_140b5ca50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// The empty string.
extern const char DAT_142c4bb83[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b5ca50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A heap string: its text, length and capacity.  src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>
class Unknown140b5ca50String {
public:
    Unknown140b5ca50String(const Unknown140b5ca50String& other) : text(nullptr), length(0), capacity(0)
    {
        FUN_140044040(other.c_str(), 0);
    }

    const char* c_str() const { return text ? text : DAT_142c4bb83; }

    bool FUN_140044040(const char* string, uint64_t maxLength);

    char* text;
    uint16_t length;
    uint16_t capacity;
};

// A BSTArray of strings on the heap allocator.
class Unknown140b5ca50Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a copy of value and returns its index.
    // src: PC_PDB_2019 0x140b5ca50 (BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::Add)
    uint32_t FUN_140b5ca50(const Unknown140b5ca50String& value);
};

uint32_t Unknown140b5ca50Array::FUN_140b5ca50(const Unknown140b5ca50String& value)
{
    Unknown140b5ca50Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown140b5ca50String));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown140b5ca50String*>(data) + index) Unknown140b5ca50String(value);
    }
    return index;
}
}   // namespace f4m_140b5ca50

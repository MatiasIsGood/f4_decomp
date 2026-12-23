// src/f4staging/f4blk_140f30000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f36f80
namespace f4m_140f36f80 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d47ad8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >, its vtable set by hand.
struct Unknown140f36f80Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// One movement controller description: two names and two values.  src: PC_PDB_2019 0x140f36f80
struct Unknown140f36f80Description {
    Unknown140f36f80Description(Unknown140f36f80Description&& other)
        : first(other.first), second(other.second), value(other.value), extra(other.extra)
    {
    }

    BSFixedString first;
    BSFixedString second;
    uint64_t value;
    uint32_t extra;
};

// A BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >.
// src: PC_PDB_2019 0x140f36f80
class Unknown140f36f80Array {
public:
    Unknown140f36f80Description* GetData()
    {
        Unknown140f36f80Description* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<Unknown140f36f80Description*>(&local);
        } else {
            pData = static_cast<Unknown140f36f80Description*>(heap);
        }
        return pData;
    }

    // Adds amValue at the end; returns its index.  src: PC_PDB_2019 0x140f36f80
    uint32_t FUN_140f36f80(Unknown140f36f80Description&& amValue);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[256];
    };
    BSTArrayBase base;
};

uint32_t Unknown140f36f80Array::FUN_140f36f80(Unknown140f36f80Description&& amValue)
{
    Unknown140f36f80Functor functor;
    functor.vtable = DAT_142d47ad8;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(Unknown140f36f80Description));
    functor.vtable = DAT_142c496c8;
    new (GetData() + index) Unknown140f36f80Description(static_cast<Unknown140f36f80Description&&>(amValue));
    return index;
}
}   // namespace f4m_140f36f80

// src/f4staging/f4blk_140020000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14002cec0
namespace f4m_14002cec0 {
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

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown14002cec0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown14002cec0Functor& functor, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown14002cec0Iterator {
public:
    explicit Unknown14002cec0Iterator(const BSFixedString* item) : item(item) {}
    const BSFixedString& operator*() const { return *item; }
    Unknown14002cec0Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown14002cec0Iterator& other) const { return item != other.item; }

    const BSFixedString* item;
};

// A BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x14002cec0
class Unknown14002cec0Array {
public:
    BSFixedString* GetData()
    {
        BSFixedString* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<BSFixedString*>(&local);
        } else {
            pData = static_cast<BSFixedString*>(heap);
        }
        return pData;
    }
    const BSFixedString* GetData() const
    {
        const BSFixedString* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<const BSFixedString*>(&local);
        } else {
            pData = static_cast<const BSFixedString*>(heap);
        }
        return pData;
    }

    Unknown14002cec0Iterator begin() const
    {
        const BSFixedString* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown14002cec0Iterator(first);
    }
    Unknown14002cec0Iterator end() const
    {
        const BSFixedString* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown14002cec0Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown14002cec0Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(BSFixedString));
    }

    void Add(const BSFixedString& item)
    {
        Unknown14002cec0Functor functor;
        functor.vtable = DAT_142c4b9d0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(BSFixedString));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (GetData() + index) BSFixedString(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x14002cec0
    Unknown14002cec0Array* FUN_14002cec0(const Unknown14002cec0Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

Unknown14002cec0Array* Unknown14002cec0Array::FUN_14002cec0(const Unknown14002cec0Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (Unknown14002cec0Iterator it = aCopy.begin(), last = aCopy.end(); it != last; ++it) {
        Add(*it);
    }
    return this;
}
}   // namespace f4m_14002cec0

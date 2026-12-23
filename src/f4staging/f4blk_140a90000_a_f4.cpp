// src/f4staging/f4blk_140a90000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a9a300
namespace f4m_140a9a300 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142d18d38[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >, its vtable set by hand.
struct Unknown140a9a300Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown140a9a300Functor& functor, uint32_t count, uint32_t itemSize);

// An item shown in an inventory list.  src: f4decomp_symbols.json (InventoryItemDisplayData copy constructor)
class InventoryItemDisplayData {
public:
    InventoryItemDisplayData(const InventoryItemDisplayData& aCopy);

    void* unk00;
    void* unk08;
    void* unk10;
};

// A BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >.  src: PC_PDB_2019 0x140a9a300
class Unknown140a9a300Array {
public:
    InventoryItemDisplayData* Data() const
    {
        InventoryItemDisplayData* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<InventoryItemDisplayData*>(const_cast<uint8_t*>(local));
        } else {
            pData = static_cast<InventoryItemDisplayData*>(heap);
        }
        return pData;
    }
    const InventoryItemDisplayData* begin() const
    {
        const InventoryItemDisplayData* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    const InventoryItemDisplayData* end() const
    {
        const InventoryItemDisplayData* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return last;
    }

    void InitialReserve(uint32_t count)
    {
        Unknown140a9a300Functor functor;
        functor.vtable = DAT_142d18d38;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, sizeof(InventoryItemDisplayData));
    }

    void Add(const InventoryItemDisplayData& item)
    {
        Unknown140a9a300Functor functor;
        functor.vtable = DAT_142d18d38;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(InventoryItemDisplayData));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) InventoryItemDisplayData(item);
        }
    }

    // Builds the array as a copy of another.
    Unknown140a9a300Array* FUN_140a9a300(const Unknown140a9a300Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[120];
    };
    BSTArrayBase base;
};

Unknown140a9a300Array* Unknown140a9a300Array::FUN_140a9a300(const Unknown140a9a300Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    FUN_141b10d00(&base);
    InitialReserve(aCopy.base.size);
    for (const InventoryItemDisplayData* it = aCopy.begin(), *last = aCopy.end(); it != last; ++it) {
        Add(*it);
    }
    return this;
}
}   // namespace f4m_140a9a300

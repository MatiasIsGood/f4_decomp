// src/f4staging/f4blk_141cd0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141cdc6c0
namespace f4m_141cdc6c0 {
uint32_t FUN_141cdc6c0(uint16_t value)
{
    if (value > 1) {
        return value - 1;
    }
    return 0;
}
}   // namespace f4m_141cdc6c0

// @f4 0x141cdc6e0
namespace f4m_141cdc6e0 {
extern uint8_t DAT_142c4a948;

struct Entry_141cdc6e0 {
    uint32_t first;
    uint16_t unk04;
    uint16_t third;
    uint16_t fourth;
    uint16_t fifth;
};

struct Array_141cdc6e0 {
    Entry_141cdc6e0* data;
    uint32_t capacity;
    uint32_t unk0c;
    BSTArrayBase base;
};

struct Functor_141cdc6e0 {
    void* vptr;
    BSTArrayHeapAllocator* allocator;
};

extern "C" uint32_t FUN_141b10d80(BSTArrayBase* array, void* functor, uint32_t capacity, uint32_t elementSize);
extern "C" uint32_t FUN_141b12d20(uint32_t difference, uint32_t total);
extern "C" uint16_t FUN_141cdc6c0(uint16_t value);
extern "C" void FUN_141cdc6e0(Array_141cdc6e0* array, uint32_t index, uint16_t arg3, uint16_t arg4,
                              uint16_t arg5, uint16_t arg6);

void FUN_141cdc6e0(Array_141cdc6e0* array, uint32_t index, uint16_t arg3, uint16_t arg4,
                   uint16_t arg5, uint16_t arg6)
{
    Functor_141cdc6e0 functor;
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(array);
    functor.vptr = &DAT_142c4a948;
    uint32_t newIndex = FUN_141b10d80(&array->base, &functor, array->capacity, 12);

    if (newIndex != (uint32_t)-1) {
        Entry_141cdc6e0* fresh = array->data + newIndex;
        if (fresh) {
            fresh->first = (uint32_t)-1;
            *(uint64_t*)&fresh->unk04 = 0;
        }
    }

    Entry_141cdc6e0* entry = array->data + newIndex;
    uint32_t difference = arg3 > arg4 ? (uint32_t)(arg3 - arg4) : 0;
    uint32_t high = (uint32_t)arg4 + 1;
    uint32_t total = (uint32_t)arg3 + high;
    uint16_t n = (uint16_t)FUN_141b12d20(difference, total);
    entry->fourth = n;
    entry->third = arg5;
    entry->fifth = arg6;
    entry->first = index;
    int count = n;

    if (count > 0) {
        ++arg6;
        uint16_t next = FUN_141cdc6c0(arg5);
        arg5 = next;
        arg4 >>= 1;
        arg3 >>= 1;
        uint16_t i = 0;
        do {
            FUN_141cdc6e0(array, newIndex, arg3, arg4, arg5, arg6);
            ++i;
        } while (i < count);
    }
}
}   // namespace f4m_141cdc6e0

// @f4 0x141cdca70
namespace f4m_141cdca70 {
struct Item;

// Manager singleton with an item registry at 0x200.
struct ItemManager
{
    uint8_t header[0x200];
    uint8_t registry[0x8];  // 0x200
};

extern ItemManager* DAT_1458d0800;

void FUN_14010d0b0(void* registry, Item* item, uint32_t id);

// Visitor: registers each present item under the visitor's id; never stops the walk.
bool FUN_141cdca70(const uint32_t* id, Item* const* itemSlot)
{
    Item* item = *itemSlot;
    if (item)
        FUN_14010d0b0(DAT_1458d0800->registry, item, *id);
    return false;
}
}   // namespace f4m_141cdca70

// @f4 0x141cdcb00
namespace f4m_141cdcb00 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_141cdcb00(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_141cdcb00

// @f4 0x141cdcb20
namespace f4m_141cdcb20 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141cdcb20(void* item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_141cdcb20

// @f4 0x141cdcb90
namespace f4m_141cdcb90 {
namespace BSProceduralGeometry {
namespace Lightning {
namespace Instance {
struct BranchInfo
{
    uint32_t uiStart;
    uint32_t uiEnd;
    float fWidth;
};
}
}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x141cdcb90
template <>
template <>
bool BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>::CopyTo<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>(BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BSProceduralGeometry::Lightning::Instance::BranchInfo)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141cdcb90

// @f4 0x141cdcf20
namespace f4m_141cdcf20 {
// BSProceduralGeometry::Lightning::Instance::BranchInfo
struct BSProceduralGeometry_Lightning_Instance_BranchInfo {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BSProceduralGeometry_Lightning_Instance_BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSProceduralGeometry_Lightning_Instance_BranchInfo& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSProceduralGeometry_Lightning_Instance_BranchInfoArray::Add(const BSProceduralGeometry_Lightning_Instance_BranchInfo& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSProceduralGeometry_Lightning_Instance_BranchInfo));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSProceduralGeometry_Lightning_Instance_BranchInfo*>(data)[index]) BSProceduralGeometry_Lightning_Instance_BranchInfo(item);
    }
    return index;
}
}   // namespace f4m_141cdcf20

// @f4 0x141cdcfa0
namespace f4m_141cdcfa0 {
// BSProceduralGeometry::Lightning::Instance::BranchInfo  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BranchInfo {
    BranchInfo() : parent(-1), first(0), count(0) {}

    int32_t parent;  // src: reasoned (-1: none)
    uint32_t first;  // src: reasoned (0)
    uint32_t count;  // src: reasoned (0)
};

// BSTArray<BSProceduralGeometry::Lightning::Instance::BranchInfo, BSTArrayHeapAllocator>
struct BranchInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BranchInfoArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BranchInfo));
    if (index != (uint32_t)-1) {
        new (&static_cast<BranchInfo*>(data)[index]) BranchInfo;
    }
    return index;
}
}   // namespace f4m_141cdcfa0

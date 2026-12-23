// src/f4staging/f4blk_1406a0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>

// @f4 0x1406ae9e0
namespace f4m_1406ae9e0 {
struct TargetStruct
{
    uint8_t unk00[0x24];
    uint32_t unk24;
    float unk28;
};

extern "C" bool FUN_1406ae9e0(TargetStruct* self, TargetStruct* other)
{
    if (self->unk24 == other->unk24)
    {
        return (other->unk28 < self->unk28);
    }

    return (self->unk24 > other->unk24);
}
}   // namespace f4m_1406ae9e0

// @f4 0x1406aea10
namespace f4m_1406aea10 {
struct TargetStruct
{
    uint8_t unk00[0x24];
    uint32_t unk24;
    float unk28;
};

extern "C" bool FUN_1406aea10(TargetStruct* self, TargetStruct* other)
{
    if (self->unk24 == other->unk24)
    {
        return (other->unk28 <= self->unk28);
    }

    return (self->unk24 >= other->unk24);
}
}   // namespace f4m_1406aea10

// @f4 0x1406aee30
namespace f4m_1406aee30 {
// One entry of a package data object list.  src: PC_PDB_2019
class ObjectListItem;

// The engine's dynamic array of items: the allocator block, then the element count.  src: modding community
template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;  // 0x00 data, 0x08 capacity
    BSTArrayBase base;    // 0x10 size
};

// The interface every package data item implements.  src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData();
};

// The AI target a package data item is bound to.  src: RTTI
class IAITarget : public IPackageData
{
};

// Package data carrying a name whose two low bits hold flags.  src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    unsigned __int64 NameAndFlags;  // 0x08
};

// The AI target package data as the interface cast lays it out.  src: PC_PDB_2019
struct NamedPackageDataView
{
    void* vfptr;                    // 0x00
    void* unk08;                    // 0x08
    unsigned __int64 NameAndFlags;  // 0x10
};

// A list of package data objects.  src: PC_PDB_2019
class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget>
{
public:
    void* pOwner;                                           // 0x10
    BSTArray<ObjectListItem, BSTArrayHeapAllocator> Array;   // 0x18
    float fRadius;                                          // 0x30

    virtual bool Compare(IPackageData const* apCompare) const;
};

// The list as the interface cast lays it out.  src: PC_PDB_2019
struct ObjectListView
{
    void* vfptr;                                            // 0x00
    void* unk08;                                            // 0x08
    unsigned __int64 NameAndFlags;                          // 0x10
    void* pOwner;                                           // 0x18
    BSTArray<ObjectListItem, BSTArrayHeapAllocator> Array;   // 0x20
    float fRadius;                                          // 0x38
};

template <class T, class A1, class A2>
bool CompareArrays(const BSTArray<T, A1>& left, const BSTArray<T, A2>& right);

// src: PC_PDB_2019 0x1406aee30
bool BGSPackageDataObjectList::Compare(IPackageData const* apCompare) const
{
    const BGSNamedPackageData<IAITarget>* pNamed =
        dynamic_cast<const BGSNamedPackageData<IAITarget>*>(apCompare);
    const NamedPackageDataView* pNamedData = (const NamedPackageDataView*)pNamed;

    bool differs = pNamed == 0
        || ((pNamedData->NameAndFlags ^ NameAndFlags) & ~(unsigned __int64)3) != 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (!differs)
    {
        const ObjectListView* pOther =
            (const ObjectListView*)dynamic_cast<const BGSPackageDataObjectList*>(apCompare);
        if (pOther == 0 || fRadius != pOther->fRadius
            || !CompareArrays<ObjectListItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(Array, pOther->Array))
            return true;
        return false;
    }
    return differs;
}
}   // namespace f4m_1406aee30

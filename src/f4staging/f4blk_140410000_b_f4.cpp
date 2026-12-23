// src/f4staging/f4blk_140410000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14041b680
namespace f4m_14041b680 {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class CompletelyRemoveWornFunctor;

struct UnequipEachFunctor
{
    CompletelyRemoveWornFunctor& unequipFunctor;
};

class BGSInventoryItem
{
public:
    template <class T>
    void Unequip(T& arFunctor);

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void FUN_14041b680(const UnequipEachFunctor& arFunctor) const;

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x14041b680 (BGSInventoryList::ForEach<lambda>; placeholder name)
void BGSInventoryList::FUN_14041b680(const UnequipEachFunctor& arFunctor) const
{
    BSAutoReadLock lock(RWLock);
    for (BGSInventoryItem& item : *this)
        item.Unequip(arFunctor.unequipFunctor);
}
}   // namespace f4m_14041b680

// @f4 0x14041b710
namespace f4m_14041b710 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESBoundObject;

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14041b710Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14041b710Functor {
    const void* const* vtable;
    Unknown14041b710Allocator* allocator;
};

// A BSScrapArray of objects.
struct Unknown14041b710Array {
    void Add(TESBoundObject* object)
    {
        Unknown14041b710Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        TESBoundObject** slot = static_cast<TESBoundObject**>(allocator.data) + index;
        if (slot) {
            *slot = object;
        }
    }

    Unknown14041b710Allocator allocator;
    BSTArrayBase base;
};

enum EXTRA_DATA_TYPE {
};

// An object and its stacks.  src: PC_PDB_2019 0x1401a5eb0
class BGSInventoryItem {
public:
    BGSInventoryItem(BGSInventoryItem& arItem);
    ~BGSInventoryItem();
    bool HasExtra(EXTRA_DATA_TYPE aeType) const;

    TESBoundObject* pObject;
    void* pStackData;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// Collects the object of every item that carries extra data 0x8e.
struct Unknown14041b710Visit {
    void operator()(BGSInventoryItem item) const
    {
        if (item.HasExtra(static_cast<EXTRA_DATA_TYPE>(0x8e))) {
            objects.Add(item.pObject);
        }
    }

    Unknown14041b710Array& objects;
};

// A BSTArray of inventory items.  src: PC_PDB_2019 (BSTArray<BGSInventoryItem,BSTArrayHeapAllocator> layout)
class Unknown14041b710ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSContainer::ForEachResult FUN_14041b710(const Unknown14041b710Visit& functor) const;
};

// Visits every item of the array.  src: PC_PDB_2019 0x14041b710
BSContainer::ForEachResult Unknown14041b710ItemArray::FUN_14041b710(const Unknown14041b710Visit& functor) const
{
    BGSInventoryItem* last = nullptr;
    BGSInventoryItem* first = nullptr;
    if (size) {
        first = static_cast<BGSInventoryItem*>(data);
        last = first + size;
    }
    for (BGSInventoryItem* item = first; item != last; ++item) {
        functor(*item);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_14041b710

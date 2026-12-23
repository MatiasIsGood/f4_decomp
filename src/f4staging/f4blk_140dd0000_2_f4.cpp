// src/f4staging/f4blk_140dd0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140dd2c20
namespace f4m_140dd2c20 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESBoundObject : public TESForm {};

// Instance data of an object, reference counted at 0x08.  src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    uint32_t refCount;
};

// An object and its instance data.  src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = pInstanceData;
        if (data && !_InterlockedDecrement(reinterpret_cast<long*>(&data->refCount))) {
            delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140dd2c20Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140dd2c20Functor {
    const void* const* vtable;
    Unknown140dd2c20Allocator* allocator;
};

// A BSScrapArray of object instances.
struct Unknown140dd2c20Instances {
    void Add(const BGSObjectInstance& instance)
    {
        Unknown140dd2c20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BGSObjectInstance));
        functor.vtable = DAT_142c496c8;
        new (static_cast<BGSObjectInstance*>(allocator.data) + index) BGSObjectInstance(instance);
    }

    Unknown140dd2c20Allocator allocator;
    BSTArrayBase base;
};

bool HasIndexedStackActivity(const void* apItem, uint32_t auiIndex);

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    uint32_t GetEquippedStackID() const;
    TBO_InstanceData* GetInstanceData(uint32_t auiStackID) const;

    TESBoundObject* pObject;
    void* pStackData;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// What the visit captures: the array collecting the instances.
struct Unknown140dd2c20Visit {
    Unknown140dd2c20Instances*& instances;
};

// A position in the array.
class Unknown140dd2c20Iterator {
public:
    explicit Unknown140dd2c20Iterator(const BGSInventoryItem* item) : item(item) {}
    const BGSInventoryItem& operator*() const { return *item; }
    Unknown140dd2c20Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown140dd2c20Iterator& other) const { return item != other.item; }

    const BGSInventoryItem* item;
};

// A BSTArray<BGSInventoryItem>.  src: PC_PDB_2019 (BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>)
class Unknown140dd2c20Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140dd2c20Iterator begin() const
    {
        const BGSInventoryItem* first = nullptr;
        if (size) {
            first = static_cast<const BGSInventoryItem*>(data);
        }
        return Unknown140dd2c20Iterator(first);
    }
    Unknown140dd2c20Iterator end() const
    {
        const BGSInventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BGSInventoryItem*>(data) + size;
        }
        return Unknown140dd2c20Iterator(last);
    }

    BSContainer::ForEachResult FUN_140dd2c20(const Unknown140dd2c20Visit& functor) const;
};


// Collects an instance of every item with stack activity.  src: PC_PDB_2019 0x140dd2c20
BSContainer::ForEachResult Unknown140dd2c20Array::FUN_140dd2c20(const Unknown140dd2c20Visit& functor) const
{
    for (auto& item : *this) {
        if (HasIndexedStackActivity(&item, 0)) {
            Unknown140dd2c20Instances*& instances = functor.instances;
            TESBoundObject* object = item.pObject;
            instances->Add(BGSObjectInstance(object, item.GetInstanceData(item.GetEquippedStackID())));
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140dd2c20

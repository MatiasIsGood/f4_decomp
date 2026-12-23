// src/f4staging/f4blk_140410000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14041eae0
namespace f4m_14041eae0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESBoundObject;

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14041eae0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14041eae0Functor {
    const void* const* vtable;
    Unknown14041eae0Allocator* allocator;
};

// A BSScrapArray of objects.
struct Unknown14041eae0Array {
    void Add(TESBoundObject* object)
    {
        Unknown14041eae0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        new (static_cast<TESBoundObject**>(allocator.data) + index) TESBoundObject*(object);
    }

    Unknown14041eae0Allocator allocator;
    BSTArrayBase base;
};

// The data shared by a stack of items.  src: PC_PDB_2019 (BGSInventoryItem::Stack layout)
struct Unknown14041eae0Stack {
    void* vtable;
    uint32_t refCount;
    void* next;
    void* extra;
    uint32_t count;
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
    Unknown14041eae0Stack* pStackData;
};

// One entry of a container.  src: PC_PDB_2019 (ContainerObject layout)
class ContainerObject {
public:
    int i_count;
    TESBoundObject* pObj;
    void* pItemExtra;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// Adds the item's object to the array when the item carries extra data 0x8e.
inline void Collect(Unknown14041eae0Array*& objects, BGSInventoryItem copy)
{
    if (copy.HasExtra(static_cast<EXTRA_DATA_TYPE>(0x8e))) {
        objects->Add(copy.pObject);
    }
}

// What the visit captures: the item to fill and the array collecting the objects.
struct Unknown14041eae0Visit {
    BGSInventoryItem& item;
    Unknown14041eae0Array*& objects;


};

// The objects of a container.  src: PC_PDB_2019 (TESContainer layout)
class TESContainer {
public:
    BSContainer::ForEachResult FUN_14041eae0(const Unknown14041eae0Visit& arFunc);

    void* vtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visits every container entry: fills the item with the entry's object and count (at least 1) and collects the
// objects whose copied item carries extra data 0x8e.  src: PC_PDB_2019 0x14041eae0
BSContainer::ForEachResult TESContainer::FUN_14041eae0(const Unknown14041eae0Visit& arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            uint32_t count = object->i_count;
            BGSInventoryItem& item = arFunc.item;
            item.pObject = object->pObj;
            if (item.pStackData) {
                if (count < 1) {
                    count = 1;
                }
                item.pStackData->count = count;
            }
            Collect(arFunc.objects, arFunc.item);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_14041eae0

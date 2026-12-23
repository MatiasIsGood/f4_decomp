// src/f4staging/f4blk_141290000_1_f4_mbsfixedstring-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>

// @f4 0x141291210
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141291210 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

template<class T>
static inline void Append(BSTArray<T,BSTArrayHeapAllocator>& array, const T& item) {
    unsigned index;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array);
        index = array.AddUninitialized(functor, array.capacity, sizeof(T));
    }
    T* slot = index == ~0u ? 0 : static_cast<T*>(array.data) + index;
    if (slot)
        new (slot) T(item);
}

class BGSMaterialSwap {
public:
    struct Entry {
        BSFixedString material;
        float colorRemapIndex;
    };
};

namespace nsInventory3DManager {
class NewInventoryMenuItemMaterialSwapMaterialLoadTask {
public:
    char loadTaskState[0xb8];
    BSTArray<BSFixedString,BSTArrayHeapAllocator> MaterialsToLoadA;
};
}

// The callback reads its captured load task and appends the replacement material.
struct CollectMaterial {
    nsInventory3DManager::NewInventoryMenuItemMaterialSwapMaterialLoadTask* task;
    void operator()(const BSFixedString&, const BGSMaterialSwap::Entry& entry) const {
        Append(task->MaterialsToLoadA, entry.material);
    }
};

struct BSTScatterTableDefaultKVStorage;
template<class Key> struct BSTScatterTableDefaultHashPolicy;
template<class Entry> struct BSTScatterTableHeapAllocator;
template<class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template<class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K,V,S> Entry;
};

template<class Traits>
class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    unsigned policy, capacity, freeCount, freeOffset;
    Entry* sentinel;
    char allocatorState[8];
    Entry* pTable;

    struct Iterator {
        Entry* current;
        Entry* end;
        Iterator() : current(0), end(0) {}
        static bool AtOccupiedOrEnd(Entry* current, Entry* end) {
            return current >= end || current->pNext;
        }
        void Begin(Entry* first, Entry* last) {
            current = first;
            end = last;
            while (!AtOccupiedOrEnd(current, end))
                ++current;
        }
        void operator++() {
            do {
                ++current;
            } while (current < end && !current->pNext);
        }
    };
public:
    template<class F> void ForEachImpl(const F& aFunctor) const;
};

typedef BSTScatterTableEntry<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage> MaterialEntry;
typedef BSTScatterTableTraits<BSFixedString,BGSMaterialSwap::Entry,BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableHeapAllocator<MaterialEntry>,8> MaterialTraits;
// The callback takes the captured load task by address and reads each entry's replacement material.
// src: PC_PDB_2019 0x141291210
template<> template<>
void BSTScatterTableBase<MaterialTraits>::ForEachImpl<CollectMaterial>(const CollectMaterial& aFunctor) const {
    Iterator it;
    if (pTable)
        it.Begin(pTable, pTable + capacity);
    Entry* last = pTable ? pTable + capacity : 0;
    for (; it.current != last; ++it)
        aFunctor(it.current->key, it.current->value);
}
}   // namespace f4m_141291210
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

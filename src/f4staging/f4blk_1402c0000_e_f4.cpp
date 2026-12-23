// src/f4staging/f4blk_1402c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>

// @f4 0x1402ce060
namespace f4m_1402ce060 {
// Resolves the form IDs a compound sound definition was loaded with into the sound descriptor forms they name.

class TESForm;
class BGSSoundDescriptorForm;

// src: PC_PDB_2019
struct BSTSetKeyValuePolicy;

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy;

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry {
    Key key;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator;

// src: PC_PDB_2019
template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> Entry;
};

// The marker that ends every chain of a scatter table.
extern const uint64_t DAT_1436e0a20;

// Walks the used slots of a scatter table.
template <class Entry>
struct BSTScatterTableIterator {
    BSTScatterTableIterator(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }
    Entry* operator->() const { return current; }

    Entry* current;
    Entry* end;
};

// The storage shared by the engine's hash tables.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::Entry Entry;
    typedef BSTScatterTableIterator<Entry> Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    void Swap(BSTScatterTableBase& other)
    {
        std::swap(capacity, other.capacity);
        std::swap(free, other.free);
        std::swap(lastFree, other.lastFree);
        std::swap(sentinel, other.sentinel);
        std::swap(entries, other.entries);    }

protected:
    BSTScatterTableBase() : capacity(0), free(0), lastFree(0), sentinel(&DAT_1436e0a20), entries(0) {}
    ~BSTScatterTableBase();

public:
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    const void* sentinel;
    uint64_t allocator;
    Entry* entries;
};

// A hash set.  src: PC_PDB_2019
template <class T>
class BSTSet
    : public BSTScatterTableBase<BSTScatterTableTraits<T, T, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<T>,
                                                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy> >, 8> > {
};

typedef BSTSet<BGSSoundDescriptorForm*> SoundDescriptorSet;

// src: PC_PDB_2019
class BGSSoundDescriptor {
public:
    virtual ~BGSSoundDescriptor();
    virtual void InitItem(TESForm* form);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: PC_PDB_2019
class BGSCompoundSoundDef : public BGSSoundDescriptor {
public:
    virtual void InitItem(TESForm* form);

    SoundDescriptorSet descriptors;
};

enum ForEachResult_1402ce060 {
    kStop = 0,
    kContinue = 1
};

// Collects the descriptor forms named by the loaded form IDs of `form`'s file.  src: reasoned name
struct DescriptorResolver_1402ce060 {
    explicit DescriptorResolver_1402ce060(TESForm* form) : form(form) {}

    TESForm* form;
    uint64_t unk08;
    SoundDescriptorSet resolved;
};

ForEachResult_1402ce060 FUN_1402ce700(DescriptorResolver_1402ce060* resolver, BGSSoundDescriptorForm* formID);

// src: PC_PDB_2019 0x1402ce060
void BGSCompoundSoundDef::InitItem(TESForm* form)
{
    BGSSoundDescriptor::InitItem(form);
    DescriptorResolver_1402ce060 resolver(form);
    SoundDescriptorSet::Iterator it = descriptors.begin();
    SoundDescriptorSet::Entry* last = descriptors.end();
    ForEachResult_1402ce060 result = kContinue;
    for (; it != last && result == kContinue; ++it) {
        result = FUN_1402ce700(&resolver, it->key);
    }
    descriptors.Swap(resolver.resolved);
}
}   // namespace f4m_1402ce060

// src/f4staging/f4blk_140ce0000_1_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x140ce10f0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140ce10f0 {
#define BSTARRAY_SPECIAL_MEMBERS

class BGSFormChanges {
public:
    unsigned int changeFlags;
    struct Buffer {
        void* data;
    } buffer;
};

extern "C" unsigned int FUN_140d0b0b0(const BGSFormChanges::Buffer* buffer);

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    BSTTuple(const First& first, const Second& second)
        : first(first), second(second) {}

    BSTTuple(const BSTTuple& other)
        : first(other.first), second(other.second) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& item) {
        const unsigned int capacity = this->capacity;
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = AddUninitialized(allocator, capacity, sizeof(T));
        }
        if (index != static_cast<unsigned int>(-1))
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::entry_type Entry;

    unsigned char tableState[4];
    unsigned int capacity;
    unsigned char kernelState[0x11];
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            private Traits::allocator_type {
    typedef typename BSTScatterTableKernel<Traits>::Entry Entry;

    Entry* entries;

    struct iterator {
        const Entry* current;
        const Entry* limit;

        iterator(const Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(const Entry* last) : current(last), limit(last) {}

        const Entry& operator*() const { return *current; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() const {
        return iterator(entries, this->capacity);
    }

    iterator end() const {
        return iterator(entries ? entries + this->capacity : 0);
    }

protected:
    template <class Functor>
    void ForEachImpl(Functor& aFunctor) const;
};

typedef BSTScatterTableEntry<unsigned int, BGSFormChanges,
                             BSTScatterTableDefaultKVStorage> FormChangesEntry;
typedef BSTScatterTableTraits<unsigned int, BGSFormChanges,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<FormChangesEntry>, 8> FormChangesTraits;
typedef BSTTuple<unsigned int, unsigned int> ChangedForm;

struct GatherChangedFormsFunctor {
    BSScrapArray<ChangedForm> FormArray;

    void operator()(const FormChangesEntry& entry) {
        const unsigned int formID = entry.key;
        const unsigned int size = FUN_140d0b0b0(&entry.value.buffer);
        FormArray.Add(ChangedForm(formID, size));
    }
};

// src: PC_PDB_2019 0x140ce10f0
template <>
template <>
void BSTScatterTableBase<FormChangesTraits>::ForEachImpl<GatherChangedFormsFunctor>(
    GatherChangedFormsFunctor& aFunctor) const {
    for (const auto& entry : *this)
        aFunctor(entry);
}
}   // namespace f4m_140ce10f0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

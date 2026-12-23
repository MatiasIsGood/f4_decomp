// src/f4staging/f4blk_1405c0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <string.h>
#include <new>

// @f4 0x1405c9620
namespace f4m_1405c9620 {
// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    uint32_t QSize() const { return size; }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Empties the array, keeping its block.
    void clear()
    {
        if (Allocator::data)
            size = 0;
    }

    // Removes elements from the index on, moving the ones after them down.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
            clear();
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes the element and returns an iterator to the element now in its place.
    iterator RemoveAt(const iterator& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};

class BGSHeadPart;

// src: PC_PDB_2019 (ArrayEqualFunctor<T, Key>: an element equals the key)
template <class T, class Key>
struct ArrayEqualFunctor
{
    bool operator()(const T& arItem, const Key& arKey) const { return arItem == arKey; }
};

// Removes every element the functor finds equal to the key; returns how many were removed.
// src: PC_PDB_2019 0x1405c9620
template <class T, class Functor, class Allocator, class Key>
unsigned int RemoveAllEqual(BSTArray<T, Allocator>& arArray, const Key& arKey, const Functor& arFunctor)
{
    const unsigned int uiOldSize = arArray.QSize();
    typename BSTArray<T, Allocator>::iterator it = arArray.begin();
    while (it != arArray.end())
    {
        if (arFunctor(*it, arKey))
            it = arArray.RemoveAt(it);
        else
            ++it;
    }
    return uiOldSize - arArray.QSize();
}

template unsigned int RemoveAllEqual<BGSHeadPart*, ArrayEqualFunctor<BGSHeadPart*, BGSHeadPart*>, BSScrapArrayAllocator, BGSHeadPart*>(
    BSTArray<BGSHeadPart*, BSScrapArrayAllocator>&, BGSHeadPart* const&, const ArrayEqualFunctor<BGSHeadPart*, BGSHeadPart*>&);
}   // namespace f4m_1405c9620

// @f4 0x1405c9bc0
namespace f4m_1405c9bc0 {
struct MorphXform_1405c9bc0 { uint32_t v[9]; };
extern "C" void FUN_1402a2c30(MorphXform_1405c9bc0* dst, const MorphXform_1405c9bc0* src);
struct ScatterEntry_1405c9bc0;
struct ScatterTable_1405c9bc0;

extern "C" {
void FUN_1405cef50(ScatterEntry_1405c9bc0* dst, ScatterEntry_1405c9bc0* next, const uint32_t* key, const MorphXform_1405c9bc0* value);
}
extern ScatterEntry_1405c9bc0* FUN_1405cff80(ScatterTable_1405c9bc0* table, ScatterEntry_1405c9bc0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterEntry_1405c9bc0 {
    uint32_t key;
    MorphXform_1405c9bc0 value;
    ScatterEntry_1405c9bc0* next;

    __forceinline ScatterEntry_1405c9bc0(ScatterEntry_1405c9bc0* nextEntry, const uint32_t& newKey, const MorphXform_1405c9bc0& newValue) {
        key = newKey; for (int i = 0; i < 9; ++i) value.v[i] = newValue.v[i]; next = nextEntry;
    }
};

struct ScatterTable_1405c9bc0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1405c9bc0* sentinel;

    bool SetAt(ScatterEntry_1405c9bc0* entries, uint32_t hash, const uint32_t* key, const MorphXform_1405c9bc0* value);
};

// src: PC_PDB_2019 0x1405c9bc0
bool ScatterTable_1405c9bc0::SetAt(ScatterEntry_1405c9bc0* entries, uint32_t hash, const uint32_t* key, const MorphXform_1405c9bc0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1405c9bc0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1405c9bc0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1405c9bc0* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_1402a2c30(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1405c9bc0* freeEntry = FUN_1405cff80(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1405c9bc0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1405cef50(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1405c9bc0), entry, sizeof(ScatterEntry_1405c9bc0));
                        home->next = freeEntry;
                        FUN_1405cef50(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1405c9bc0

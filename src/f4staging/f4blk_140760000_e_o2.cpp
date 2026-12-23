// src/f4staging/f4blk_140760000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x14076e170
namespace f4m_14076e170 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14076e170(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14076e170

// @f4 0x14076e1c0
namespace f4m_14076e1c0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_14076e1c0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14076e1c0

// @f4 0x14076e210
namespace f4m_14076e210 {
// A cell lookup key: world-space id and cell key.  // src: PDB 1.10.155
struct PathingCellInfo {
    uint32_t worldSpaceId;
    uint32_t cellId;
};

// A pathing cell carries its world-space id and cell key after a fixed prefix.  // src: PDB 1.10.155
struct PathingCell {
    char pad[0x10];
    uint32_t worldSpaceId;
    uint32_t cellId;
};

struct PathingCellEntry {
    uint64_t key;
    PathingCell* cell;
};

struct PathingCellArray {
    PathingCellEntry* entries;
    char pad[0x8];
    uint32_t size;
};

// Finds the pathing cell whose world-space id and cell key match.  // src: PDB 1.10.155
uint32_t FUN_14076e210(const PathingCellArray* arArray, const PathingCellInfo* arValue, uint32_t aiStartIndex)
{
    uint32_t iSize = arArray->size;
    int result = -1;
    if (aiStartIndex < iSize)
    {
        do
        {
            if (result != -1)
                break;
            PathingCell* cell = arArray->entries[aiStartIndex].cell;
            if (cell->worldSpaceId == arValue->worldSpaceId)
            {
                if (cell->cellId == arValue->cellId)
                    result = aiStartIndex;
            }
            ++aiStartIndex;
        } while (aiStartIndex < iSize);
    }
    return result;
}
}   // namespace f4m_14076e210

// @f4 0x14076e270
namespace f4m_14076e270 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock14076e270 {
    void* items[32];
    PointerBlock14076e270* next;
};

struct SegmentIterator14076e270 {
    void** current;
    PointerBlock14076e270* block;

    SegmentIterator14076e270(void** position, PointerBlock14076e270* owner) : current(position), block(owner) {}
    SegmentIterator14076e270(const SegmentIterator14076e270& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray14076e270 {
    void* unk00;
    PointerBlock14076e270* readBlock;
    void* unk10;
    PointerBlock14076e270* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock14076e270* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator14076e270 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator14076e270(Normalize(writeCursor), 0)
                                         : SegmentIterator14076e270(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_14076e270(SegmentedPointerArray14076e270* array, void* const* value)
{
    int index = 0;
    SegmentIterator14076e270 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock14076e270* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_14076e270

// @f4 0x14076e340
namespace f4m_14076e340 {
int32_t FUN_14076e340(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_14076e340

// @f4 0x14076e390
namespace f4m_14076e390 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14076e390(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14076e390

// @f4 0x14076e3f0
namespace f4m_14076e3f0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_14076e3f0(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_14076e3f0

// @f4 0x14076e440
namespace f4m_14076e440 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_14076e440(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14076e440

// @f4 0x14076e490
namespace f4m_14076e490 {
// src: modding community (Buffout 4 PDB)
class BSNavmeshInfo;

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
template <>
class BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSNavmeshInfo*, ArrayQuickSortFunctor<BSNavmeshInfo*>, BSScrapArrayAllocator, BSNavmeshInfo*>(BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>& array, BSNavmeshInfo*& key, ArrayQuickSortFunctor<BSNavmeshInfo*>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSNavmeshInfo*& item = static_cast<BSNavmeshInfo**>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_14076e490

// @f4 0x14076e510
namespace f4m_14076e510 {
class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x14076e510
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class BSNavmeshInfo;
typedef const BSNavmeshInfo* SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSScrapArrayAllocator, SearchKey>(
    const BSTArray<SearchKey, BSScrapArrayAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace f4m_14076e510

// src/f4staging/f4blk_140030000_2_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x140032230
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140032230 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

struct MatchCollection;
struct MatchInput {
    uint8_t pad[0x50];
};

bool FUN_0(const MatchCollection* apColl, const MatchInput* apInput);

struct FilterItem {
    uint8_t pad00[0x18];
    uint8_t flags;
};

class FilterItemProvider {
public:
    virtual ~FilterItemProvider();
    virtual void v08();
    virtual void GetItems(void* apOutArray, bool aFlag);
};

struct SmallItemArray {
    uint8_t pad00[0x08];
    uint32_t capacity;
    uint32_t pad0C;
    union {
        FilterItem** pHeap;
        FilterItem* aLocal[1];
    };
    uint32_t size;

    FilterItem* const* Data() const {
        return (capacity & 0x80000000U) ? aLocal : pHeap;
    }
};

struct BucketEntry {
    SmallItemArray requiredItems;
    MatchInput matchInput;
};

struct Bucket {
    BucketEntry* entriesData;
    uint32_t entriesCap;
    uint32_t pad0C;
    uint32_t entriesSize;
    uint32_t pad14;
    uint32_t* indexData;
    uint32_t indexCap;
    uint32_t pad24;
    uint32_t indexSize;
    uint32_t pad2C;
};

struct BucketTable {
    Bucket buckets[1];
};

template <typename T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ScrapArray(uint32_t aReserve) {
        if (aReserve) {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            InitialReserve(functor, aReserve, sizeof(T));
        }
    }

    ~ScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }

    struct Iterator {
        T* p;
        Iterator(T* aP) : p(aP) {}
        ~Iterator() {}
        bool operator!=(const Iterator& aOther) const { return p != aOther.p; }
        T& operator*() const { return *p; }
        Iterator& operator++() { ++p; return *this; }
    };

    __forceinline Iterator Begin() {
        T* p = static_cast<T*>(data);
        return Iterator((size == 0) ? 0 : p);
    }

    __forceinline Iterator End() {
        if (size == 0) {
            return Iterator(0);
        }
        return Iterator(static_cast<T*>(data) + size);
    }

    __forceinline Iterator RemoveFast(Iterator aIt) {
        T* buf = static_cast<T*>(data);
        uint32_t idx = static_cast<uint32_t>(aIt.p - buf);
        uint32_t rem = size - idx - 1;
        uint32_t moveCount = (rem < 1U) ? rem : 1U;
        MoveItems(buf, idx, size - moveCount, moveCount, sizeof(T));
        --size;
        return Iterator((size == 0) ? 0 : (static_cast<T*>(data) + idx));
    }

    __forceinline int32_t Find(const T& aVal) const {
        int32_t foundIdx = -1;
        uint32_t k = 0;
        if (size != 0) {
            T* p = static_cast<T*>(data);
            for (; k < size && foundIdx == -1; ++k, ++p) {
                if (*p == aVal) {
                    foundIdx = static_cast<int32_t>(k);
                }
            }
        }
        return foundIdx;
    }
};

bool FUN_140032230(
    const BucketTable* apTable,
    const uint32_t* apIndex,
    FilterItemProvider* apProvider,
    const MatchCollection* apMatchColl,
    bool aFlag)
{
    bool found = false;
    ScrapArray<FilterItem*> items(32);
    apProvider->GetItems(&items, false);

    ScrapArray<FilterItem*>::Iterator it = items.Begin();
    while (!found && it != items.End()) {
        if (static_cast<uint8_t>(~(*it)->flags) & 1) {
            it = items.RemoveFast(it);
        } else {
            ++it;
        }
    }

    uint32_t bucketIdx = ((*apIndex) << 1) | static_cast<uint32_t>(aFlag);
    const Bucket& bucket = apTable->buckets[bucketIdx];

    uint32_t startIdx = (items.size < bucket.indexSize) ? bucket.indexData[items.size] : 0;
    for (uint32_t i = startIdx; i < bucket.entriesSize && !found; ++i) {
        const BucketEntry& entry = bucket.entriesData[i];
        bool match = (items.size >= entry.requiredItems.size);
        uint32_t j = 0;
        if (entry.requiredItems.size != 0) {
            size_t off = 0;
            for (; j < entry.requiredItems.size && match; ++j, off += sizeof(FilterItem*)) {
                match = (items.Find(*reinterpret_cast<FilterItem* const*>(reinterpret_cast<const char*>(entry.requiredItems.Data()) + off)) != -1);
            }
        }
        if (match && FUN_0(apMatchColl, &entry.matchInput)) {
            found = true;
        } else {
            found = false;
        }
    }

    return found;
}
}   // namespace f4m_140032230
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

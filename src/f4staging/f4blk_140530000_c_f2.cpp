// src/f4staging/f4blk_140530000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14053c950
namespace f4m_14053c950 {
class ScrapHeap;
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned handle;
};
template <class T, class Handle>
class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

namespace TupleUtils {
    template <class K, class V>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<K, V>& value, const BSTTuple<K, V>& pivot) const {
            return value.first > pivot.first;
        }
    };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<float, ReferenceHandle > ReferenceEntry;
typedef TupleUtils::FirstObjectSortingFunctor<float, ReferenceHandle > ReferenceOrder;
static_assert(sizeof(ReferenceEntry) == sizeof(uint64_t), "Reference entry swap size");

template <>
// src: PC_PDB_2019 0x14053c950
unsigned ArrayPartitionRecursive(BSTArray<ReferenceEntry, BSScrapArrayAllocator>& arArray,
                                 const ReferenceOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ReferenceEntry& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last) {
            ReferenceEntry& lower = arArray[left];
            ReferenceEntry& upper = arArray[last];
            uint64_t temp;
            memcpy(&temp, &lower, sizeof(lower));
            memcpy(&lower, &upper, sizeof(lower));
            memcpy(&upper, &temp, sizeof(upper));
        }
    }
    ReferenceEntry& first = arArray[aiLowIndex];
    ReferenceEntry& end = arArray[last];
    uint64_t temp;
    memcpy(&temp, &first, sizeof(first));
    memcpy(&first, &end, sizeof(first));
    memcpy(&end, &temp, sizeof(end));
    return last;
}
}   // namespace f4m_14053c950

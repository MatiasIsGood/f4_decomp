// src/f4staging/f4blk_141610000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x141612d80
namespace f4m_141612d80 {
class ScrapHeap;
class BSFixedString {
    const char* data;
};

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

extern void FUN_141b11260(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<float, BSFixedString> StringEntry;
typedef TupleUtils::FirstObjectSortingFunctor<float, BSFixedString> StringOrder;

template <>
// src: PC_PDB_2019 0x141612d80
unsigned ArrayPartitionRecursive(BSTArray<StringEntry, BSScrapArrayAllocator>& arArray,
                                 const StringOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const StringEntry& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(StringEntry)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            FUN_141b11260(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    FUN_141b11260(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace f4m_141612d80

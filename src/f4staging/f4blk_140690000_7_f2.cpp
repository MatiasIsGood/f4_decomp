// src/f4staging/f4blk_140690000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <utility>

// @f4 0x1406972e0
namespace f4m_1406972e0 {
class BSTreeNode {
public:
    char fadeNode[0x1c0];
    float sortDistance;
};

class DoSortTrees {
public:
    int operator()(const BSTreeNode* tree, const BSTreeNode* pivot) const {
        const float difference = tree->sortDistance - pivot->sortDistance;
        if (difference < 0.0f)
            return -1;
        if (difference > 0.0f)
            return 1;
        return 0;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<T, Allocator>&, const Order&, unsigned, unsigned);

template <>
// src: PC_PDB_2019 0x1406972e0
unsigned ArrayPartitionRecursive(BSTArray<BSTreeNode*, BSTArrayHeapAllocator>& arArray,
                                 const DoSortTrees& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    BSTreeNode* const& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            std::swap(arArray[left], arArray[last]);
    }
    std::swap(arArray[aiLowIndex], arArray[last]);
    return last;
}
}   // namespace f4m_1406972e0

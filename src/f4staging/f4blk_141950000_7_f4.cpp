// src/f4staging/f4blk_141950000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419579c0
namespace f4m_1419579c0 {
namespace hkcdDynamicTree
{
struct DynamicStoragePtr;

template <class Storage>
struct Tree
{
    struct Node;
    struct NodeContext;
    typedef Node* Slot;
};
}

struct TrianglePairCollector;

template <class Element>
class hkLocalArray : public hkArray<Element>
{
public:
    explicit hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<Element>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

private:
    Element* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
template <int Capacity, class Slot>
struct Dynamic : hkLocalArray<Slot>
{
    explicit Dynamic(int depth = 0)
        : hkLocalArray<Slot>(hkMath::max2(depth, Capacity))
    {
    }

    __forceinline ~Dynamic() {}
};
}

template <template <int, class> class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <class TreeA, class TreeB>
    struct SlotPair
    {
        typename TreeA::Slot m_first;
        typename TreeB::Slot m_second;
    };

    template <class Collector>
    struct AllPairsWrapper
    {
        Collector& m_collector;
    };

    template <class TreeA, class TreeB, class StackType, class Query>
    static void binary(bool selfQuery, const TreeA& first, const TreeB& second, StackType& stack, Query& query,
                       const typename TreeA::NodeContext* firstContext, const typename TreeB::NodeContext* secondContext);

    template <class TreeA, class TreeB, class Collector>
    static void allPairs(const TreeA& first, const TreeB& second, Collector& collector);
};

// src: PC_PDB_2019 0x1419579c0
template <template <int, class> class Stack, int Capacity, int Flags>
template <class TreeA, class TreeB, class Collector>
void hkcdTreeQueries<Stack, Capacity, Flags>::allPairs(const TreeA& first, const TreeB& second, Collector& collector)
{
    AllPairsWrapper<Collector> wrapper = {collector};
    Stack<Capacity, SlotPair<TreeA, TreeB> > stack;
    binary(false, first, second, stack, wrapper, 0, 0);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> Tree;

template void Queries::allPairs<Tree, Tree, TrianglePairCollector>(
    const Tree&, const Tree&, TrianglePairCollector&);
}   // namespace f4m_1419579c0

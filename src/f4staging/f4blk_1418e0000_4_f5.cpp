// src/f4staging/f4blk_1418e0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x1418e48f0
namespace f4m_1418e48f0 {
namespace hkStackTracer
{
    struct CallTreeNode
    {
        unsigned char data[1];
    };

    struct CallTreeArrayBase
    {
        CallTreeNode* m_data;
        int m_size;
        int m_capacityAndFlags;
    };

    struct CallTree
    {
        CallTreeArrayBase m_nodes;
        hkMemoryAllocator* m_allocator;
        int m_rootNode;
        int m_firstFreeNode;

        void swap(CallTree& rhs);
    };
}

// The capacity-and-flags word for an array that now owns a buffer of the given capacity: an empty one must not
// deallocate.
static int FUN_1418e4ed0(int iCapacity)
{
    return iCapacity ? iCapacity : int(0x80000000);
}

namespace hkAlgorithm
{
    // Exchanges two values.
    template <typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

// src: PC_PDB_2019 0x1418e48f0
void hkStackTracer::CallTree::swap(hkStackTracer::CallTree& rhs)
{
    CallTreeNode* lhsData = m_nodes.m_data;
    int lhsSize = m_nodes.m_size;
    int lhsCapacity = m_nodes.m_capacityAndFlags & 0x3fffffff;
    int rhsSize = rhs.m_nodes.m_size;
    int rhsCapacity = rhs.m_nodes.m_capacityAndFlags & 0x3fffffff;

    int newLhsCapacity = FUN_1418e4ed0(rhsCapacity);
    CallTreeArrayBase& kNodes = m_nodes;
    kNodes.m_data = rhs.m_nodes.m_data;
    kNodes.m_capacityAndFlags = newLhsCapacity;
    kNodes.m_size = rhsSize;
    rhs.m_nodes.m_data = lhsData;
    rhs.m_nodes.m_size = lhsSize;

    int newRhsCapacity = FUN_1418e4ed0(lhsCapacity);
    rhs.m_nodes.m_capacityAndFlags = newRhsCapacity;

    hkAlgorithm::swap(m_rootNode, rhs.m_rootNode);
    hkAlgorithm::swap(m_firstFreeNode, rhs.m_firstFreeNode);
    hkAlgorithm::swap(m_allocator, rhs.m_allocator);
}
}   // namespace f4m_1418e48f0

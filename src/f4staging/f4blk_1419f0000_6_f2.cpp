// src/f4staging/f4blk_1419f0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419f6630
namespace f4m_1419f6630 {
struct hkgpEdge
{
    char pad00[0x40];
    uint64_t m_sortKey;             // 0x40
};

namespace hkgpCgoInternal
{
    struct EdgeInfo
    {
        hkgpEdge* m_edge;           // 0x00
        int m_id;                   // 0x08
        char pad0c[0x20 - 0x0c];
        float m_cost;               // 0x20
    };
}

template <class K, class V, class I, int N>
class hkSortedTree;

template <>
class hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>
{
public:
    typedef hkgpCgoInternal::EdgeInfo* Key;

    struct Node
    {
        Key m_key;                  // 0x00
        int m_children[2];          // 0x08
        int m_parent;               // 0x10
        int pad14;
    };

    void insertNode(int nodeIndex);

    static int compareKeys(hkgpCgoInternal::EdgeInfo* a, hkgpCgoInternal::EdgeInfo* b)
    {
        if (a == b)
            return 0;
        if (a->m_cost < b->m_cost)
            return -1;
        if (a->m_cost > b->m_cost)
            return 1;
        if (a->m_id < b->m_id)
            return -1;
        if (a->m_id > b->m_id)
            return 1;
        uint64_t ka = a->m_edge->m_sortKey;
        uint64_t kb = b->m_edge->m_sortKey;
        if (ka < kb)
            return -1;
        return ka > kb;
    }

    Node* m_nodes;                  // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
    int pad10;
    int m_root;                     // 0x14
};

// src: PC_PDB_2019 0x1419f6630
void hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16>::insertNode(int nodeIndex)
{
    Node* nodes = m_nodes;
    Node& newNode = nodes[nodeIndex];
    if (m_root != 0)
    {
        Key key = newNode.m_key;
        int cur = m_root;
        int side;
        Node* node;
        for (;;)
        {
            node = &nodes[cur];
            int c = compareKeys(key, node->m_key);
            side = c >= 0;
            int child = node->m_children[side];
            if (child == 0)
                break;
            cur = child;
        }
        node->m_children[side] = nodeIndex;
        newNode.m_parent = cur;
        newNode.m_children[0] = 0;
        newNode.m_children[1] = 0;
    }
    else
    {
        m_root = nodeIndex;
        newNode.m_children[1] = 0;
        newNode.m_parent = 0;
        newNode.m_children[0] = 0;
    }
}
}   // namespace f4m_1419f6630

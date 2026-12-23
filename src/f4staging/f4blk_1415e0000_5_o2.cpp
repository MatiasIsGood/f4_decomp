// src/f4staging/f4blk_1415e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415e5f90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415e5f90 {
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getHeight: height of the subtree under root (the
// deepest leaf's depth relative to root), found by a stackless left-to-right leaf walk with a depth collector.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 64-byte pointer-indexed node: AABB, parent, two children (a leaf has no first
    // child and keeps its data in the second).
    struct NodePtr
    {
        hkAabb m_aabb;
        hkUint64 m_parent;

        hkUint64 m_children[2];
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef NodePtr Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return (hkUint32)this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Number of ancestors of a node.
        __forceinline int getDepth(Index i) const
        {
            int depth = 0;
            for (Index p = i; getParent(p); p = getParent(p))
            {
                ++depth;
            }
            return depth;
        }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        __forceinline void collectLeavesWithCollector(Index node, COLLECTOR& collector) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    const Index parent = node;
                    node = getChild(parent, 0);
                    while (node)
                    {
                        if (!isInternal(node))
                        {
                            collector.append(*this, node);
                        }
                        const Index next = nextLeftNode(parent, node);
                        node = next;
                    }
                }
                else
                {
                    collector.append(*this, node);
                }
            }
        }

        // Private stand-in for the leaf collector of getHeight: tracks the deepest leaf below a base depth.
        struct HeightCollector
        {
            __forceinline void append(const Tree& tree, Index leaf)
            {
                const int height = tree.getDepth(leaf) - m_baseDepth;
                m_height = hkMath::max2(m_height, height);
            }

            int m_baseDepth;
            int m_height;
        };

        int getHeight(Index root) const;
    };
};

// src: PC_PDB_2019 0x1415e5f90
template <>
int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getHeight(Index node) const
{
    HeightCollector collector;
    collector.m_height = 0;
    if (node)
    {
        collector.m_baseDepth = getDepth(node);
        collectLeavesWithCollector(node, collector);
    }
    return collector.m_height;
}
}   // namespace f4m_1415e5f90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

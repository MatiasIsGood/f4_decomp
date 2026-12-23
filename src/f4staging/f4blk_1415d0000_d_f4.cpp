// src/f4staging/f4blk_1415d0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415dd840
namespace f4m_1415dd840 {
// src: Havok hkcdDynamicTree (names, layouts and inlined helpers from the game's PDB records)

namespace hkcdDynamicTree {

template<class T0> struct Tree;
template<class T0> struct CodecRaw;
template<class T0> struct DefaultDynamicStorage;
template<int V0, class T1, class T2> struct DynamicStorage;

// Node with a 64-bit index codec: bounding box, parent index and two child indices.
template<> struct CodecRaw<unsigned __int64>
{
    void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
    void setAabb(const hkAabb& aabb) { m_aabb.m_min = aabb.m_min; m_aabb.m_max = aabb.m_max; }
    unsigned __int64 getChild(int i) const { return m_children[i]; }
    void setChild(int i, unsigned __int64 child) { m_children[i] = child; }
    unsigned __int64 getParent() const { return m_parent; }
    void setParent(unsigned __int64 parent) { m_parent = parent; }
    unsigned int isInternal() const { return (unsigned int)getChild(0); }

    hkAabb m_aabb;                     // 0x00
    unsigned __int64 m_parent;         // 0x20
    unsigned __int64 m_children[2];    // 0x28
};

struct CodecRawUlong : public CodecRaw<unsigned __int64>
{
};

struct AnisotropicMetric
{
};

template<> struct DynamicStorage<0, AnisotropicMetric, CodecRawUlong> : public AnisotropicMetric
{
    hkResult reserveNodes(int numAdditionalNodes);

    // Free nodes form a list threaded through the first word of each node.
    __forceinline unsigned __int64 allocateNode()
    {
        if (!m_firstFree) reserveNodes(1);
        unsigned __int64 newNode = m_firstFree;
        m_firstFree = *reinterpret_cast<unsigned __int64*>(&m_nodes[(int)newNode]);
        return newNode;
    }

    __forceinline void releaseNode(unsigned __int64 i)
    {
        *reinterpret_cast<unsigned __int64*>(&m_nodes[(int)i]) = m_firstFree;
        m_firstFree = i;
    }

    hkArray<CodecRawUlong, hkContainerHeapAllocator> m_nodes;   // 0x00
    unsigned __int64 m_firstFree;                               // 0x10
};

template<> struct DefaultDynamicStorage<CodecRawUlong> : public DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{
};

struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
{
};

template<> struct Tree<DynamicStoragePtr> : public DynamicStoragePtr
{
    void attachBranch(const Tree<DynamicStoragePtr>& branch, unsigned __int64 leaf);

    CodecRawUlong* getNode(unsigned __int64 i) { return m_nodes.begin() + i; }
    const CodecRawUlong* getNode(unsigned __int64 i) const { return m_nodes.begin() + i; }

    int internalIndex(unsigned __int64 parent, unsigned __int64 child) const { return getNode(parent)->getChild(1) == child; }

    __forceinline unsigned __int64 nextRightNode(unsigned __int64 root, unsigned __int64 node) const
    {
        unsigned __int64 parent = getNode(node)->getParent();
        unsigned __int64 rightNode = node;
        while (parent != root && internalIndex(parent, rightNode))
        {
            rightNode = parent;
            parent = getNode(parent)->getParent();
        }
        unsigned __int64 next = parent ? getNode(parent)->getChild(1) : rightNode;
        if (parent == root && next == rightNode) return 0;
        return next;
    }

    __forceinline unsigned __int64 nextLeftNode(unsigned __int64 root, unsigned __int64 node) const
    {
        if (node)
        {
            if (getNode(node)->isInternal()) return getNode(node)->getChild(0);
            return nextRightNode(root, node);
        }
        return 0;
    }

    __forceinline void collectNodes(unsigned __int64 parent, hkArray<unsigned __int64, hkContainerHeapAllocator>& nodes) const
    {
        if (parent)
        {
            nodes.pushBack(parent);
            if (getNode(parent)->isInternal())
            {
                for (unsigned __int64 i = getNode(parent)->getChild(0); i; i = nextLeftNode(parent, i)) nodes.pushBack(i);
            }
        }
    }

    unsigned int m_numLeaves;   // 0x18
    unsigned int m_path;        // 0x1c
    unsigned __int64 m_root;    // 0x20
};

template <typename NODE>
static __forceinline void cloneNode(const NODE* src, NODE* dst)
{
    hkAabb aabb;
    src->getAabb(aabb);
    const unsigned __int64 parent = src->getParent();
    const unsigned __int64 child0 = src->getChild(0);
    const unsigned __int64 child1 = src->getChild(1);
    dst->setAabb(aabb);
    dst->setParent(parent);
    dst->setChild(0, child0);
    dst->setChild(1, child1);
}

// Replaces the leaf with a copy of every node of the branch, remapping parent and child indices into this tree.
void Tree<DynamicStoragePtr>::attachBranch(const Tree<DynamicStoragePtr>& branch, unsigned __int64 leaf)
{
    hkArray<unsigned __int64, hkContainerHeapAllocator> nodes;
    branch.collectNodes(branch.m_root, nodes);
    hkArray<unsigned __int64, hkContainerHeapAllocator> newNodes;
    newNodes.setSize(nodes.getSize());
    hkPointerMap<unsigned __int64, unsigned __int64, hkContainerHeapAllocator> indexMap;
    indexMap.reserve(nodes.getSize() + 1);
    indexMap.insert(0, getNode(leaf)->getParent());
    releaseNode(leaf);
    m_numLeaves += branch.m_numLeaves - 1;
    for (int i = 0; i < newNodes.getSize(); i++)
    {
        newNodes[i] = allocateNode();
        cloneNode(branch.getNode(nodes[i]), getNode(newNodes[i]));
        indexMap.insert(nodes[i], newNodes[i]);
    }
    for (int i = 0; i < newNodes.getSize(); i++)
    {
        CodecRawUlong* nodePtr = getNode(newNodes[i]);
        nodePtr->setParent(indexMap.getValue(indexMap.findKey((int)nodePtr->getParent())));
        if (nodePtr->isInternal())
        {
            nodePtr->setChild(0, indexMap.getValue(indexMap.findKey((int)nodePtr->getChild(0))));
            nodePtr->setChild(1, indexMap.getValue(indexMap.findKey((int)nodePtr->getChild(1))));
        }
    }
}

}
}   // namespace f4m_1415dd840

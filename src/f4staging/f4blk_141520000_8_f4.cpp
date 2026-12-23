// src/f4staging/f4blk_141520000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141528b90
namespace f4m_141528b90 {
namespace hkcdDynamicTree
{
struct AnisotropicMetric;

struct Codec32
{
    typedef hkUint16 Index;

    hkVector4 m_min;
    hkVector4 m_max;

    Index getNextFree() const { return m_min.getQuad().m128_u16[0]; }
    void setParent(Index parent) { m_min.setInt24W(parent); }
    Index& child(int side) { return m_max.getQuad().m128_u16[6 + side]; }
    Index child(int side) const { return m_max.getQuad().m128_u16[6 + side]; }
    bool isLeaf() const { return m_max.getInt16W() == 0; }

    void getAabb(hkAabb& bounds) const
    {
        bounds.m_min = m_min;
        bounds.m_max.setXYZ_0(m_max);
    }

    void setAabb(const hkAabb& bounds)
    {
        m_min.setXYZ(bounds.m_min);
        m_max.setXYZ(bounds.m_max);
    }
};

template <int StorageFlags, typename Metric, typename Codec>
struct DynamicStorage
{
    typedef typename Codec::Index Index;
    typedef Codec Node;

    hkArray<Node> m_nodes;
    Index m_firstFree;

    hkResult reserveNodes(int count);

    Index allocateNode()
    {
        if (!m_firstFree) {
            reserveNodes(1);
        }
        const Index index = m_firstFree;
        m_firstFree = m_nodes.begin()[m_firstFree].getNextFree();
        return index;
    }
};

struct DynamicStorage16 : DynamicStorage<0, AnisotropicMetric, Codec32>
{
};

template <typename Storage>
struct Tree : Storage
{
    typedef typename Storage::Index Index;
    typedef typename Storage::Node Node;

    int m_numLeaves;
    unsigned int m_optimizePath;
    Index m_root;

    void clear()
    {
        this->m_nodes.clearAndDeallocate();
        this->m_firstFree = 0;
        m_root = 0;
        m_numLeaves = 0;
        m_optimizePath = 0;
    }

    template <typename Destination>
    void copyTo(Destination& destination) const;
};

// src: symbol map 0x141528b90
template <typename Storage>
template <typename Destination>
void Tree<Storage>::copyTo(Destination& destination) const
{
    typedef typename Destination::Index DestinationIndex;
    destination.clear();
    destination.reserveNodes(m_numLeaves * 2);

    if (m_root) {
        hkArray<DestinationIndex> parents;
        parents.setSize(this->m_nodes.getSize(), 0);
        Index current = m_root;
        hkInplaceArray<Index, 64> pending;
        pending.pushBack(0);
        int side = 0;
        do {
            const Node& sourceNode = this->m_nodes[current];
            const DestinationIndex parent = parents[current];
            hkAabb bounds;
            sourceNode.getAabb(bounds);

            const DestinationIndex index = destination.allocateNode();
            typename Destination::Node& node = destination.m_nodes[index];
            node.setParent(parent);
            node.setAabb(bounds);
            if (parent) {
                destination.m_nodes[parent].child(side) = index;
            } else {
                destination.m_root = index;
            }

            current = sourceNode.child(0);
            const Index right = sourceNode.child(1);
            if (!sourceNode.isLeaf()) {
                parents[current] = index;
                parents[right] = index;
                pending.pushBack(right);
                side = 0;
            } else {
                node.child(0) = current;
                node.child(1) = right;
                current = pending.back();
                pending.popBack();
                side = 1;
            }
        } while (current);
    }
    destination.m_numLeaves = m_numLeaves;
    destination.m_optimizePath = m_optimizePath;
}

template void Tree<DynamicStorage16>::copyTo<Tree<DynamicStorage16> >(Tree<DynamicStorage16>&) const;
}
}   // namespace f4m_141528b90

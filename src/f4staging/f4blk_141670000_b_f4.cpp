// src/f4staging/f4blk_141670000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <string.h>

// @f4 0x14167bbc0
#pragma push_macro("g_vectorfConstants")
namespace f4m_14167bbc0 {
#define g_vectorfConstants DAT_143828450

namespace hkcdDynamicTree {
struct CodecRawUint {
  hkAabb m_aabb;
  unsigned m_parent, m_children[2];
};
struct DynamicStorage32 {
  hkArray<CodecRawUint> m_nodes;
  unsigned m_firstFree;
  DynamicStorage32() : m_firstFree(0) {}
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path, m_root;
  Tree() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_path = 0;
    m_numLeaves = 0;
  }
  template <class Other> void copyTo(Other &output) const;
};
} // namespace hkcdDynamicTree
namespace hkcdStaticTree {
struct Codec3Axis {
  unsigned char m_xyz[3];
  static void pack(const hkAabb &, const hkAabb &, Codec3Axis &);
  static void unpack(const hkAabb &, const Codec3Axis &, hkAabb &);
};
struct Codec3Axis6 : Codec3Axis {
  unsigned char m_hiData;
  unsigned short m_loData;
  void setData(int data) {
    m_hiData = static_cast<unsigned char>((data >> 16) & 0x7f);
    m_loData = static_cast<unsigned short>(data);
  }
  void setDelta(int delta) {
    int data = delta >> 1;
    m_hiData = static_cast<unsigned char>((data >> 16) | 0x80);
    m_loData = static_cast<unsigned short>(data);
  }
};
class DynamicStorage6 {
public:
  hkArray<Codec3Axis6> m_nodes;
};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  template <class DynamicTree>
  void convertFromDynamicTree(const DynamicTree &dTree);
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
template <>
template <>
// src: PC_PDB_2019 0x14167bbc0
void Tree<DynamicStorage6>::convertFromDynamicTree<DynamicTree>(
    const DynamicTree &dTree) {
  m_nodes.clear();
  m_domain.setEmpty();
  if (!dTree.m_numLeaves)
    return;
  DynamicTree tree;
  dTree.copyTo(tree);
  const int count = tree.m_numLeaves * 2 - 1;
  hkArray<hkAabb> bounds(count + 1);
  bounds[0] = tree.m_nodes[1].m_aabb;
  m_nodes.setSize(count);
  m_domain = bounds[0];
  Codec3Axis6 *nodes = m_nodes.begin();
  const hkcdDynamicTree::CodecRawUint *next = tree.m_nodes.begin();
  for (int i = 0; i < count; ++i) {
    const hkcdDynamicTree::CodecRawUint &node = next[i + 1];
    hkAabb child = node.m_aabb;
    const hkAabb &parent = bounds[node.m_parent];
    int data = node.m_children[1];
    Codec3Axis6 &out = nodes[i];
    Codec3Axis::pack(parent, child, out);
    Codec3Axis::unpack(parent, out, bounds[i + 1]);
    if (node.m_children[0])
      nodes[i].setDelta(data - i - 1);
    else
      nodes[i].setData(data);
  }
}
} // namespace hkcdStaticTree
}   // namespace f4m_14167bbc0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14167be80
namespace f4m_14167be80 {
namespace hkcdDynamicTree
{
struct AnisotropicMetric;
struct CodecRawUint;

template <int, typename, typename>
struct DynamicStorage
{
    typedef hkUint32 Index;

    struct Node
    {
        hkAabb m_bounds;
        Index m_parent;
        Index m_children[2];

        // Unused nodes store the free-list link in the first word of the bounds.
        Index getNextFree() const
        {
            Index nextFree;
            memcpy(&nextFree, &m_bounds.m_min, sizeof(nextFree));
            return nextFree;
        }
    };

    hkArray<Node> m_nodes;
    int m_firstFree;

    hkResult reserveNodes(int count);

    Index allocateNode()
    {
        if (m_firstFree == 0) {
            reserveNodes(1);
        }
        Index index = m_firstFree;
        m_firstFree = m_nodes[m_firstFree].getNextFree();
        return index;
    }
};

struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint>
{};

template <typename Storage>
struct Tree : Storage
{
    typedef typename Storage::Index Index;
    typedef typename Storage::Node Node;

    int m_numLeaves;
    hkUint32 m_optimizationPath;
    Index m_root;

    void clear()
    {
        this->m_nodes.clearAndDeallocate();
        this->m_firstFree = 0;
        m_root = 0;
        m_optimizationPath = 0;
        m_numLeaves = 0;
    }

    template <typename Destination>
    void copyTo(Destination& destination) const;
};

// src: shared symbol map
template <typename Storage>
template <typename Destination>
void Tree<Storage>::copyTo(Destination& destination) const
{
    destination.clear();
    destination.reserveNodes(m_numLeaves * 2);

    if (m_root != 0) {
        hkArray<Index> parents;
        parents.setSize(this->m_nodes.getSize(), 0);

        Index sourceIndex = m_root;
        hkInplaceArray<Index, 64> pending;
        // The null index marks the end of the depth-first traversal.
        pending.pushBack(0);
        int childSlot = 0;
        do {
            const Node& source = this->m_nodes.begin()[sourceIndex];
            const Index parent = parents[sourceIndex];
            const hkAabb bounds = source.m_bounds;

            const typename Destination::Index index = destination.allocateNode();
            typename Destination::Node& node = destination.m_nodes.begin()[index];
            node.m_parent = parent;
            node.m_bounds = bounds;
            if (parent != 0) {
                destination.m_nodes.begin()[parent].m_children[childSlot] = index;
            } else {
                destination.m_root = index;
            }

            const Index left = source.m_children[0];
            const Index right = source.m_children[1];
            if (source.m_children[0] != 0) {
                parents[left] = index;
                parents[right] = index;
                pending.pushBack(right);
                sourceIndex = left;
                childSlot = 0;
            } else {
                node.m_children[0] = left;
                node.m_children[1] = right;
                sourceIndex = pending.back();
                pending.popBack();
                childSlot = 1;
            }
        } while (sourceIndex != 0);
    }

    destination.m_numLeaves = m_numLeaves;
    destination.m_optimizationPath = m_optimizationPath;
}

template void Tree<DynamicStorage32>::copyTo(Tree<DynamicStorage32>&) const;
}
}   // namespace f4m_14167be80

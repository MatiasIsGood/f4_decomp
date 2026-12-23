// src/f4staging/f4blk_141910000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419199a0
namespace f4m_1419199a0 {
// hknpHybridAabbTree::queryClosestLeaf: walks the tree with an explicit stack,
// keeps the leaf whose centre is nearest (squared) to the point, and returns
// its node index, or the invalid index when there is no root.
// The tree types follow the PDB's layouts.
// src: PC_PDB_2019 0x1419199a0

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (data members only; the centre method is written here)
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;

    void getCenter(unsigned int c[3]) const
    {
        c[0] = (m_max[0] >> 1) + (m_min[0] >> 1);
        c[1] = (m_max[1] >> 1) + (m_min[1] >> 1);
        c[2] = (m_max[2] >> 1) + (m_min[2] >> 1);
    }
};

// src: PDB 1.10.155 (class, the distance helper)
class hknpHybridAabbTreeUtil
{
public:
    template <class TAabb>
    static unsigned int distanceSquared2(const TAabb& aabb, unsigned int* point)
    {
        unsigned int c[3];
        aabb.getCenter(c);
        c[0] -= point[0];
        c[1] -= point[1];
        c[2] -= point[2];
        return c[0] * c[0] + c[1] * c[1] + c[2] * c[2];
    }
};

// src: PDB 1.10.155 (template class, members, the node manager and accessors, the query)
template <class TKeyA, class TKeyB, class TAabb>
class hknpHybridAabbTree
{
public:
    static const unsigned int s_invalidIdx = 0x7fffffff;

    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };
        hkAabb16 m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
        unsigned int m_gap1c;

        bool isLeaf() const { return m_nodeData.m_childIdx[1] == s_invalidIdx; }
        unsigned int getChildIdx(int childIdx) const { return m_nodeData.m_childIdx[childIdx]; }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        unsigned int m_gap8;
        unsigned int m_gapc;
        hkAabb16 m_aabbs[31];
    };

    class NodeManager
    {
    public:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

        const Node* getNode(unsigned int nodeIdx) const { return &m_nodes[nodeIdx]; }
        Node* getNode(unsigned int nodeIdx) { return &m_nodes[nodeIdx]; }
    };

    Node* getNode(unsigned int nodeIdx) const { return const_cast<Node*>(m_nodeManager.getNode(nodeIdx)); }

    Node* getChild(const Node* node, int childIdx) const { return getNode(node->getChildIdx(childIdx)); }

    static unsigned int queryClosestLeaf(const Node* root, const hknpHybridAabbTree* tree, unsigned int* const point, unsigned int initialDistance2);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    unsigned int m_gap2c;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

template <class TKeyA, class TKeyB, class TAabb>
unsigned int hknpHybridAabbTree<TKeyA, TKeyB, TAabb>::queryClosestLeaf(const Node* root, const hknpHybridAabbTree* tree, unsigned int* const point, unsigned int initialDistance2)
{
    unsigned int closestNodeIdx = s_invalidIdx;

    if (!root)
        return closestNodeIdx;

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int minDist2 = initialDistance2;

    stack.pushBack(tree->m_rootNodeIdx);

    while (!stack.isEmpty())
    {
        unsigned int nodeIdx = stack.back();
        const Node* node = tree->getNode(nodeIdx);
        stack.popBack();

        if (node->isLeaf())
        {
            unsigned int thisDist2 = hknpHybridAabbTreeUtil::distanceSquared2(node->m_volume, point);
            if (thisDist2 < minDist2)
            {
                minDist2 = thisDist2;
                closestNodeIdx = nodeIdx;
            }
        }
        else
        {
            unsigned int d0 = hknpHybridAabbTreeUtil::distanceSquared2(tree->getChild(node, 0)->m_volume, point);
            unsigned int d1 = hknpHybridAabbTreeUtil::distanceSquared2(tree->getChild(node, 1)->m_volume, point);
            if (d0 < d1)
            {
                if (d1 < minDist2)
                    stack.pushBack(node->getChildIdx(1));
                if (d0 < minDist2)
                    stack.pushBack(node->getChildIdx(0));
            }
            else
            {
                if (d1 < minDist2)
                    stack.pushBack(node->getChildIdx(0));
                if (d0 < minDist2)
                    stack.pushBack(node->getChildIdx(1));
            }
        }
    }

    return closestNodeIdx;
}

template unsigned int hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::queryClosestLeaf(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node*, const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>*, unsigned int* const, unsigned int);
}   // namespace f4m_1419199a0

// @f4 0x141919d00
namespace f4m_141919d00 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct __declspec(align(16)) hkAabb16 {
  unsigned short m_min[3], m_key, m_max[3], m_key1;
  void setKey(unsigned key) {
    m_key = static_cast<unsigned short>(key);
    m_key1 = static_cast<unsigned short>(key >> 16);
  }
  void setEndMarker() {
    m_min[0] = 0xffff;
    m_min[1] = m_min[2] = 0x7fff;
    m_max[0] = m_max[1] = m_max[2] = 0;
  }
};
extern void FUN_14191a7d0(hkAabb16 *, int);
extern int FUN_1419e4d10(const hkAabb16 *, int, const hkAabb16 *, int, void *,
                         int, int &);
template <class Data, class Key, class Box> class hknpHybridAabbTree {
public:
  struct LeafData {
    int m_numAabbs;
    unsigned m_age;
    Box m_aabbs[31];
  };
  struct KeyPair {
    Key m_keyA, m_keyB;
  };
  static int queryLeafWithVolumeBatch(const hknpHybridAabbTree *,
                                      const LeafData *, const Box *,
                                      const Data *, const int *, int, KeyPair *,
                                      int);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> HybridTree;

// src: PC_PDB_2019 0x141919d00
template <>
int HybridTree::queryLeafWithVolumeBatch(const HybridTree *tree,
                                         const LeafData *leafData,
                                         const hkAabb16 *volumeStart,
                                         const unsigned *userDataStart,
                                         const int *idxArray, int numIdx,
                                         KeyPair *hitArray, int hitCapacity) {
  hkLocalArray<hkAabb16> aabbSets(numIdx + 4);
  aabbSets.setSize(numIdx + 4);
  for (int i = 0; i < numIdx; ++i) {
    const int index = idxArray[i];
    aabbSets[i] = volumeStart[index];
    aabbSets[i].setKey(userDataStart[index]);
  }
  aabbSets[numIdx].setEndMarker();
  aabbSets[numIdx + 1].setEndMarker();
  aabbSets[numIdx + 2].setEndMarker();
  aabbSets[numIdx + 3].setEndMarker();
  FUN_14191a7d0(aabbSets.begin(), numIdx);
  int numPairsSkipped = 0;
  return FUN_1419e4d10(leafData->m_aabbs, leafData->m_numAabbs,
                       aabbSets.begin(), numIdx, hitArray, hitCapacity,
                       numPairsSkipped);
}
}   // namespace f4m_141919d00

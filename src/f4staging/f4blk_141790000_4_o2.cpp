// src/f4staging/f4blk_141790000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141794990
namespace f4m_141794990 {
struct __declspec(align(16)) hkAabb16 {
  hkUint16 m_min[3], m_key, m_max[3], m_key1;
  unsigned getKey() const { return (m_key1 << 16) | m_key; }
  void setEmpty() {
    m_min[0] = m_min[1] = m_min[2] = 0xffff;
    m_max[0] = m_max[1] = m_max[2] = 0;
    m_key = m_key1 = 0;
  }
  void setSentinel() {
    m_min[0] = 0xffff;
    m_min[1] = m_min[2] = 0x7fff;
    m_max[0] = m_max[1] = m_max[2] = 0;
  }
  unsigned containsDontTouch(const hkAabb16 &b) const {
    int x0 = m_max[0] - b.m_max[0] - 1;
    int y0 = m_max[1] - b.m_max[1] - 1;
    int z0 = m_max[2] - b.m_max[2] - 1;
    int x1 = b.m_min[0] - m_min[0] - 1;
    int y1 = b.m_min[1] - m_min[1] - 1;
    int z1 = b.m_min[2] - m_min[2] - 1;
    return ~((x0 | y0 | z0) | (x1 | y1 | z1)) & 0x8000;
  }
  void copyBounds(const hkAabb16 &bounds) {
    *reinterpret_cast<hkIntVector *>(this) =
        reinterpret_cast<const hkIntVector &>(bounds);
  }
  void set(const hkAabb16 &b) {
    hkVector4f v;
    v.load<4>(reinterpret_cast<const float *>(&b));
    v.store<4>(reinterpret_cast<float *>(this));
  }
  void includeAabb(const hkAabb16 &b) {
    m_max[0] = hkMath::max2(m_max[0], b.m_max[0]);
    m_max[1] = hkMath::max2(m_max[1], b.m_max[1]);
    m_max[2] = hkMath::max2(m_max[2], b.m_max[2]);
    m_min[0] = hkMath::min2(m_min[0], b.m_min[0]);
    m_min[1] = hkMath::min2(m_min[1], b.m_min[1]);
    m_min[2] = hkMath::min2(m_min[2], b.m_min[2]);
  }
};
template <class Key, class Index, class Volume> class hknpHybridAabbTree {
public:
  struct Node {
    Volume m_volume;
    Index m_leafData;
    int m_sibling, m_totalNumberOfLeafs;
  };
  struct LeafData {
    int m_numAabbs;
    unsigned m_age;
    Volume m_aabbs[31];
    void removeAtAndCopy(int location) {
      --m_numAabbs;
      for (int i = location; i < m_numAabbs; ++i)
        m_aabbs[i].copyBounds(m_aabbs[i + 1]);
      m_aabbs[m_numAabbs].setSentinel();
    }
  };
  struct NodeManager {
    hkArray<Node> m_nodes;
    hkArray<Index> m_freeNodes;
  } m_nodeManager;
  Index m_rootNodeIdx;
  int m_numLeaves, m_numObjects;
  hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;
struct hknpBodyId {
  unsigned m_value;
};
class hknpBody;
class hknpHybridBroadPhaseUtils {
  static void removeFromLeaf(hknpBodyId *, int, hknpBody *,
                             hknpHybridAabbTree<unsigned, unsigned, hkAabb16> *,
                             unsigned);
};
// src: PC_PDB_2019 0x141794990
void hknpHybridBroadPhaseUtils::removeFromLeaf(
    hknpBodyId *idx, int numIdx, hknpBody *bodies,
    hknpHybridAabbTree<unsigned, unsigned, hkAabb16> *tree,
    unsigned leafNodeIdx) {
  Tree::Node &thisLeaf =
      tree->m_nodeManager.m_nodes[static_cast<int>(leafNodeIdx)];
  Tree::LeafData &thisLeafData = tree->m_leafDatas[thisLeaf.m_leafData];
  int newLeafSize = thisLeafData.m_numAabbs - numIdx;
  tree->m_numObjects -= numIdx;
  if (!newLeafSize) {
    thisLeafData.m_numAabbs = 0;
    thisLeaf.m_volume.setEmpty();
    return;
  }
  for (int iIdx = 0; iIdx < numIdx; ++iIdx) {
    hknpBodyId bid = idx[iIdx];
    int location = -1;
    for (int j = 0; j < thisLeafData.m_numAabbs; ++j) {
      if (thisLeafData.m_aabbs[j].getKey() == bid.m_value) {
        location = j;
        break;
      }
    }
    unsigned contained =
        thisLeaf.m_volume.containsDontTouch(thisLeafData.m_aabbs[location]);
    thisLeafData.removeAtAndCopy(location);
    if (!contained) {
      hkAabb16 vol;
      vol.set(thisLeafData.m_aabbs[0]);
      for (int j = 1; j < thisLeafData.m_numAabbs; ++j)
        vol.includeAabb(thisLeafData.m_aabbs[j]);
      thisLeaf.m_volume.copyBounds(vol);
    }
  }
}
}   // namespace f4m_141794990

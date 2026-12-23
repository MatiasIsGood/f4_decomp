// src/f4staging/f4blk_141790000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x1417904c0
namespace f4m_1417904c0 {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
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

  unsigned getKey() const { return (unsigned(m_key1) << 16) | m_key; }
};
struct hknpBodyId {
  unsigned m_value;
};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkAabb16 m_aabb;
  const hkAabb16 &getAabb() const { return m_aabb; }
  hknpBodyId m_id, m_nextAttachedBodyId;
  unsigned m_motionId, m_broadPhaseId;
  char materialAndMotion[32];
};
template <class T, class Index, class Volume> class hknpHybridAabbTree {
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
  };
  hkArray<Node> m_nodes;
  hkArray<Index> m_freeList;
  Index m_rootNodeIdx;
  int m_numLeaves, m_numObjects;
  hkArray<LeafData> m_leafDatas;
  void build(Volume *, T *, int);
  static void collectLeaves(Index, const hknpHybridAabbTree *,
                            hkArray<Index> &);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;
class hknpHybridBroadPhaseUtils {
public:
  static void build(Tree *, hknpBody *, hknpBodyId *, int);
};

// src: PC_PDB_2019 0x1417904c0
void hknpHybridBroadPhaseUtils::build(Tree *tree, hknpBody *bodies,
                                      hknpBodyId *ids, int numObjects) {
  hkAabb16 *volumes = hkAllocateStack<hkAabb16>(numObjects);
  for (int i = 0; i < numObjects; ++i)
    volumes[i] = bodies[ids[i].m_value].getAabb();
  tree->build(volumes, reinterpret_cast<unsigned *>(ids), numObjects);
  hkDeallocateStack(volumes, numObjects);
  hkLocalArray<unsigned> leafIdx(numObjects);
  Tree::collectLeaves(tree->m_rootNodeIdx, tree, leafIdx);
  for (int iLeaf = 0; iLeaf < leafIdx.getSize(); ++iLeaf) {
    const unsigned dataIndex = tree->m_nodes[leafIdx[iLeaf]].m_leafData;
    for (int ib = 0; ib < tree->m_leafDatas[dataIndex].m_numAabbs; ++ib) {
      const hkUlong bIdx = tree->m_leafDatas[dataIndex].m_aabbs[ib].getKey();
      hknpBody &body = bodies[bIdx];
      body.m_broadPhaseId = (body.m_broadPhaseId & 0xe0000000) | leafIdx[iLeaf];
    }
  }
}
}   // namespace f4m_1417904c0

// @f4 0x141790980
namespace f4m_141790980 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    hkUint16 m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUlong m_userData;
};
template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct __declspec(align(16)) Node {
        Bounds m_volume;
        struct NodeDataType {
            Index m_childIdx[2];
        };
        struct NodeLeafType {
            Index m_leafArrayIdx;
            unsigned m_leafFlg;
        };
        union {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeList;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    Node *getRootNodeNonZero() { return &m_nodeManager.m_nodes[m_rootNodeIdx]; }
    static unsigned queryClosestLeaf(const Node *, const hknpHybridAabbTree *, unsigned *const, unsigned);
    int fixupVolume(Node *);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
template <class T> class hkFixedArray {
  protected:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;
    hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

  public:
    T *begin() { return m_data; }
    T &operator[](int i) { return m_data[i]; }
    int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
    ~hkLocalBuffer() { hkDeallocateStack(begin(), getSize()); }
};
struct TreeSortData {
    unsigned m_key, m_userData;
};
namespace hkAlgorithm {
template <class T> class less {
  public:
    bool operator()(const T &, const T &) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less> inline void quickSort(T *data, int size, Less less) {
    if (size > 1)
        quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) { quickSort(data, size, less<T>()); }
} // namespace hkAlgorithm
static inline void getCenter(const hkAabb16 &box, unsigned *center) {
    for (int axis = 0; axis < 3; ++axis)
        center[axis] = (box.m_min[axis] >> 1) + (box.m_max[axis] >> 1);
}
class hknpHybridBroadPhaseUtils {
    static void insertToLeaf(hknpBodyId *, int, hknpBody *, BroadPhaseTree *, unsigned);

  public:
    static void addBody(BroadPhaseTree *, hknpBodyId, hknpBody *);
    static void addBodyBatch(BroadPhaseTree *, unsigned char, const hknpBodyId *, int, hknpBody *);
};

// src: PC_PDB_2019 0x141790980
void hknpHybridBroadPhaseUtils::addBodyBatch(BroadPhaseTree *tree, unsigned char treeIndex, const hknpBodyId *idx,
                                             int numIdx, hknpBody *bodies) {
    if (tree->m_rootNodeIdx == 0x7fffffff) {
        hknpBody &body = bodies[idx[numIdx - 1].value()];
        body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIndex) << 29);
        addBody(tree, idx[numIdx - 1], bodies);
        if (!--numIdx)
            return;
    }
    tree->m_numObjects += numIdx;
    {
        hkLocalBuffer<unsigned> closestNodesIdx(numIdx);
        hkLocalBuffer<TreeSortData> sortDatas(numIdx);
        for (int i = 0; i < numIdx; ++i) {
            hknpBody &body = bodies[idx[i].value()];
            unsigned center[3];
            getCenter(body.m_aabb, center);
            body.m_broadPhaseId = (body.m_broadPhaseId & 0x1fffffff) | (unsigned(treeIndex) << 29);
            closestNodesIdx[i] = BroadPhaseTree::queryClosestLeaf(tree->getRootNodeNonZero(), tree, center, ~0u);
        }
        for (int i = 0; i < numIdx; ++i) {
            sortDatas[i].m_key = closestNodesIdx[i];
            sortDatas[i].m_userData = i;
        }
        hkAlgorithm::quickSort(sortDatas.begin(), numIdx);
        unsigned currentLeafIdx = ~0u;
        int iStart = -1;
        for (int i = 0; i < numIdx; ++i) {
            const int iBody = sortDatas[i].m_userData;
            if (closestNodesIdx[iBody] != currentLeafIdx) {
                if (currentLeafIdx != ~0u) {
                    int size = i - iStart;
                    hkLocalBuffer<hknpBodyId> ids(size);
                    for (int iIdx = 0; iIdx < size; ++iIdx)
                        ids[iIdx] = idx[sortDatas[iIdx + iStart].m_userData];
                    insertToLeaf(ids.begin(), size, bodies, tree, currentLeafIdx);
                }
                iStart = i;
                currentLeafIdx = closestNodesIdx[iBody];
            }
        }
        int size = numIdx - iStart;
        hkLocalBuffer<hknpBodyId> ids(size);
        for (int iIdx = 0; iIdx < size; ++iIdx)
            ids[iIdx] = idx[sortDatas[iIdx + iStart].m_userData];
        insertToLeaf(ids.begin(), size, bodies, tree, currentLeafIdx);
    }
    tree->fixupVolume(tree->getRootNodeNonZero());
}
}   // namespace f4m_141790980

// @f4 0x141790ea0
namespace f4m_141790ea0 {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpBody {
public:
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
};
struct hkAabb16;
template <class Index, class Data, class Bounds> class hknpHybridAabbTree;
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
template <class T> class hkFixedArray {
protected:
  hkPadSpu<T *> m_data;
  hkPadSpu<int> m_size;
  hkFixedArray(T *ptr, int size) : m_data(ptr), m_size(size) {}

public:
  T *begin() { return m_data; }
  T &operator[](int i) { return m_data[i]; }
  int getSize() const { return m_size; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  hkLocalBuffer(int n) : hkFixedArray<T>(hkAllocateStack<T>(n), n) {}
  ~hkLocalBuffer() { hkDeallocateStack(begin(), getSize()); }
};
struct TreeSortData {
  unsigned m_key, m_userData;
};
namespace hkAlgorithm {
template <class T> class less {
public:
  bool operator()(const T&, const T&) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less>
inline void quickSort(T *data, int size, Less less) {
  if (size > 1)
    quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) {
  quickSort(data, size, less<T>());
}
} // namespace hkAlgorithm
class hknpHybridBroadPhaseUtils {
  static void removeFromLeaf(hknpBodyId *, int, hknpBody *, BroadPhaseTree *,
                             unsigned);

public:
  static void removeBodyBatch(BroadPhaseTree *, const hknpBodyId *, int,
                              hknpBody *);
};

// src: PC_PDB_2019 0x141790ea0
void hknpHybridBroadPhaseUtils::removeBodyBatch(BroadPhaseTree *tree,
                                                const hknpBodyId *idx,
                                                int numIdx, hknpBody *bodies) {
  if (!numIdx)
    return;
  int numSortData = 0;
  hkLocalBuffer<TreeSortData> sortDatas(numIdx);
  for (int i = 0; i < numIdx; ++i) {
    unsigned broadPhaseId = bodies[idx[i].value()].m_broadPhaseId;
    if (broadPhaseId != ~0u) {
      sortDatas[numSortData].m_key = broadPhaseId & 0x1fffffff;
      sortDatas[numSortData++].m_userData = i;
    }
  }
  if (numSortData) {
    hkAlgorithm::quickSort(sortDatas.begin(), numSortData);
    unsigned currentLeafidx = ~0u;
    int iStart = -1;
    for (int i = 0; i < numSortData; ++i) {
      if (sortDatas[i].m_key != currentLeafidx) {
        if (currentLeafidx != ~0u) {
          int size = i - iStart;
          hkLocalBuffer<hknpBodyId> ids(size);
          for (int iIdx = 0; iIdx < size; ++iIdx)
            ids[iIdx] = idx[sortDatas[iStart + iIdx].m_userData];
          removeFromLeaf(ids.begin(), size, bodies, tree, currentLeafidx);
        }
        currentLeafidx = sortDatas[i].m_key;
        iStart = i;
      }
    }
    int size = numSortData - iStart;
    hkLocalBuffer<hknpBodyId> ids(size);
    for (int iIdx = 0; iIdx < size; ++iIdx)
      ids[iIdx] = idx[sortDatas[iStart + iIdx].m_userData];
    removeFromLeaf(ids.begin(), size, bodies, tree, currentLeafidx);
  }
}
}   // namespace f4m_141790ea0

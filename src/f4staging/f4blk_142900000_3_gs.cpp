// src/f4staging/f4blk_142900000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x142903500
namespace f4m_142903500 {
namespace Umbra
{
class Vector4
{
 public:
    Vector4(float ax, float ay, float az, float aw) : x(ax), y(ay), z(az), w(aw)
    {
    }

    float x;
    float y;
    float z;
    float w;
};

class Random
{
 public:
    Random()
    {
        FUN_14291d870();
    }

    void FUN_14291d870();
    void FUN_14291d950(unsigned int seed);
    float FUN_14291d890();

 private:
    unsigned int m_state[14];
};

class QueryContext
{
 public:
    Vector4 clusterColor(int index);
};

// src: PDB 1.10.155 0x142903500 (Umbra::QueryContext::clusterColor); shape from the CK twin 0x142c4e7d0
Vector4 QueryContext::clusterColor(int index)
{
    Random random;
    random.FUN_14291d950(index * 444 + 555);
    return Vector4(random.FUN_14291d890(), random.FUN_14291d890(), random.FUN_14291d890(), 1.0f);
}
}
}   // namespace f4m_142903500

// @f4 0x142903ac0
namespace f4m_142903ac0 {
namespace Umbra {
class KDTree {
public:
  static int getLUTSize(int);
};
} // namespace Umbra

struct QueryPoint {
  float x, y, z;
  QueryPoint() {}
  QueryPoint(float a, float b, float c) : x(a), y(b), z(c) {}
  QueryPoint(const QueryPoint &p) : x(p.x), y(p.y), z(p.z) {}
};
struct Bounds {
  QueryPoint minimum, maximum;
};
struct TreeNode {
  QueryPoint minimum;
  union {
    int index;
    float indexLane;
  };
  QueryPoint maximum;
  union {
    struct {
      unsigned char depth, axis, faceMask, flags;
    };
    float flagLane;
  };
  TreeNode() : index(-1) {}
  TreeNode(const QueryPoint &lo, int i, const QueryPoint &hi)
      : minimum(lo), index(i), maximum(hi) {}
  TreeNode &operator=(const TreeNode &n) {
    minimum.x = n.minimum.x;
    minimum.y = n.minimum.y;
    minimum.z = n.minimum.z;
    indexLane = n.indexLane;
    maximum.x = n.maximum.x;
    maximum.y = n.maximum.y;
    maximum.z = n.maximum.z;
    flagLane = n.flagLane;
    return *this;
  }
};
struct TraversalEntry {
  TreeNode node;
  unsigned state, mask;
  TraversalEntry() : node(QueryPoint(0, 0, 0), -1, QueryPoint(0, 0, 0)) {}
};
struct TileHeader {
  Bounds bounds;
  unsigned packedNodeCount;
  unsigned nodesOffset, tileFlags, splitCount, splitOffset;
};
struct TomeHeader {
  unsigned header[5];
  Bounds bounds;
  unsigned packedNodeCount;
  unsigned nodesOffset, treeInfo[2], splitOffset;
};
struct DataArray {
  const void *base;
  unsigned offset;
  int stride, count;
  DataArray(const void *p, unsigned off, int step, int size)
      : base(p), offset(off), stride(step), count(size) {}
  DataArray() {}
  const unsigned *words() const {
    const unsigned *data = 0;
    if (offset)
      data = reinterpret_cast<const unsigned *>(static_cast<const char *>(base) + offset);
    return data;
  }
};
struct TreeData {
  int count;
  const unsigned *nodes, *lookup;
  DataArray splits;
  TreeData() : count(0), nodes(0) {
    splits.base = 0;
    splits.offset = 0;
    splits.stride = 0;
    splits.count = 0;
  }
  TreeData(int n, const unsigned *words, const DataArray &planes)
      : count(n), nodes(words), lookup(words + unsigned((n * 2 + 31) >> 5)), splits(planes) {}
};
template <class T> const unsigned *getTreeWords(const T *header) {
  const int n = header->packedNodeCount >> 5;
  DataArray request(header, header->nodesOffset, 4,
                    ((n * 2 + 31) >> 5) + (Umbra::KDTree::getLUTSize(n) >> 2));
  return request.words();
}
struct PointSet {
  const QueryPoint *points;
  int count;
  unsigned mask;
};
struct Traverser {
  TreeData tree;
  int top;
  TraversalEntry entries[40];
};
struct PointQuery {
  PointSet points;
  Traverser traversal;
  bool initial;
  void start(const PointSet &set, const TreeData &data, const Bounds &bounds) {
    points = set;
    traversal.tree = data;
    traversal.top = -1;
    if (data.count) {
      TreeNode root;
      root.minimum = bounds.minimum;
      root.maximum = bounds.maximum;
      root.index = 0;
      root.depth = 0;
      root.axis = *data.nodes & 3;
      root.faceMask = 63;
      root.flags = 0;
      traversal.entries[++traversal.top].node = root;
    }
    initial = true;
  }
};
struct TileLocation {
  char cursor[48];
  const TileHeader *tile;
  const void *slot;
  int index, local;
};
struct SceneIndex {
  const TomeHeader *tome;
};
struct QueryCell {
  int tile, cell;
};
struct QueryContext {
  SceneIndex *scene;
  void FUN_142903ac0(const QueryPoint *, QueryCell *, int);
};
extern bool FUN_1429052e0(PointQuery *, TreeNode &, unsigned &);
extern void FUN_142904ea0(QueryContext *, TileLocation *, int);
extern int FUN_1428e3630(const TreeData *, int);
extern int FUN_1428e3c60(const TileHeader *, int, const QueryPoint *);

void QueryContext::FUN_142903ac0(const QueryPoint *points, QueryCell *locations, int count) {
  PointQuery outer, inner;
  const unsigned *words = getTreeWords(scene->tome);
  const TomeHeader *tome = scene->tome;
  DataArray splits(tome, tome->splitOffset, 4, static_cast<int>(tome->packedNodeCount >> 5));
  TreeData tree(scene->tome->packedNodeCount >> 5, words, splits);
  // A full batch uses every bit of the point mask.
  PointSet set = {points, count, ((1u << count) & ~((31 - count) >> 31)) - 1};
  Bounds bounds = tome->bounds;
  outer.start(set, tree, bounds);
  TreeNode slot;
  unsigned slotMask;
  while (FUN_1429052e0(&outer, slot, slotMask)) {
    TileLocation found;
    found.tile = 0;
    FUN_142904ea0(this, &found, slot.index);
    const TileHeader *tile = found.tile;
    DataArray tileSplits(tile, tile->splitOffset, 4, static_cast<int>(tile->splitCount));
    const unsigned *tileWords = getTreeWords(tile);
    TreeData tileTree(tile->packedNodeCount >> 5, tileWords, tileSplits);
    PointSet innerSet = {points, count, slotMask};
    Bounds tileBounds = tile->bounds;
    inner.start(innerSet, tileTree, tileBounds);
    TreeNode leaf;
    unsigned hits;
    while (FUN_1429052e0(&inner, leaf, hits)) {
      int point = 0;
      int leafIndex = leaf.index;
      leafIndex -= FUN_1428e3630(&tileTree, leafIndex);
      unsigned remaining = hits;
      if (remaining) {
        while (remaining && point < 32) {
          unsigned long skip;
          _BitScanForward(&skip, remaining);
          point += skip;
          locations[point].tile = slot.index;
          locations[point].cell = FUN_1428e3c60(tile, leafIndex, &points[point]);
          // The point limit also ends the scan when the final hit occupies bit 31.
          remaining >>= skip + 1;
          ++point;
        }
        hits = remaining;
      }
    }
  }
}
}   // namespace f4m_142903ac0

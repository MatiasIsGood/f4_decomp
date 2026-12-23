// src/f4staging/f4blk_1428e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>

// @f4 0x1428e8010
namespace f4m_1428e8010 {
struct CellTable {
  char boundsAndOffsets[0x34];
  unsigned short cellCount;
};
struct TileRecord {
  const CellTable *tile;
  int target, cluster, next;
  int metadata[7];
};
struct OtherTile {
  int metadata[6], target, offsets[5];
};
struct Point2i {
  int x, y;
  __m128i vector() const { return _mm_setr_epi32(x, y, 0, 0); }
};
struct PortalTag {
  union {
    struct {
      unsigned target, layer;
    };
    uint64_t packed;
    unsigned short parts[4];
  };
  unsigned low, high;
  bool external() const { return ((target >> 28) & 1) != 0; }
  bool expanded() const { return ((target >> 26) & 1) != 0; }
  unsigned index() const { return static_cast<unsigned>(packed & 0x3ffffff); }
};
struct PortalLink {
  unsigned target, layer;
  Point2i low, high;
  int next;
};
struct RectList {
  void *allocator;
  PortalLink *entries;
  int capacity, count;
};
struct TileBuild {
  char configuration[0x70];
  TileRecord *tiles;
  int tileCapacity, tileCount;
  char cellData[0x50];
  int *targets;
  char targetData[0x10];
  OtherTile *other;
  char tileData[0x90];
  RectList links;
  void *headAllocator;
  int *heads;
  int target(int tile) const {
    if (tile >= tileCount)
      return other[tile - tileCount].target;
    return tiles[tile].target;
  }
};
extern int FUN_1428ed140(TileBuild *, int, int, int);
// The merger receives pointers to two writable vectors. The caller copies
// the lower corner into argument storage and binds the upper temporary directly.
extern void FUN_1428efb40(RectList *, int &, int, int, int,
                          __m128i, __m128i &&);

// src: child tile traversal and merging of projected portal rectangles
void FUN_1428e8010(TileBuild *build, int tile) {
  int count = 1;
  if (tile < build->tileCount)
    count = build->tiles[tile].tile->cellCount;
  for (int cell = 0; cell < count; ++cell) {
    int first = build->heads[cell];
    int head = first;
    int link = first;
    while (link) {
      int offset = link - 1;
      PortalTag tag;
      tag.target = build->links.entries[offset].target;
      tag.layer = build->links.entries[offset].layer;
      tag.low = (static_cast<unsigned>(build->links.entries[offset].low.x) << 16) |
                static_cast<unsigned short>(build->links.entries[offset].low.y);
      tag.high = (static_cast<unsigned>(build->links.entries[offset].high.x) << 16) |
                 static_cast<unsigned short>(build->links.entries[offset].high.y);
      if (!tag.external()) {
        if (tag.expanded())
          break;
        int source = build->targets[tag.index()];
        if (source < build->tileCount) {
          const unsigned face = tag.target >> 29;
          int step = 0;
          for (int dest = build->tiles[source].next; dest != -1;
               dest = build->tiles[dest].next) {
            unsigned layer =
                FUN_1428ed140(build, source, tag.layer >> 16, step);
            unsigned target = (face << 29) | (1u << 26) | build->target(dest);

            FUN_1428efb40(&build->links, head, first, target,
                          (layer << 16) | tag.parts[2],
                          build->links.entries[offset].low.vector(),
                          build->links.entries[offset].high.vector());
            ++step;
          }
        }
      }
      link = build->links.entries[link - 1].next;
    }
    build->heads[cell] = head;
  }
}
}   // namespace f4m_1428e8010

// @f4 0x1428e8300
namespace f4m_1428e8300 {
struct Array_1428e8300 {
    void* allocator;
    void* data;
    uint32_t unk10;
    int32_t size;
};

struct Object_1428e8300 {
    uint64_t unk00;
    Array_1428e8300 arrayA;
    Array_1428e8300 arrayB;
    uint32_t lastIndex;
};

struct Output_1428e8300 {
    Object_1428e8300* object;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" void* FUN_1428e39d0();
extern "C" void FUN_1428f33e0(Array_1428e8300* array, int count);
extern "C" void FUN_1428f3350(Array_1428e8300* array, int count);
extern "C" bool FUN_1428f38f0(Array_1428e8300* array, int count);
extern "C" void* FUN_142936d38(void* dst, int value, size_t count);

void FUN_1428e8300(Object_1428e8300* object, Output_1428e8300* output, int count, void* allocator)
{
    object->lastIndex = (uint32_t)-1;
    void* alloc = allocator;
    int n = count;
    (&object->arrayA.allocator)[0] = allocator;

    if (!allocator)
        object->arrayA.allocator = FUN_1428e39d0();

    FUN_1428f33e0(&object->arrayA, n);
    FUN_142936d38(object->arrayA.data, 0, (size_t)n * 8);

    object->arrayB.allocator = alloc;
    if (!alloc)
        object->arrayB.allocator = FUN_1428e39d0();

    FUN_1428f3350(&object->arrayB, n);

    int oldSize = object->arrayA.size;
    if (oldSize < 1)
    {
        if (!FUN_1428f38f0(&object->arrayA, 1))
            object = 0;
        else
        {
            int newSize = object->arrayA.size;
            FUN_142936d38((uint8_t*)object->arrayA.data + (size_t)oldSize * 8, 0, (size_t)(newSize - oldSize) * 4);
        }
    }

    output->object = object;
    output->unk08 = 0;
    output->unk10 = 0;
}
}   // namespace f4m_1428e8300

// @f4 0x1428e83e0
namespace f4m_1428e83e0 {
struct Vec3 {
    float v[3];
    Vec3() {}
    Vec3(float x, float y, float z) { v[0] = x; v[1] = y; v[2] = z; }
    Vec3(const Vec3& other) { v[0] = other.v[0]; v[1] = other.v[1]; v[2] = other.v[2]; }
    float& operator[](int32_t i) { return v[i]; }
    float operator[](int32_t i) const { return v[i]; }
};
struct AABB {
    Vec3 min; Vec3 max;
    AABB() {}
    AABB(const AABB& other) : min(other.min), max(other.max) {}
    Vec3 GetCenter() const {
        Vec3 c;
        c.v[0] = (min.v[0] + max.v[0]) * 0.5f;
        c.v[1] = (min.v[1] + max.v[1]) * 0.5f;
        c.v[2] = (min.v[2] + max.v[2]) * 0.5f;
        return c;
    }
};

struct SplitData {
    int32_t field00;
    int32_t pad04;
    uint32_t* axes;
    void* field10;
    uint8_t* planeBase;
    uint32_t planeOffset;
    uint32_t pad24;
    int32_t splitCount;

    uint32_t GetAxis(int32_t nodeIndex) const {
        int32_t bitIndex = nodeIndex * 2;
        return (axes[bitIndex >> 5] >> ((nodeIndex & 15) * 2)) & 3;
    }

    float GetSplitPlane(int32_t nodeIndex) const {
        return *reinterpret_cast<const float*>(planeBase + planeOffset + static_cast<int64_t>(nodeIndex) * 4);
    }
};

struct TreeNode {
    uint32_t header;
    int32_t cellId;
};

struct NodeArray {
    void* allocator;
    TreeNode* data;
    int32_t capacity;
    int32_t size;
};

struct TreeBuffer {
    void* field00;
    NodeArray nodes;
    void* field20;
    void* field28;
    int32_t field30;
    int32_t field34;
    int32_t maxIndex;
};

struct NodeWriter {
    TreeBuffer* buffer;
    NodeWriter* parent;
    int32_t index;

    NodeWriter() : buffer(0), parent(0), index(0) {}
};

struct CellInfo {
    uint64_t field00;
    uint64_t field08;
    int32_t parentCell;
    uint32_t faceMask;
    uint32_t maskedFaces;
    uint32_t field1c;
    uint64_t field20;
    uint64_t field28;
};

struct ClusterTree {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint32_t presentOffset;

    const int32_t* GetPresentFlags() const {
        return reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(this) + presentOffset);
    }
};

extern "C" {
int32_t FUN_1428e3630(const SplitData* splitData, int32_t nodeIndex);
void FUN_1428e8880(NodeWriter* writer, NodeWriter* outChild);
void FUN_1428ea2a0(NodeWriter* writer);
bool FUN_1428ede90(NodeWriter* writer, uint32_t axis, float splitPos);
bool FUN_1428f38f0(NodeArray* nodes, int32_t newSize);
}

static inline const int32_t& MaxInt(const int32_t& a, const int32_t& b) {
    return (b >= a) ? b : a;
}

struct TreeBuilder {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    ClusterTree** trees;
    uint64_t field60;
    uint64_t field68;
    CellInfo* cells;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fielda0;
    uint64_t fielda8;
    uint64_t fieldb0;
    int32_t* treeBaseIds;
    uint64_t fieldc0;
    uint64_t fieldc8;
    uint64_t fieldd0;
    uint64_t fieldd8;
    uint64_t fielde0;
    uint64_t fielde8;
    uint64_t fieldf0;
    uint64_t fieldf8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    uint64_t field170;
    uint64_t field178;
    uint64_t field180;
    uint64_t field188;
    uint64_t field190;
    uint64_t field198;
    uint64_t field1a0;
    uint64_t field1a8;
    uint64_t field1b0;
    uint64_t field1b8;
    uint64_t field1c0;
    uint64_t field1c8;
    uint64_t field1d0;
    uint64_t field1d8;
    uint64_t field1e0;
    uint64_t field1e8;
    uint64_t field1f0;
    uint64_t field1f8;
    uint64_t field200;
    uint64_t field208;
    uint64_t field210;
    uint64_t field218;
    uint64_t field220;
    uint64_t field228;
    uint64_t field230;
    uint64_t field238;
    uint64_t field240;
    uint64_t field248;
    uint64_t field250;
    uint64_t field258;
    uint64_t field260;
    int32_t errorFlag;

    bool FUN_1428e83e0(
        NodeWriter* writer,
        int32_t treeIndex,
        const SplitData* splitData,
        int32_t nodeIndex,
        const AABB* bounds,
        int32_t parentCellIndex,
        uint32_t faceMask,
        uint32_t filterMask);
};

bool TreeBuilder::FUN_1428e83e0(
    NodeWriter* writer,
    int32_t treeIndex,
    const SplitData* splitData,
    int32_t nodeIndex,
    const AABB* bounds,
    int32_t parentCellIndex,
    uint32_t faceMask,
    uint32_t filterMask)
{
    if (!writer->buffer) {
        errorFlag = 1;
        return false;
    }

    uint32_t axis = splitData->GetAxis(nodeIndex);
    if (axis == 3) {
        int32_t cellId = treeBaseIds[treeIndex] + nodeIndex;
        writer->buffer->nodes.data[writer->index].header = static_cast<uint32_t>(cellId * 4) | 2;
        writer->buffer->maxIndex = MaxInt(writer->buffer->maxIndex, writer->index);
        writer->buffer->nodes.data[writer->index].cellId = cellId;

        cells[cellId].parentCell = parentCellIndex;
        cells[cellId].faceMask = faceMask;
        cells[cellId].maskedFaces = faceMask & filterMask;

        FUN_1428ea2a0(writer);
        return true;
    }

    AABB leftBounds = *bounds;
    AABB rightBounds = *bounds;
    uint32_t leftFaceMask = faceMask & ~(1u << (axis * 2 + 1));
    uint32_t rightFaceMask = faceMask & ~(1u << (axis * 2));

    if (nodeIndex < splitData->splitCount) {
        float splitPos = splitData->GetSplitPlane(nodeIndex);
        leftBounds.max[axis] = splitPos;
        rightBounds.min[axis] = splitPos;
        if (!FUN_1428ede90(writer, axis, splitPos)) {
            errorFlag = 1;
            return false;
        }
    } else {
        leftBounds.max[axis] = bounds->GetCenter()[axis];
        rightBounds.min[axis] = bounds->GetCenter()[axis];
        writer->buffer->nodes.data[writer->index].header = (axis * 4) | 1;
        writer->buffer->maxIndex = MaxInt(writer->buffer->maxIndex, writer->index);
    }

    int32_t nextParentId;
    if (trees[treeIndex]->GetPresentFlags()[nodeIndex] != 0) {
        int32_t cellId = treeBaseIds[treeIndex] + nodeIndex;
        writer->buffer->nodes.data[writer->index].cellId = cellId;
        nextParentId = cellId;
        cells[cellId].parentCell = parentCellIndex;
        cells[cellId].faceMask = faceMask;
        cells[cellId].maskedFaces = faceMask & filterMask;
    } else {
        writer->buffer->nodes.data[writer->index].cellId = -1;
        nextParentId = parentCellIndex;
    }

    NodeWriter childWriter;
    int32_t childIndex = writer->index + 1;
    TreeBuffer* buf = writer->buffer;
    int32_t neededSize = childIndex + 1;
    int32_t oldSize = buf->nodes.size;
    if (oldSize < neededSize) {
        if (!FUN_1428f38f0(&buf->nodes, neededSize)) {
            buf = 0;
        } else {
            memset(&buf->nodes.data[oldSize], 0, static_cast<size_t>(buf->nodes.size - oldSize) * 4);
        }
    }
    childWriter.buffer = buf;
    childWriter.parent = writer;
    childWriter.index = childIndex;

    int32_t leftRank = FUN_1428e3630(splitData, nodeIndex);
    if (!FUN_1428e83e0(&childWriter, treeIndex, splitData, leftRank * 2 - 1, &leftBounds, nextParentId, leftFaceMask, filterMask)) {
        return false;
    }

    FUN_1428e8880(writer, &childWriter);
    int32_t rightRank = FUN_1428e3630(splitData, nodeIndex);
    if (FUN_1428e83e0(&childWriter, treeIndex, splitData, rightRank * 2, &rightBounds, nextParentId, rightFaceMask, filterMask)) {
        FUN_1428ea2a0(writer);
        return true;
    }

    return false;
}
}   // namespace f4m_1428e83e0

// @f4 0x1428e87f0
namespace f4m_1428e87f0 {
struct Inner_1428e87f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    int32_t capacity;      
};

struct Outer_1428e87f0
{
    Inner_1428e87f0* inner;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;        
};

struct Result_1428e87f0
{
    Inner_1428e87f0* inner;
    Outer_1428e87f0* outer;
    uint32_t count;
};

bool FUN_1428f38f0(void* allocator, int32_t newCapacity);

void FUN_1428e87f0(Outer_1428e87f0* outer, Result_1428e87f0* result)
{
    uint32_t count = outer->count;
    Inner_1428e87f0* inner = outer->inner;
    int32_t oldCapacity = inner->capacity;
    uint32_t newCount = count + 1;
    int32_t required = (int32_t)(newCount + 1);

    if (oldCapacity < required)
    {
        if (!FUN_1428f38f0(&inner->unk08, required))
        {
            inner = 0;
        }
        else
        {
            int32_t grown = inner->capacity;
            int32_t added = grown - oldCapacity;
            memset((char*)inner->unk10 + (int64_t)oldCapacity * 8, 0, (size_t)added * 4);
        }
    }

    result->inner = inner;
    result->count = newCount;
    result->outer = outer;
}
}   // namespace f4m_1428e87f0

// @f4 0x1428e8880
namespace f4m_1428e8880 {
namespace Umbra {

class Allocator;

template <class T>
class Array {
public:
    Allocator* m_allocator;
    T* m_data;
    int32_t m_capacity;
    int32_t m_size;

    bool resize(int32_t newSize);
    int32_t size() const { return m_size; }
    T& operator[](int32_t i) { return m_data[i]; }
    const T& operator[](int32_t i) const { return m_data[i]; }
};

template <class Alloc>
class RuntimeSpatialSubdivision {
public:
    struct Node {
        uint32_t header;
        uint32_t link;
    };

    struct KDSplit {
        uint32_t header;
        uint32_t plane;
    };

    class NodeIterator {
    public:
        RuntimeSpatialSubdivision* m_sd;
        const NodeIterator* m_parent;
        int32_t m_index;

        NodeIterator() : m_sd(0), m_parent(0), m_index(0) {}

        NodeIterator(RuntimeSpatialSubdivision* sd, const NodeIterator* parent, int32_t index)
            : m_sd(sd), m_parent(parent), m_index(index)
        {
            int32_t oldSize = sd->m_nodes.size();
            if (oldSize < index + 1) {
                if (!sd->m_nodes.resize(index + 1)) {
                    m_sd = 0;
                    return;
                }
                memset(&sd->m_nodes[oldSize], 0, (sd->m_nodes.size() - oldSize) * sizeof(uint32_t));
            }
        }

        NodeIterator& operator=(const NodeIterator& other)
        {
            m_sd = other.m_sd;
            m_parent = other.m_parent;
            m_index = other.m_index;
            return *this;
        }

        bool isInlineSplit() const { return (m_sd->m_nodes[m_index].header & 3) == 1; }
        uint32_t getInlineLeftSubtreeSize() const { return m_sd->m_nodes[m_index].header >> 4; }

        const KDSplit& getKDSplit() const
        {
            assert(!isInlineSplit());
            return m_sd->m_splits[m_sd->m_nodes[m_index].header >> 2];
        }

        void getRightChild(NodeIterator& out) const;
    };

    Alloc* m_allocator;
    Array<Node> m_nodes;
    Array<KDSplit> m_splits;
    int32_t m_maxNode;
};

// src: reasoned
template <class Alloc>
void RuntimeSpatialSubdivision<Alloc>::NodeIterator::getRightChild(NodeIterator& out) const
{
    int32_t idx = m_index;
    if (isInlineSplit())
        out = NodeIterator(m_sd, this, idx + 1 + getInlineLeftSubtreeSize());
    else
        out = NodeIterator(m_sd, this, idx + 1 + (getKDSplit().header >> 2));
}

template void RuntimeSpatialSubdivision<Allocator>::NodeIterator::getRightChild(NodeIterator&) const;

} // namespace Umbra
}   // namespace f4m_1428e8880

// @f4 0x1428e8940
namespace f4m_1428e8940 {
namespace Umbra {

typedef unsigned int UINT32;

class Allocator;

template<class T> inline const T& maximum(const T& a, const T& b) { return a >= b ? a : b; }

template <class T>
class Array {
public:
    bool resize(int count);

    T& operator[](int index) { return data[index]; }
    const T& operator[](int index) const { return data[index]; }
    int getSize() const { return size; }
    T* getPtr() const { return data; }

    Allocator* allocator;
    T* data;
    int capacity;
    int size;
};

class Vector3 {
public:
    Vector3() {}
    Vector3(const Vector3& other) {
        xyz[0] = other.xyz[0];
        xyz[1] = other.xyz[1];
        xyz[2] = other.xyz[2];
    }
    float& operator[](int axis) { return xyz[axis]; }
    const float& operator[](int axis) const { return xyz[axis]; }
    float xyz[3];
};

struct AABB {
    Vector3 min;
    Vector3 max;
    void setMax(int axis, float value) { max[axis] = value; }
    void setMin(int axis, float value) { min[axis] = value; }
};

template<class Alloc>
class RuntimeSpatialSubdivision {
public:
    enum NodeType {
        KD_SPLIT = 0,
        MEDIAN_SPLIT = 1,
        LEAF = 2
    };

    struct KDSplit {
        UINT32 axis : 2;
        UINT32 leftSize : 30;
        float splitPos;
    };

    struct Node {
        UINT32 data;
        int value;
    };

    NodeType getType(int idx) const { return (NodeType)(nodes[idx].data & 3); }
    bool isKDSplit(int idx) const { return getType(idx) == KD_SPLIT; }
    bool isMedianSplit(int idx) const { return getType(idx) == MEDIAN_SPLIT; }
    int getKDSplitLeftSize(int idx) const { return (int)(splits[nodes[idx].data >> 2].leftSize); }
    int getMedianSplitLeftSize(int idx) const { return (int)(nodes[idx].data >> 4); }

    struct Constructor {
    private:
        Constructor(RuntimeSpatialSubdivision& s, Constructor* p, int i)
            : tree(&s), parent(p), index(i)
        {
            if (s.nodes.getSize() < i + 1) {
                int size = s.nodes.getSize();
                if (!s.nodes.resize(i + 1)) {
                    this->tree = 0;
                    return;
                }
                memset(s.nodes.getPtr() + size, 0, (s.nodes.getSize() - size) * sizeof(unsigned int));
            }
        }
        Constructor(const Constructor&);
        Constructor& operator=(const Constructor& other) {
            tree = other.tree;
            parent = other.parent;
            index = other.index;
            return *this;
        }
    public:
        Constructor() : tree(0), parent(0), index(0) {}
        ~Constructor() {}
        bool isOk() { return tree != NULL; }
        void medianSplit(int axis) {
            tree->nodes[index].data = MEDIAN_SPLIT | (axis << 2);
            tree->lastNode = maximum(index, tree->lastNode);
        }
        bool FUN_1428ede90(int axis, float position);
        void FUN_1428ea2a0();
        void innerValue(int value) { tree->nodes[index].value = value; }
        void constructLeft(Constructor& c) {
            c = Constructor(*tree, this, index + 1);
        }
        void constructRight(Constructor& c) {
            if (tree->isMedianSplit(index))
                c = Constructor(*tree, this, index + 1 + tree->getMedianSplitLeftSize(index));
            else
                c = Constructor(*tree, this, index + 1 + tree->getKDSplitLeftSize(index));
        }

        RuntimeSpatialSubdivision* tree;
        Constructor* parent;
        int index;
        int parentAxis;
    };

    Alloc* allocator;
    Array<Node> nodes;
    Array<KDSplit> splits;
    int lastNode;
};

class ImpTome;

class DataArray {
public:
    const void* base;
    unsigned int offset;
    int elementSize;
    int count;
};

class KDTree {
public:
    int numNodes;
    const unsigned int* nodes;
    const unsigned int* lookup;
    DataArray splits;
};

class RuntimeTomeGenerator {
    typedef RuntimeSpatialSubdivision<Allocator>::Constructor Constructor;

public:
    bool constructSubtrees(int* inputNodes, int n, Constructor& c, const AABB& bounds,
                           int axis, float splitPos, bool isMedian, UINT32 exitPortalMask);

private:
    int FUN_1428f4b80(int axis, float position, int* indices, int count);
    bool constructTopLevel(Constructor& node, const AABB& bounds, int* indices, int count, unsigned int faces);

    enum ErrorCode { OK = 0, OUT_OF_MEMORY = 1 };

    struct GeneratorTile;
    struct EmptyTile;
    struct ExternalPortal;

    Allocator* allocator;
    Allocator* temporaryAllocator;
    DataArray input;
    void* output;
    size_t outputSize;
    DataArray generatedData;
    unsigned int flags;
    const ImpTome** tomes;
    int tomeCount;
    Array<GeneratorTile> tiles;
    AABB requestedBounds;
    AABB totalBounds;
    Array<int> tileIndices;
    Array<int> tileMap;
    Array<EmptyTile> emptyTiles;
    Array<ExternalPortal> externalPortals;
    int numCells;
    bool hasEmptyTiles;
    KDTree emptyTree;
    unsigned char generationWorkspace[288];
    ErrorCode error;
};

// src: reasoned from Umbra 3 SDK RuntimeTomeGenerator::constructSubtrees
bool RuntimeTomeGenerator::constructSubtrees(int* inputNodes, int n, Constructor& c, const AABB& bounds,
                                             int axis, float splitPos, bool isMedian, UINT32 exitPortalMask)
{
    if (!c.isOk()) {
        error = OUT_OF_MEMORY;
        return false;
    }

    int nLeft = FUN_1428f4b80(axis, splitPos, inputNodes, n);

    if (isMedian)
        c.medianSplit(axis);
    else
    if (!c.FUN_1428ede90(axis, splitPos)) {
        error = OUT_OF_MEMORY;
        return false;
    }

    c.innerValue(-1);

    AABB boundsLeft(bounds);
    AABB boundsRight(bounds);
    boundsLeft.setMax(axis, splitPos);
    boundsRight.setMin(axis, splitPos);

    int leftMask = exitPortalMask & ~(1 << (axis * 2 + 1));
    int rightMask = exitPortalMask & ~(1 << (axis * 2));

    Constructor c2;
    c.constructLeft(c2);
    if (!constructTopLevel(c2, boundsLeft, inputNodes, nLeft, leftMask))
        return false;

    c.constructRight(c2);
    if (!constructTopLevel(c2, boundsRight, inputNodes + nLeft, n - nLeft, rightMask))
        return false;

    c.FUN_1428ea2a0();
    return true;
}

} // namespace Umbra
}   // namespace f4m_1428e8940

// @f4 0x1428e8c40
namespace f4m_1428e8c40 {
namespace Umbra
{
    class Allocator // src: PDB 1.10.155
    {
    public:
        virtual ~Allocator();
        virtual void* allocate(unsigned __int64 size, const char* name) = 0;
        virtual void deallocate(void* ptr) = 0;
    };

    struct Vector3
    {
        float x, y, z;
        Vector3 operator-(const Vector3& v) const
        {
            Vector3 r;
            r.x = x - v.x;
            r.y = y - v.y;
            r.z = z - v.z;
            return r;
        }
        float length2() const { return x * x + y * y + z * z; }
    };
    struct AABB // src: PDB 1.10.155
    {
        float minimum[3];
        float maximum[3];
        Vector3 extent() const
        {
            Vector3 r;
            r.x = maximum[0] - minimum[0];
            r.y = maximum[1] - minimum[1];
            r.z = maximum[2] - minimum[2];
            return r;
        }
    };

    struct ConstructorEntry // src: PDB 1.10.155
    {
        int first;
        int second;
    };

    struct ConstructorData // src: PDB 1.10.155
    {
        uint8_t unknown000[0x10];
        ConstructorEntry* entries;
        uint8_t unknown018[0x20];
        int highest;
    };

    template <class TAllocator>
    class RuntimeSpatialSubdivision // src: PDB 1.10.155
    {
    public:
        struct Constructor
        {
            ConstructorData* data;
            uint8_t unknown008[8];
            int index;
        };
    };

    class KDTree // src: PDB 1.10.155
    {
    };

    class GeneratorTree : public KDTree // src: PDB 1.10.155
    {
    public:
        uint8_t unknown000[0x54];
        float values[6];
        uint8_t unknown06c[0x4];
    };

    struct NodeRecord // src: PDB 1.10.155
    {
        uint8_t unknown000[0x14];
        AABB bounds;
    };
}

struct BoundsRecord // src: PDB 1.10.155
{
    Umbra::AABB bounds;
    int parent;
    unsigned int level;
    void* next;
    void* previous;
};

struct BoundsRecordArray // src: PDB 1.10.155
{
    void* allocator;
    BoundsRecord* data;
    int capacity;
    int size;

    bool pushBack(BoundsRecord& record);
};

template <class T>
inline const T& max2(const T& a, const T& b)
{
    return a >= b ? a : b;
}

namespace Umbra
{
    void FUN_1428ea2a0(RuntimeSpatialSubdivision<Allocator>::Constructor* constructor);

    class RuntimeTomeGenerator // src: PDB 1.10.155 0x1428e8c40
    {
    private:
        bool constructTopLevel(RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, const AABB& bounds, int* pIndex, int mode, unsigned int level);
        bool FUN_1428e8940(int* pIndex, int mode, RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, const AABB& bounds, int axis, float split, bool useSplit, unsigned int level);
        GeneratorTree FUN_1428ec810(int index);
        bool FUN_1428e83e0(RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, int index, KDTree& tree, int zero, const AABB& bounds, int minusOne, unsigned int sixtyThree, unsigned int level);
    public:
        bool selectSplit(const int* pIndex, int mode, const AABB& bounds, int axis, float& split, bool& useSplit);

    public:
        uint8_t unknown000[0x58];
        NodeRecord** records;
        uint8_t unknown060[0x1c];
        int seed;
        uint8_t unknown080[0x60];
        BoundsRecordArray boundsRecords;
        uint8_t unknown0f8[0x170];
        int failed;
    };
}

bool Umbra::RuntimeTomeGenerator::constructTopLevel(RuntimeSpatialSubdivision<Allocator>::Constructor& constructor, const AABB& bounds, int* pIndex, int mode, unsigned int level)
{
    if (constructor.data == 0)
    {
        failed = 1;
        return false;
    }

    if (mode == 0)
    {
        BoundsRecord record;
        record.bounds.minimum[0] = bounds.minimum[0];
        record.bounds.minimum[1] = bounds.minimum[1];
        record.bounds.minimum[2] = bounds.minimum[2];
        record.parent = -1;
        record.level = level;
        record.next = 0;
        record.previous = 0;
        record.bounds.maximum[0] = bounds.maximum[0];
        record.bounds.maximum[1] = bounds.maximum[1];
        record.bounds.maximum[2] = bounds.maximum[2];
        boundsRecords.pushBack(record);

        int value = seed + boundsRecords.size - 1;
        constructor.data->entries[constructor.index].first = value * 4 | 2;
        constructor.data->highest = max2(constructor.index, constructor.data->highest);
        constructor.data->entries[constructor.index].second = value;
        FUN_1428ea2a0(&constructor);
        return true;
    }

    if (mode == 1)
    {
        const NodeRecord* node = records[*pIndex];
        AABB other = node->bounds;
        Vector3 gap = bounds.extent() - other.extent();
        float gapX = gap.x, gapY = gap.y, gapZ = gap.z;
        if (gap.length2() > 0.0f)
        {
            int axis;
            if (gapX >= gapY)
                axis = gapX >= gapZ ? 0 : 2;
            else
                axis = gapY >= gapZ ? 1 : 2;
            float split = bounds.maximum[axis] > other.maximum[axis] ? other.maximum[axis] : other.minimum[axis];
            return FUN_1428e8940(pIndex, 1, constructor, bounds, axis, split, false, level) ? true : false;
        }

        GeneratorTree tree = FUN_1428ec810(*pIndex);
        return FUN_1428e83e0(constructor, *pIndex, tree, 0, bounds, -1, 63, level) ? true : false;
    }

    int attempt = 0;
    int axis = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (bounds.maximum[i] - bounds.minimum[i] >= bounds.maximum[axis] - bounds.minimum[axis])
            axis = i;
    }

    for (; attempt < 3; ++attempt)
    {
        int candidateAxis = (axis + attempt) % 3;
        bool useSplit = true;
        float split = 0.0f;
        if (selectSplit(pIndex, mode, bounds, candidateAxis, split, useSplit) &&
            FUN_1428e8940(pIndex, mode, constructor, bounds, candidateAxis, split, useSplit, level))
            return true;
    }
    return false;
}
}   // namespace f4m_1428e8c40

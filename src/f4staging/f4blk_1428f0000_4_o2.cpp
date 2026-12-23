// src/f4staging/f4blk_1428f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include <emmintrin.h>

// @f4 0x1428f4420
namespace f4m_1428f4420 {
struct WriteBlock {
  unsigned char *start, *cursor, *end;
};
struct SectionOffsets {
  int start, cursor;
};
struct PortalWriter {
  void *allocator;
  SectionOffsets sections[16];
  int section;
  bool pending;
  char state[11];
  WriteBlock *blocks;
  int capacity, blockCount;

  void *allocate(size_t bytes, unsigned &offset) {
    unsigned size = (static_cast<unsigned>(bytes) + 15) & ~15u;
    WriteBlock &block = blocks[blockCount - 1];
    void *result = block.cursor;
    memset(result, 0, size);
    block.cursor += size;
    offset = sections[section].cursor - sections[section].start;
    sections[section].cursor += size;
    return result;
  }
};

struct TaggedNode {
  unsigned kind : 2;
  unsigned index : 30;
  unsigned data;
};
struct TreeSource {
  void *nodeStorage[2];
  TaggedNode *nodes;
  void *planeStorage[2];
  TaggedNode *planes;
};
struct TreeHeader {
  unsigned flags : 5;
  unsigned nodeCount : 27;
  unsigned nodeOffset, treeInfo;
  int planeCount;
  unsigned planeOffset;
};
struct CellList;
struct Bounds;
extern void FUN_1428ed610(TreeSource *, int, int &, int &);
extern size_t FUN_1428e28f0(int);
extern bool FUN_1428f2dd0(PortalWriter *, size_t, unsigned);
extern bool FUN_1428f3cc0(TreeSource *, int &, unsigned *, unsigned *,
                          CellList *, const Bounds &);
static inline int treeWords(int nodes) {
  return ((nodes * 2 + 31) >> 5) +
         (static_cast<int>(FUN_1428e28f0(nodes)) >> 2);
}
bool FUN_1428f4420(TreeSource *source, PortalWriter *writer, TreeHeader *out,
                   CellList *cells, unsigned **nodeOut, unsigned **planeOut,
                   const Bounds &bounds) {
  int nodes = 0, planes = 0;
  switch (source->nodes[0].kind) {
  case 0:
    nodes = planes = 1;
    FUN_1428ed610(source, 1, nodes, planes);
    FUN_1428ed610(
        source,
        (source->planes[static_cast<int>(source->nodes[0].index)].index) + 1,
        nodes, planes);
    break;
  case 1:
    nodes = 1;
    FUN_1428ed610(source, 1, nodes, planes);
    FUN_1428ed610(source, (source->nodes[0].index >> 2) + 1, nodes, planes);
    break;
  case 2:
    nodes = 1;
    break;
  }
  int words = treeWords(nodes);
  size_t nodeBytes = sizeof(unsigned) * words;
  size_t planeBytes = sizeof(unsigned) * nodes;
  if (!FUN_1428f2dd0(writer, nodeBytes + planeBytes + 32, 65536))
    return false;
  unsigned *nodeData =
      static_cast<unsigned *>(writer->allocate(nodeBytes, out->nodeOffset));
  unsigned *planeData =
      static_cast<unsigned *>(writer->allocate(planeBytes, out->planeOffset));
  writer->pending = false;
  if (nodeOut)
    *nodeOut = nodeData;
  if (planeOut)
    *planeOut = planeData;
  nodes = 0;
  if (!FUN_1428f3cc0(source, nodes, nodeData, planeData, cells, bounds))
    return false;
  out->nodeCount = nodes;
  out->planeCount = nodes;
  return true;
}
}   // namespace f4m_1428f4420

// @f4 0x1428f46b0
namespace f4m_1428f46b0 {
struct WriteBlock {
    unsigned char *start, *cursor, *end;
};
struct SectionOffsets {
    int start, cursor;
};
struct PortalWriter {
    void *allocator;
    SectionOffsets sections[16];
    int section;
    bool pending;
    char state[11];
    WriteBlock *blocks;
    int capacity, blockCount;

    void *allocate(size_t bytes, unsigned &offset) {
        unsigned size = (static_cast<unsigned>(bytes) + 15) & ~15u;
        WriteBlock &block = blocks[blockCount - 1];
        void *result = block.cursor;
        memset(result, 0, size);
        block.cursor += size;
        offset = sections[section].cursor - sections[section].start;
        sections[section].cursor += size;
        return result;
    }
};

struct Vec3 {
    float c[3];
    void set(const Vec3 &p) {
        c[0] = p.c[0];
        c[1] = p.c[1];
        c[2] = p.c[2];
    }
};
struct Bounds {
    Vec3 low, high;
};
struct CellRecord {
    unsigned metadata[2];
    int selectedIndex;
    unsigned fields[9];
};
struct ExtendedCell {
    unsigned metadata[6];
    int selectedIndex;
    unsigned fields[5];
};
struct NodeData {
    const unsigned *nodes, *prefix;
    NodeData() {}
    NodeData(int n, const unsigned *bits) : nodes(bits), prefix(bits + unsigned((2 * n + 31) >> 5)) {}
};
struct TreeView {
    int nodeCount;
    NodeData data;
    struct PlaneArray {
        const unsigned *base;
        int offset, elementSize, count;
    } planes;
    TreeView(int n, const unsigned *bits, const PlaneArray &array) {
        nodeCount = n;
        data = NodeData(n, bits);
        planes = array;
    }
};
struct CellList {
    void *allocator;
    int *data;
    int capacity, count;
};
struct TreeHeader {
    unsigned flags : 5;
    unsigned nodeCount : 27;
    unsigned nodeOffset, treeInfo;
    int planeCount;
    unsigned planeOffset;
};
struct TileOutput {
    char header[0x2c];
    TreeHeader treeHeader;
    char sections[0x94 - 0x40];
    int depth;
    unsigned visibilityOffset;
};
struct TileBuilder {
    char context[0x20];
    TreeView tree;
    char tables[0x70 - 0x50];
    CellRecord *cells;
    int capacity, count;
    char construction[0x98 - 0x80];
    Bounds bounds;
    char buildArgs[0xc8 - 0xb0];
    CellList selected;
    void *extraAllocator;
    ExtendedCell *extra;
    char extraState[0x110 - 0xf0];
    int selectedCount;
    char work[0x1b0 - 0x114];
    PortalWriter writer;
    char outputState[0x268 - 0x258];
    int error;
};
struct TreeSource;
extern bool FUN_1428f4420(TreeSource *, PortalWriter *, TreeHeader *, CellList *, unsigned **, unsigned **,
                          const Bounds &);
extern int FUN_1428e29d0(TreeView *);
extern void FUN_1428e2c70(TreeView *, void *, int);
extern bool FUN_1428f2dd0(PortalWriter *, size_t, unsigned);
bool FUN_1428f46b0(TileBuilder *builder, TreeSource *source, TileOutput *out) {
    {
        Bounds bounds;
        bounds.low.set(builder->bounds.low);
        unsigned *nodes = 0, *planeData = 0;
        bounds.high.set(builder->bounds.high);
        if (!FUN_1428f4420(source, &builder->writer, &out->treeHeader, &builder->selected, &nodes, &planeData,
                           bounds)) {
            builder->error = 1;
            return false;
        }
        builder->selectedCount = builder->selected.count;
        for (int i = 0; i < builder->count; ++i)
            builder->cells[i].selectedIndex = -1;
        for (int i = 0; i < builder->selectedCount; ++i) {
            int index = builder->selected.data[i];
            if (index >= 0) {
                if (index >= builder->count)
                    builder->extra[index - builder->count].selectedIndex = i;
                else
                    builder->cells[index].selectedIndex = i;
            }
        }
        TreeView::PlaneArray planes;
        planes.base = planeData - 1;
        planes.offset = 4;
        planes.elementSize = 4;
        planes.count = out->treeHeader.planeCount;
        int count = out->treeHeader.nodeCount;
        builder->tree = TreeView(count, nodes, planes);
    }
    int depth = FUN_1428e29d0(&builder->tree);
    int bytes = ((builder->selectedCount * depth + 31) >> 5) * 4;
    if (!FUN_1428f2dd0(&builder->writer, bytes + 16, 65536)) {
        builder->error = 1;
        return false;
    }
    void *data = builder->writer.allocate(bytes, out->visibilityOffset);
    memset(data, 0, ((builder->selectedCount * depth + 31) >> 5) * sizeof(unsigned));
    FUN_1428e2c70(&builder->tree, data, depth);
    builder->writer.pending = false;
    out->depth = depth;
    return true;
}
}   // namespace f4m_1428f46b0

// @f4 0x1428f4a10
namespace f4m_1428f4a10 {
struct Holder_1428f4a10 {
    void* value;
};
void* FUN_1428e39d0();

// Stores the value, or FUN_1428e39d0's default when it is null.
void FUN_1428f4a10(Holder_1428f4a10* holder, void* value)
{
    holder->value = value;
    if (!value) {
        holder->value = FUN_1428e39d0();
    }
}
}   // namespace f4m_1428f4a10

// @f4 0x1428f4b80
namespace f4m_1428f4b80 {
struct Item_1428f4b80
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    float values[1];                         
};

struct Table_1428f4b80
{
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    uint64_t unk30;                          
    uint64_t unk38;                          
    uint64_t unk40;                          
    uint64_t unk48;                          
    uint64_t unk50;                          
    Item_1428f4b80** items;                  
};

int FUN_1428f4b80(Table_1428f4b80* table, int valueIndex, float threshold, int* order, int count)
{
    const int64_t total = count;
    int kept = 0;
    int64_t readIndex = 0;
    int64_t writeIndex = 0;

    for (; readIndex < total; ++readIndex)
    {
        Item_1428f4b80* item = table->items[order[readIndex]];
        const int id = order[readIndex];
        if (threshold >= item->values[valueIndex])
        {
            if (readIndex != writeIndex)
            {
                const int other = order[writeIndex];
                order[readIndex] = other;
                order[writeIndex] = id;
            }
            ++kept;
            ++writeIndex;
        }
    }

    return kept;
}
}   // namespace f4m_1428f4b80

// @f4 0x1428f4ce0
namespace f4m_1428f4ce0 {
namespace Umbra {

class Vector2i {
public:
    int i;
    int j;

    Vector2i(int x, int y) : i(x), j(y) {}
};

class AABB2i {
public:
    Vector2i m_mn;
    Vector2i m_mx;

    void set(const Vector2i& mn, const Vector2i& mx) {
        m_mn = mn;
        m_mx = mx;
    }
};

// src: reasoned (Umbra unit alphabetical order between split and testBit, inverse of load at 0x1428edfb0; inlined in 0x1428eeea0 and 0x1428efb40)
void store(AABB2i& dst, const __m128i& mn, const __m128i& mx) {
    __declspec(align(16)) int lo[4] = { 0, 0, 0, 0 };
    __declspec(align(16)) int hi[4] = { 0, 0, 0, 0 };
    _mm_store_si128(reinterpret_cast<__m128i*>(lo), mn);
    _mm_store_si128(reinterpret_cast<__m128i*>(hi), mx);
    dst.set(Vector2i(lo[0], lo[1]), Vector2i(hi[0], hi[1]));
}

} // namespace Umbra
}   // namespace f4m_1428f4ce0

// @f4 0x1428f4d50
namespace f4m_1428f4d50 {
static inline __m128i SimdMaxEpi32(__m128i a, __m128i b)
{
    __m128i mask = _mm_cmpgt_epi32(a, b);
    return _mm_or_si128(_mm_and_si128(mask, a), _mm_andnot_si128(mask, b));
}

static inline __m128i SimdMinEpi32(__m128i a, __m128i b)
{
    __m128i mask = _mm_cmpgt_epi32(a, b);
    return _mm_or_si128(_mm_and_si128(mask, b), _mm_andnot_si128(mask, a));
}

// src: reasoned name
bool BoxesOverlapI32(__m128i aMin, __m128i aMax, __m128i bMin, __m128i bMax)
{
    __m128i lo = SimdMaxEpi32(aMin, bMin);
    __m128i hi = SimdMinEpi32(aMax, bMax);
    return _mm_movemask_epi8(_mm_cmpgt_epi32(lo, hi)) == 0;
}
}   // namespace f4m_1428f4d50

// @f4 0x1428f4db0
namespace f4m_1428f4db0 {
namespace Umbra
{
template <class T> class UnionFind
{
 public:
    int FUN_1428ec770(const T& key);

    int find(const T& key)
    {
        int index = FUN_1428ec770(key);
        int root = index;
        while (m_parents[root] != root && m_parents[root] != -1)
            root = m_parents[root];
        while (index != root)
        {
            int next = m_parents[index];
            m_parents[index] = root;
            index = next;
        }
        return root;
    }

    void unionSets(const T& a, const T& b);

 private:
    unsigned char m_reserved0[0x38];
    int* m_parents;
    unsigned char m_reserved1[0x10];
    int* m_ranks;
};

template <class T> void UnionFind<T>::unionSets(const T& first, const T& second)
{
    int a = find(first);
    int b = find(second);
    if (m_ranks[a] < m_ranks[b])
    {
        m_parents[a] = b;
        m_parents[b] = -1;
    }
    else if (m_ranks[a] > m_ranks[b])
    {
        m_parents[a] = -1;
        m_parents[b] = a;
    }
    else if (a != b)
    {
        m_parents[a] = b;
        m_parents[b] = -1;
        m_ranks[b]++;
    }
}

// src: PDB 1.10.155 0x1428f4db0 (Umbra::UnionFind<unsigned int>::unionSets); shape from the CK twin 0x142c442d0
template void UnionFind<unsigned int>::unionSets(const unsigned int& first, const unsigned int& second);
}
}   // namespace f4m_1428f4db0

// @f4 0x1428f4f60
namespace f4m_1428f4f60 {
// The count bits starting at bit index of the word array (the field may span two words).
uint32_t FUN_1428f4f60(const uint32_t* words, int index, uint32_t count)
{
    uint32_t word = index >> 5;
    uint32_t shift = index & 0x1F;
    return ((~((1 << (0x1F - shift)) - 1) & (words[word + 1] << (0x20 - shift))) | (words[word] >> shift)) & ((1 << count) - 1);
}
}   // namespace f4m_1428f4f60

// src/f4staging/f4blk_1428e0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <string.h>

// @f4 0x1428e9150
namespace f4m_1428e9150 {
struct Item_1428e9150
{
    struct Head
    {
        uint32_t a;
        uint32_t b;
        uint32_t c;
    } head;                 // +0x00
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
};

void FUN_1428e9150(Item_1428e9150* dest, Item_1428e9150* src, int count)
{
    int64_t remaining = count;
    if (count <= 0)
        return;
    int i = 0;
    do
    {
        dest[i].head = src[i].head;
        dest[i].unk0c = src[i].unk0c;
        dest[i].unk10 = src[i].unk10;
        dest[i].unk14 = src[i].unk14;
        dest[i].unk18 = src[i].unk18;
        dest[i].unk1c = src[i].unk1c;
        dest[i].unk20 = src[i].unk20;
        dest[i].unk28 = src[i].unk28;
        ++i;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_1428e9150

// @f4 0x1428e91c0
namespace f4m_1428e91c0 {
// src: reasoned names from the record's copy layout
#pragma pack(push, 4)
struct CopyRecord
{
    uint32_t header;
    uint32_t prefix;
    uint64_t payloadLow;
    uint64_t payloadHigh;
    uint32_t suffix;
};
#pragma pack(pop)

// src: reasoned parameter names from the direction and count of the copies
void FUN_1428e91c0(CopyRecord* destination, const CopyRecord* source, int count)
{
    for (int index = 0; index < count; ++index)
    {
        // Q14: Address selected fields from the end of the current record.
        CopyRecord* const next = destination + (index + 1);
        const CopyRecord* const sourceNext = source + (index + 1);
        destination[index].header = source[index].header;
        destination[index].prefix = source[index].prefix;
        destination[index].payloadLow = source[index].payloadLow;
        next[-1].payloadHigh = sourceNext[-1].payloadHigh;
        destination[index].suffix = source[index].suffix;
    }
}
}   // namespace f4m_1428e91c0

// @f4 0x1428e9210
namespace f4m_1428e9210 {
struct Element_1428e9210 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
    uint64_t f;
};

// Copies count 48-byte elements.
void FUN_1428e9210(Element_1428e9210* destination, const Element_1428e9210* source, int count)
{
    for (int i = 0; i < count; ++i) {
        destination[i] = source[i];
    }
}
}   // namespace f4m_1428e9210

// @f4 0x1428e9260
namespace f4m_1428e9260 {
struct Element_1428e9260 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

// Copies count 24-byte elements.
void FUN_1428e9260(Element_1428e9260* destination, const Element_1428e9260* source, int count)
{
    for (int i = 0; i < count; ++i) {
        destination[i] = source[i];
    }
}
}   // namespace f4m_1428e9260

// @f4 0x1428e92a0
namespace f4m_1428e92a0 {
void FUN_1428e92a0(void* destination,const void* source,int count) { const unsigned __int64* s=static_cast<const unsigned __int64*>(source); unsigned __int64* d=static_cast<unsigned __int64*>(destination); for(int i=0;i<count;++i) d[i]=s[i]; }
}   // namespace f4m_1428e92a0

// @f4 0x1428e92d0
namespace f4m_1428e92d0 {
void FUN_1428e92d0(void* destination,const void* source,int count) { const unsigned __int64* s=static_cast<const unsigned __int64*>(source); unsigned __int64* d=static_cast<unsigned __int64*>(destination); for(int i=0;i<count;++i) d[i]=s[i]; }
}   // namespace f4m_1428e92d0

// @f4 0x1428e9300
namespace f4m_1428e9300 {
// Reasoned: copies count 32-bit values.
void FUN_1428e9300(uint32_t* dst, const uint32_t* src, int32_t count)
{
    for (int32_t i = 0; i < count; ++i)
        dst[i] = src[i];
}
}   // namespace f4m_1428e9300

// @f4 0x1428e9330
namespace f4m_1428e9330 {
struct Element_1428e9330 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

// Copies count 16-byte elements.
void FUN_1428e9330(Element_1428e9330* destination, const Element_1428e9330* source, int count)
{
    for (int i = 0; i < count; ++i) {
        destination[i] = source[i];
    }
}
}   // namespace f4m_1428e9330

// @f4 0x1428e9370
namespace f4m_1428e9370 {
// Does nothing (an empty override or callback).
void FUN_1428e9370()
{
}
}   // namespace f4m_1428e9370

// @f4 0x1428e9a80
namespace f4m_1428e9a80 {
template <class T> static const T &lesser(const T &a, const T &b) { return a <= b ? a : b; }
template <class T> static const T &greater(const T &a, const T &b) { return a >= b ? a : b; }
struct Point3 {
    float v[3];
    float &operator[](int i) { return v[i]; }
    const float &operator[](int i) const { return v[i]; }
    Point3(float a, float b, float c) {
        v[0] = a;
        v[1] = b;
        v[2] = c;
    }
};
struct Bounds3 {
    Point3 low, high;
    void grow(const Bounds3 &box) {
        low = Point3(lesser(low[0], box.low[0]), lesser(low[1], box.low[1]),
                     lesser(low[2], box.low[2]));
        high = Point3(greater(high[0], box.high[0]), greater(high[1], box.high[1]),
                      greater(high[2], box.high[2]));
    }
};
struct VisibilityTile {
    Bounds3 bounds;
    unsigned directory[7];
    unsigned short cells;
};
struct TileEntry {
    VisibilityTile *tile;
    unsigned properties[10];
};
struct TileArray {
    void *allocator;
    TileEntry *entries;
    int capacity, count;
};
struct VisibilityTome {
    unsigned header[16];
    int objects;
    unsigned offsets[9];
    int clusters;
    unsigned layout[4];
    int hierarchySize;
    int peak() const { return hierarchySize; }
};
struct CollectionStats {
    int objects, maxCells, clusters, maxHierarchy;
};

void FUN_1428e9a80(const VisibilityTome *const *tomes, int count, const TileArray &tiles,
                   CollectionStats &stats) {
    stats.objects = 0;
    stats.maxCells = 1;
    stats.clusters = 0;
    stats.maxHierarchy = 1;
    Bounds3 bounds = {Point3(FLT_MAX, FLT_MAX, FLT_MAX), Point3(-FLT_MAX, -FLT_MAX, -FLT_MAX)};

    for (int i = 0; i < tiles.count; ++i) {
        const VisibilityTile *tile = tiles.entries[i].tile;
        if (tile) {
            Bounds3 box = tile->bounds;
            bounds.grow(box);
            stats.maxCells = greater(stats.maxCells, int(tile->cells));
        }
    }
    for (int i = 0; i < count; ++i) {
        stats.maxHierarchy = greater(stats.maxHierarchy, tomes[i]->peak());
        stats.objects += tomes[i]->objects;
        stats.clusters += tomes[i]->clusters;
    }
}
}   // namespace f4m_1428e9a80

// @f4 0x1428e9d40
namespace f4m_1428e9d40 {
namespace Umbra {
class OutOfMemoryException
{
public:
    char m_pad;
};

extern const unsigned char DAT_1436c50d0[];
// Raises the exception without returning to the caller.
__declspec(noreturn) void FUN_142937684(void* exceptionObject, const void* throwInfo);

class Allocator {
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* info);
    virtual void deallocate(void* memory);
};

template<class T>
struct Array {
    Allocator* allocator;
    T* data;
    int capacity;
    int size;

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    // Resizes the array; a shrink to an exact size reallocates.
    bool update(int newSize, bool allowShrink, bool exact)
    {
        if (newSize > capacity || (allowShrink && newSize < capacity))
        {
            OutOfMemoryException exception;

            int newCapacity = exact ? newSize : max2(16, newSize * 2);

            void* memory = allocator->allocate(newCapacity * sizeof(T) + 16, 0);
            if (memory == 0)
            {
                exception = OutOfMemoryException();
                FUN_142937684(&exception, DAT_1436c50d0);
            }

            *(int*)memory = newCapacity;
            T* newData = (T*)((char*)memory + 16);
            capacity = newCapacity;

            if (newData != 0)
            {
                if (data != 0)
                    allocator->deallocate((char*)data - 16);
                data = newData;
            }
        }
        size = newSize;
        return true;
    }
};

class RuntimeStructBuilder {
public:
    struct HeapBlock {
        unsigned char* begin;
        unsigned char* end;
        unsigned capacity;

        unsigned used() const { return static_cast<unsigned>(end - begin); }
    };

    struct OffsetRange {
        unsigned begin;
        unsigned end;
    };

    Allocator* allocator;
    OffsetRange ranges[16]; // Indexed by depth when allocating space within a block.
    int depth;
    bool reserved;
    bool singleBlock;
    Array<HeapBlock> blocks;

    unsigned char* finish(Allocator* resultAllocator);
};
}

void FUN_1428e7440(Umbra::RuntimeStructBuilder* builder);

// Allocates size bytes aligned to 16, with the offset back to the allocation stored before them.
static __forceinline unsigned char* allocAligned16(Umbra::Allocator* a, size_t size)
{
    unsigned char* allocation = static_cast<unsigned char*>(a->allocate(size + 20, 0));
    if (!allocation)
        return 0;
    unsigned char* result = reinterpret_cast<unsigned char*>((reinterpret_cast<uintptr_t>(allocation) + 19) & ~uintptr_t(15));
    reinterpret_cast<unsigned*>(result)[-1] = static_cast<unsigned>(result - allocation);
    return result;
}

// src: reasoned, returns the contents of the builder as one aligned allocation.
unsigned char* Umbra::RuntimeStructBuilder::finish(Allocator* resultAllocator)
{
    if (singleBlock) {
        unsigned char* result = blocks.data[0].begin;
        FUN_1428e7440(this);
        return result;
    }

    size_t total = 0;
    for (int i = 0; i < blocks.size; ++i)
        total += blocks.data[i].used();
    if (!total)
        return 0;

    unsigned char* result = allocAligned16(resultAllocator, total);
    if (!result)
        return 0;

    unsigned char* dest = result;
    for (int i = 0; i < blocks.size; ++i) {
        memcpy(dest, blocks.data[i].begin, blocks.data[i].used());
        dest += blocks.data[i].used();
        unsigned char* source = blocks.data[i].begin;
        Allocator* a = allocator;
        if (source)
            a->deallocate(source - reinterpret_cast<unsigned*>(source)[-1]);
    }

    blocks.update(0, false, true);
    return result;
}
}   // namespace f4m_1428e9d40

// @f4 0x1428e9f20
namespace f4m_1428e9f20 {
struct Vec3 {
  float c[3];
  Vec3() {}
  Vec3(float x, float y, float z) {
    c[0] = x;
    c[1] = y;
    c[2] = z;
  }
  Vec3(const Vec3 &p) {
    c[0] = p.c[0];
    c[1] = p.c[1];
    c[2] = p.c[2];
  }
};
struct Bounds {
  Vec3 low, high;
  Vec3 center() const {
    return Vec3((high.c[0] + low.c[0]) * 0.5f, (high.c[1] + low.c[1]) * 0.5f,
                (high.c[2] + low.c[2]) * 0.5f);
  }
};
template <typename T> struct PackedArray {
  const char *base;
  unsigned offset;
  int capacity, count;
  const T &operator[](int i) const {
    return reinterpret_cast<const T *>(base + offset)[i];
  }
};
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  PackedArray<float> planes;
  unsigned axis(int index) const {
    return (nodes[static_cast<__int64>(index * 2) >> 5] >> ((index & 15) * 2)) &
           3;
  }
  float split(int index) const { return planes[index]; }
};
struct Tile {
  const Bounds *bounds;
  int node;
  char detail[36];
};
struct Cell {
  int owner;
  char detail[28];
};
struct SpatialIndex {
  char state[0x70];
  Tile *tiles;
  int capacity, count;
  char lookupState[0x50];
  int *nodeToTile;
  char cellState[0x188];
  Cell *cells;
  Bounds FUN_1428ec220(int tileIndex) const;
};
struct NodeList;
extern void FUN_1428f1d80(NodeList *, const int &);
extern int FUN_1428e3630(const SplitTree *, int);

void FUN_1428e9f20(const SpatialIndex *index, NodeList *result,
                   const SplitTree *tree, int node, const Bounds &region,
                   int tile) {
  {
    Bounds target = index->FUN_1428ec220(tile);
    int inclusive = 0, strict = 0;
    for (int axis = 0; axis < 3; ++axis) {
      if (target.high.c[axis] >= region.low.c[axis] &&
          region.high.c[axis] >= target.low.c[axis])
        ++inclusive;
      if (target.high.c[axis] > region.low.c[axis] &&
          region.high.c[axis] > target.low.c[axis])
        ++strict;
    }
    if (inclusive != 3 || strict < 2)
      return;
  }
  int owner = index->nodeToTile[node];
  if (owner >= 0 && owner < index->count && tile < index->count &&
      index->cells[node].owner == index->cells[index->tiles[tile].node].owner)
    return;
  int axis = tree->axis(node);
  if (axis == 3) {
    int leaf = node;
    if (owner != tile && (tile >= index->count || owner >= index->count ||
                          index->cells[node].owner !=
                              index->cells[index->tiles[tile].node].owner))
      FUN_1428f1d80(result, leaf);
    return;
  }
  int right = 2 * FUN_1428e3630(tree, node);
  int left = right - 1;
  float plane =
      node < tree->planes.count ? tree->split(node) : region.center().c[axis];
  Bounds low = region, high = region;
  low.high.c[axis] = plane;
  high.low.c[axis] = plane;
  FUN_1428e9f20(index, result, tree, left, low, tile);
  FUN_1428e9f20(index, result, tree, right, high, tile);
}
}   // namespace f4m_1428e9f20

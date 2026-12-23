// src/f4staging/f4blk_1428e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1428ec0a0
namespace f4m_1428ec0a0 {
// Umbra open hash map keyed by a 32-bit id: chained entries of {next, key, value}.
struct UmbraHashEntry
{
    int next;
    unsigned int key;
    unsigned int value;
};

struct UmbraUIntHash
{
    void* allocator;
    int* buckets;
    UmbraHashEntry* entries;
    int count;
    unsigned int bucketCount;
};

// src: reasoned name (Umbra visibility library): returns the value stored for key, or null.
unsigned int* UmbraUIntHashFind(UmbraUIntHash* map, const unsigned int* key)
{
    if (map->bucketCount != 0) {
        unsigned int k = *key;
        int* bucket = &map->buckets[((k >> 20) + (k >> 10) + k + (k >> 5)) & (map->bucketCount - 1)];
        if (bucket != 0) {
            int i = *bucket;
            if (i != -1) {
                UmbraHashEntry* entries = map->entries;
                do {
                    if (entries[i].key == k)
                        return &entries[i].value;
                    i = entries[i].next;
                } while (i != -1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1428ec0a0

// @f4 0x1428ec120
namespace f4m_1428ec120 {
// Umbra open hash map keyed by a 32-bit id: chained entries of {next, key, value}.
struct UmbraHashEntry
{
    int next;
    unsigned int key;
    unsigned int value;
};

struct UmbraUIntHash
{
    void* allocator;
    int* buckets;
    UmbraHashEntry* entries;
    int count;
    unsigned int bucketCount;
};

// src: reasoned name (Umbra visibility library): returns the value stored for key, or null.
unsigned int* UmbraUIntHashFind_1428ec120(UmbraUIntHash* map, const unsigned int* key)
{
    if (map->bucketCount != 0) {
        unsigned int k = *key;
        int* bucket = &map->buckets[((k >> 20) + (k >> 10) + k + (k >> 5)) & (map->bucketCount - 1)];
        if (bucket != 0) {
            int i = *bucket;
            if (i != -1) {
                UmbraHashEntry* entries = map->entries;
                do {
                    if (entries[i].key == k)
                        return &entries[i].value;
                    i = entries[i].next;
                } while (i != -1);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1428ec120

// @f4 0x1428ec1a0
namespace f4m_1428ec1a0 {
void FUN_1428ec120();

void FUN_1428ec1a0(void)
{
    FUN_1428ec120();
    return;
}
}   // namespace f4m_1428ec1a0

// @f4 0x1428ec1b0
namespace f4m_1428ec1b0 {
void *FUN_1428ec120(void *first, void *second);

bool FUN_1428ec1b0(void *first, void *second, uint32_t *output) {
  void *result = FUN_1428ec120(first, second);
  if (!result) {
    return false;
  }
  *output = *reinterpret_cast<const uint32_t *>(result);
  return true;
}
}   // namespace f4m_1428ec1b0

// @f4 0x1428ec220
namespace f4m_1428ec220 {
namespace Umbra
{

typedef NiPoint3 Vector3;

// The bounds a tome stores for one tile.
struct StoredBox
{
    Vector3 Min;  // 0x00
    Vector3 Max;  // 0x0C
};

class AABB
{
public:
    AABB() {}
    AABB(const StoredBox& arBox)
    {
        m_min.x = arBox.Min.x;
        m_min.y = arBox.Min.y;
        m_min.z = arBox.Min.z;
        m_max.x = arBox.Max.x;
        m_max.y = arBox.Max.y;
        m_max.z = arBox.Max.z;
    }

    AABB(const StoredBox& b, int)
    {
        m_min=b.Min;
        m_max.y=b.Max.y;
        m_max=b.Max;
    }

    Vector3 m_min;
    Vector3 m_max;
};

struct OriginalBounds
{
    const StoredBox* pBounds;  // 0x00
    unsigned char unk08[0x28];
};

struct AddedBounds
{
    StoredBox Bounds;  // 0x00
    unsigned char unk18[0x18];
};

class RuntimeTomeGenerator
{
public:
    AABB& getAABBByIndex(AABB& arResult, int aiIndex);  // src: PDB 1.10.155 0x1428ec220

    unsigned char unk000[0x70];
    OriginalBounds* m_originalBounds;  // 0x70
    int m_unk078;                      // 0x78
    int m_numOriginalBounds;           // 0x7C
    unsigned char unk080[0x68];
    AddedBounds* m_addedBounds;  // 0xE8
};

AABB& RuntimeTomeGenerator::getAABBByIndex(AABB& arResult, int aiIndex)
{
    const AABB& rBox = aiIndex >= m_numOriginalBounds
                           ? AABB(m_addedBounds[aiIndex - m_numOriginalBounds].Bounds)
                           : AABB(*m_originalBounds[aiIndex].pBounds, 0);
    arResult = rBox;
    return arResult;
}

}  // namespace Umbra
}   // namespace f4m_1428ec220

// @f4 0x1428ec4f0
namespace f4m_1428ec4f0 {
struct Record_1428ec4f0
{
    int values[9];
};

struct Table_1428ec4f0
{
    uint8_t pad00[0x38];
    volatile uint32_t recordOffset;
};

struct Slot_1428ec4f0
{
    Table_1428ec4f0* table;
    char pad08[0x28];
};

struct Owner_1428ec4f0
{
    char pad00[0x70];
    Slot_1428ec4f0* slots;
};
static __forceinline void Help_1(Table_1428ec4f0*& table, Owner_1428ec4f0*& owner, int& slotIndex)
{
    table = owner->slots[slotIndex].table;
}

int FUN_1428ec4f0(Owner_1428ec4f0* owner, int slotIndex, int recordIndex)
{
    Table_1428ec4f0* table = owner->slots[slotIndex].table;
    Record_1428ec4f0* records = (Record_1428ec4f0*)((uint8_t*)table + table->recordOffset);
    Record_1428ec4f0 record = records[recordIndex];
    return record.values[4];
}
}   // namespace f4m_1428ec4f0

// @f4 0x1428ec580
namespace f4m_1428ec580 {
extern "C" uint32_t* FUN_1428ec0a0(void* hash, const uint32_t* key);
extern "C" uint32_t* FUN_1428eda80(void* hash, const uint32_t* key, uint32_t* value);

extern "C" uint32_t* FUN_1428ec580(void* hash, const uint32_t* key, uint32_t* value)
{
    uint32_t* result = FUN_1428ec0a0(hash, key);
    if (result == nullptr) {
        result = FUN_1428eda80(hash, key, value);
    }
    return result;
}
}   // namespace f4m_1428ec580

// @f4 0x1428ec6b0
namespace f4m_1428ec6b0 {
// A rectangle: the lower and upper bound on each of two axes.
struct Rectangle {
    int32_t lowerFirst;
    int32_t lowerSecond;
    int32_t upperFirst;
    int32_t upperSecond;
};

// A box: the lower and upper bound on each of three axes.
struct Box {
    Rectangle FUN_1428ec6b0(int32_t face) const;

    int32_t lower[3];
    int32_t upper[3];
};

// The box seen along the axis of one of its six faces: the bounds on the two axes that follow the face's own.
Rectangle Box::FUN_1428ec6b0(int32_t face) const
{
    int32_t axis = face >> 1;

    Rectangle rectangle;
    rectangle.lowerFirst = lower[(axis + 1) % 3];
    rectangle.lowerSecond = lower[(axis + 2) % 3];
    rectangle.upperFirst = upper[(axis + 1) % 3];
    rectangle.upperSecond = upper[(axis + 2) % 3];
    return rectangle;
}
}   // namespace f4m_1428ec6b0

// @f4 0x1428ec770
namespace f4m_1428ec770 {
extern "C" unsigned int* FUN_1428ec120(void*, const unsigned int*);
extern "C" void FUN_1428edb50(void*, const unsigned int*, unsigned int*);
extern "C" void FUN_1428f1d80(void*, unsigned int*);
struct Map { char pad[8]; char pad2[0x3c]; unsigned int fallback; };
unsigned int FUN_1428ec770(Map* self, const unsigned int* key) {

    unsigned int* found = FUN_1428ec120((char*)self + 8, key);
    if (found) return *found;
    unsigned int v = self->fallback;
    unsigned int slot[1]; slot[0] = v;
    FUN_1428edb50((char*)self + 8, key, slot);
    FUN_1428f1d80((char*)self + 0x30, slot);
    slot[0] = 1;
    FUN_1428f1d80((char*)self + 0x48, slot);
    return v;
}
}   // namespace f4m_1428ec770

// @f4 0x1428ecb10
namespace f4m_1428ecb10 {
int32_t FUN_1428e3630(void* object);

// value minus what FUN_1428e3630 returns for the object.
int32_t FUN_1428ecb10(void* object, int32_t value)
{
    return value - FUN_1428e3630(object);
}
}   // namespace f4m_1428ecb10

// @f4 0x1428ecc40
namespace f4m_1428ecc40 {
namespace Umbra {
struct Vector3 {
  float x, y, z;
  Vector3() {}
  Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
  Vector3(const Vector3 &other) : x(other.x), y(other.y), z(other.z) {}
};
class AABB {
public:
  Vector3 min, max;
  AABB() : min(FLT_MAX, FLT_MAX, FLT_MAX), max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
  AABB &operator=(const AABB &b) {
    min = b.min;
    max = b.max;
    return *this;
  }
};
struct DataArray {
  const char *base;
  unsigned offset;
  int stride, count;
  DataArray() : base(0), offset(0), stride(0), count(0) {}
  DataArray(const void *base, unsigned offset, int stride, int count)
      : base(static_cast<const char *>(base)), offset(offset), stride(stride),
        count(count) {}
  const unsigned *words() const {
    const unsigned *result = 0;
    if (offset)
      result = reinterpret_cast<const unsigned *>(base + offset);
    return result;
  }
  static DataArray words(const unsigned *words, int count) {
    return DataArray(reinterpret_cast<const void *>(
                         reinterpret_cast<size_t>(words) - sizeof(unsigned)),
                     sizeof(unsigned), sizeof(unsigned), count);
  }
};
struct KDTree {
  int nodeCount;
  const unsigned *nodes;
  const unsigned *ranks;
  DataArray splits;
  static int getLUTSize(int);
  KDTree() : nodeCount(0), nodes(0) {}
  KDTree(int count, const unsigned *data, const DataArray &splits)
      : nodeCount(count), nodes(data),
        ranks(data + static_cast<unsigned>((count * 2 + 31) >> 5)),
        splits(splits) {}
};
struct MappedData {
  DataArray data;
  int first, limit;
  MappedData() : first(0) {}
  MappedData(const DataArray &array) : data(array), first(0), limit(-1) {}
};
struct GeneratorTree {
  KDTree tree;
  MappedData mapping;
  int leafBits;
  AABB bounds;
  GeneratorTree() {
  } // An empty tree initializes only its searchable fields and bounds.
};
struct LeafMap {
  int firstTreeAndFlags;
  unsigned dataOffset;
  int bitWidth, rowStride;
};
struct SerializedTreeData {
  unsigned nodesAndFlags, nodesOffset, mapOffset;
  int planeCount;
  unsigned planeOffset;
  int size() const { return nodesAndFlags >> 5; }
  const unsigned *planes(const void *base) const {
    return !planeOffset ? 0
                        : reinterpret_cast<const unsigned *>(
                              static_cast<const char *>(base) + planeOffset);
  }
  DataArray nodes(const void *base) const {
    int count = size();
    int lutBytes = KDTree::getLUTSize(count);
    return DataArray(base, nodesOffset, sizeof(unsigned),
                     ((2 * count + 31) >> 5) + lutBytes / 4);
  }
};
struct Tome {
  char header[0x2c];
  SerializedTreeData tree;
  char portalData[0x64];
  unsigned leafMapOffset, faceTreeOffset;
  template <class T> const T *data(unsigned offset) const {
    const T *result = 0;
    if (offset)
      result = reinterpret_cast<const T *>(
          reinterpret_cast<const char *>(this) + offset);
    return result;
  }
};
struct Tile {
  const AABB *bounds;
  int node, leaf, flags;
  unsigned faceMask;
  char tileData[24];
};
struct Cell {
  int owner;
  char cellData[28];
};
extern const unsigned DAT_1430a0918[];
class RuntimeTomeGenerator {
public:
  // The caller passes uninitialized result storage before the tile index.
  AABB FUN_1428ec220(int);
  GeneratorTree FUN_1428ecc40(int tile, int face);
  char state[0x58];
  const Tome **tomes;
  char tomeData[0x10];
  Tile *tiles;
  int capacity, numTiles;
  char tileState[0x94];
  bool missingTree;
  KDTree externalTree;
  char treeState[0x118];
  Cell *cells;
};
} // namespace Umbra
extern int FUN_1428e3630(const Umbra::KDTree *, int);

static inline unsigned popCount(unsigned bits) {
  bits -= (bits >> 1) & 0x55555555;
  bits = (bits & 0x33333333) + ((bits >> 2) & 0x33333333);
  bits = (bits + (bits >> 4)) & 0x0f0f0f0f;
  bits += bits >> 8;
  return (bits + (bits >> 16)) & 63;
}

Umbra::GeneratorTree Umbra::RuntimeTomeGenerator::FUN_1428ecc40(int tile,
                                                                int face) {
  if (tile >= numTiles) {
    GeneratorTree result;
    result.tree = externalTree;
    result.mapping = MappedData(DataArray::words(DAT_1430a0918, -1));
    result.leafBits = 1;
    result.bounds = FUN_1428ec220(tile);
    return result;
  }
  const Tome *tome = tomes[cells[tiles[tile].node].owner];
  const LeafMap *maps = tome->data<LeafMap>(tome->leafMapOffset);
  const SerializedTreeData *faceTrees =
      tome->data<SerializedTreeData>(tome->faceTreeOffset);
  if (maps && tiles[tile].faceMask) {
    const SerializedTreeData &root = tome->tree;
    DataArray planes(tome, root.planeOffset, sizeof(unsigned), root.size());
    KDTree tree(root.size(), root.nodes(tome).words(), planes);
    int leaf = tiles[tile].leaf;
    leaf -= FUN_1428e3630(&tree, leaf);
    unsigned skipped =
        popCount(((1u << (face + 1)) - 1) & ~tiles[tile].faceMask);
    const SerializedTreeData &desc =
        faceTrees[(maps[leaf].firstTreeAndFlags >> 3) - int(skipped) + face];
    DataArray splits = DataArray::words(desc.planes(tome), desc.planeCount);
    KDTree subtree(desc.size(), desc.nodes(tome).words(), splits);
    GeneratorTree result;
    result.tree = subtree;
    result.mapping =
        MappedData(DataArray(tome, desc.mapOffset, sizeof(unsigned), -1));
    result.leafBits = desc.nodesAndFlags & 31;
    result.bounds = *tiles[tile].bounds;
    return result;
  }
  missingTree = true;
  return GeneratorTree();
}
}   // namespace f4m_1428ecc40

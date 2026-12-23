// src/f4staging/f4blk_1428e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x1428e5000
namespace f4m_1428e5000 {
extern "C" void* FUN_1428e39d0();

struct FUN_1428e5000_Struct {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" FUN_1428e5000_Struct* FUN_1428e5000(FUN_1428e5000_Struct* self, void* ptr)
{
    self->unk00 = ptr;
    if (ptr == nullptr) {
        self->unk00 = FUN_1428e39d0();
    }
    self->unk18 = 0xFFFFFFFF;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    return self;
}
}   // namespace f4m_1428e5000

// @f4 0x1428e5040
namespace f4m_1428e5040 {
extern "C" void* FUN_1428e39d0();

struct FUN_1428e5000_Struct {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
};

extern "C" FUN_1428e5000_Struct* FUN_1428e5040(FUN_1428e5000_Struct* self, void* ptr)
{
    self->unk00 = ptr;
    if (ptr == nullptr) {
        self->unk00 = FUN_1428e39d0();
    }
    self->unk18 = 0xFFFFFFFF;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    return self;
}
}   // namespace f4m_1428e5040

// @f4 0x1428e50f0
namespace f4m_1428e50f0 {
namespace Umbra
{
class Allocator
{
 public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

Allocator* FUN_1428e39d0();

template <class T> class Array
{
 public:
    Array(Allocator* allocator = 0)
    {
        m_allocator = allocator;
        if (!allocator)
            m_allocator = FUN_1428e39d0();
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
    }

    ~Array()
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
    }

 private:
    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class A> class RuntimeSpatialSubdivision
{
 public:
    struct KDSplit
    {
        int a;
        int b;
    };

    struct Node
    {
        int a;
        int b;
    };

    RuntimeSpatialSubdivision(A* allocator);

 private:
    A* m_allocator;
    Array<Node> m_nodes;
    Array<KDSplit> m_splits;
    int m_root;
};

template <class A> RuntimeSpatialSubdivision<A>::RuntimeSpatialSubdivision(A* allocator) : m_allocator(allocator), m_root(-1)
{
}

// src: PDB 1.10.155 0x1428e50f0 (Umbra::RuntimeSpatialSubdivision<Umbra::Allocator>::RuntimeSpatialSubdivision); shape
// from the CK twin 0x142c34bd0
template RuntimeSpatialSubdivision<Allocator>::RuntimeSpatialSubdivision(Allocator* allocator);
}
}   // namespace f4m_1428e50f0

// @f4 0x1428e5150
namespace f4m_1428e5150 {
class Allocator;

Allocator* FUN_1428e39d0();

// Remembers the allocator a container uses, falling back to the default one.
struct AllocatorRef
{
    AllocatorRef(Allocator* allocator) : m_allocator(allocator)
    {
        if (!allocator)
            m_allocator = FUN_1428e39d0();
    }

    Allocator* m_allocator;
};

struct HashMapStorage : AllocatorRef
{
    HashMapStorage(Allocator* allocator)
        : AllocatorRef(allocator), m_buckets(0), m_entries(0), m_firstFree(-1), m_count(0), m_capacity(0)
    {
    }
    ~HashMapStorage();

    void* m_buckets;
    void* m_entries;
    int m_firstFree;
    int m_count;
    int m_capacity;
};

struct ArrayStorage : AllocatorRef
{
    ArrayStorage(Allocator* allocator) : AllocatorRef(allocator), m_data(0), m_count(0), m_capacity(0)
    {
    }
    ~ArrayStorage();

    void* m_data;
    int m_count;
    int m_capacity;
};

class FUN_1428e5150_Container : public AllocatorRef
{
public:
    FUN_1428e5150_Container(Allocator* allocator);

    HashMapStorage m_map;
    ArrayStorage m_first;
    ArrayStorage m_second;
};

// Every container shares the allocator it was given (or the default one).
FUN_1428e5150_Container::FUN_1428e5150_Container(Allocator* allocator)
    : AllocatorRef(allocator), m_map(allocator), m_first(allocator), m_second(allocator)
{
}
}   // namespace f4m_1428e5150

// @f4 0x1428e5230
namespace f4m_1428e5230 {
struct Holder_1428e5230 {
    void* value;
};
void* FUN_1428e39d0();

// Holds the value, or FUN_1428e39d0's default when it is null.
Holder_1428e5230* FUN_1428e5230(Holder_1428e5230* holder, void* value)
{
    holder->value = value;
    if (!value) {
        holder->value = FUN_1428e39d0();
    }
    return holder;
}
}   // namespace f4m_1428e5230

// @f4 0x1428e5280
namespace f4m_1428e5280 {
struct Vec3 {
  float axis[3];
  Vec3 operator-(const Vec3 &p) const {
    Vec3 d = {{axis[0] - p.axis[0], axis[1] - p.axis[1], axis[2] - p.axis[2]}};
    return d;
  }
  Vec3 &operator=(const Vec3 &p) {
    axis[0] = p.axis[0];
    axis[1] = p.axis[1];
    axis[2] = p.axis[2];
    return *this;
  }
};
struct WorldRect {
  float xmin, ymin, xmax, ymax;
};
struct Bounds {
  Vec3 min, max;
  WorldRect project(int face) const {
    const int d = face >> 1;
    WorldRect result;
    result.xmin = min.axis[(d + 1) % 3];
    result.ymin = min.axis[(d + 2) % 3];
    result.xmax = max.axis[(d + 1) % 3];
    result.ymax = max.axis[(d + 2) % 3];
    return result;
  }
};
struct Int2 {
  int x, y;
  Int2(int x, int y) : x(x), y(y) {}
};
struct Rect {
  Int2 min, max;
  Rect(const Int2 &a, const Int2 &b) : min(a), max(b) {}
};

static inline float toRaster(float value, float origin, float extent) {
  return (value - origin) / extent * 65535.0f;
}
struct PortalBuffer;
struct HeadBuffer;
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  const char *splitBase;
  unsigned splitOffset;
  int splitCapacity, splitCount;
  const char *leafBase;
  unsigned leafOffset;
  unsigned rankInfo[5];
  int bitWidth;
  Bounds bounds;
};
struct PortalBuilder {
  PortalBuffer *portals;
  HeadBuffer *heads;
  int face;
  Bounds bounds;
  const SplitTree *tree;
  const unsigned *leafBits;
  int bitWidth, empty, planeAxis, projection[3];
};
extern void FUN_1428eeb10(PortalBuilder *, int, const Rect &);
PortalBuilder *FUN_1428e5280(PortalBuilder *builder, PortalBuffer *portals,
                             HeadBuffer *heads, const SplitTree *tree,
                             int face) {
  builder->portals = portals;
  builder->heads = heads;
  builder->face = face;
  builder->bounds.min.axis[0] = FLT_MAX;
  builder->bounds.min.axis[1] = FLT_MAX;
  builder->bounds.min.axis[2] = FLT_MAX;
  builder->bounds.max.axis[0] = -FLT_MAX;
  builder->bounds.max.axis[1] = -FLT_MAX;
  builder->bounds.max.axis[2] = -FLT_MAX;
  builder->tree = tree;
  if (tree->count) {
    builder->leafBits = !tree->leafOffset
                            ? 0
                            : reinterpret_cast<const unsigned *>(
                                  tree->leafBase + tree->leafOffset);
    builder->bitWidth = tree->bitWidth;
    builder->bounds = tree->bounds;
    builder->empty = (1 << builder->bitWidth) - 1;
    int normal = (builder->face >> 1) & 3;
    int u = (normal + 1) % 3, v = (normal + 2) % 3;
    builder->projection[normal] = -1;
    builder->projection[u] = 0;
    builder->projection[v] = 1;
    const WorldRect box = tree->bounds.project(builder->face);
    const Vec3 size = builder->bounds.max - builder->bounds.min;
    const int xmin = static_cast<int>(
        toRaster(box.xmin, builder->bounds.min.axis[u], size.axis[u]));
    const int ymin = static_cast<int>(
        toRaster(box.ymin, builder->bounds.min.axis[v], size.axis[v]));
    const int xmax = static_cast<int>(
        toRaster(box.xmax, builder->bounds.min.axis[u], size.axis[u]));
    const int ymax = static_cast<int>(
        toRaster(box.ymax, builder->bounds.min.axis[v], size.axis[v]));
    Rect rect(Int2(xmin, ymin), Int2(xmax, ymax));
    if (builder->bitWidth)
      FUN_1428eeb10(builder, 0, rect);
  }
  return builder;
}
}   // namespace f4m_1428e5280

// @f4 0x1428e54f0
namespace f4m_1428e54f0 {
struct Container_1428e54f0
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
};

struct Source_1428e54f0
{
    uint64_t unk00;
    uint64_t unk08;
    void* items;        
    uint32_t unk18;
    int32_t count;      
};

bool FUN_1428f38f0(void* array, int32_t newCount);

Container_1428e54f0* FUN_1428e54f0(Container_1428e54f0* result, Source_1428e54f0* source, void* arg, uint32_t index)
{
    result->unk00 = source;
    result->unk08 = arg;

    result->unk10 = index;
    int32_t needed = (int32_t)(index + 1);
    Source_1428e54f0* src = source;
    int32_t oldCount = src->count;

    if (oldCount >= needed)
        return result;

    if (!FUN_1428f38f0(&src->unk08, needed))
    {
        result->unk00 = 0;
        return result;
    }

    void* items = src->items;
    int32_t grow = src->count - oldCount;
    memset((uint8_t*)items + (size_t)oldCount * 8, 0, (size_t)grow << 2);

    return result;
}
}   // namespace f4m_1428e54f0

// @f4 0x1428e57e0
namespace f4m_1428e57e0 {
namespace Umbra {

class Tome;

// RuntimeTomeGenerator: builds a tome while the game runs.
class RuntimeTomeGenerator {
public:
    // Result: the output of one generation.
    struct Result {
        Result();  // src: modding community (Buffout 4 PDB)

        Tome* tome;
        void* data;
        size_t size;
        int error;
    };
};

// Constructs an empty result.
RuntimeTomeGenerator::Result::Result() : tome(nullptr), data(nullptr), size(0), error(0)
{
}

}  // namespace Umbra
}   // namespace f4m_1428e57e0

// @f4 0x1428e5800
namespace f4m_1428e5800 {
class Allocator;

Allocator* FUN_1428e39d0();

struct PointerArray
{
    Allocator* m_allocator;
    void* m_data;
    int m_size;
    int m_capacity;

    PointerArray(Allocator* allocator = 0) : m_allocator(allocator)
    {
        if (!m_allocator)
            m_allocator = FUN_1428e39d0();
        m_data = 0;
        m_size = 0;
        m_capacity = 0;
    }
};

struct Object_1428e5800
{
    Object_1428e5800();

    void* unk00[18];
    PointerArray m_items;
};

// Constructs the object's item array with the default allocator.
Object_1428e5800::Object_1428e5800()
{
}
}   // namespace f4m_1428e5800

// @f4 0x1428e5840
namespace f4m_1428e5840 {
namespace Umbra {

class Allocator;
class Logger;
class ImpTome;

// src: reasoned from the three coordinates at each corner of the bounds.
struct Vector3 {
    float x;
    float y;
    float z;

    Vector3() {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
};

// src: reasoned from the input bounds and the initially empty bounds.
struct AABB {
    Vector3 min;
    Vector3 max;

    AABB() : min(FLT_MAX, FLT_MAX, FLT_MAX), max(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    AABB(const AABB& other) : min(other.min), max(other.max) {}
};

}  // namespace Umbra

Umbra::Allocator* FUN_1428e39d0();
extern const uint32_t DAT_1430a0910;
extern const uint32_t DAT_1430a0914;

namespace Umbra {

// src: reasoned from the repeated allocator, data, size and capacity initialization.
template <class T, int kPart>
struct Array {
    Allocator* allocator;
    T* data;
    int size;
    int capacity;

    Array() : allocator(0) {
        allocator = FUN_1428e39d0();
        data = 0;
        size = 0;
        capacity = 0;
    }

    ~Array();
};

// src: reasoned from the optional split data and its extent.
struct DataArray {
    const float* data;
    unsigned offset;
    unsigned stride;
    int size;

    DataArray() : data(0), offset(0), stride(0), size(0) {}
};

// src: reasoned from the range of static tree data used by the default tree.
struct SplitTree {
    int nodeCount;
    const uint32_t* nodesBegin;
    const uint32_t* nodesEnd;
    DataArray splits;

    SplitTree() : nodeCount(0), nodesBegin(0) {}
    SplitTree(int nodeCount, const uint32_t* nodesBegin, const uint32_t* nodesEnd, const DataArray& splits)
        : nodeCount(nodeCount), nodesBegin(nodesBegin), nodesEnd(nodesEnd), splits(splits) {}
};

// src: reasoned from the bounds and arrays initialized by the tome builder.
class FUN_1428e5840 {
public:
    FUN_1428e5840(Allocator* allocator, Logger* logger, int tomeCount,
        const ImpTome* const* tomes, int rootTile, const AABB& bounds);

private:
    Allocator* allocator;
    Logger* logger;
    void* debugRenderer;
    void* taskContext;
    int error;
    void* result;
    void* outputBuffer;
    void* tileData;
    void* portalData;
    int dataSize;
    int dataCapacity;
    int tomeCount;
    const ImpTome* const* tomes;
    int rootTile;
    Array<int, 0> tileIndices;
    AABB inputBounds;
    AABB generatedBounds;
    Array<int, 1> tileMap;
    Array<int, 2> portalIndices;
    Array<int, 3> cellIndices;
    Array<int, 4> objectIndices;
    int portalCount;
    bool hasExternalPortals;
    SplitTree splitTree;
    Array<int, 5> splitIndices;
    Array<int, 6> leafIndices;
    void* subdivisionRoot;
    Array<int, 7> externalPortals;
    Array<int, 8> emptyTiles;
    Vector3 tileOrigins[12];
    Array<int, 9> heapBlocks;
    void* packedData;
    void* packedTree;
    int packedSize;
};

FUN_1428e5840::FUN_1428e5840(Allocator* allocator, Logger* logger, int tomeCount,
    const ImpTome* const* tomes, int rootTile, const AABB& bounds)
    : allocator(allocator),
      logger(logger),
      error(0),
      result(0),
      tileData(0),
      portalData(0),
      dataSize(0),
      tomeCount(tomeCount),
      tomes(tomes),
      rootTile(rootTile),
      inputBounds(bounds),
      portalCount(0),
      hasExternalPortals(false),
      subdivisionRoot(0),
      packedData(0),
      packedTree(0),
      packedSize(0) {
    splitTree = SplitTree(1, &DAT_1430a0910, &DAT_1430a0914, DataArray());
}

}  // namespace Umbra
}   // namespace f4m_1428e5840

// @f4 0x1428e5b60
namespace f4m_1428e5b60 {
struct Point3 {
  float v[3];
  Point3() {}
  Point3(float x, float y, float z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
  }
  Point3 &operator=(const Point3 &other) {
    v[0] = other.v[0];
    v[1] = other.v[1];
    v[2] = other.v[2];
    return *this;
  }
  Point3 operator-(const Point3 &other) const {
    return Point3(v[0] - other.v[0], v[1] - other.v[1], v[2] - other.v[2]);
  }
};
struct Point2 {
  float x, y;
  Point2() {}
};
struct Bounds2 {
  Point2 low, high;
  Bounds2() {}
};
struct Bounds3 {
  Point3 low, high;
  Bounds2 faceBounds(int side) const {
    int normal = side >> 1;
    Bounds2 result;
    int u = (normal + 1) % 3;
    result.low.x = low.v[u];
    int v = (normal + 2) % 3;
    result.low.y = low.v[v];
    result.high.x = high.v[u];
    result.high.y = high.v[v];
    return result;
  }
  Bounds3()
      : low(FLT_MAX, FLT_MAX, FLT_MAX), high(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
};
struct Int2 {
  int x, y;
  Int2(int a, int b) : x(a), y(b) {}
};
struct Rectangle {
  Int2 low, high;
  Rectangle(Int2 lo, Int2 hi) : low(lo), high(hi) {}
};
struct SplitTree {
  int count;
  const unsigned *nodes;
  const unsigned *ranks;
  const char *splitBase;
  unsigned splitOffset;
  int splitCapacity, splitCount;
  const char *leafBase;
  unsigned leafOffset;
  unsigned leafLayout[5];
  int bitWidth;
  Bounds3 bounds;
  const unsigned *leafData() const {
    if (!leafOffset)
      return 0;
    return reinterpret_cast<const unsigned *>(leafBase + leafOffset);
  }
};
struct Portal;
template <class T> struct Buffer;
struct PortalBuilder {
  Buffer<Portal> *portals;
  Buffer<int> *heads;
  int face;
  Bounds3 bounds;
  const SplitTree *first;
  const unsigned *firstBits;
  int firstWidth, firstMask;
  const SplitTree *second;
  const unsigned *secondBits;
  int secondWidth, index, secondMask;
  int plane;
  int projection[3];
  void FUN_1428eeea0(int firstNode, const Rectangle &firstRect, int secondNode,
                     const Rectangle &secondRect);
  Rectangle project(const Bounds2 &screen, int u, int v) const {
    Point3 extent = bounds.high - bounds.low;
    Int2 high(int((screen.high.x - bounds.low.v[u]) / extent.v[u] * 65535.0f),
              int((screen.high.y - bounds.low.v[v]) / extent.v[v] * 65535.0f));
    Int2 low(int((screen.low.x - bounds.low.v[u]) / extent.v[u] * 65535.0f),
             int((screen.low.y - bounds.low.v[v]) / extent.v[v] * 65535.0f));
    return Rectangle(low, high);
  }
  PortalBuilder(Buffer<Portal> *output, Buffer<int> *links,
                const SplitTree &left, const SplitTree &right, int side,
                int base);
};
// src: Initializes the two portal split trees and starts their face-overlap
// traversal.
PortalBuilder::PortalBuilder(Buffer<Portal> *output, Buffer<int> *links,
                             const SplitTree &left, const SplitTree &right,
                             int side, int base)
    : portals(output), heads(links), face(side), first(&left), second(&right),
      index(base) {
  if (!left.count || !right.count)
    return;
  firstBits = left.leafData();
  secondBits = right.leafData();
  firstWidth = left.bitWidth;
  secondWidth = right.bitWidth;
  firstMask = (1u << firstWidth) - 1;
  secondMask = (1u << secondWidth) - 1;
  bounds = left.bounds;
  int normal = (face >> 1) & 3;
  int horizontal = (normal + 1) % 3;
  int vertical = (normal + 2) % 3;
  projection[normal] = -1;
  projection[horizontal] = 0;
  projection[vertical] = 1;
  Rectangle leftRect =
      project(left.bounds.faceBounds(face), horizontal, vertical);
  Rectangle rightRect =
      project(right.bounds.faceBounds(face), horizontal, vertical);
  if (firstWidth && secondWidth)
    FUN_1428eeea0(0, leftRect, 0, rightRect);
}
}   // namespace f4m_1428e5b60

// @f4 0x1428e5f80
namespace f4m_1428e5f80 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428e5f80(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428e5f80

// @f4 0x1428e5fb0
namespace f4m_1428e5fb0 {
class Allocator_1428e5fb0 { public: virtual void Unk00() = 0; virtual void Unk01() = 0; virtual void Free(void* block) = 0; };
struct Buffer_1428e5fb0 { Allocator_1428e5fb0* allocator; char* data; char* end; };
char* FUN_1428e5fb0(Buffer_1428e5fb0* self)
{
    if (self->data) self->allocator->Free(self->data - 0x10);
    self->data = 0;
    self->end = 0;
    return 0;
}
}   // namespace f4m_1428e5fb0

// @f4 0x1428e5fe0
namespace f4m_1428e5fe0 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428e5fe0(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace f4m_1428e5fe0

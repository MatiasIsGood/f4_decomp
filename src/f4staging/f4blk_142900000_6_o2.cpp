// src/f4staging/f4blk_142900000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x142906090
namespace f4m_142906090 {
namespace Umbra
{
    // src: PDB 1.10.155
    class Vector3
    {
    public:
        float x;
        float y;
        float z;
    };

    // src: reasoned name for a nullable offset in the query data.
    struct CellArrayOffset
    {
        void* resolve(void* base) const
        {
            if (offset == 0)
                return 0;
            return reinterpret_cast<char*>(base) + offset;
        }

        uint32_t offset;
    };

    // src: reasoned names for the query data and mapper state.
    struct QueryContextBase
    {
        uint64_t unknown000;
        uint64_t unknown008;
        uint64_t unknown010;
        uint64_t unknown018;
        uint64_t unknown020;
        uint64_t unknown028;
        uint64_t unknown030;
        uint64_t unknown038;
        uint64_t unknown040;
        uint64_t unknown048;
        uint64_t unknown050;
        uint64_t unknown058;
        uint64_t unknown060;
        uint64_t unknown068;
        uint64_t unknown070;
        uint64_t unknown078;
        uint64_t unknown080;
        CellArrayOffset cellArrayOffset;
        unsigned int unknown08c;
        unsigned int cellCount;
    };

    struct QueryContextData
    {
        QueryContextBase* base;
    };

    struct ContextCounter
    {
        unsigned int allocate()
        {
            return count++;
        }

        uint32_t unknown000;
        int count;
    };

    class QueryContext
    {
    public:
        QueryContextData* data;
        ContextCounter counter008;
        uint64_t unknown010;
        uint64_t unknown018;
        uint64_t unknown020;
        uint64_t unknown028;
        uint64_t unknown030;
        uint64_t unknown038;
        uint64_t unknown040;
        uint64_t unknown048;
        ContextCounter counter050;
    };

    struct MappedCounterRef
    {
        ~MappedCounterRef();

        ContextCounter* counter;
        int savedCount;
        uint32_t unknown008;
    };

    struct ArrayMapper
    {
        ArrayMapper(QueryContext* contextValue, size_t elementSize)
        {
            source = &contextValue->counter008;
            ref.counter = &contextValue->counter050;
            ref.savedCount = contextValue->counter050.allocate();
            FUN_142904c20(elementSize, 0x200);
        }
        ArrayMapper(QueryContext* contextValue, size_t elementSize, CellArrayOffset offsetValue,
                    unsigned int countValue, QueryContextBase* base)
        {
            source = &contextValue->counter008;
            ref.counter = &contextValue->counter050;
            ref.savedCount = contextValue->counter050.allocate();
            FUN_142904c20(elementSize, 0x200);
            // Q14: Resolve the offset before updating the array view.
            void* mappedData = offsetValue.resolve(base);
            elementCount = countValue;
            data = mappedData;
        }
        ~ArrayMapper();

    private:
        void FUN_142904c20(size_t elementSize, size_t blockSize); // init

    public:
        ContextCounter* source;
        void* data;
        uint64_t unknown010;
        MappedCounterRef ref;
        unsigned int unknown028;
        uint32_t unknown02c;
        uint32_t unknown030;
        unsigned int elementCount;
    };

    // src: reasoned name for the initial minimum and maximum coordinates.
    struct Bounds
    {
        Vector3 minimum;
        Vector3 maximum;
    };

#pragma pack(push, 4)
    // src: reasoned name for this group of traversal fields.
    struct MappedCellState
    {
        void* unknown170;
        void* unknown178;
        unsigned int unknown180;
    };

    // src: reasoned name for this group of traversal fields.
    struct TraversalQueue
    {
        void* unknown190;
        void* unknown198;
        void* unknown1a0;
        void* unknown1a8;
        unsigned int unknown1b0;
    };

#pragma pack(pop)

    // src: reasoned name for this group of traversal fields.
    struct TraversalStack
    {
        void* unknown1d0;
        void* unknown1d8;
        void* unknown1e0;
    };

    // src: reasoned name for this group of traversal fields.
    struct TraversalBuffer
    {
        void* unknown1f8;
        void* unknown200;
    };

    // src: PDB 1.10.155
    struct CellGraphTraversal
    {
        CellGraphTraversal(QueryContext* context, const Vector3& origin, unsigned int* indices);

        QueryContext* context;
        Vector3 origin;
        Bounds bounds;
        uint32_t unknown02c;
        uint64_t unknown030;
        uint64_t unknown038;
        uint64_t unknown040;
        uint64_t unknown048;
        uint64_t unknown050;
        uint64_t unknown058;
        uint64_t unknown060;
        uint64_t unknown068;
        uint64_t unknown070;
        uint64_t unknown078;
        uint64_t unknown080;
        uint64_t unknown088;
        uint64_t unknown090;
        uint64_t unknown098;
        uint64_t unknown0a0;
        uint64_t unknown0a8;
        ArrayMapper cellOffsets;
        ArrayMapper cells;
        ArrayMapper portals;
        uint64_t unknown158;
        uint64_t unknown160;
        uint64_t unknown168;
        MappedCellState cellState;
        uint32_t unknown184;
        uint64_t unknown188;
        TraversalQueue queue;
        uint32_t unknown1b4;
        unsigned int* indices;
        int unknown1c0;
        uint32_t unknown1c4;
        int unknown1c8;
        uint32_t unknown1cc;
        TraversalStack stack;
        uint64_t unknown1e8;
        uint64_t unknown1f0;
        TraversalBuffer buffer;
        uint64_t unknown208;
        void* unknown210;
        void* unknown218;
    };

    CellGraphTraversal::CellGraphTraversal(QueryContext* queryContext, const Vector3& originValue, unsigned int* indices)
        : context(queryContext), origin(originValue), bounds(),
          cellOffsets(queryContext, 4, queryContext->data->base->cellArrayOffset, queryContext->data->base->cellCount + 1,
                     queryContext->data->base),
          cells(queryContext, 0x24), portals(queryContext, 8), cellState(), queue(),
          indices(indices), unknown1c0(-1), unknown1c8(-1), stack(), buffer()
    {
        unknown210 = 0;
        unknown218 = 0;
    }
}
}   // namespace f4m_142906090

// @f4 0x142906250
namespace f4m_142906250 {
namespace Umbra {
class Vector3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float elements[3];
  };
  float &operator[](int i) { return elements[i]; }
  Vector3() : x(0), y(0), z(0) {}
  Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
  Vector3(const Vector3 &p) : x(p.x), y(p.y), z(p.z) {}
  Vector3 operator-(const Vector3 &p) const {
    return Vector3(x - p.x, y - p.y, z - p.z);
  }
  Vector3 operator*(float k) const { return Vector3(x * k, y * k, z * k); }
};
struct Bounds {
  Vector3 minimum, maximum;
  __forceinline Vector3 corner(int i) const {
    return Vector3(i & 1 ? maximum.x : minimum.x, i & 2 ? maximum.y : minimum.y,
                   i & 4 ? maximum.z : minimum.z);
  }
};
class StackAlloc {
public:
  char storage[40];
};
struct DataPtr {
  unsigned offset;
  const void *getAddr(const void *base) const {
    if (!offset)
      return 0;
    return static_cast<const char *>(base) + offset;
  }
};
class DataArray {
public:
  const void *base;
  DataPtr ptr;
  int stride, count;
  DataArray(const void *b, DataPtr o, int s, int n)
      : base(b), ptr(o), stride(s), count(n) {}
  const void *pointer() const { return ptr.getAddr(base); }
};

class Block {
public:
  char header[0x14];
  Bounds bounds;
  char metadata[0x14];
  int objectCount;
  DataPtr boundsOffset, distancesOffset;
  char arrays[0x3c];
  unsigned cellStarts;
  int portalCount, tileCount;
  DataArray objectBounds() const {
    return DataArray(this, boundsOffset, 24, objectCount);
  }
  DataArray objectDistances() const {
    return DataArray(this, distancesOffset, 32, objectCount);
  }
  int cellCount() const {
    if (!cellStarts)
      return 0;
    const int *starts = reinterpret_cast<const int *>(
        reinterpret_cast<const char *>(this) + cellStarts);
    return starts[tileCount];
  }
};
class QueryState {
public:
  Block *root;
};
struct TagManager {
  int first, next;
};
struct Tag {
  TagManager *manager;
  int id;
  Tag(TagManager *mgr) : manager(mgr) {
    int v = mgr->next;
    mgr->next = v + 1;
    id = v;
  }
  ~Tag() {
    if (manager)
      manager->next = id;
  }
};
class QueryContext {
public:
  QueryState *state;
  StackAlloc allocator;
  int flags, error;
  char queryState[24];
  TagManager tags;
};
class ArrayMapper;
extern void FUN_142904c20(ArrayMapper *, size_t, size_t);
class ArrayMapper {
public:
  StackAlloc *allocator;
  const void *data, *cache;
  Tag tag;
  char readerState[12];
  int count;
  __forceinline ArrayMapper(QueryContext *ctx, const DataArray &array,
                            size_t pageSize)
      : allocator(&ctx->allocator), tag(&ctx->tags) {
    FUN_142904c20(this, array.stride, pageSize);
    const int elementCount = array.count;
    const void *start = array.pointer();
    count = elementCount;
    data = start;
  }
};
extern void *FUN_142903470(QueryContext *, size_t, bool);

struct Clip {
  float z, w;
  __forceinline Clip(float z, float w) : z(z), w(w) {}
};
class Matrix4x4;
extern void FUN_1428f98f0(Matrix4x4 *);
extern Matrix4x4 &FUN_1428f9e20(Matrix4x4 *, const Matrix4x4 &);
class Matrix4x4 {
public:
  float m[16];
  __forceinline Matrix4x4 &invert() { return FUN_1428f9e20(this, *this); }
  Matrix4x4() { FUN_1428f98f0(this); }
  __forceinline Matrix4x4 &operator=(const Matrix4x4 &other) {
    for (int i = 0; i < 16; ++i)
      m[i] = other.m[i];
    return *this;
  }
  __forceinline float dot(int i, const Vector3 &p) const {
    return m[4 * i + 0] * p.x + m[4 * i + 1] * p.y + m[4 * i + 2] * p.z +
           m[4 * i + 3];
  }
  __forceinline Vector3 project(const Vector3 &p) const {
    float w = dot(3, p);
    Vector3 v(dot(0, p), dot(1, p), dot(2, p));
    v.x /= w;
    v.y /= w;
    v.z /= w;
    return v;
  }
};
class Transformer {
public:
  Matrix4x4 worldToClip;
  char frustum[0x520];
  bool hasFarPlane;
};
class ImpObjectDistanceParams {
public:
  Vector3 reference;
  float distanceScale;
  bool useReference;
  float minContribution;
};
struct CacheEntry {
  int key;
  int index;
  const void *data;
};
struct RaySteps {
  Vector3 right, left;
};
struct RayData {

  Vector3 extent;
  float limit;
  RayData() : limit(0) {}
};
static __forceinline const float &larger(const float &a, const float &b) {
  return a >= b ? a : b;
}

class PortalRayTracer {
public:
  QueryContext *context;
  Vector3 position;
  Transformer *transformer;
  Matrix4x4 clipToWorld;
  unsigned *visited;
  __declspec(align(16)) RaySteps steps;
  struct __declspec(align(16)) Plane {
    float x, y, z, w;
    Plane() : x(0), y(0), z(0), w(0) {}
  } nearPlane, farPlane, leftPlane, rightPlane;
  RayData ray;
  RaySteps slope;
  __declspec(align(16)) float farDepth;
  __m128 distanceScaleSq;
  struct VisibilityCache {
    float minContribution;
    CacheEntry cache[256];
    __forceinline VisibilityCache() {
      int remaining = 255;
      CacheEntry *entry = cache;
      while (remaining >= 0) {
        entry++->key = -1;
        --remaining;
      }
    }
  } visibility;
  ArrayMapper objectBounds, objectDistances;
  PortalRayTracer(QueryContext *, const Vector3 &,
                  const ImpObjectDistanceParams *, Transformer *);
};
// src: PDB 1.10.155 0x142906250
PortalRayTracer::PortalRayTracer(QueryContext *ctx, const Vector3 &camera,
                                 const ImpObjectDistanceParams *params,
                                 Transformer *transform)
    : context(ctx), position(camera), transformer(transform), steps(),
      nearPlane(), farPlane(), leftPlane(), rightPlane(), ray(), slope(),
      objectBounds(ctx, ctx->state->root->objectBounds(), 512),
      objectDistances(ctx, ctx->state->root->objectDistances(), 512) {
  int cells = ctx->state->root->cellCount();
  visited = static_cast<unsigned *>(
      FUN_142903470(context, sizeof(unsigned) * ((cells + 31) >> 5), false));
  float scale =
      (!params || params->distanceScale <= 0.f) ? 1.f : params->distanceScale;
  distanceScaleSq = _mm_set1_ps(scale * scale);
  visibility.minContribution = !params ? 0.f : params->minContribution;
  farDepth = 1.f;
  if (transformer) {
    clipToWorld = transformer->worldToClip;
    clipToWorld.invert();
    if (!transformer->hasFarPlane) {
      const Bounds bounds = ctx->state->root->bounds;
      farDepth = 0.f;
      for (int i = 0; i < 8; ++i) {
        Vector3 p = bounds.corner(i);
        Clip clip(transformer->worldToClip.dot(2, p),
                  transformer->worldToClip.dot(3, p));
        if (clip.z >= 0.f)
          farDepth = larger(farDepth, clip.z / clip.w);
      }
      if (farDepth == 0.f)
        farDepth = 0.99f;
    }
    Vector3 center = clipToWorld.project(Vector3(0.f, 0.f, farDepth));
    Vector3 right = clipToWorld.project(Vector3(1.f, 1.f, farDepth));
    Vector3 left = clipToWorld.project(Vector3(-1.f, 1.f, farDepth));
    const Vector3 rightDelta = right - center;
    const Vector3 leftDelta = left - center;
    steps.right = rightDelta * (1.f / 64.f);
    steps.left = leftDelta * (1.f / 64.f);
    for (int i = 0; i < 3; ++i)
      ray.extent[i] = larger(fabsf(steps.right[i]), fabsf(steps.left[i]));
  }
}
} // namespace Umbra
}   // namespace f4m_142906250

// @f4 0x142906b40
namespace f4m_142906b40 {
namespace Umbra
{
class ArrayMapper
{
public:
    ~ArrayMapper();

private:
    unsigned char m_data[0x38];
};

class CellGraphTraversal
{
public:
    ~CellGraphTraversal();

private:
    unsigned char m_header[0xb0];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    ArrayMapper m_mapperC;
};

// src: PDB 1.10.155 0x142906b40 (Umbra::CellGraphTraversal::~CellGraphTraversal)
CellGraphTraversal::~CellGraphTraversal()
{
}
}
}   // namespace f4m_142906b40

// @f4 0x142906b90
namespace f4m_142906b90 {
namespace Umbra
{
class StackAlloc
{
public:
    void deallocate(void* memory);

private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
public:
    ~ArrayMapper();

private:
    unsigned char m_data[0x38];
};

class QueryContext
{
public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

private:
    void* m_state;
    StackAlloc m_allocator;
};

class PortalRayTracer
{
public:
    ~PortalRayTracer();

private:
    QueryContext* m_query;
    unsigned char m_pad8[0x58];
    void* m_buffer;
    unsigned char m_pad68[0x1128 - 0x68];
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
};

// src: PDB 1.10.155 0x142906b90 (Umbra::PortalRayTracer::~PortalRayTracer)
PortalRayTracer::~PortalRayTracer()
{
    m_query->getAllocator()->deallocate(m_buffer);
}
}
}   // namespace f4m_142906b90

// @f4 0x142906bf0
namespace f4m_142906bf0 {
namespace Umbra
{
    class Vector3
    {
    public:
        Vector3()
        {
            v[0] = v[1] = v[2] = 0.0f;
        }

        float v[3];
    };

    class AABB
    {
    public:
        AABB(const Vector3& mn, const Vector3& mx)
        {
            m_mn = mn;
            m_mx = mx;
        }

        Vector3 m_mn;
        Vector3 m_mx;
    };

    class PackedAABB
    {
    public:
        uint16_t m_min[3];
        uint16_t m_max[3];

        void FUN_1428a55a0(const AABB& aabb, Vector3& outMin, Vector3& outMax) const;
    };

    class TileCell
    {
    public:
        uint32_t m_unk00;
        uint32_t m_unk04;
        uint32_t m_unk08;
        uint32_t m_unk0c;
        uint32_t m_unk10;
        uint32_t m_unk14;
        PackedAABB m_bounds;
    };

    class Cell
    {
    public:
        int32_t m_tileIndex;
        int32_t m_cellIndex;
    };

    class ImpTile
    {
    public:
        Vector3 m_boundsMin;
        Vector3 m_boundsMax;
        uint32_t m_treeNodeCount;
        uint32_t m_treeDataOffset;
        uint32_t m_unk20;
        uint32_t m_unk24;
        uint32_t m_unk28;
        uint32_t m_unk2c;
        uint32_t m_unk30;
        uint32_t m_unk34;
        uint32_t m_cellsOffset;

        __forceinline void getCellBounds(Vector3& outMin, Vector3& outMax, int cellIndex) const
        {
            const TileCell* cells =
                reinterpret_cast<const TileCell*>(reinterpret_cast<const uint8_t*>(this) + m_cellsOffset);
            TileCell entry = cells[cellIndex];
            entry.m_bounds.FUN_1428a55a0(AABB(m_boundsMin, m_boundsMax), outMin, outMax);
        }
    };

    class CellGraphTraversal
    {
    public:
        uint64_t m_unk00;
        uint64_t m_unk08;
        uint64_t m_unk10;
        uint64_t m_unk18;
        uint64_t m_unk20;
        uint64_t m_unk28;
        uint64_t m_unk30;
        uint64_t m_unk38;
        uint64_t m_unk40;
        uint64_t m_unk48;
        uint64_t m_unk50;
        uint64_t m_unk58;
        uint64_t m_unk60;
        uint64_t m_unk68;
        uint64_t m_unk70;
        uint64_t m_unk78;
        uint64_t m_unk80;
        uint64_t m_unk88;
        uint64_t m_unk90;
        uint64_t m_unk98;
        uint64_t m_unkA0;
        uint64_t m_unkA8;
        uint64_t m_unkB0;
        uint64_t m_unkB8;
        uint64_t m_unkC0;
        uint64_t m_unkC8;
        uint64_t m_unkD0;
        uint64_t m_unkD8;
        uint64_t m_unkE0;
        uint64_t m_unkE8;
        uint64_t m_unkF0;
        uint64_t m_unkF8;
        uint64_t m_unk100;
        uint64_t m_unk108;
        uint64_t m_unk110;
        uint64_t m_unk118;
        uint64_t m_unk120;
        uint64_t m_unk128;
        uint64_t m_unk130;
        uint64_t m_unk138;
        uint64_t m_unk140;
        uint64_t m_unk148;
        uint64_t m_unk150;
        uint64_t m_unk158;
        uint64_t m_unk160;
        uint64_t m_unk168;
        uint64_t m_unk170;
        uint64_t m_unk178;
        uint64_t m_unk180;
        uint64_t m_unk188;
        uint64_t m_unk190;
        uint64_t m_unk198;
        uint64_t m_unk1A0;
        uint64_t m_unk1A8;
        uint64_t m_unk1B0;
        uint64_t m_unk1B8;
        uint64_t m_unk1C0;
        uint64_t m_unk1C8;
        uint64_t m_unk1D0;
        uint64_t m_unk1D8;
        uint64_t m_unk1E0;
        uint64_t m_unk1E8;
        uint64_t m_unk1F0;
        const ImpTile* m_tile;

        // src: reasoned (Umbra::CellGraphTraversal::cellBounds; sits immediately after ~CellGraphTraversal 0x142906b40 and ~PortalRayTracer 0x142906b90 in alphabetical order, unpacking cell bounds from m_tile via FUN_1428a55a0)
        void cellBounds(Vector3& outMin, Vector3& outMax, const Cell& cell) const;
    };

    void CellGraphTraversal::cellBounds(Vector3& outMin, Vector3& outMax, const Cell& cell) const
    {
        m_tile->getCellBounds(outMin, outMax, cell.m_cellIndex);
    }
}
}   // namespace f4m_142906bf0

// @f4 0x142906cd0
namespace f4m_142906cd0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

struct FUN_142906cd0_Struct {
    uint64_t unk00;
    uint8_t* unk08;
    uint32_t unk10;
};

extern "C" void FUN_142906cd0(FUN_142906cd0_Struct* self)
{
    uint8_t* begin = self->unk08;
    uint8_t* end = begin + 0x4000;
    if (begin < end) {
        size_t count = ((static_cast<uint64_t>(end - begin) - 1) & 0xFFFFFFFFFFFFFC00ULL) + 0x400;
        FUN_142936d38(begin, 0, count);
    }
    self->unk10 = 0;
}
}   // namespace f4m_142906cd0

// @f4 0x142906d60
namespace f4m_142906d60 {
// Reduces two vector pairs to scalar minima and maxima, packed as {min_ab, min_cd, max_ab, max_cd}.
__m128 ReducePackedPairExtrema(const __m128* a, const __m128* b, const __m128* c, const __m128* d) // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_142906d60

// @f4 0x142906dd0
#pragma push_macro("UMBRA_BITVECTOR_DWORDS")
#pragma push_macro("UMBRA_BIT_DWORD")
#pragma push_macro("UMBRA_BIT_MASK")
#pragma push_macro("UMBRA_PREFETCH")
namespace f4m_142906dd0 {
#define UMBRA_BITVECTOR_DWORDS(x) (((x) + 31) >> 5)
#define UMBRA_BIT_DWORD(idx) ((idx) >> 5)
#define UMBRA_BIT_MASK(idx) (1u << ((idx) & 31))
#define UMBRA_PREFETCH(ptr) _mm_prefetch((const char*)(ptr), _MM_HINT_T0)

typedef unsigned int UINT32;
typedef unsigned char UINT8;
typedef unsigned long long UINTPTR;

namespace Umbra {

struct PortalNode {
    int slot;
    int local;
    int global;
    PortalNode(int s, int l, int g) : slot(s), local(l), global(g) {}
    PortalNode() : slot(-1) {}
};

struct PackedAABB { UINT32 x, y, z; };

class CellNode {
public:
    int getPortalIndex() const { return portalIdx; }
    int getPortalCount() const { return portalCount; }
    int getObjectIndex() const { return objIdx; }
    int getObjectCount() const { return objCount; }
private:
    UINT32 portalIdx;
    UINT32 portalCount;
    UINT32 objIdx;
    UINT32 objCount;
    UINT32 clusterIndex;
    UINT32 clusterCount;
    PackedAABB bounds;
};

class ExtCellNode {
public:
    ExtCellNode() : portalIdx(0), portalCount(0) {}
    int getPortalIndex() const { return portalIdx; }
    int getPortalCount() const { return portalCount; }
private:
    UINT32 portalIdx;
    UINT32 portalCount;
};

class DataPtr {
public:
    DataPtr() : m_offset(0) {}
    DataPtr(UINT32 ofs) : m_offset(ofs) {}
    bool operator!() const { return m_offset == 0; }
    UINT32 getOffset() const { return m_offset; }
    void* getAddr(void* base) const { return !m_offset ? 0 : (UINT8*)base + m_offset; }
    const void* getAddr(const void* base) const { return !m_offset ? 0 : (const UINT8*)base + m_offset; }
    const void* getAddrNoCheck(const void* base) const { return (const UINT8*)base + m_offset; }
private:
    UINT32 m_offset;
};

class DataArray {
public:
    DataArray() : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
    DataArray(const void* base, DataPtr ofs, int elemSize, int count)
        : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}
    bool operator!() const { return !m_ofs; }
    int getCount() const { return m_count; }
    const void* m_base;
    DataPtr m_ofs;
    int m_elemSize;
    int m_count;
};

struct Portal { UINT32 words[4]; };

class ArrayMapper {
public:
    template<class T> void get(T& elem, int idx) {
        elem = *((const T*)(m_mem + ptrdiff_t(idx) * m_elemSize));
    }
    int getCount() const { return m_count; }
    void* m_stack;
    UINT8* m_mem;
    UINTPTR m_remote;
    char m_tag[16];
    int m_elemSize;
    int m_elemsPerSlice;
    int m_curSlice;
    int m_count;
};

class ImpTome {
public:
    const void* getBase() const { return this; }
    int getObjectListElemWidth() const { return (int)((m_listWidths) & ((1 << 5) - 1)); }
    int getObjectListCountWidth() const { return (int)((m_listWidths >> 5) & ((1 << 5) - 1)); }
    int getObjectListTotalWidth() const { return getObjectListElemWidth() + getObjectListCountWidth(); }
    DataArray getObjectLists() const {
        return DataArray(getBase(), m_objectLists, sizeof(UINT32), UMBRA_BITVECTOR_DWORDS(m_objectListSize * getObjectListTotalWidth()));
    }
    char header[0x54];
    UINT32 m_listWidths;
    DataPtr m_objectLists;
    int m_objectListSize;
};

class ImpTile {
public:
    const void* getBase() const { return this; }
    DataArray getPortals(const CellNode& node) const {
        return DataArray(getBase(), DataPtr(m_portals.getOffset() + node.getPortalIndex() * sizeof(Portal)),
            sizeof(Portal), node.getPortalCount());
    }
    char header[0x3c];
    DataPtr m_portals;
};

class ExtTile {
public:
    bool hasExtCells() const { return !!m_extCells; }
    DataArray getExtPortals(const void* base, const ExtCellNode& node) const {
        return DataArray(base, DataPtr(m_extPortals.getOffset() + node.getPortalIndex() * sizeof(Portal)),
            sizeof(Portal), node.getPortalCount());
    }
    char header[8];
    DataPtr m_extCells;
    DataPtr m_extPortals;
};

class MappedTome {
public:
    const ImpTome* getTome() const { return m_tome; }
    const void* getBase() const { return m_base; }
    MappedTome() : m_idx(-1), m_ctx(0), m_tome(0), m_base(0), m_clusterStart(0), m_clusterPortalStart(0), m_numClusterPortals(0) {}
    int m_idx;
    const void* m_ctx;
    const ImpTome* m_tome;
    const void* m_base;
    int m_clusterStart;
    int m_clusterPortalStart;
    int m_numClusterPortals;
};

class MappedTile {
public:
    const ImpTile* getTile() const { return m_tile; }
    const ExtTile* getExtTile() const { return m_extTile; }
    const MappedTome& getMappedTome() const { return m_mappedTome; }
    bool hasExternalPortals() const { return m_extTile && m_extTile->hasExtCells(); }
    DataArray getExtPortals(const ExtCellNode& node) const {
        if (!m_extTile)
            return DataArray();
        return m_extTile->getExtPortals(m_mappedTome.getBase(), node);
    }
    MappedTile() : m_tile(0), m_extTile(0), m_localSlot(0) {}
    MappedTome m_mappedTome;
    const ImpTile* m_tile;
    const ExtTile* m_extTile;
    int m_localSlot;
};

class ArrayIteratorPortal {
public:
    int setArray(const DataArray& arr) {
        UINTPTR addr = (UINTPTR)arr.m_ofs.getAddr(arr.m_base);
        m_left = 0;
        m_left = addr ? arr.m_count : 0;
        m_cur = (const Portal*)addr;
        UMBRA_PREFETCH(m_cur);
        return m_left;
    }
    int hasMore() const { return m_left; }
    const Portal* m_cur;
    int m_left;
};

class PortalIteratorT {
public:
    int init(const MappedTile& tile, CellNode& node, ExtCellNode* extNode) {
        m_extPortals.m_count = 0;
        m_isExternal = false;
        if (extNode && tile.hasExternalPortals()) {
            m_extPortals = tile.getExtPortals(*extNode);
        }
        m_iter.setArray(tile.getTile()->getPortals(node));
        return hasMore();
    }
    int hasMore() const { return m_iter.hasMore() + m_extPortals.getCount(); }
    ArrayIteratorPortal m_iter;
    DataArray m_extPortals;
    bool m_isExternal;
};

class BitStreamReader {
public:
    int setArray(const DataArray& arr, int bitofs, int bitcount) {
        if (!bitcount)
            return 0;
        m_buffer = (const UINT32*)arr.m_ofs.getAddrNoCheck(arr.m_base);
        m_left = bitcount;
        m_curPos = bitofs;
        return bitcount;
    }
    const UINT32* m_buffer;
    int m_left;
    int m_curPos;
};

class RangeIterator {
public:
    int setArray(const DataArray& arr, int bitwidthElem, int bitwidthCount, int ofs, int count) {
        int width = bitwidthElem + bitwidthCount;
        m_reader.setArray(arr, width * ofs, arr.m_count * 32 - width * ofs);
        m_isWide        = (bitwidthElem + bitwidthCount) > 31;
        m_bitwidthElem  = bitwidthElem;
        m_bitwidthCount = bitwidthCount;
        m_left          = count;
        m_count         = 0;
        return count;
    }
    BitStreamReader m_reader;
    int m_bitwidthElem;
    int m_bitwidthCount;
    int m_left;
    int m_value;
    int m_count;
    bool m_isWide;
};

class CellGraphTraversal {
public:
    bool enterNode(const PortalNode& node);
    char head[0xe8];
    ArrayMapper m_cellNodeMap;
    ArrayMapper m_extCellNodeMap;
    char pad1[8];
    PortalIteratorT m_portalIter;
    RangeIterator m_objectIter;
    UINT32* m_visitedCells;
    int m_slot;
    MappedTile m_mappedTile;
    int m_cameraPos[3];
    int m_numNodes;
    float m_portalExpand;
};

static __forceinline bool testAndSetBit(UINT32* vector, const int idx) {
    UINT32* p = vector + (idx >> 5);
    UINT32 mask = 1u << (idx & 31);
    UINT32 old = *p;
    *p = old | mask;
    return (old & mask) != 0;
}

// src: Umbra 3.x runtime CellGraphTraversal::enterNode

bool CellGraphTraversal::enterNode(const PortalNode& node)
{
    if (testAndSetBit(m_visitedCells, node.global))
        return false;

    CellNode cell;
    m_cellNodeMap.get(cell, node.local);
    ExtCellNode extCell;
    if (m_mappedTile.hasExternalPortals())
        m_extCellNodeMap.get(extCell, node.local);
    m_objectIter.setArray(m_mappedTile.getMappedTome().getTome()->getObjectLists(),
        m_mappedTile.getMappedTome().getTome()->getObjectListElemWidth(),
        m_mappedTile.getMappedTome().getTome()->getObjectListCountWidth(),
        cell.getObjectIndex(), cell.getObjectCount());
    m_portalIter.init(m_mappedTile, cell, &extCell);
    m_numNodes++;
    return true;
}

}
}   // namespace f4m_142906dd0
#pragma pop_macro("UMBRA_BITVECTOR_DWORDS")
#pragma pop_macro("UMBRA_BIT_DWORD")
#pragma pop_macro("UMBRA_BIT_MASK")
#pragma pop_macro("UMBRA_PREFETCH")

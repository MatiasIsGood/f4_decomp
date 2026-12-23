// src/f4staging/f4blk_1428b0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x1428b0330
namespace f4m_1428b0330 {
extern const float DAT_142c48d68;
extern const float DAT_142c4b1f4;

namespace Umbra {
struct Vector3 {
    float x, y, z;
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
};
template<class T> inline const T& minimum(const T& a, const T& b) { return a <= b ? a : b; }
template<class T> inline const T& maximum(const T& a, const T& b) { return a >= b ? a : b; }

static inline Vector3 minComponents(const Vector3& incoming, const Vector3& previous) {
    const float x = minimum(incoming.x, previous.x);
    const float y = minimum(incoming.y, previous.y);
    const float z = minimum(incoming.z, previous.z);
    return Vector3(x, y, z);
}
static inline Vector3 maxComponents(const Vector3& incoming, const Vector3& previous) {
    const float x = maximum(incoming.x, previous.x);
    const float z = maximum(incoming.z, previous.z);
    const float y = maximum(incoming.y, previous.y);
    return Vector3(x, y, z);
}
struct AABB {
    Vector3 mn, mx;
    static void grow(Vector3& mn, Vector3& mx, const Vector3& low, const Vector3& high) {
        mn = minComponents(low, mn);
        mx = maxComponents(high, mx);
    }
};

struct IndexStorage { int* indices; int capacity, size; };
class IndexList {
public:
    int getSize() const {
        const uintptr_t aligned = (reinterpret_cast<uintptr_t>(this) + 7) & ~uintptr_t(7);
        const IndexStorage* storage = reinterpret_cast<const IndexStorage*>(aligned);
        return minimum(storage->size, storage->capacity);
    }
    const int* FUN_1428aeb10() const;
};

struct ImpTome {
    char header[64];
    int numObjects;
    unsigned objectBoundsOffset;
};

struct QueryState { const ImpTome* root; };
class StackAlloc { char storage[40]; };

struct TagManager { int first, next; };

struct Tag {
    TagManager* manager;
    int id;
    Tag(TagManager* tags) : manager(tags) {
        int index = tags->next;
        tags->next = index + 1;
        id = index;
    }
    ~Tag() { if (manager) manager->next = id; }
};

struct QueryContext {
    QueryState* state;
    StackAlloc allocator;
    int flags, error;
    char queryState[24];
    TagManager tags;
};

struct DataArray {
    const ImpTome* base;
    unsigned offset;
    int stride, size;
    const char* pointer() const {
        if (!offset) return 0;
        return reinterpret_cast<const char*>(base) + offset;
    }
};

struct ArrayMapper {
    StackAlloc* allocator;
    const char* data;
    void* cache;
    Tag tag;
    int stride;
    char pageState[8];
    int count;
    void FUN_142904c20(size_t elementSize, size_t pageSize);
    ArrayMapper(QueryContext& ctx, const DataArray& array)
        : allocator(&ctx.allocator), tag(&ctx.tags) {
        FUN_142904c20(array.stride, 512);
        const char* base = array.pointer();
        count = array.size;
        data = base;
    }
    ~ArrayMapper();
};

// Combine mapped object bounds with the boxes supplied by the caller.
void FUN_1428b0330(AABB& result, QueryContext& context, const IndexList* objects, const AABB* bounds,
                   int numBounds) {
    int numObjects = 0;
    if (objects) numObjects = objects->getSize();
    if (numObjects + numBounds == 0)
        return;
    Vector3 lower(DAT_142c48d68, DAT_142c48d68, DAT_142c48d68);
    Vector3 upper(DAT_142c4b1f4, DAT_142c4b1f4, DAT_142c4b1f4);
    const ImpTome* root = context.state->root;
    if (root->objectBoundsOffset) {
        DataArray array = { root, root->objectBoundsOffset, sizeof(AABB), root->numObjects };
        ArrayMapper mapper(context, array);
        const char* data = mapper.data;
        ptrdiff_t i = 0;
        if (i < numObjects) {
            const ptrdiff_t stride = mapper.stride;
            do {
                const int objectIndex = objects->FUN_1428aeb10()[i];
                const AABB box = *reinterpret_cast<const AABB*>(data + stride * objectIndex);
                lower = minComponents(box.mn, lower);
                const float x = maximum(box.mx.x, upper.x);
                const float y = maximum(box.mx.y, upper.y);
                const float z = maximum(box.mx.z, upper.z);
                upper = Vector3(x, y, z);
            } while (++i < numObjects);
        }
    }
    for (int i = 0; i < numBounds; ++i)
        AABB::grow(lower, upper, bounds[i].mn, bounds[i].mx);
    result.mn = lower;
    result.mx = upper;
}
}
}   // namespace f4m_1428b0330

// @f4 0x1428b09d0
namespace f4m_1428b09d0 {
// src: Reasoned from the byte displacement and zero sentinel of the serialized arrays.
struct TomeRelativeOffset
{
    uint32_t bytes;

    bool present() const
    {
        return bytes != 0;
    }

    TomeRelativeOffset advanced(uint32_t displacement) const
    {
        TomeRelativeOffset next = {bytes + displacement};
        return next;
    }

    const char* resolve(const void* tome) const
    {
        return bytes == 0 ? 0 : reinterpret_cast<const char*>(tome) + bytes;
    }
};

// src: Reasoned from the array offsets relative to the header.
struct TomeHeader
{
    uint32_t unknown00;
    uint32_t unknown04;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint32_t objectCount;
    TomeRelativeOffset boundsOffset;
    TomeRelativeOffset recordsOffset;
};

// src: Reasoned from the offset, stride and count of each stored array.
struct TomeArraySlice
{
    const TomeHeader* tome;
    TomeRelativeOffset offset;
    uint32_t stride;
    uint32_t count;

    TomeArraySlice(const TomeHeader* source, TomeRelativeOffset start, uint32_t elementSize, uint32_t size)
        : tome(source), offset(start), stride(elementSize), count(size)
    {
    }
};

// src: Reasoned from the starting index and count used to select objects.
struct TomeObjectRange
{
    uint64_t unknown00;
    uint32_t objectCount;
    uint32_t objectStart;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint32_t unknown68;
    bool hasRecords;
    uint8_t unknown6D;
    uint16_t unknown6E;
    uint64_t unknown70;
    const char* bounds;
    uint32_t boundsCount;
    uint32_t unknown84;
    uint64_t unknown88;
    const char* records;
    uint32_t recordsCount;

    void FUN_1428b09d0(const TomeHeader* tome);
};

// src: Reasoned from resolving and prefetching two arrays for the selected objects.
void TomeObjectRange::FUN_1428b09d0(const TomeHeader* tome)
{
    TomeArraySlice bounds(tome, tome->boundsOffset, 24, tome->objectCount);
    TomeArraySlice records(tome, tome->recordsOffset, 32, tome->objectCount);
    if (bounds.offset.present())
        bounds = TomeArraySlice(tome, bounds.offset.advanced(this->objectStart * 24), 24, this->objectCount);
    if (records.offset.present())
        records = TomeArraySlice(tome, records.offset.advanced(this->objectStart * 32), 32, this->objectCount);

    this->hasRecords = records.offset.present();

    const char* boundsData = bounds.offset.resolve(bounds.tome);
    this->bounds = boundsData;
    this->boundsCount = boundsData ? bounds.count : 0;
    _mm_prefetch(boundsData, _MM_HINT_T0);

    const char* recordsData = records.offset.resolve(records.tome);
    this->records = recordsData;
    this->recordsCount = recordsData ? records.count : 0;
    _mm_prefetch(recordsData, _MM_HINT_T0);
}
}   // namespace f4m_1428b09d0

// @f4 0x1428b0ad0
namespace f4m_1428b0ad0 {
// 168 B: batch setup over a qword size table; per-element 0x590-byte records at
// self+0x86d0, count stored at self+0x86c0.
struct Rec { unsigned char data[0x590]; };
struct Out { unsigned a; unsigned b; unsigned c; };

struct S {
    unsigned char pad0[0x86c0];
    unsigned count86c0;
    unsigned char pad1[0xC];
    Rec recs[1];
};

// Placeholder callee (Q9 debt): 6 args read from the call site.
extern void FUN_1428fc930(Rec* rec, unsigned long long size, Out* out, int zero, int one, int zero2);

// src: reasoned name (batch record setup)
bool FUN_1428b0ad0(S* self, unsigned long long* items, int count)
{
    Out o;
    self->count86c0 = count;
    for (int i = 0; i < count; ++i) {
        unsigned long long v = items[i];
        if (v == 0)
            return false;
        o.a = 0;
        o.b = 0;
        o.c = 0;
        FUN_1428fc930(&self->recs[i], (v + 3) & ~(unsigned long long)3, &o, 0, 1, 0);
    }
    return true;
}
}   // namespace f4m_1428b0ad0

// @f4 0x1428b0b80
namespace f4m_1428b0b80 {
namespace FUN_142902a40 {
struct BufferContext {
    BufferContext(void* data, uint64_t size, void* context);
};
}

void* FUN_1428b0b80(void* basePtr, uint64_t size, uint64_t unused, void* context)
{
    uintptr_t base = (uintptr_t)basePtr;
    uintptr_t aligned = base ? (base + 7) & ~(uintptr_t)7 : 0;
    uintptr_t dataEnd = (aligned + 0xef) & ~(uintptr_t)0xf;
    uint64_t remaining = base - dataEnd + size;
    return new ((void*)aligned) FUN_142902a40::BufferContext((void*)dataEnd, remaining, context);
}
}   // namespace f4m_1428b0b80

// @f4 0x1428b0bd0
namespace f4m_1428b0bd0 {
void FUN_1428af4c0(void* self, void* a2, void* a3, void* a4, void* a5, void* a6, float a7);

// Forwards the arguments and marks the object as built.  src: reasoned name
void FUN_1428b0bd0(void* self, void* a2, void* a3, void* a4, void* a5, void* a6, float a7)
{
    FUN_1428af4c0(self, a2, a3, a4, a5, a6, a7);
    *(uint8_t*)((char*)self + 0x86b8) = 1;
}
}   // namespace f4m_1428b0bd0

// @f4 0x1428b0c20
namespace f4m_1428b0c20 {
namespace Umbra {

struct ActivePlaneSet {
  int count;
  int indices[22];
};

struct CullingVolume {
  float transforms[2][16];
  float planeCoefficients[22][4];
  __m128 equations[22];
  __m128 positiveCornerMasks[22];
  int planeData[3];
  int activeCount;
  int selectionData[9];
  int activePlanes[22];
  __m128 boundsMin, boundsMax;

  static __m128 sum(__m128 product) {
    const __m128 x = _mm_shuffle_ps(product, product, 0);
    const __m128 y = _mm_shuffle_ps(product, product, 0x55);
    const __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    const __m128 w = _mm_shuffle_ps(product, product, 0xff);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
  }
  static __m128 choose(__m128 sign, __m128 low, __m128 high) {
    return _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
  }
};

class ImpShadowCuller {
public:
  __forceinline bool testActivePlanes(__m128 low, __m128 high,
                                      ActivePlaneSet *selection) const {
    const CullingVolume &volume = cullingVolume;
    int count = volume.activeCount;
    const int *indices = volume.activePlanes;
    if (selection) {
      count = selection->count;
      indices = selection->indices;
    }
    const __m128 hi = _mm_cmpgt_ps(low, volume.boundsMax);
    const __m128 lo = _mm_cmpgt_ps(volume.boundsMin, high);
    if (!count)
      return true;
    const __m128 outside = _mm_or_ps(hi, lo);
    __m128 minimum = _mm_setzero_ps();
    while (count >= 4) {
      const int aIndex = indices[0];
      const int bIndex = indices[1];
      const int cIndex = indices[2];
      const int dIndex = indices[3];
      indices += 4;
      const __m128 aMask = volume.positiveCornerMasks[aIndex];
      const __m128 a = volume.sum(_mm_mul_ps(volume.choose(aMask, low, high),
                                             volume.equations[aIndex]));
      const __m128 bMask = volume.positiveCornerMasks[bIndex];
      const __m128 b = volume.sum(_mm_mul_ps(volume.choose(bMask, low, high),
                                             volume.equations[bIndex]));
      const __m128 cMask = volume.positiveCornerMasks[cIndex];
      const __m128 c = volume.sum(_mm_mul_ps(volume.choose(cMask, low, high),
                                             volume.equations[cIndex]));
      const __m128 dMask = volume.positiveCornerMasks[dIndex];
      const __m128 d = volume.sum(_mm_mul_ps(volume.choose(dMask, low, high),
                                             volume.equations[dIndex]));
      minimum =
          _mm_min_ps(minimum, _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));
      count -= 4;
    }
    switch (count) {
    case 3: {
      const int index = *indices;
      ++indices;
      const __m128 sign = volume.positiveCornerMasks[index];
      const __m128 corner =
          _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
      const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
      minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    case 2: {
      const int index = *indices;
      ++indices;
      const __m128 sign = volume.positiveCornerMasks[index];
      const __m128 corner =
          _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
      const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
      minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    case 1: {
      const int index = *indices;
      const __m128 sign = volume.positiveCornerMasks[index];
      const __m128 corner =
          _mm_or_ps(_mm_and_ps(sign, high), _mm_andnot_ps(sign, low));
      const __m128 product = _mm_mul_ps(corner, volume.equations[index]);
      minimum = _mm_min_ps(minimum, volume.sum(product));
    }
    }
    return static_cast<bool>(
        _mm_movemask_ps(
            _mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside)) == 0);
  }

  __m128 cameraTransforms[4];
  __m128 shadowTransform[4];
  __m128 shadowProjection[4];
  __m128 viewportScale, viewportLimit, depthScale;
  unsigned short depth[128][128];
  __m128 viewport[2];
  CullingVolume cullingVolume;
  int shadowParameters[22];
  bool hasDepthBuffer;

  __forceinline bool testDepth(__m128 low, __m128 high) const {
    const __m128 columnX = shadowTransform[0];
    const __m128 columnY = shadowTransform[1];
    const __m128 columnZ = shadowTransform[2];
    const __m128 columnW = shadowTransform[3];
    const __m128 lxLane = _mm_shuffle_ps(low, low, 0);
    const __m128 lyLane = _mm_shuffle_ps(low, low, 0x55);
    const __m128 lzLane = _mm_shuffle_ps(low, low, 0xaa);
    const __m128 hxLane = _mm_shuffle_ps(high, high, 0);
    const __m128 hyLane = _mm_shuffle_ps(high, high, 0x55);
    const __m128 hzLane = _mm_shuffle_ps(high, high, 0xaa);
    __m128 lx = _mm_mul_ps(lxLane, columnX);
    __m128 ly = _mm_mul_ps(lyLane, columnY);
    __m128 lz = _mm_mul_ps(lzLane, columnZ);
    __m128 hx = _mm_mul_ps(hxLane, columnX);
    __m128 hy = _mm_mul_ps(hyLane, columnY);
    __m128 hz = _mm_mul_ps(hzLane, columnZ);
    __m128 mx = _mm_cmplt_ps(hx, lx), my = _mm_cmplt_ps(hy, ly),
           mz = _mm_cmplt_ps(hz, lz);
    __m128 minimum = _mm_add_ps(
        _mm_add_ps(_mm_add_ps(columnW, CullingVolume::choose(mx, lx, hx)),
                   CullingVolume::choose(my, ly, hy)),
        CullingVolume::choose(mz, lz, hz));
    __m128 maximum = _mm_add_ps(
        _mm_add_ps(_mm_add_ps(columnW, CullingVolume::choose(mx, hx, lx)),
                   CullingVolume::choose(my, hy, ly)),
        CullingVolume::choose(mz, hz, lz));

    __m128i bounds, projectedDepth;
    _mm_store_si128(&bounds, _mm_setzero_si128());
    projectedDepth.m128i_i32[0] = 0;

    // Round the upper bounds outward for the half-open scan.
    __m128 rect = _mm_movelh_ps(minimum, maximum);
    rect =
        _mm_add_ps(_mm_mul_ps(rect, viewportScale),
                   _mm_add_ps(viewportScale, _mm_set_ps(1.f, 1.f, 0.f, 0.f)));
    rect = _mm_min_ps(viewportLimit, _mm_max_ps(_mm_setzero_ps(), rect));
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(minimum, minimum, 0xaa), depthScale);
    z = _mm_min_ps(depthScale, _mm_max_ps(_mm_setzero_ps(), z));
    _mm_store_si128(&bounds, _mm_cvttps_epi32(rect));
    _mm_store_si128(&projectedDepth, _mm_cvttps_epi32(z));

    for (int y = bounds.m128i_i32[1]; y < bounds.m128i_i32[3]; ++y)
      for (int x = bounds.m128i_i32[0]; x < bounds.m128i_i32[2]; ++x)
        if (projectedDepth.m128i_i32[0] < depth[y][x])
          return true;
    return false;
  }
};
} // namespace Umbra

bool FUN_1428b0c20(const Umbra::ImpShadowCuller *culler, __m128 low,
                   __m128 high, Umbra::ActivePlaneSet *planes) {
  return culler->testActivePlanes(low, high, planes) &&
         (!culler->hasDepthBuffer || culler->testDepth(low, high));
}
}   // namespace f4m_1428b0c20

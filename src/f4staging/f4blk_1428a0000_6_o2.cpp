// src/f4staging/f4blk_1428a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x1428a6340
namespace f4m_1428a6340 {
struct PlaneList
{
    int count;
    int indices[22];
    unsigned char active;
};

struct __declspec(align(16)) ClipPlanes
{
    __m128 unk000[30];
    __m128 normals[22];
    __m128 selectMasks[22];
    int unk4A0[3];
    int planeCount;
    int unk4B0[8];
    PlaneList allPlanes;
    __m128 lowerBound;
    __m128 upperBound;
    __m128 unk550[4];
};

struct ClipWorld
{
    char unk0000[0x86C0];
    int clipCount;
    ClipPlanes clips[1];
};

struct MaskArray
{
    unsigned int* data;
    int capacity;
    int size;
};

bool BoxIntersectsClipPlanes(const ClipPlanes& clip, const PlaneList* planes, const __m128& boxMax, const __m128& boxMin);

inline __m128 PlaneDistance(const ClipPlanes& clip, int plane, __m128 boxMin, __m128 boxMax)
{
    __m128 mask = clip.selectMasks[plane];
    __m128 corner = _mm_or_ps(_mm_and_ps(mask, boxMin), _mm_andnot_ps(mask, boxMax));
    __m128 product = _mm_mul_ps(corner, clip.normals[plane]);
    __m128 sum = _mm_add_ps(_mm_shuffle_ps(product, product, 0x55), _mm_shuffle_ps(product, product, 0x00));
    sum = _mm_add_ps(sum, _mm_shuffle_ps(product, product, 0xAA));
    return _mm_add_ps(sum, _mm_shuffle_ps(product, product, 0xFF));
}

// Q14: forced inline; the game has this test inside the loop.
__forceinline bool BoxOverlapsPlanes(const ClipPlanes& clip, const PlaneList* planes, __m128 boxMax, __m128 boxMin)
{
    int count = clip.planeCount;
    const int* index = clip.allPlanes.indices;
    if (planes) {
        count = planes->count;
        index = planes->indices;
    }

    if (count) {
        __m128 outside = _mm_or_ps(_mm_cmpgt_ps(boxMax, clip.upperBound), _mm_cmplt_ps(boxMin, clip.lowerBound));  // Q14: cmpgt and operand order fix register choice
        __m128 zero = _mm_setzero_ps();
        __m128 nearest = zero;

        if (count >= 4) {
            // Q14: 64-bit group counter
            unsigned __int64 groups = static_cast<unsigned int>(count) >> 2;
            count -= static_cast<int>(groups) * 4;
            do {
                int p0 = index[0];  // Q14: all four indices are read before any plane
                int p1 = index[1];
                int p2 = index[2];
                int p3 = index[3];
                index += 4;
                __m128 d0 = PlaneDistance(clip, p0, boxMin, boxMax);
                __m128 d1 = PlaneDistance(clip, p1, boxMin, boxMax);
                __m128 d2 = PlaneDistance(clip, p2, boxMin, boxMax);
                __m128 d3 = PlaneDistance(clip, p3, boxMin, boxMax);
                nearest = _mm_min_ps(nearest, _mm_min_ps(_mm_min_ps(d0, d1), _mm_min_ps(d2, d3)));
            } while (--groups);
        }

        switch (count) {
        case 3: {
            int plane = *index++;
            nearest = _mm_min_ps(nearest, PlaneDistance(clip, plane, boxMin, boxMax));
        }
        case 2: {
            int plane = *index++;
            nearest = _mm_min_ps(nearest, PlaneDistance(clip, plane, boxMin, boxMax));
        }
        case 1: {
            int plane = *index++;
            nearest = _mm_min_ps(nearest, PlaneDistance(clip, plane, boxMin, boxMax));
        }
        }

        if (_mm_movemask_ps(_mm_or_ps(_mm_cmplt_ps(nearest, zero), outside)))
            return false;
    }
    return true;
}

// Q14: by-value forwarder; the game copies both corners to the stack at the call.
inline bool TestClip(const ClipPlanes& clip, const PlaneList* planes, __m128 boxMax, __m128 boxMin)
{
    return BoxIntersectsClipPlanes(clip, planes, boxMax, boxMin);
}

// Records which clip volumes the box passes; stops at the first one that BoxIntersectsClipPlanes accepts.
bool FUN_1428a6340(const ClipWorld* world, const __m128& boxMax, const __m128& boxMin, const PlaneList* planeLists, void* resultStorage)
{
    unsigned int mask = 0;

    for (int i = 0; i < world->clipCount; ++i) {
        if (planeLists[i].active && BoxOverlapsPlanes(world->clips[i], &planeLists[i], boxMax, boxMin)) {
            mask |= 1 << i;
            if (TestClip(world->clips[i], &planeLists[i], boxMax, boxMin))
                break;
        }
    }

    if (!mask)
        return false;

    MaskArray* result = resultStorage ? reinterpret_cast<MaskArray*>((reinterpret_cast<unsigned __int64>(resultStorage) + 7) & ~7ui64) : 0;
    if (result->size < result->capacity)
        result->data[result->size] = mask;
    ++result->size;
    return true;
}
}   // namespace f4m_1428a6340

// @f4 0x1428a67b0
namespace f4m_1428a67b0 {
struct PlaneSelection {
  int count;
  int indices[22];
  bool enabled;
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
  unsigned char volumeParameters[64];

  __m128 sampleProduct(int id, const __m128 &lo, const __m128 &hi) const {
    __m128 mask = positiveCornerMasks[id];
    __m128 corner = _mm_or_ps(_mm_andnot_ps(mask, lo), _mm_and_ps(mask, hi));
    return _mm_mul_ps(corner, equations[id]);
  }
  struct PlaneGroup {
    __m128 a, b, c, d;
  };
  static __m128 sum(__m128 product) {
    const __m128 x = _mm_shuffle_ps(product, product, 0);
    const __m128 y = _mm_shuffle_ps(product, product, 0x55);
    const __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    const __m128 w = _mm_shuffle_ps(product, product, 0xff);
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(y, x), z), w);
  }
};

struct ViewMaskList {
  unsigned *masks;
  int capacity, size;
  void append(unsigned mask) {
    if (size < capacity)
      masks[size] = mask;
    ++size;
  }
};
struct Views {
  unsigned char occlusionState[0x86c0];
  int count;
  CullingVolume volumes[1];
};

bool FUN_1428a67b0(const Views *views, const __m128 &lowArg,
                   const __m128 &highArg, const PlaneSelection *active,
                   void *listStorage) {
  unsigned mask = 0, bit = 1;
  const int n = views->count;
  if (n <= 0)
    return false;
  for (unsigned i = 0; i < static_cast<unsigned>(n);
       ++i, bit = (bit << 1) | (bit >> 31)) {
    const PlaneSelection *selection = active + i;
    if (active[i].enabled) {
      const CullingVolume &volume = views->volumes[i];
      __m128 low = _mm_setzero_ps();
      const __m128 high = highArg;
      low = lowArg;
      int count;
      const int *indices;
      count = volume.activeCount;
      indices = volume.activePlanes;
      if (selection) {
        count = selection->count;
        indices = selection->indices;
      }
      if (count) {

        const __m128 lo = _mm_cmpgt_ps(volume.boundsMin, high);
        const __m128 hi = _mm_cmpgt_ps(low, volume.boundsMax);
        const __m128 outside = _mm_or_ps(hi, lo);
        __m128 minimum = _mm_setzero_ps();
        while (count >= 4) {
          const int aIndex = indices[0];
          const int bIndex = indices[1];
          const int cIndex = indices[2];
          const int dIndex = indices[3];
          indices += 4;
          CullingVolume::PlaneGroup group;
          group.a = volume.sampleProduct(aIndex, low, high);
          group.b = volume.sampleProduct(bIndex, low, high);
          group.c = volume.sampleProduct(cIndex, low, high);
          group.d = volume.sampleProduct(dIndex, low, high);
          const __m128 a = volume.sum(group.a);
          const __m128 b = volume.sum(group.b);
          const __m128 c = volume.sum(group.c);
          const __m128 d = volume.sum(group.d);
          minimum = _mm_min_ps(minimum,
                               _mm_min_ps(_mm_min_ps(a, b), _mm_min_ps(c, d)));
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
        if (_mm_movemask_ps(
                _mm_or_ps(_mm_cmplt_ps(minimum, _mm_setzero_ps()), outside)))
          continue;
      }
      mask |= bit;
    }
  }
  if (!mask)
    return false;
  ViewMaskList *output =
      listStorage
          ? reinterpret_cast<ViewMaskList *>(
                (reinterpret_cast<uintptr_t>(listStorage) + 7) & ~uintptr_t(7))
          : 0;
  output->append(mask);
  return true;
}
}   // namespace f4m_1428a67b0

// @f4 0x1428a6be0
namespace f4m_1428a6be0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct SubA0
{
    uint64_t ma0;
    uint64_t ma8;
    uint64_t mb0;
    uint8_t padb8[0x8];
    uint64_t mc0;
    uint64_t mc8;
    uint64_t md0;
    int md8;
    float mdc;
};

struct Object
{
    Object5* volatile m0;
    int m8;
    uint8_t padc[0x4];
    int m10;
    int m14;
    unsigned int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    void* m30;
    uint8_t pad38[0x10];
    int m48;
    int32_t m4c;
    unsigned char m50;
    uint8_t pad51[0x7];
    void* m58;
    unsigned char m60;
    uint8_t pad61[0x3f];
    SubA0 sub;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    void* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x30];
    bool m30;
    bool pad31[0x1f];
    int m50;
};

struct Object5
{
    void* m0;
    Object4* m8;
};

static inline void init_sub(SubA0* s)
{
    s->ma0 = 0;
    s->ma8 = 0;
    s->mb0 = 0;
    s->mc0 = 0;
    s->mc8 = 0;
    s->md0 = 0;
    s->md8 = 0;
    (&s->mdc)[0] = 3.402823466e+38f;
}

extern "C" void FUN_1428aa720(int, int, int, int, void*, void*) throw();
Object* FUN_1428a6be0(Object* apArg1, Object2* apArg2, bool apArg3, int apArg4, int apArg5)
{
    apArg1->m10 = apArg4;
    apArg1->m14 = apArg5;
    (&apArg1->m18)[0] = 0xffffffff;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    Object5* m0val = (Object5*)(apArg2->m0);
    init_sub(&apArg1->sub);
    apArg1->m0 = m0val;
    Object4* child = apArg2->m0->m8;
    if (child != 0 && child->m30 && !apArg3)
    {
        Object4* child2 = apArg1->m0->m8;
        int value2 = child2 ? child2->m50 : 0;
        apArg1->m48 = value2;
        FUN_1428aa720(apArg1->m10, apArg1->m14, value2, 1, &apArg1->m50, &apArg1->m4c);
        apArg1->m8 = 0;
        apArg1->m60 = 0;
        return apArg1;
    }
    apArg1->m48 = 1;
    *(uint64_t*)(0x4c + (uint8_t*)apArg1) = 1;
    apArg1->m8 = 0;
    void* value7 = apArg2->m0->m0;
    apArg1->m60 = 1;
    apArg1->m58 = value7;
    return apArg1;
}
}   // namespace f4m_1428a6be0

// @f4 0x1428a6d40
namespace f4m_1428a6d40 {
namespace Umbra
{
class StackAlloc
{
 private:
    unsigned char m_data[0x28];
};

class TagManager
{
 public:
    int push()
    {
        return m_current++;
    }

    int m_first;
    int m_current;
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

    TagManager* getTagManager()
    {
        return &m_tagManager;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
    unsigned char m_pad30[0x20];
    TagManager m_tagManager;
};

class TagScope
{
 public:
    TagScope(TagManager* manager) : m_manager(manager), m_tag(manager->push())
    {
    }

    ~TagScope()
    {
        if (m_manager)
            m_manager->m_current = m_tag;
    }

 private:
    TagManager* m_manager;
    int m_tag;
};

class DataArray
{
 public:
    const void* getPtr() const
    {
        return !m_offset ? 0 : (const char*)m_base + m_offset;
    }

    const void* m_base;
    unsigned int m_offset;
    int m_elemSize;
    int m_count;
};

class ArrayMapper;
void FUN_142904c20(ArrayMapper* mapper, size_t elemSize, size_t count);

class ArrayMapper
{
 public:
    ArrayMapper(QueryContext* context, const DataArray& array, size_t count);

 private:
    StackAlloc* m_allocator;
    void* m_data;
    void* m_mapped;
    TagScope m_scope;
    int m_elemSize;
    int m_pad2c;
    int m_pad30;
    int m_count;
};

// src: PDB 1.10.155 0x1428a6d40 (Umbra::ArrayMapper::ArrayMapper(QueryContext*, const DataArray&, size_t))
ArrayMapper::ArrayMapper(QueryContext* context, const DataArray& array, size_t count)
    : m_allocator(context->getAllocator()), m_scope(context->getTagManager())
{
    FUN_142904c20(this, array.m_elemSize, count);
    void* data = (void*)array.getPtr();
    m_count = array.m_count;
    m_data = data;
}
}
}   // namespace f4m_1428a6d40

// @f4 0x1428a6db0
namespace f4m_1428a6db0 {
namespace Umbra
{
class StackAlloc
{
 private:
    unsigned char m_data[0x28];
};

class TagManager
{
 public:
    int push()
    {
        return m_current++;
    }

    int m_first;
    int m_current;
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

    TagManager* getTagManager()
    {
        return &m_tagManager;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
    unsigned char m_pad30[0x20];
    TagManager m_tagManager;
};

class TagScope
{
 public:
    TagScope(TagManager* manager) : m_manager(manager), m_tag(manager->push())
    {
    }

    ~TagScope()
    {
        if (m_manager)
            m_manager->m_current = m_tag;
    }

 private:
    TagManager* m_manager;
    int m_tag;
};

class ArrayMapper;
void FUN_142904c20(ArrayMapper* mapper, size_t elemSize, size_t count);

class ArrayMapper
{
 public:
    ArrayMapper(QueryContext* context, size_t elemSize, size_t count);

 private:
    StackAlloc* m_allocator;
    void* m_data;
    void* m_mapped;
    TagScope m_scope;
    int m_elemSize;
    int m_pad2c;
    int m_pad30;
    int m_count;
};

// src: PDB 1.10.155 0x1428a6db0 (Umbra::ArrayMapper::ArrayMapper(QueryContext*, size_t, size_t))
ArrayMapper::ArrayMapper(QueryContext* context, size_t elemSize, size_t count)
    : m_allocator(context->getAllocator()), m_scope(context->getTagManager())
{
    FUN_142904c20(this, elemSize, count);
}
}
}   // namespace f4m_1428a6db0

// @f4 0x1428a6e10
namespace f4m_1428a6e10 {
extern "C" void FUN_1428a8b90(void* dst, void* src);

extern "C" void* FUN_1428a6e10(void* self, void* src)
{
    void* dst = self;
    void* alignedSrc;
    if (src == nullptr) {
        alignedSrc = nullptr;
    } else {
        alignedSrc = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(src) + 3) & ~static_cast<uintptr_t>(3));
    }
    void* alignedDst = nullptr;
    if (dst != nullptr) {
        alignedDst = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(dst) + 3) & ~static_cast<uintptr_t>(3));
    }
    FUN_1428a8b90(alignedDst, alignedSrc);
    return dst;
}
}   // namespace f4m_1428a6e10

// @f4 0x1428a6e50
namespace f4m_1428a6e50 {
namespace Umbra
{
enum MatrixFormat
{
    MF_COLUMN_MAJOR = 0,
    MF_ROW_MAJOR = 1
};

class Matrix4x4
{
 public:
    Matrix4x4& operator=(const Matrix4x4& o)
    {
        float* d = &m[0][0];
        const float* s = &o.m[0][0];
        for (int i = 0; i < 16; i++)
            d[i] = s[i];
        return *this;
    }

    void FUN_1428f9e20(const Matrix4x4& o);

    float m[4][4];
};

class Frustum
{
 public:
    float left;
    float right;
    float top;
    float bottom;
    float zNear;
    float zFar;
    int type;
};

class ImpCameraTransform;
void FUN_1428a77d0(ImpCameraTransform* imp);

class ImpCameraTransform
{
 public:
    ImpCameraTransform()
    {
        FUN_1428a77d0(this);
    }

    void setFrustum(const Frustum& frustum)
    {
        m_frustum = frustum;
        m_dirty = true;
    }

    unsigned char m_pad[0x154];
    Matrix4x4 m_worldToCamera;
    Frustum m_frustum;
    MatrixFormat m_format;
    bool m_dirty;
};

class CameraTransform
{
 public:
    CameraTransform(const Matrix4x4& worldToCamera, const Frustum& frustum, MatrixFormat format);

 private:
    ImpCameraTransform* getImp()
    {
        return !this ? 0 : (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    }

    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a6e50 (Umbra::CameraTransform::CameraTransform(const Matrix4x4&, const Frustum&, MatrixFormat))
CameraTransform::CameraTransform(const Matrix4x4& worldToCamera, const Frustum& frustum, MatrixFormat format)
{
    void* mem = !this ? 0 : (void*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    new (mem) ImpCameraTransform;
    getImp()->m_format = format;
    getImp()->setFrustum(frustum);
    ImpCameraTransform* imp = this ? (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    imp->m_worldToCamera = worldToCamera;
    imp->m_worldToCamera.FUN_1428f9e20(imp->m_worldToCamera);
    imp->m_dirty = true;
}
}
}   // namespace f4m_1428a6e50

// @f4 0x1428a6fb0
namespace f4m_1428a6fb0 {
namespace Umbra
{
class Matrix4x4;
class Vector3;

enum MatrixFormat
{
    MF_COLUMN_MAJOR = 0,
    MF_ROW_MAJOR = 1
};

class ImpCameraTransform;
void FUN_1428a77d0(ImpCameraTransform* imp);

class ImpCameraTransform
{
 public:
    ImpCameraTransform()
    {
        FUN_1428a77d0(this);
    }

    unsigned char m_pad[0x1b0];
    MatrixFormat m_format;
};

class CameraTransform
{
 public:
    enum DepthRange
    {
        DEPTHRANGE_ZERO_TO_ONE = 0,
        DEPTHRANGE_MINUS_ONE_TO_ONE = 1
    };

    CameraTransform(const Matrix4x4& worldToClip, const Vector3& position, DepthRange depthRange,
                    MatrixFormat format);

    void FUN_1428b8000(const Matrix4x4& worldToClip, const Vector3& position, DepthRange depthRange,
                       MatrixFormat format);

 private:
    ImpCameraTransform* getImp()
    {
        return this ? (ImpCameraTransform*)(((uintptr_t)this + 3) & ~(uintptr_t)3) : 0;
    }

    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a6fb0 (Umbra::CameraTransform::CameraTransform(const Matrix4x4&, const Vector3&, DepthRange, MatrixFormat))
CameraTransform::CameraTransform(const Matrix4x4& worldToClip, const Vector3& position, DepthRange depthRange,
                                 MatrixFormat format)
{
    void* mem = !this ? 0 : (void*)(((uintptr_t)this + 3) & ~(uintptr_t)3);
    new (mem) ImpCameraTransform;
    getImp()->m_format = format;
    FUN_1428b8000(worldToClip, position, depthRange, format);
}
}
}   // namespace f4m_1428a6fb0

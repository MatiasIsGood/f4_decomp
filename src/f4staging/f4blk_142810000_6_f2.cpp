// src/f4staging/f4blk_142810000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <immintrin.h>
#include <intrin.h>

// @f4 0x1428160a0
namespace f4m_1428160a0 {
struct Point3 {
  float x, y, z;
};
struct __declspec(align(16)) SceneVector {
  float x, y, z;
  SceneVector(float a, float b, float c) : x(a), y(b), z(c) {}
  SceneVector(const Point3 &point) : x(point.x), y(point.y), z(point.z) {}
  SceneVector(__m128 value) { _mm_store_ps(&x, value); }
  operator __m128() const { return _mm_load_ps(&x); }
};
struct SceneType;
extern SceneType DAT_145c0a280;
extern const __m128 DAT_142c4a520;
struct SourceLight {
  virtual void destroy() = 0;
  virtual void release() = 0;
  virtual SceneType *type() const = 0;
  char transformState[0x98];
  __m128 position;
  char lightState[0x88];
  float radius;
};
struct LightEntry {
  virtual void destroy() = 0;
  virtual void release() = 0;
  virtual void update() = 0;
  virtual bool disabled() const = 0;
  void retain() { _InterlockedIncrement(&refs); }
  void drop() {
    long count = _InterlockedDecrement(&refs);
    if (!count)
      release();
  }
  long refs;
  char lightState[0xb8 - 0xc];
  SourceLight *source;
};
template <class T> struct LightIterator {
  T *current;
  LightIterator(T *value) : current(value) {}

  LightIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const LightIterator &other) const {
    return current != other.current;
  }
  T operator*() const { return *current; }
};
template <class T> struct SceneList : BSTArrayHeapAllocator, BSTArrayBase {
  typedef LightIterator<T> iterator;
  T *entries() const { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
};
typedef SceneList<LightEntry *> LightList;
struct FadeNodeLightData {
  unsigned fence, accumulationFlags, listChanged;
  LightList entries;
};
// src: Public fade-node layout identifies the world bound and light list.
struct FadeNode {
  char nodeState[0xb0];
  Point3 center;
  float radius;
  char renderState[0x108 - 0xc0];
  unsigned __int64 flags;
  char lightingState[0x140 - 0x110];
  FadeNodeLightData lightData;
};
struct RenderScene {
  char nodeState[0x158];
  LightList lights;
  char viewState[0x300 - 0x158 - sizeof(LightList)];
  Point3 origin;
};
struct LightGroup {
  char nodeState[0x198];
  LightList lights;
};
struct LightRegion {
  char nodeState[0x140];
  LightList lights;
};
extern void FUN_1428b9c00(FadeNodeLightData *);
extern void FUN_1428b9c10(FadeNodeLightData *, FadeNode *);
extern bool FUN_14286e560();
extern bool FUN_14286e570();
extern void FUN_14286e9b0(FadeNode *);
extern void FUN_142814520(LightEntry *, FadeNode *);

static inline float lightDistance(__m128 delta) {
  __m128 square = _mm_mul_ps(delta, delta);
  __m128 zy = _mm_shuffle_ps(square, square, 0x66);
  square = _mm_add_ss(square, zy);
  zy = _mm_shuffle_ps(zy, zy, 0x55);
  __m128 sum = _mm_add_ss(square, zy);
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmpneq_ps(length, DAT_142c4a520), length));
}

static inline bool inLightRange(const SourceLight *light,
                                const SceneVector &center,
                                const SceneVector &origin, float radius) {
  bool inRange = light->type() == &DAT_145c0a280;
  if (!inRange) {
    SceneVector delta(_mm_sub_ps(_mm_sub_ps(light->position, center), origin));
    inRange = lightDistance(delta) - radius < light->radius;
  }
  return inRange;
}

bool FUN_1428160a0(FadeNode *geometry, RenderScene *scene, LightGroup *group,
                   LightRegion *region) {
  if (geometry) {
    FUN_1428b9c00(&geometry->lightData);
    SceneVector center(geometry->center);
    float radius = geometry->radius;
    SceneVector origin(scene->origin.x, scene->origin.y, scene->origin.z);
    if (group) {
      for (LightEntry *entry : group->lights) {
        if (entry && !entry->disabled()) {
          SourceLight *light = entry->source;
          if (inLightRange(light, center, origin, radius))
            FUN_142814520(entry, geometry);
        }
      }
    } else if (region) {
      for (LightEntry *entry : region->lights) {
        if (entry && !entry->disabled()) {
          SourceLight *light = entry->source;
          if (inLightRange(light, center, origin, radius))
            FUN_142814520(entry, geometry);
        }
      }
    } else {
      for (LightEntry *entry : scene->lights) {
        if (entry) {
          entry->retain();
          if (!entry->disabled()) {
            SourceLight *light = entry->source;
            if (inLightRange(light, center, origin, radius))
              FUN_142814520(entry, geometry);
          }
          entry->drop();
        }
      }
    }
    if (FUN_14286e560() && FUN_14286e570())
      FUN_14286e9b0(geometry);
    else
      FUN_1428b9c10(&geometry->lightData, geometry);
    geometry->flags |= 0x40000000;
  }
  return true;
}
}   // namespace f4m_1428160a0

// @f4 0x142816460
namespace f4m_142816460 {
struct Point3 {
  float x, y, z;
};
struct __declspec(align(16)) SceneVector {
  float x, y, z;
  SceneVector(float a, float b, float c) : x(a), y(b), z(c) {}
  SceneVector(const Point3 &point) : x(point.x), y(point.y), z(point.z) {}
  SceneVector(__m128 value) { _mm_store_ps(&x, value); }
  operator __m128() const { return _mm_load_ps(&x); }
};
struct SceneType;
extern SceneType DAT_145c0a280;
extern const __m128 DAT_142c4a520;
struct SourceLight {
  virtual void destroy() = 0;
  virtual void release() = 0;
  virtual SceneType *type() const = 0;
  char transformState[0x98];
  __m128 position;
  char lightState[0x88];
  float radius;
};
struct LightEntry {
  virtual void destroy() = 0;
  virtual void release() = 0;
  virtual void update() = 0;
  virtual bool disabled() const = 0;
  void retain() { _InterlockedIncrement(&refs); }
  void drop() {
    long count = _InterlockedDecrement(&refs);
    if (!count)
      release();
  }
  long refs;
  char lightState[0xb8 - 0xc];
  SourceLight *source;
};
template <class T> struct LightIterator {
  T *current;
  LightIterator(T *value) : current(value) {}

  LightIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const LightIterator &other) const {
    return current != other.current;
  }
  T operator*() const { return *current; }
};
template <class T> struct SceneList : BSTArrayHeapAllocator, BSTArrayBase {
  typedef LightIterator<T> iterator;
  T *entries() const { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
};
typedef SceneList<LightEntry *> LightList;
struct FadeNodeLightData {
  unsigned fence, accumulationFlags, listChanged;
  LightList entries;
};
// src: Public fade-node layout identifies the world bound and light list.
struct FadeNode {
  char nodeState[0xb0];
  Point3 center;
  float radius;
  char renderState[0x108 - 0xc0];
  unsigned __int64 flags;
  char lightingState[0x140 - 0x110];
  FadeNodeLightData lightData;
};
struct RenderScene {
  char nodeState[0x158];
  LightList lights;
  char viewState[0x300 - 0x158 - sizeof(LightList)];
  Point3 origin;
};
struct LightGroup {
  char nodeState[0x198];
  LightList lights;
};
struct LightRegion {
  char nodeState[0x140];
  LightList lights;
};
extern void FUN_1428b9c00(FadeNodeLightData *);
extern void FUN_1428b9c10(FadeNodeLightData *, FadeNode *);
extern bool FUN_14286e560();
extern bool FUN_14286e570();
extern void FUN_14286e9b0(FadeNode *);
extern void FUN_142814570(LightEntry *, FadeNode *);

static inline float lightDistance(__m128 delta) {
  __m128 square = _mm_mul_ps(delta, delta);
  __m128 zy = _mm_shuffle_ps(square, square, 0x66);
  square = _mm_add_ss(square, zy);
  zy = _mm_shuffle_ps(zy, zy, 0x55);
  __m128 sum = _mm_add_ss(square, zy);
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmpneq_ps(length, DAT_142c4a520), length));
}

static inline bool inLightRange(const SourceLight *light,
                                const SceneVector &center,
                                const SceneVector &origin, float radius) {
  bool inRange = light->type() == &DAT_145c0a280;
  if (!inRange) {
    SceneVector delta(_mm_sub_ps(_mm_sub_ps(light->position, center), origin));
    inRange = lightDistance(delta) - radius < light->radius;
  }
  return inRange;
}

bool FUN_142816460(FadeNode *geometry, RenderScene *scene, LightGroup *group,
                   LightRegion *region) {
  if (geometry) {
    FUN_1428b9c00(&geometry->lightData);
    SceneVector center(geometry->center);
    float radius = geometry->radius;
    SceneVector origin(scene->origin.x, scene->origin.y, scene->origin.z);
    if (group) {
      for (LightEntry *entry : group->lights) {
        if (entry && !entry->disabled()) {
          SourceLight *light = entry->source;
          if (inLightRange(light, center, origin, radius))
            FUN_142814570(entry, geometry);
        }
      }
    } else if (region) {
      for (LightEntry *entry : region->lights) {
        if (entry && !entry->disabled()) {
          SourceLight *light = entry->source;
          if (inLightRange(light, center, origin, radius))
            FUN_142814570(entry, geometry);
        }
      }
    } else {
      for (LightEntry *entry : scene->lights) {
        if (entry) {
          entry->retain();
          if (!entry->disabled()) {
            SourceLight *light = entry->source;
            if (inLightRange(light, center, origin, radius))
              FUN_142814570(entry, geometry);
          }
          entry->drop();
        }
      }
    }
    if (FUN_14286e560() && FUN_14286e570())
      FUN_14286e9b0(geometry);
    else
      FUN_1428b9c10(&geometry->lightData, geometry);
    geometry->flags |= 0x40000000;
  }
  return true;
}
}   // namespace f4m_142816460

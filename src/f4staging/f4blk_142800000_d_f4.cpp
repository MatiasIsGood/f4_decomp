// src/f4staging/f4blk_142800000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <utility>
#include <xmmintrin.h>

// @f4 0x14280ddc0
namespace f4m_14280ddc0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
static inline void *allocate(size_t bytes, unsigned alignment, bool aligned) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(&DAT_1438cc980, bytes, alignment, aligned);
}
extern long DAT_145c08e70;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  NiRefObject() : references(0) { _InterlockedIncrement(&DAT_145c08e70); }
};
template <class T> struct NiPointer {
  T *object;
  NiPointer(T *value) : object(value) {
    if (value)
      _InterlockedIncrement(&value->references);
  }
  NiPointer(const NiPointer &rhs) : object(rhs.object) {
    T *next = rhs.object;
    if (next)
      _InterlockedIncrement(&next->references);
    object = next;
  }
  void set(T *next) {
    T *old = object;
    if (old != next) {
      if (next)
        _InterlockedIncrement(&next->references);
      object = next;
      if (old && !_InterlockedDecrement(&old->references))
        old->DeleteThis();
    }
  }
};
struct Point {
  float x, y, z;
  Point() {}
  Point(float a, float b, float c) : x(a), y(b), z(c) {}
  Point(const Point &p) : x(p.x), y(p.y), z(p.z) {}
};
struct Matrix {
  __m128 row[3];
  Matrix(const Matrix &other) {
    _mm_store_ps((float *)&row[0], _mm_load_ps((const float *)&other.row[0]));
    _mm_store_ps((float *)&row[1], _mm_load_ps((const float *)&other.row[1]));
    _mm_store_ps((float *)&row[2], _mm_load_ps((const float *)&other.row[2]));
  }
};
struct BSMultiBoundShape;
extern void FUN_141cc2c50(BSMultiBoundShape *);
struct __declspec(novtable) BSMultiBoundShape {
  virtual ~BSMultiBoundShape();
  virtual void DeleteThis();
  long references;
  unsigned shapeState[4];
  BSMultiBoundShape() { FUN_141cc2c50(this); }
};

struct BSMultiBoundAABB : BSMultiBoundShape {
  virtual ~BSMultiBoundAABB();
  __declspec(align(16)) Point center;
  __declspec(align(16)) Point extents;
  BSMultiBoundAABB(const Point &p, const Point &half)
      : center(p), extents(half) {}
};
struct BSMultiBoundOBB : BSMultiBoundAABB {
  virtual ~BSMultiBoundOBB();
  Matrix rotation;
  BSMultiBoundOBB(const Point &p, const Point &half, const Matrix &m)
      : BSMultiBoundAABB(p, half), rotation(m) {}
};
struct Bound {
  char sceneState[0x18];
  NiPointer<BSMultiBoundShape> shape;
};
extern Bound *FUN_141caa870(void *);
struct Texture;
struct ReleaseQueue {
  char state[24];
};
extern void FUN_1400f06c0(ReleaseQueue *, Texture *);
struct ReleaseBuckets {
  ReleaseQueue queues[64];
  volatile unsigned current;
  void enqueue(Texture *entry, unsigned ix) {
    FUN_1400f06c0(&queues[ix % 64], entry);
  }
  void release(Texture *entry) { enqueue(entry, current + 63); }
};
struct ResourceManager {
  char state[0x22700];
  ReleaseBuckets pending;
};
extern ResourceManager *DAT_1458d0800;
extern bool FUN_141b6e100(Texture *);

struct TextureRef {
  Texture *texture;
  TextureRef() : texture(0) {}
  void take(TextureRef &other) {
    Texture *old = texture;
    if (other.texture != old) {
      TextureRef transferred;
      std::swap(transferred.texture, other.texture);
      *this = transferred;
      if (old) {
        ResourceManager *manager = DAT_1458d0800;
        if (FUN_141b6e100(old))
          manager->pending.release(old);
      }
    }
  }
};
namespace BSDeferredDecal {
struct BSDFDecal : NiRefObject {
  virtual ~BSDFDecal();
  TextureRef textures[10];
  NiPointer<NiRefObject> parent;
  Bound *bound;
  Matrix rotation;
  Point position;
  __declspec(align(16)) Point dimensions;
  float falloff, opacity;
  unsigned short layer;
  unsigned char flags, mode, age, fade;
  unsigned short state;
  unsigned char channel;
  BSDFDecal(const Point &, const Matrix &, float, float, float, TextureRef *,
            unsigned char, unsigned short, NiRefObject *, float, unsigned char,
            unsigned char);
};
} // namespace BSDeferredDecal
// Constructs a deferred decal and its bounding box.
// src: PC_PDB_2019 0x14280ddc0
BSDeferredDecal::BSDFDecal::BSDFDecal(
    const Point &p, const Matrix &m, float width, float height, float depth,
    TextureRef *source, unsigned char decalFlags, unsigned short decalLayer,
    NiRefObject *owner, float attenuation, unsigned char decalChannel,
    unsigned char decalMode)
    : parent(owner), rotation(m), position(p) {
  opacity = 1.f;
  dimensions.x = width;
  dimensions.y = height;
  dimensions.z = depth;
  falloff = attenuation;
  layer = decalLayer;
  flags = decalFlags;
  mode = decalMode;
  age = 0;
  fade = 1;
  state = 0;
  channel = decalChannel;
  // Q14: explicit stride offset keeps SIB base/index order [rdi + r15 + 0x10].
  ptrdiff_t decalDelta =
      reinterpret_cast<char *>(this) - reinterpret_cast<char *>(source);
  for (unsigned i = 0; i < 10; ++i) {
    TextureRef *srcSlot = source + i;
    TextureRef *dstSlot = reinterpret_cast<TextureRef *>(
        reinterpret_cast<char *>(srcSlot) + decalDelta +
        offsetof(BSDFDecal, textures));
    dstSlot->take(*srcSlot);
  }
  if (decalLayer == 0) {
    void *mem = allocate(sizeof(Bound), 0, false);
    bound = mem ? FUN_141caa870(mem) : 0;
    void *storage = allocate(sizeof(BSMultiBoundOBB), 16, true);
    BSMultiBoundOBB *box =
        storage
            ? new (storage)
                  BSMultiBoundOBB(position,
                                  Point(dimensions.x * .5f, dimensions.y * .5f,
                                        dimensions.z * .5f),
                                  rotation)
            : 0;
    bound->shape.set(box);
  } else
    bound = 0;
}
}   // namespace f4m_14280ddc0

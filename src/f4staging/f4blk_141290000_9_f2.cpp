// src/f4staging/f4blk_141290000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1412990f0
namespace f4m_1412990f0 {
struct ZoomPoint {
  float x, y, z;
  ZoomPoint minus(const ZoomPoint &rhs) const {
    ZoomPoint result = {x - rhs.x, y - rhs.y, z - rhs.z};
    return result;
  }
  float squaredLength() const {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    return sum;
  }
  void normalize() {
    float length = sqrtf(squaredLength());
    if (length > 1.0e-6f) {
      float scale = 1.0f / length;
      x *= scale;
      y *= scale;
      z *= scale;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
  }
};
struct __declspec(align(16)) SceneTransform {
  float rotation[3][4];
  ZoomPoint translation;
  float scale;
};
struct SceneBound {
  ZoomPoint center;
  float radius;
};
struct LoadingSceneNode {
  virtual ~LoadingSceneNode();
  virtual void DeleteThis();
  long references;
  char objectData[0x24];
  SceneTransform local, world;
  SceneBound bound;
  void retain() { _InterlockedIncrement(&references); }
  void release() {
    if (!_InterlockedDecrement(&references))
      DeleteThis();
  }
};
struct LoadingNodePtr {
  LoadingSceneNode *node;
  LoadingNodePtr(LoadingSceneNode *value = 0) : node(value) {
    if (node)
      node->retain();
  }
  LoadingNodePtr(const LoadingNodePtr &value) {
    LoadingSceneNode *ptr = value.node;
    if (ptr)
      ptr->retain();
    node = ptr;
  }
  ~LoadingNodePtr() {
    if (node)
      node->release();
  }
};
struct LoadingModelEntry {
  char resourceKey[12];
  volatile unsigned int state;
  char resourceLinks[16];
  LoadingNodePtr model;
  bool ready() const {
    unsigned int stage = state & 0x70000000;
    return stage == 0x30000000 || stage == 0x40000000;
  }
};
struct LoadingModelView {
  char menuData[0x118];
  LoadingModelEntry *resource;
  LoadingSceneNode *camera;
  char inputData[0x84];
  float zoom, minimumZoom, maximumZoom;
  char modelData[0x48];
  float maximumX, maximumZ, minimumX, minimumZ;
  unsigned __int64 currentState;
  char transitionData[0x18];
  unsigned __int64 previousState;
};
struct LoadingSceneManager;
extern LoadingSceneManager *DAT_145a5f890;
extern void *FUN_1409e5b00(LoadingSceneManager *manager);

inline float ClampZoom(float value, float low, float high) {
  if (value > high)
    value = high;
  else if (value < low)
    value = low;
  return value;
}

void FUN_1412990f0(LoadingModelView *view, float step) throw() {
  float next =
      ClampZoom(view->zoom + step, view->minimumZoom, view->maximumZoom);
  float change = next - view->zoom;
  if (fabsf(change) > 0.0f) {
    view->zoom = next;
    LoadingNodePtr model = view->resource && view->resource->ready()
                               ? LoadingNodePtr(view->resource->model)
                               : LoadingNodePtr();
    void *scene = FUN_1409e5b00(DAT_145a5f890);
    if (model.node && scene) {
      ZoomPoint direction = {0.0f, 1.0f, 0.0f};
      if (view->camera) {
        direction = view->camera->world.translation;
        direction.normalize();
      }
      float distance = change * model.node->bound.radius;
      direction.x *= distance;
      direction.y *= distance;
      direction.z *= distance;
      ZoomPoint position = model.node->local.translation.minus(direction);
      if (view->minimumX > position.x)
        position.x = view->minimumX;
      if (view->maximumX < position.x)
        position.x = view->maximumX;
      if (view->minimumZ > position.z)
        position.z = view->minimumZ;
      if (view->maximumZ < position.z)
        position.z = view->maximumZ;
      model.node->local.translation = position;
    }
    view->previousState = view->currentState;
  }
}
}   // namespace f4m_1412990f0

// @f4 0x141299b30
namespace f4m_141299b30 {
class ScrapHeap {
public:
  void *FUN_141b13f70(uint64_t aSize, uint64_t aAlignment);
  void FUN_141b14580(void *apMem);
};
class MemoryManager {
public:
  static void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    MemoryManager::FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
class NiMatrix3 {
public:
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
  static void FUN_141b92030(const NiMatrix3 &rot, const NiPoint3 &trn,
                            unsigned int uiVertexCount,
                            const NiPoint3 *pInVertex, NiPoint3 *pOutVertex);
};
class NiTransform {
public:
  NiMatrix3 rotate;
  union {
    float packed[4];
    struct {
      NiPoint3 translate;
      float scale;
    };
  };
  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }
};

namespace BSGraphics {
class DynamicTriShape;
class TriShapeDataAccess {
public:
  char pad00[0x28];
  unsigned char *pVertexData;
};
class Renderer {
public:
  TriShapeDataAccess *FUN_141d0dd30(DynamicTriShape *apTriShape,
                                    bool abWaitUntilReady);
  void FUN_141d0dec0(TriShapeDataAccess *apTSDA);
};
}
extern BSGraphics::Renderer DAT_1461e0900;

class BSDynamicTriShape;

class BSGeometry {
public:
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  char pad08[0x68];
  NiTransform kWorld;
};

class BSDynamicTriShape {
public:
  char pad00[0x148];
  BSGraphics::DynamicTriShape *pDynamicData;
  uint64_t vertexDesc;
  char pad158[0xc];
  unsigned short usVertexCount;
  uint64_t FUN_141bb1620() const;
};


extern float FUN_140261cc0(unsigned short Value);

__forceinline __m128 LoadHalf4(const unsigned short *p) {
  __declspec(align(16)) float t[4];
  t[0] = FUN_140261cc0(p[0]);
  t[1] = FUN_140261cc0(p[1]);
  t[2] = FUN_140261cc0(p[2]);
  t[3] = FUN_140261cc0(p[3]);
  return _mm_load_ps(t);
}

__forceinline void StoreFloat3(NiPoint3 *d, __m128 v) {
  __m128 t1 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 t2 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&d->x, v);
  _mm_store_ss(&d->y, t1);
  _mm_store_ss(&d->z, t2);
}

inline float Min(float a, float b) { return a < b ? a : b; }
inline float Max(float a, float b) { return a > b ? a : b; }
struct Closure {
  float &maxX;
  float &maxY;
  float &minZ;
  float &maxZ;
  int FUN_141299b30(BSGeometry *apGeom);
};

// src: PC_PDB_2019 0x141299b30
int Closure::FUN_141299b30(BSGeometry *apGeom) {
  BSDynamicTriShape *tri = apGeom->IsDynamicTriShape();
  BSGraphics::DynamicTriShape *dyn = tri ? tri->pDynamicData : 0;
  unsigned int j = 0;
  if (dyn) {
    NiTransform ktrans;
    ktrans.rotate = apGeom->kWorld.rotate;
    ktrans.scale = 1.0f;
    ktrans.setVector(apGeom->kWorld.vector());
    unsigned int count = tri->usVertexCount;

    NiPoint3 *verts = static_cast<NiPoint3 *>(
        GetMemoryManager().GetThreadScrapHeap()->FUN_141b13f70(count * sizeof(NiPoint3), 8));
    NiPoint3 *world = static_cast<NiPoint3 *>(
        GetMemoryManager().GetThreadScrapHeap()->FUN_141b13f70(count * sizeof(NiPoint3), 8));

    BSGraphics::TriShapeDataAccess *access =
        DAT_1461e0900.FUN_141d0dd30(dyn, true);
    unsigned char *data = access->pVertexData;
    unsigned int stride = (tri->vertexDesc << 2) & 0x3c;
    uint64_t desc = tri->FUN_141bb1620();
    uint64_t flags = desc & 0x40100000000000ULL;
    int r = (flags == 0x40100000000000ULL || flags == 0) ? 1 : 0;
    bool full = r == 1;
    for (unsigned int i = 0; i < count; ++i) {
      if (full)
        verts[i] = *reinterpret_cast<const NiPoint3 *>(data + i * stride);
      else
        StoreFloat3(&verts[i], LoadHalf4(reinterpret_cast<const unsigned short *>(data + i * stride)));
    }
    NiMatrix3::FUN_141b92030(ktrans.rotate, ktrans.translate, count, verts, world);
    for (; j < count; ++j) {
      if (world[j].x > maxX)
        maxX = world[j].x;
      if (world[j].y > maxY)
        maxY = world[j].y;
      minZ = Min(world[j].z, minZ);
      maxZ = Max(world[j].z, maxZ);
    }
    DAT_1461e0900.FUN_141d0dec0(access);
    GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(verts);
    GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(world);
  }
  return 0;
}
}   // namespace f4m_141299b30

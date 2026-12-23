// src/f4staging/f4blk_142800000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <utility>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14280e140
namespace f4m_14280e140 {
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
struct DecalData {
  char placement[0x68];
  NiPointer<NiRefObject> parent;
  char attachment[0x1c];
  Point dimensions;
  char materialState[8];
  float falloff;
  char surface[0x28];
  unsigned char flags, blend, channel, modes[3], mode;
  char renderFlags[0xe1 - 0xd3];
  unsigned char fade;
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
  BSDFDecal(const Point &, const Matrix &, const DecalData &, TextureRef *,
            unsigned short);
};
} // namespace BSDeferredDecal
// Constructs a deferred decal and its bounds from the creation data.
// src: PC_PDB_2019 0x14280e140
BSDeferredDecal::BSDFDecal::BSDFDecal(const Point &p, const Matrix &m,
                                     const DecalData &data, TextureRef *source,
                                     unsigned short decalLayer)
    : parent(data.parent), rotation(m), position(p),
      dimensions(data.dimensions), falloff(data.falloff), opacity(1.f),
      layer(decalLayer), flags(data.flags), mode(data.mode), age(0),
      fade(data.fade), state(0), channel(data.channel) {
  for (unsigned i = 0; i < 10; ++i)
    textures[i].take(source[i]);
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
}   // namespace f4m_14280e140

// @f4 0x14280ebb0
namespace f4m_14280ebb0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }
};
template<class T> class NiPointer {
public:
    T *m_pObject;
    ~NiPointer() {
        T *object = m_pObject;
        if (object)
            object->DecRefCount();
    }
};
class BSLight : public NiRefObject {};
class BSShadowDirectionalLight : public BSLight {};
class BSFogProperty : public NiRefObject {};
class NiTexture : public NiRefObject {};
namespace BSDeferredDecal { class BSDFDecal : public NiRefObject {}; }
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
    void Clear() {
        T *entries = static_cast<T *>(data);
        if (entries) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                entries[i].~T();
            Deallocate();
            size = 0;
        }
    }
};
class BSShadowLight;
extern void FUN_141b10fc0(BSTArrayBase *self);
extern void FUN_141b11250(BSTArrayHeapAllocator *self);
template<> inline BSTArray<BSShadowLight *>::~BSTArray() {
    Clear();
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
class NiNode {
public:
    virtual ~NiNode();
    char nodeState[0x138];
};
class ShadowSceneNode : public NiNode {
public:
    char visibleLightCounts[0x18];
    BSTArray<NiPointer<BSLight> > lLightList, lShadowLightList, lAmbientLightList, lLightQueueAdd, lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    BSTArray<NiPointer<BSDeferredDecal::BSDFDecal> > DecalList;
    unsigned __int64 DecalListLock;
    BSLight *pSunLight, *pCloudSunLight;
    BSShadowDirectionalLight *pSunShadowLight;
    BSLight *pLocalSunLight;
    float AverageLightPos[3];
    unsigned char cSceneGraphIndex;
    char lightSettings[11];
    NiPointer<BSFogProperty> spFog;
    class BSPortalGraph *pBSPortalGraph;
    BSTArray<BSShadowLight *> lShadowLightAccum;
    char lightingState[0x320 - 0x258];
    NiPointer<NiTexture> spWetnessEnvMap;
    float fWindMagnitude;
    virtual ~ShadowSceneNode();
};
extern ShadowSceneNode *DAT_146721b70[];
extern void FUN_1427d6190(int aiIndex, ShadowSceneNode *apSSN);
extern void FUN_142810740(ShadowSceneNode *self);

// src: PC_PDB_2019 0x14280ebb0
ShadowSceneNode::~ShadowSceneNode() {
    if (DAT_146721b70[cSceneGraphIndex] == this)
        FUN_1427d6190(cSceneGraphIndex, 0);
    FUN_142810740(this);
    delete pSunLight;
    delete pSunShadowLight;
    lLightQueueAdd.Clear();
    lLightQueueRemove.Clear();
    pBSPortalGraph = 0;
}
}   // namespace f4m_14280ebb0

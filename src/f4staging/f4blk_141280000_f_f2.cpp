// src/f4staging/f4blk_141280000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x14128f200
namespace f4m_14128f200 {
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
  char pad150[0x14];
  unsigned short usVertexCount;
  uint64_t FUN_141bb1620() const;
};


static inline unsigned int HalfToFloatBits(unsigned short aValue) {
  unsigned int mantissa = aValue & 0x3ff;
  unsigned int exponent;
  if ((aValue & 0x7c00) != 0) {
    exponent = (aValue >> 10) & 0x1f;
  } else if (mantissa != 0) {
    exponent = 1;
    do {
      exponent--;
      mantissa <<= 1;
    } while ((mantissa & 0x400) == 0);
    mantissa &= 0x3ff;
  } else {
    exponent = static_cast<unsigned int>(-112);
  }
  return ((aValue & 0x8000) << 16) |
         ((exponent + 112) << 23) | (mantissa << 13);
}

__declspec(align(16)) union VectorU32 {
  unsigned int u[4];
  __m128 v;
};

__forceinline __m128 LoadHalf4(const unsigned short *p) {
  VectorU32 r = {{HalfToFloatBits(p[0]), HalfToFloatBits(p[1]),
                  HalfToFloatBits(p[2]), HalfToFloatBits(p[3])}};
  return r.v;
}

__forceinline void StoreFloat3(NiPoint3 *d, __m128 v) {
  __m128 t1 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 t2 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&d->x, v);
  _mm_store_ss(&d->y, t1);
  _mm_store_ss(&d->z, t2);
}

inline void SetMin(float &r, float v) { r = r < v ? r : v; }
inline void SetMax(float &r, float v) { r = r > v ? r : v; }
struct Closure {
  float &maxRadSq;
  float &minZ;
  float &maxZ;
  int FUN_14128f200(BSGeometry *apGeom);
};

// src: PC_PDB_2019 0x14128f200
int Closure::FUN_14128f200(BSGeometry *apGeom) {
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
    uint64_t desc = tri->FUN_141bb1620();
    unsigned int stride = (desc << 2) & 0x3c;
    for (unsigned int i = 0; i < count; ++i) {
      StoreFloat3(&verts[i], LoadHalf4(reinterpret_cast<const unsigned short *>(data + i * stride)));
    }
    NiMatrix3::FUN_141b92030(ktrans.rotate, ktrans.translate, count, verts, world);
    for (; j < count; ++j) {
      float x = verts[j].x, y = verts[j].y;
      float radSq = x * x + y * y;
      if (radSq > maxRadSq)
        maxRadSq = radSq;
      SetMin(minZ, verts[j].z);
      SetMax(maxZ, verts[j].z);
    }
    DAT_1461e0900.FUN_141d0dec0(access);
    GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(verts);
    GetMemoryManager().GetThreadScrapHeap()->FUN_141b14580(world);
  }
  return 0;
}
}   // namespace f4m_14128f200

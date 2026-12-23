// src/f4staging/f4blk_141cf0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>

// @f4 0x141cf7500
namespace f4m_141cf7500 {
typedef uint64_t vfunc_t(...);

class BSDynamicTriShape;
class BSProceduralLightningTasklet;
namespace BSProceduralGeometry {
class Geometry;
namespace Lightning {
struct GenerationParams;
class Instance;
struct ProcessParams;
}
}
namespace BSProceduralGeometry { BSDynamicTriShape * CreateDynamicTriShape(BSProceduralGeometry::Geometry &); }
namespace BSProceduralGeometry { namespace Lightning { bool CreateInstance(BSProceduralGeometry::Lightning::GenerationParams const &, BSProceduralGeometry::Lightning::Instance &); }}
namespace BSProceduralGeometry { namespace Lightning { void Process(BSProceduralGeometry::Lightning::ProcessParams const &, BSProceduralGeometry::Lightning::Instance &); }}
class BSProceduralLightningTasklet {
public:
    virtual void Process();
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_20(uint8_t * v4, uint8_t * v6)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v6);
    if (count == 0) {
        (*(void (**)(uint8_t *))(*(int64_t *)v4 + 8))(v4);
    }
    return count;
}

// src: PC_PDB_2019 0x141cf7500
void BSProceduralLightningTasklet::Process()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    int v2;
    uint8_t *v4;
    bool v5;
    uint8_t *v6;

    MemoryContextScope ctx0(0x5c);
    v1 = self + 0xbc;
    v2 = _InterlockedExchangeAdd((long *)&*(int *)v1, 1);
    if ((2 < v2 + 1U) && (v5 = BSProceduralGeometry::Lightning::CreateInstance(*(BSProceduralGeometry::Lightning::GenerationParams const *)((uint8_t *)(self + 0x98)), *(BSProceduralGeometry::Lightning::Instance *)((uint8_t *)(self + 0x20))), v5)) {
        BSProceduralGeometry::Lightning::Process(*(BSProceduralGeometry::Lightning::ProcessParams const *)((uint8_t *)(self + 0xa0)), *(BSProceduralGeometry::Lightning::Instance *)((uint8_t *)(self + 0x20)));
        v6 = ((uint8_t *)(BSProceduralGeometry::CreateDynamicTriShape(*(BSProceduralGeometry::Geometry *)((uint8_t *)(self + 0x20)))));
        v4 = *(uint8_t **)(self + 0x90);
        if (v4 != v6) {
            if (v6 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v6 + 8));
            }
            *(uint8_t **)(self + 0x90) = v6;
            if (v4 != (uint8_t *)0x0) {
                v6 = v4 + 8;
                decref_20(v4, v6);
            }
        }
    }
    self[0xc0] = (uint8_t)0x1;
    v1 = self + 0xbc;
    if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
        ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)self))(self,1);
    }
    v1 = self + 0xbc;
    if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
        ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)self))(self,1);
    }
    return;
}
}   // namespace f4m_141cf7500

// @f4 0x141cf7f90
namespace f4m_141cf7f90 {
extern const float DAT_14384f340[];

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 operator*(float t) const {
    NiPoint3 p = {x * t, y * t, z * t};
    return p;
  }
  void operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
  }
};
class NiColorA {
public:
  NiColorA(float red, float green, float blue, float alpha)
      : r(red), g(green), b(blue), a(alpha) {}
  float r, g, b, a;
};
class NiMatrix3;
extern const NiMatrix3 DAT_143848810;
extern const NiPoint3 DAT_145c08da0;
class NiUpdateData {
public:
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};
class NiAVObject {
public:
  void Update(NiUpdateData &);
};
class NiNode : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *ptr;
};
class BSGeometryConstructor {
  char TriShapeConstructor[40], LinesConstructor[40];
  NiPointer<NiNode> spParentNode;

public:
  BSGeometryConstructor(NiNode *);
  ~BSGeometryConstructor();
  void AddSphere(float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &,
                 unsigned);
  void Flush();
};
template <class T>
class CurveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const {
    return static_cast<const T *>(data)[i];
  }
};
class BSBezierCurve {
  CurveArray<NiPoint3> PointsA;

protected:
  float GetBernsteinValue(unsigned n, unsigned i, float t) const {
    float first = t == 0 && float(i) == 0 ? 1.0f : powf(t, float(i));
    float second = n == i && t == 1 ? 1.0f : powf(1.0f - t, float(n - i));
    float coefficient =
        DAT_14384f340[n] / (DAT_14384f340[n - i] * DAT_14384f340[i]);
    return coefficient * first * second;
  }
  NiPoint3 GetPosition(float time) const {
    NiPoint3 point = DAT_145c08da0;
    unsigned count = PointsA.size;

    for (unsigned i = 0; i < count; ++i)
      point += PointsA[i] * GetBernsteinValue(count - 1, i, time);
    return point;
  }

public:
  void GenerateDebugGeometry(NiPointer<NiNode> &, float, unsigned, float) const;
};

// src: PC_PDB_2019 0x141cf7f90
void BSBezierCurve::GenerateDebugGeometry(NiPointer<NiNode> &arspNode,
                                          float afControlPointGeometryRadius,
                                          unsigned auiNumDisplaySamples,
                                          float afSampleGeometryRadius) const {
  BSGeometryConstructor geomConstructor(arspNode.ptr);
  for (unsigned i = 0; i < PointsA.size; ++i)
    geomConstructor.AddSphere(afControlPointGeometryRadius, PointsA[i],
                              NiColorA(1, 0, 1, 1), DAT_143848810, 0);
  for (unsigned i = 1; i < auiNumDisplaySamples; ++i) {
    NiPoint3 point = GetPosition(float(i) / float(auiNumDisplaySamples));
    geomConstructor.AddSphere(afSampleGeometryRadius, point,
                              NiColorA(0, 0, 1, 1), DAT_143848810, 0);
  }
  geomConstructor.Flush();
  NiUpdateData updateData;
  arspNode.ptr->Update(updateData);
}
}   // namespace f4m_141cf7f90

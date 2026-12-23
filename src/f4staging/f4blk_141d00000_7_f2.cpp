// src/f4staging/f4blk_141d00000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x141d07740
namespace f4m_141d07740 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class NiColorA;
extern const void *DAT_142c49db8[], *DAT_142c496c8[];
extern bool FUN_141b10f40(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  void reserve(unsigned count) {
    Functor f = {DAT_142c49db8, this};
    FUN_141b10f40(&elements, &f, capacity, count, sizeof(T));
  }
  template <class U> unsigned append(U value, bool checkIndex) {
    Functor f = {DAT_142c49db8, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = DAT_142c496c8;
    if (!checkIndex || index != ~0u)
      new (static_cast<T *>(data) + index) T(static_cast<T>(value));
    return index;
  }
};
extern const float DAT_14384f608;
class BSRingConstructor {
public:
  virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &,
                                  BSScrapArray<NiColorA> &,
                                  BSScrapArray<unsigned short> &);
  float fOuterRadius, fInnerRadius;
  unsigned uiSlices;
};
// src: PC_PDB_2019 0x141d07740
bool BSRingConstructor::CreateTriangleData(
    BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray,
    BSScrapArray<unsigned short> &arIndicesArray) {
  float increment = DAT_14384f608 / uiSlices;
  arVertexArray.reserve(2 * (uiSlices + 1));
  arIndicesArray.reserve(6 * uiSlices);
  for (unsigned i = 0; i < uiSlices; ++i) {
    float angle = i * increment;
    float s = sinf(angle);
    float c = cosf(angle);
    arVertexArray.append(NiPoint3(fOuterRadius * s, fOuterRadius * c, 0), true);
    arVertexArray.append(NiPoint3(fInnerRadius * s, fInnerRadius * c, 0), true);
  }
  if (fOuterRadius > 0.f) arVertexArray.append(NiPoint3(0, 0, 0), true);
  if (fInnerRadius > 0.f) arVertexArray.append(NiPoint3(0, 0, 0), true);
  for (unsigned i = 0; i < uiSlices; ++i) {
    unsigned outer = i << 1;
    unsigned inner = 2 * i + 1;
    unsigned nextOuter = 0, nextInner = 1;
    if (i < uiSlices - 1) {
      nextOuter = outer + 2;
      nextInner = inner + 2;
    }
    arIndicesArray.append(outer, false);
    arIndicesArray.append(inner, false);
    arIndicesArray.append(nextOuter, false);
    arIndicesArray.append(nextInner, false);
    arIndicesArray.append(nextOuter, false);
    arIndicesArray.append(inner, false);
  }
  return true;
}
}   // namespace f4m_141d07740

// src/f4staging/f4blk_141d00000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x141d08500
namespace f4m_141d08500 {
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
extern float DAT_14609bf70;
class BSDiskConstructor {
public:
  virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &,
                                  BSScrapArray<NiColorA> &,
                                  BSScrapArray<unsigned short> &);
  float fRadius, fStartAngle, fEndAngle;
  unsigned uiSlices;
};
// src: PC_PDB_2019 0x141d08500
bool BSDiskConstructor::CreateTriangleData(
    BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray,
    BSScrapArray<unsigned short> &arIndicesArray) {
  float increment = DAT_14384f608 / uiSlices;
  arVertexArray.reserve(uiSlices + 1);
  arIndicesArray.reserve(3 * uiSlices);
  float invTurn = 1.0f / DAT_14609bf70;
  float start = fStartAngle * uiSlices * invTurn;
  float lo = float(int(start));
  int first = int(start - lo < 0 ? lo - 1.0f : lo);
  float end = fEndAngle * uiSlices * invTurn;
  float hi = float(int(end));
  int last = int(hi - end < 0 ? hi + 1.0f : hi);
  if (fStartAngle >= fEndAngle)
    first -= uiSlices;
  for (int i = first; i <= last; ++i) {
    float angle = i == first  ? fStartAngle
                  : i == last ? fEndAngle
                              : i * increment;
    float x = fRadius * sinf(angle);
    float y = fRadius * cosf(angle);
    arVertexArray.append(NiPoint3(x, y, 0), true);
  }
  unsigned center = arVertexArray.append(NiPoint3(0, 0, 0), true);
  unsigned count = last - first + 1;
  for (unsigned i = 0; i < count; ++i) {
    arIndicesArray.append(i + 1, false);
    arIndicesArray.append(i, false);
    arIndicesArray.append(center, false);
  }
  return true;
}
}   // namespace f4m_141d08500

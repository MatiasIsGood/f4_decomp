// src/f4staging/f4blk_141d00000_6_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x141d062e0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141d062e0 {
#define NIPOINT3_SPECIAL_MEMBERS

class NiColorA;

extern const void *DAT_142c49db8[], *DAT_142c496c8[];
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  void reserve(unsigned count) {
    Functor f = {DAT_142c49db8, this};
    elements.SetAllocSize(
        reinterpret_cast<const BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        count, sizeof(T));
  }
  unsigned addUninitialized() {
    Functor f = {DAT_142c49db8, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = DAT_142c496c8;
    return index;
  }
  void append(const T &value) {
    unsigned index = addUninitialized();
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
template <> void BSScrapArray<NiPoint3>::append(const NiPoint3 &value) {
  unsigned index = addUninitialized();
  if (index != ~0u)
    new (static_cast<NiPoint3 *>(data) + index)
        NiPoint3(value.x, value.y, value.z);
}
extern const float DAT_14384f608;
class BSCylinderConstructor {
public:
  virtual bool CreateWireData(BSScrapArray<NiPoint3> &,
                              BSScrapArray<NiColorA> &,
                              BSScrapArray<unsigned char> &);
  float fTopRadius, fBottomRadius, fHeight;
  unsigned uiSlices;
  bool bTube;
};
// src: PC_PDB_2019 0x141d062e0
bool BSCylinderConstructor::CreateWireData(
    BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray,
    BSScrapArray<unsigned char> &arBoolArray) {
  float ringAngle = DAT_14384f608 / uiSlices;
  unsigned spokes = uiSlices / 2;
  float spokeAngle = DAT_14384f608 / spokes;
  float height = fHeight;
  float heightInSegments = height * (1.0f / 256.0f);
  float rounded = float(int(heightInSegments));
  if (rounded - heightInSegments < 0.0f)
    rounded += 1.0f;
  unsigned segments = static_cast<unsigned>(rounded);
  float fraction = 1.0f / segments;
  float rise = fraction * height;
  arVertexArray.reserve(segments * (uiSlices + 1) + spokes * 2);
  arBoolArray.reserve(segments * (uiSlices + 1) + spokes * 2);
  for (unsigned ring = 0; ring <= segments; ++ring) {
    float radius =
        fBottomRadius + (fTopRadius - fBottomRadius) * ring * fraction;
    float height = ring * rise - 0.5f * fHeight;
    for (unsigned i = 0; i < uiSlices; ++i) {
      float angle = i * ringAngle;
      NiPoint3 vertex;
      vertex.z = height;
      vertex.y = radius * cosf(angle);
      vertex.x = radius * sinf(angle);
      arVertexArray.append(vertex);
      arBoolArray.append(1);
    }
    arVertexArray.append(NiPoint3(0, radius, height));
    arBoolArray.append(0);
  }
  for (unsigned i = 0; i < spokes; ++i) {
    float angle = i * spokeAngle;
    float s = sinf(angle), c = cosf(angle);
    NiPoint3 bottom;
    bottom.z = -0.5f * fHeight;
    bottom.y = c * fBottomRadius;
    bottom.x = s * fBottomRadius;
    arVertexArray.append(bottom);
    NiPoint3 top;
    top.z = 0.5f * fHeight;
    top.y = c * fTopRadius;
    top.x = s * fTopRadius;
    arVertexArray.append(top);
    arBoolArray.append(1);
    arBoolArray.append(0);
  }
  return true;
}
}   // namespace f4m_141d062e0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

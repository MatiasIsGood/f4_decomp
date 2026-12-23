// src/f4staging/f4blk_141d00000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x141d00520
namespace f4m_141d00520 {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  T *begin() const { return empty() ? 0 : static_cast<T *>(data); }
  T *end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
};

class NiBound {
public:
  void Merge(const NiBound *apBound);
  NiPoint3 m_kCenter;
  float m_fRadius;
};

class BSTriShape {
public:
  virtual ~BSTriShape();
  char pad08[0x120 - 0x8];
  NiBound kModelBound;
  char pad130[0x1c0 - 0x130];
};

class BSCombinedTriShape : public BSTriShape {
public:
  struct WorldData {
    char pad00[0xd0];
    NiBound kWorldBound;
    char padE0[0xf0 - 0xe0];
  };
  void CheckModelBounds();
  BSTArray<WorldData> WorldDatas;
};

// src: PC_PDB_2019 0x141d00520
void BSCombinedTriShape::CheckModelBounds() {
  NiBound &kBound = kModelBound;
  const NiBound &first = WorldDatas[0].kWorldBound;
  float fFirstRadius = first.m_fRadius;
  kBound.m_kCenter = first.m_kCenter;
  kBound.m_fRadius = fFirstRadius;
  for (WorldData *it = WorldDatas.begin(), *last = WorldDatas.end(); it != last; ++it)
    kBound.Merge(&it->kWorldBound);
  for (WorldData *it = WorldDatas.begin(), *last = WorldDatas.end(); it != last; ++it) {
    float dx = kBound.m_kCenter.x - it->kWorldBound.m_kCenter.x;
    float dz = kBound.m_kCenter.z - it->kWorldBound.m_kCenter.z;
    float dy = kBound.m_kCenter.y - it->kWorldBound.m_kCenter.y;
    float fDistSq = dx * dx;
    fDistSq += dy * dy;
    fDistSq += dz * dz;
    float fRadius = sqrtf(fDistSq) + it->kWorldBound.m_fRadius;
    if (fRadius > kModelBound.m_fRadius)
      kModelBound.m_fRadius = fRadius;
  }
}
}   // namespace f4m_141d00520

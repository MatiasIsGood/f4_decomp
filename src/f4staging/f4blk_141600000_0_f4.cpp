// src/f4staging/f4blk_141600000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141600f90
namespace f4m_141600f90 {
extern const char DAT_142dbe6e0[];
extern const char DAT_142cfcc10[];
extern const char DAT_142dbe6f0[];
namespace hkcdDynamicTree {
struct CodecRawUlong {
  hkAabb m_aabb;
  hkUlong m_parent, m_children[2];
};
struct DynamicStoragePtr {
  hkArray<CodecRawUlong> m_nodes;
  hkUlong m_firstFree;
  DynamicStoragePtr() : m_firstFree(0) {}
};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  hkUlong m_root;
  Tree() {
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_path = 0;
    m_numLeaves = 0;
  }
  template <class Other> void copyTo(Other &output) const;
  hkSimdFloat32 computeCost() const;
  hkResult rebuildBranchSAH(hkUlong branch, hkBool minimize, int numBins,
                            int bottomUpThreshold);
  void rebuildGlobalSAH(int minBins, int maxBins, int step);
};

// src: PC_PDB_2019 0x141600f90
template <>
void Tree<DynamicStoragePtr>::rebuildGlobalSAH(int minBins, int maxBins,
                                               int step) {
  Tree current;
  copyTo(current);
  hkSimdFloat32 initial;
  {
    const hkSimdFloat32 measured = current.computeCost();
    initial = measured;
  }
  if (minBins <= maxBins) {
    hkSimdFloat32 cost;
    cost = initial;
    for (int i = minBins; i <= maxBins; i += step) {
      rebuildBranchSAH(m_root, true, i, 16);
      hkSimdFloat32 newCost;
      {
        const hkSimdFloat32 &measured = computeCost();
        newCost.m_real = measured.m_real;
      }
      if (newCost < cost) {
        {
          char reportBuf[512];
          hkErrStream ostr(reportBuf, sizeof(reportBuf));
          ostr << DAT_142dbe6e0 << i << DAT_142cfcc10 << newCost.getReal();
          hkError::messageReport(-1, reportBuf, DAT_142dbe6f0, 720);
        }
        copyTo(current);
        cost = newCost;
      }
    }
  }
  current.copyTo(*this);
}
} // namespace hkcdDynamicTree
}   // namespace f4m_141600f90

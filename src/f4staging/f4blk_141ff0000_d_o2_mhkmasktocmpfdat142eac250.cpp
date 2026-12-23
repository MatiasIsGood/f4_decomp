// src/f4staging/f4blk_141ff0000_d_o2_mhkmasktocmpfdat142eac250.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142eac250
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int DAT_142eac250[64];

// @f4 0x141ffd910
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToFirstIndex")
namespace f4m_141ffd910 {

#define hkVector4Comparison_maskToFirstIndex DAT_142dcab80
#define HK_MASKTOCMP_F DAT_142eac250

namespace hkcdPlaneWeldUtilImpl {
// src: PC_PDB_2019 0x141ffd910
void approximateNormal(const hkcdPlanarGeometryPrimitives::Plane &plane,
                       hkIntVector &planeNormalOut) {
  hkInt64Vector4 vNrm;
  plane.getExactNormal(vNrm);
  hkInt64Vector4 vAbsNrm;
  vAbsNrm.setAbs(vNrm);
  const hkInt64 dominant =
      vNrm.getComponent(vAbsNrm.getIndexOfMaxComponent<3>());
  const int amount =
      33 - hkMath::countLeadingZeros<hkUint64>(hkMath::abs(dominant));
  const int shift = amount > 0 ? amount : 0;
  if (dominant < 0)
    vNrm.setNeg<4>(vNrm);
  planeNormalOut.set((int)(vNrm.getComponent<0>() >> shift),
                     (int)(vNrm.getComponent<1>() >> shift),
                     (int)(vNrm.getComponent<2>() >> shift), 0);
}
} // namespace hkcdPlaneWeldUtilImpl
}   // namespace f4m_141ffd910
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToFirstIndex")

// src/f4staging/f4blk_142030000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142036ed0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace f4m_142036ed0 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_signMask DAT_142db9e00
#define hkSse_pi DAT_142db9e10
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450

class hkaLookAtIkSolver {
public:
  static void sphericalFromCartesian(hkVector4f &cartesianInSphericalOut);
};

// src: PC_PDB_2019 0x142036ed0
void hkaLookAtIkSolver::sphericalFromCartesian(
    hkVector4f &cartesianInSphericalOut) {
  const hkSimdFloat32 epsilon = hkSimdFloat32::fromFloat(0.0001f);
  hkSimdFloat32 radius = cartesianInSphericalOut.length<3>();
  if (radius < epsilon) {
    cartesianInSphericalOut.setZero();
    return;
  }
  hkSimdFloat32 x = cartesianInSphericalOut.getComponent<0>();
  hkSimdFloat32 y = cartesianInSphericalOut.getComponent<1>();
  hkSimdFloat32 elevation = hkSimdFloat32::fromFloat(hkMath::asin(
      (cartesianInSphericalOut.getComponent<2>() / radius).getReal()));
  hkSimdFloat32 azimuth = hkVector4UtilImpl<hkFloat32>::atan2(y, x);
  cartesianInSphericalOut.set(radius, azimuth, elevation,
                              hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}
}   // namespace f4m_142036ed0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")

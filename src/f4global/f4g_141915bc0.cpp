// src: PC_PDB_2019 0x141915bc0
extern "C" { extern __declspec(align(16)) const int DAT_142eac0c0[16 * 4]; }
#define g_vectorfConstants DAT_143828450
#define g_vectordConstants DAT_1438287f0
#define hkSse_sinCoeff0 DAT_142db9da0
#define hkSse_sinCoeff1 DAT_142db9db0
#define hkSse_sinCoeff2 DAT_142db9dc0
#define hkSse_cosCoeff0 DAT_142db9dd0
#define hkSse_cosCoeff1 DAT_142db9de0
#define hkSse_cosCoeff2 DAT_142db9df0
#define hkSse_signMask DAT_142db9e00
#define hkSse_pi DAT_142db9e10
#define hkSse_twoPi DAT_142db9e20
#define hkSse_piOver2 DAT_142db9e30
#define hkSse_fourOverPi DAT_142db9e40
#define hkSse_DP1 DAT_142db9e50
#define hkSse_DP2 DAT_142db9e60
#define hkSse_DP3 DAT_142db9e70
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_intOne DAT_142db9ec0
#define hkSse_D_sinCoeff0 DAT_142db9ed0
#define hkSse_D_sinCoeff1 DAT_142db9ee0
#define hkSse_D_sinCoeff2 DAT_142db9ef0
#define hkSse_D_sinCoeff3 DAT_142db9f00
#define hkSse_D_sinCoeff4 DAT_142db9f10
#define hkSse_D_sinCoeff5 DAT_142db9f20
#define hkSse_D_cosCoeff0 DAT_142db9f30
#define hkSse_D_cosCoeff1 DAT_142db9f40
#define hkSse_D_cosCoeff2 DAT_142db9f50
#define hkSse_D_cosCoeff3 DAT_142db9f60
#define hkSse_D_cosCoeff4 DAT_142db9f70
#define hkSse_D_cosCoeff5 DAT_142db9f80
#define hkSse_D_atanP0 DAT_142db9f90
#define hkSse_D_atanP1 DAT_142db9fa0
#define hkSse_D_atanP2 DAT_142db9fb0
#define hkSse_D_atanP3 DAT_142db9fc0
#define hkSse_D_atanP4 DAT_142db9fd0
#define hkSse_D_atanQ1 DAT_142db9fe0
#define hkSse_D_atanQ2 DAT_142db9ff0
#define hkSse_D_atanQ3 DAT_142dba000
#define hkSse_D_atanQ4 DAT_142dba010
#define hkSse_D_atanQ5 DAT_142dba020
#define hkSse_D_twoPi DAT_142dba030
#define hkSse_D_pi DAT_142dba040
#define hkSse_D_piOver2 DAT_142dba050
#define hkSse_D_piOver4 DAT_142dba060
#define hkSse_D_fourOverPi DAT_142dba070
#define hkSse_D_DP1 DAT_142dba080
#define hkSse_D_DP2 DAT_142dba090
#define hkSse_D_DP3 DAT_142dba0a0
#define hkSse_doubleHalf DAT_142dba0b0
#define hkSse_doubleOne DAT_142dba0c0
#define hkSse_D_signMask DAT_142dba0d0
#include "hkPlanarPrelude.h"

namespace HavokError { struct hkFileLine { const char* f; int l; }; }
namespace hkaQuantizedAnimationBuilder { struct Range { hkUint8 d[16]; }; }
namespace hkRadixSort { struct SortData32 { hkUint32 a, b; }; }
namespace hkTaskScheduler { struct TaskInfo { hkUint8 d[24]; }; }
struct hkMassElement { hkUint8 d[80]; };
namespace hknpShapeScalingUtil { struct ShapePair { hkUint8 d[16]; }; }
struct hknpMotion { hkUint8 d[160]; };

void (hk4xVector2f::*g_ref)(const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&) = &hk4xVector2f::set;

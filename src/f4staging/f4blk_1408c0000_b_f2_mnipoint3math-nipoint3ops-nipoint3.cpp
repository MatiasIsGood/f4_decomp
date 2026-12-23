// src/f4staging/f4blk_1408c0000_b_f2_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1408cbe90
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408cbe90 {
// flags: /O2 /GS- /MD /EHsc /GR /fp:fast
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// NiPoint3::UnitCross (src: PC_PDB_2019 0x1400ddc30), called out of line as in the game.
void FUN_1400ddc30(const NiPoint3* apThis, NiPoint3* apResult, const NiPoint3* apOther);

template <class T> class CombatFlagsT {
public:
  T Flags;
};

namespace CombatMathUtilities {

class Shape {
public:
  unsigned short usID;
  unsigned char ucType;
  CombatFlagsT<char> Flags;
};

template <class T> class ShapeT : public Shape {
};

class Plane {
public:
  NiPoint3 Normal;
  float fPosition;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
  Plane m_Plane;
  NiPoint3 Point;
};

inline float Sign(float v) { return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : 0.0f); }

// src: PC_PDB_2019 0x1408cbe90
NiPoint3 CalculateSupport(const HalfSpace& arHalfSpace, const NiPoint3& arDirection) {
  NiPoint3 result(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z);
    if (arDirection.Dot(arHalfSpace.m_Plane.Normal) < 0.0f) {
    float fScale = 10240.0f / arDirection.Length(); result = NiPoint3(arHalfSpace.Point) + arDirection * fScale;
    return result;
  }
  NiPoint3 direction(arDirection.x, arDirection.y, arDirection.z);
  NiPoint3 vec1;
  FUN_1400ddc30(&arHalfSpace.m_Plane.Normal, &vec1, &NiPoint3::UNIT_Z);
  const NiPoint3& rN = arHalfSpace.m_Plane.Normal; NiPoint3 kCross(rN.y * vec1.z - rN.z * vec1.y, rN.z * vec1.x - rN.x * vec1.z, rN.x * vec1.y - rN.y * vec1.x);
  float fLength = kCross.Length();
  NiPoint3 vec2;
  if (fLength > 1e-06f) vec2 = kCross / fLength; else vec2 = NiPoint3(0.0f, 0.0f, 0.0f);
  float fSign1 = Sign(direction.Dot(vec1));
  float fDot2 = (vec2.y * direction.y + vec2.x * direction.x + vec2.z * direction.z);
  vec1 *= fSign1 * 10240.0f;
  vec2 *= Sign(fDot2) * 10240.0f;
  NiPoint3 kP(arHalfSpace.Point); result.x = kP.x + vec1.x + vec2.x; result.y = kP.y + vec1.y + vec2.y; result.z = kP.z + vec1.z + vec2.z;
  return result;
}

} // namespace CombatMathUtilities
}   // namespace f4m_1408cbe90
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

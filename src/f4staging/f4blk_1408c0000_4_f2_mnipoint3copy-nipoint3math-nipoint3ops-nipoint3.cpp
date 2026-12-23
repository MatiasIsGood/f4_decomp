// src/f4staging/f4blk_1408c0000_4_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>

// @f4 0x1408c46b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408c46b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern unsigned DAT_145a5cfcc;
extern const __m128 DAT_142c5aed0;
namespace DirectX { void XMScalarSinCos(float *pSin, float *pCos, float Value); }
extern const __m128 DAT_142c5aeb0, DAT_142c5af30, DAT_142c86a60;

struct RotationMatrix {
  __m128 x, y, z;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DAT_142c5af30);
    matrix.z = DAT_142c5aed0;
    return matrix;
  }
  static RotationMatrix aroundX(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_load_ss(&cosAngle), s = _mm_set_ss(sinAngle);
    matrix.y = _mm_shuffle_ps(c, s, 0xc3);
    matrix.z = _mm_mul_ps(_mm_shuffle_ps(matrix.y, matrix.y, 0xd8), DAT_142c86a60);
    matrix.x = DAT_142c5aeb0;
    return matrix;
  }
};

struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
  PackedRow &operator+=(PackedRow v) {
    lanes = _mm_add_ps(lanes, v.lanes);
    return *this;
  }
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct BasisMatrix {
  PackedRow x, y, z;
  void set(const RotationMatrix &basis) {
    x = basis.x;
    y = basis.y;
    z = basis.z;
  }
  BasisMatrix operator*(const BasisMatrix &other) const {
    BasisMatrix result;
    result.x = other.transform(x);
    result.y = other.transform(y);
    result.z = other.transform(z);
    return result;
  }
  PackedRow transform(PackedRow v) const {
    PackedRow a = x * v.splat<0>();
    PackedRow b = y * v.splat<1>();
    PackedRow c = z * v.splat<2>();
    PackedRow sum = a;
    sum += b;
    sum += c;
    return sum;
  }
};

namespace CombatMathUtilities {
template<class Derived> class ShapeT {
public:
  unsigned short flags;
  unsigned char group, options;
  ShapeT(unsigned layer = DAT_145a5cfcc)
      : flags(0), group(static_cast<unsigned char>(layer)), options(0) {}
};

class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;

  Box(const NiPoint3 &arPoint1, const NiPoint3 &arPoint2, float afWidth, float afHeight);
};

// src: PC_PDB_2019 0x1408c46b0
Box::Box(const NiPoint3 &arPoint1, const NiPoint3 &arPoint2, float afWidth, float afHeight)
    : HalfExtents(afWidth * 0.5f, 0, afHeight * 0.5f) {
  NiPoint3 vec = arPoint2 - arPoint1;
  HalfExtents.y = 0.5f * vec.UnitizeGetLength();
  Center = arPoint1 + vec * HalfExtents.y;
  const float halfPi = 1.5707963268f;
  float angle = vec.z > -1 ? (vec.z < 1 ? asinf(vec.z) : halfPi) : -halfPi;

  BasisMatrix pitch, heading;
  pitch.set(RotationMatrix::aroundX(-angle));
  heading.set(RotationMatrix::aroundZ(-vec.GetZAngleFromVector()));
  BasisMatrix rotation = heading * pitch;

  NiPoint4 &axisX = Orientation.m_pEntry[0];
  NiPoint4 &axisY = Orientation.m_pEntry[1];
  NiPoint4 &axisZ = Orientation.m_pEntry[2];
  axisX.v.x = rotation.x.lanes.m128_f32[0];
  axisY.v.x = rotation.y.lanes.m128_f32[0];
  axisX.v.y = rotation.x.lanes.m128_f32[1];
  axisX.v.z = rotation.x.lanes.m128_f32[2];
  axisX.v.w = rotation.x.lanes.m128_f32[3];
  axisY.v.y = rotation.y.lanes.m128_f32[1];
  axisY.v.z = rotation.y.lanes.m128_f32[2];
  axisY.v.w = rotation.y.lanes.m128_f32[3];

  _mm_store_ss(&axisZ.v.x, rotation.z.lanes);
  _mm_store_ss(&axisZ.v.y, _mm_shuffle_ps(rotation.z.lanes, rotation.z.lanes, _MM_SHUFFLE(1, 1, 1, 1)));
  _mm_store_ss(&axisZ.v.z, _mm_shuffle_ps(rotation.z.lanes, rotation.z.lanes, _MM_SHUFFLE(2, 2, 2, 2)));
  _mm_store_ss(&axisZ.v.w, _mm_shuffle_ps(rotation.z.lanes, rotation.z.lanes, _MM_SHUFFLE(3, 3, 3, 3)));
}
}
}   // namespace f4m_1408c46b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

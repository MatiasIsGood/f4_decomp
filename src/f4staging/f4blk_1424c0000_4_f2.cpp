// src/f4staging/f4blk_1424c0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <float.h>
#include <xmmintrin.h>
#include <math.h>

// @f4 0x1424c4570
namespace f4m_1424c4570 {
namespace BSNavmeshMath
{
class OrientedBoundingBox
{
public:
	bool Contains2D(NiPoint3 const& arPoint) const;

	NiTransform Transform;
	NiPoint3 MinLocalPos;
	NiPoint3 MaxLocalPos;
};
}

// Q14: Inlined NiPoint3A with 16-byte alignment and SIMD operators
// (shared NiPoint3A.h lacks align(16) and NiTransform.h declares Invert and operator* out of line).
struct __declspec(align(16)) OBB_AlignedPoint3 : public NiPoint3
{
	OBB_AlignedPoint3() {}
	OBB_AlignedPoint3(const NiPoint3& akPt) { x = akPt.x; y = akPt.y; z = akPt.z; }
	OBB_AlignedPoint3(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }
	OBB_AlignedPoint3(const __m128& akVec) { *reinterpret_cast<__m128*>(this) = akVec; }

	OBB_AlignedPoint3 operator+(const OBB_AlignedPoint3& akOther) const
	{
		return OBB_AlignedPoint3(_mm_add_ps(*reinterpret_cast<const __m128*>(this), *reinterpret_cast<const __m128*>(&akOther)));
	}

	OBB_AlignedPoint3 operator*(float afScale) const
	{
		return OBB_AlignedPoint3(_mm_mul_ps(_mm_load_ps(&x), _mm_set_ps1(afScale)));
	}

	unsigned char pad_000c[0x4];
};

static inline void InvertTransform(const NiTransform& akSrc, NiTransform& arDest)
{
	using namespace DirectX;

	XMMATRIX mRotation(
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[0].m_pt),
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[1].m_pt),
		_mm_load_ps(akSrc.m_Rotate.m_pEntry[2].m_pt),
		g_XMIdentityR3.v);
	XMMATRIX mInverseRotation;

	// Q14: DirectX::XMMatrixTranspose expanded with vTranslateScale before vTemp4 and dead r[3] write.
	XMVECTOR vTemp1 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(1, 0, 1, 0));
	XMVECTOR vTemp3 = _mm_shuffle_ps(mRotation.r[0], mRotation.r[1], _MM_SHUFFLE(3, 2, 3, 2));
	XMVECTOR vTemp2 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(1, 0, 1, 0));
	XMVECTOR vTranslateScale = _mm_load_ps(&akSrc.m_Translate.x);
	XMVECTOR vTemp4 = _mm_shuffle_ps(mRotation.r[2], mRotation.r[3], _MM_SHUFFLE(3, 2, 3, 2));

	mInverseRotation.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
	mInverseRotation.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
	mInverseRotation.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
	mInverseRotation.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));

	XMVECTOR vInvScale = XMVectorReciprocal(XMVectorSplatW(vTranslateScale));
	XMVECTOR vNegTranslate = XMVectorNegate(vTranslateScale);

	_mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, mInverseRotation.r[0]);
	_mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, mInverseRotation.r[1]);
	_mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, mInverseRotation.r[2]);

	XMVECTOR vRotatedTranslate =
		XMVectorSplatX(vNegTranslate) * mInverseRotation.r[0] +
		XMVectorSplatY(vNegTranslate) * mInverseRotation.r[1] +
		XMVectorSplatZ(vNegTranslate) * mInverseRotation.r[2];
	XMVECTOR vInvTranslate = XMVectorMultiply(vRotatedTranslate, vInvScale);

	XMVECTOR vSwapped = _mm_shuffle_ps(vInvTranslate, vInvTranslate, _MM_SHUFFLE(0, 2, 1, 3));
	vSwapped = _mm_move_ss(vSwapped, vInvScale);
	_mm_store_ps(&arDest.m_Translate.x, _mm_shuffle_ps(vSwapped, vSwapped, _MM_SHUFFLE(0, 2, 1, 3)));
}

static inline OBB_AlignedPoint3 TransformPoint(const NiTransform& akXF, const NiPoint3& akPoint)
{
	return OBB_AlignedPoint3(
		akXF.m_Rotate.m_pEntry[0].v.x * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.x * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.x * akPoint.z,
		akXF.m_Rotate.m_pEntry[0].v.y * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.y * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.y * akPoint.z,
		akXF.m_Rotate.m_pEntry[0].v.z * akPoint.x +
			akXF.m_Rotate.m_pEntry[1].v.z * akPoint.y +
			akXF.m_Rotate.m_pEntry[2].v.z * akPoint.z) *
		akXF.m_fScale +
		OBB_AlignedPoint3(akXF.m_Translate);
}

// src: PC_PDB_2019 0x1424c4570
bool BSNavmeshMath::OrientedBoundingBox::Contains2D(NiPoint3 const& arPoint) const
{
	NiTransform inverseXF;
	inverseXF.m_fScale = 1.0f;
	InvertTransform(Transform, inverseXF);

	OBB_AlignedPoint3 localPos = TransformPoint(inverseXF, arPoint);
	return localPos.x >= MinLocalPos.x && localPos.x <= MaxLocalPos.x &&
	       localPos.y >= MinLocalPos.y && localPos.y <= MaxLocalPos.y;
}
}   // namespace f4m_1424c4570

// @f4 0x1424c4760
namespace f4m_1424c4760 {
struct BoundsPoint {
  float x, y, z;
  BoundsPoint &operator=(const BoundsPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  BoundsPoint() {}
  BoundsPoint(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct __declspec(align(16)) PackedBoxVector {
  union {
    float coordinates[3];
    __m128 packed;
  };

  PackedBoxVector operator*(float scale) const {
    PackedBoxVector result;
    result.packed =
        _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
    return result;
  }

  PackedBoxVector &operator+=(PackedBoxVector rhs) {
    packed = _mm_add_ps(packed, rhs.packed);
    return *this;
  }

  PackedBoxVector operator+(PackedBoxVector rhs) const {
    PackedBoxVector sum = *this;
    sum += rhs;
    return sum;
  }
};

struct TransformedBounds {
  float basis[3][4];
  BoundsPoint translation;
  float scale;
  BoundsPoint lower, upper;
};

struct AxisBounds {
  BoundsPoint lower, upper;
};

// src: reasoned from the extrema of the eight transformed corners
AxisBounds &ComputeWorldBoxBounds(AxisBounds &result,
                                  const TransformedBounds &box) {
  result.lower = BoundsPoint(FLT_MAX, FLT_MAX, FLT_MAX);
  result.upper = BoundsPoint(-FLT_MAX, -FLT_MAX, -FLT_MAX);
  const BoundsPoint corners[8] = {
      BoundsPoint(box.lower.x, box.lower.y, box.lower.z),
      BoundsPoint(box.upper.x, box.lower.y, box.lower.z),
      BoundsPoint(box.lower.x, box.upper.y, box.lower.z),
      BoundsPoint(box.upper.x, box.upper.y, box.lower.z),
      BoundsPoint(box.lower.x, box.lower.y, box.upper.z),
      BoundsPoint(box.upper.x, box.lower.y, box.upper.z),
      BoundsPoint(box.lower.x, box.upper.y, box.upper.z),
      BoundsPoint(box.upper.x, box.upper.y, box.upper.z)};
  for (int i = 0; i < 8; ++i) {
    const BoundsPoint &p = corners[i];
    PackedBoxVector offset;
    offset.coordinates[0] = box.translation.x;
    offset.coordinates[1] = box.translation.y;
    offset.coordinates[2] = box.translation.z;
    PackedBoxVector rotation;
    const float y = p.y;
    const float x = p.x;
    const float z = p.z;
    for (int j = 0; j < 3; ++j)
      rotation.coordinates[j] =
          box.basis[0][j] * x + box.basis[1][j] * y + box.basis[2][j] * z;
    const PackedBoxVector world = offset + rotation * box.scale;
    const __m128 point = world.packed;
    result.lower.x = !(point.m128_f32[0] < result.lower.x) ? result.lower.x
                                                           : point.m128_f32[0];
    result.lower.y = !(point.m128_f32[1] < result.lower.y) ? result.lower.y
                                                           : point.m128_f32[1];
    result.lower.z = !(point.m128_f32[2] < result.lower.z) ? result.lower.z
                                                           : point.m128_f32[2];
    result.upper.x = !(point.m128_f32[0] > result.upper.x) ? result.upper.x
                                                           : point.m128_f32[0];
    result.upper.y = !(point.m128_f32[1] > result.upper.y) ? result.upper.y
                                                           : point.m128_f32[1];
    result.upper.z = !(point.m128_f32[2] > result.upper.z) ? result.upper.z
                                                           : point.m128_f32[2];
  }
  return result;
}
}   // namespace f4m_1424c4760

// @f4 0x1424c49e0
namespace f4m_1424c49e0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};  // src: PC_PDB_2019

class BSNavmeshMath {  // src: PC_PDB_2019 0x1424c49e0
public:
    static float DistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC,
                                  const NiPoint3A& arLineEndC);
};

namespace {
inline float SumComponents(__m128 products) {  // src: reasoned name for summing three spatial components
    __m128 yz = _mm_shuffle_ps(products, products, _MM_SHUFFLE(2, 1, 2, 1));
    products = _mm_add_ss(products, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    products = _mm_add_ss(products, yz);
    return products.m128_f32[0];
}
}

// src: PC_PDB_2019 0x1424c49e0
float BSNavmeshMath::DistanceFromLine(const NiPoint3A& arPointC, const NiPoint3A& arLineStartC,
                                     const NiPoint3A& arLineEndC) {
    const __m128 start = _mm_load_ps(&arLineStartC.x);
    const __m128 point = _mm_load_ps(&arPointC.x);
    __m128 line = _mm_load_ps(&arLineEndC.x);
    line = _mm_sub_ps(line, start);
    __m128 offset = point;
    __m128 lineSquares = line;
    offset = _mm_sub_ps(offset, start);
    lineSquares = _mm_mul_ps(lineSquares, line);
    offset = _mm_mul_ps(offset, line);
    const float projection = SumComponents(offset) / SumComponents(lineSquares);
    const __m128 scaled = _mm_mul_ps(_mm_set1_ps(projection), line);
    const __m128 closest = _mm_add_ps(scaled, start);
    const __m128 displacement = _mm_sub_ps(point, closest);
    const float lengthSquared = SumComponents(_mm_mul_ps(displacement, displacement));
    return sqrtf(lengthSquared);
}
}   // namespace f4m_1424c49e0

// @f4 0x1424c4ae0
namespace f4m_1424c4ae0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};

class BSNavmeshMath {
public:
  static float DistanceFromSegment(const NiPoint3 &aPoint, const NiPoint3 &aSegmentStart, const NiPoint3 &aSegmentEnd, bool *apRetInSegment, NiPoint3 *apPointOnSegment);
};

// src: PC_PDB_2019 0x1424c4ae0
float BSNavmeshMath::DistanceFromSegment(const NiPoint3 &aPoint, const NiPoint3 &aSegmentStart, const NiPoint3 &aSegmentEnd, bool *apRetInSegment, NiPoint3 *apPointOnSegment) {
  NiPoint3 segment = aSegmentEnd - aSegmentStart;
  float t = (aPoint.x - aSegmentStart.x) * segment.x + (aPoint.y - aSegmentStart.y) * segment.y + (aPoint.z - aSegmentStart.z) * segment.z;
  if (t <= 0.0f) {
    if (apRetInSegment)
      *apRetInSegment = false;
    if (apPointOnSegment)
      *apPointOnSegment = aSegmentStart;
    return (aPoint - aSegmentStart).Length();
  }
  float lengthSq = segment.SqrLength();
  if (lengthSq <= t) {
    if (apRetInSegment)
      *apRetInSegment = false;
    if (apPointOnSegment)
      *apPointOnSegment = aSegmentEnd;
    return (aPoint - aSegmentEnd).Length();
  }
  t /= lengthSq;
  NiPoint3 onSegment = segment * t + aSegmentStart;
  if (apRetInSegment)
    *apRetInSegment = true;
  if (apPointOnSegment)
    *apPointOnSegment = onSegment;
  return (aPoint - onSegment).Length();
}
}   // namespace f4m_1424c4ae0

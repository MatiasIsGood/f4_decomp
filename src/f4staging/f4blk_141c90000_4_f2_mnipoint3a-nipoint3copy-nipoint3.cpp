// src/f4staging/f4blk_141c90000_4_f2_mnipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <math.h>

// @f4 0x141c94140
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c94140 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class NiPlane {
public:
  NiPoint3 m_kNormal;
  float m_fConstant;
};

class NiFrustum {
public:
  float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
  bool m_bOrtho;
};

class NiAVObject {
public:
  char objectData[0x30];
  NiTransform m_kLocal, m_kWorld;
  unsigned char sceneData[0x70];
};

class NiCamera : public NiAVObject {
public:
  float m_aafWorldToCam[4][4];
  NiFrustum m_kViewFrustum;
};

class NiUpdateData {
public:
  float time;
  NiCamera *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};

extern void FUN_141bac520(NiCamera *self, const NiFrustum &kFrustum);
extern void FUN_141ba3be0(NiAVObject *self, NiUpdateData &arData);
extern const __m128 DAT_142c4a520;

static inline NiPoint3 axis(const NiPoint4 &row) {
  return NiPoint3(row.v.x, row.v.y, row.v.z);
}

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static inline __m128 swizzle(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

static inline __m128 dot3(__m128 left, __m128 right) {
  PackedFloat4 product = _mm_mul_ps(left, right);
  __m128 yz = _mm_shuffle_ps(product, product, 0x99);
  __m128 sum = _mm_add_ss(_mm_add_ss(product, yz), _mm_shuffle_ps(yz, yz, 0x55));
  return _mm_shuffle_ps(sum, sum, 0);
}

static inline PackedFloat4 normalize(__m128 v) {
  __m128 squared = dot3(v, v);
  __m128 length = _mm_sqrt_ps(squared);
  __m128 unit = _mm_div_ps(v, length);
  return _mm_and_ps(_mm_and_ps(unit, _mm_cmpneq_ps(length, _mm_setzero_ps())),
                    _mm_cmpneq_ps(length, DAT_142c4a520));
}

static inline PackedFloat4 reflectAxis(__m128 v, __m128 normal, __m128 two) {
  PackedFloat4 unit = normalize(v);
  __m128 projection = _mm_mul_ss(dot3(unit, normal), two);
  return _mm_sub_ps(_mm_mul_ps(swizzle<0>(_mm_load_ss(projection.m128_f32)), normal), unit);
}

template <class T> static inline void putXYZ(T &point, __m128 v) {
  point.x = _mm_cvtss_f32(v);
  point.y = _mm_cvtss_f32(swizzle<0x55>(v));
  point.z = _mm_cvtss_f32(swizzle<0xaa>(v));
}

static inline void setRow(NiPoint4::NiPoint4Struct &point, __m128 v) {
  float x = _mm_cvtss_f32(v);
  float y = _mm_cvtss_f32(swizzle<0x55>(v));
  point.x = x;
  point.y = y;
  point.z = _mm_cvtss_f32(swizzle<0xaa>(v));
  point.w = 0.0f;
}

void FUN_141c94140(const NiCamera &source, const NiPlane &plane,
                   NiCamera &mirror) {
  __declspec(align(16)) NiPoint3A normal(plane.m_kNormal);
  __declspec(align(16)) NiPoint3A position(source.m_kWorld.m_Translate);
  __declspec(align(16)) NiPoint3A forward(axis(source.m_kWorld.m_Rotate.m_pEntry[0]));
  __declspec(align(16)) NiPoint3A up(axis(source.m_kWorld.m_Rotate.m_pEntry[2]));
  __declspec(align(16)) NiPoint3A right(axis(source.m_kWorld.m_Rotate.m_pEntry[1]));

  const __m128 two = _mm_set_ss(2.0f);
  __m128 planeNormal = _mm_load_ps(&normal.x);
  float distance = plane.m_kNormal.x * position.x + plane.m_kNormal.y * position.y +
                   plane.m_kNormal.z * position.z - plane.m_fConstant;
  PackedFloat4 reflectedPosition = _mm_add_ps(
      _mm_load_ps(&position.x),
      _mm_mul_ps(_mm_set1_ps(distance * two.m128_f32[0]),
                 _mm_sub_ps(_mm_setzero_ps(), planeNormal)));

  // Reverse the lateral axis to preserve the handedness of the reflected frame.
  __m128 reflectedForward = reflectAxis(
      _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&forward.x)), planeNormal, two);
  __m128 reflectedUp = reflectAxis(
      _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&up.x)), planeNormal, two);
  __m128 reflectedRight = reflectAxis(_mm_load_ps(&right.x), planeNormal, two);

  putXYZ(mirror.m_kLocal.m_Translate, reflectedPosition);
  // The first row stages X and Y before writing either component.
  setRow(mirror.m_kLocal.m_Rotate.m_pEntry[0].v, reflectedForward);
  putXYZ(mirror.m_kLocal.m_Rotate.m_pEntry[1].v, reflectedRight);
  mirror.m_kLocal.m_Rotate.m_pEntry[1].v.w = 0;
  putXYZ(mirror.m_kLocal.m_Rotate.m_pEntry[2].v, reflectedUp);
  mirror.m_kLocal.m_Rotate.m_pEntry[2].v.w = 0;
  mirror.m_kLocal.m_fScale = fabsf(source.m_kWorld.m_fScale);

  FUN_141bac520(&mirror, source.m_kViewFrustum);
  NiUpdateData update;
  FUN_141ba3be0(&mirror, update);
}
}   // namespace f4m_141c94140
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

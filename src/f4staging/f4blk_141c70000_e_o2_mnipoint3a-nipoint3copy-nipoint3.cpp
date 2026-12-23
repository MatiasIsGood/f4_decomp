// src/f4staging/f4blk_141c70000_e_o2_mnipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <xmmintrin.h>

// @f4 0x141c7ef20
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c7ef20 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;
extern "C" float fmodf(float, float);

static inline void InvertTransform(NiTransform &dest, const NiTransform &world) {
  NiMatrix3 &rotation = dest.m_Rotate;
  const __m128 fourth = _mm_load_ps(DAT_142c48f50);
  __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
  __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
  __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
  __m128 translation = _mm_load_ps(&world.m_Translate.x);
  __m128 abLow = _mm_shuffle_ps(a, b, 0x44);
  __m128 abHigh = _mm_shuffle_ps(a, b, 0xee);
  __m128 cdLow = _mm_shuffle_ps(c, fourth, 0x44);
  __m128 x = _mm_shuffle_ps(abLow, cdLow, 0x88);
  __m128 y = _mm_shuffle_ps(abLow, cdLow, 0xdd);
  __m128 cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
  __m128 z = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
  // Q14: Broadcast the scale before storing the transposed rows.
  const __m128& scale = _mm_shuffle_ps(translation, translation, 0xff);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, x);
  _mm_store_ps(rotation.m_pEntry[1].m_pt, y);
  _mm_store_ps(rotation.m_pEntry[2].m_pt, z);
  __m128 reciprocal = _mm_div_ps(DAT_142c48f60, scale);
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), translation);
  __m128 xPart = _mm_mul_ps(_mm_shuffle_ps(negative, negative, 0x00), x);
  __m128 yPart = _mm_mul_ps(_mm_shuffle_ps(negative, negative, 0x55), y);
  __m128 zPart = _mm_mul_ps(_mm_shuffle_ps(negative, negative, 0xaa), z);
  __m128 offset = _mm_add_ps(_mm_add_ps(xPart, yPart), zPart);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

static inline NiPoint3A operator*(const NiPoint3A& v, float scalar) {
    __declspec(align(16)) NiPoint3A result;
    _mm_store_ps(&result.x, _mm_mul_ps(_mm_load_ps(&v.x), _mm_set1_ps(scalar)));
    return result;
}
static inline NiPoint3A operator+(const NiPoint3A& a, const NiPoint3A& b) {
    __declspec(align(16)) NiPoint3A result;
    _mm_store_ps(&result.x, _mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
    return result;
}

struct SceneTransform {
  NiTransform value;
  SceneTransform() { value.m_fScale = 1.0f; }
  SceneTransform& operator=(const SceneTransform& src) {
    _mm_store_ps(value.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(src.value.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(value.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(src.value.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(value.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(src.value.m_Rotate.m_pEntry[2].m_pt));
    _mm_store_ps(&value.m_Translate.x, _mm_load_ps(&src.value.m_Translate.x));
    return *this;
  }
  NiPoint3A Rotate(const NiPoint3& point) const {
    NiPoint3A rotated;
    const NiMatrix3& rot = value.m_Rotate;
    rotated.x = point.x * rot.m_pEntry[0].v.x + point.y * rot.m_pEntry[1].v.x + point.z * rot.m_pEntry[2].v.x;
    rotated.y = point.x * rot.m_pEntry[0].v.y + point.y * rot.m_pEntry[1].v.y + point.z * rot.m_pEntry[2].v.y;
    rotated.z = point.x * rot.m_pEntry[0].v.z + point.y * rot.m_pEntry[1].v.z + point.z * rot.m_pEntry[2].v.z;
    return rotated;
  }
  NiPoint3A operator*(const NiPoint3 &point) const {
    __declspec(align(16)) NiPoint3A origin(value.m_Translate);
    __declspec(align(16)) NiPoint3A rotated = Rotate(point);
    return rotated * value.m_fScale + origin;
  }
  // The aligned product adds the translation in a separate register.
  NiPoint3A operator*(const NiPoint3A &point) const {
    __declspec(align(16)) NiPoint3A origin(value.m_Translate);
    __declspec(align(16)) NiPoint3A rotated = Rotate(point);
    const NiPoint3A scaled = rotated * value.m_fScale;
    return NiPoint3A(_mm_add_ps(origin, scaled));
  }
};

class NiAVObject : public NiRefObject {
public:
  unsigned char objectState[0x20];
  SceneTransform m_kLocal;
  SceneTransform m_kWorld;
};

class NiPSysData {
public:
  unsigned char geometryState[0x14];
  unsigned short m_usActiveCount;
  unsigned short GetActiveVertexCount() const { return m_usActiveCount; }
};

class NiColorA;
struct BSPSysRecycleBoundModifier {
  unsigned char modifierState[0x28];
  NiPoint3 BoundOffset, BoundExtents;
  NiPointer<NiAVObject> spBound;
  virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
};

static inline float wrapCoordinate(float coordinate, float extent) {
  return fmodf(fmodf(coordinate, extent) + extent, extent);
}

// src: PC_PDB_2019 0x141c7ef20
bool BSPSysRecycleBoundModifier::Update(float, NiPSysData *apData,
                                        NiPoint3 *apVerts, NiPoint3 *,
                                        NiColorA *) {
  if (spBound) {
    SceneTransform boundWorld;
    boundWorld = spBound->m_kWorld;
    NiPoint3 offset = boundWorld.value.m_Rotate * BoundOffset;
    boundWorld.value.m_Translate.x += offset.x;
    boundWorld.value.m_Translate.y += offset.y;
    boundWorld.value.m_Translate.z += offset.z;
    SceneTransform boundInvWorld;
    InvertTransform(boundInvWorld.value, boundWorld.value);
    for (unsigned short i = 0; i < apData->GetActiveVertexCount(); ++i) {
      NiPoint3 local = boundInvWorld * apVerts[i];
      NiPoint3A wrapped;
      wrapped.x = wrapCoordinate(local.x, BoundExtents.x);
      wrapped.y = wrapCoordinate(local.y, BoundExtents.y);
      wrapped.z = wrapCoordinate(local.z, BoundExtents.z);
      apVerts[i] = boundWorld * wrapped;
    }
  }
  return true;
}
}   // namespace f4m_141c7ef20
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

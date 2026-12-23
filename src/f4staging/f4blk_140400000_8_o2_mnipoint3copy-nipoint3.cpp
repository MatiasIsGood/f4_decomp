// src/f4staging/f4blk_140400000_8_o2_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "TESObjectREFR.h"

// @f4 0x140408de0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140408de0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;

struct __declspec(align(16)) AlignedPoint : NiPoint3 {
  float padding;
  AlignedPoint(const NiPoint3 &p) : NiPoint3(p) {}
  AlignedPoint(float x, float y, float z) : NiPoint3(x, y, z) {}
  AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
  operator __m128() const { return _mm_load_ps(&x); }
  AlignedPoint operator*(float s) const { return _mm_mul_ps(*this, _mm_set1_ps(s)); }
  AlignedPoint operator+(const AlignedPoint &p) const { return _mm_add_ps(*this, p); }
};
struct __declspec(align(16)) PackedVector {
  float cells[4];
  PackedVector(__m128 v) { _mm_store_ps(cells, v); }
  operator __m128() const { return _mm_load_ps(cells); }
};

struct RotationRows {
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];

  AlignedPoint apply(const NiPoint3 &v) const {
    return AlignedPoint(v.x * row[0].cells[0] + v.y * row[1].cells[0] + v.z * row[2].cells[0],
                        v.x * row[0].cells[1] + v.y * row[1].cells[1] + v.z * row[2].cells[1],
                        v.x * row[0].cells[2] + v.y * row[1].cells[2] + v.z * row[2].cells[2]);
  }
  PackedVector rotate(__m128 v) const {
    RotationRows weighted;
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(
        _mm_add_ps(static_cast<__m128>(weighted.row[0]), static_cast<__m128>(weighted.row[1])),
        static_cast<__m128>(weighted.row[2]));
  }
};

extern const NiTransform DAT_145c08db0;

// Keep the inverse in aligned rows until the scalar point multiplication.
struct PackedTransform {
  RotationRows rotation;
  NiPoint3 translate;
  float scale;
  PackedTransform() : scale(1.0f) {}
  static PackedTransform inverse(const NiTransform &world) {
    RotationRows matrix;
    matrix.row[0] = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    matrix.row[1] = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    matrix.row[2] = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    RotationRows inv;
    const __m128 fourth = _mm_load_ps(DAT_142c48f50);
    PackedVector ab = _mm_shuffle_ps(matrix.row[0], matrix.row[1], 0x44);
    PackedVector abHigh = _mm_shuffle_ps(matrix.row[0], matrix.row[1], 0xee);
    PackedVector cd = _mm_shuffle_ps(matrix.row[2], fourth, 0x44);
    __m128 origin = _mm_load_ps(&world.m_Translate.x);
    PackedVector cdHigh = _mm_shuffle_ps(matrix.row[2], fourth, 0xee);
    inv.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
    inv.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
    inv.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
    __m128 reciprocal = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(origin, origin, 0xff));
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), origin);
    __m128 offset = inv.rotate(negative);
    offset = _mm_mul_ps(offset, reciprocal);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    __m128 translated = _mm_shuffle_ps(offset, offset, 0x27);

    PackedTransform result;
    result.rotation = inv;
    _mm_store_ps(&result.translate.x, translated);
    return result;
  }
  NiPoint3 apply(const NiPoint3 &p) const {
    return (AlignedPoint(rotation.apply(p)) * scale) + AlignedPoint(translate);
  }
};
class NiColorA;
class BGSPrimitive {
public:
  virtual ~BGSPrimitive();
  virtual void SetColor(const NiColorA &) = 0;
  virtual void SetRadii(const NiPoint3 &) = 0;
  virtual bool IsInside(const NiPoint3 &) const = 0;
};

extern BGSPrimitive *FUN_140093a10(const ExtraDataList *self);
extern NiMatrix3 &FUN_140408790(const TESObjectREFR *self, NiMatrix3 &arRot);
extern float FUN_1403f8540(const TESObjectREFR *self);

// The shared class omits this method. Its first argument is the reference being tested.
// src: PC_PDB_2019 0x140408de0
bool IsLocationInsidePrimitive(const TESObjectREFR *self, const NiPoint3 &arLocation) {
  BGSPrimitive *primitive = FUN_140093a10(self->spExtraList.pPtr);
  bool hit = false;
  if (primitive) {
    NiTransform primTransform;
    primTransform.m_Rotate = DAT_145c08db0.m_Rotate;
    primTransform.m_fScale = 1.0f;
    _mm_store_ps(&primTransform.m_Translate.x, _mm_load_ps(&DAT_145c08db0.m_Translate.x));
    FUN_140408790(self, primTransform.m_Rotate);
    primTransform.m_Translate = self->data.Location;
    primTransform.m_fScale = FUN_1403f8540(self);
    PackedTransform invTransform = PackedTransform::inverse(primTransform);
    NiPoint3 untransformedPoint = invTransform.apply(arLocation);
    hit = primitive->IsInside(untransformedPoint);
  }
  return hit;
}
}   // namespace f4m_140408de0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

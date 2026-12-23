// src/f4staging/f4blk_140200000_9_f2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140209c20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140209c20 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;
extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c49390;

struct PackedRotation {
  __m128 row[3];

  __m128 rotate(__m128 v) const {
    // Q14: Broadcast the lanes and weight the basis in XYZ order.
    PackedRotation lanes;
    lanes.row[0] = _mm_shuffle_ps(v, v, 0x0);
    lanes.row[1] = _mm_shuffle_ps(v, v, 0x55);
    lanes.row[2] = _mm_shuffle_ps(v, v, 0xaa);
    PackedRotation weighted;
    weighted.row[0] = _mm_mul_ps(lanes.row[0], row[0]);
    weighted.row[1] = _mm_mul_ps(lanes.row[1], row[1]);
    weighted.row[2] = _mm_mul_ps(lanes.row[2], row[2]);
    return _mm_add_ps(_mm_add_ps(weighted.row[1], weighted.row[0]), weighted.row[2]);
  }
};

struct AffineMatrix {
  PackedRotation rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
};

static inline __m128 Rotate(const NiMatrix3 &rotation, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[1].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[0].m_pt), _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(rotation.m_pEntry[2].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

// The last lane of the translation vector holds the uniform scale.
struct TransposePairs {
  __m128 abLow;
  __m128 abHigh;
  __m128 cdLow;
  __m128 cdHigh;
  __m128 translation;
  static TransposePairs Load(const NiTransform &world) {
    TransposePairs pairs;
    const __m128 fourth = _mm_load_ps(DAT_142c48f50);
    __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
    __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
    __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
    pairs.abLow = _mm_shuffle_ps(a, b, 0x44);
    pairs.abHigh = _mm_shuffle_ps(a, b, 0xee);
    pairs.cdLow = _mm_shuffle_ps(c, fourth, 0x44);
    pairs.translation = _mm_load_ps(&world.m_Translate.x);
    pairs.cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
    return pairs;
  }
};

static inline void InvertTransform(NiTransform &dest, const TransposePairs &pairs) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), pairs.translation);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0x88));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, _mm_shuffle_ps(pairs.abLow, pairs.cdLow, 0xdd));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, _mm_shuffle_ps(pairs.abHigh, pairs.cdHigh, 0x88));
  __m128 reciprocal = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(pairs.translation, pairs.translation, 0xff));
  __m128 offset = Rotate(rotation, negative);
  offset = _mm_mul_ps(offset, reciprocal);
  // Exchange x and w to insert the inverse scale in the low lane.
  offset = _mm_shuffle_ps(offset, offset, 0x27);
  offset = _mm_move_ss(offset, reciprocal);
  _mm_store_ps(&dest.m_Translate.x, _mm_shuffle_ps(offset, offset, 0x27));
}

static inline AffineMatrix loadTransform(const NiTransform &src) {
  AffineMatrix value;
  value.rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
  value.rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
  value.rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
  value.setVector(_mm_load_ps(&src.m_Translate.x));
  return value;
}

static inline void storeTransform(NiTransform &dest, const AffineMatrix &src) {
  _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, src.rotation.row[0]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, src.rotation.row[1]);
  _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, src.rotation.row[2]);
  _mm_store_ps(&dest.m_Translate.x, src.vector());
}

static inline NiTransform compose(const NiTransform &left, const NiTransform &right) {
  AffineMatrix product;
  PackedRotation basis = loadTransform(left).rotation;
  PackedRotation input;
  input.row[0] = _mm_load_ps(right.m_Rotate.m_pEntry[0].m_pt);
  input.row[1] = _mm_load_ps(right.m_Rotate.m_pEntry[1].m_pt);
  product.rotation.row[0] = basis.rotate(input.row[0]);
  input.row[2] = _mm_load_ps(right.m_Rotate.m_pEntry[2].m_pt);
  product.rotation.row[1] = basis.rotate(input.row[1]);
  product.rotation.row[2] = basis.rotate(input.row[2]);
  __m128 origin = _mm_load_ps(&left.m_Translate.x);
  __m128 position = _mm_load_ps(&right.m_Translate.x);
  __m128 rotated = Rotate(left.m_Rotate, position);
  __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
  __m128 translation = _mm_and_ps(origin, DAT_142c49380);
  __m128 w = _mm_and_ps(position, DAT_142c49390);
  __m128 xyz = _mm_and_ps(rotated, DAT_142c49380);
  __m128 composed = _mm_or_ps(w, xyz);
  product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
  NiTransform result;
  result.m_fScale = 1.0f;
  storeTransform(result, product);
  return result;
}

extern float DAT_1436dbee8, DAT_1436dbed0, DAT_1436dbf00, DAT_1436dba84,
    DAT_1436dba88, DAT_1436dba8c;
inline int roundStep(float value) {
  int whole = static_cast<int>(value);
  return whole + int(value - whole >= 0.5f);
}
inline float positiveStep(float step) { return step > 0.f ? step : 1.f; }
namespace Workshop {
// src: PC_PDB_2019 0x140209c20
void SnapToTransform(const NiTransform &arSnapTransf, NiPoint3 &arCurTransl,
                     NiPoint3 &arCurEulerRot, bool abZeroOutTranslZ) {
  float xy = positiveStep(DAT_1436dbee8), z = positiveStep(DAT_1436dbed0),
        angle = positiveStep(DAT_1436dbf00);
  NiTransform snapTransfInv;
  snapTransfInv.m_fScale = 1.f;
  NiTransform itemTransf;
  itemTransf.m_fScale = 1.f;
  InvertTransform(snapTransfInv, TransposePairs::Load(arSnapTransf));
  itemTransf.m_Translate = arCurTransl;
  itemTransf.m_Rotate.FromEulerAnglesZXY(arCurEulerRot.z, arCurEulerRot.x,
                                         arCurEulerRot.y);
  itemTransf.m_fScale = 1.f;
  NiTransform itemTransfLS = compose(snapTransfInv, itemTransf);
  itemTransfLS.m_Translate.x = roundStep(itemTransfLS.m_Translate.x / xy) * xy;
  itemTransfLS.m_Translate.y = roundStep(itemTransfLS.m_Translate.y / xy) * xy;
  itemTransfLS.m_Translate.z =
      abZeroOutTranslZ ? 0.f : roundStep(itemTransfLS.m_Translate.z / z) * z;
  NiPoint3 itemEulerAngLS;
  itemTransfLS.m_Rotate.ToEulerAnglesZXY(itemEulerAngLS.z, itemEulerAngLS.x,
                                         itemEulerAngLS.y);
  float period = DAT_1436dba84, rotation = itemEulerAngLS.z;
  if (period >= 0.f) {
    if (rotation > period)
      rotation = fmodf(rotation, period);
    else if (rotation < 0.f)
      rotation = fmodf(rotation, period) + period;
  }
  itemEulerAngLS.z =
      roundStep(DAT_1436dba88 * rotation / angle) * angle * DAT_1436dba8c;
  itemTransfLS.m_Rotate.FromEulerAnglesZXY(itemEulerAngLS.z, itemEulerAngLS.x,
                                           itemEulerAngLS.y);
  NiTransform itemSnapWS = arSnapTransf * itemTransfLS;
  arCurTransl = itemSnapWS.m_Translate;
  itemSnapWS.m_Rotate.ToEulerAnglesZXY(arCurEulerRot.z, arCurEulerRot.x,
                                       arCurEulerRot.y);
}
} // namespace Workshop
}   // namespace f4m_140209c20
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

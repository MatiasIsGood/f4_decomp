// src/f4staging/f4blk_140c60000_5_o2_mnipoint3a-nipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "Actor.h"
#include "Setting.h"

// @f4 0x140c65870
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140c65870 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;

struct __declspec(align(16)) AlignedPoint : NiPoint3A {
  AlignedPoint(const NiPoint3 &p) : NiPoint3A(p) {}
  AlignedPoint(float x, float y, float z) { this->x = x; this->y = y; this->z = z; }
  AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
  operator __m128() const { return _mm_load_ps(&x); }
  AlignedPoint operator*(const float &s) const { return _mm_mul_ps(*this, _mm_set1_ps(s)); }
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


// Keep the inverse in aligned rows until the scalar point multiplication.
struct PackedTransform {
  RotationRows rotation;
  NiPoint3 translate;
  float scale;
  PackedTransform() : scale(1.0f) {}
  static __forceinline void inverse(const NiTransform &world, PackedTransform &result) {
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

    result.rotation = inv;
    _mm_store_ps(&result.translate.x, translated);
  }
  AlignedPoint apply(const NiPoint3 &p) const {
    AlignedPoint offset(translate);
    return rotation.apply(p) * scale + offset;
  }
};
struct BGSExplosionData {
  char effectsAndProjectile[0x44];
  float force;
};
class BGSExplosion {
public:
  BGSExplosionData *GetData();
};
class EffectSetting {
public:
  char effectState[0xe8];
  BGSExplosion *explosion;
};
class EffectItem {
public:
  char magnitudeAreaDuration[0x10];
  EffectSetting *pEffectSetting;
};
struct NiAVObject {
  char hierarchyAndLocalTransform[0x70];
  NiTransform world;
};
extern void FUN_140e73f40(AIProcess *self, Actor *apActor, const NiPoint3 &aSourceLocation, float afMagnitude);

// The reference calls use the primary virtual table, including the hidden point results.
struct ReferenceMethods {
  void *before3D[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
  void *beforeBounds[6];
  NiPoint3 *(*GetBoundMin)(TESObjectREFR *, NiPoint3 *);
  NiPoint3 *(*GetBoundMax)(TESObjectREFR *, NiPoint3 *);
};
static inline ReferenceMethods *Methods(TESObjectREFR *ref) {
  return *reinterpret_cast<ReferenceMethods **>(ref);
}
static inline float GetHeight(TESObjectREFR *ref) {
  NiPoint3 high, low;
  const NiPoint3 &maxBound = *Methods(ref)->GetBoundMax(ref, &high);
  return maxBound.z - Methods(ref)->GetBoundMin(ref, &low)->z;
}

class MagicCaster;
struct MagicCasterMethods {
  void *beforeCaster[13];
  TESObjectREFR *(*GetCaster)(MagicCaster *);
};
extern SettingT<GameSettingCollection> fMagicExplosionPowerMax, fMagicExplosionPowerMin;
class MagicCaster {
public:
  MagicCasterMethods *methods;
  void ExplodeActor(Actor *apTargetActor, NiPoint3 aSourceLoc, EffectItem *apDominantEffect);
};
// src: PC_PDB_2019 0x140c65870
void MagicCaster::ExplodeActor(Actor *apTargetActor, NiPoint3 aSourceLoc, EffectItem *apDominantEffect) {
  float height = GetHeight(apTargetActor);
  NiPoint3 target(apTargetActor->data.Location);
  target.z += height * 0.75f;
  float power;
  if (apDominantEffect && apDominantEffect->pEffectSetting && apDominantEffect->pEffectSetting->explosion)
    power = apDominantEffect->pEffectSetting->explosion->GetData()->force;
  else
    power = 0.0f;
  if (power > fMagicExplosionPowerMax.uValue.f)
    power = fMagicExplosionPowerMax.uValue.f;
  if (power > fMagicExplosionPowerMin.uValue.f) {
    FUN_140e73f40(apTargetActor->pCurrentProcess, apTargetActor, aSourceLoc, power);
  } else if (power > 0.0f) {
    TESObjectREFR *caster = methods->GetCaster(this);
    if (caster) {
      NiAVObject *root = Methods(caster)->Get3D(caster);
      if (root) {
        PackedTransform t;
        PackedTransform::inverse(root->world, t);
        t.apply(aSourceLoc);
        t.apply(target);
      }
    }
  }
}
}   // namespace f4m_140c65870
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

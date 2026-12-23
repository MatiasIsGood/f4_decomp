// src/f4staging/f4blk_141c70000_f_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"

// @f4 0x141c7f960
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c7f960 {
#define NIPOINT3_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;
extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c49390;

struct __declspec(align(16)) PackedVector {
  float cells[4];
  PackedVector(__m128 v) { _mm_store_ps(cells, v); }
  operator __m128() const { return _mm_load_ps(cells); }
  PackedVector &operator+=(PackedVector rhs) {
    _mm_store_ps(cells, _mm_add_ps(*this, rhs));
    return *this;
  }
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

  RotationRows transpose() const {
    const __m128 fourth = _mm_load_ps(DAT_142c48f50);
    PackedVector lowXY = _mm_shuffle_ps(row[0], row[1], 0x44);
    PackedVector highXY = _mm_shuffle_ps(row[0], row[1], 0xee);
    PackedVector lowZW = _mm_shuffle_ps(row[2], fourth, 0x44);
    PackedVector highZW = _mm_shuffle_ps(row[2], fourth, 0xee);
    RotationRows result;
    result.row[0] = _mm_shuffle_ps(lowXY, lowZW, 0x88);
    result.row[1] = _mm_shuffle_ps(lowXY, lowZW, 0xdd);
    result.row[2] = _mm_shuffle_ps(highXY, highZW, 0x88);
    return result;
  }

  PackedVector rotate(__m128 v) const {
    RotationRows weighted;
    weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
    weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
    weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
    return _mm_add_ps(_mm_add_ps(static_cast<__m128>(weighted.row[0]),
                                 static_cast<__m128>(weighted.row[1])),
                      static_cast<__m128>(weighted.row[2]));
  }
};

struct AffineMatrix {
  RotationRows rotation;
  __m128 origin;
  __m128 vector() const { return origin; }
  void setVector(__m128 v) { origin = v; }
  AffineMatrix inverse() const {
    AffineMatrix result;
    result.rotation = rotation.transpose();
    __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
    __m128 reciprocal =
        _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(vector(), vector(), 0xff));
    __m128 offset = result.rotation.rotate(negative);
    offset = _mm_mul_ps(offset, reciprocal);
    offset = _mm_shuffle_ps(offset, offset, 0x27);
    offset = _mm_move_ss(offset, reciprocal);
    result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
    return result;
  }

  AffineMatrix operator*(const AffineMatrix &rhs) const {
    AffineMatrix result;
    result.rotation.row[0] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[0]));
    result.rotation.row[1] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
    result.rotation.row[2] =
        rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
    PackedVector y =
        _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                   static_cast<__m128>(rotation.row[1]));
    PackedVector z =
        _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                   static_cast<__m128>(rotation.row[2]));
    PackedVector x = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                static_cast<__m128>(rotation.row[0]));
    PackedVector xy = x;
    xy += y;
    __m128 rotated = _mm_add_ps(xy, z);
    __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
    __m128 translation = _mm_and_ps(vector(), DAT_142c49380);
    __m128 w = _mm_and_ps(rhs.vector(), DAT_142c49390);
    __m128 xyz = _mm_and_ps(rotated, DAT_142c49380);
    __m128 composed = _mm_or_ps(w, xyz);
    result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
    return result;
  }
};

struct PackedTransform {
  RotationRows rotation;
  union {
    float packed[4];
    struct {
      NiPoint3 translation;
      float scale;
    };
  };

  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }

  PackedTransform() : scale(1.0f) {}

  explicit PackedTransform(const NiTransform &src) {
    rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    scale = 1.0f;
    setVector(_mm_load_ps(&src.m_Translate.x));
  }
  AffineMatrix load() const {
    AffineMatrix value;
    value.rotation.row[0] = static_cast<__m128>(rotation.row[0]);
    value.rotation.row[1] = static_cast<__m128>(rotation.row[1]);
    value.rotation.row[2] = static_cast<__m128>(rotation.row[2]);
    value.setVector(vector());
    return value;
  }
  void store(const AffineMatrix &value) {
    rotation = value.rotation;
    setVector(value.vector());
  }
  void Invert(PackedTransform &result) const {
    result.store(load().inverse());
  }
  NiTransform operator*(const PackedTransform &rhs) const {
    AffineMatrix product = load() * rhs.load();
    NiTransform result;
    result.m_fScale = 1.0f;
    _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, product.rotation.row[0]);
    _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, product.rotation.row[1]);
    _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, product.rotation.row[2]);
    _mm_store_ps(&result.m_Translate.x, product.vector());
    return result;
  }
};

struct SceneObject {
  unsigned char objectState[0x30];
  NiTransform m_kLocal;
  NiTransform m_kWorld;
};

class NiPSysVolumeEmitter;
struct VolumeEmitterVTable {
  void *baseMethods[50];
  void (*emit)(NiPSysVolumeEmitter *, const NiTransform &, NiPoint3 &,
               NiPoint3 &);
};
class NiPSysVolumeEmitter {
public:
  virtual void ComputeInitialPositionAndVelocity(NiPoint3 &, NiPoint3 &);
  void Emit(const NiTransform &transform, NiPoint3 &position,
            NiPoint3 &velocity) {
    const VolumeEmitterVTable *table =
        *reinterpret_cast<const VolumeEmitterVTable *const *>(this);
    table->emit(this, transform, position, velocity);
  }
  char modifierState[0x18];
  SceneObject *m_pkTarget;
  char emitterState[0x48];
  SceneObject *m_pkEmitterObj;
};

// src: PC_PDB_2019 0x141c7f960
void NiPSysVolumeEmitter::ComputeInitialPositionAndVelocity(
    NiPoint3 &kPosition, NiPoint3 &kVelocity) {
  if (m_pkEmitterObj) {
    PackedTransform kEmitter(m_pkEmitterObj->m_kWorld);
    PackedTransform kPSys(m_pkTarget->m_kWorld);
    PackedTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    NiTransform kEmitterToPSys = kInvPSys * kEmitter;
    Emit(kEmitterToPSys, kPosition, kVelocity);
  } else {
    NiTransform identity;
    identity.m_fScale = 1.0f;
    identity.MakeIdentity();
    Emit(identity, kPosition, kVelocity);
  }
}
}   // namespace f4m_141c7f960
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

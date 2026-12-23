// src/f4staging/f4blk_141c70000_a_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include <xmmintrin.h>

// @f4 0x141c7a460
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c7a460 {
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

// Q14: Reuse the packed X axis when rotating the translation.
static inline __m128 Rotate(const __m128& xAxis, const NiPoint4* yz, __m128 v) {
  __m128 y = _mm_mul_ps(_mm_load_ps(yz[0].m_pt), _mm_shuffle_ps(v, v, 0x55));
  __m128 x = _mm_mul_ps(xAxis, _mm_shuffle_ps(v, v, 0));
  __m128 z = _mm_mul_ps(_mm_load_ps(yz[1].m_pt), _mm_shuffle_ps(v, v, 0xaa));
  return _mm_add_ps(_mm_add_ps(x, y), z);
}

static inline void InvertTransform(NiTransform &dest, const NiTransform &world) {
  NiMatrix3 &rotation = dest.m_Rotate;
  __m128 translation = _mm_load_ps(&world.m_Translate.x);
  __m128 negative = _mm_sub_ps(_mm_setzero_ps(), translation);
  const __m128 fourth = _mm_load_ps(DAT_142c48f50);
  __m128 a = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
  __m128 b = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
  __m128 c = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
  __m128 abLow = _mm_shuffle_ps(a, b, 0x44);
  __m128 abHigh = _mm_shuffle_ps(a, b, 0xee);
  __m128 cdLow = _mm_shuffle_ps(c, fourth, 0x44);
  __m128 cdHigh = _mm_shuffle_ps(c, fourth, 0xee);
  PackedRotation inverse;
  inverse.row[0] = _mm_shuffle_ps(abLow, cdLow, 0x88);
  inverse.row[1] = _mm_shuffle_ps(abLow, cdLow, 0xdd);
  inverse.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
  __m128 reciprocal = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(translation, translation, 0xff));
  __m128 offset = inverse.rotate(negative);
  _mm_store_ps(rotation.m_pEntry[0].m_pt, inverse.row[0]);
  _mm_store_ps(rotation.m_pEntry[1].m_pt, inverse.row[1]);
  _mm_store_ps(rotation.m_pEntry[2].m_pt, inverse.row[2]);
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
  __m128 rotated = Rotate(basis.row[0], &left.m_Rotate.m_pEntry[1], position);
  __m128 factor = _mm_shuffle_ps(origin, origin, 0xff);
  __m128 translation = _mm_and_ps(origin, DAT_142c49380);
  __m128 w = _mm_and_ps(position, DAT_142c49390);
  __m128 xyz = _mm_and_ps(rotated, DAT_142c49380);
  __m128 composed = _mm_or_ps(w, xyz);
  product.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
  NiTransform result;
  _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, product.rotation.row[0]);
  // Q14: Initialize scale between the first two row stores.
  result.m_fScale = 1.0f;
  _mm_store_ps(result.m_Rotate.m_pEntry[1].m_pt, product.rotation.row[1]);
  _mm_store_ps(result.m_Rotate.m_pEntry[2].m_pt, product.rotation.row[2]);
  _mm_store_ps(&result.m_Translate.x, product.vector());
  return result;
}

static inline void setRow(NiPoint4& row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}

static inline void copyRow(NiPoint4& dst, const NiPoint4& src) {
    setRow(dst, src.v.x, src.v.y, src.v.z, src.v.w);
}

static __forceinline void copyTransform(NiTransform& dst, const NiTransform& src) {
    for (int i = 0; i < 3; ++i)
        copyRow(dst.m_Rotate.m_pEntry[i], src.m_Rotate.m_pEntry[i]);
    dst.m_Translate = src.m_Translate;
    dst.m_fScale = src.m_fScale;
}

extern bool FUN_141b8fe30(const NiTransform* self, const NiTransform& xform);

class NiAVObject {
public:
    unsigned char objectState[0x30];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};
class NiParticleSystem : public NiAVObject {};

class NiPSysColliderManager {
public:
    unsigned char modifierState[0x20];
    NiParticleSystem* m_pkTarget;
};

class NiPSysSpawnModifier;
class NiPSysData;
class NiColorA;
class NiPSysCollider : public NiRefObject {
public:
    float m_fBounce;
    bool m_bSpawnOnCollide, m_bDieOnCollide;
    NiPSysSpawnModifier* m_pkSpawnModifier;
    NiPoint3 m_kCollisionPoint;
    float m_fCollisionTime;
    NiPSysColliderManager* m_pkManager;
    NiPSysCollider* m_spNext;

    // Slots 2 through 41 precede the collider chain update.
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual NiPSysCollider* Resolve(float start, float& hitTime, NiPSysData* data,
                                    unsigned short particle, const NiPoint3& position);
    virtual void Update(float time, NiPSysData* data, unsigned short particle,
                        NiPoint3* positions, NiPoint3* velocities, NiColorA* colors);
    virtual void SetResolveConstants();
};

class NiPSysSphericalCollider : public NiPSysCollider {
public:
    NiAVObject* m_pkColliderObj;
    float m_fRadius;
    float m_fScaledRadius;
    float m_fRadiusSq;
    NiPoint3 m_kPosition;
    NiTransform m_kLastColliderTransform;
    NiTransform m_kLastPSysTransform;
    virtual void SetResolveConstants();
};

// src: PC_PDB_2019 0x141c7a460
void NiPSysSphericalCollider::SetResolveConstants() {
    if (FUN_141b8fe30(&m_kLastColliderTransform, m_pkColliderObj->m_kWorld) ||
        FUN_141b8fe30(&m_kLastPSysTransform, m_pkManager->m_pkTarget->m_kWorld)) {
        NiTransform kCollider;
        kCollider.m_fScale = 1.0f;
        if (m_pkColliderObj)
            copyTransform(kCollider, m_pkColliderObj->m_kWorld);
        else
            kCollider.MakeIdentity();

        NiTransform kPSys;
        kPSys.m_fScale = 1.0f;
        storeTransform(kPSys, loadTransform(m_pkManager->m_pkTarget->m_kWorld));
        NiTransform kInvPSys;
        kInvPSys.m_fScale = 1.0f;
        InvertTransform(kInvPSys, kPSys);
        NiTransform kColliderToPSys = compose(kInvPSys, kCollider);
        m_kPosition = kColliderToPSys.m_Translate;
        m_fScaledRadius = m_fRadius * kColliderToPSys.m_fScale;
        m_fRadiusSq = m_fScaledRadius * m_fScaledRadius;
        copyTransform(m_kLastPSysTransform, kPSys);
        copyTransform(m_kLastColliderTransform, kCollider);
    }
    if (m_spNext)
        m_spNext->SetResolveConstants();
}
}   // namespace f4m_141c7a460
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

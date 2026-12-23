// src/f4staging/f4blk_141c70000_6_f2_mnipoint3copy-nipoint3math-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include <xmmintrin.h>

// @f4 0x141c76160
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c76160 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DAT_142c48f50[4];
extern const __m128 DAT_142c48f60;
extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c49390;

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
};

struct PackedRotation {
    __m128 row[3];
    PackedRotation transpose() const {
        const __m128 fourth = _mm_load_ps(DAT_142c48f50);
        PackedVector ab = _mm_shuffle_ps(row[0], row[1], 0x44);
        PackedVector abHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
        PackedVector cd = _mm_shuffle_ps(row[2], fourth, 0x44);
        __m128 cdHigh = _mm_shuffle_ps(row[2], fourth, 0xee);
        PackedRotation result;
        result.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
        result.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
        result.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
        return result;
    }

    PackedVector rotate(__m128 v) const {
        PackedVector x = _mm_shuffle_ps(v, v, 0);
        __m128 y = _mm_shuffle_ps(v, v, 0x55);
        __m128 xAxis = _mm_mul_ps(x, row[0]);
        __m128 yAxis = _mm_mul_ps(y, row[1]);
        __m128 z = _mm_shuffle_ps(v, v, 0xaa);
        __m128 zAxis = _mm_mul_ps(z, row[2]);
        return _mm_add_ps(_mm_add_ps(yAxis, xAxis), zAxis);
    }
};

struct AffineMatrix {
    PackedRotation rotation;
    __m128 origin;
    __m128 vector() const { return origin; }
    void setVector(__m128 v) { origin = v; }
    AffineMatrix inverse() const {
        AffineMatrix result;
        result.rotation = rotation.transpose();
        __m128 negative = _mm_sub_ps(_mm_setzero_ps(), vector());
        __m128 reciprocal = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotate(negative);
        offset = _mm_mul_ps(offset, reciprocal);
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
        return result;
    }

    AffineMatrix operator*(const AffineMatrix& rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotate(rhs.rotation.row[0]);
        result.rotation.row[1] = rotation.rotate(rhs.rotation.row[1]);
        result.rotation.row[2] = rotation.rotate(rhs.rotation.row[2]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55), rotation.row[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa), rotation.row[2]);
        __m128 xy = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0), rotation.row[0]);
        xy = _mm_add_ps(xy, y);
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
  AffineMatrix product = loadTransform(left) * loadTransform(right);
  NiTransform result;
  result.m_fScale = 1.0f;
  _mm_store_ps(result.m_Rotate.m_pEntry[0].m_pt, product.rotation.row[0]);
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

// The transform comparison receives the cached transform as its object.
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

struct NiPlane {
    float v[4];
};
// Both constructors return the destination for the following comparison or copy.
// The default plane takes the zero vector by address.
extern NiPlane* FUN_141baaca0(NiPlane* self, const void* apNormal, float afConstant);
extern NiPlane* FUN_141baacc0(NiPlane* self, const NiPoint3& arNormal, const NiPoint3& arPoint);
extern const NiPoint3 DAT_145c08da0;  // zero point
extern const NiMatrix3 DAT_143848810;  // identity rotation (3 rows of 4 floats)

struct NiPSysPlanarCollider : NiPSysCollider {
    NiAVObject* m_pkColliderObj;
    float m_fWidth;
    float m_fHeight;
    NiPoint3 m_kXAxis;
    NiPoint3 m_kYAxis;
    float m_fHalfSqScaledWidth;
    float m_fHalfSqScaledHeight;
    NiPlane m_kPlane;
    NiPoint3 m_kPosition;
    NiMatrix3 m_kRotation;
    NiTransform m_kLastColliderTransform;
    NiTransform m_kLastPSysTransform;

    virtual void SetResolveConstants();
};

static inline bool IsDefault(const NiPlane& plane) {
    NiPlane zero;
    const NiPlane* test = FUN_141baaca0(&zero, &DAT_145c08da0, 0.0f);
    return plane.v[0] == test->v[0] && plane.v[1] == test->v[1] &&
           plane.v[2] == test->v[2] && plane.v[3] == test->v[3];
}

// src: PC_PDB_2019 0x141c76160
void NiPSysPlanarCollider::SetResolveConstants() {
    if (IsDefault(m_kPlane) ||
        (m_pkColliderObj && (FUN_141b8fe30(&m_kLastColliderTransform, m_pkColliderObj->m_kWorld) ||
                             FUN_141b8fe30(&m_kLastPSysTransform, m_pkManager->m_pkTarget->m_kWorld)))) {
        m_kPosition = DAT_145c08da0;
        for (int i = 0; i < 3; ++i)
            copyRow(m_kRotation.m_pEntry[i], DAT_143848810.m_pEntry[i]);
        NiPoint3 kNormal = m_kXAxis.Cross(m_kYAxis);
        kNormal.Unitize();
        float fWidth = m_fWidth;
        float fHeight = m_fHeight;
        if (m_pkColliderObj) {
            NiTransform kCollider;
            kCollider.m_fScale = 1.0f;
            storeTransform(kCollider, loadTransform(m_pkColliderObj->m_kWorld));
            NiTransform kPSys;
            kPSys.m_fScale = 1.0f;
            storeTransform(kPSys, loadTransform(m_pkManager->m_pkTarget->m_kWorld));
            NiTransform kInvPSys;
            kInvPSys.m_fScale = 1.0f;
            storeTransform(kInvPSys, loadTransform(kPSys).inverse());
            NiTransform kColliderToPSys = compose(kInvPSys, kCollider);
            m_kPosition = kColliderToPSys.m_Translate;
            for (int i = 0; i < 3; ++i)
                copyRow(m_kRotation.m_pEntry[i], kColliderToPSys.m_Rotate.m_pEntry[i]);
            // Q14: Preserve the evaluation order of the first dot product.
            const float xy = m_kRotation.m_pEntry[1].v.x;
            const float nz = kNormal.z;
            kNormal = NiPoint3(kNormal.x * m_kRotation.m_pEntry[0].v.x + kNormal.y * xy + nz * m_kRotation.m_pEntry[2].v.x,
                               kNormal.x * m_kRotation.m_pEntry[0].v.y + kNormal.y * m_kRotation.m_pEntry[1].v.y + nz * m_kRotation.m_pEntry[2].v.y,
                               kNormal.x * m_kRotation.m_pEntry[0].v.z + kNormal.y * m_kRotation.m_pEntry[1].v.z + nz * m_kRotation.m_pEntry[2].v.z);
            kNormal.Unitize();
            fWidth *= kColliderToPSys.m_fScale;
            fHeight *= kColliderToPSys.m_fScale;
            copyTransform(m_kLastColliderTransform, kCollider);
            copyTransform(m_kLastPSysTransform, kPSys);
        }
        fWidth *= 0.5f;
        fHeight *= 0.5f;
        m_fHalfSqScaledWidth = fWidth * fWidth;
        m_fHalfSqScaledHeight = fHeight * fHeight;
        NiPlane kPlane;
        m_kPlane = *FUN_141baacc0(&kPlane, kNormal, m_kPosition);
    }
    if (m_spNext) m_spNext->SetResolveConstants();
}
}   // namespace f4m_141c76160
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

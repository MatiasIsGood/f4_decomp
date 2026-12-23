// src/f4staging/f4blk_141c60000_9_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"

// @f4 0x141c691b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c691b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace DirectX {
struct __declspec(align(16)) XMVECTORF32 {
    union {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
struct __declspec(align(16)) XMVECTORI32 {
    union {
        int i[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};
extern const XMVECTORF32 g_XMIdentityR3;
extern const XMVECTORF32 g_XMOne;
extern const XMVECTORI32 g_XMMask3;
extern const XMVECTORI32 g_XMMaskW;
}

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
    PackedVector &operator+=(PackedVector rhs) {
        _mm_store_ps(cells, _mm_add_ps(*this, rhs));
        return *this;
    }
};

struct PackedRotation {
    struct Row {
        float cells[4];
        operator __m128() const { return _mm_load_ps(cells); }
        Row &operator=(__m128 v) {
            _mm_store_ps(cells, v);
            return *this;
        }
    };
    __declspec(align(16)) Row row[3];

    PackedRotation transpose() const {
        const PackedVector rowX = static_cast<__m128>(row[0]);
        const PackedVector rowY = static_cast<__m128>(row[1]);
        const PackedVector rowZ = static_cast<__m128>(row[2]);
        const __m128 fourth = DirectX::g_XMIdentityR3;
        PackedVector ab = _mm_shuffle_ps(rowX, rowY, 0x44);
        PackedVector abHigh = _mm_shuffle_ps(rowX, rowY, 0xee);
        PackedVector cd = _mm_shuffle_ps(rowZ, fourth, 0x44);
        PackedVector cdHigh = _mm_shuffle_ps(rowZ, fourth, 0xee);
        PackedRotation result;
        result.row[0] = _mm_shuffle_ps(ab, cd, 0x88);
        result.row[1] = _mm_shuffle_ps(ab, cd, 0xdd);
        result.row[2] = _mm_shuffle_ps(abHigh, cdHigh, 0x88);
        return result;
    }

    __m128 rotateDirection(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), static_cast<__m128>(row[0]));
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), static_cast<__m128>(row[1]));
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), static_cast<__m128>(row[2]));
        return _mm_add_ps(_mm_add_ps(y, x), z);
    }

    PackedVector rotateRow(__m128 v) const {
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), static_cast<__m128>(row[0]));
        __m128 xy =
            _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), static_cast<__m128>(row[1])), x);
        return _mm_add_ps(xy, _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), static_cast<__m128>(row[2])));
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
        __m128 reciprocal = _mm_div_ps(DirectX::g_XMOne, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotateDirection(negative);
        offset = _mm_mul_ps(offset, reciprocal);
        // Replace W with the inverse scale and restore XYZ.
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
        return result;
    }

    AffineMatrix operator*(const AffineMatrix &rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotateRow(static_cast<__m128>(rhs.rotation.row[0]));
        result.rotation.row[1] = rotation.rotateRow(static_cast<__m128>(rhs.rotation.row[1]));
        result.rotation.row[2] = rotation.rotateRow(static_cast<__m128>(rhs.rotation.row[2]));
        PackedVector y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                                    static_cast<__m128>(rotation.row[1]));
        PackedVector z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                                    static_cast<__m128>(rotation.row[2]));
        PackedVector xy = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                     static_cast<__m128>(rotation.row[0]));
        xy += y;
        __m128 rotated = _mm_add_ps(xy, z);
        __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
        __m128 translation = _mm_and_ps(vector(), DirectX::g_XMMask3);
        __m128 w = _mm_and_ps(rhs.vector(), DirectX::g_XMMaskW);
        __m128 xyz = _mm_and_ps(rotated, DirectX::g_XMMask3);
        __m128 composed = _mm_or_ps(w, xyz);
        result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), translation));
        return result;
    }
};

inline NiPoint3 operator*(const NiPoint3 &kPoint, const PackedRotation &kMat) {
    return NiPoint3(kPoint.x * kMat.row[0].cells[0] + kPoint.y * kMat.row[1].cells[0] + kPoint.z * kMat.row[2].cells[0],
                    kPoint.x * kMat.row[0].cells[1] + kPoint.y * kMat.row[1].cells[1] + kPoint.z * kMat.row[2].cells[1],
                    kPoint.x * kMat.row[0].cells[2] + kPoint.y * kMat.row[1].cells[2] + kPoint.z * kMat.row[2].cells[2]);
}

// The three scale initializations precede the packed transform copies.
struct FieldTransform {
    PackedRotation rotation;
    union {
        float packed[4];
        struct {
            NiPoint3 translation;
            float scale;
        };
    };

    __m128 vector() const { return _mm_load_ps(packed); }
    void setVector(__m128 v) { _mm_store_ps(packed, v); }

    FieldTransform() : scale(1.0f) {}

    FieldTransform(const NiTransform &src) {
        rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
        rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
        rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
        setVector(_mm_load_ps(&src.m_Translate.x));
    }
    FieldTransform &operator=(const FieldTransform &src) {
        rotation.row[0] = static_cast<__m128>(src.rotation.row[0]);
        rotation.row[1] = static_cast<__m128>(src.rotation.row[1]);
        rotation.row[2] = static_cast<__m128>(src.rotation.row[2]);
        setVector(src.vector());
        return *this;
    }
    FieldTransform(const FieldTransform &src) { *this = src; }

    // Both views hold three rotation rows and a packed translation with scale in W.
    const AffineMatrix &load() const {
        static_assert(sizeof(FieldTransform) == sizeof(AffineMatrix), "Incompatible transform size");
        return *reinterpret_cast<const AffineMatrix *>(this);
    }
    void store(const AffineMatrix &value) {
        rotation = value.rotation;
        setVector(value.vector());
    }
    FieldTransform inverse() const {
        FieldTransform result;
        result.store(load().inverse());
        return result;
    }
    FieldTransform operator*(const FieldTransform &rhs) const {
        FieldTransform result;
        result.store(load() * rhs.load());
        return result;
    }
};

class NiAVObject {
public:
    unsigned char objectState[0x30];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiPSysModifier {
public:
    unsigned char modifierState[0x20];
    NiAVObject *m_pkTarget;
    unsigned char modifierFlags[8];
};

class NiPSysFieldModifier : public NiPSysModifier {
public:
    NiAVObject *m_spFieldObj;
    float m_fMagnitude;
    float m_fAttenuation;
    bool m_bUseMaxDistance;
    float m_fMaxDistance;
    float m_fMaxDistanceSqr;
};

class NiPSysData {
public:
    unsigned char geometryState[0x14];
    unsigned short m_usActiveCount;
    unsigned char particleState[0x7a];
    struct Particle {
        NiPoint3 m_kVelocity;
        float m_fAge;
        float m_fLifeSpan;
        float m_fLastUpdate;
        unsigned char particleState[8];
    } *m_pkParticleInfo;
};

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
protected:
    void UpdateNoAttenuationNoInheritNoSpread(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);

    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c691b0
void NiPSysAirFieldModifier::UpdateNoAttenuationNoInheritNoSpread(float fTime, NiPSysData *pkData,
                                                                  const NiPoint3 *apVerts) {
    if (m_fMagnitude == 0.0f)
        return;
    FieldTransform kInvPSys;
    FieldTransform kAirToPSys;
    FieldTransform kAir = m_spFieldObj->m_kWorld;
    FieldTransform kPSys = m_pkTarget->m_kWorld;
    kInvPSys = kPSys.inverse();
    kAirToPSys = kInvPSys * kAir;

    m_kLastFieldPosition = kAirToPSys.translation;
    float fPosX = kAirToPSys.translation.x;
    float fPosY = kAirToPSys.translation.y;
    float fPosZ = kAirToPSys.translation.z;
    m_fLastUpdateTime = fTime;
    NiPoint3 kDir;
    if (m_bInheritRotation) {
        kDir = m_kUnitDirection * kAirToPSys.rotation;
    } else {
        kDir = m_kUnitDirection;
    }
    kDir *= m_fMagnitude;
    for (unsigned short i = 0; i < pkData->m_usActiveCount; ++i) {
        NiPSysData::Particle &kParticle = pkData->m_pkParticleInfo[i];
        float fDelta = fTime - kParticle.m_fLastUpdate;
        if (fDelta >= 0.0f && fDelta != 0.0f) {
            float fDx = apVerts[i].x - fPosX;
            float fDy = apVerts[i].y - fPosY;
            float fDz = apVerts[i].z - fPosZ;
            if (fDx * fDx + fDy * fDy + fDz * fDz <= m_fMaxDistanceSqr) {
                const NiPoint3 &kVelocity = kParticle.m_kVelocity;
                if ((kVelocity - kDir).Dot(kDir) < 0.0f) {
                    float fScale = fDelta * m_fAirFriction;
                    kParticle.m_kVelocity = kVelocity + kDir * fScale;
                }
            }
        }
    }
}
}   // namespace f4m_141c691b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c695d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c695d0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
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

    NiPoint3 transformDirection(const NiPoint3 &axis) const {
        return NiPoint3(row[0].cells[0] * axis.x + row[1].cells[0] * axis.y + row[2].cells[0] * axis.z,
                        row[0].cells[1] * axis.x + row[1].cells[1] * axis.y + row[2].cells[1] * axis.z,
                        row[0].cells[2] * axis.x + row[1].cells[2] * axis.y + row[2].cells[2] * axis.z);
    }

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
        return _mm_add_ps(
            _mm_add_ps(static_cast<__m128>(weighted.row[0]), static_cast<__m128>(weighted.row[1])),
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
        __m128 reciprocal = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(vector(), vector(), 0xff));
        __m128 offset = result.rotation.rotate(negative);
        offset = _mm_mul_ps(offset, reciprocal);
        offset = _mm_shuffle_ps(offset, offset, 0x27);
        offset = _mm_move_ss(offset, reciprocal);
        result.setVector(_mm_shuffle_ps(offset, offset, 0x27));
        return result;
    }
};

struct PackedTransform {
    RotationRows rotation;
    // Translation and scale share one aligned vector.
    NiPoint3 translation;
    float scale;

    __m128 vector() const { return _mm_load_ps(&translation.x); }
    void setVector(__m128 v) { _mm_store_ps(&translation.x, v); }

    PackedTransform() : scale(1.0f) {}

    explicit PackedTransform(const NiTransform &src) : scale(1.0f) {
        rotation.row[0] = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
        rotation.row[1] = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
        rotation.row[2] = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
        setVector(_mm_load_ps(&src.m_Translate.x));
    }
    AffineMatrix load() const {
        AffineMatrix value;
        value.rotation = rotation;
        value.setVector(vector());
        return value;
    }
    void store(const AffineMatrix &value) {
        rotation = value.rotation;
        setVector(value.vector());
    }
    void Invert(PackedTransform &result) const { result.store(load().inverse()); }
    AffineMatrix compose(const PackedTransform &rhs) const {
        AffineMatrix result;
        result.rotation.row[0] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[0]));
        result.rotation.row[1] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[1]));
        result.rotation.row[2] = rotation.rotate(static_cast<__m128>(rhs.rotation.row[2]));
        PackedVector y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                                    static_cast<__m128>(rotation.row[1]));
        PackedVector z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                                    static_cast<__m128>(rotation.row[2]));
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                    static_cast<__m128>(rotation.row[0]));
        x += y;
        __m128 rotated = _mm_add_ps(x, z);
        __m128 factor = _mm_shuffle_ps(vector(), vector(), 0xff);
        __m128 offset = _mm_and_ps(vector(), DAT_142c49380);
        __m128 w = _mm_and_ps(rhs.vector(), DAT_142c49390);
        __m128 xyz = _mm_and_ps(rotated, DAT_142c49380);
        __m128 composed = _mm_or_ps(w, xyz);
        result.setVector(_mm_add_ps(_mm_mul_ps(composed, factor), offset));
        return result;
    }
    PackedTransform operator*(const PackedTransform &rhs) const {
        PackedTransform result;
        result.store(compose(rhs));
        return result;
    }
};

class NiAVObject {
  public:
    unsigned char objectState[0x30];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiParticleSystem : public NiAVObject {};

class NiPSysModifier {
  public:
    unsigned char modifierState[0x20];
    NiParticleSystem *m_pkTarget;
    unsigned char modifierFlags[8];
};

class NiPSysFieldModifier : public NiPSysModifier {
  public:
    NiAVObject *m_spFieldObj;
    float m_fMagnitude;
    float m_fAttenuation;
    bool m_bUseMaxDistance;
    float m_fMaxDistance;
    float m_fMaxDistanceSqr;
};

class NiParticleInfo {
  public:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned char particleState[8];
};

class NiPSysData {
  public:
    unsigned char geometryState[0x14];
    unsigned short m_usActiveCount;
    unsigned char particleState[0x7a];
    NiParticleInfo *m_pkParticleInfo;
};

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
  protected:
    void UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(float fTime, NiPSysData *pkData);

    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

// src: PC_PDB_2019 0x141c695d0
void NiPSysAirFieldModifier::UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(float fTime,
                                                                               NiPSysData *pkData) {
    if (m_fMagnitude == 0.0f)
        return;
    PackedTransform kAir(m_spFieldObj->m_kWorld);
    PackedTransform kPSys(m_pkTarget->m_kWorld);
    PackedTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    PackedTransform kAirToPSys = kInvPSys * kAir;
    m_kLastFieldPosition = kAirToPSys.translation;
    m_fLastUpdateTime = fTime;
    NiPoint3 kDir;
    if (m_bInheritRotation)
        kDir = kAirToPSys.rotation.transformDirection(m_kUnitDirection);
    else
        kDir = m_kUnitDirection;
    kDir *= m_fMagnitude;
    for (unsigned short i = 0; i < pkData->m_usActiveCount; ++i) {
        NiParticleInfo &particle = pkData->m_pkParticleInfo[i];
        float delta = fTime - particle.m_fLastUpdate;
        if (delta < 0.0f)
            delta = 0.0f;
        const NiPoint3 &velocity = particle.m_kVelocity;
        NiPoint3 difference = velocity - kDir;
        if (delta != 0.0f &&
            difference.x * kDir.x + difference.y * kDir.y + difference.z * kDir.z < 0.0f) {
            delta *= m_fAirFriction;
            particle.m_kVelocity = velocity + kDir * delta;
        }
    }
}
}   // namespace f4m_141c695d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

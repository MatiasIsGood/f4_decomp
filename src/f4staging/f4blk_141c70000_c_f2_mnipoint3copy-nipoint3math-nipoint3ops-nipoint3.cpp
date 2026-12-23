// src/f4staging/f4blk_141c70000_c_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "NiRefObject.h"
#include "NiPointer.h"

// @f4 0x141c7c510
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c7c510 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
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

    __m128 rotateRow(__m128 v) const {
        PackedVector x = _mm_mul_ps(static_cast<__m128>(row[0]), _mm_shuffle_ps(v, v, 0));
        __m128 y = _mm_mul_ps(static_cast<__m128>(row[1]), _mm_shuffle_ps(v, v, 0x55));
        __m128 z = _mm_mul_ps(static_cast<__m128>(row[2]), _mm_shuffle_ps(v, v, 0xaa));
        return _mm_add_ps(_mm_add_ps(x, y), z);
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
        result.rotation.row[2] = rotation.rotateRow(static_cast<__m128>(rhs.rotation.row[2]));
        PackedVector y = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0x55),
                                    static_cast<__m128>(rotation.row[1]));
        PackedVector z = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0xaa),
                                    static_cast<__m128>(rotation.row[2]));
        PackedVector x = _mm_mul_ps(_mm_shuffle_ps(rhs.vector(), rhs.vector(), 0),
                                    static_cast<__m128>(rotation.row[0]));
        x += y;
        z += x;
        __m128 rotated = z;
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

class NiAVObject : public NiRefObject {
  public:
    unsigned char objectState[0x20];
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
    NiPointer<NiAVObject> m_spFieldObj;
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

class NiPSysVortexFieldModifier : public NiPSysFieldModifier {
public:
    NiPoint3 m_kDirection;
protected:
    void UpdateNoAttenuation(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);
};

// src: PC_PDB_2019 0x141c7c510
void NiPSysVortexFieldModifier::UpdateNoAttenuation(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts) {
    PackedTransform kVortex(m_spFieldObj->m_kWorld);
    PackedTransform kPSys(m_pkTarget->m_kWorld);
    PackedTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    PackedTransform kVortexToPSys = kInvPSys * kVortex;
    const RotationRows rotation = kVortexToPSys.rotation;
    const NiPoint3 &axis = m_kDirection;
    const float &axisY = axis.y;
    NiPoint3 kDirection(axis.x * rotation.row[0].cells[0] + axisY * rotation.row[1].cells[0] +
                            axis.z * rotation.row[2].cells[0],
                        axis.x * rotation.row[0].cells[1] + axisY * rotation.row[1].cells[1] +
                            axis.z * rotation.row[2].cells[1],
                        axis.x * rotation.row[0].cells[2] + axisY * rotation.row[1].cells[2] +
                            axis.z * rotation.row[2].cells[2]);
    kDirection.Unitize();

    const float fMaxDistSqr = m_fMaxDistance * m_fMaxDistance;
    for (unsigned short i = 0; i < pkData->m_usActiveCount; ++i) {
        NiParticleInfo &particle = pkData->m_pkParticleInfo[i];
        float fDelta = fTime - particle.m_fLastUpdate;
        if (fDelta >= 0.0f && fDelta != 0.0f) {
            NiPoint3 kOffset = apVerts[i] - kVortexToPSys.translation;
            const float fDist = kOffset.Length();
            if (fDist != 0.0f && fDist <= fMaxDistSqr) {
                const float fAlong = kDirection.Dot(kOffset);
                NiPoint3 kProjection;
                kProjection.x = kDirection.x * fAlong;
                kProjection.y = kDirection.y * fAlong;
                kProjection.z = kDirection.z * fAlong;
                kOffset -= kProjection;
                if (kOffset != NiPoint3::ZERO)
                    kOffset = kDirection.UnitCross(kOffset);
                fDelta *= m_fMagnitude;
                particle.m_kVelocity += fDelta * kOffset;
            }
        }
    }
}
}   // namespace f4m_141c7c510
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c7ca20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c7ca20 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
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
        z += x;
        __m128 rotated = z;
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

class NiPSysVortexFieldModifier : public NiPSysFieldModifier {
public:
    NiPoint3 m_kDirection;
protected:
    void UpdateNoAttenuationNoDist(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);
};

// src: PC_PDB_2019 0x141c7ca20
void NiPSysVortexFieldModifier::UpdateNoAttenuationNoDist(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts) {
    PackedTransform kVortex(m_spFieldObj->m_kWorld);
    PackedTransform kPSys(m_pkTarget->m_kWorld);
    PackedTransform kInvPSys;
    kPSys.Invert(kInvPSys);
    PackedTransform kVortexToPSys = kInvPSys * kVortex;
    const RotationRows &rotation = kVortexToPSys.rotation;
    const NiPoint3 &axis = m_kDirection;
    NiPoint3 kDirection(axis.x * rotation.row[0].cells[0] + axis.y * rotation.row[1].cells[0] +
                            axis.z * rotation.row[2].cells[0],
                        axis.x * rotation.row[0].cells[1] + axis.y * rotation.row[1].cells[1] +
                            axis.z * rotation.row[2].cells[1],
                        axis.x * rotation.row[0].cells[2] + axis.y * rotation.row[1].cells[2] +
                            axis.z * rotation.row[2].cells[2]);
    kDirection.Unitize();

    for (unsigned short i = 0; i < pkData->m_usActiveCount; ++i) {
        NiParticleInfo &particle = pkData->m_pkParticleInfo[i];
        float fDelta = fTime - particle.m_fLastUpdate;
        if (fDelta < 0.0f)
            fDelta = 0.0f;
        if (fDelta != 0.0f) {
            NiPoint3 kOffset = apVerts[i] - kVortexToPSys.translation;
            const float fAlong = kDirection.x * kOffset.x + kDirection.y * kOffset.y + kDirection.z * kOffset.z;
            NiPoint3 kProjection;
            kProjection.x = kDirection.x * fAlong;
            kProjection.y = kDirection.y * fAlong;
            const float magnitude = m_fMagnitude;
            kProjection.z = kDirection.z * fAlong;
            NiPoint3 kRadial;
            kRadial.y = kOffset.y - kProjection.y;
            kRadial.z = kOffset.z - kProjection.z;
            kRadial.x = kOffset.x - kProjection.x;
            if (kRadial != NiPoint3::ZERO)
                kRadial = kDirection.UnitCross(kRadial);
            fDelta *= magnitude;
            particle.m_kVelocity += fDelta * kRadial;
        }
    }
}
}   // namespace f4m_141c7ca20
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

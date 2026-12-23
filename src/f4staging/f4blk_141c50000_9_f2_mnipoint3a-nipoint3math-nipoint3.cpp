// src/f4staging/f4blk_141c50000_9_f2_mnipoint3a-nipoint3math-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <xmmintrin.h>

// @f4 0x141c599c0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c599c0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

namespace BSRandom {
float Float0To1();
float Float(float aMin, float aMax);
} // namespace BSRandom

class NiAVObject {
  public:
    char objectState[0x30];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};
class NiParticleSystem : public NiAVObject {};

class NiPSysEmitter {
  protected:
    char modifierState[0x20];
    NiParticleSystem *m_pkTarget;
    bool m_bActive;
    char modifierAlignment[7];
    float fEmissionRemainder;
    float m_fSpeed, m_fSpeedVar;
    char emissionSettings[0x34];
};

class NiPSysMeshEmitter : public NiPSysEmitter {
    enum InitialVelocityType { VELOCITY_USE_NORMALS, VELOCITY_USE_RANDOM, VELOCITY_USE_DIRECTION };
    char geometryLists[0x70];
    InitialVelocityType m_eInitVelocityType;
    // The axis occupies a full aligned vector after the two mode fields.
    __declspec(align(16)) NiPoint3A m_kEmitAxis;

  protected:
    void TransformIntoCoordinateSpace(NiAVObject *pkObj, NiPoint3A &kPosition, NiPoint3A &kVelocity);
};

extern const __m128 DAT_142c4a520;

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector() {}
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
    PackedVector &operator+=(PackedVector rhs) {
        _mm_store_ps(cells, _mm_add_ps(*this, rhs));
        return *this;
    }
};

struct RotationRows {
    PackedVector row[3];
    PackedVector rotate(__m128 v) const {
        RotationRows weighted;
        weighted.row[1] = _mm_mul_ps(row[1], _mm_shuffle_ps(v, v, 0x55));
        weighted.row[0] = _mm_mul_ps(row[0], _mm_shuffle_ps(v, v, 0));
        weighted.row[2] = _mm_mul_ps(row[2], _mm_shuffle_ps(v, v, 0xaa));
        return _mm_add_ps(_mm_add_ps(weighted.row[0], weighted.row[1]), weighted.row[2]);
    }
};

template <int order> static inline __m128 permute(PackedVector v) {
    return _mm_shuffle_ps(v, v, order);
}

static inline __m128 Normalize(__m128 direction) {
    PackedVector squares = _mm_mul_ps(direction, direction);
    PackedVector yz = permute<0x99>(squares);
    PackedVector sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    __m128 length = _mm_sqrt_ps(permute<0>(sum));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
    unit = _mm_and_ps(unit, nonzero);
    return _mm_and_ps(unit, finite);
}

extern const __m128 DAT_142c48f50;
extern const __m128 DAT_142c48f60;

static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y, __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                             _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                                        _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}

static __forceinline NiTransform InvertTransform(const NiTransform &source) {
    NiTransform kInvPSys;
    // The inverse starts with unit scale before the packed translation replaces it.
    kInvPSys.m_fScale = 1.0f;
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = DAT_142c48f50;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale = _mm_div_ps(DAT_142c48f60, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(kInvPSys.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(kInvPSys.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(kInvPSys.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&kInvPSys.m_Translate.x, inv);
    return kInvPSys;
}

// src: PC_PDB_2019 0x141c599c0
void NiPSysMeshEmitter::TransformIntoCoordinateSpace(NiAVObject *pkObj, NiPoint3A &kPosition,
                                                     NiPoint3A &kVelocity) {
    if (!pkObj)
        return;
    const NiTransform &source = m_pkTarget->m_kWorld;
    NiTransform kEmitterToPSys = InvertTransform(source) * pkObj->m_kWorld;

    RotationRows rotation;
    rotation.row[1] = _mm_load_ps(kEmitterToPSys.m_Rotate.m_pEntry[1].m_pt);
    rotation.row[0] = _mm_load_ps(kEmitterToPSys.m_Rotate.m_pEntry[0].m_pt);
    rotation.row[2] = _mm_load_ps(kEmitterToPSys.m_Rotate.m_pEntry[2].m_pt);
    __m128 point = kPosition;
    // Scale follows the translation in the fourth lane.
    PackedVector scale;
    PackedVector y = _mm_mul_ps(rotation.row[1], _mm_shuffle_ps(point, point, 0x55));
    PackedVector translation = _mm_load_ps(&kEmitterToPSys.m_Translate.x);
    PackedVector x = _mm_mul_ps(rotation.row[0], _mm_shuffle_ps(point, point, 0));
    PackedVector z = _mm_mul_ps(rotation.row[2], _mm_shuffle_ps(point, point, 0xaa));
    x += y;
    z += x;
    scale = _mm_shuffle_ps(translation, translation, 0xff);
    kPosition = _mm_add_ps(_mm_mul_ps(z, scale), translation);

    switch (m_eInitVelocityType) {
    case VELOCITY_USE_NORMALS:
        kVelocity = static_cast<__m128>(rotation.rotate(kVelocity));
        break;
    case VELOCITY_USE_RANDOM: {
        kVelocity.x = BSRandom::Float(-1.0f, 1.0f);
        kVelocity.y = BSRandom::Float(-1.0f, 1.0f);
        kVelocity.z = BSRandom::Float(-1.0f, 1.0f);
        kVelocity = Normalize(kVelocity);
        float variation = BSRandom::Float0To1();
        float speed = (variation - 0.5f) * m_fSpeedVar + m_fSpeed;
        const __m128 factor = _mm_set1_ps(speed);
        kVelocity = _mm_mul_ps(_mm_load_ps(&kVelocity.x), factor);
        break;
    }
    case VELOCITY_USE_DIRECTION: {
        __m128 direction = rotation.rotate(m_kEmitAxis);
        float variation = BSRandom::Float0To1();
        NiPoint3 unit(direction.m128_f32[0], direction.m128_f32[1], direction.m128_f32[2]);
        float speed = m_fSpeed + (variation - 0.5f) * m_fSpeedVar;
        unit.Unitize();
        kVelocity.x = unit.x;
        kVelocity.y = unit.y;
        kVelocity.z = unit.z;
        kVelocity = _mm_mul_ps(_mm_load_ps(&kVelocity.x), _mm_set1_ps(speed));
        break;
    }
    }
}
}   // namespace f4m_141c599c0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

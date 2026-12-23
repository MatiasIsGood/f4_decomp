// src/f4staging/f4blk_141c60000_f_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"

// @f4 0x141c6f420
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c6f420 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace DirectX {
struct __declspec(align(16)) XMVECTORF32 {
    union {
        float f[4];
        __m128 v;
    };
};
extern const XMVECTORF32 g_XMIdentityR3;
extern const XMVECTORF32 g_XMOne;
} // namespace DirectX

extern const float DAT_142c4b1f0;

static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y, __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                             _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                                        _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}
static __forceinline void InvertTransform(const NiTransform &source, NiTransform &dest) {
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = DirectX::g_XMIdentityR3.v;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale = _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&dest.m_Translate.x, inv);
}

struct NiAVObject {
    unsigned char objectState[0x30];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiColorA;

class NiPSysData;
class NiPSysModifier {
  public:
    virtual bool Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *, NiColorA *);
    unsigned char modifierState[0x18];
    NiAVObject *m_pkTarget;
    unsigned char modifierFlags[8];
};

struct NiPSysParticleInfo {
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
    NiPSysParticleInfo *m_pkParticleInfo;
};

class NiPSysDragModifier : public NiPSysModifier {
  public:
    NiAVObject *m_pkDragObj;
    NiPoint3 m_kDragAxis;
    float m_fPercentage;
    float m_fRange;
    float m_fFalloff;
    virtual bool Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *, NiColorA *);
};

struct __declspec(align(16)) PackedVector {
    float cells[4];
    PackedVector(__m128 v) { _mm_store_ps(cells, v); }
    operator __m128() const { return _mm_load_ps(cells); }
};
static __forceinline void CopyTransform(NiTransform &dest, const NiTransform &src) {
    PackedVector x = _mm_load_ps(src.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(src.m_Rotate.m_pEntry[1].m_pt);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    __m128 z = _mm_load_ps(src.m_Rotate.m_pEntry[2].m_pt);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    __m128 position = _mm_load_ps(&src.m_Translate.x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(&dest.m_Translate.x, position);
}

static __forceinline NiTransform ToParticleSpace(NiAVObject *dragObject, NiAVObject *target) {
    NiTransform kDrag;
    NiTransform kPSys;
    NiTransform kInvPSys;
    const NiTransform &dragWorld = dragObject->m_kWorld;
    PackedVector x = _mm_load_ps(dragWorld.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(dragWorld.m_Rotate.m_pEntry[1].m_pt);
    kDrag.m_fScale = 1.0f;
    kPSys.m_fScale = 1.0f;
    kInvPSys.m_fScale = 1.0f;
    _mm_store_ps(kDrag.m_Rotate.m_pEntry[0].m_pt, x);
    __m128 z = _mm_load_ps(dragWorld.m_Rotate.m_pEntry[2].m_pt);
    _mm_store_ps(kDrag.m_Rotate.m_pEntry[2].m_pt, z);
    __m128 position = _mm_load_ps(&dragWorld.m_Translate.x);
    _mm_store_ps(kDrag.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(&kDrag.m_Translate.x, position);
    CopyTransform(kPSys, target->m_kWorld);
    InvertTransform(kPSys, kInvPSys);
    return kInvPSys * kDrag;
}

// src: PC_PDB_2019 0x141c6f420
bool NiPSysDragModifier::Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *,
                                NiColorA *) {
    if (m_fPercentage > 0.0f && pkData->m_usActiveCount > 0 && m_pkDragObj) {
        NiTransform kDragToPSys = ToParticleSpace(m_pkDragObj, m_pkTarget);
        NiPoint3 kDir = kDragToPSys.m_Rotate * m_kDragAxis;
        kDir.Unitize();
        float fDirLenSq = kDir.Dot(kDir);
        float fSpan = m_fFalloff - m_fRange;
        for (unsigned short i = 0; i < pkData->m_usActiveCount; ++i) {
            NiPoint3 kDelta = apVerts[i];
            kDelta -= kDragToPSys.m_Translate;
            NiPSysParticleInfo &kInfo = pkData->m_pkParticleInfo[i];
            float fTimeDelta = fTime - kInfo.m_fLastUpdate;
            float fDist = kDelta.Length();
            float fPercentage = m_fPercentage;
            if (fTimeDelta < 0.0f)
                fTimeDelta = 0.0f;
            fTimeDelta *= 30.00002861f;
            if (fDist > m_fRange) {
                if (fDist >= m_fFalloff)
                    continue;
                fPercentage *= 1.0f - (fDist - m_fRange) / fSpan;
            }
            const NiPoint3 &kVelocity = kInfo.m_kVelocity;
            const float fVy = kVelocity.y;
            const float &fVx = kVelocity.x;
            float fDot = NiPoint3(fVx, kVelocity.y, kVelocity.z).Dot(kDir);
            fTimeDelta *= fPercentage;
            if (fTimeDelta > 1.0f) {
                float fScale = DAT_142c4b1f0 / fDirLenSq * fDot;
                NiPoint3 kChange = kDir * fScale;
                kInfo.m_kVelocity = NiPoint3(fVx + kChange.x, fVy + kChange.y, kVelocity.z + kChange.z);
            } else {
                float fScale = -(fDot / fDirLenSq * fTimeDelta);
                NiPoint3 kChange = kDir * fScale;
                kInfo.m_kVelocity = NiPoint3(fVx + kChange.x, fVy + kChange.y, kVelocity.z + kChange.z);
            }
        }
    }
    return true;
}
}   // namespace f4m_141c6f420
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

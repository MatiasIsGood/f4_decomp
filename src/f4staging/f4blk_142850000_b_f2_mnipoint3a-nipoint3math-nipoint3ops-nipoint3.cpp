// src/f4staging/f4blk_142850000_b_f2_mnipoint3a-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"

// @f4 0x14285be50
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14285be50 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

struct NiColor {
    float r, g, b;
    NiColor(const NiColor &c) : r(c.r), g(c.g), b(c.b) {}
    NiColor &operator*=(float s) {
        r *= s;
        g *= s;
        b *= s;
        return *this;
    }
};
extern const __m128 DAT_142c48f50, DAT_142c4a520;
static inline __m128 Dot3(__m128 a, __m128 b) {
    __m128 sum = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(sum, sum, 0x99);
    sum = _mm_add_ss(sum, yz);
    sum = _mm_add_ss(sum, _mm_shuffle_ps(yz, yz, 0x55));
    return _mm_shuffle_ps(sum, sum, 0);
}
static inline __m128 Normalize3(__m128 v) {
    __m128 length = _mm_sqrt_ps(Dot3(v, v));
    __m128 quotient = _mm_div_ps(v, length);
    return _mm_and_ps(_mm_and_ps(quotient, _mm_cmpneq_ps(length, _mm_setzero_ps())),
                      _mm_cmpneq_ps(length, DAT_142c4a520));
}
class NiLight {
  public:
    char scene[112];
    NiMatrix3 rotation;
    NiPoint3 translation;
    char transformState[92];
    unsigned flags;
    char sceneFlags[32];
    NiColor m_kDiff, m_kSpec;
    float m_fDimmer;
    char boundState[40];
    float constantAttenuation, linearAttenuation, falloff;
};
static inline float Clamp(float x) {
    if (x < 0)
        return 0;
    if (x > 1)
        return 1;
    return x;
}
class BSLight : public NiRefObject {
  public:
    float fLODDimmer, fLuminance;
    char projection[72];
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    union {
        float fSpotParam[2];
        float fCenterAndHalfExtents[6];
    };
    NiLight *spLight;
    char lightLists[176];
    bool bPointLight;
    char lightFlags[13];
    bool bTemporary;
    unsigned kShape;
    float GetLuminanceAtPoint(const NiPoint3 &, NiLight *);
};
// src: PC_PDB_2019 0x14285be50
float BSLight::GetLuminanceAtPoint(const NiPoint3 &apPoint, NiLight *apIgnore) {
    NiLight *light = spLight;
    if (light == apIgnore || bTemporary || (light->flags & 1))
        return 0;
    NiColor diffuse = light->m_kDiff;
    diffuse *= light->m_fDimmer;
    float radius = light->m_kSpec.r;
    fLuminance = 1.0f;
    if (bPointLight) {
        float dx = apPoint.x - light->translation.x;
        float dy = apPoint.y - light->translation.y;
        float dz = apPoint.z - light->translation.z;
        float squared = dx * dx;
        squared += dy * dy;
        squared += dz * dz;
        float distance = sqrtf(squared);
        float factor = powf(Clamp(distance / radius), light->falloff);
        fLuminance = 1.0f - Clamp(light->constantAttenuation + light->linearAttenuation * factor);
        if (fLuminance > 0) {
            if (kShape == 5) {
                const NiPoint4 *rows = kShapeRotation.m_pEntry;
                __m128 axisY = _mm_load_ps(rows[1].m_pt);
                __m128 axisZ = _mm_load_ps(rows[2].m_pt);
                __m128 axisX = _mm_load_ps(rows[0].m_pt);
                __m128 low01 = _mm_shuffle_ps(axisX, axisY, 0x44);
                __m128 high01 = _mm_shuffle_ps(axisX, axisY, 0xee);
                __m128 low23 = _mm_shuffle_ps(axisZ, DAT_142c48f50, 0x44);
                __m128 high23 = _mm_shuffle_ps(axisZ, DAT_142c48f50, 0xee);
                NiMatrix3 transposed;
                _mm_store_ps(transposed.m_pEntry[0].m_pt, _mm_shuffle_ps(low01, low23, 0x88));
                _mm_store_ps(transposed.m_pEntry[1].m_pt, _mm_shuffle_ps(low01, low23, 0xdd));
                _mm_store_ps(transposed.m_pEntry[2].m_pt, _mm_shuffle_ps(high01, high23, 0x88));
                NiPoint3 center(fCenterAndHalfExtents[0], fCenterAndHalfExtents[1],
                                fCenterAndHalfExtents[2]);
                __declspec(align(16)) NiPoint3A klocpos;
                klocpos.x = apPoint.x - center.x;
                klocpos.y = apPoint.y - center.y;
                klocpos.z = apPoint.z - center.z;
                __m128 v = _mm_load_ps(&klocpos.x);
                __m128 xx =
                    _mm_mul_ps(_mm_shuffle_ps(v, v, 0), _mm_load_ps(transposed.m_pEntry[0].m_pt));
                __m128 yy = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55),
                                       *reinterpret_cast<const __m128 *>(&transposed.m_pEntry[1]));
                __m128 zz =
                    _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), _mm_load_ps(transposed.m_pEntry[2].m_pt));
                __m128 krotatedpos = _mm_add_ps(_mm_add_ps(xx, yy), zz);
                float x = krotatedpos.m128_f32[0], y = krotatedpos.m128_f32[1],
                      z = krotatedpos.m128_f32[2];
                float hx = fCenterAndHalfExtents[3], hy = fCenterAndHalfExtents[4],
                      hz = fCenterAndHalfExtents[5];
                if (x < -hx || x > hx || y < -hy || y > hy || z < -hz || z > hz)
                    fLuminance = 0;
            } else if (kShape == 6) {
                __declspec(align(16)) NiPoint3A kvect(apPoint - light->translation);
                float cosine = _mm_cvtss_f32(Dot3(Normalize3(_mm_load_ps(&kvect.x)),
                                                  _mm_load_ps(light->rotation.m_pEntry[0].m_pt)));
                float angle = cosine < 0.0f ? 0.0f : cosine;
                float cone = ((1.0f - angle) / (1.0f - fSpotParam[1]) - 1.0f) * -1.0f;
                float positive = cone > 0.0f ? cone : 0.0f;
                float weight = positive < 1.0f ? positive : 1.0f;
                // The cone falloff and the power input each have their own bounds.
                float input = 1.0f < weight ? 1.0f : weight;
                weight = powf(input < 0.0f ? 0.0f : input, fSpotParam[0]);
                fLuminance *= weight > 1.0f ? 1.0f : weight;
            } else if (kShape == 3) {
                __declspec(align(16)) NiPoint3A kvect(apPoint - light->translation);
                if (_mm_cvtss_f32(Dot3(Normalize3(_mm_load_ps(&kvect.x)),
                                       _mm_load_ps(light->rotation.m_pEntry[0].m_pt))) < 0.0f)
                    fLuminance = 0;
            }
        }
    }
    fLuminance = (diffuse.r + diffuse.g + diffuse.b) * (fLuminance / 3.0f);
    return fLuminance;
}
}   // namespace f4m_14285be50
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// src/f4staging/f4blk_140fe0000_4_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <functional>
#include <math.h>
#include <xmmintrin.h>
#include "Actor.h"
#include "NiTransform.h"
#include "NiPointer.h"

// @f4 0x140fe4ed0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fe4ed0 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

struct NiAVObject
{
    unsigned char objectState[0x30];
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
};

struct ReferenceDispatch
{
    void* baseMethods[0x460 / 8];
    NiAVObject* (*get3D)(TESObjectREFR*);
};

// The reference returns its scene object through the virtual slot at 0x460.
static inline NiAVObject* get3D(TESObjectREFR* ref)
{
    return (*reinterpret_cast<ReferenceDispatch**>(ref))->get3D(ref);
}

static inline Actor* asActor(TESObjectREFR* ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

static inline AIProcess* getProcess(const Actor* actor)
{
    return actor->pCurrentProcess;
}

struct NiPointLight;
struct LightDispatch
{
    void* sceneMethods[0x168 / 8];
    void (*update)(NiPointLight*, unsigned);
};

struct NiPointLight
{
    LightDispatch* dispatch;
    unsigned char transforms[0x98];
    NiPoint3 position;
    unsigned char lightState[0x80];
    NiPoint3 diffuse, radius;
};

struct BSLight
{
    unsigned char handleState[0xb8];
    NiPointLight* light;
};

// The light writes reload the stored pointer between updates.
struct LightPointer : NiPointer<BSLight>
{
    using NiPointer<BSLight>::m_pObject;
};

class VATS
{
  public:
    unsigned char state[0x78];
    LightPointer spVATSLight;
    NiPointLight* pointLight() const { return spVATSLight.m_pObject->light; }
    void UpdateVATSLight(const NiPoint3& arAttackerPos, const NiPointer<TESObjectREFR>& aspVictim);
};

// Minimum and maximum scene light, yaw, distance and elevation settings.
extern float DAT_1437b3180, DAT_1437b3198, DAT_1437b31b0, DAT_1437b31c8, DAT_1437b31e0;
// Red, green and blue light settings.
extern float DAT_1437b31f8, DAT_1437b3210, DAT_1437b3228;
extern const __m128 DAT_142c5af30;
extern const __m128 DAT_142c5aed0;
extern const float DAT_142c4b7a8;
extern void FUN_14018a1b0(float* sine, float* cosine, float angle);

// Both light queries take only the actor process as their receiver.
extern float FUN_140e460c0(const AIProcess* process);
extern float FUN_140e76f00(const AIProcess* process);

static inline NiPoint3 rotateAboutZ(const NiMatrix3& m, const NiPoint3& v)
{
    NiPoint3 result;
    result.y = m.m_pEntry[1].v.x * v.x + m.m_pEntry[1].v.y * v.y + m.m_pEntry[1].v.z * v.z;
    result.z = m.m_pEntry[2].v.x * v.x + m.m_pEntry[2].v.y * v.y + m.m_pEntry[2].v.z * v.z;
    result.x = m.m_pEntry[0].v.x * v.x + m.m_pEntry[0].v.y * v.y + m.m_pEntry[0].v.z * v.z;
    return result;
}

static inline float interpolate(float t, float from, float to)
{
    float slope = to - from;
    float term = t * slope;
    return from + term;
}

// src: PC_PDB_2019 0x140fe4ed0
void VATS::UpdateVATSLight(const NiPoint3& arAttackerPos, const NiPointer<TESObjectREFR>& aspVictim)
{
    if (!aspVictim || !get3D(aspVictim) || !spVATSLight.m_pObject)
        return;
    Actor* actor = asActor(aspVictim);
    AIProcess* process = actor ? getProcess(actor) : 0;
    if (!actor || !process)
        return;

    const auto root = std::cref(*get3D(aspVictim));
    NiPoint3 vec;
    vec = arAttackerPos - aspVictim->data.Location;
    NiMatrix3 basis;
    float sinAngle, cosAngle;
    FUN_14018a1b0(&sinAngle, &cosAngle, -DAT_1437b31b0);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    __m128 row = _mm_unpacklo_ps(c, s);
    _mm_store_ps(basis.m_pEntry[0].m_pt, row);
    _mm_store_ps(basis.m_pEntry[1].m_pt, _mm_mul_ps(_mm_shuffle_ps(row, row, 0xe1), DAT_142c5af30));
    _mm_store_ps(basis.m_pEntry[2].m_pt, DAT_142c5aed0);
    vec.Unitize();
    NiPoint3 position = root.get().m_kWorldBound.m_kCenter
                      + rotateAboutZ(basis, vec) * DAT_1437b31c8;
    position.z += DAT_1437b31e0;

    float ambient = FUN_140e460c0(process);
    ambient -= DAT_142c4b7a8 * FUN_140e76f00(process);
    NiPoint3 color(DAT_1437b31f8, DAT_1437b3210, DAT_1437b3228);
    float t = (ambient - DAT_1437b3180) / (DAT_1437b3198 - DAT_1437b3180);
    float intensity = interpolate(t, 1.0f, 0.0f);

    float weight = 1.0f;
    if (!(intensity > weight))
    {
        weight = 0.0f;
        if (intensity >= weight)
            weight = intensity;
    }
    color = color * weight;
    NiPoint3 offset = position - get3D(aspVictim)->m_kWorldBound.m_kCenter;
    float diameter = sqrtf(offset.Dot(offset)) * 2.0f;

    NiPointLight* light = pointLight();
    light->position = position;
    light->radius = NiPoint3(diameter, diameter, diameter);
    pointLight()->diffuse = color;
    light = pointLight();
    light->dispatch->update(light, 0);
}
}   // namespace f4m_140fe4ed0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

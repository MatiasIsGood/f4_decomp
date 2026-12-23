// src/f4staging/f4blk_140fd0000_7_f2_mnipoint3a-nipoint3math-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include <math.h>
#include <intrin.h>

// @f4 0x140fd7090
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fd7090 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

enum COL_LAYER : int;

class BGSProjectile
{
public:
    COL_LAYER GetCollisionLayer() const;
};

class hknpBSWorld
{
public:
    uint8_t pad00[0x1C0];
    __m128 broadphaseLowerExtent;
    __m128 broadphaseUpperExtent;
};

class bhkWorld
{
public:
    uint8_t pad00[0x60];
    hknpBSWorld* spWorldNP;

    void GetOrigin(NiPoint3& origin) const;
};

class CFilter
{
public:
    unsigned int uiFilter;
};

class Projectile;

struct ProjectileVTable
{
    uint8_t pad00[0x700];
    unsigned int (*GetCollisionGroup)(Projectile const*);
};

class Projectile
{
public:
    void ComputeCastInfo(bhkWorld const& arWorld, NiPoint3A& arOrigin,
                         NiPoint3A& arLength, CFilter& arFilter) const;

private:
    ProjectileVTable const* vtable;
    uint8_t pad08[0xB8];
    NiPoint3A Angle;
    NiPoint3A Position;
    BGSProjectile* pProjectileBase;
    uint8_t padE8[0x138];
    float fRange;
    uint8_t pad224[0x30];
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    uint64_t uiFlags;
};

namespace DirectX
{
    struct __declspec(align(16)) XMVECTORF32
    {
        __m128 v;
    };

    extern XMVECTORF32 const g_XMOne;
}

extern __m128 DAT_145ad6f50;

static inline float MaxFloat(float a, float b)
{
    return a > b ? a : b;
}

// src: PC_PDB_2019 0x140fd7090
void Projectile::ComputeCastInfo(bhkWorld const& arWorld, NiPoint3A& arOrigin,
                                 NiPoint3A& arLength, CFilter& arFilter) const
{
    arOrigin = Position;

    NiMatrix3 rot;
    rot.FromEulerAnglesZYX(Angle.z, 0.0f, Angle.x);

    NiPoint3 dir(rot.m_pEntry[1].v.x, rot.m_pEntry[1].v.y, rot.m_pEntry[1].v.z);
    dir.Unitize();

    arFilter.uiFilter = 0;
    const unsigned int layer = static_cast<unsigned int>(pProjectileBase->GetCollisionLayer());
    arFilter.uiFilter &= ~0x7Fu;
    arFilter.uiFilter |= layer & 0x7Fu;
    const unsigned int group = vtable->GetCollisionGroup(this);
    reinterpret_cast<uint16_t*>(&arFilter.uiFilter)[1] = 0;
    arFilter.uiFilter |= group << 16;

    const float dist = (uiFlags & 1) ? (fRange - fDistanceMoved) : fMovementDelta;
    arLength.z = dir.z * dist;
    arLength.y = dir.y * dist;
    arLength.x = dir.x * dist;

    __declspec(align(16)) NiPoint3A kbroadphaseCenter;
    arWorld.GetOrigin(kbroadphaseCenter);

    hknpBSWorld const* world = arWorld.spWorldNP;
    if (!world)
        return;

    const __m128 kbroadphaseUpperExtent = _mm_mul_ps(world->broadphaseUpperExtent, DAT_145ad6f50);
    const __m128 kbroadphaseLowerExtent = _mm_mul_ps(world->broadphaseLowerExtent, DAT_145ad6f50);
    const __m128 half = _mm_div_ps(DirectX::g_XMOne.v, _mm_set1_ps(2.0f));
    const __m128 kbroadphaseDiagonal = _mm_mul_ps(half, _mm_sub_ps(kbroadphaseUpperExtent, kbroadphaseLowerExtent));
    const __m128 koriginFromBroadphaseCenter = _mm_sub_ps(arOrigin, kbroadphaseCenter);

    const float maxOriginYZ = MaxFloat(
        fabsf(koriginFromBroadphaseCenter.m128_f32[1] / kbroadphaseDiagonal.m128_f32[1]),
        fabsf(koriginFromBroadphaseCenter.m128_f32[2] / kbroadphaseDiagonal.m128_f32[2]));
    const float maxOrigin = MaxFloat(
        fabsf(koriginFromBroadphaseCenter.m128_f32[0] / kbroadphaseDiagonal.m128_f32[0]),
        maxOriginYZ);
    if (maxOrigin > 1.0f)
        return;

    const float invDiagX = 1.0f / kbroadphaseDiagonal.m128_f32[0];
    const __m128 kend = _mm_add_ps(arLength, arOrigin);
    const float endX = kend.m128_f32[0] - kbroadphaseCenter.x;
    const float ey = fabsf((kend.m128_f32[1] - kbroadphaseCenter.y) / kbroadphaseDiagonal.m128_f32[1]);
    const float ez = fabsf((kend.m128_f32[2] - kbroadphaseCenter.z) / kbroadphaseDiagonal.m128_f32[2]);
    const float maxEndYZ = MaxFloat(ey, ez);
    const float maxEnd = MaxFloat(
        fabsf(endX * invDiagX),
        maxEndYZ);
    if (!(maxEnd > 1.0f))
        return;

    if (arLength.x + arOrigin.x > kbroadphaseUpperExtent.m128_f32[0])
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseUpperExtent.m128_f32[0] - arOrigin.x) / arLength.x), arLength);

    if (arLength.y + arOrigin.y > kbroadphaseUpperExtent.m128_f32[1])
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseUpperExtent.m128_f32[1] - arOrigin.y) / arLength.y), arLength);

    if (arLength.z + arOrigin.z > kbroadphaseUpperExtent.m128_f32[2])
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseUpperExtent.m128_f32[2] - arOrigin.z) / arLength.z), arLength);

    if (!(arLength.x + arOrigin.x >= kbroadphaseLowerExtent.m128_f32[0]))
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseLowerExtent.m128_f32[0] - arOrigin.x) / arLength.x), arLength);

    if (!(arLength.y + arOrigin.y >= kbroadphaseLowerExtent.m128_f32[1]))
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseLowerExtent.m128_f32[1] - arOrigin.y) / arLength.y), arLength);

    if (!(arLength.z + arOrigin.z >= kbroadphaseLowerExtent.m128_f32[2]))
        arLength = _mm_mul_ps(_mm_set1_ps((kbroadphaseLowerExtent.m128_f32[2] - arOrigin.z) / arLength.z), arLength);
}
}   // namespace f4m_140fd7090
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

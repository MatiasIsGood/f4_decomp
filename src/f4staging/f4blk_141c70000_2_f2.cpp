// src/f4staging/f4blk_141c70000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>

// @f4 0x141c72920
namespace f4m_141c72920 {
// NiPSysGravityFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysGravityFieldModifier fields are the same.

struct NiPSysGravityFieldModifier
{
	char pad00[0x50];
	float field50;  // +0x50
	float field54;  // +0x54
	float field58;  // +0x58
};

bool FUN_141c80520(NiPSysGravityFieldModifier* self, NiPSysGravityFieldModifier* other);

bool FUN_141c72920(NiPSysGravityFieldModifier* self, NiPSysGravityFieldModifier* other)
{
	return FUN_141c80520(self, other) && other->field50 == self->field50 && other->field54 == self->field54 && other->field58 == self->field58;
}
}   // namespace f4m_141c72920

// @f4 0x141c72a70
namespace f4m_141c72a70 {
using namespace DirectX;

class NiAVObject {
public:
    const NiTransform& GetWorldTransform() const { return m_kWorld; }

    char unknown00[0x30];
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
};

class NiParticleInfo {
public:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned short m_usGeneration;
    unsigned short m_usCode;
    unsigned int unknown1C;
};

class NiPSysData {
public:
    char unknown00[0x14];
    unsigned short m_usActive;         // 0x14, count of live particles
    char unknown16[0x7a];
    NiParticleInfo* m_pkParticleInfo;  // 0x90
};

class NiColorA;

class NiPSysGravityFieldModifier {
public:
    virtual ~NiPSysGravityFieldModifier();
    virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*);

protected:
    void UpdateNoAttenuationNoDist(float fTime, NiPSysData* pkData);

    char unknown08[0x18];
    NiAVObject* m_pkTarget;      // 0x20
    char unknown28[8];
    NiAVObject* m_pkFieldObj;    // 0x30
    float m_fMagnitude;          // 0x38
    float m_fAttenuation;        // 0x3c
    bool m_bUseMaxDistance;      // 0x40
    float m_fMaxDistance;        // 0x44
    float m_fMaxDistanceSqr;     // 0x48
    char unknown4C[4];
    NiPoint3 m_kDirection;       // 0x50
    NiPoint3 m_kUnitDirection;   // 0x5c
};

static_assert(sizeof(NiTransform) == 0x40, "transform size");
static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "world transform");
static_assert(sizeof(NiParticleInfo) == 0x20, "particle size");
static_assert(offsetof(NiPSysData, m_pkParticleInfo) == 0x90, "particle array");

inline XMVECTOR LoadRow(const NiPoint4& arRow) { return _mm_load_ps(arRow.m_pt); }
inline XMVECTOR LoadPoint(const NiPoint3& arPoint) { return _mm_load_ps(&arPoint.x); }

inline void CopyRotation(NiMatrix3& arDest, const NiMatrix3* __restrict apSource)
{
    _mm_store_ps(arDest.m_pEntry[0].m_pt, LoadRow(apSource->m_pEntry[0]));
    _mm_store_ps(arDest.m_pEntry[1].m_pt, LoadRow(apSource->m_pEntry[1]));
    _mm_store_ps(arDest.m_pEntry[2].m_pt, LoadRow(apSource->m_pEntry[2]));
}

// A transform that starts at scale one.
struct Transform : NiTransform {
    Transform() { m_fScale = 1.0f; }
    Transform& operator=(const NiTransform& arOther)
    {
        m_Rotate = arOther.m_Rotate;
        _mm_store_ps(&m_Translate.x, LoadPoint(arOther.m_Translate));
        return *this;
    }
    void Set(const NiTransform& arOther)
    {
        for (int r = 0; r < 3; r++)
        {
            const float* pfSource = arOther.m_Rotate.m_pEntry[r].m_pt;
            float* pfDest = m_Rotate.m_pEntry[r].m_pt;
            pfDest[0] = pfSource[0];
            pfDest[1] = pfSource[1];
            pfDest[2] = pfSource[2];
            pfDest[3] = pfSource[3];
        }
        m_Translate = arOther.m_Translate;
        m_fScale = arOther.m_fScale;
    }
};

// Puts the scale into the fourth lane, beside the translation.
inline XMVECTOR SetW(FXMVECTOR aVector, FXMVECTOR aScale)
{
    XMVECTOR result = _mm_shuffle_ps(aVector, aVector, 0x27);
    result = _mm_move_ss(result, aScale);
    result = _mm_shuffle_ps(result, result, 0x27);
    return result;
}

inline XMVECTOR Rotate(FXMVECTOR aVector, FXMVECTOR aRow0, FXMVECTOR aRow1, FXMVECTOR aRow2)
{
    XMVECTOR x = XMVectorSplatX(aVector);
    XMVECTOR y = XMVectorSplatY(aVector);
    XMVECTOR z = XMVectorSplatZ(aVector);
    x = _mm_mul_ps(x, aRow0);
    y = _mm_mul_ps(y, aRow1);
    z = _mm_mul_ps(z, aRow2);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

// NiTransform::Invert
inline void Invert(const NiTransform& arSource, NiTransform& arDest)
{
    XMVECTOR r0 = LoadRow(arSource.m_Rotate.m_pEntry[0]);
    XMVECTOR r1 = LoadRow(arSource.m_Rotate.m_pEntry[1]);
    XMVECTOR r2 = LoadRow(arSource.m_Rotate.m_pEntry[2]);
    XMVECTOR r3 = g_XMIdentityR3;
    const XMVECTOR translate = LoadPoint(arSource.m_Translate);
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);

    const XMVECTOR scale = XMVectorReciprocal(XMVectorSplatW(translate));
    const XMVECTOR moved = Rotate(XMVectorNegate(translate), r0, r1, r2);
    const XMVECTOR result = SetW(_mm_mul_ps(moved, scale), scale);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, r0);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, r1);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, r2);
    _mm_store_ps(&arDest.m_Translate.x, result);
}

inline XMFLOAT3 RotatePoint(const NiMatrix3& m, const NiPoint3& p)
{
    return XMFLOAT3(m.m_pEntry[0].m_pt[0] * p.x + m.m_pEntry[1].m_pt[0] * p.y + m.m_pEntry[2].m_pt[0] * p.z,
                    m.m_pEntry[0].m_pt[1] * p.x + m.m_pEntry[1].m_pt[1] * p.y + m.m_pEntry[2].m_pt[1] * p.z,
                    m.m_pEntry[0].m_pt[2] * p.x + m.m_pEntry[1].m_pt[2] * p.y + m.m_pEntry[2].m_pt[2] * p.z);
}

// Pulls each particle that has aged since its last update along the field direction, weaker with distance.
// src: PC_PDB_2019 0x141c72a70
bool NiPSysGravityFieldModifier::Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*)
{
    if (m_fMagnitude == 0.0f || pkData->m_usActive == 0 || !m_pkFieldObj)
        return true;

    if (!m_bUseMaxDistance && m_fAttenuation == 0.0f)
    {
        UpdateNoAttenuationNoDist(fTime, pkData);
        return true;
    }

    Transform kGravity;
    const NiTransform* __restrict pkWorld = &m_pkFieldObj->m_kWorld;
    CopyRotation(kGravity.m_Rotate, &pkWorld->m_Rotate);
    const XMVECTOR gravityTranslate = LoadPoint(pkWorld->m_Translate);

    Transform kPSys;
    Transform kInvPSys;
    _mm_store_ps(&kGravity.m_Translate.x, gravityTranslate);
    const NiTransform* __restrict pkTargetWorld = &m_pkTarget->m_kWorld;
    kPSys = *pkTargetWorld;
    Invert(kPSys, kInvPSys);

    Transform kGravityToPSys;
    {
        const NiTransform& kProduct = kInvPSys * kGravity;
        kGravityToPSys.Set(kProduct);
    }
    const float fHalfAttenuation = m_fAttenuation * 0.5f;
    const XMFLOAT3 kDirection = RotatePoint(kGravityToPSys.m_Rotate, m_kUnitDirection);

    for (unsigned short us = 0; us < pkData->m_usActive; us++)
    {
        NiParticleInfo& kInfo = pkData->m_pkParticleInfo[us];
        NiPoint3& kVel = kInfo.m_kVelocity;

        float fDelta = fTime - kInfo.m_fLastUpdate;
        if (fDelta < 0.0f || fDelta == 0.0f)
            continue;

        const NiPoint3& kCenter = kGravityToPSys.m_Translate;
        XMFLOAT3 kOffset(apVerts[us].x, apVerts[us].y, apVerts[us].z);
        kOffset.x -= kCenter.x;
        kOffset.y -= kCenter.y;
        kOffset.z -= kCenter.z;
        const float fDistanceSqr = kOffset.x * kOffset.x + kOffset.y * kOffset.y + kOffset.z * kOffset.z;
        if (m_bUseMaxDistance && fDistanceSqr > m_fMaxDistanceSqr)
            continue;

        float fStrength;
        NiPoint3 kPush;
        if (m_fAttenuation != 0.0f && fDistanceSqr != 0.0f)
        {
            float fFalloff = powf(fDistanceSqr, fHalfAttenuation);
            if (fFalloff < 1.0f)
                fFalloff = 1.0f;
            fStrength = fDelta * m_fMagnitude / fFalloff;
            kPush.y = kDirection.y * fStrength;
            kPush.z = kDirection.z * fStrength;
            kPush.x = kDirection.x * fStrength;
        }
        else
        {
            fStrength = fDelta * m_fMagnitude;
            kPush.y = kDirection.y * fStrength;
            kPush.z = kDirection.z * fStrength;
            kPush.x = kDirection.x * fStrength;
        }

        NiPoint3 kSum;
        kVel.x += kPush.x;
        kSum.y = kVel.y + kPush.y;
        kSum.z = kVel.z + kPush.z;
        kVel.y = kSum.y;
        kVel.z = kSum.z;
    }
    return true;
}
}   // namespace f4m_141c72a70

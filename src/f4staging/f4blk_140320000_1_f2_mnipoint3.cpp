// src/f4staging/f4blk_140320000_1_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <stdint.h>

// @f4 0x1403216b0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403216b0 {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1403216b0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names and layouts of the stand-in types; gaps named by their offset)

class NiCamera;
class NiLight;
class NiNode;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;
class NiTimeController;
class bhkNiCollisionObject;

// src: PDB 1.10.155 (namespace, member with its parameters)
namespace BSRandom
{
    float Float(float aMin, float aMax);
}

// src: PDB 1.10.155 (class, members, the sizes, 0xc and 0x10)
class NiColor
{
public:
    float r;
    float g;
    float b;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

template <class T> class NiTFlags;

class NiUpdateData
{
public:
    NiUpdateData(float aTime, unsigned int aFlags)
    {
        fTime = aTime;
        pCamera = 0;
        Flags = aFlags;
        RenderObjects = 0;
        FadeNodeDepth = 0;
    }

    float fTime;
    uint8_t unknown004[0x4];
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
    uint8_t unknown01c[0x4];
};

// src: PDB 1.10.155 (bases; the size, 0x120; gaps named by their offset)
class NiAVObject
{
public:
    void Update(NiUpdateData& arData);

    uint8_t unknown000[0x30];
    NiTransform m_kLocal;
    uint8_t unknown070[0xb0];
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x170)
class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    uint8_t unknown148[0x8];
    NiBound ModelBound;
    void* m_pvRendererData;
    uint8_t unknown168[0x8];
};

// src: PDB 1.10.155 0x140323120 (GetAnimOffsets, with its parameters)
// src: PDB 1.10.155 0x1403233f0 (SetAnimOffsets, with its parameters)
// src: PDB 1.10.155 (base, members at their offsets, the size, 0x190)
class NiPointLight : public NiLight
{
public:
    void GetAnimOffsets(float& afOffset0, float& afOffset1, float& afOffset2)
    {
        afOffset0 = fAnimOffset[0];
        afOffset1 = fAnimOffset[1];
        afOffset2 = fAnimOffset[2];
    }

    void SetAnimOffsets(float afOffset0, float afOffset1, float afOffset2)
    {
        fAnimOffset[0] = afOffset0;
        fAnimOffset[1] = afOffset1;
        fAnimOffset[2] = afOffset2;
    }

    float m_fAtten0;
    float m_fAtten1;
    float m_fAtten2;
    float fAnimOffset[3];
    uint8_t unknown188[0x8];
};

// src: PDB 1.10.155 (class template, member, the size, 0x8)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (struct, members, the size, 0x38)
struct OBJ_LIGH
{
    int time;
    unsigned int radius;
    unsigned int color;
    unsigned int flags;
    float fFallOffExponent;
    float fFOV;
    float fNearDistance;
    float fFlickerPeriodRecip;
    float fFlickerIntensityAmplitude;
    float fFlickerMovementAmplitude;
    float fAttenConstant;
    float fAttenScalar;
    float fAttenExponent;
    float GodrayNearClipDistance;
};

class TESObjectREFR;

// src: PDB 1.10.155 (class, the members at their offsets, the size, 0x1c0; untouched ranges are gaps named by their offset)
class TESObjectLIGH
{
public:
    void Update(const NiPointer<NiLight>& aspLight, TESObjectREFR* apRequester, float afDeltaTime);

    uint8_t unknown000[0x148];
    OBJ_LIGH data;
    float fFade;
    uint8_t unknown184[0x3c];
};

class TESObjectREFR
{
public:
    float GetFade(float afFade) const;

    uint8_t unknown000[0x110];
};

extern const float DAT_1436e3a70;  // NI_TWO_PI (src: PDB 1.10.155)
extern const float DAT_1436e3a78;  // NI_TWO_PI (src: PDB 1.10.155)

// src: PDB 1.10.155 (the two tables at their offsets from the image base)
struct ImageLayout
{
    uint8_t unknown000[0x5c09030];
    float s_fSinTableA[512];
    float s_fCosTableA[512];
};

extern ImageLayout DAT_140000000;

// src: PC_PDB_2019 0x140323350 (NiSinQ, with its parameter)
inline float NiSinQ(float afRadians)
{
    int32_t iIndex = (int32_t)(512.0f / DAT_1436e3a78 * afRadians) & 0x1ff;
    return DAT_140000000.s_fSinTableA[iIndex];
}

// src: PDB 1.10.155 0x140323310 (NiSinCosQ, with its parameters)
inline void NiSinCosQ(float afRadians, float& arSin, float& arCos)
{
    int32_t iIndex = (int32_t)(512.0f / DAT_1436e3a78 * afRadians) & 0x1ff;
    arSin = DAT_140000000.s_fSinTableA[iIndex];
    arCos = DAT_140000000.s_fCosTableA[iIndex];
}

void TESObjectLIGH::Update(const NiPointer<NiLight>& aspLight, TESObjectREFR* apRequester, float afDeltaTime)
{
    NiPointLight* pPointLight = static_cast<NiPointLight*>(aspLight.m_pObject);
    if (data.flags & 8)
    {
        float fAnimOffset0 = 1.0f;
        float fAnimOffset1 = 0.0f;
        float fAnimOffset2 = 0.0f;
        float fDeltaTime = afDeltaTime * data.fFlickerPeriodRecip;
        if (pPointLight)
            pPointLight->GetAnimOffsets(fAnimOffset0, fAnimOffset1, fAnimOffset2);

        fAnimOffset0 += BSRandom::Float(1.1f, 13.1f) * fDeltaTime;
        fAnimOffset1 += BSRandom::Float(1.2f, 13.2f) * fDeltaTime;
        fAnimOffset2 += BSRandom::Float(1.3f, 19.3f) * fDeltaTime;

        if (fAnimOffset0 > DAT_1436e3a70)
            fAnimOffset0 -= DAT_1436e3a70;
        if (fAnimOffset1 > DAT_1436e3a70)
            fAnimOffset1 -= DAT_1436e3a70;
        if (fAnimOffset2 > DAT_1436e3a70)
            fAnimOffset2 -= DAT_1436e3a70;

        if (pPointLight)
            pPointLight->SetAnimOffsets(fAnimOffset0, fAnimOffset1, fAnimOffset2);

        float fSin0 = NiSinQ(fAnimOffset0 + 1.7f);
        float fSin1 = NiSinQ(fAnimOffset1 + 0.5f);
        float fSin2 = NiSinQ(fAnimOffset2 + 0.3f);

        float fMovementAmplitude = data.fFlickerMovementAmplitude;
        float fMovement = fMovementAmplitude * fSin0 * fSin1 * 0.5f;
        if (!(fMovement + fMovementAmplitude > 0.0f))
            fMovement = 0.0f;

        NiLight* pLight = aspLight.m_pObject;
        NiPoint3 kTranslate(fMovement * fSin0, fMovement * fSin1, fMovement * fSin2); // Q14: holds the flicker movement translation, kept for the bytes (1198 B either way, but without it the translation component stores come out in field order instead of the game's order; the PDB lists no such local)
        pLight->m_kLocal.m_Translate.x = kTranslate.x;
        pLight->m_kLocal.m_Translate.y = kTranslate.y;
        pLight->m_kLocal.m_Translate.z = kTranslate.z;

        NiUpdateData UpdateData(0.0f, 0x200);
        pLight->Update(UpdateData);

        float fIntensity = (NiSinQ((fAnimOffset1 + 0.5f) * 1.3f) + 1.0f) * 0.5f * (NiSinQ((fAnimOffset0 + 1.7f) * 1.1f) + 1.0f) * 0.5f * 0.3333333f +
            NiSinQ((fAnimOffset2 + 0.3f) * 3.0f) * 0.2f;
        if (fIntensity > 1.0f)
            fIntensity = 1.0f;
        float fClampedIntensity = fIntensity < -1.0f ? -1.0f : fIntensity;

        float fAmplitude = data.fFlickerIntensityAmplitude * 0.5f;
        float fFadeValue = fFade;
        if (apRequester)
            fFadeValue = apRequester->GetFade(fFadeValue);

        aspLight->m_fDimmer = (fAmplitude * fClampedIntensity + (1.0f - fAmplitude)) * fFadeValue;
    }
    else if (data.flags & 0x180)
    {
        float fAmplitude = data.fFlickerIntensityAmplitude * 0.5f;
        afDeltaTime *= data.fFlickerPeriodRecip;
        float fAnimOffset0 = 1.0f;
        float fAnimOffset1 = 0.0f;
        float fAnimOffset2 = 0.0f;
        if (pPointLight)
            pPointLight->GetAnimOffsets(fAnimOffset0, fAnimOffset1, fAnimOffset2);

        fAnimOffset0 += afDeltaTime;
        if (fAnimOffset0 > DAT_1436e3a70)
            fAnimOffset0 -= DAT_1436e3a70;

        if (pPointLight)
            pPointLight->SetAnimOffsets(fAnimOffset0, fAnimOffset1, fAnimOffset2);

        float fFadeValue = fFade;
        if (apRequester)
            fFadeValue = apRequester->GetFade(fFadeValue);

        float fSin;
        float fCos;
        NiSinCosQ(fAnimOffset0, fSin, fCos);

        NiLight* pLight = aspLight.m_pObject;
        pLight->m_fDimmer = (fCos * fAmplitude + (1.0f - fAmplitude)) * fFadeValue;

        float fMovementAmplitude = data.fFlickerMovementAmplitude;
        pLight->m_kLocal.m_Translate = NiPoint3(fMovementAmplitude * fCos, fMovementAmplitude * fSin, fSin * fCos * fMovementAmplitude);

        NiUpdateData UpdateData(0.0f, 0);
        pLight->Update(UpdateData);
    }
}
}   // namespace f4m_1403216b0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

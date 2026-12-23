// src/f4staging/f4blk_140640000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x140644bd0
namespace f4m_140644bd0 {
// 0x140644bd0 Atmosphere::Update
// src: PC_PDB_2019 0x140644bd0 (Atmosphere, Sky, BSFogProperty, NiCamera layouts; BSGraphics::State / FogStateType
//      layout; FogStateType::FogStateType 0x140645410 and State::SetFogState 0x1406457a0 bodies as listed)
// src: ext/skyrim_decomp_2026-11-28/reconstruction/skyrim_shared/sky/Atmosphere_40b950.cpp:15 (statement order)
// src: fnv_decomp src/fallout_shared/sky/atmosphere.cpp:283 (Atmosphere::Update twin)

class NiNode;
class BSTriShape;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiColor
{
public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) : r(fR), g(fG), b(fB) {}

    float r;
    float g;
    float b;
};

class NiColorA
{
public:
    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    float r;
    float g;
    float b;
    float a;
};

class NiPoint4
{
public:
    NiPoint4() {}
    const NiPoint4& operator=(const NiPoint4& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        w = kPt.w;
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

class NiObject : public NiRefObject
{
};

class NiObjectNET : public NiObject
{
public:
    unsigned char pad_0010[0x18];
};

class NiProperty : public NiObjectNET
{
};

class NiFogProperty : public NiProperty
{
public:
    uint16_t m_uFlags;
    float m_fDepth;
    NiColor m_kNearColor;
    NiColor m_kFarColor;
};

class BSFogProperty : public NiFogProperty
{
public:
    void SetDistance(float afStart, float afEnd)
    {
        fStartDistance = afStart;
        fEndDistance = afEnd;
    }

    void SetWaterDistance(float afStart, float afEnd)
    {
        fStartWaterDistance = afStart;
        fEndWaterDistance = afEnd;
    }

    float fStartDistance;
    float fEndDistance;
    float fStartWaterDistance;
    float fEndWaterDistance;
    float kPlane[4];
    float fFalloff;
    float fHeight;
    NiColor kWaterColor;
    float fPower;
    float fClamp;
};

class NiAVObject : public NiObjectNET
{
public:
    unsigned char pad_0028[0xF8];
};

class NiCamera : public NiAVObject
{
public:
    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;

    void SetViewFrustum(const NiFrustum& kFrustum);
};

class BSShaderManager
{
public:
    static BSFogProperty* GetFogProperty(int iIndex);
    static void SetFogProperty(int iIndex, BSFogProperty* pkFogProperty);
};

namespace BSGraphics
{
    struct FogStateType
    {
        FogStateType() : Power(0.0f), Clamp(0.0f), HighDensityScale(0.0f), fpadding(0.0f) {}

        NiPoint4 RangeData;
        NiColor NearLowColor;
        float Power;
        NiColor NearHighColor;
        float Clamp;
        NiColor FarLowColor;
        float HighDensityScale;
        NiColor FarHighColor;
        float fpadding;
        NiPoint4 HighLowRangeData;
    };

    class State
    {
    public:
        void SetFogState(const FogStateType& kState) { FogState = kState; }

        unsigned int iCurrentFrame;
        float fOffsetX;
        float fOffsetY;
        unsigned int iCurrentFrameOffset;
        unsigned int iPreviousFrameOffset;
        FogStateType FogState;
    };
}

class SceneGraph
{
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual float VFunc67();

    unsigned char pad_0008[0x138];
    NiCamera* spCamera;
};

class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_SKYDOME = 2,
        SM_FULL = 3
    };

    virtual ~Sky();
    unsigned char pad_0008[0xA0];
    NiColor SkyColor[19];
    unsigned char pad_018C[0x178];
    NiColor WaterFogColor;
    NiColor SunSpecularColor;
    float fWindSpeed;
    float fWindAngle;
    float fWindTurbulence;
    float fFogDistances[8];
    float fFogHeight;
    float fFogPower;
    float fFogClamp;
    float fFogHighDensityScale;
    float fCurrentGameHour;
    float fLastWeatherUpdate;
    float fCurrentWeatherPct;
    float fLastWindDirection;
    float fLastWindDirectionRange;
    SKY_MODE eMode;
};

class SkyObject
{
public:
    virtual ~SkyObject();
    virtual void Update(Sky* apSky, float afSecondsPassed);

    NiPointer<NiNode> spRoot;
};

class Atmosphere : public SkyObject
{
public:
    virtual void Update(Sky* apSky, float afSecondsPassed);

    NiPointer<BSTriShape> spAtmosphere;
    NiPointer<BSFogProperty> spFog;
    NiPointer<NiNode> spSkyQuadNode;
    NiPointer<BSTriShape> spSkyQuad;
    bool bUpdateFogDistance;
};

extern NiColorA DAT_1467329d8[3];   // BSSkyShader::pSkyColor

extern bool DAT_1459db8a0;                  // Atmosphere::bOverrideFogDistance
extern BSGraphics::State DAT_146541ef0;     // BSGraphics::gState
extern SceneGraph* DAT_145aa4358;           // Main::spWorldRoot
extern int DAT_145aa4258;                   // Main::iSceneIsComplex

void Atmosphere::Update(Sky* apSky, float afSecondsPassed)
{
    if (!apSky)
    {
        return;
    }

    if (BSShaderManager::GetFogProperty(0) != spFog)
    {
        BSShaderManager::SetFogProperty(0, spFog);
    }

    SkyObject::Update(apSky, afSecondsPassed);

    if (apSky->eMode == Sky::SM_SKYDOME || apSky->eMode == Sky::SM_FULL)
    {
        if (!spAtmosphere)
        {
            return;
        }

        DAT_1467329d8[0] = NiColorA(apSky->SkyColor[8].r, apSky->SkyColor[8].g, apSky->SkyColor[8].b, 1.0f);
        DAT_1467329d8[1] = NiColorA(apSky->SkyColor[7].r, apSky->SkyColor[7].g, apSky->SkyColor[7].b, 1.0f);
        DAT_1467329d8[2] = NiColorA(apSky->SkyColor[0].r, apSky->SkyColor[0].g, apSky->SkyColor[0].b, 1.0f);
    }

    if (spFog)
    {
        if (apSky->fFogDistances[1] > apSky->fFogDistances[0])
        {
            spFog->m_uFlags |= 1;
        }
        else
        {
            spFog->m_uFlags &= 0xFFFE;
        }

        if (bUpdateFogDistance)
        {
            spFog->SetDistance(apSky->fFogDistances[0], apSky->fFogDistances[1]);
            spFog->fPower = apSky->fFogPower;
            spFog->fClamp = apSky->fFogClamp;
        }

        spFog->m_kNearColor = apSky->SkyColor[1];
        spFog->m_kFarColor = apSky->SkyColor[12];
        spFog->fHeight = apSky->fFogHeight;
        spFog->SetWaterDistance(apSky->fFogDistances[2], apSky->fFogDistances[3]);
        spFog->kWaterColor = apSky->WaterFogColor;

        BSGraphics::FogStateType kFogState;
        if (DAT_1459db8a0)
        {
            kFogState.RangeData.Set(spFog->fStartDistance, spFog->fEndDistance, apSky->fFogDistances[4], apSky->fFogDistances[5]);
            kFogState.HighLowRangeData.Set(apSky->fFogDistances[4], apSky->fFogDistances[5], apSky->fFogDistances[4], apSky->fFogDistances[7]);
        }
        else
        {
            kFogState.RangeData.Set(apSky->fFogDistances[0], apSky->fFogDistances[1], apSky->fFogDistances[4], apSky->fFogDistances[5]);
            kFogState.HighLowRangeData.Set(apSky->fFogDistances[4], apSky->fFogDistances[5], apSky->fFogDistances[6], apSky->fFogDistances[7]);
        }

        kFogState.NearLowColor = apSky->SkyColor[1];
        kFogState.Power = apSky->fFogPower;
        kFogState.NearHighColor = apSky->SkyColor[17];
        kFogState.Clamp = apSky->fFogClamp;
        kFogState.FarLowColor = apSky->SkyColor[12];
        kFogState.HighDensityScale = apSky->fFogHighDensityScale;
        kFogState.FarHighColor = apSky->SkyColor[18];
        DAT_146541ef0.SetFogState(kFogState);
    }

    if (bUpdateFogDistance)
    {
        float fFar = DAT_145aa4358->VFunc67();
        NiCamera* pCamera = DAT_145aa4358->spCamera;
        if (pCamera && DAT_145aa4258 == 0)
        {
            NiFrustum kfrustum = pCamera->m_kViewFrustum;
            if (fFar != kfrustum.m_fFar)
            {
                kfrustum.m_fFar = fFar;
                pCamera->m_fMaxFarNearRatio = fFar / kfrustum.m_fNear;
                pCamera->SetViewFrustum(kfrustum);
            }
        }
    }
}
}   // namespace f4m_140644bd0

// src/f4staging/f4blk_140650000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140650f20
namespace f4m_140650f20 {
// Files the allocations made while it lives under a memory context, and restores the previous one.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

class NiColor
{
public:
    NiColor operator*(float afScale) const
    {
        NiColor kResult;
        kResult.r = r * afScale;
        kResult.g = g * afScale;
        kResult.b = b * afScale;
        return kResult;
    }

    float r;
    float g;
    float b;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiAVObject
{
public:
    // NiAVObject's virtual SetAppCulled, slot 45 of its vftable.
    void SetAppCulled(bool abCulled)
    {
        typedef void (*SetAppCulledFunc)(NiAVObject*, bool);
        (*reinterpret_cast<SetAppCulledFunc**>(this))[45](this, abCulled);
    }

    bool GetAppCulled() const { return (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x108) & 1) != 0; }
};

class NiNode : public NiAVObject
{
};

class BSMultiBoundNode;
class BGSLightingTemplate;
class TESClimate;
class TESWeather;
class TESRegion;
class TESImageSpace;
class Stars;
class Sun;
class Moon;
class Precipitation;
class SkySound;
class Sky;

class Atmosphere
{
public:
    virtual ~Atmosphere();
    virtual void Init(NiNode* apRoot);
    virtual void Update(Sky* apSky, float afSecondsPassed);
};

class Clouds
{
public:
    virtual ~Clouds();
    virtual void Init(NiNode* apRoot);
    virtual void Update(Sky* apSky, float afSecondsPassed);
};

namespace BSGraphics
{
    class Renderer
    {
    public:
        void SetClearColor(float afR, float afG, float afB, float afA);
        void RestorePreviousClearColor();
    };
}

extern BSGraphics::Renderer DAT_1461e0900;   // the renderer
extern SettingT<GameSettingCollection> fSecondsBetweenWindowUpdate;
extern char* DAT_1458d0ab0;
extern bool DAT_1459dba19;
extern char* DAT_145aa4288;

class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE,
        SM_INTERIOR,
        SM_SKYDOME_ONLY,
        SM_FULL
    };

    virtual ~Sky();

    void Update(float afSecondsPassed);
    void UpdateColors();
    void UpdateFog();
    void UpdateWindowReflections(float afSecondsPassed);

    BSMultiBoundNode* spRoot;
    NiNode* spMoonsRoot;
    NiNode* spAuroraRoot;
    void* hAurora3d;
    BGSLightingTemplate* pExtLightingOverride;
    unsigned int hCurrentRoom;
    unsigned int hPreviousRoom;
    float fLightingTransition;
    float fLightingTransitionTimer;
    TESClimate* pCurrentClimate;
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    TESWeather* pDefaultWeather;
    TESWeather* pOverrideWeather;
    TESRegion* pCurrentRegion;
    Atmosphere* pAtmosphere;
    Stars* pStars;
    Sun* pSun;
    Clouds* pClouds;
    Moon* pMasser;
    Moon* pSecunda;
    Precipitation* pPrecip;
    NiColor SkyColor[19];
    NiColor PrevSkyColorA[19];
    NiColor PrevDirAmbColorsA[3][2];
    NiColorA PrevSpecTintFres;
    TESImageSpace* pPrevImageSpace;
    float fPrevFogDistancesA[8];
    float fPrevFogHeight;
    float fPrevFogPower;
    float fPrevFogClamp;
    float fPrevFogHighDensityScale;
    float fLastExtWetness;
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
    void* pSkySoundList;
    float fFlash;
    unsigned __int64 uiFlashTime;
    unsigned int uiLastMoonPhaseUpdate;
    float fWindowReflectionTimer;
};

// src: PC_PDB_2019 0x140650f20
void Sky::UpdateWindowReflections(float afSecondsPassed)
{
    MemoryContextScope kContext(0x5a);

    bool bMoonsCulled = false;
    if (!DAT_1458d0ab0[0xb0])
    {
        if (fWindowReflectionTimer >= fSecondsBetweenWindowUpdate.uValue.f || !DAT_1459dba19)
        {
            fWindowReflectionTimer = 0.0f;
            const SKY_MODE eOldMode = eMode;
            if (DAT_145aa4288 && *reinterpret_cast<void**>(DAT_145aa4288 + 0x58))
            {
                eMode = SM_FULL;
                UpdateColors();
                UpdateFog();
                if (pAtmosphere)
                {
                    pAtmosphere->Update(this, afSecondsPassed);
                }
                if (pClouds)
                {
                    pClouds->Update(this, afSecondsPassed);
                }
                if (spMoonsRoot)
                {
                    bMoonsCulled = spMoonsRoot->GetAppCulled();
                    spMoonsRoot->SetAppCulled(true);
                }
                NiColor kClearColor = SkyColor[8] * 0.5f;
                DAT_1461e0900.SetClearColor(kClearColor.r, kClearColor.g, kClearColor.b, 1.0f);
            }
            if (DAT_145aa4288 && *reinterpret_cast<void**>(DAT_145aa4288 + 0x58))
            {
                eMode = eOldMode;
                Update(0.0f);
                if (spMoonsRoot)
                {
                    spMoonsRoot->SetAppCulled(bMoonsCulled);
                }
                DAT_1461e0900.RestorePreviousClearColor();
            }
        }
        else
        {
            fWindowReflectionTimer += afSecondsPassed;
        }
    }
}
}   // namespace f4m_140650f20

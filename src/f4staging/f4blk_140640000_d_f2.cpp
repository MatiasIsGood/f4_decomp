// src/f4staging/f4blk_140640000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"

// @f4 0x14064d320
namespace f4m_14064d320 {
class Sky;
class NiNode;
class BSMultiBoundNode;
class NiTexture;
class BSGeometry;
class NiStream;
class NiCloningProcess;
class NiUpdateData;
class NiCullingProcess;
class NiCollisionObject;
class TESObjectCELL;
class TESClimate;
class TESWeather;
class TESRegion;
class TESImageSpace;
class BGSLightingTemplate;
class ImageSpaceModifierInstanceForm;
class Atmosphere;
class Stars;
class Moon;
class SkySound;
struct NiRTTI;

// src: reasoned name from the intrusive scene object pointer layout
template <class T>
class NiPointer {
public:
    T* operator->() const { return object; }
    operator bool() const { return object != nullptr; }

private:
    T* object;
};

// src: RTTI and scene object virtual methods
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual NiAVObject* IsSwitchNode();
    virtual NiAVObject* IsFadeNode();
    virtual NiAVObject* IsMultiBoundNode();
    virtual NiAVObject* IsGeometry();
    virtual NiAVObject* IsTriStrips();
    virtual NiAVObject* IsTriShape();
    virtual NiAVObject* IsSegmentedTriShape();
    virtual NiAVObject* IsSubIndexTriShape();
    virtual NiAVObject* IsDynamicTriShape();
    virtual NiAVObject* IsNiGeometry();
    virtual NiAVObject* IsNiTriBasedGeom();
    virtual NiAVObject* IsNiTriStrips();
    virtual NiAVObject* IsNiTriShape();
    virtual NiAVObject* IsParticlesGeom();
    virtual NiAVObject* IsLinesGeom();
    virtual NiAVObject* IsLight();
    virtual NiAVObject* IsCamera();
    virtual NiAVObject* IsBhkNiCollisionObject();
    virtual NiAVObject* IsBhkBlendCollisionObject();
    virtual NiAVObject* IsBhkAttachmentCollisionObject();
    virtual NiAVObject* IsBhkRigidBody();
    virtual NiAVObject* IsBhkLimitedHingeConstraint();
    virtual NiAVObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiAVObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiAVObject* GetGroup() const;
    virtual void SetGroup(NiAVObject* group);
    virtual void UpdateControllers(NiUpdateData& update);
    virtual void PerformOp(void* operation);
    virtual void AttachProperty(void* property);
    virtual void SetMaterialNeedsUpdate(bool needsUpdate);
    virtual void SetDefaultMaterialNeedsUpdate(bool needsUpdate);
    virtual NiAVObject* GetObjectByName(const void* name);
    virtual void SetAppCulled(bool culled);
};

// src: RTTI
class NiNode : public NiAVObject {};
class BSMultiBoundNode : public NiNode {};

// src: reasoned names for color components
class NiColor {
    float red;
    float green;
    float blue;
};

class NiColorA {
    float red;
    float green;
    float blue;
    float alpha;
};

// src: RTTI and the shared scene roots of sky objects
class SkyObject {
public:
    virtual ~SkyObject();
    virtual void Update(Sky* sky, float deltaTime);

protected:
    NiPointer<NiNode> spRoot;
};

// src: RTTI, with reasoned names for the sun geometry and glare
class Sun : public SkyObject {
public:
    NiPointer<NiAVObject> spSun;
    NiPointer<NiAVObject> spGlare;
};

// src: RTTI, with reasoned names for per-layer cloud geometry and textures
class Clouds : public SkyObject {
public:
    enum { CloudLayerCount = 32 };

    NiPointer<BSGeometry> spCloudGeometry[CloudLayerCount];
    NiPointer<NiTexture> spCloudTextures[CloudLayerCount];
    NiPointer<NiTexture> spTransitionTextures[CloudLayerCount];
    NiPointer<NiTexture> spCloudNormalTextures[CloudLayerCount];
    NiPointer<NiTexture> spTransitionNormalTextures[CloudLayerCount];
    bool bTexturesLoaded;
    bool bTransitionActive;
    bool bReloadTextures;
};

// src: RTTI, with reasoned names for precipitation rendering state
class Precipitation {
    friend class Sky;

    virtual ~Precipitation();
    void Update(float deltaTime);

    NiPointer<BSGeometry> spCurrentPrecipitation;
    NiPointer<BSGeometry> spLastPrecipitation;
    NiPointer<NiTexture> spWetnessEnvMap;
    NiPointer<NiTexture> spRainOcclusionMap;
    NiPointer<NiNode> spRainRoot;
    NiPointer<NiNode> spSnowRoot;
    float occlusionTransform[4][4];
    float occlusionBounds[6];
    float fCurrentPrecipitation;
    float fLastPrecipitation;
    float fWetnessUpdateTime;
    float fWetness;
};

// src: reasoned names for cell state associated with an interior transition
class WorldCellState {
public:
    TESObjectCELL* pGridCenterCell;
    TESObjectCELL* pCurrentExteriorCell;
    TESObjectCELL* pPreviousExteriorCell;
    TESObjectCELL* pQueuedCell;
    TESObjectCELL* pTransitionCell;
    TESObjectCELL* pNorthCell;
    TESObjectCELL* pSouthCell;
    TESObjectCELL* pEastCell;
    TESObjectCELL* pWestCell;
    TESObjectCELL* pNorthwestCell;
    TESObjectCELL* pNortheastCell;
    TESObjectCELL* pInteriorCell;
};

// src: RTTI and the texture cleanup method
class BSLensFlareRenderData {
public:
    void ClearTextures();
};

extern WorldCellState* DAT_145aa4288;
extern BSLensFlareRenderData* DAT_146722bd0;

// src: PC_PDB_2019 0x14064d320
class Sky {
public:
    // src: reasoned names from the mode transitions
    enum SKY_MODE {
        SKY_MODE_NONE,
        SKY_MODE_INTERIOR,
        SKY_MODE_SKYDOME_ONLY,
        SKY_MODE_FULL,
        SKY_MODE_WORLD_MAP
    };

    virtual ~Sky();
    void SetMode(SKY_MODE aeNewMode);
    void ReloadAllTextures();
    void ClearSounds(bool immediate);
    void ActivateWeatherSounds(const TESWeather* weather);
    void UpdateHDRValues();
    void ClearReferenceEffects();

private:
    NiPointer<BSMultiBoundNode> spRoot;
    NiPointer<NiNode> spMoonsRoot;
    NiPointer<NiNode> spAuroraRoot;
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
    BSSimpleList<SkySound*>* pSkySoundList;
    float fFlash;
    uint64_t uiFlashTime;
    unsigned int uiLastMoonPhaseUpdate;
    float fWindowReflectionTimer;
    float fAccelBeginPct;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x14064d320
void Sky::SetMode(SKY_MODE aeNewMode)
{
    if (pPrecip) {
        if (DAT_145aa4288->pInteriorCell && 0.0f == fLastExtWetness) {
            fLastExtWetness = pPrecip->fWetness;
        } else {
            pPrecip->fWetness = fLastExtWetness;
            fLastExtWetness = 0.0f;
        }
    }

    const bool usesSky = aeNewMode == SKY_MODE_SKYDOME_ONLY || aeNewMode == SKY_MODE_FULL;
    if ((eMode == SKY_MODE_NONE || eMode == SKY_MODE_INTERIOR || eMode == SKY_MODE_WORLD_MAP) && usesSky) {
        ReloadAllTextures();
        if (pClouds) {
            pClouds->bReloadTextures = true;
        }
        if (pSun && pSun->spSun) {
            pSun->spSun->SetAppCulled(aeNewMode == SKY_MODE_SKYDOME_ONLY);
        }
    } else if ((eMode == SKY_MODE_SKYDOME_ONLY || eMode == SKY_MODE_FULL || eMode == SKY_MODE_WORLD_MAP) &&
               (aeNewMode == SKY_MODE_NONE || aeNewMode == SKY_MODE_INTERIOR)) {
        eMode = aeNewMode;
        if (pPrecip) {
            pPrecip->Update(0.0f);
        }
        fFlash = 0.0f;
    }

    const unsigned int HideSkyBit = 7; // src: reasoned name from scene culling
    const bool showSky = usesSky && (static_cast<uint8_t>(uiFlags >> HideSkyBit) & 1) == 0;
    if (spRoot) {
        spRoot->SetAppCulled(!showSky);
    }
    if (pSun) {
        pSun->spGlare->SetAppCulled(!showSky);
    }

    if (!showSky && DAT_146722bd0) {
        DAT_146722bd0->ClearTextures();
        DAT_146722bd0 = nullptr;
    }

    ClearSounds(false);
    if (usesSky) {
        ActivateWeatherSounds(pCurrentWeather);
        ActivateWeatherSounds(pLastWeather);
    }

    eMode = aeNewMode;
    UpdateHDRValues();
    if (eMode != SKY_MODE_FULL) {
        ClearReferenceEffects();
    }
}
}   // namespace f4m_14064d320

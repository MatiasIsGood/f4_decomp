#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "Setting.h"

// src: PC_PDB_2019 0x14064da60 (function name, parameters and locals; the Sky layout)

class BSMultiBoundNode;
class BSMultiBoundRoom;
class NiNode;
class NiCamera;
class NiTexture : public NiRefObject
{
};

class PlayerCharacter : public Actor
{
public:
    // Q14: the parent cell read through its inline accessor
    TESObjectCELL* GetParentCell() const { return pParentCell; }
};
extern NiPointer<PlayerCharacter> pPlayer;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;  // BSUntypedPointerHandle<21,5>::hNull

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// the scatter table behind BSTHashMap, as far as the lookup reads it
template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    const Entry* GetEntry(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey), 0);
        if (!pEntries)
            return 0;
        const Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
        // Q14: the found entry kept in a result variable that starts null
        const Entry* pFound = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pFound;
    }


    bool GetAt(const Key& arKey, Value& arValue) const
    {
        const Entry* pEntry = GetEntry(arKey);
        if (pEntry)
        {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    uint64_t unk00;
    unsigned int unk08;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;
};

class Main
{
public:
    BSMultiBoundRoom* GetCameraRootMultiBound();
};
extern Main* DAT_145aa4278;

class Calendar
{
public:
    float FUN_140d1dae0() const;
    unsigned int GetDaysPassed() const;
};
extern Calendar* DAT_1458d0ac0;

struct ImageSpaceBaseData
{
    static void Blend(ImageSpaceBaseData& arResult, const ImageSpaceBaseData& arFrom, const ImageSpaceBaseData& arTo, float afPercent);
};

struct ImageSpaceLUTData
{
    ImageSpaceLUTData()
    {
        for (unsigned int i = 0; i < 4; ++i)
        {
            fLUTWeight[i] = 0.0f;
            pLUTTexture[i] = 0;
        }
    }

    BSFixedString LUTName[4];
    float fLUTWeight[4];
    NiPointer<NiTexture> spLUTTexture[4];
    NiTexture* pLUTTexture[4];
};

class TESImageSpace : public TESForm
{
public:
    ImageSpaceLUTData* GetImageSpaceLUTData(ImageSpaceLUTData* apLUTData);

    ImageSpaceBaseData Data;  // 20
};

class ExtraDataList
{
public:
    TESImageSpace* GetRoomImageSpace() const;
};

class TESObjectCELL : public TESForm
{
public:
    BSTHashMap<BSMultiBoundNode*, RefHandle, BSTDefaultScatterTable>* GetRefMultiboundMap();
    TESImageSpace* FUN_1403b5260();
    const ImageSpaceBaseData& GetImageSpaceBaseData();
    const ImageSpaceLUTData* GetImageSpaceLUTData(ImageSpaceLUTData* apLUTData);

    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    bool UsesSkyLighting() const { return (cCellFlags & 0x100) != 0; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t cCellFlags;  // 40
};

class TES
{
public:
    TESObjectCELL* GetCurrentCell();
};
extern TES* tes;

class ImageSpaceManager
{
public:
    void FUN_1427daa70(const ImageSpaceBaseData* apBaseData);
    void SetLUTData(const ImageSpaceLUTData* apLUTData);
};
extern ImageSpaceManager* DAT_1467220e8;

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

class HandleManager;
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(RefHandle& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                arspSmartPointerOut = 0;
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

class BGSSaveLoadGame
{
public:
    bool GetGlobalFlag(unsigned int auiBit) const { return ((uiGlobalFlags >> auiBit) & 1) != 0; }

    uint8_t unk000[0x360];
    unsigned int uiGlobalFlags;  // 360
};
extern BGSSaveLoadGame* DAT_145a73360;

class NiUpdateData
{
public:
    NiUpdateData(float afTime, unsigned int auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int uiFlags;
    unsigned int uiRenderObjects;
    unsigned int uiFadeNodeDepth;
};

class NiAVObject
{
public:
    void Update(NiUpdateData& arData);
};
class NiNode : public NiAVObject
{
};

struct NiColor
{
    NiColor() {}
    NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}
    NiColor operator*(float afScalar) const
    {
        NiColor kResult;
        kResult.r = r * afScalar;
        kResult.g = g * afScalar;
        kResult.b = b * afScalar;
        return kResult;
    }
    NiColor& operator*=(float afScalar) { r *= afScalar; g *= afScalar; b *= afScalar; return *this; }

    float r;
    float g;
    float b;
};

struct NiColorA
{
    float r;
    float g;
    float b;
    float a;
};

class Sky;

class SkyObject
{
public:
    virtual ~SkyObject();
    virtual NiNode* GetRoot();
    virtual void Update(Sky* apSky, float afDelta);

    NiPointer<NiNode> spRoot;
};

class Atmosphere : public SkyObject {};
class Stars : public SkyObject {};
class Sun : public SkyObject {};
class Clouds : public SkyObject {};

class Moon : public SkyObject
{
    friend class Sky;
protected:
    static bool UpdatePhase(const Sky* apSky);
public:
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8, unkc0, unkc8;
    int iUpdateMoonTexture;  // d0
};

class Precipitation
{
    friend class Sky;
private:
    void Update(float afDelta);
};

class TESClimate;
class TESWeather;
class TESRegion;
class BGSLightingTemplate;

extern SettingT<GameSettingCollection> fLightingTransitionDuration;
extern SettingT<GameSettingCollection> fWeatherFlashDuration;
extern float DAT_145b5b6d0;
extern unsigned __int64 DAT_145b5b6d8;
extern float DAT_1458d08b4;
extern bool DAT_146723bae;
extern NiColor DAT_146722010;
extern ImageSpaceBaseData DAT_1459d96b0;
extern ImageSpaceLUTData DAT_1459d9710;

class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_SKYDOME_ONLY = 2,
        SM_FULL = 3
    };

    virtual ~Sky();

    void Update(float afSecondsPassed);
    void UpdateInterior(float afSecondsPassed);
    void HandleClimateChange();
    void UpdateWeather();
    void UpdateColors();
    void UpdateFog();
    void UpdateWind();
    void UpdateSound();
    void UpdateAurora();
    void UpdateEffects();

    NiPointer<BSMultiBoundNode> spRoot;  // 08
    NiPointer<NiNode> spMoonsRoot;  // 10
    NiPointer<NiNode> spAuroraRoot;  // 18
    uint64_t hAurora3d;  // 20
    BGSLightingTemplate* pExtLightingOverride;  // 28
    RefHandle hCurrentRoom;  // 30
    RefHandle hPreviousRoom;  // 34
    float fLightingTransition;  // 38
    float fLightingTransitionTimer;  // 3c
    TESClimate* pCurrentClimate;  // 40
    TESWeather* pCurrentWeather;  // 48
    TESWeather* pLastWeather;  // 50
    TESWeather* pDefaultWeather;  // 58
    TESWeather* pOverrideWeather;  // 60
    TESRegion* pCurrentRegion;  // 68
    Atmosphere* pAtmosphere;  // 70
    Stars* pStars;  // 78
    Sun* pSun;  // 80
    Clouds* pClouds;  // 88
    Moon* pMasser;  // 90
    Moon* pSecunda;  // 98
    Precipitation* pPrecip;  // a0
    NiColor SkyColor[19];  // a8
    NiColor PrevSkyColorA[19];  // 18c
    NiColor PrevDirAmbColorsA[3][2];  // 270
    NiColorA PrevSpecTintFres;  // 2b8
    TESImageSpace* pPrevImageSpace;  // 2c8
    float fPrevFogDistancesA[8];  // 2d0
    float fPrevFogHeight;  // 2f0
    float fPrevFogPower;  // 2f4
    float fPrevFogClamp;  // 2f8
    float fPrevFogHighDensityScale;  // 2fc
    float fLastExtWetness;  // 300
    NiColor WaterFogColor;  // 304
    NiColor SunSpecularColor;  // 310
    float fWindSpeed;  // 31c
    float fWindAngle;  // 320
    float fWindTurbulence;  // 324
    float fFogDistances[8];  // 328
    float fFogHeight;  // 348
    float fFogPower;  // 34c
    float fFogClamp;  // 350
    float fFogHighDensityScale;  // 354
    float fCurrentGameHour;  // 358
    float fLastWeatherUpdate;  // 35c
    float fCurrentWeatherPct;  // 360
    float fLastWindDirection;  // 364
    float fLastWindDirectionRange;  // 368
    SKY_MODE eMode;  // 36c
    BSSimpleList<void*>* pSkySoundList;  // 370
    float fFlash;  // 378
    unsigned __int64 uiFlashTime;  // 380
    unsigned int uiLastMoonPhaseUpdate;  // 388
    float fWindowReflectionTimer;  // 38c
    float fAccelBeginPct;  // 390
    unsigned int uiFlags;  // 394
};

// Q14: the thread's memory context held for the length of a scope
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// src: PC_PDB_2019 0x14064da60
void Sky::Update(float afSecondsPassed)
{
    MemoryContextScope kContext(90);
    if (!pPlayer->pParentCell)
        return;
    {
        fCurrentGameHour = DAT_1458d0ac0->FUN_140d1dae0();
        RefHandle hroom;
        hroom.iBits = DAT_1438cce04.iBits;
        BSMultiBoundRoom* pRoom = DAT_145aa4278->GetCameraRootMultiBound();
        if (pRoom && pPlayer->GetParentCell() && pPlayer->GetParentCell()->GetRefMultiboundMap())
            pPlayer->GetParentCell()->GetRefMultiboundMap()->GetAt(reinterpret_cast<BSMultiBoundNode*>(pRoom), hroom);

        bool bResetLUT = false;

        if (uiFlags & 2)
        {
            // Q14: the current room handle written through a reference bound in this block
            RefHandle& rhCurrentRoom = hCurrentRoom;
            hPreviousRoom.iBits = DAT_1438cce04.iBits;
            rhCurrentRoom = hroom;
            fLightingTransition = 0.0f;
            fLightingTransitionTimer = 0.0f;
        }
        else if (uiFlags & 0x100)
        {
            // Q14: the current room handle written through a reference bound in this block
            RefHandle& rhCurrentRoom = hCurrentRoom;
            hPreviousRoom = hroom;
            rhCurrentRoom = hroom;
            fLightingTransitionTimer = 0.0f;
            DAT_146723bae = true;
            uiFlags &= ~0x100u;
            bResetLUT = true;
        }
        else
        {
            // Q14: the current room handle written through a reference bound in this block
            RefHandle& rhCurrentRoom = hCurrentRoom;
            if (!(hroom == rhCurrentRoom) && fLightingTransition == 0.0f)
            {
                hPreviousRoom = rhCurrentRoom;
                rhCurrentRoom = hroom;
                fLightingTransition = 1e-05f;
            }
            if (fLightingTransition > 0.0f)
            {
                fLightingTransitionTimer += DAT_145b5b6d0;
                float fPercent = fLightingTransitionTimer / fLightingTransitionDuration.Float();
                if (fPercent < 0.0f)
                    fPercent = 0.0f;
                else if (fPercent > 1.0f)
                    fPercent = 1.0f;
                fLightingTransition = (3.0f - 2.0f * fPercent) * (fPercent * fPercent);
                if (fLightingTransition >= 1.0f)
                {
                    uiFlags &= ~0x800000u;
                    hPreviousRoom.iBits = DAT_1438cce04.iBits;
                    fLightingTransition = 0.0f;
                    fLightingTransitionTimer = 0.0f;
                }
            }
        }

        NiPointer<TESObjectREFR> spcurroom;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hCurrentRoom, spcurroom);
        TESImageSpace* pCurrentImageSpace;
        if (spcurroom)
            pCurrentImageSpace = spcurroom->spExtraList.pPtr->GetRoomImageSpace();
        else if (tes->GetCurrentCell())
            pCurrentImageSpace = tes->GetCurrentCell()->FUN_1403b5260();
        else
            pCurrentImageSpace = 0;

        NiPointer<TESObjectREFR> spprevroom;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hPreviousRoom, spprevroom);
        TESImageSpace* pPreviousImageSpace;
        if (spprevroom)
            pPreviousImageSpace = spprevroom->spExtraList.pPtr->GetRoomImageSpace();
        else
            pPreviousImageSpace = pPrevImageSpace;

        // Q14: a flag that skips the blend after the cell's own LUT is set
        bool bBlend = true;
        if (tes->GetCurrentCell() && tes->GetCurrentCell()->IsInterior() && tes->GetCurrentCell()->UsesSkyLighting() &&
            (!spcurroom || !spcurroom->spExtraList.pPtr->GetRoomImageSpace()))
        {
            pPreviousImageSpace = 0;
            pCurrentImageSpace = 0;
        }
        else if (!pPreviousImageSpace && !pCurrentImageSpace && !bResetLUT)
        {
            ImageSpaceLUTData kLUTData;
            DAT_1467220e8->SetLUTData(tes->GetCurrentCell()->GetImageSpaceLUTData(&kLUTData));
            bBlend = false;
        }

        if (bBlend)
        {
            const ImageSpaceBaseData* pPreviousBaseData = pPreviousImageSpace ? &pPreviousImageSpace->Data : &tes->GetCurrentCell()->GetImageSpaceBaseData();
            const ImageSpaceBaseData* pCurrentBaseData = pCurrentImageSpace ? &pCurrentImageSpace->Data : &tes->GetCurrentCell()->GetImageSpaceBaseData();
            ImageSpaceLUTData previsld;
            ImageSpaceLUTData curisld;
            const ImageSpaceLUTData* pPreviousLUTData = pPreviousImageSpace ? pPreviousImageSpace->GetImageSpaceLUTData(&previsld) : tes->GetCurrentCell()->GetImageSpaceLUTData(&previsld);
            const ImageSpaceLUTData* pCurrentLUTData = pCurrentImageSpace ? pCurrentImageSpace->GetImageSpaceLUTData(&curisld) : tes->GetCurrentCell()->GetImageSpaceLUTData(&curisld);
            if (fLightingTransition > 0.0f)
            {
                ImageSpaceBaseData::Blend(DAT_1459d96b0, *pPreviousBaseData, *pCurrentBaseData, fLightingTransition);
                DAT_1467220e8->FUN_1427daa70(&DAT_1459d96b0);
                DAT_1459d9710.LUTName[0] = pPreviousLUTData->LUTName[0];
                DAT_1459d9710.LUTName[1] = pCurrentLUTData->LUTName[0];
                DAT_1459d9710.fLUTWeight[0] = fLightingTransition;
                DAT_1459d9710.fLUTWeight[1] = 1.0f - fLightingTransition;
                DAT_1459d9710.fLUTWeight[2] = 0.0f;
                DAT_1459d9710.fLUTWeight[3] = 0.0f;
                // Q14: the LUT is set in each branch
                DAT_1467220e8->SetLUTData(&DAT_1459d9710);
            }
            else
            {
                DAT_1467220e8->FUN_1427daa70(pCurrentBaseData);
                DAT_1467220e8->SetLUTData(pCurrentLUTData);
            }
        }

        if (eMode == SM_INTERIOR && !DAT_145a73360->GetGlobalFlag(1))
        {
            UpdateInterior(afSecondsPassed);
        }
        else
        {
            HandleClimateChange();
            UpdateWeather();
            UpdateColors();
            UpdateFog();
            UpdateWind();
            UpdateSound();
            UpdateAurora();
            if (pAtmosphere)
                pAtmosphere->Update(this, afSecondsPassed);
            if (pStars)
                pStars->Update(this, afSecondsPassed);
            if (pClouds)
                pClouds->Update(this, afSecondsPassed);
            if (pSun)
                pSun->Update(this, afSecondsPassed);
            if (spAuroraRoot)
            {
                NiUpdateData kupdata(DAT_1458d08b4, 1);
                spAuroraRoot->Update(kupdata);
            }
            UpdateEffects();
            // Q14: both conditions read into flags and combined without short-circuit
            const bool bNewDay = (uiFlags & 0x20) && uiLastMoonPhaseUpdate < DAT_1458d0ac0->GetDaysPassed();
            const bool bLoading = DAT_145a73360->GetGlobalFlag(1);
            if (bNewDay | bLoading)
            {
                bool bPhaseChanged = Moon::UpdatePhase(this);
                if (pMasser && bPhaseChanged && !pMasser->iUpdateMoonTexture)
                    pMasser->iUpdateMoonTexture = DAT_145a73360->GetGlobalFlag(1) ? 2 : 1;
                if (pSecunda && bPhaseChanged && !pSecunda->iUpdateMoonTexture)
                    pSecunda->iUpdateMoonTexture = DAT_145a73360->GetGlobalFlag(1) ? 2 : 1;
                uiLastMoonPhaseUpdate = DAT_1458d0ac0->GetDaysPassed();
            }
            if (pMasser)
                pMasser->Update(this, afSecondsPassed);
            if (pSecunda)
                pSecunda->Update(this, afSecondsPassed);
            if (pPrecip)
                pPrecip->Update(afSecondsPassed);
            if (fFlash > 0.0f)
                fFlash = 1.0f - static_cast<float>(DAT_145b5b6d8 - uiFlashTime) / (fWeatherFlashDuration.Float() * 1000.0f);
            if (fFlash < 0.0f)
                fFlash = 0.0f;
            // Q14: the sky light colour scaled in a copy, then stored
            NiColor kSkyLight = SkyColor[12];
            kSkyLight *= 0.83333f;
            DAT_146722010 = kSkyLight;
            uiFlags &= ~0x100003u;
        }
    }
}

















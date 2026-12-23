// src/f4staging/f4blk_140640000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include <string.h>
#include <new>

// @f4 0x14064c030
namespace f4m_14064c030 {
class Atmosphere;
class BGSLightingTemplate;
class BGSShaderParticleGeometryData;
class BSGeometry;
class BSMultiBoundNode;
class Moon;
class NiNode;
class ScrapHeap;
class SkySound;
class Stars;
class Sun;
class TESClimate;
class TESImageSpace;
class TESObjectREFR;
class TESRegion;

template <class T>
class NiPointer
{
public:
    T* pObject;
};

class NiColor
{
public:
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

// Sets the thread's memory context (declared in Setting.h) for its scope and puts the earlier one back.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

__forceinline void* AllocateInContext(uint32_t auiSize, uint32_t auiContext)
{
    MemoryContextScope context(auiContext);
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

inline void FreeMemory(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// A heap block that holds save data. It has no destructor of its own: its owner frees it.
struct BGSSaveLoadBuffer
{
    BGSSaveLoadBuffer() : pBuffer(0) {}

    __forceinline void Free()
    {
        FreeMemory(pBuffer);
        pBuffer = 0;
    }

    char* pBuffer;
};

// The same for the scrap heap; only its layout matters here (BGSLoadGameBuffer::CopyBuffer fills it).
struct BGSSaveLoadScrapBuffer
{
    char* pBuffer;
    ScrapHeap* pHeap;
    uint32_t uiSize;
};

class BGSSaveGameBuffer
{
public:
    BGSSaveGameBuffer();
    virtual ~BGSSaveGameBuffer();

    BGSSaveLoadBuffer Buffer;  // 0x08
    uint32_t uiBufferSize;     // 0x10
    uint32_t uiBufferPosition; // 0x14, the number of bytes written so far
};

class BGSLoadGameBuffer
{
public:
    BGSLoadGameBuffer();
    virtual ~BGSLoadGameBuffer();

    void CopyBuffer(const char* apBuffer, uint32_t auiSize);

    BGSSaveLoadScrapBuffer Buffer; // 0x08
    uint32_t uiBufferSize;         // 0x20
    uint32_t uiBufferPosition;     // 0x24
};

// A load buffer over a copy of saved bytes; the game gives it a vtable of its own.
class TempLoadGameBuffer : public BGSLoadGameBuffer
{
};

class TESWeather : public TESForm
{
public:
    uint8_t unk020[0xfb8 - 0x20];
    BGSShaderParticleGeometryData* pPrecipitationData; // 0xfb8
};

class Clouds
{
public:
    void SetBaseTexturesFromWeather(const TESWeather& arWeather);
};

class Sky;

// The names of the three floats follow the modding community's layout of this class.
class Precipitation
{
    friend class Sky;

private:
    static void CreatePrecip(NiPointer<BSGeometry>& arspPrecip, const BGSShaderParticleGeometryData& arData,
                             float& arfCubeSize, float& arfParticleDensity);

public:
    uint8_t unk00[0x80];
    NiPointer<BSGeometry> spCurrentPrecip; // 0x80
    NiPointer<BSGeometry> spLastPrecip;    // 0x88
    float fLastCubeSize;                   // 0x90
    float fCurrentParticleDensity;         // 0x94
    float fLastParticleDensity;            // 0x98
};

// PC_PDB_2019 layout, as far as uiFlags (the class is 0x480 bytes).
class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE = 0
    };

    // The enumerator names are reasoned from what each operation does.
    enum WeatherStateOperation
    {
        WSO_SAVE = 0,
        WSO_LOAD = 1,
        WSO_CLEAR = 2
    };

    enum
    {
        // Bit 22 of uiFlags; its meaning is not known. A weather-state load keeps it across
        // UpdateSkyStaticReferences.
        SKY_FLAG_BIT22 = 0x400000
    };

    virtual ~Sky();

    void SaveGame(BGSSaveGameBuffer* apBuffer);
    void LoadGame(BGSLoadGameBuffer* apBuffer);
    void UpdateSkyStaticReferences();
    void SetMode(SKY_MODE aeMode);

protected:
    void PerformWeatherStateOp(WeatherStateOperation aeOperation);

public:
    NiPointer<BSMultiBoundNode> spRoot;                                         // 0x008
    NiPointer<NiNode> spMoonsRoot;                                              // 0x010
    NiPointer<NiNode> spAuroraRoot;                                             // 0x018
    void* hAurora3d;                                                            // 0x020, a model resource handle
    BGSLightingTemplate* pExtLightingOverride;                                  // 0x028
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentRoom;  // 0x030
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPreviousRoom; // 0x034
    float fLightingTransition;                                                  // 0x038
    float fLightingTransitionTimer;                                             // 0x03c
    TESClimate* pCurrentClimate;                                                // 0x040
    TESWeather* pCurrentWeather;                                                // 0x048
    TESWeather* pLastWeather;                                                   // 0x050
    TESWeather* pDefaultWeather;                                                // 0x058
    TESWeather* pOverrideWeather;                                               // 0x060
    TESRegion* pCurrentRegion;                                                  // 0x068
    Atmosphere* pAtmosphere;                                                    // 0x070
    Stars* pStars;                                                              // 0x078
    Sun* pSun;                                                                  // 0x080
    Clouds* pClouds;                                                            // 0x088
    Moon* pMasser;                                                              // 0x090
    Moon* pSecunda;                                                             // 0x098
    Precipitation* pPrecip;                                                     // 0x0a0
    NiColor SkyColor[19];                                                       // 0x0a8
    NiColor PrevSkyColorA[19];                                                  // 0x18c
    NiColor PrevDirAmbColorsA[3][2];                                            // 0x270
    NiColorA PrevSpecTintFres;                                                  // 0x2b8
    TESImageSpace* pPrevImageSpace;                                             // 0x2c8
    float fPrevFogDistancesA[8];                                                // 0x2d0
    float fPrevFogHeight;                                                       // 0x2f0
    float fPrevFogPower;                                                        // 0x2f4
    float fPrevFogClamp;                                                        // 0x2f8
    float fPrevFogHighDensityScale;                                             // 0x2fc
    float fLastExtWetness;                                                      // 0x300
    NiColor WaterFogColor;                                                      // 0x304
    NiColor SunSpecularColor;                                                   // 0x310
    float fWindSpeed;                                                           // 0x31c
    float fWindAngle;                                                           // 0x320
    float fWindTurbulence;                                                      // 0x324
    float fFogDistances[8];                                                     // 0x328
    float fFogHeight;                                                           // 0x348
    float fFogPower;                                                            // 0x34c
    float fFogClamp;                                                            // 0x350
    float fFogHighDensityScale;                                                 // 0x354
    float fCurrentGameHour;                                                     // 0x358
    float fLastWeatherUpdate;                                                   // 0x35c
    float fCurrentWeatherPct;                                                   // 0x360
    float fLastWindDirection;                                                   // 0x364
    float fLastWindDirectionRange;                                              // 0x368
    SKY_MODE eMode;                                                             // 0x36c
    BSSimpleList<SkySound*>* pSkySoundList;                                     // 0x370
    float fFlash;                                                               // 0x378
    uint64_t uiFlashTime;                                                       // 0x380
    uint32_t uiLastMoonPhaseUpdate;                                             // 0x388
    float fWindowReflectionTimer;                                               // 0x38c
    float fAccelBeginPct;                                                       // 0x390
    uint32_t uiFlags;                                                           // 0x394
};

// The function's three local statics. The published symbols do not name them, so they are declared here under their
// addresses: `static BGSSaveLoadBuffer holdBuffer` (the weather state kept between a save and a load), the guard of its
// constructor, and `static unsigned int uibufferSize` (the size of that state).
extern BGSSaveLoadBuffer DAT_1459dba20;
extern uint32_t DAT_1459dba28;
extern uint32_t DAT_1459dba2c;

// The cube size the current precipitation is created with.
extern float DAT_1459db924;

// Saves the sky's weather state into a held buffer, loads it back from there, or drops it.
// src: PC_PDB_2019 0x14064c030
void Sky::PerformWeatherStateOp(WeatherStateOperation aeOperation)
{
    // static BGSSaveLoadBuffer holdBuffer;
    if (!(DAT_1459dba28 & 1))
    {
        DAT_1459dba28 |= 1;
        new (&DAT_1459dba20) BGSSaveLoadBuffer();
    }

    switch (aeOperation)
    {
    case WSO_SAVE:
    {
        BGSSaveGameBuffer tempSaveBuffer;
        SaveGame(&tempSaveBuffer);
        BGSSaveLoadBuffer saved = tempSaveBuffer.Buffer;
        DAT_1459dba20.Free();
        uint32_t uiSize = tempSaveBuffer.uiBufferPosition;
        DAT_1459dba2c = uiSize;
        DAT_1459dba20.pBuffer = static_cast<char*>(AllocateInContext(uiSize, 0x58));
        memcpy_s(DAT_1459dba20.pBuffer, uiSize, saved.pBuffer, uiSize);
        break;
    }
    case WSO_LOAD:
    {
        char* pHeld = DAT_1459dba20.pBuffer;
        if (pHeld && DAT_1459dba2c)
        {
            // Loading sets the mode directly; it is put back so that SetMode sees the change.
            SKY_MODE eOldMode = eMode;
            TempLoadGameBuffer tempLoadBuffer;
            tempLoadBuffer.CopyBuffer(pHeld, DAT_1459dba2c);
            LoadGame(&tempLoadBuffer);
            DAT_1459dba20.Free();
            // Q14: with real local statics the game clears the size after it reads the weather; these globals need
            // the read written first.
            TESWeather* pWeather = pLastWeather;
            DAT_1459dba2c = 0;
            if (pWeather && pClouds)
            {
                pClouds->SetBaseTexturesFromWeather(*pWeather);
            }
            if (pPrecip)
            {
                if (pCurrentWeather && pCurrentWeather->pPrecipitationData)
                {
                    Precipitation::CreatePrecip(pPrecip->spCurrentPrecip, *pCurrentWeather->pPrecipitationData,
                                                DAT_1459db924, pPrecip->fCurrentParticleDensity);
                }
                if (pLastWeather && pLastWeather->pPrecipitationData)
                {
                    Precipitation::CreatePrecip(pPrecip->spLastPrecip, *pLastWeather->pPrecipitationData,
                                                pPrecip->fLastCubeSize, pPrecip->fLastParticleDensity);
                }
            }
            bool bFlagWasSet = (uiFlags >> 22) & 1;
            uiFlags &= ~SKY_FLAG_BIT22;
            UpdateSkyStaticReferences();
            if (bFlagWasSet)
            {
                uiFlags |= SKY_FLAG_BIT22;
            }
            else
            {
                uiFlags &= ~SKY_FLAG_BIT22;
            }
            SKY_MODE eLoadedMode = eMode;
            eMode = eOldMode;
            SetMode(eLoadedMode);
        }
        break;
    }
    case WSO_CLEAR:
        DAT_1459dba20.Free();
        DAT_1459dba2c = 0;
        break;
    }
}
}   // namespace f4m_14064c030

// src/f4staging/f4blk_140640000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include <math.h>

// @f4 0x14064c340
namespace f4m_14064c340 {
class SkyRefObject {
public:
  virtual ~SkyRefObject();
  virtual void DeleteThis();
  long count;
  long release() {
    long remaining = _InterlockedDecrement(&count);
    if (!remaining)
      DeleteThis();
    return remaining;
  }
};
struct SkyRef {
  SkyRefObject *object;
  SkyRef() : object(0) {}
  void reset() throw() {
    SkyRefObject *p = object;
    if (p) {
      object = 0;
      p->release();
    }
  }
};
struct SkyColor {
  float red, green, blue;
  SkyColor() : red(0), green(0), blue(0) {}
};
struct SkyColorA {
  float r, g, b, a;
  SkyColorA() : r(0), g(0), b(0), a(0) {}
};
struct RoomHandle {
  RoomHandle &operator=(unsigned id) {
    value = id;
    return *this;
  }
  unsigned value;
  RoomHandle() : value(0) {}
};
class ReferenceEffectController {
public:
  virtual ~ReferenceEffectController();
};
class SkyEffectController : public ReferenceEffectController {
public:
  virtual ~SkyEffectController();
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct SkyArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
  SkyArray() throw() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&elements);
  }
};
struct SkySoundList {
  void *sound;
  SkySoundList *next;
  SkySoundList() : sound(0), next(0) {}
};
struct SkyMemoryManager;
extern SkyMemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00, DAT_1438cce04;
extern SkyColor DAT_143848c20;
extern float DAT_143718e40, DAT_143718e88, DAT_143718ea0, DAT_143718eb8,
    DAT_143718ed0;
extern void FUN_141b0f450(SkyMemoryManager *, unsigned *) throw();
extern void *FUN_141b0efd0(SkyMemoryManager *, size_t, unsigned, bool) throw();

class Sky {
public:
  virtual ~Sky();
  SkyRef root, moonsRoot, auroraRoot;
  struct ModelHandle {
    void *entry;
    ModelHandle() : entry(0) {}
  } aurora3d;
  void *exteriorLighting;
  RoomHandle currentRoom, previousRoom;
  float lightingTransition, lightingTimer;
  void *climate, *weather, *lastWeather, *defaultWeather, *overrideWeather,
      *region;
  void *atmosphere, *stars, *sun, *clouds, *masser, *secunda, *precipitation;
  SkyColor colors[19], previousColors[19], previousAmbient[3][2];
  SkyColorA previousSpecular;
  void *previousImageSpace;
  float previousFogDistances[8], previousFogHeight, previousFogPower,
      previousFogClamp;
  float previousFogDensity, lastWetness;
  SkyColor waterFog, sunSpecular;
  float windSpeed, windAngle, windTurbulence, fogDistances[8], fogHeight,
      fogPower, fogClamp, fogDensity;
  float gameHour, lastWeatherUpdate, weatherPct, windDirection,
      windDirectionRange;
  unsigned mode;
  SkySoundList *sounds;
  float flash;
  unsigned __int64 flashTime;
  unsigned moonUpdate;
  float reflectionTimer, accelBegin;
  unsigned flags;
  void *currentMod, *currentMod2, *lastMod, *lastMod2;
  SkyColor ambient[3][2], specular;
  float fresnel, auroraInStart, auroraIn, auroraOutStart, auroraOut;
  SkyRef currentEffect, lastEffect;
  SkyEffectController effects;
  SkyArray cloudTextures, mapCloudTextures, staticReferences;
  Sky();
};

// src: RTTI Sky and the public weather, light and effect member layout.
Sky::Sky() {
  atmosphere = 0;
  stars = 0;
  clouds = 0;
  sun = 0;
  masser = 0;
  secunda = 0;
  precipitation = 0;
  exteriorLighting = 0;
  currentRoom = DAT_1438cce04;
  previousRoom = DAT_1438cce04;
  lightingTransition = 0;
  lightingTimer = 0;
  root.reset();
  moonsRoot.reset();
  auroraRoot.reset();
  gameHour = 10.0f;
  lastWeatherUpdate = 0;
  mode = 4;
  climate = 0;
  overrideWeather = 0;
  defaultWeather = 0;
  lastWeather = 0;
  weather = 0;
  region = 0;
  windDirection = 0;
  windDirectionRange = 0;
  currentMod = 0;
  lastMod = 0;
  currentMod2 = 0;
  lastMod2 = 0;
  for (unsigned i = 0; i < 19; ++i)
    colors[i] = DAT_143848c20;
  previousImageSpace = 0;
  sunSpecular = DAT_143848c20;
  windSpeed = 0;
  windAngle = 1;
  windTurbulence = 0.2f;
  weatherPct = 1;
  accelBegin = 0;
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  void *storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(SkySoundList), 0, false);
  sounds = storage ? new (storage) SkySoundList : 0;
  flash = 0;
  moonUpdate = 0;
  reflectionTimer = DAT_143718e40;
  flags = 0x20;
  auroraInStart = DAT_143718e88;
  auroraIn = DAT_143718ea0;
  auroraOutStart = DAT_143718eb8;
  auroraOut = DAT_143718ed0;
}
}   // namespace f4m_14064c340

// @f4 0x14064c980
namespace f4m_14064c980 {
struct FUN_14064c980_Object;
void FUN_140648fd0(FUN_14064c980_Object* object);

// Reasoned: hands on the object at 0xa0 when there is one.
struct FUN_14064c980_Owner
{
    void FUN_14064c980();

    uint8_t               unk00[0xa0];
    FUN_14064c980_Object* object; // 0xa0
};

void FUN_14064c980_Owner::FUN_14064c980()
{
    if (object)
        FUN_140648fd0(object);
}
}   // namespace f4m_14064c980

// @f4 0x14064c9a0
namespace f4m_14064c9a0 {
struct FUN_14064c9a0_Object;
uint32_t FUN_140644a20(FUN_14064c9a0_Object* object);

// Reasoned: FUN_140644a20 of the object at 0x70, or 0.
struct FUN_14064c9a0_Owner
{
    uint32_t FUN_14064c9a0() const;

    uint8_t         unk00[0x70];
    FUN_14064c9a0_Object* object; // 0x70
};

uint32_t FUN_14064c9a0_Owner::FUN_14064c9a0() const
{
    return object ? FUN_140644a20(object) : 0;
}
}   // namespace f4m_14064c9a0

// @f4 0x14064c9c0
namespace f4m_14064c9c0 {
extern SettingT<INISettingCollection> fWindLowestFrequency;
extern SettingT<INISettingCollection> fWindHighestFrequency;
extern SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier;
extern SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier;

class Atmosphere;
class BGSLightingTemplate;
class Clouds;
class Moon;
class Precipitation;
class Stars;
class Sun;
class TESClimate;
class TESImageSpace;
class TESRegion;
class TESWeather;

class WindUpdateData {
public:
    float fWindDirectionX;  // +0x0
    float fWindDirectionY;  // +0x4
    float fWindMinSpeed;    // +0x8
    float fWindMaxSpeed;    // +0xc
    float fWindFrequency;   // +0x10
};

class Sky {
public:
    virtual ~Sky();

    void GetWindUpdateData(WindUpdateData& arUpdateData) const;

    void* spRoot;          // +0x8
    void* spMoonsRoot;                     // +0x10
    void* spAuroraRoot;                    // +0x18
    void* hAurora3d;                       // +0x20
    BGSLightingTemplate* pExtLightingOverride;  // +0x28
    uint32_t hCurrentRoom;                 // +0x30
    uint32_t hPreviousRoom;                // +0x34
    float fLightingTransition;             // +0x38
    float fLightingTransitionTimer;        // +0x3c
    TESClimate* pCurrentClimate;           // +0x40
    TESWeather* pCurrentWeather;           // +0x48
    TESWeather* pLastWeather;              // +0x50
    TESWeather* pDefaultWeather;           // +0x58
    TESWeather* pOverrideWeather;          // +0x60
    TESRegion* pCurrentRegion;             // +0x68
    Atmosphere* pAtmosphere;               // +0x70
    Stars* pStars;                         // +0x78
    Sun* pSun;                             // +0x80
    Clouds* pClouds;                       // +0x88
    Moon* pMasser;                         // +0x90
    Moon* pSecunda;                        // +0x98
    Precipitation* pPrecip;                // +0xa0
    float SkyColor[19][3];                 // +0xa8  NiColor[19]
    float PrevSkyColorA[19][3];            // +0x18c NiColor[19]
    float PrevDirAmbColorsA[3][2][3];      // +0x270 NiColor[3][2]
    float PrevSpecTintFres[4];             // +0x2b8 NiColorA
    TESImageSpace* pPrevImageSpace;        // +0x2c8
    float fPrevFogDistancesA[8];           // +0x2d0
    float fPrevFogHeight;                  // +0x2f0
    float fPrevFogPower;                   // +0x2f4
    float fPrevFogClamp;                   // +0x2f8
    float fPrevFogHighDensityScale;        // +0x2fc
    float fLastExtWetness;                 // +0x300
    float WaterFogColor[3];                // +0x304 NiColor
    float SunSpecularColor[3];             // +0x310 NiColor
    float fWindSpeed;      // +0x31c
    float fWindAngle;      // +0x320
    float fWindTurbulence; // +0x324
};

// src: PC_PDB_2019 0x14064c9c0
void Sky::GetWindUpdateData(WindUpdateData& arUpdateData) const {
    arUpdateData.fWindFrequency = (1.0f - fWindTurbulence) * fWindLowestFrequency.uValue.f
        + fWindTurbulence * fWindHighestFrequency.uValue.f;
    arUpdateData.fWindMinSpeed = ((1.0f - fWindTurbulence)
        + fWindTurbulence * fWindSpeedLowestLowMultiplier.uValue.f) * fWindSpeed;
    arUpdateData.fWindMaxSpeed = ((1.0f - fWindTurbulence)
        + fWindTurbulence * fWindSpeedHighestHighMultiplier.uValue.f) * fWindSpeed;
    arUpdateData.fWindDirectionX = cosf(fWindAngle);
    arUpdateData.fWindDirectionY = sinf(fWindAngle);
}
}   // namespace f4m_14064c9c0

// @f4 0x14064ca90
namespace f4m_14064ca90 {
// One side of the blend; only its weight is read here.
struct BlendSource {
    float GetWeight() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0xfb4); }
};

struct WeightBlend {
    float FUN_14064ca90() const;

    float GetProgress() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0x360); }
    int32_t GetState() const { return *reinterpret_cast<const int32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x36c); }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    BlendSource* from;
    BlendSource* to;
};

// Linear interpolation from a to b.
inline float LerpWeight(float a, float b, float t) { return (1.0f - t) * a + b * t; }

// The blended weight while blending (state 3): eases out when falling and in when rising; 1 otherwise.
float WeightBlend::FUN_14064ca90() const
{
    float result = 1.0f;
    if (GetState() == 3) {
        float weight = from ? from->GetWeight() : 1.0f;
        if (!from || !to)
            return weight;
        float t;
        if (from->GetWeight() > to->GetWeight())
            t = GetProgress() * 2.0f - GetProgress() * GetProgress();
        else
            t = GetProgress() * GetProgress();
        result = LerpWeight(to->GetWeight(), from->GetWeight(), t);
    }
    return result;
}
}   // namespace f4m_14064ca90

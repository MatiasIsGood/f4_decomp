// src/f4staging/f4blk_140640000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x140649480
namespace f4m_140649480 {
class BSGeometry : public NiRefObject {};

template <class T> class NiPointer {
public:
  T *m_pObject;
  void operator=(const NiPointer &rhs) {
    T *old = m_pObject;
    T *p = rhs.m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
  }
  void operator=(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
  }
};

class NiNode {
public:
  struct Dispatch {
    void *inherited[61];
    void (*DetachChild)(NiNode *, BSGeometry *);
  } *methods;
};

template <class T, class Alloc> class BSTArray : public Alloc, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const { return static_cast<const T *>(this->data)[i]; }
};

class BGSShaderParticleGeometryData : public TESForm {
public:
  enum { ParticleType = 9 };
  BSTArray<SETTING_VALUE, BSTArrayHeapAllocator> Data;
  bool IsRain() const { return Data[ParticleType].i == 0; }
};

class TESWeather : public TESForm {
public:
  char pad20[0xa6c - 0x20];
  enum { PrecipitationBeginFadeIn = 6, PrecipitationEndFadeOut = 7 };
  unsigned char ucWeatherData[20];
  char padA80[0x538];
  BGSShaderParticleGeometryData *pPrecipitationData;
  BGSShaderParticleGeometryData *GetPrecipitationData() const { return pPrecipitationData; }
};
class Sky {
public:
  char pad00[0x48];
  TESWeather *pCurrentWeather;
  TESWeather *pLastWeather;
  char pad58[0x308];
  float fCurrentWeatherPct;
  char pad364[8];
  unsigned eMode;
  char pad370[0x24];
  unsigned uiFlags;
  bool HasFlag(unsigned flag) const { return (uiFlags & flag) > 0u; }
  bool HidePrecipitation() const { return eMode != 3 || HasFlag(4); }
  static Sky *GetInstance();
};
class BGSSaveLoadGame {
public:
  char pad00[0x360];
  unsigned iGlobalFlags;
};
class ShadowSceneNode {
public:
  char pad00[0x2f8];
  float fWorldWetnessLevel;
  float fWorldRainLevel;
};
class TESWaterSystem {
public:
  char pad00[0xbf];
  bool bWaterRipplesEnabled;
  void ToggleWaterRipples(bool, float);
};
extern BGSSaveLoadGame *DAT_145a73360;
extern ShadowSceneNode *DAT_146721b70;
extern TESWaterSystem *DAT_1458d0ab0;
extern NiNode *DAT_145aa4378;

extern float DAT_1438c4d30, DAT_1438c4d48, DAT_1459db924;
extern bool DAT_1438c79a8, DAT_1459db920;

class Precipitation {
  char pad00[0x80];
  NiPointer<BSGeometry> spCurrentPrecip, spLastPrecip;
  float fLastCubeSize, fCurrentParticleDensity, fLastParticleDensity, PrevWetness;
  void Update(float);
  static void CreatePrecip(NiPointer<BSGeometry> &, const BGSShaderParticleGeometryData &, float &, float &);
  void UpdateRainOcclusionData(const BGSShaderParticleGeometryData *);

public:
  void UpdateWetnessEnvMap();
};
extern void FUN_14064a720(BSGeometry *, float, float, float);

// src: PC_PDB_2019 0x140649480
void Precipitation::Update(float afSecondsPassed) {
  Sky *sky = Sky::GetInstance();
  bool hidden = sky->HidePrecipitation();
  TESWeather *current = sky->pCurrentWeather;
  TESWeather *last = sky->pLastWeather;
  BGSShaderParticleGeometryData *data = current ? current->GetPrecipitationData() : 0;
  float weatherPct = sky->fCurrentWeatherPct;
  float start =
      current ? current->ucWeatherData[TESWeather::PrecipitationBeginFadeIn] / 255.0f * 0.999f : 0.0f;
  float end =
      last ? last->ucWeatherData[TESWeather::PrecipitationEndFadeOut] / 255.0f * 0.999f + 0.001f : 0.001f;

  bool loading = (DAT_145a73360->iGlobalFlags & 2) != 0;
  BGSShaderParticleGeometryData *oldData = last ? last->GetPrecipitationData() : 0;
  bool wasRain = oldData && oldData->IsRain();
  bool rain = data && data->IsRain();
  ShadowSceneNode *scene = DAT_146721b70;
  if ((rain ^ wasRain) && (weatherPct < 1.0f || !DAT_1458d0ab0->bWaterRipplesEnabled)) {
    float threshold = rain ? start : 1.0f - end;
    float progress = rain ? weatherPct : 1.0f - weatherPct;
    float rippleStart = threshold + 0.2f;
    float fade = (progress - rippleStart) / (1.0f - rippleStart);
    if (fade > 1.0f)
      fade = 1.0f;
    if (fade > 0.0f)
      DAT_1458d0ab0->ToggleWaterRipples(true, fade);
    float level = (progress - threshold) / (1.0f - threshold);
    if (level > 1.0f)
      level = 1.0f;
    else if (level < 0.0f)
      level = 0.0f;
    scene->fWorldRainLevel = level;
  } else if (DAT_1458d0ab0->bWaterRipplesEnabled && !rain && !wasRain) {
    DAT_1458d0ab0->ToggleWaterRipples(false, 0.0f);
    scene->fWorldRainLevel = 0.0f;
  } else if (rain && scene->fWorldRainLevel == 0.0f) {
    DAT_1458d0ab0->ToggleWaterRipples(true, 1.0f);
    scene->fWorldRainLevel = 1.0f;
  }
  float wetness = PrevWetness;
  if (rain && DAT_1458d0ab0->bWaterRipplesEnabled) {
    if (wetness < 1.0f) {
      float increased = afSecondsPassed * DAT_1438c4d30 + wetness;
      wetness = increased < 1.0f ? increased : 1.0f;
    }
  } else if (wetness > 0.0f) {
    wetness -= DAT_1438c4d48 * afSecondsPassed;
    if (wetness <= 0.0f)
      wetness = 0.0f;
  }
  if (hidden || (!rain && !wasRain))
    wetness = 0.0f;
  if (!DAT_1438c79a8)
    wetness = 0.0f;
  scene->fWorldWetnessLevel = wetness;
  if (hidden)
    scene->fWorldWetnessLevel = scene->fWorldRainLevel = 0.0f;

  if (weatherPct >= 1.0f && spLastPrecip.m_pObject) {
    if (DAT_145aa4378)
      DAT_145aa4378->methods->DetachChild(DAT_145aa4378, spLastPrecip.m_pObject);
    spLastPrecip = 0;
  }
  if ((sky->HasFlag(3) || loading) && current) {
    spLastPrecip = spCurrentPrecip;
    if (loading) {
      float level = data && !hidden ? 1.0f : 0.0f;
      scene->fWorldWetnessLevel = DAT_1438c79a8 ? level : 0.0f;
      scene->fWorldRainLevel = level;
    }
    fLastCubeSize = DAT_1459db924;
    fLastParticleDensity = fCurrentParticleDensity;
    if (data)
      CreatePrecip(spCurrentPrecip, *data, DAT_1459db924, fCurrentParticleDensity);
    else if (spCurrentPrecip.m_pObject) {
      if (spCurrentPrecip.m_pObject != spLastPrecip.m_pObject && DAT_145aa4378)
        DAT_145aa4378->methods->DetachChild(DAT_145aa4378, spCurrentPrecip.m_pObject);
      spCurrentPrecip = 0;
    }
  }
  data = current ? current->GetPrecipitationData() : 0;
  if (rain && DAT_1459db920)
    UpdateRainOcclusionData(data);
  float density =
      !hidden && weatherPct > start ? fCurrentParticleDensity * (weatherPct - start) / (1.0f - start) : 0.0f;
  FUN_14064a720(spCurrentPrecip.m_pObject, density, afSecondsPassed, DAT_1459db924);
  density = !hidden && weatherPct < end ? (1.0f - weatherPct / end) * fLastParticleDensity : 0.0f;
  FUN_14064a720(spLastPrecip.m_pObject, density, afSecondsPassed, fLastCubeSize);
  UpdateWetnessEnvMap();
  DAT_1459db920 = (rain || wasRain) && scene->fWorldRainLevel > 0.0f;
  PrevWetness = scene->fWorldWetnessLevel;
}
}   // namespace f4m_140649480

// @f4 0x140649b20
namespace f4m_140649b20 {
struct Weather
{
    uint8_t formAndColorData[0x50];
    uint32_t transitionDuration;
    uint32_t transitionFlags;
    float transitionScale;
};

struct WeatherSource
{
    uint8_t sourceState[0x20];
    Weather* weather;
};

struct Sky
{
    uint8_t sceneState[0x31c];
    float searchRadius;
    float searchHeight;
};

struct Selection
{
    void* object;
};

struct SelectionListener;

struct SelectionListenerDispatch
{
    void (*lifecycleAndEventHandlers[0x1d0 / sizeof(void*)])();
    void (*notifySelection)(SelectionListener*, void*, bool);
};

struct SelectionListener
{
    SelectionListenerDispatch* dispatch;
};

extern float DAT_143718b98;
extern SelectionListener* DAT_145aa4378;

Sky* FUN_140128cb0();
void FUN_14038ed20(WeatherSource* source, float radius, float height, Selection* selection);

void FUN_140649b20(Selection* selection, WeatherSource* source, float* duration, float* scale)
{
    const Weather* weather = source->weather;
    *duration = static_cast<float>(weather->transitionDuration);
    float transitionScale = weather->transitionScale;
    *scale = transitionScale;
    if (transitionScale == 0.0f)
        *scale = 1.0f;

    float height = FUN_140128cb0()->searchHeight;
    FUN_14038ed20(source, DAT_143718b98 * FUN_140128cb0()->searchRadius, height, selection);
    SelectionListener* listener = DAT_145aa4378;
    if (listener)
        listener->dispatch->notifySelection(listener, selection->object, true);
}
}   // namespace f4m_140649b20

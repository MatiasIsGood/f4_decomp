// src/f4staging/f4blk_140480000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <algorithm>
#include <string.h>

// @f4 0x14048d330
namespace f4m_14048d330 {
class TESFile;
class TESForm {
public:
  virtual ~TESForm();
  TESFile *GetFile(int);
  static void AddCompileIndex(unsigned &, TESFile *);
  const void *sourceFiles;
  unsigned flags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool initialized() const { return ((flags >> 3) & 1) != 0; }
  void reportMissing() const {
    struct Methods {
      void *operations[0x39];
      unsigned (*editorIDLength)(const TESForm *);
    };
    (*reinterpret_cast<const Methods *const *>(this))->editorIDLength(this);
  }
};
class TESImageSpace : public TESForm {};
class BGSGodRays : public TESForm {};
class BGSReferenceEffect : public TESForm {};
class BGSLensFlare : public TESForm {};
class BGSSoundDescriptorForm : public TESForm {};
class MagicItem : public TESForm {};
class BGSShaderParticleGeometryData : public TESForm {};
extern TESForm *FUN_140152c90(unsigned);
extern void FUN_140153d70(TESForm *, bool);
struct WeatherEffect {
  MagicItem *effect;
  void *conditions;
};
struct WeatherSound {
  BGSSoundDescriptorForm *sound;
  unsigned kind;
};
struct SoundList {
  WeatherSound *entry;
  SoundList *next;
};
struct WeatherFormArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESForm **entries() const { return static_cast<TESForm **>(data); }
  bool empty() const { return size == 0; }
  TESForm **begin() const { return empty() ? 0 : entries(); }
  TESForm **limit(unsigned n) const {
    if (n == 0)
      return 0;
    return entries() + n;
  }
  TESForm **erase(TESForm **pos, unsigned &count) {
    unsigned index = static_cast<unsigned>(pos - entries());
    if (count == 1 && data) {
      size = 0;
      count = 0;
      return 0;
    }
    if (count != 1) {
      MoveItems(data, index, index + 1, count - index - 1, sizeof(TESForm *));
      --size;
    }
    count = size;
    if (!count)
      return 0;
    return entries() + index;
  }
};
class TESWeather : public TESForm {
public:
  virtual void InitItemImpl();
  char weatherData[0xda8 - sizeof(TESForm)];
  WeatherEffect statusEffects[2];
  SoundList sounds;
  WeatherFormArray skyStatics;
  void *weatherSounds;
  TESImageSpace *imageSpace[8];
  BGSGodRays *godRays[8];
  char skyData[0xfa8 - 0xe78];
  BGSLensFlare *lensFlare;
  void *model;
  BGSShaderParticleGeometryData *precipitation;
  BGSReferenceEffect *referenceEffect;
};
struct FormVisitor {
  TESWeather *owner;
  FormVisitor(TESWeather *w) : owner(w) {}
};
extern void FUN_14048e270(WeatherFormArray *, const FormVisitor &);
template <class T> unsigned storedID(T *ptr) {
  return static_cast<unsigned>(reinterpret_cast<size_t>(ptr));
}
template <class T>
void link(T *&ptr, TESWeather *weather, unsigned &id, bool report,
          bool storeFirst) {
  id = storedID(ptr);
  if (id) {
    TESForm::AddCompileIndex(id, weather->GetFile(-1));
    T *value = dynamic_cast<T *>(FUN_140152c90(id));
    if (storeFirst)
      ptr = value;
    if (report && !value)
      weather->reportMissing();
    if (!storeFirst)
      ptr = value;
  }
}
// src: RTTI TESWeather and the public TESForm virtual interface
void TESWeather::InitItemImpl() {
  if (this->initialized())
    return;
  for (unsigned i = 0; i < 8; ++i) {
    unsigned id;
    link(this->imageSpace[i], this, id, true, false);
    link(this->godRays[i], this, id, true, true);
  }
  unsigned id = storedID(this->precipitation);
  if (id) {
    TESForm::AddCompileIndex(id, this->GetFile(-1));
    TESForm *base = FUN_140152c90(id);
    BGSShaderParticleGeometryData *data =
        base && base->formType == 0x3b
            ? static_cast<BGSShaderParticleGeometryData *>(FUN_140152c90(id))
            : 0;
    if (!data)
      this->reportMissing();
    this->precipitation = data;
  }
  link(this->referenceEffect, this, id, true, true);
  FUN_14048e270(&this->skyStatics, FormVisitor(this));
  WeatherFormArray &arr = this->skyStatics;
  unsigned count = arr.size;
  TESForm **p = arr.begin();
  while (p != arr.limit(count)) {
    if (!*p)
      p = arr.erase(p, count);
    else
      ++p;
  }
  link(this->lensFlare, this, id, true, true);
  for (SoundList *p = &this->sounds; p && p->entry; p = p->next)
    link(p->entry->sound, this, id, false, true);
  for (unsigned i = 0; i < 2; ++i)
    link(this->statusEffects[i].effect, this, id, false, true);
  FUN_140153d70(this, true);
}
}   // namespace f4m_14048d330

// @f4 0x14048d700
namespace f4m_14048d700 {
struct TESImageSpace;
struct BGSGodRays;
struct BGSLensFlare;
struct BGSShaderParticleGeometryData;
struct BGSReferenceEffect;

struct WeatherFog {
    float dayNear, dayFar, nightNear, nightFar;
    float dayPower, nightPower, dayMax, nightMax;
    float dayHeightMid, dayHeightRange, nightHeightMid, nightHeightRange;
    float dayDensityScale, nightDensityScale;
    float dayFarHeightMid, dayFarHeightRange, nightFarHeightMid, nightFarHeightRange;
};

struct TESForm;
struct BaseFormComponent {
    virtual ~BaseFormComponent();
    virtual unsigned GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent*);
    virtual void CopyComponent(BaseFormComponent*, TESForm*);
};

struct TESForm : BaseFormComponent {
    virtual void InitializeData();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

enum WeatherColor { waterMultiplier = 14, sunGlare, moonGlare };

struct TESWeather : TESForm {
    unsigned spellContext;
    struct CloudTexture { void* type; const char* path; };
    CloudTexture cloudTexture[32];
    signed char cloudLayerSpeedY[32], cloudLayerSpeedX[32];
    unsigned cloudColorData[32][8];
    float cloudAlpha[32][8];
    unsigned cloudLayerDisabledBits;
    unsigned char weatherData[20];
    WeatherFog fog;
    unsigned colorData[19][8];
    float fogColorScales[4][8];
    unsigned char weatherSpellData[0x20], soundList[0x10], skyStatics[0x18];
    unsigned numCloudLayers;
    TESImageSpace* imageSpace[8];
    BGSGodRays* godRays[8];
    unsigned char directionalAmbientLightingColors[8][0x20];
    unsigned char auroraModel[0x30];
    BGSLensFlare* sunGlareLensFlare;
    float volatilityMult, visibilityMult;
    BGSShaderParticleGeometryData* precipitationData;
    BGSReferenceEffect* referenceEffect;

    void InitializeData() override;
};

// src: RTTI TESWeather and the modding community TESForm virtual layout
void TESWeather::InitializeData() {
    numCloudLayers = 3;
    memset(colorData, 0, sizeof(colorData));
    memset(weatherData, 0, sizeof(weatherData));
    std::fill_n(reinterpret_cast<unsigned char*>(&fog), sizeof(fog), static_cast<unsigned char>(0));
    fog.dayPower = 1.0f;
    fog.nightPower = 1.0f;
    fog.dayMax = 1.0f;
    fog.nightMax = 1.0f;
    fog.dayHeightRange = 10000.0f;
    fog.nightHeightRange = 10000.0f;
    fog.dayDensityScale = 1.0f;
    fog.nightDensityScale = 1.0f;
    memset(cloudLayerSpeedY, 127, sizeof(cloudLayerSpeedY));
    memset(cloudLayerSpeedX, 127, sizeof(cloudLayerSpeedX));
    memset(cloudColorData, 0, sizeof(cloudColorData));
    for (unsigned layer = 0; layer < 32; ++layer)
        for (unsigned time = 0; time < 8; ++time)
            cloudAlpha[layer][time] = 1.0f;
    memset(imageSpace, 0, sizeof(imageSpace));
    memset(godRays, 0, sizeof(godRays));
    precipitationData = 0;
    referenceEffect = 0;
    cloudLayerDisabledBits = 0;
    for (unsigned time = 0; time < 8; ++time) {
        colorData[waterMultiplier][time] = 0x00ffffff;
        colorData[moonGlare][time] = 0x00ffffff;
        colorData[sunGlare][time] = 0x00ffffff;
    }
    for (unsigned channel = 0; channel < 4; ++channel)
        for (unsigned time = 0; time < 8; ++time)
            fogColorScales[channel][time] = 1.0f;
    sunGlareLensFlare = 0;
    volatilityMult = 1.0f;
    visibilityMult = 1.0f;
}
}   // namespace f4m_14048d700

// @f4 0x14048d960
namespace f4m_14048d960 {
// A form component: only the slot this function calls is named.
class Component_14048d960 {
public:
    virtual ~Component_14048d960();
    virtual void Slot1();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
};

// A texture component, 16 bytes.
class Texture_14048d960 : public Component_14048d960 {
public:
    void* textureName;
};

// The sky statics array: heap block followed by the element count.
class StaticArray_14048d960 : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

// src: PC_PDB_2019 0x140152220
class TESForm {
public:
    virtual ~TESForm();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void ClearData();  // src: PC_PDB_2019 0x140152220

    uint8_t formData[0x18];
};

// src: RTTI
class TESWeather : public TESForm {
public:
    // The weather's sound list.
    class WeatherSoundList {
    public:
        void FlushList();

        void* entries[2];
    };

    virtual void ClearData();

    uint32_t eContext;
    Texture_14048d960 cloudTexture[32];
    uint8_t unk228[0xdc8 - 0x228];
    WeatherSoundList soundList;
    StaticArray_14048d960 skyStatics;
    uint8_t unkDF0[0xf78 - 0xdf0];
    Component_14048d960 aurora;
};

// src: PC_PDB_2019 0x14048d960
void TESWeather::ClearData()
{
    TESForm::ClearData();
    soundList.FlushList();
    skyStatics.Clear();
    aurora.ClearDataComponent();
    for (int i = 0; i < 32; i++) {
        cloudTexture[i].ClearDataComponent();
    }
}
}   // namespace f4m_14048d960

// @f4 0x14048d9f0
namespace f4m_14048d9f0 {
struct FormHeader {
    void* vtable;
    void* sourceFiles;
    unsigned flags;
    unsigned formID;
    unsigned short changeFlags;
    unsigned char type;
};

struct FixedString { const char* value; };
struct CloudTexture { void* vtable; FixedString name; };
struct WeatherSpell { void* spell; float threshold; };
struct WeatherSoundList { void* sound; void* next; };
struct StaticStorage { void** data; unsigned capacity; };
struct SkyStatics { StaticStorage storage; unsigned size; };
struct AmbientLighting { unsigned directionalColors[6]; unsigned specular; float fresnel; };
struct WeatherModel {
    void* vtable;
    FixedString model;
    void* textures;
    void* materials;
    unsigned* addons;
    unsigned char numTextures, numTexturesSRGB, numAddons, numMaterials, flags;
};

enum TimeOfDay { sunrise, day, sunset, night, earlySunrise, lateSunrise, earlySunset, lateSunset };
enum WeatherProperty {
    windSpeed, cloudSpeedY, cloudSpeedX, transition, sunGlare, sunDamage, beginPrecip, endPrecip,
    beginThunder, endThunder, thunderFrequency, weatherFlags, lightningR, lightningG, lightningB,
    beginEffect, endEffect, windDirection, windRange, windTurbulence
};
struct TESWeather {
    FormHeader form;
    unsigned spellContext;
    CloudTexture cloudTexture[32];
    unsigned char cloudLayerSpeedY[32];
    unsigned char cloudLayerSpeedX[32];
    unsigned cloudColor[32][8];
    float cloudAlpha[32][8];
    unsigned disabledClouds;
    unsigned char weatherData[20];
    float fog[18];
    unsigned color[19][8];
    float fogColorScales[4][8];
    WeatherSpell weatherSpells[2];
    WeatherSoundList sounds;
    SkyStatics skyStatics;
    unsigned numCloudLayers;
    void* imageSpace[8];
    void* godRays[8];
    AmbientLighting ambient[8];
    WeatherModel aurora;
    void* lensFlare;
    float volatility;
    float visibility;
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern FixedString& FUN_141b41e70(FixedString* name, const char* value);

void FUN_14048d9f0(TESWeather* weather)
{
    weather->numCloudLayers = 3;
    unsigned previousContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x62;
    FUN_141b41e70(&weather->cloudTexture[0].name, "Sky\\WastelandCloudCloudyUpper01.dds");
    DAT_146a8c9c0 = 0x62;
    FUN_141b41e70(&weather->cloudTexture[1].name, "Sky\\WastelandCloudHorizon01.dds");
    DAT_146a8c9c0 = 0x62;
    FUN_141b41e70(&weather->cloudTexture[2].name, "Sky\\WastelandCloudCloudyLower01.dds");
    DAT_146a8c9c0 = previousContext;

    weather->cloudLayerSpeedY[0] = 51;
    weather->cloudLayerSpeedX[0] = 51;
    weather->cloudColor[0][sunrise] = 0x5B4B46;
    weather->cloudColor[0][day] = 0x9B9B9B;
    weather->cloudColor[0][sunset] = 0x6C5953;
    weather->cloudColor[0][night] = 0x1C140F;
    weather->cloudColor[0][earlySunrise] = 0x3B2F2A;
    weather->cloudColor[0][lateSunrise] = 0x7B7370;
    weather->cloudColor[0][earlySunset] = 0x837A77;
    weather->cloudColor[0][lateSunset] = 0x443631;
    weather->weatherData[windSpeed] = 51;
    weather->weatherData[transition] = 255;
    weather->weatherData[sunGlare] = 255;
    weather->weatherData[sunDamage] = 255;
    weather->weatherData[beginPrecip] = 0;
    weather->weatherData[endPrecip] = 255;
    weather->weatherData[beginThunder] = 0;
    weather->weatherData[endThunder] = 255;
    weather->weatherData[thunderFrequency] = 50;
    weather->weatherData[weatherFlags] = 0;
    weather->weatherData[windDirection] = 0;
    weather->weatherData[windRange] = 0;
    weather->weatherData[windTurbulence] = 51;

    weather->fog[0] = weather->fog[2] = 27852.8f;
    weather->fog[1] = weather->fog[3] = 163840.0f;
    weather->fog[8] = weather->fog[10] = 0.0f;
    weather->fog[9] = weather->fog[11] = 10000.0f;
    weather->fog[14] = weather->fog[16] = 0.0f;
    weather->fog[15] = weather->fog[17] = 10000.0f;
    weather->fog[4] = weather->fog[5] = 1.0f;
    weather->fog[6] = weather->fog[7] = 1.0f;
    weather->fog[12] = weather->fog[13] = 1.0f;

    weather->color[7][sunrise] = 0x846C66;
    weather->color[0][sunrise] = 0x846C66;
    weather->color[7][day] = 0x71533E;
    weather->color[0][day] = 0x71533E;
    weather->color[7][sunset] = 0x846D66;
    weather->color[0][sunset] = 0x846D66;
    weather->color[7][night] = 0x100A05;
    weather->color[0][night] = 0x100A05;
    weather->color[8][sunrise] = 0x5F6DB6;
    weather->color[1][sunrise] = 0x5F6DB6;
    weather->color[12][sunrise] = 0x5F6DB6;
    weather->color[17][sunrise] = 0x5F6DB6;
    weather->color[18][sunrise] = 0x5F6DB6;
    weather->color[8][day] = 0xD19A83;
    weather->color[1][day] = 0xD19A83;
    weather->color[12][day] = 0xD19A83;
    weather->color[17][day] = 0xD19A83;
    weather->color[18][day] = 0xD19A83;
    weather->color[8][sunset] = 0x5782A8;
    weather->color[1][sunset] = 0x5782A8;
    weather->color[12][sunset] = 0x5782A8;
    weather->color[17][sunset] = 0x5782A8;
    weather->color[18][sunset] = 0x5782A8;
    weather->color[8][night] = 0x261B0F;
    weather->color[1][night] = 0x261B0F;
    weather->color[12][night] = 0x261B0F;
    weather->color[17][night] = 0x261B0F;
    weather->color[18][night] = 0x261B0F;
    weather->color[3][sunrise] = 0x252212;
    weather->color[3][day] = 0x857065;
    weather->color[3][sunset] = 0x35221A;
    weather->color[3][night] = 0x281C15;
    weather->color[4][sunrise] = 0x79A5FF;
    weather->color[4][day] = 0xCAEDFF;
    weather->color[4][sunset] = 0x499AE2;
    weather->color[4][night] = 0x764D34;
    weather->color[5][sunrise] = 0x779FF2;
    weather->color[5][day] = 0xBED9DE;
    weather->color[5][sunset] = 0x9DBDFF;
    weather->color[5][night] = 0x000000;
    weather->color[14][sunrise] = 0xFFFFFF;
    weather->color[14][day] = 0xFFFFFF;
    weather->color[14][sunset] = 0xFFFFFF;
    weather->color[14][night] = 0xFFFFFF;
    weather->color[16][sunrise] = 0xFFFFFF;
    weather->color[16][day] = 0xFFFFFF;
    weather->color[16][sunset] = 0xFFFFFF;
    weather->color[16][night] = 0xFFFFFF;
    weather->color[15][sunrise] = 0xFFFFFF;
    weather->color[15][day] = 0xFFFFFF;
    weather->color[15][sunset] = 0xFFFFFF;
    weather->color[15][night] = 0xFFFFFF;
    weather->volatility = 1.0f;
    weather->visibility = 1.0f;
}
}   // namespace f4m_14048d9f0

// @f4 0x14048dde0
namespace f4m_14048dde0 {
// src: the weather loader interpolates two time-of-day color slots in each row.
void BlendWeatherColorRows(uint32_t* row, uint32_t rows, uint32_t stride,
                           uint32_t destination, uint32_t first, uint32_t second) {
    for (uint32_t i = 0; i < rows; ++i, row += stride) {
        row[destination] = 0;
        uint32_t shift = 24;
        for (uint32_t mask = 0xff000000; mask; mask >>= 8, shift -= 8) {
            row[destination] <<= 8;
            row[destination] |= (((row[first] & mask) >> shift) + ((row[second] & mask) >> shift)) >> 1;
        }
    }
}
}   // namespace f4m_14048dde0

// @f4 0x14048dec0
namespace f4m_14048dec0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14048dec0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14048dec0

// @f4 0x14048df40
namespace f4m_14048df40 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14048df40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14048df40

// @f4 0x14048dfd0
namespace f4m_14048dfd0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14048dfd0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14048dfd0

// @f4 0x14048dff0
namespace f4m_14048dff0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14048dff0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14048dff0

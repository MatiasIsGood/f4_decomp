// src/f4staging/f4blk_140650000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140653280
namespace f4m_140653280 {
class Sky;
namespace TESWeather {
enum ColorTime {};
}
void GetTimes(float, TESWeather::ColorTime &, TESWeather::ColorTime &, float &, float &, float, float, float, float);
class Sky {
public:
    struct COLOR_BLEND;
public:
    void FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2);
    float GetBeginSunriseColors();
    float GetEndSunsetColors();
};

extern float DAT_1459db90c;
extern float DAT_1459db910;

// src: PC_PDB_2019 0x140653280
void Sky::FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&aColorBlend;
    uint32_t * a2 = (uint32_t *)&aeTime1;
    uint32_t * a3 = (uint32_t *)&aeTime2;
    uint8_t *v1;
    float v2;
    float v3;
    float v4;
    float v5;

    if (((*(uint32_t *)(self + 0x394) & 0x800) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        DAT_1459db910 = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x82) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffff7ff;
    }
    v2 = DAT_1459db910;
    if (((*(uint32_t *)(self + 0x394) & 0x400) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        DAT_1459db90c = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x81) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffffbff;
    }
    v3 = DAT_1459db90c;
    v1 = a1 + 0x14;
    v4 = ((Sky *)(self))->GetEndSunsetColors();
    v5 = ((Sky *)(self))->GetBeginSunriseColors();
    GetTimes(*(float *)(self + 0x358), *(TESWeather::ColorTime *)(a2), *(TESWeather::ColorTime *)(a3), *(float *)((float *)(a1 + 0x10)), *(float *)((float *)v1), v5, v3, v2, v4);
    v2 = *(float *)(a1 + 0x10);
    v3 = *(float *)(a1 + 0x14);
    *(float *)(a1 + 0x18) = v2;
    *(float *)(a1 + 0x1c) = v3;
    *(float *)(a1 + 0x10) = v2 * *(float *)(self + 0x360);
    *(float *)v1 = v3 * *(float *)(self + 0x360);
    *(float *)(a1 + 0x18) = (1.0f - *(float *)(self + 0x360)) * v2;
    *(float *)(a1 + 0x1c) = (1.0f - *(float *)(self + 0x360)) * v3;
    return;
}
}   // namespace f4m_140653280

// @f4 0x140653420
namespace f4m_140653420 {
class Sky;
namespace TESWeather {
enum ColorTime {};
}
void GetTimes(float, TESWeather::ColorTime &, TESWeather::ColorTime &, float &, float &, float, float, float, float);
class Sky {
public:
    struct COLOR_BLEND;
public:
    void FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2, float aWeatherPct);
    float GetBeginSunriseColors();
    float GetEndSunsetColors();
};

extern float DAT_1459db90c;
extern float DAT_1459db910;

// src: PC_PDB_2019 0x140653420
void Sky::FillColorBlend(Sky::COLOR_BLEND & aColorBlend, TESWeather::ColorTime & aeTime1, TESWeather::ColorTime & aeTime2, float aWeatherPct)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&aColorBlend;
    uint32_t * a2 = (uint32_t *)&aeTime1;
    uint32_t * a3 = (uint32_t *)&aeTime2;
    uint8_t *v1;
    float v2;
    float v3;
    float v4;
    float v5;

    if (((*(uint32_t *)(self + 0x394) & 0x800) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        DAT_1459db910 = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x82) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffff7ff;
    }
    v2 = DAT_1459db910;
    if (((*(uint32_t *)(self + 0x394) & 0x400) != 0) && (*(int64_t *)(self + 0x40) != 0)) {
        DAT_1459db90c = (float)*(uint8_t *)(*(int64_t *)(self + 0x40) + 0x81) * 0.16666667f;
        *(uint32_t *)(self + 0x394) = *(uint32_t *)(self + 0x394) & 0xfffffbff;
    }
    v3 = DAT_1459db90c;
    v1 = a1 + 0x14;
    v4 = ((Sky *)(self))->GetEndSunsetColors();
    v5 = ((Sky *)(self))->GetBeginSunriseColors();
    GetTimes(*(float *)(self + 0x358), *(TESWeather::ColorTime *)(a2), *(TESWeather::ColorTime *)(a3), *(float *)((float *)(a1 + 0x10)), *(float *)((float *)v1), v5, v3, v2, v4);
    v2 = *(float *)(a1 + 0x10);
    v3 = *(float *)(a1 + 0x14);
    *(float *)(a1 + 0x10) = v2 * aWeatherPct;
    *(float *)v1 = v3 * aWeatherPct;
    *(float *)(a1 + 0x18) = (1.0f - aWeatherPct) * v2;
    *(float *)(a1 + 0x1c) = (1.0f - aWeatherPct) * v3;
    return;
}
}   // namespace f4m_140653420

// @f4 0x1406535b0
namespace f4m_1406535b0 {
struct Grid
{
    uint8_t unknown000[0xac8];
    uint32_t unknownac8[1];
};

struct Output
{
    uint32_t values[4];
};

void FUN_1406535b0(void* object, Output* result, Grid* first, Grid* second, int column, int* firstIndex, int* secondIndex)
{
    if (first != nullptr)
    {
        result->values[0] = first->unknownac8[*firstIndex + (int64_t)column * 8];
        result->values[1] = first->unknownac8[*secondIndex + (int64_t)column * 8];
        if (second != nullptr)
        {
            result->values[2] = second->unknownac8[*firstIndex + (int64_t)column * 8];
            result->values[3] = second->unknownac8[*secondIndex + (int64_t)column * 8];
        }
        else
        {
            result->values[2] = 0;
            result->values[3] = 0;
        }
    }
}
}   // namespace f4m_1406535b0

// @f4 0x140653620
namespace f4m_140653620 {
class TESWeather;
void FUN_140653620(uint8_t *self,uint8_t *a1,float *a2,uint8_t *a3,uint8_t *a4, int a5,uint32_t *a6,uint32_t *a7);
class TESWeather {
public:
    enum ColorTime {};
public:
    unsigned int GetCloudColor(unsigned int, TESWeather::ColorTime) const;
    float GetCloudAlpha(unsigned int, TESWeather::ColorTime) const;
};

void FUN_140653620(uint8_t *self,uint8_t *a1,float *a2,uint8_t *a3,uint8_t *a4, int a5,uint32_t *a6,uint32_t *a7)
{
    uint32_t v1;
    float v2;

    if (a3 != (uint8_t *)0x0) {
        v1 = ((TESWeather *)(a3))->GetCloudColor(a5, (TESWeather::ColorTime)(*a6));
        *(uint32_t *)a1 = v1;
        v1 = ((TESWeather *)(a3))->GetCloudColor(a5, (TESWeather::ColorTime)(*a7));
        *(uint32_t *)(a1 + 4) = v1;
        v2 = ((TESWeather *)(a3))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a6));
        *a2 = v2 * *(float *)(a1 + 0x10);
        v2 = ((TESWeather *)(a3))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a7));
        *a2 = v2 * *(float *)(a1 + 0x14) + *a2;
        if (a4 != (uint8_t *)0x0) {
            v1 = ((TESWeather *)(a4))->GetCloudColor(a5, (TESWeather::ColorTime)(*a6));
            *(uint32_t *)(a1 + 8) = v1;
            v1 = ((TESWeather *)(a4))->GetCloudColor(a5, (TESWeather::ColorTime)(*a7));
            *(uint32_t *)(a1 + 0xc) = v1;
            v2 = ((TESWeather *)(a4))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a6));
            *a2 = v2 * *(float *)(a1 + 0x18) + *a2;
            v2 = ((TESWeather *)(a4))->GetCloudAlpha(a5, (TESWeather::ColorTime)(*a7));
            *a2 = v2 * *(float *)(a1 + 0x1c) + *a2;
            if (*(int *)a1 == 0) {
                *(uint32_t *)a1 = *(uint32_t *)(a1 + 8);
            }
            if (*(int *)(a1 + 4) == 0) {
                *(uint32_t *)(a1 + 4) = *(uint32_t *)(a1 + 0xc);
            }
            if (*(int *)(a1 + 8) == 0) {
                *(uint32_t *)(a1 + 8) = *(uint32_t *)a1;
            }
            if (*(int *)(a1 + 0xc) == 0) {
                *(uint32_t *)(a1 + 0xc) = *(uint32_t *)(a1 + 4);
            }
        }
        else {
            *(uint32_t *)(a1 + 8) = 0;
            *(uint32_t *)(a1 + 0xc) = 0;
        }
    }
    return;
}
}   // namespace f4m_140653620

// @f4 0x140653760
namespace f4m_140653760 {
struct SubTarget {
    uint64_t unk00;
};

struct Component {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    SubTarget sub;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Component* component;
};

struct Player {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* source;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* fallback;
};

extern Player* DAT_145aa4288;
extern Holder* DAT_1458d3300;
void* FUN_1403b5240(void* source);
int32_t FUN_14028b730(void* target, uint32_t value);
int32_t FUN_14048f730(SubTarget* target, uint32_t value);

int32_t FUN_140653760(Owner* self, uint32_t value)
{
    void* found = 0;
    void* source = DAT_145aa4288->source;
    if (source)
        found = FUN_1403b5240(source);
    if (!found)
        found = DAT_1458d3300->fallback;
    if (found)
        return FUN_14028b730(found, value);
    Component* component = self->component;
    if (component)
        return FUN_14048f730(&component->sub, value);
    return 0;
}
}   // namespace f4m_140653760

// @f4 0x1406537e0
namespace f4m_1406537e0 {
struct NiColor {
    float red, green, blue;
    NiColor& operator=(const NiColor& color)
    {
        red = color.red;
        green = color.green;
        blue = color.blue;
        return *this;
    }
};

class BGSLightingTemplate;
class TESObjectCELL;
class TES {
public:
    uint8_t unknown00[0x58];
    TESObjectCELL* interiorCell;
};

class Sky {
public:
    uint8_t unknown00[0x28];
    BGSLightingTemplate* extLightingOverride;
    uint8_t unknown30[0x78];
    enum ColorSlot {
        FogNear = 1, Ambient = 3, Directional = 4, FogFar = 12, FogHighNear = 17, FogHighFar = 18
    };
    NiColor skyColor[19];

    void GetLightingColors(BGSLightingTemplate* lighting, NiColor& directional, NiColor& ambient,
                           NiColor& fogNear, NiColor& fogFar, NiColor& fogHighNear, NiColor& fogHighFar);
};

extern TES* DAT_145aa4288;
Sky* FUN_140128cb0();
void FUN_140378cd0(const BGSLightingTemplate* lighting, NiColor& color);
void FUN_140378c50(const BGSLightingTemplate* lighting, NiColor& color);
void FUN_140378e00(const BGSLightingTemplate* lighting, NiColor& color);
void FUN_140378e60(const BGSLightingTemplate* lighting, NiColor& color);
void FUN_140378ec0(const BGSLightingTemplate* lighting, NiColor& color);
void FUN_140378f20(const BGSLightingTemplate* lighting, NiColor& color);
void FUN_1403b01c0(const TESObjectCELL* cell, NiColor& color);
void FUN_1403b00d0(const TESObjectCELL* cell, NiColor& color);
void FUN_1403b0440(const TESObjectCELL* cell, NiColor& color);
void FUN_1403b0540(const TESObjectCELL* cell, NiColor& color);
void FUN_1403b0700(const TESObjectCELL* cell, NiColor& color);
void FUN_1403b0800(const TESObjectCELL* cell, NiColor& color);

// src: CommonLibF4 Sky, TES and INTERIOR_DATA layouts. Each template getter reads the associated packed color.
void Sky::GetLightingColors(BGSLightingTemplate* lighting, NiColor& directional, NiColor& ambient,
                            NiColor& fogNear, NiColor& fogFar, NiColor& fogHighNear, NiColor& fogHighFar)
{
    if (lighting) {
        FUN_140378cd0(lighting, directional);
        FUN_140378c50(lighting, ambient);
        FUN_140378e00(lighting, fogNear);
        FUN_140378e60(lighting, fogFar);
        FUN_140378ec0(lighting, fogHighNear);
        FUN_140378f20(lighting, fogHighFar);
    } else if (TESObjectCELL* cell = DAT_145aa4288->interiorCell) {
        FUN_1403b01c0(cell, directional);
        FUN_1403b00d0(DAT_145aa4288->interiorCell, ambient);
        FUN_1403b0440(DAT_145aa4288->interiorCell, fogNear);
        FUN_1403b0540(DAT_145aa4288->interiorCell, fogFar);
        FUN_1403b0700(DAT_145aa4288->interiorCell, fogHighNear);
        FUN_1403b0800(DAT_145aa4288->interiorCell, fogHighFar);
    } else if (extLightingOverride) {
        FUN_140378cd0(extLightingOverride, directional);
        FUN_140378c50(extLightingOverride, ambient);
        FUN_140378e00(extLightingOverride, fogNear);
        FUN_140378e60(extLightingOverride, fogFar);
        FUN_140378ec0(extLightingOverride, fogHighNear);
        FUN_140378f20(extLightingOverride, fogHighFar);
    } else {
        directional = FUN_140128cb0()->skyColor[Directional];
        ambient = FUN_140128cb0()->skyColor[Ambient];
        fogNear = FUN_140128cb0()->skyColor[FogNear];
        fogFar = FUN_140128cb0()->skyColor[FogFar];
        fogHighNear = FUN_140128cb0()->skyColor[FogHighNear];
        fogHighFar = FUN_140128cb0()->skyColor[FogHighFar];
    }
}
}   // namespace f4m_1406537e0

// @f4 0x140653a20
namespace f4m_140653a20 {
class BGSLightingTemplate;
class TESClimate;
class TESWeather;
class TESRegion;
class Atmosphere;
class Stars;
class Sun;
class Clouds;
class Moon;
class Precipitation;
class TESImageSpace;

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

class TESObjectCELL
{
public:
    float GetDataFogNearPlane();
    float GetDataFogFarPlane();
    float GetDataFogHeightMid();
    float GetDataFogHeightRange();
    float GetDataFogFarHeightMid();
    float GetDataFogFarHeightRange();
    float GetDataFogPower();
    float GetDataFogClamp();
    float GetDataFogHighDensityScale();
};

class TES
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    TESObjectCELL* interiorCell;  // +0x58

    TESObjectCELL* GetInteriorCell() const { return interiorCell; }
};

extern "C" TES* DAT_145aa4288;

extern "C" float FUN_140379040(BGSLightingTemplate*);
extern "C" float FUN_140379060(BGSLightingTemplate*);
extern "C" float FUN_140379080(BGSLightingTemplate*);
extern "C" float FUN_1403790a0(BGSLightingTemplate*);
extern "C" float FUN_1403790c0(BGSLightingTemplate*);
extern "C" float FUN_1403790e0(BGSLightingTemplate*);
extern "C" float FUN_140379100(BGSLightingTemplate*);
extern "C" float FUN_140379120(BGSLightingTemplate*);
extern "C" float FUN_140379140(BGSLightingTemplate*);

class Sky
{
public:
    virtual ~Sky();

    static Sky* GetInstance();

    void GetFogValuesFromTemplate(BGSLightingTemplate* apTemplate, float& afFogNear, float& afFogFar,
                                  float& afFogHeightMid, float& afFogHeightRange, float& afFogFarHeightMid,
                                  float& afFogFarHeightRange, float& afFogPower, float& afFogClamp,
                                  float& afFogHighDensityScale);

    void* spRoot;                               // +0x08 NiPointer<BSMultiBoundNode>
    void* spMoonsRoot;                          // +0x10 NiPointer<NiNode>
    void* spAuroraRoot;                         // +0x18 NiPointer<NiNode>
    void* hAurora3d;                            // +0x20 model resource handle
    BGSLightingTemplate* pExtLightingOverride;  // +0x28
    uint32_t hCurrentRoom;                      // +0x30
    uint32_t hPreviousRoom;                     // +0x34
    float fLightingTransition;                  // +0x38
    float fLightingTransitionTimer;             // +0x3c
    TESClimate* pCurrentClimate;                // +0x40
    TESWeather* pCurrentWeather;                // +0x48
    TESWeather* pLastWeather;                   // +0x50
    TESWeather* pDefaultWeather;                // +0x58
    TESWeather* pOverrideWeather;               // +0x60
    TESRegion* pCurrentRegion;                  // +0x68
    Atmosphere* pAtmosphere;                    // +0x70
    Stars* pStars;                              // +0x78
    Sun* pSun;                                  // +0x80
    Clouds* pClouds;                            // +0x88
    Moon* pMasser;                              // +0x90
    Moon* pSecunda;                             // +0x98
    Precipitation* pPrecip;                     // +0xa0
    NiColor SkyColor[19];                       // +0xa8
    NiColor PrevSkyColorA[19];                  // +0x18c
    NiColor PrevDirAmbColorsA[3][2];            // +0x270
    NiColorA PrevSpecTintFres;                  // +0x2b8
    TESImageSpace* pPrevImageSpace;             // +0x2c8
    float fPrevFogDistancesA[8];                // +0x2d0
    float fPrevFogHeight;                       // +0x2f0
    float fPrevFogPower;                        // +0x2f4
    float fPrevFogClamp;                        // +0x2f8
    float fPrevFogHighDensityScale;             // +0x2fc
    float fLastExtWetness;                      // +0x300
    NiColor WaterFogColor;                      // +0x304
    NiColor SunSpecularColor;                   // +0x310
    float fWindSpeed;                           // +0x31c
    float fWindAngle;                           // +0x320
    float fWindTurbulence;                      // +0x324
    float fFogDistances[8];                     // +0x328
    float fFogHeight;                           // +0x348
    float fFogPower;                            // +0x34c
    float fFogClamp;                            // +0x350
    float fFogHighDensityScale;                 // +0x354
};

// src: PC_PDB_2019 0x140653a20
void Sky::GetFogValuesFromTemplate(BGSLightingTemplate* apTemplate, float& afFogNear, float& afFogFar,
                                   float& afFogHeightMid, float& afFogHeightRange, float& afFogFarHeightMid,
                                   float& afFogFarHeightRange, float& afFogPower, float& afFogClamp,
                                   float& afFogHighDensityScale)
{
    if (apTemplate)
    {
        afFogNear = FUN_140379040(apTemplate);
        afFogFar = FUN_140379060(apTemplate);
        afFogHeightMid = FUN_140379080(apTemplate);
        afFogHeightRange = FUN_1403790a0(apTemplate);
        afFogFarHeightMid = FUN_1403790c0(apTemplate);
        afFogFarHeightRange = FUN_1403790e0(apTemplate);
        afFogPower = FUN_140379100(apTemplate);
        afFogClamp = FUN_140379120(apTemplate);
        afFogHighDensityScale = FUN_140379140(apTemplate);
    }
    else if (TESObjectCELL* pInteriorCell = DAT_145aa4288->GetInteriorCell())
    {
        afFogNear = pInteriorCell->GetDataFogNearPlane();
        afFogFar = DAT_145aa4288->GetInteriorCell()->GetDataFogFarPlane();
        afFogHeightMid = DAT_145aa4288->GetInteriorCell()->GetDataFogHeightMid();
        afFogHeightRange = DAT_145aa4288->GetInteriorCell()->GetDataFogHeightRange();
        afFogFarHeightMid = DAT_145aa4288->GetInteriorCell()->GetDataFogFarHeightMid();
        afFogFarHeightRange = DAT_145aa4288->GetInteriorCell()->GetDataFogFarHeightRange();
        afFogPower = DAT_145aa4288->GetInteriorCell()->GetDataFogPower();
        afFogClamp = DAT_145aa4288->GetInteriorCell()->GetDataFogClamp();
        afFogHighDensityScale = DAT_145aa4288->GetInteriorCell()->GetDataFogHighDensityScale();
    }
    else if (pExtLightingOverride)
    {
        afFogNear = FUN_140379040(pExtLightingOverride);
        afFogFar = FUN_140379060(pExtLightingOverride);
        afFogHeightMid = FUN_140379080(pExtLightingOverride);
        afFogHeightRange = FUN_1403790a0(pExtLightingOverride);
        afFogFarHeightMid = FUN_1403790c0(pExtLightingOverride);
        afFogFarHeightRange = FUN_1403790e0(pExtLightingOverride);
        afFogPower = FUN_140379100(pExtLightingOverride);
        afFogClamp = FUN_140379120(pExtLightingOverride);
        afFogHighDensityScale = FUN_140379140(pExtLightingOverride);
    }
    else
    {
        float* pFogDistances = GetInstance()->fFogDistances;
        afFogNear = pFogDistances[0];
        afFogFar = pFogDistances[1];
        afFogHeightMid = pFogDistances[4];
        afFogHeightRange = pFogDistances[5];
        afFogFarHeightMid = pFogDistances[6];
        afFogFarHeightRange = pFogDistances[7];
        afFogPower = GetInstance()->fFogPower;
        afFogClamp = GetInstance()->fFogClamp;
        afFogHighDensityScale = GetInstance()->fFogHighDensityScale;
    }

    if (!(afFogFar > 0.0f) || afFogFar > 163840.0f)
        afFogFar = 163840.0f;
    if (!(afFogNear > 0.0f) || afFogNear > afFogFar)
        afFogNear = afFogFar * 0.17000002f;
}
}   // namespace f4m_140653a20

// @f4 0x140653d40
namespace f4m_140653d40 {
struct AmbientColor {
    float red, green, blue;
    void setPacked(unsigned packed) {
        red = (unsigned char)packed * (1.0f / 255.0f);
        green = (unsigned char)((unsigned short)packed >> 8) * (1.0f / 255.0f);
        blue = (unsigned char)(packed >> 16) * (1.0f / 255.0f);
    }
    AmbientColor& operator-=(const AmbientColor& other) {
        red -= other.red;
        green -= other.green;
        blue -= other.blue;
        return *this;
    }
    AmbientColor& operator+=(const AmbientColor& other) {
        red += other.red;
        green += other.green;
        blue += other.blue;
        return *this;
    }
    AmbientColor& operator*=(float factor) {
        red *= factor;
        green *= factor;
        blue *= factor;
        return *this;
    }
    AmbientColor operator-(const AmbientColor& other) const {
        AmbientColor result = *this;
        result -= other;
        return result;
    }
    AmbientColor operator*(float factor) const {
        AmbientColor result = *this;
        result *= factor;
        return result;
    }
    AmbientColor operator+(const AmbientColor& other) const {
        AmbientColor result = *this;
        result += other;
        return result;
    }
};

struct LightingTemplate;
struct Cell;
extern unsigned FUN_1403791c0(LightingTemplate*, int channel);
extern float FUN_1403791e0(LightingTemplate*);
extern unsigned FUN_1403b1160(Cell*, int channel);
extern float FUN_1403b14b0(Cell*);

struct Scene {
    char sceneState[0x58];
    Cell* cell;
};
extern Scene* DAT_145aa4288;

struct AmbientPalette {
    AmbientColor directional[3][2];
    AmbientColor specular;
    float power;
};
struct LightingState {
    char sceneLinks[0x28];
    LightingTemplate* lighting;
    char lightSettings[0x240];
    AmbientPalette previous;
    char transitionState[0xcc];
    unsigned flags;
    char ambientSettings[0x20];
    AmbientPalette current;

    bool usesPrevious() const { return (flags >> 23) & 1; }
    void readPower(float& out, LightingTemplate* source) const {
        if (source) out = FUN_1403791e0(source);
        else if (lighting) out = FUN_1403791e0(lighting);
        else if (DAT_145aa4288->cell) out = FUN_1403b14b0(DAT_145aa4288->cell);
    }
};
void FUN_140653d40(LightingState* state, LightingTemplate* current,
                   LightingTemplate* previous, float blend, AmbientColor directions[][2],
                   AmbientColor& specular, float& power)
{
    for (unsigned channel = 0; channel < 7; ++channel) {
        unsigned axis = channel >> 1;
        unsigned side = channel & 1;
        unsigned isSpecular = channel == 6;
        AmbientColor& output = isSpecular ? specular : directions[axis][side];
        const AmbientColor& fallback = isSpecular ? state->current.specular : state->current.directional[axis][side];
        if (!current && !state->lighting && !DAT_145aa4288->cell)
            output = fallback;
        else {
            unsigned packed = 0;
            if (current) packed = FUN_1403791c0(current, channel);
            else if (state->lighting) packed = FUN_1403791c0(state->lighting, channel);
            else if (DAT_145aa4288->cell) packed = FUN_1403b1160(DAT_145aa4288->cell, channel);
            output.setPacked(packed);
        }
        if (blend > 0 && (previous || DAT_145aa4288->cell || state->usesPrevious())) {
            AmbientColor start;
            unsigned packed = 0;
            if (!(previous || DAT_145aa4288->cell || state->usesPrevious()))
                start = fallback;
            else if (state->usesPrevious()) {
                if (channel == 6) start = state->previous.specular;
                else start = state->previous.directional[axis][side];
            } else {
                if (previous) packed = FUN_1403791c0(previous, channel);
                else if (state->lighting) packed = FUN_1403791c0(state->lighting, channel);
                else if (DAT_145aa4288->cell) packed = FUN_1403b1160(DAT_145aa4288->cell, channel);
                start.setPacked(packed);
            }
            output = start + (output - start) * blend;
        }
    }
    power = 1.0f;
    if (!current && !state->lighting && !DAT_145aa4288->cell)
        power = state->current.power;
    else
        state->readPower(power, current);
    if (blend > 0 && (previous || DAT_145aa4288->cell || state->usesPrevious())) {
        float start = 1.0f;
        if (!(previous || DAT_145aa4288->cell || state->usesPrevious()))
            start = state->current.power;
        else if (state->usesPrevious())
            start = state->previous.power;
        else
            state->readPower(start, previous);
        power = (power - start) * blend + start;
    }
}
}   // namespace f4m_140653d40

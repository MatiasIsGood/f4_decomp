// src/f4staging/f4blk_140640000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x14064e3e0
namespace f4m_14064e3e0 {
// src: PC_PDB_2019 (NiColor: r, g, b)
class NiColor
{
public:
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(float fR, float fG, float fB) { r = fR; g = fG; b = fB; }
    NiColor operator*(float fScalar) const { return NiColor(fScalar * r, fScalar * g, fScalar * b); }
};

class Sky;

// src: reasoned name (the sky objects' shared update virtual, slot 2)
class SkyObject
{
public:
    virtual ~SkyObject();
    virtual void* GetRoot();
    virtual void Update(Sky* pSky, float afSecondsPassed);
};

class Atmosphere : public SkyObject {};
class Sun : public SkyObject {};

// src: PC_PDB_2019 (class Sky, 1152 bytes; only the members used here are named)
class Sky
{
public:
    virtual ~Sky();
    void UpdateColors();
    void UpdateFog();
    void UpdateInterior(float afSecondsPassed);

    uint8_t pad08[0x68];
    Atmosphere* pAtmosphere;     // +0x70
    void* pStars;                // +0x78
    Sun* pSun;                   // +0x80
    uint8_t pad88[0x20];
    NiColor SkyColor[19];        // +0xa8
    uint8_t pad18c[0x190];
    float fWindSpeed;            // +0x31c
    float fWindAngle;            // +0x320
    float fWindTurbulence;       // +0x324
    uint8_t pad328[0x158];
};

extern SettingT<INISettingCollection> fWindInteriorCellSpeed;
extern SettingT<INISettingCollection> fWindInteriorCellTurbulence;
extern SettingT<INISettingCollection> fWindSpeedLowestLowMultiplier;
extern SettingT<INISettingCollection> fWindSpeedHighestHighMultiplier;

// Interior sky color and the wind values handed to the renderer (names not in the symbols).
extern NiColor DAT_146722010;
extern float DAT_1438c5094;
extern float DAT_1438c5098;
extern float DAT_1438c509c;
extern float DAT_146721ad4;
extern float DAT_146721ad8;

// src: PC_PDB_2019 0x14064e3e0
void Sky::UpdateInterior(float afSecondsPassed)
{
    UpdateColors();
    UpdateFog();

    if (pAtmosphere)
        pAtmosphere->Update(this, afSecondsPassed);

    if (pSun)
        pSun->Update(this, afSecondsPassed);

    // Q14: the color is copied into a local before scaling (the game loads all three components first)
    NiColor kColor = SkyColor[12];
    DAT_146722010 = kColor * 0.83333f;

    // Q14: speed, turbulence, then angle (this order gives the game's store and reload pattern)
    fWindSpeed = fWindInteriorCellSpeed.uValue.f;
    fWindTurbulence = fWindInteriorCellTurbulence.uValue.f;
    fWindAngle = 0.0f;

    DAT_1438c5094 = fWindSpeed;
    DAT_1438c509c = fWindTurbulence;
    DAT_146721ad8 = ((1.0f - fWindTurbulence) + fWindTurbulence * fWindSpeedLowestLowMultiplier.uValue.f) * fWindSpeed;
    DAT_1438c5098 = ((1.0f - fWindTurbulence) + fWindTurbulence * fWindSpeedHighestHighMultiplier.uValue.f) * fWindSpeed;
    DAT_146721ad4 = fWindAngle;
}
}   // namespace f4m_14064e3e0

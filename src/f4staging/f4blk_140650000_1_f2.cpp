// src/f4staging/f4blk_140650000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1406510f0
namespace f4m_1406510f0 {
// src: PC_PDB_2019 (NiColor: r, g, b)
class NiColor
{
public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) { r = fR; g = fG; b = fB; }
    void Clamp();

    float r;
    float g;
    float b;
};

void ColorRGBtoCIELab(const NiColor& arRGB, NiColor& arLab);
void ColorCIELabToRGB(const NiColor& arLab, NiColor& arRGB);

// src: reasoned name (a packed RGBA color: one byte per channel)
struct ColorRGBA
{
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};

class TESWeather
{
public:
    unsigned char unknown000[0xa78];
    ColorRGBA kLightningColor;   // +0xa78 (reasoned name: the color the lightning flash is clamped to)
};

class TESClimate;

// src: PC_PDB_2019 (class Sky, 1152 bytes; only the members used here are named)
class Sky
{
public:
    // src: PC_PDB_2019 (Sky::COLOR_BLEND, 32 bytes)
    struct COLOR_BLEND
    {
        unsigned int uiRGBVal[4];
        float fBlend[4];
    };

    virtual ~Sky();

    void SetColor(NiColor& aColor, COLOR_BLEND* apColorBlend, float afAddFlash) const;

    unsigned char unknown008[0x40 - 0x8];
    TESClimate* pCurrentClimate;   // +0x40
    TESWeather* pCurrentWeather;   // +0x48
};

// src: reasoned name (one packed color to a 0..1 NiColor)
inline NiColor ToNiColor(const unsigned int& auiRGBVal)
{
    const unsigned char* pChannels = reinterpret_cast<const unsigned char*>(&auiRGBVal);
    const float fScale = 1.0f / 255.0f;
    return NiColor(pChannels[0] * fScale, pChannels[1] * fScale, pChannels[2] * fScale);
}

// src: PC_PDB_2019 0x1406510f0
void Sky::SetColor(NiColor& aColor, COLOR_BLEND* apColorBlend, float afAddFlash) const
{
    NiColor cie0;
    NiColor cie1;
    NiColor cie2;
    NiColor cie3;
    // Q14: the RGB inputs and the blended sum each live in their own block, so the sum reuses a dead input's stack slot
    // as in the game.
    {
        NiColor c0 = ToNiColor(apColorBlend->uiRGBVal[0]);
        NiColor c1 = ToNiColor(apColorBlend->uiRGBVal[1]);
        NiColor c2 = ToNiColor(apColorBlend->uiRGBVal[2]);
        NiColor c3 = ToNiColor(apColorBlend->uiRGBVal[3]);
        ColorRGBtoCIELab(c0, cie0);
        ColorRGBtoCIELab(c1, cie1);
        ColorRGBtoCIELab(c2, cie2);
        ColorRGBtoCIELab(c3, cie3);
    }
    {
        NiColor ciesum;
        ciesum.r = cie0.r * apColorBlend->fBlend[0] + cie1.r * apColorBlend->fBlend[1] + cie2.r * apColorBlend->fBlend[2] + cie3.r * apColorBlend->fBlend[3];
        ciesum.g = cie0.g * apColorBlend->fBlend[0] + cie1.g * apColorBlend->fBlend[1] + cie2.g * apColorBlend->fBlend[2] + cie3.g * apColorBlend->fBlend[3];
        ciesum.b = cie0.b * apColorBlend->fBlend[0] + cie1.b * apColorBlend->fBlend[1] + cie2.b * apColorBlend->fBlend[2] + cie3.b * apColorBlend->fBlend[3];
        ColorCIELabToRGB(ciesum, aColor);
    }

    if (aColor.r < 0.0f)
        aColor.r = 0.0f;
    if (aColor.g < 0.0f)
        aColor.g = 0.0f;
    if (aColor.b < 0.0f)
        aColor.b = 0.0f;
    aColor.Clamp();

    if (afAddFlash > 1.0f)
        afAddFlash = 1.0f;
    if (afAddFlash > 0.0f)
    {
        aColor.r += afAddFlash;
        aColor.g += afAddFlash;
        aColor.b += afAddFlash;
        if (pCurrentWeather)
        {
            const float fScale = 1.0f / 255.0f;
            const float fMaxR = pCurrentWeather->kLightningColor.r * fScale;
            if (aColor.r > fMaxR)
                aColor.r = fMaxR;
            else if (aColor.r < 0.0f)
                aColor.r = 0.0f;
            const float fMaxG = pCurrentWeather->kLightningColor.g * fScale;
            if (aColor.g > fMaxG)
                aColor.g = fMaxG;
            else if (aColor.g < 0.0f)
                aColor.g = 0.0f;
            const float fMaxB = pCurrentWeather->kLightningColor.b * fScale;
            if (aColor.b > fMaxB)
                aColor.b = fMaxB;
            else if (aColor.b < 0.0f)
                aColor.b = 0.0f;
            return;
        }
    }
    aColor.Clamp();
}
}   // namespace f4m_1406510f0

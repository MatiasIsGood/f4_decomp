// src/f4staging/f4blk_140650000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140652b00
namespace f4m_140652b00 {
// Object whose nine output values are blended between two sampled sets.
struct BlendOwner_140652b00
{
    char pad00[0x38];
    float blendFactor;          // 0x38
    char pad3C[0x2D0 - 0x3C];
    float fixed0;               // 0x2D0
    float fixed1;               // 0x2D4
    char pad2D8[0x2E0 - 0x2D8];
    float fixed2;               // 0x2E0
    float fixed3;               // 0x2E4
    float fixed4;               // 0x2E8
    float fixed5;               // 0x2EC
    char pad2F0[0x2F4 - 0x2F0];
    float fixed6;               // 0x2F4
    float fixed7;               // 0x2F8
    float fixed8;               // 0x2FC
    char pad300[0x328 - 0x300];
    float outPair[2];           // 0x328
    char pad330[0x338 - 0x330];
    float outQuad[4];           // 0x338
    char pad348[0x34C - 0x348];
    float out6;                 // 0x34C
    float out7;                 // 0x350
    float out8;                 // 0x354
    char pad358[0x394 - 0x358];
    unsigned int flags;         // 0x394

    bool UsesFixedSource() const { return ((flags >> 23) & 1) != 0; }
};

void* FUN_140658180(BlendOwner_140652b00* owner);
void* FUN_140658400(BlendOwner_140652b00* owner);
void FUN_140653a20(BlendOwner_140652b00* owner, void* source, float* v0, float* v1, float* v2, float* v3,
                   float* v4, float* v5, float* v6, float* v7, float* v8);

void FUN_140652b00(BlendOwner_140652b00* owner)
{
    if (!(owner->blendFactor <= 0.0f))
    {
        float from0 = 0.0f, to0 = 0.0f;
        float from1 = 0.0f, to1 = 0.0f;
        float from2 = 0.0f, to2 = 0.0f;
        float from3 = 0.0f, to3 = 0.0f;
        float from4 = 0.0f, to4 = 0.0f;
        float from5 = 0.0f, to5 = 0.0f;
        float from6 = 0.0f, to6 = 0.0f;
        float from7 = 0.0f, to7 = 0.0f;
        float from8 = 0.0f, to8 = 0.0f;

        FUN_140653a20(owner, FUN_140658180(owner), &to0, &to1, &to2, &to3, &to4, &to5, &to6, &to7, &to8);

        if (owner->UsesFixedSource())
        {
            from0 = owner->fixed0;
            from1 = owner->fixed1;
            from2 = owner->fixed2;
            from3 = owner->fixed3;
            from4 = owner->fixed4;
            from5 = owner->fixed5;
            from6 = owner->fixed6;
            from7 = owner->fixed7;
            from8 = owner->fixed8;
        }
        else
        {
            FUN_140653a20(owner, FUN_140658400(owner), &from0, &from1, &from2, &from3, &from4, &from5, &from6,
                          &from7, &from8);
        }

        owner->outPair[0] = (to0 - from0) * owner->blendFactor + from0;
        owner->outPair[1] = (to1 - from1) * owner->blendFactor + from1;
        owner->outQuad[0] = (to2 - from2) * owner->blendFactor + from2;
        owner->outQuad[1] = (to3 - from3) * owner->blendFactor + from3;
        owner->outQuad[2] = (to4 - from4) * owner->blendFactor + from4;
        owner->outQuad[3] = (to5 - from5) * owner->blendFactor + from5;
        owner->out6 = (to6 - from6) * owner->blendFactor + from6;
        owner->out7 = (to7 - from7) * owner->blendFactor + from7;
        owner->out8 = (to8 - from8) * owner->blendFactor + from8;
    }
    else
    {
        FUN_140653a20(owner, FUN_140658180(owner), &owner->outPair[0], &owner->outPair[1], &owner->outQuad[0], &owner->outQuad[1],
                      &owner->outQuad[2], &owner->outQuad[3], &owner->out6, &owner->out7, &owner->out8);
    }
}
}   // namespace f4m_140652b00

// @f4 0x140652f40
namespace f4m_140652f40 {
class NiColor
{
  public:
    float r, g, b;
    NiColor& operator+=(const NiColor& rhs)
    {
        r += rhs.r;
        g += rhs.g;
        b += rhs.b;
        return *this;
    }
    NiColor& operator*=(float fScalar)
    {
        r *= fScalar;
        g *= fScalar;
        b *= fScalar;
        return *this;
    }
    NiColor operator+(const NiColor& rhs) const
    {
        NiColor out(*this);
        out += rhs;
        return out;
    }
    NiColor operator*(float fScalar) const
    {
        NiColor out(*this);
        out *= fScalar;
        return out;
    }
};

class BGSDirectionalAmbientLightingColors
{
  public:
    unsigned uiColorValuesA[7];
    float fFresnelPower;
};

class TESWeather
{
  public:
    enum ColorTime
    {
    };
    unsigned char weatherData[0xe78];
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors[8];
};

class Sky
{
  public:
    struct COLOR_BLEND
    {
        unsigned uiRGBVal[4];
        float fBlend[4];
    };
    unsigned char skyState[0x3b8];
    NiColor DirectionalAmbientColorsA[3][2], AmbientSpecularTint;
    float fAmbientSpecularFresnel;
    void SetDirectionalAmbientBlend(COLOR_BLEND* apColorBlend, TESWeather* apCurrentWeather,
                                    TESWeather* apLastWeather, TESWeather::ColorTime aeTime1,
                                    TESWeather::ColorTime aeTime2);
};

extern void FUN_1427d64e0(const NiColor (*const aColorA)[2], const NiColor& arSpecularTint,
                          float afFresnelTerm);

// src: PC_PDB_2019 0x140652f40
void Sky::SetDirectionalAmbientBlend(COLOR_BLEND* apColorBlend, TESWeather* apCurrentWeather,
                                     TESWeather* apLastWeather, TESWeather::ColorTime aeTime1,
                                     TESWeather::ColorTime aeTime2)
{
    if (!apCurrentWeather)
        return;

    const float channelScale = 1.0f / 255.0f;
    for (unsigned i = 0; i < 7; ++i)
    {
        NiColor& out = i == 6 ? AmbientSpecularTint : DirectionalAmbientColorsA[i / 2][i % 2];
        const unsigned firstPacked =
                           apCurrentWeather->DirectionalAmbientLightingColors[aeTime1].uiColorValuesA[i],
                       secondPacked =
                           apCurrentWeather->DirectionalAmbientLightingColors[aeTime2].uiColorValuesA[i];

        NiColor firstColor;
        firstColor.r = static_cast<unsigned char>(firstPacked);
        firstColor.g = static_cast<unsigned char>(static_cast<unsigned short>(firstPacked) >> 8);
        firstColor.b = static_cast<unsigned char>(firstPacked >> 16);
        NiColor secondColor;
        secondColor.r = static_cast<unsigned char>(secondPacked);
        secondColor.g = static_cast<unsigned char>(static_cast<unsigned short>(secondPacked) >> 8);
        secondColor.b = static_cast<unsigned char>(secondPacked >> 16);

        firstColor *= channelScale;
        secondColor *= channelScale;
        out = firstColor * apColorBlend->fBlend[0] + secondColor * apColorBlend->fBlend[1];

        if (apLastWeather)
        {
            const unsigned firstPacked =
                               apLastWeather->DirectionalAmbientLightingColors[aeTime1].uiColorValuesA[i],
                           secondPacked =
                               apLastWeather->DirectionalAmbientLightingColors[aeTime2].uiColorValuesA[i];

            NiColor firstColor;
            firstColor.r = static_cast<unsigned char>(firstPacked);
            firstColor.g = static_cast<unsigned char>(static_cast<unsigned short>(firstPacked) >> 8);
            firstColor.b = static_cast<unsigned char>(firstPacked >> 16);
            NiColor secondColor;
            secondColor.r = static_cast<unsigned char>(secondPacked);
            secondColor.g = static_cast<unsigned char>(static_cast<unsigned short>(secondPacked) >> 8);
            secondColor.b = static_cast<unsigned char>(secondPacked >> 16);

            firstColor *= channelScale;
            secondColor *= channelScale;
            out += firstColor * apColorBlend->fBlend[2] + secondColor * apColorBlend->fBlend[3];
        }
    }

    fAmbientSpecularFresnel =
        apCurrentWeather->DirectionalAmbientLightingColors[aeTime1].fFresnelPower * apColorBlend->fBlend[0] +
        apCurrentWeather->DirectionalAmbientLightingColors[aeTime2].fFresnelPower * apColorBlend->fBlend[1];

    if (apLastWeather)
        fAmbientSpecularFresnel +=
            apLastWeather->DirectionalAmbientLightingColors[aeTime1].fFresnelPower * apColorBlend->fBlend[2] +
            apLastWeather->DirectionalAmbientLightingColors[aeTime2].fFresnelPower * apColorBlend->fBlend[3];

    FUN_1427d64e0(DirectionalAmbientColorsA, AmbientSpecularTint, fAmbientSpecularFresnel);
}
}   // namespace f4m_140652f40

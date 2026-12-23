// src/f4staging/f4blk_140310000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <math.h>

// @f4 0x140311dd0
namespace f4m_140311dd0 {
extern const float DAT_142c5b73c;
static float DAT_1436e310c = 6.28318548f;
extern SettingT<GameSettingCollection> fEffectShaderFillEdgeMinFadeRate;

class NiColorA {
  public:
    float r, g, b, a;

    NiColorA() {}
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    NiColorA(const NiColorA& value) : r(value.r), g(value.g), b(value.b), a(value.a) {}
    NiColorA(unsigned color) {
        r = static_cast<unsigned char>(color);
        g = static_cast<unsigned char>(static_cast<unsigned short>(color) >> 8);
        b = static_cast<unsigned char>(color >> 16);
        a = 0.0f;
    }
    NiColorA& operator*=(float scale) {
        r *= scale;
        g *= scale;
        b *= scale;
        a *= scale;
        return *this;
    }
};

class BSEffectShaderData {
  public:
    char textures[0x2c];
    NiColorA FillColor, RimColor;
    float fBaseFillScale, fBaseFillAlpha, fBaseRimAlpha;
    float fUOffset, fVOffset;
    char renderState[0x1c];
    unsigned char ucAlphaTestRef;
};

class BGSSoundDescriptorForm;
struct EffectShaderData {
    unsigned eTextureBlendModeSource, eTextureBlendOperation, eTextureZTestFunction, uiFillColor1;
    float fFillAlphaFadeInTime, fFillAlphaFullTime, fFillAlphaFadeOutTime, fFillAlphaPersistentPercent;
    float fFillAlphaPulseAmplitude, fFillAlphaPulseFrequency, fFillTextureUAnimSpeed,
        fFillTextureVAnimSpeed;
    float fEdgeExponentValue;
    unsigned uiEdgeColor;
    float fEdgeAlphaFadeInTime, fEdgeAlphaFullTime, fEdgeAlphaFadeOutTime, fEdgeAlphaPersistentPercent;
    float fEdgeAlphaPulseAmplitude, fEdgeAlphaPulseFrequency, fFillAlphaFullPercent,
        fEdgeAlphaFullPercent;
    unsigned eTextureBlendModeDest;
    float fAlphaTestStartTime, fAlphaTestEndTime, fAlphaTestStartValue, fAlphaTestEndValue;
    BGSSoundDescriptorForm* pAmbientSound;
    unsigned uiFillColor2, uiFillColor3;
    float fFillColorScaleA[3], fFillColorTimeA[3];
    unsigned uiFlags;
    float fFillTextureUScale, fFillTextureVScale;
    unsigned char ucBoneDepth;
};

namespace BSResource {
struct ID;
}

class TESModel : public BaseFormComponent {
  public:
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned* pAddonsA;
    unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials, cFlags;
};

class TESEffectShader : public TESForm, public TESModel {
    EffectShaderData Data;

  public:
    void AnimateEffectShader(BSEffectShaderData* apData, float afTimeDelta, float afAlphaTime,
                             float afTime, bool abFade);
};

// The call passes the receiver first, then three floats in registers and the fade flag on the stack.
// @f4-second-body 0x140312360
float FUN_140312360(TESEffectShader* self, float afCurrentValue, float afTimeDelta, float afTime,
                    bool abFade, float afFadeIn, float afFadeOut, float afFullTime, float afFullValue,
                    float afPersistentValue, float afMinFadeRate) {
    float result;
    if (abFade && afTime > afFadeIn + afFullTime) {
        if (afFadeOut > 0.0f) {
            float rate = (afPersistentValue != 0.0f ? afPersistentValue : afFullValue) / afFadeOut;
            if (rate < afMinFadeRate)
                rate = afMinFadeRate;
            afCurrentValue -= rate * afTimeDelta;
            result = 0.0f > afCurrentValue ? 0.0f : afCurrentValue;
        } else {
            result = 0.0f;
        }
    } else if (afTime < afFadeIn) {
        float next = afTimeDelta / afFadeIn * afFullValue + afCurrentValue;
        result = afFullValue < next ? afFullValue : next;
    } else if ((afTime -= afFadeIn) < afFullTime) {
        result = afFullValue;
    } else if ((afTime -= afFullTime) < afFadeOut) {
        afCurrentValue -= fabsf(afFullValue - afPersistentValue) * (afTimeDelta / afFadeOut);
        result = afPersistentValue > afCurrentValue ? afPersistentValue : afCurrentValue;
    } else {
        result = afPersistentValue;
    }
    return result;
}

extern NiColorA FUN_140312b10(const float* apKeyTimes, const NiColorA* apKeyValues, unsigned auiNumKeys,
                              float afCurrentTime);

static inline float clampToRange(float value, float low, float high) {
    if (value > high)
        value = high;
    else if (value < low)
        value = low;
    return value;
}

static inline float animateKeys(const float* times, const float* values, unsigned count, float time) {
    const float t = clampToRange(time, times[0], times[count - 1]);
    unsigned next = 0;
    while (next < count && t > times[next])
        ++next;
    unsigned prev = next ? next - 1 : 0;
    const float& end = times[next];
    const float& start = times[prev];
    if (start != end)
        return (t - start) / (end - start) * (values[next] - values[prev]) + values[prev];
    return values[prev];
}

// src: PC_PDB_2019 0x140311dd0
void TESEffectShader::AnimateEffectShader(BSEffectShaderData* apData, float afTimeDelta,
                                          float afAlphaTime, float afTime, bool abFade) {
    if (!apData)
        return;

    NiColorA fillColorA[3];
    fillColorA[0] = NiColorA(Data.uiFillColor1);
    fillColorA[0] *= DAT_142c5b73c;
    fillColorA[1] = NiColorA(Data.uiFillColor2);
    fillColorA[1] *= DAT_142c5b73c;
    fillColorA[2] = NiColorA(Data.uiFillColor3);
    fillColorA[2] *= DAT_142c5b73c;
    NiColorA newFillColor = FUN_140312b10(Data.fFillColorTimeA, fillColorA, 3, afTime);
    apData->FillColor = newFillColor;
    apData->fBaseFillScale = animateKeys(Data.fFillColorTimeA, Data.fFillColorScaleA, 3, afTime);

    apData->fBaseFillAlpha = FUN_140312360(
        this, apData->fBaseFillAlpha, afTimeDelta, afAlphaTime, abFade, Data.fFillAlphaFadeInTime,
        Data.fFillAlphaFadeOutTime, Data.fFillAlphaFullTime, Data.fFillAlphaFullPercent,
        Data.fFillAlphaPersistentPercent, fEffectShaderFillEdgeMinFadeRate.Float());
    float phase = afTime * DAT_1436e310c;
    apData->FillColor.a =
        clampToRange(apData->fBaseFillAlpha * (1.0f + sinf(phase * Data.fFillAlphaPulseFrequency) *
                                                          Data.fFillAlphaPulseAmplitude),
                     0.0f, 1.0f);

    apData->fBaseRimAlpha = FUN_140312360(
        this, apData->fBaseRimAlpha, afTimeDelta, afAlphaTime, abFade, Data.fEdgeAlphaFadeInTime,
        Data.fEdgeAlphaFadeOutTime, Data.fEdgeAlphaFullTime, Data.fEdgeAlphaFullPercent,
        Data.fEdgeAlphaPersistentPercent, fEffectShaderFillEdgeMinFadeRate.Float());
    apData->RimColor.a =
        clampToRange(apData->fBaseRimAlpha * (1.0f + sinf(phase * Data.fEdgeAlphaPulseFrequency) *
                                                         Data.fEdgeAlphaPulseAmplitude),
                     0.0f, 1.0f);

    apData->fUOffset += afTimeDelta * Data.fFillTextureUAnimSpeed;
    apData->fVOffset += afTimeDelta * Data.fFillTextureVAnimSpeed;

    unsigned alphaRef;
    if (Data.fAlphaTestStartTime == Data.fAlphaTestEndTime) {
        alphaRef = static_cast<unsigned>(Data.fAlphaTestStartValue);
    } else {
        float t = clampToRange(afTime, Data.fAlphaTestStartTime, Data.fAlphaTestEndTime);
        alphaRef = static_cast<unsigned>((t - Data.fAlphaTestStartTime) /
                                             (Data.fAlphaTestEndTime - Data.fAlphaTestStartTime) *
                                             (Data.fAlphaTestEndValue - Data.fAlphaTestStartValue) +
                                         Data.fAlphaTestStartValue);
    }
    apData->ucAlphaTestRef = static_cast<unsigned char>(alphaRef);
}
}   // namespace f4m_140311dd0

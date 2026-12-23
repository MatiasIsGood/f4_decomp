// src/f4staging/f4blk_1401d0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1401d51f0
namespace f4m_1401d51f0 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

struct ModifierTranslation { float values[54]; };
extern ModifierTranslation DAT_1458d9ed0[2][17];   // pOldModifierTranslationTable
extern const float DAT_142c48d60;

namespace LipSynchUtility {
void UpdateOldModifier(unsigned int auiModifier, float const* apData, SEX aeSex);
}

// src: PC_PDB_2019 0x1401d51f0
void LipSynchUtility::UpdateOldModifier(unsigned int auiModifier, float const* apData, SEX aeSex)
{
    if (auiModifier >= 17 || !apData)
        return;
    float* dst = DAT_1458d9ed0[aeSex][auiModifier].values;
    float* end = dst + 54;
    for (; dst != end; ++dst, ++apData) {
        float v = *apData;
        if (v < DAT_142c48d60)
            v = v < 0.0f ? 0.0f : v;
        else
            v = DAT_142c48d60;
        *dst = v;
    }
}
}   // namespace f4m_1401d51f0

// @f4 0x1401d5ba0
namespace f4m_1401d5ba0 {
enum SEX {
    SEX_MALE,
    SEX_FEMALE,
};

namespace LipSynchUtility {
void TranslateFrameFromOldLipToNewMorphs(const float* apSource, float* apDest, unsigned int auiNumChannels, SEX aeSex);
void TranslateFrameFromOldLipModifierToNewMorphs(const float* apSource, float* apDest, unsigned int auiNumChannels, SEX aeSex);
}  // namespace LipSynchUtility

// The time of one lip-sync frame (30 frames a second).
static const float LIP_FRAME_TIME = 1.0f / 30.0f;
static const float LIP_FADE_RATE = 5.0f;
// The channels of the current morph set, the phonemes of the old lip format and its modifiers.
static const unsigned int LIP_MAX_CHANNELS = 54;
static const unsigned int LIP_OLD_PHONEME_COUNT = 43;
static const unsigned int LIP_OLD_MODIFIER_COUNT = 8;

class LipSynchAnim {
public:
    bool GetPhonemesForTime(float afTime, float* apDest, unsigned int auiNumChannels, SEX aeSex);

    unsigned int iNumFrames;            // +0x00
    int iStartingFrame;                 // +0x04
    unsigned int uiNumPhonemeTargets;   // +0x08
    float** ppPhonemes;                 // +0x10
    float** ppModifiers;                // +0x18
    float* pPhonemes;                   // +0x20
    bool bHasGestures;                  // +0x28
    unsigned int uiVersionNumber;       // +0x2c
};

// Writes the morph weights for afTime into apDest: the frame at that time blended toward the next one, faded out past
// the last frame. Returns whether the weights changed (always true for the old per-frame format).
// src: PC_PDB_2019 0x1401d5ba0
bool LipSynchAnim::GetPhonemesForTime(float afTime, float* apDest, unsigned int auiNumChannels, SEX aeSex) {
    bool bChanged = false;
    afTime += iStartingFrame < 0 ? static_cast<float>(-iStartingFrame) * LIP_FRAME_TIME : 0.0f;
    const unsigned int uiNumChannels = auiNumChannels < LIP_MAX_CHANNELS ? auiNumChannels : LIP_MAX_CHANNELS;
    const unsigned int uiNumTargets = uiNumPhonemeTargets;
    const float fTotalTime = static_cast<float>(iNumFrames) * LIP_FRAME_TIME;
    if (afTime > fTotalTime) {
        for (unsigned int i = 0; i < uiNumChannels; ++i) {
            if (apDest[i] != 0.0f) {
                bChanged = true;
                i = uiNumChannels;
            }
        }
        memset(apDest, 0, uiNumChannels * sizeof(float));
        return bChanged;
    }

    bool bLastFrame = false;
    float fFrame = afTime / LIP_FRAME_TIME;
    unsigned int uiFrame = static_cast<unsigned int>(fFrame);
    float fBlend;
    if (uiFrame >= iNumFrames) {
        fBlend = 1.0f - (afTime - fTotalTime) * LIP_FADE_RATE;
        if (fBlend > 1.0f) {
            fBlend = 1.0f;
        } else if (fBlend < 0.0f) {
            fBlend = 0.0f;
        }
        uiFrame = iNumFrames > 1 ? iNumFrames - 1 : 0;
        bLastFrame = true;
    } else {
        fBlend = fFrame - floorf(fFrame);
    }

    if (pPhonemes) {
        const float* pFrame = &pPhonemes[uiFrame * uiNumTargets];
        for (unsigned int i = 0; i < uiNumChannels; ++i) {
            if (fBlend * pFrame[i] != apDest[i]) {
                bChanged = true;
                i = uiNumChannels;
            }
        }
        if (!bLastFrame && fBlend != 0.0f && uiFrame + 1 < iNumFrames) {
            const float* pNextFrame = &pFrame[uiNumTargets];
            for (unsigned int i = 0; i < uiNumChannels; ++i) {
                const float fCurrent = pFrame[i];
                apDest[i] = (pNextFrame[i] - fCurrent) * fBlend + fCurrent;
            }
        } else {
            memcpy_s(apDest, uiNumChannels * 4, pFrame, uiNumChannels * 4);
        }
    } else if (ppPhonemes) {
        const unsigned int uiNumPhonemes = uiNumTargets < LIP_OLD_PHONEME_COUNT ? uiNumTargets : LIP_OLD_PHONEME_COUNT;
        float fphonemeValueForCurrentTime[LIP_OLD_PHONEME_COUNT];
        memcpy_s(fphonemeValueForCurrentTime, uiNumPhonemes * 4, ppPhonemes[uiFrame], uiNumPhonemes * 4);
        if (!bLastFrame && fBlend != 0.0f && uiFrame + 1 < iNumFrames) {
            float fnextFrame[LIP_OLD_PHONEME_COUNT];
            memcpy_s(fnextFrame, uiNumPhonemes * 4, ppPhonemes[uiFrame + 1], uiNumPhonemes * 4);
            for (unsigned int i = 0; i < uiNumPhonemes; ++i) {
                fphonemeValueForCurrentTime[i] = (fnextFrame[i] - fphonemeValueForCurrentTime[i]) * fBlend + fphonemeValueForCurrentTime[i];
            }
        }
        if (uiNumPhonemeTargets >= LIP_OLD_PHONEME_COUNT) {
            LipSynchUtility::TranslateFrameFromOldLipToNewMorphs(fphonemeValueForCurrentTime, apDest, uiNumChannels, aeSex);
        } else {
            memcpy_s(apDest, uiNumPhonemes * sizeof(float), fphonemeValueForCurrentTime, uiNumPhonemes * sizeof(float));
        }

        if (bHasGestures) {
            float fmodifierValueForCurrentTime[LIP_OLD_MODIFIER_COUNT];
            memcpy_s(fmodifierValueForCurrentTime, sizeof(fmodifierValueForCurrentTime), ppModifiers[uiFrame], sizeof(fmodifierValueForCurrentTime));
            if (!bLastFrame && fBlend != 0.0f && uiFrame + 1 < iNumFrames) {
                float fnextModifiers[LIP_OLD_MODIFIER_COUNT];
                memcpy_s(fnextModifiers, sizeof(fnextModifiers), ppModifiers[uiFrame + 1], sizeof(fnextModifiers));
                for (unsigned int i = 0; i < LIP_OLD_MODIFIER_COUNT; ++i) {
                    fmodifierValueForCurrentTime[i] = fmodifierValueForCurrentTime[i] + (fnextModifiers[i] - fmodifierValueForCurrentTime[i]) * fBlend;
                }
            }
            LipSynchUtility::TranslateFrameFromOldLipModifierToNewMorphs(fmodifierValueForCurrentTime, apDest, uiNumChannels, aeSex);
            // The strongest modifier weight of this frame; not used further in this build.
            float fStrongestModifier = 0.0f;
            for (unsigned int m = 0; m < LIP_OLD_MODIFIER_COUNT; ++m) {
                if (fmodifierValueForCurrentTime[m] > fStrongestModifier) {
                    fStrongestModifier = fmodifierValueForCurrentTime[m];
                }
            }
        }
        return true;
    }
    return bChanged;
}
}   // namespace f4m_1401d5ba0

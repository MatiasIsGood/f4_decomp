// src/f4staging/f4blk_140640000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14064cb40
namespace f4m_14064cb40 {
// src: PC_PDB_2019 0x14064cb40

// src: PC_PDB_2019 0x14064cb40
class NiColor {
public:
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}

    NiColor& operator*=(float fScalar) {
        r *= fScalar;
        g *= fScalar;
        b *= fScalar;
        return *this;
    }

    NiColor operator*(float fScalar) const {
        NiColor result = *this;
        result *= fScalar;
        return result;
    }

    NiColor& operator+=(const NiColor& c) {
        r += c.r;
        g += c.g;
        b += c.b;
        return *this;
    }

    static const NiColor BLACK;
};

// src: PC_PDB_2019 0x14064cb40
namespace NVGodrays {
    struct MediumSettings {
        NiColor vScatterAir;
        NiColor vScatterFwd;
        NiColor vScatterBack;
        float fScatterFwdPhase;
        float fScatterBackPhase;
    };

    struct PostprocessSettings {
        float fIntensity;
    };
}

// src: PC_PDB_2019 0x14064cb40
class BGSGodRays {
public:
    struct GodRaysData {
        NiColor ColorAir;
        NiColor ColorBack;
        NiColor ColorFwd;
        float Intensity;
        float ScatterAir;
        float ScatterBack;
        float ScatterFwd;
        float PhaseBack;
        float PhaseFwd;
    };

    void* pVftable;
    uint64_t uiFormFlagsAndID[3];
    GodRaysData Data;
};

// src: PC_PDB_2019 0x14064cb40
class TESClimate {
public:
    uint64_t aBaseFields[16];
    uint8_t ucData[6];
};

// src: PC_PDB_2019 0x14064cb40
class TESWeather {
public:
    enum ColorTime {
        CT_SUNRISE = 0,
        CT_DAY = 1,
        CT_SUNSET = 2,
        CT_NIGHT = 3,
        CT_EARLY_SUNRISE = 4,
        CT_LATE_SUNRISE = 5,
        CT_EARLY_SUNSET = 6,
        CT_LATE_SUNSET = 7,
        CT_COUNT = 8
    };

    uint64_t aHeader[455];
    BGSGodRays* pGodRaysA[8];
};

// src: PC_PDB_2019 0x14064cb40
class TESObjectCELL {
public:
    BGSGodRays* GetGodRays() const;
};

// src: PC_PDB_2019 0x14064cb40
class TES {
public:
    uint64_t aFields[11];
    TESObjectCELL* pInteriorCell;
};

extern "C" {
    extern float DAT_1459db910;
    extern float DAT_1459db90c;
    extern const NiColor DAT_145c0a048;
    extern TES* DAT_145aa4288;
}

// src: PC_PDB_2019 0x14064cb40
void GetTimes(
    float afGameHour,
    TESWeather::ColorTime& aeTime1,
    TESWeather::ColorTime& aeTime2,
    float& afWeight1,
    float& afWeight2,
    float afBeginSunrise,
    float afEndSunrise,
    float afBeginSunset,
    float afEndSunset);

// src: PC_PDB_2019 0x14064cb40
class Sky {
public:
    enum SKY_MODE {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_SKYDOME_ONLY = 2,
        SM_FULL = 3
    };

    uint64_t aHead[8];
    TESClimate* pCurrentClimate;
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    uint32_t aMid[192];
    float fCurrentGameHour;
    float fLastWeatherUpdate;
    float fCurrentWeatherPct;
    float fLastWindDirection;
    float fLastWindDirectionRange;
    SKY_MODE eMode;
    uint32_t aFlagsGap[9];
    uint32_t uiFlags;

    float GetBeginSunriseColors();
    float GetEndSunsetColors();

    float GetEndSunriseColors() {
        if ((uiFlags & 0x400) && pCurrentClimate) {
            DAT_1459db90c = static_cast<float>(pCurrentClimate->ucData[1]) * (1.0f / 6.0f);
            uiFlags &= ~0x400;
        }
        return DAT_1459db90c;
    }

    float GetBeginSunsetColors() {
        if ((uiFlags & 0x800) && pCurrentClimate) {
            DAT_1459db910 = static_cast<float>(pCurrentClimate->ucData[2]) * (1.0f / 6.0f);
            uiFlags &= ~0x800;
        }
        return DAT_1459db910;
    }

    void GetGodraysSettings(NVGodrays::MediumSettings* apMedium, NVGodrays::PostprocessSettings* apPost);
};

// src: PC_PDB_2019 0x14064cb40
void Sky::GetGodraysSettings(NVGodrays::MediumSettings* apMedium, NVGodrays::PostprocessSettings* apPost) {
    TESWeather::ColorTime timeIdx[2] = { TESWeather::CT_DAY, TESWeather::CT_SUNRISE };
    float fTimeWeights[2] = { 1.0f, 0.0f };

    float fBeginSunset = GetBeginSunsetColors();
    float fEndSunrise = GetEndSunriseColors();
    float fGameHour = fCurrentGameHour;
    GetTimes(
        fGameHour,
        timeIdx[0],
        timeIdx[1],
        fTimeWeights[0],
        fTimeWeights[1],
        GetBeginSunriseColors(),
        fEndSunrise,
        fBeginSunset,
        GetEndSunsetColors());

    TESWeather* pWeathers[2] = { pCurrentWeather, pLastWeather };
    float fWeatherWeights[2] = { fCurrentWeatherPct, 1.0f - fCurrentWeatherPct };
    NiColor kAirColor(0.18f, 0.46f, 1.0f);

    apMedium->vScatterAir = DAT_145c0a048;
    apMedium->vScatterFwd = DAT_145c0a048;
    apMedium->vScatterBack = DAT_145c0a048;
    const uint64_t uZeroPhase = 0;
    memcpy(&apMedium->fScatterFwdPhase, &uZeroPhase, sizeof(uZeroPhase));
    apPost->fIntensity = 0.0f;

    TESObjectCELL* pCell = DAT_145aa4288->pInteriorCell;
    if (pCell && eMode != SM_FULL) {
        BGSGodRays* pGodRays = pCell->GetGodRays();
        if (pGodRays) {
            apMedium->vScatterAir += kAirColor * pGodRays->Data.ScatterAir;
            apMedium->vScatterFwd += pGodRays->Data.ColorFwd * pGodRays->Data.ScatterFwd;
            apMedium->vScatterBack += pGodRays->Data.ColorBack * pGodRays->Data.ScatterBack;
            apMedium->fScatterFwdPhase += pGodRays->Data.PhaseFwd;
            apMedium->fScatterBackPhase += pGodRays->Data.PhaseBack;
            apPost->fIntensity += pGodRays->Data.Intensity;
        } else {
            apMedium->vScatterAir += NiColor(0.60f, 1.52f, 3.31f);
            apMedium->vScatterFwd += NiColor(2.0f, 2.0f, 2.0f);
            apMedium->vScatterBack += NiColor(1.0f, 1.0f, 1.0f);
            apMedium->fScatterFwdPhase += 0.75f;
            apMedium->fScatterBackPhase += 0.0f;
            apPost->fIntensity += 1.0f;
        }
    } else {
        for (uint32_t i = 0; i < 2; i++) {
            if (pWeathers[i]) {
                for (uint32_t j = 0; j < 2; j++) {
                    float fWeight = fWeatherWeights[i] * fTimeWeights[j];
                    uint32_t uiTime = static_cast<uint32_t>(timeIdx[j]);
                    BGSGodRays* pGodRays = (uiTime < TESWeather::CT_COUNT)
                        ? pWeathers[i]->pGodRaysA[uiTime]
                        : 0;
                    if (pGodRays) {
                        apMedium->vScatterAir += kAirColor * (pGodRays->Data.ScatterAir * fWeight);
                        apMedium->vScatterFwd += pGodRays->Data.ColorFwd * (pGodRays->Data.ScatterFwd * fWeight);
                        apMedium->vScatterBack += pGodRays->Data.ColorBack * (pGodRays->Data.ScatterBack * fWeight);
                        apMedium->fScatterFwdPhase += pGodRays->Data.PhaseFwd * fWeight;
                        apMedium->fScatterBackPhase += pGodRays->Data.PhaseBack * fWeight;
                        apPost->fIntensity += pGodRays->Data.Intensity * fWeight;
                    } else {
                        apMedium->vScatterAir += NiColor(0.60f, 1.52f, 3.31f) * fWeight;
                        apMedium->vScatterFwd += NiColor(2.0f, 2.0f, 2.0f) * fWeight;
                        apMedium->vScatterBack += NiColor(1.0f, 1.0f, 1.0f) * fWeight;
                        apMedium->fScatterFwdPhase += 0.75f * fWeight;
                        apMedium->fScatterBackPhase += 0.0f * fWeight;
                        apPost->fIntensity += 1.0f * fWeight;
                    }
                }
            } else {
                float fWeight = fWeatherWeights[i];
                apMedium->vScatterAir += NiColor(0.60f, 1.52f, 3.31f) * fWeight;
                apMedium->vScatterFwd += NiColor(2.0f, 2.0f, 2.0f) * fWeight;
                apMedium->vScatterBack += NiColor(1.0f, 1.0f, 1.0f) * fWeight;
                apMedium->fScatterFwdPhase += 0.75f * fWeight;
                apMedium->fScatterBackPhase += 0.0f * fWeight;
                apPost->fIntensity += 1.0f * fWeight;
            }
        }
    }
}
}   // namespace f4m_14064cb40

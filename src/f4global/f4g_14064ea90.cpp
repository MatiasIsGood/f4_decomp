#include "NiPointer.h"
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

class BGSLightingTemplate;
class ExtraDataList;
class TESObjectCELL;

class NiColor {
  public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) : r(fR), g(fG), b(fB) {}
    NiColor &operator*=(float fScalar) {
        r *= fScalar;
        g *= fScalar;
        b *= fScalar;
        return *this;
    }
    float r, g, b;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;


struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        BSHandleRefObject *entryObject = rEntry.spPointer;
        spSmartPointerOut = static_cast<TESObjectREFR *>(entryObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class TESWeather {
  public:
    enum ColorTime {};
    // Fog has four scale curves. Other sky colors keep their original intensity.
    float GetFogColorScale(int aeColorType, ColorTime aeTime) const {
        unsigned int uiScale = 0;
        switch (aeColorType) {
        case 1:
            break;
        case 12:
            uiScale = 1;
            break;
        case 17:
            uiScale = 2;
            break;
        case 18:
            uiScale = 3;
            break;
        default:
            uiScale = 4;
            break;
        }
        if (uiScale >= 4)
            return 1.0f;
        return FogColorScales[uiScale][aeTime];
    }
    char weatherAndCloudData[0xac8];
    unsigned int uiColorData[19][8];
    float FogColorScales[4][8];
};

class Clouds {
  public:
    char layerGeometry[0x310];
    NiColor pColors[32];
    float fAlpha[32];
    unsigned short usNumLayers;
};

class TES;
extern TES *DAT_145aa4288;
class TES {
  public:
    char worldState[0x58];
    TESObjectCELL *pInteriorCell;
    static TES *GetSingleton() { return DAT_145aa4288; }
    TESObjectCELL *GetInteriorCell() const { return pInteriorCell; }
};

extern NiColor DAT_145c0a048; // NiColor::BLACK
extern NiColor DAT_146722d30; // the shader manager's color, copied from SkyColor[15]
extern float DAT_143718e10;   // setting: flash multiplier for the directional color
extern float DAT_143718e28;   // setting: flash multiplier for the ambient color

class Sky {
  public:
    struct COLOR_BLEND {
        unsigned int uiRGBVal[4];
        float fBlend[4];
    };
    enum SKY_MODE {};

    char sceneRoots[0x28];
    BGSLightingTemplate *pExtLightingOverride;
    ObjectRefHandle hCurrentRoom;
    ObjectRefHandle hPreviousRoom;
    float fLightingTransition;
    char transitionAndClimate[0x48 - 0x3c];
    TESWeather *pCurrentWeather;
    TESWeather *pLastWeather;
    char weatherAndSkyObjects[0x88 - 0x58];
    Clouds *pClouds;
    char moonsAndPrecipitation[0xa8 - 0x90];
    NiColor SkyColor[19];
    char previousLightingAndFog[0x310 - 0x18c];
    NiColor SunSpecularColor;
    char windFogAndTime[0x36c - 0x31c];
    SKY_MODE eMode;
    char skySounds[0x378 - 0x370];
    float fFlash;
    char flashAndMoonTimers[0x394 - 0x37c];
    unsigned int uiFlags;

    bool TestFlag(unsigned int uiBit) const { return (uiFlags >> uiBit) & 1; }
    void UpdateColors();
};

extern BGSLightingTemplate *FUN_140658180(const Sky *self); // Sky::GetCurrentRoomLightingTemplate
extern BGSLightingTemplate *FUN_140658400(const Sky *self); // Sky::GetPreviousRoomLightingTemplate
extern void FUN_1403b01c0(TESObjectCELL *self, NiColor &acolColor);
extern void FUN_1403b00d0(TESObjectCELL *self, NiColor &acolColor);
extern void FUN_1403b0440(TESObjectCELL *self, NiColor &acolColor);
extern void FUN_1403b0540(TESObjectCELL *self, NiColor &acolColor);
extern void FUN_1403b0700(TESObjectCELL *self, NiColor &acolColor);
extern void FUN_1403b0800(TESObjectCELL *self, NiColor &acolColor);
extern void FUN_1403b11a0(const TESObjectCELL *self, NiColor (*aDAColors)[2], NiColor &arAmbSpecTint,
                          float &arFresnel);
extern void FUN_1406537e0(Sky *self, BGSLightingTemplate *apTemplate, NiColor &arDirColor,
                          NiColor &arAmbientColor, NiColor &arFogColorNear, NiColor &arFogColorFar,
                          NiColor &arFogColorHighNear, NiColor &arFogColorHighFar);
extern void FUN_1406523f0(Sky *self); // Sky::UpdateColorsFromTemplate
extern void FUN_140653d40(Sky *self, BGSLightingTemplate *apTemplate0, BGSLightingTemplate *apTemplate1,
                          float afBlend, NiColor (*aColors)[2], NiColor &arSpecularTint,
                          float &arSpecularFresnel);
extern void FUN_1427d64e0(const NiColor (*aColorA)[2], const NiColor &arSpecularTint, float afFresnelTerm);
extern void FUN_140653280(Sky *self, Sky::COLOR_BLEND &aColorBlend, TESWeather::ColorTime &aeTime1,
                          TESWeather::ColorTime &aeTime2);
extern void FUN_1406510f0(const Sky *self, NiColor &aColor, Sky::COLOR_BLEND *apColorBlend, float afAddFlash);
extern unsigned int FUN_14048c220(const TESWeather *self, unsigned int auiLayer,
                                  TESWeather::ColorTime aeColorTime);
extern float FUN_14048c2b0(const TESWeather *self, unsigned int auiLayer, TESWeather::ColorTime aeColorTime);
extern BGSLightingTemplate *FUN_140091a90(const ExtraDataList *self);
extern void FUN_140378cd0(BGSLightingTemplate *self, NiColor &acolColor);
extern void FUN_140378c50(BGSLightingTemplate *self, NiColor &acolColor);
extern void FUN_140378e00(BGSLightingTemplate *self, NiColor &acolColor);
extern void FUN_140378e60(BGSLightingTemplate *self, NiColor &acolColor);
extern void FUN_140378ec0(BGSLightingTemplate *self, NiColor &acolColor);
extern void FUN_140378f20(BGSLightingTemplate *self, NiColor &acolColor);
extern void FUN_140652f40(Sky *self, Sky::COLOR_BLEND *apColorBlend, TESWeather *apCurrentWeather,
                          TESWeather *apLastWeather, TESWeather::ColorTime aeTime1,
                          TESWeather::ColorTime aeTime2);

// Keep the room alive until its lighting template has been read.
static inline BGSLightingTemplate *GetRoomLightingTemplate(const ObjectRefHandle &ahRoom) {
    NiPointer<TESObjectREFR> spRoom;
    FUN_14000ac90(ahRoom, spRoom);
    return spRoom ? FUN_140091a90(spRoom->spExtraList.pPtr) : 0;
}

// Keep both pairs of weights while the packed colors change for each layer.
struct BlendWeights {
    float lastSecond, lastFirst, currentSecond, currentFirst;
};
static __forceinline BlendWeights GetWeights(const Sky::COLOR_BLEND &cb) {
    BlendWeights weights;
    weights.lastSecond = cb.fBlend[3];
    weights.lastFirst = cb.fBlend[2];
    weights.currentSecond = cb.fBlend[1];
    weights.currentFirst = cb.fBlend[0];
    return weights;
}

// src: PC_PDB_2019 0x14064ea90
void Sky::UpdateColors() {
    if (eMode == 0) {
        SkyColor[4] = NiColor(0.95f, 0.85f, 0.85f);
        SkyColor[3] = NiColor(0.35f, 0.35f, 0.43f);
        if (pClouds) {
            for (int i = 0; i < pClouds->usNumLayers; ++i) {
                pClouds->pColors[i] = NiColor(0.1f, 0.1f, 0.1f);
                pClouds->fAlpha[i] = 1.0f;
            }
        }
        SunSpecularColor = DAT_145c0a048;
        SkyColor[8] = SunSpecularColor;
        SkyColor[5] = SunSpecularColor;
        SkyColor[0] = SunSpecularColor;
        SkyColor[12] = SunSpecularColor;
        SkyColor[1] = SunSpecularColor;
        SkyColor[7] = SunSpecularColor;
        SkyColor[18] = SunSpecularColor;
        SkyColor[17] = SunSpecularColor;
        SkyColor[9] = SkyColor[4];
    } else if (eMode == 1) {
        NiColor directionalambient[3][2];
        NiColor ambientspecular;
        float ffresnel = 1.0f;
        if (FUN_140658180(this) || FUN_140658400(this) || TestFlag(23)) {
            FUN_1406523f0(this);
            FUN_140653d40(this, FUN_140658180(this), FUN_140658400(this), fLightingTransition, directionalambient,
                          ambientspecular, ffresnel);
            FUN_1427d64e0(directionalambient, ambientspecular, ffresnel);
        } else if (TES::GetSingleton() && TES::GetSingleton()->GetInteriorCell()) {
            FUN_1403b01c0(TES::GetSingleton()->GetInteriorCell(), SkyColor[4]);
            FUN_1403b00d0(TES::GetSingleton()->GetInteriorCell(), SkyColor[3]);
            FUN_1403b0440(TES::GetSingleton()->GetInteriorCell(), SkyColor[1]);
            FUN_1403b0540(TES::GetSingleton()->GetInteriorCell(), SkyColor[12]);
            FUN_1403b0700(TES::GetSingleton()->GetInteriorCell(), SkyColor[17]);
            FUN_1403b0800(TES::GetSingleton()->GetInteriorCell(), SkyColor[18]);
            FUN_1403b11a0(TES::GetSingleton()->GetInteriorCell(), directionalambient, ambientspecular, ffresnel);
            FUN_1427d64e0(directionalambient, ambientspecular, ffresnel);
        } else if (pExtLightingOverride) {
            FUN_1406537e0(this, pExtLightingOverride, SkyColor[4], SkyColor[3], SkyColor[1], SkyColor[12],
                          SkyColor[17], SkyColor[18]);
            FUN_140653d40(this, pExtLightingOverride, 0, 0.0f, directionalambient, ambientspecular, ffresnel);
            FUN_1427d64e0(directionalambient, ambientspecular, ffresnel);
        }
        SunSpecularColor = SkyColor[12];
        SkyColor[8] = SkyColor[12];
        SkyColor[5] = SkyColor[12];
        SkyColor[0] = SkyColor[12];
        SkyColor[7] = SkyColor[12];
        if (pClouds) {
            for (int i = 0; i < pClouds->usNumLayers; ++i) {
                pClouds->pColors[i] = SkyColor[12];
                pClouds->fAlpha[i] = 1.0f;
            }
        }
        SkyColor[9] = SkyColor[4];
    } else {
        COLOR_BLEND cb;
        TESWeather::ColorTime aeTime1;
        TESWeather::ColorTime aeTime2;
        FUN_140653280(this, cb, aeTime1, aeTime2);
        const BlendWeights weights = GetWeights(cb);
        for (int i = 0; i < 19; ++i) {
            TESWeather::ColorTime first, second;
            TESWeather *current = pCurrentWeather;
            TESWeather *last = pLastWeather;
            if (current) {
                first = aeTime1;
                second = aeTime2;
                cb.uiRGBVal[0] = current->uiColorData[i][first];
                cb.uiRGBVal[1] = current->uiColorData[i][second];
                if (last) {
                    cb.uiRGBVal[2] = last->uiColorData[i][first];
                    cb.uiRGBVal[3] = last->uiColorData[i][second];
                } else {
                    cb.uiRGBVal[2] = 0;
                    cb.uiRGBVal[3] = 0;
                }
            } else {
                first = aeTime1;
                second = aeTime2;
            }
            float fflash = 0.0f;
            if (!last) {
                if (i == 4)
                    fflash = DAT_143718e10 * fFlash;
                else if (i == 3)
                    fflash = DAT_143718e28 * fFlash;
            }
            FUN_1406510f0(this, SkyColor[i], &cb, fflash);
            if (i == 1 || i == 12 || i == 17 || i == 18) {
                float fCurrent1 = pCurrentWeather->GetFogColorScale(i, first);
                float fCurrent2 = pCurrentWeather->GetFogColorScale(i, second);
                float fLast1 = 0.0f;
                float fLast2 = 0.0f;
                if (pLastWeather) {
                    fLast1 = pLastWeather->GetFogColorScale(i, first);
                    fLast2 = pLastWeather->GetFogColorScale(i, second);
                }
                SkyColor[i] *= weights.currentFirst * fCurrent1 + weights.currentSecond * fCurrent2 +
                               weights.lastFirst * fLast1 + weights.lastSecond * fLast2;
            }
        }
        if (pClouds) {
            for (int i = 0; i < pClouds->usNumLayers; ++i) {
                TESWeather *current = pCurrentWeather;
                TESWeather *last = pLastWeather;
                float falpha = 1.0f;
                if (current) {
                    cb.uiRGBVal[0] = FUN_14048c220(current, i, aeTime1);
                    cb.uiRGBVal[1] = FUN_14048c220(current, i, aeTime2);
                    falpha = FUN_14048c2b0(current, i, aeTime1) * weights.currentFirst;
                    falpha += FUN_14048c2b0(current, i, aeTime2) * weights.currentSecond;
                    if (last) {
                        // Use the other weather when a cloud layer has no color at this time.
                        unsigned lastFirst = FUN_14048c220(last, i, aeTime1);
                        unsigned lastSecond = cb.uiRGBVal[3] = FUN_14048c220(last, i, aeTime2);
                        falpha += FUN_14048c2b0(last, i, aeTime1) * weights.lastFirst;
                        falpha += FUN_14048c2b0(last, i, aeTime2) * weights.lastSecond;

                        unsigned firstColor = cb.uiRGBVal[0];
                        unsigned secondColor = cb.uiRGBVal[1];
                        if (!firstColor)
                            firstColor = lastFirst;
                        if (!secondColor)
                            secondColor = lastSecond;
                        if (!lastFirst)
                            lastFirst = firstColor;
                        cb.uiRGBVal[2] = lastFirst;

                        // Q14: Keep both current colors live through the final fallback.
                        if (lastSecond) {
                            cb.uiRGBVal[0] = firstColor;
                            cb.uiRGBVal[1] = secondColor;
                        } else {
                            cb.uiRGBVal[0] = firstColor;
                            cb.uiRGBVal[3] = cb.uiRGBVal[1] = secondColor;
                        }
                    } else {
                        cb.uiRGBVal[2] = 0;
                        cb.uiRGBVal[3] = 0;
                    }
                }
                float fflash = 0.0f;
                if (!pLastWeather && i == 0)
                    fflash = fFlash;
                NiColor kcolor;
                FUN_1406510f0(this, kcolor, &cb, fflash);
                pClouds->pColors[i] = kcolor;
                pClouds->fAlpha[i] = falpha;
            }
        }
        NiColor directionalambient[3][2];
        NiColor ambientspecular;
        float ffresnel = 1.0f;
        SunSpecularColor = SkyColor[4];
        if (GetRoomLightingTemplate(hCurrentRoom) || GetRoomLightingTemplate(hPreviousRoom) || TestFlag(23)) {
            FUN_1406523f0(this);
            FUN_140653d40(this, GetRoomLightingTemplate(hCurrentRoom), GetRoomLightingTemplate(hPreviousRoom),
                          fLightingTransition, directionalambient, ambientspecular, ffresnel);
            FUN_1427d64e0(directionalambient, ambientspecular, ffresnel);
        } else if ((eMode == 2 && TES::GetSingleton()->GetInteriorCell()) || pExtLightingOverride) {
            if (pExtLightingOverride) {
                FUN_140378cd0(pExtLightingOverride, SkyColor[4]);
                FUN_140378c50(pExtLightingOverride, SkyColor[3]);
                FUN_140378e00(pExtLightingOverride, SkyColor[1]);
                FUN_140378e60(pExtLightingOverride, SkyColor[12]);
                FUN_140378ec0(pExtLightingOverride, SkyColor[17]);
                FUN_140378f20(pExtLightingOverride, SkyColor[18]);
                FUN_140653d40(this, pExtLightingOverride, 0, 0.0f, directionalambient, ambientspecular, ffresnel);
            } else {
                FUN_1403b01c0(TES::GetSingleton()->GetInteriorCell(), SkyColor[4]);
                FUN_1403b00d0(TES::GetSingleton()->GetInteriorCell(), SkyColor[3]);
                FUN_1403b0440(TES::GetSingleton()->GetInteriorCell(), SkyColor[1]);
                FUN_1403b0540(TES::GetSingleton()->GetInteriorCell(), SkyColor[12]);
                FUN_1403b0700(TES::GetSingleton()->GetInteriorCell(), SkyColor[17]);
                FUN_1403b0800(TES::GetSingleton()->GetInteriorCell(), SkyColor[18]);
                FUN_1403b11a0(TES::GetSingleton()->GetInteriorCell(), directionalambient, ambientspecular,
                              ffresnel);
            }
            SkyColor[9] = SkyColor[4];
            FUN_1427d64e0(directionalambient, ambientspecular, ffresnel);
        } else if (eMode == 3) {
            FUN_140652f40(this, &cb, pCurrentWeather, pLastWeather, aeTime1, aeTime2);
        }
    }
    DAT_146722d30 = SkyColor[15];
}

// src/f4staging/f4blk_140640000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14064f950
#pragma push_macro("INTERIOR_CELL")
namespace f4m_14064f950 {
class BGSLightingTemplate;
class TESObjectCELL;

struct TESWeatherFog {
  float fDayNear;
  float fDayFar;
  float fNightNear;
  float fNightFar;
  float fDayPower;
  float fNightPower;
  float fDayClamp;
  float fNightClamp;
  float fDayNearHeightMid;
  float fDayNearHeightRange;
  float fNightNearHeightMid;
  float fNightNearHeightRange;
  float fDayHighDensityScale;
  float fNightHighDensityScale;
  float fDayFarHeightMid;
  float fDayFarHeightRange;
  float fNightFarHeightMid;
  float fNightFarHeightRange;
};

class TESWeather {
public:
  char pad000[0xa80];
  TESWeatherFog FogData;
};

class Sky;
extern BGSLightingTemplate *FUN_140658180(const Sky *self);
extern BGSLightingTemplate *FUN_140658400(const Sky *self);
extern float FUN_140658090(Sky *self);
extern float FUN_140648aa0(Sky *self);
extern float FUN_140648af0(Sky *self);
extern float FUN_140658210(Sky *self);
extern float FUN_1403b0b70(TESObjectCELL *self);
extern float FUN_1403b0b00(TESObjectCELL *self);
extern float FUN_1403b0be0(TESObjectCELL *self);
extern float FUN_1403b0c50(TESObjectCELL *self);
extern float FUN_1403b0cc0(TESObjectCELL *self);
extern float FUN_1403b0d30(TESObjectCELL *self);
extern float FUN_1403b0da0(TESObjectCELL *self);
extern float FUN_1403b0e10(TESObjectCELL *self);
extern float FUN_1403b0e80(TESObjectCELL *self);
extern float FUN_140379060(BGSLightingTemplate *self);
extern float FUN_140379040(BGSLightingTemplate *self);
extern float FUN_140379080(BGSLightingTemplate *self);
extern float FUN_1403790a0(BGSLightingTemplate *self);
extern float FUN_1403790c0(BGSLightingTemplate *self);
extern float FUN_1403790e0(BGSLightingTemplate *self);
extern float FUN_140379100(BGSLightingTemplate *self);
extern float FUN_140379120(BGSLightingTemplate *self);
extern float FUN_140379140(BGSLightingTemplate *self);
extern void FUN_140652b00(Sky *self);

class TES;
extern TES *DAT_145aa4288;
class TES {
public:
  char pad00[0x58];
  TESObjectCELL *pInteriorCell;
  static TES *GetSingleton() { return DAT_145aa4288; }
  TESObjectCELL *GetInteriorCell() const { return pInteriorCell; }
};

#define INTERIOR_CELL TES::GetSingleton()->GetInteriorCell()
class Main {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual void Unk09();
  virtual void Unk0a();
  virtual void Unk0b();
  virtual void Unk0c();
  virtual void Unk0d();
  virtual void Unk0e();
  virtual void Unk0f();
  virtual void Unk10();
  virtual void Unk11();
  virtual void Unk12();
  virtual void Unk13();
  virtual void Unk14();
  virtual void Unk15();
  virtual void Unk16();
  virtual void Unk17();
  virtual void Unk18();
  virtual void Unk19();
  virtual void Unk1a();
  virtual void Unk1b();
  virtual void Unk1c();
  virtual void Unk1d();
  virtual void Unk1e();
  virtual void Unk1f();
  virtual void Unk20();
  virtual void Unk21();
  virtual void Unk22();
  virtual void Unk23();
  virtual void Unk24();
  virtual void Unk25();
  virtual void Unk26();
  virtual void Unk27();
  virtual void Unk28();
  virtual void Unk29();
  virtual void Unk2a();
  virtual void Unk2b();
  virtual void Unk2c();
  virtual void Unk2d();
  virtual void Unk2e();
  virtual void Unk2f();
  virtual void Unk30();
  virtual void Unk31();
  virtual void Unk32();
  virtual void Unk33();
  virtual void Unk34();
  virtual void Unk35();
  virtual void Unk36();
  virtual void Unk37();
  virtual void Unk38();
  virtual void Unk39();
  virtual void Unk3a();
  virtual void Unk3b();
  virtual void Unk3c();
  virtual void Unk3d();
  virtual void Unk3e();
  virtual void Unk3f();
  virtual void Unk40();
  virtual void Unk41();
  virtual void Unk42();
  virtual float GetFarClip();
};
extern Main *DAT_145aa4358;
extern bool DAT_1437497f1;
extern float DAT_14384e948;

class Sky {
public:
  char pad000[0x28];
  BGSLightingTemplate *pExtLightingOverride;
  char pad030[0x18];
  TESWeather *pCurrentWeather;
  TESWeather *pLastWeather;
  char pad058[0x328 - 0x58];
  float fFogDistances[8];
  float fFogHeight;
  float fFogPower;
  float fFogClamp;
  float fFogHighDensityScale;
  float fCurrentGameHour;
  float fLastWeatherUpdate;
  float fCurrentWeatherPct;
  float fLastWindDirection;
  float fLastWindDirectionRange;
  int eMode;
  char pad370[0x394 - 0x370];
  unsigned uiFlags;

  bool TestFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
  void UpdateFog();
};

// src: PC_PDB_2019 0x14064f950
void Sky::UpdateFog() {
  if (pCurrentWeather && eMode == 3) {
    if (FUN_140658180(this) || FUN_140658400(this) || TestFlag(23)) {
      FUN_140652b00(this);
    } else {
      float fsunriseBegin = FUN_140658090(this);
      float fsunriseEnd = FUN_140648aa0(this);
      float fsunsetBegin = FUN_140648af0(this);
      float fsunsetEnd = FUN_140658210(this);
      float fhour = fCurrentGameHour;
      float fday;
      if (fsunriseBegin < fhour && fhour < fsunriseEnd)
        fday = (fhour - fsunriseBegin) / (fsunriseEnd - fsunriseBegin);
      else if (fsunriseEnd <= fhour && fhour <= fsunsetBegin)
        fday = 1.0f;
      else if (fsunsetBegin < fhour && fhour < fsunsetEnd)
        fday = (fsunsetEnd - fhour) / (fsunsetEnd - fsunsetBegin);
      else
        fday = 0.0f;
      float fnight = 1.0f - fday;
      fFogDistances[0] = fnight * pCurrentWeather->FogData.fNightNear + fday * pCurrentWeather->FogData.fDayNear;
      fFogDistances[1] = fnight * pCurrentWeather->FogData.fNightFar + fday * pCurrentWeather->FogData.fDayFar;
      fFogDistances[4] =
          fnight * pCurrentWeather->FogData.fNightNearHeightMid + fday * pCurrentWeather->FogData.fDayNearHeightMid;
      fFogDistances[5] = fnight * pCurrentWeather->FogData.fNightNearHeightRange +
                         fday * pCurrentWeather->FogData.fDayNearHeightRange;
      fFogDistances[6] =
          fnight * pCurrentWeather->FogData.fNightFarHeightMid + fday * pCurrentWeather->FogData.fDayFarHeightMid;
      fFogDistances[7] = fnight * pCurrentWeather->FogData.fNightFarHeightRange +
                         fday * pCurrentWeather->FogData.fDayFarHeightRange;
      fFogPower = fnight * pCurrentWeather->FogData.fNightPower + fday * pCurrentWeather->FogData.fDayPower;
      fFogClamp = fnight * pCurrentWeather->FogData.fNightClamp + fday * pCurrentWeather->FogData.fDayClamp;
      fFogHighDensityScale = fnight * pCurrentWeather->FogData.fNightHighDensityScale +
                             fday * pCurrentWeather->FogData.fDayHighDensityScale;
      if (pLastWeather) {
        fFogDistances[0] *= fCurrentWeatherPct;
        fFogDistances[0] +=
            (fnight * pLastWeather->FogData.fNightNear + fday * pLastWeather->FogData.fDayNear) *
            (1.0f - fCurrentWeatherPct);
        fFogDistances[1] *= fCurrentWeatherPct;
        fFogDistances[1] += (fnight * pLastWeather->FogData.fNightFar + fday * pLastWeather->FogData.fDayFar) *
                            (1.0f - fCurrentWeatherPct);
        fFogDistances[4] *= fCurrentWeatherPct;
        fFogDistances[4] += (fnight * pLastWeather->FogData.fNightNearHeightMid +
                             fday * pLastWeather->FogData.fDayNearHeightMid) *
                            (1.0f - fCurrentWeatherPct);
        fFogDistances[5] *= fCurrentWeatherPct;
        fFogDistances[5] += (fnight * pLastWeather->FogData.fNightNearHeightRange +
                             fday * pLastWeather->FogData.fDayNearHeightRange) *
                            (1.0f - fCurrentWeatherPct);
        fFogDistances[6] *= fCurrentWeatherPct;
        fFogDistances[6] += (fnight * pLastWeather->FogData.fNightFarHeightMid +
                             fday * pLastWeather->FogData.fDayFarHeightMid) *
                            (1.0f - fCurrentWeatherPct);
        fFogDistances[7] *= fCurrentWeatherPct;
        fFogDistances[7] += (fnight * pLastWeather->FogData.fNightFarHeightRange +
                             fday * pLastWeather->FogData.fDayFarHeightRange) *
                            (1.0f - fCurrentWeatherPct);
        fFogPower *= fCurrentWeatherPct;
        fFogPower += (fnight * pLastWeather->FogData.fNightPower + fday * pLastWeather->FogData.fDayPower) *
                     (1.0f - fCurrentWeatherPct);
        fFogClamp *= fCurrentWeatherPct;
        fFogClamp += (fnight * pLastWeather->FogData.fNightClamp + fday * pLastWeather->FogData.fDayClamp) *
                     (1.0f - fCurrentWeatherPct);
        fFogHighDensityScale *= fCurrentWeatherPct;
        fFogHighDensityScale += (fnight * pLastWeather->FogData.fNightHighDensityScale +
                                 fday * pLastWeather->FogData.fDayHighDensityScale) *
                                (1.0f - fCurrentWeatherPct);
      }
    }
  } else if (eMode == 1 || eMode == 2) {
    if (FUN_140658180(this) || FUN_140658400(this) || TestFlag(23)) {
      FUN_140652b00(this);
    } else if (DAT_145aa4288 && DAT_145aa4288->pInteriorCell) {
      float ffar = FUN_1403b0b70(INTERIOR_CELL);
      if (!(ffar > 0.0f) || ffar > 163840.0f)
        ffar = 163840.0f;
      float fnear = FUN_1403b0b00(INTERIOR_CELL);
      if (!(fnear > 0.0f) || fnear > ffar)
        fnear = ffar * 0.17000002f;
      fFogDistances[0] = fnear;
      fFogDistances[1] = ffar;
      fFogDistances[4] = FUN_1403b0be0(INTERIOR_CELL);
      fFogDistances[5] = FUN_1403b0c50(INTERIOR_CELL);
      fFogDistances[6] = FUN_1403b0cc0(INTERIOR_CELL);
      fFogDistances[7] = FUN_1403b0d30(INTERIOR_CELL);
      fFogPower = FUN_1403b0da0(INTERIOR_CELL);
      fFogClamp = FUN_1403b0e10(INTERIOR_CELL);
      fFogHighDensityScale = FUN_1403b0e80(INTERIOR_CELL);
    } else if (pExtLightingOverride) {
      float ffar = FUN_140379060(pExtLightingOverride);
      if (!(ffar > 0.0f) || ffar > 163840.0f)
        ffar = 163840.0f;
      float fnear = FUN_140379040(pExtLightingOverride);
      if (!(fnear > 0.0f) || fnear > ffar)
        fnear = ffar * 0.17000002f;
      fFogDistances[0] = fnear;
      fFogDistances[1] = ffar;
      fFogDistances[4] = FUN_140379080(pExtLightingOverride);
      fFogDistances[5] = FUN_1403790a0(pExtLightingOverride);
      fFogDistances[6] = FUN_1403790c0(pExtLightingOverride);
      fFogDistances[7] = FUN_1403790e0(pExtLightingOverride);
      fFogPower = FUN_140379100(pExtLightingOverride);
      fFogClamp = FUN_140379120(pExtLightingOverride);
      fFogHighDensityScale = FUN_140379140(pExtLightingOverride);
    }
  } else {
    fFogDistances[0] = 163840.0f;
    fFogDistances[1] = 163841.0f;
    fFogDistances[4] = 0.0f;
    fFogDistances[5] = 20000.0f;
    fFogDistances[6] = 0.0f;
    fFogDistances[7] = 20000.0f;
    fFogPower = 1.0f;
    fFogClamp = 1.0f;
    fFogHighDensityScale = 1.0f;
  }
  if (!DAT_1437497f1) {
    float ffarClip = DAT_145aa4358->GetFarClip();
    float fminDistance = DAT_14384e948;
    fFogDistances[0] = fFogDistances[0] - (fFogDistances[1] - ffarClip) / (fFogDistances[1] - fminDistance) *
                                              (fFogDistances[0] - fminDistance);
    fFogDistances[1] = ffarClip;
    fFogDistances[0] = ffarClip < fFogDistances[0] ? ffarClip : fFogDistances[0];
  }
}
}   // namespace f4m_14064f950
#pragma pop_macro("INTERIOR_CELL")

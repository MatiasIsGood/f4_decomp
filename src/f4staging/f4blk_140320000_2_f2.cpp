// src/f4staging/f4blk_140320000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140322080
namespace f4m_140322080 {
struct NiRTTI {
  const char *pcName;
  const NiRTTI *pkBaseRTTI;
};

class NiLight {
public:
  virtual ~NiLight();
  virtual void *GetFlattenedSceneGraph();
  virtual const NiRTTI *GetRTTI() const;
  bool IsKindOf(const NiRTTI *pkRTTI) const {
    for (const NiRTTI *pkType = GetRTTI(); pkType; pkType = pkType->pkBaseRTTI)
      if (pkType == pkRTTI)
        return true;
    return false;
  }
};

extern NiRTTI DAT_145c09018;

class NiPointLight : public NiLight {
public:
  char pad[0x170 - 8];
  float m_fAtten0;
  float m_fAtten1;
  float m_fAtten2;
};

struct LightingState {
  char pad[0x58];
  void *pShadowCaster;
};
extern LightingState *DAT_145aa4288;
extern unsigned int DAT_1458e3740;

extern SettingT<INISettingCollection> DAT_1436e3b20; // fConstantValue
extern SettingT<INISettingCollection> DAT_1436e3b38; // bOutQuadInLin
extern SettingT<INISettingCollection> DAT_1436e3ac0; // eLinearMethod
extern SettingT<INISettingCollection> DAT_1436e3b50; // fLinearRadiusMult
extern SettingT<INISettingCollection> DAT_1436e3af0; // fLinearValue
extern SettingT<INISettingCollection> DAT_1436e3ad8; // eQuadraticMethod
extern SettingT<INISettingCollection> DAT_1436e3b68; // fQuadraticRadiusMult
extern SettingT<INISettingCollection> DAT_1436e3b08; // fQuadraticValue

// src: PC_PDB_2019 0x140322080
void SetLightAttenuation(NiLight *apLight, unsigned int aiRadius) {
  NiPointLight *pPointLight =
      apLight ? (apLight->IsKindOf(&DAT_145c09018) ? (NiPointLight *)apLight : 0)
              : 0;
  if (!pPointLight)
    return;

  pPointLight->m_fAtten0 = (DAT_1458e3740 & 1) ? DAT_1436e3b20.uValue.f : 0.0f;
  pPointLight->m_fAtten1 = 0.0f;
  pPointLight->m_fAtten2 = 0.0f;

  if ((DAT_1458e3740 & 2) ||
      (DAT_145aa4288->pShadowCaster && DAT_1436e3b38.uValue.b == true)) {
    float fRadius = (float)aiRadius * DAT_1436e3b50.uValue.f;
    switch (DAT_1436e3ac0.uValue.u) {
    case 0:
      pPointLight->m_fAtten1 = DAT_1436e3af0.uValue.f;
      break;
    case 1:
    default:
      pPointLight->m_fAtten1 =
          fRadius != 0.0f ? DAT_1436e3af0.uValue.f * (1.0f / fRadius) : 0.01f;
      break;
    case 2:
      pPointLight->m_fAtten1 = fRadius != 0.0f
                                   ? DAT_1436e3af0.uValue.f / (fRadius * fRadius)
                                   : 0.01f;
      break;
    }
  }

  if ((DAT_1458e3740 & 4) ||
      (!DAT_145aa4288->pShadowCaster && DAT_1436e3b38.uValue.b == true)) {
    float fRadius = (float)aiRadius * DAT_1436e3b68.uValue.f;
    switch (DAT_1436e3ad8.uValue.u) {
    case 0:
      pPointLight->m_fAtten2 = DAT_1436e3b08.uValue.f;
      break;
    case 1:
      pPointLight->m_fAtten2 =
          fRadius != 0.0f ? DAT_1436e3b08.uValue.f * (1.0f / (float)aiRadius)
                          : 0.01f;
      break;
    default:
      pPointLight->m_fAtten2 = fRadius != 0.0f
                                   ? DAT_1436e3b08.uValue.f / (fRadius * fRadius)
                                   : 0.01f;
      break;
    }
  }
}
}   // namespace f4m_140322080

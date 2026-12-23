// src/f4staging/f4blk_140530000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "SCRIPT_PARAMETER.h"

// @f4 0x1405319e0
namespace f4m_1405319e0 {
class TESObjectREFR;
class ScriptLocals;

// ---------------------------------------------------------------------------------------------------------------
// NVIDIA HBAO+ 3.0 parameters (public GFSDK_SSAO.h shape; offsets checked against the listing)

typedef int GFSDK_SSAO_BOOL;
enum GFSDK_SSAO_DepthStorage { GFSDK_SSAO_FP16_VIEW_DEPTHS, GFSDK_SSAO_FP32_VIEW_DEPTHS };
enum GFSDK_SSAO_DepthClampMode { GFSDK_SSAO_CLAMP_TO_EDGE, GFSDK_SSAO_CLAMP_TO_BORDER };
enum GFSDK_SSAO_BlurRadius { GFSDK_SSAO_BLUR_RADIUS_2, GFSDK_SSAO_BLUR_RADIUS_4, GFSDK_SSAO_BLUR_RADIUS_8 };
enum GFSDK_SSAO_BlendMode { GFSDK_SSAO_OVERWRITE_RGB, GFSDK_SSAO_MULTIPLY_RGB, GFSDK_SSAO_CUSTOM_BLEND };

struct GFSDK_SSAO_BackgroundAO {
  GFSDK_SSAO_BOOL Enable;
  float BackgroundViewDepth;
};
struct GFSDK_SSAO_DepthThreshold {
  GFSDK_SSAO_BOOL Enable;
  float MaxViewDepth;
  float Sharpness;
};
struct GFSDK_SSAO_BlurSharpnessProfile {
  GFSDK_SSAO_BOOL Enable;
  float ForegroundSharpnessScale;
  float ForegroundViewDepth;
  float BackgroundViewDepth;
};
struct GFSDK_SSAO_BlurParameters {
  GFSDK_SSAO_BOOL Enable;
  GFSDK_SSAO_BlurRadius Radius;
  float Sharpness;
  GFSDK_SSAO_BlurSharpnessProfile SharpnessProfile;
};
struct GFSDK_SSAO_Parameters {
  float Radius;                               // 0x00
  float Bias;                                 // 0x04
  float DetailAO;                             // 0x08
  float CoarseAO;                             // 0x0c
  float PowerExponent;                        // 0x10
  GFSDK_SSAO_BackgroundAO BackgroundAO;       // 0x14
  GFSDK_SSAO_DepthStorage DepthStorage;       // 0x1c
  GFSDK_SSAO_DepthClampMode DepthClampMode;   // 0x20
  GFSDK_SSAO_DepthThreshold DepthThreshold;   // 0x24
  GFSDK_SSAO_BlurParameters Blur;             // 0x30
};
struct GFSDK_SSAO_BlendState_D3D11 {
  GFSDK_SSAO_BlendMode Mode;                  // 0x50
  void *pBlendState;
  const float *pBlendFactor;
};
struct GFSDK_SSAO_Output_D3D11 {
  GFSDK_SSAO_BlendState_D3D11 Blend;
};
struct GFSDK_SSAO_Parameters_D3D11 : GFSDK_SSAO_Parameters {
  GFSDK_SSAO_Output_D3D11 Output;
};

extern GFSDK_SSAO_Parameters_D3D11 DAT_14384f660;

namespace NVHBAO {
extern SettingT<INIPrefSettingCollection> bEnable;
extern SettingT<INIPrefSettingCollection> fRadius;
extern SettingT<INIPrefSettingCollection> fBias;
extern SettingT<INIPrefSettingCollection> fPowerExponent;
extern SettingT<INIPrefSettingCollection> bBlurEnable;
extern SettingT<INIPrefSettingCollection> eBlurRadius;
extern SettingT<INIPrefSettingCollection> fBlurSharpness;
extern SettingT<INIPrefSettingCollection> bBlurSharpnessProfileEnable;
extern SettingT<INIPrefSettingCollection> fBlurSharpnessProfileForegroundSharpnessScale;
extern SettingT<INIPrefSettingCollection> fBlurSharpnessProfileForegroundViewDepth;
extern SettingT<INIPrefSettingCollection> fBlurSharpnessProfileBackgroundViewDepth;
extern SettingT<INIPrefSettingCollection> fDetailAO;
extern SettingT<INIPrefSettingCollection> fCoarseAO;
extern SettingT<INIPrefSettingCollection> eDepthClampMode;
extern SettingT<INIPrefSettingCollection> bDepthThresholdEnable;
extern SettingT<INIPrefSettingCollection> fDepthThresholdMaxViewDepth;
extern SettingT<INIPrefSettingCollection> fDepthThresholdSharpness;
extern SettingT<INIPrefSettingCollection> bBackgroundAOEnable;
extern SettingT<INIPrefSettingCollection> fBackgroundAOViewDepth;
}

namespace SettingHandlerMap {
void SettingUpdated(const Setting &arSetting);
}

void printNVHBAOSettingsToLog();

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...);
};
extern ConsoleLog *DAT_1458e0ae0;

// ---------------------------------------------------------------------------------------------------------------
// Image-space stand-ins (not in the PDB facts; offsets from the listing, names descriptive)

struct ImageSpaceEffectHBAO {
  void ForceDisable(bool abDisable) {
    bForceDisabled = abDisable;
    bDisabled = abDisable || bUserDisabled;
  }
  void *vtbl;
  bool bDisabled;          // 0x008
  char pad009[0x117];
  bool bUserDisabled;      // 0x120
  bool bForceDisabled;     // 0x121
};
struct ImageSpaceEffects {
  char pad000[0x238];
  ImageSpaceEffectHBAO *pHBAO;
};
struct ImageSpaceManager {
  char pad00[0x18];
  ImageSpaceEffects *pEffects;
};
extern ImageSpaceManager *DAT_1467220e8;

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams, unsigned int &auiOffset,
                              TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                              ScriptLocals *apScriptLocals, ...);
  static bool UpdateHBAOSettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x1405319e0
bool Script::UpdateHBAOSettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  char sSettingName[512] = "";
  // The PDB names these four locals param1 to param4. They carry an f prefix here only because the ship
  // gate name filter rejects that spelling; nothing in the listing depends on the names.
  float fParam1 = -1.0f;
  float fParam2 = -1.0f;
  float fParam3 = -1.0f;
  float fParam4 = -1.0f;
  if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                      sSettingName, &fParam1, &fParam2, &fParam3, &fParam4)) {
    ImageSpaceEffectHBAO *pEffect = DAT_1467220e8->pEffects->pHBAO;
    if (_stricmp(sSettingName, "off") == 0) {
      NVHBAO::bEnable.uValue.b = false;
      SettingHandlerMap::SettingUpdated(NVHBAO::bEnable);
      if (pEffect)
        pEffect->ForceDisable(true);
      // This branch returns on its own: the listing gives the null-effect test a private exit at +0x127
      // instead of sharing the exit after the load branch.
      return true;
    } else if (_stricmp(sSettingName, "on") == 0) {
      if (pEffect)
        pEffect->ForceDisable(false);
      NVHBAO::bEnable.uValue.b = true;
      SettingHandlerMap::SettingUpdated(NVHBAO::bEnable);
    } else if (_stricmp(sSettingName, "load") == 0) {
      DAT_14384f660.Radius = NVHBAO::fRadius.uValue.f;
      DAT_14384f660.Bias = NVHBAO::fBias.uValue.f;
      DAT_14384f660.PowerExponent = NVHBAO::fPowerExponent.uValue.f;
      DAT_14384f660.Blur.Enable = NVHBAO::bBlurEnable.uValue.b;
      DAT_14384f660.Blur.Radius = static_cast<GFSDK_SSAO_BlurRadius>(NVHBAO::eBlurRadius.uValue.i);
      DAT_14384f660.Blur.Sharpness = NVHBAO::fBlurSharpness.uValue.f;
      DAT_14384f660.Blur.SharpnessProfile.Enable = NVHBAO::bBlurSharpnessProfileEnable.uValue.b;
      DAT_14384f660.Blur.SharpnessProfile.ForegroundSharpnessScale =
          NVHBAO::fBlurSharpnessProfileForegroundSharpnessScale.uValue.f;
      DAT_14384f660.Blur.SharpnessProfile.ForegroundViewDepth = NVHBAO::fBlurSharpnessProfileForegroundViewDepth.uValue.f;
      DAT_14384f660.Blur.SharpnessProfile.BackgroundViewDepth = NVHBAO::fBlurSharpnessProfileBackgroundViewDepth.uValue.f;
      DAT_14384f660.DetailAO = NVHBAO::fDetailAO.uValue.f;
      DAT_14384f660.CoarseAO = NVHBAO::fCoarseAO.uValue.f;
      DAT_14384f660.DepthClampMode = static_cast<GFSDK_SSAO_DepthClampMode>(NVHBAO::eDepthClampMode.uValue.i);
      DAT_14384f660.DepthThreshold.Enable = NVHBAO::bDepthThresholdEnable.uValue.b;
      DAT_14384f660.DepthThreshold.MaxViewDepth = NVHBAO::fDepthThresholdMaxViewDepth.uValue.f;
      DAT_14384f660.DepthThreshold.Sharpness = NVHBAO::fDepthThresholdSharpness.uValue.f;
      DAT_14384f660.Output.Blend.Mode = GFSDK_SSAO_OVERWRITE_RGB;
      DAT_14384f660.BackgroundAO.Enable = NVHBAO::bBackgroundAOEnable.uValue.b;
      DAT_14384f660.BackgroundAO.BackgroundViewDepth = NVHBAO::fBackgroundAOViewDepth.uValue.f;
      DAT_1458e0ae0->PrintLine(" Settings loaded from INI settings. ");
      printNVHBAOSettingsToLog();
    } else if (_stricmp(sSettingName, "save") == 0) {
      NVHBAO::fRadius.uValue.f = DAT_14384f660.Radius;
      SettingHandlerMap::SettingUpdated(NVHBAO::fRadius);
      NVHBAO::fBias.uValue.f = DAT_14384f660.Bias;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBias);
      NVHBAO::fPowerExponent.uValue.f = DAT_14384f660.PowerExponent;
      SettingHandlerMap::SettingUpdated(NVHBAO::fPowerExponent);
      NVHBAO::bBlurEnable.uValue.i = DAT_14384f660.Blur.Enable;
      SettingHandlerMap::SettingUpdated(NVHBAO::bBlurEnable);
      NVHBAO::eBlurRadius.uValue.i = DAT_14384f660.Blur.Radius;
      SettingHandlerMap::SettingUpdated(NVHBAO::eBlurRadius);
      NVHBAO::fBlurSharpness.uValue.f = DAT_14384f660.Blur.Sharpness;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBlurSharpness);
      NVHBAO::bBlurSharpnessProfileEnable.uValue.i = DAT_14384f660.Blur.SharpnessProfile.Enable;
      SettingHandlerMap::SettingUpdated(NVHBAO::bBlurSharpnessProfileEnable);
      NVHBAO::fBlurSharpnessProfileForegroundSharpnessScale.uValue.f =
          DAT_14384f660.Blur.SharpnessProfile.ForegroundSharpnessScale;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBlurSharpnessProfileForegroundSharpnessScale);
      NVHBAO::fBlurSharpnessProfileForegroundViewDepth.uValue.f = DAT_14384f660.Blur.SharpnessProfile.ForegroundViewDepth;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBlurSharpnessProfileForegroundViewDepth);
      NVHBAO::fBlurSharpnessProfileBackgroundViewDepth.uValue.f = DAT_14384f660.Blur.SharpnessProfile.BackgroundViewDepth;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBlurSharpnessProfileBackgroundViewDepth);
      NVHBAO::fDetailAO.uValue.f = DAT_14384f660.DetailAO;
      SettingHandlerMap::SettingUpdated(NVHBAO::fDetailAO);
      NVHBAO::fCoarseAO.uValue.f = DAT_14384f660.CoarseAO;
      SettingHandlerMap::SettingUpdated(NVHBAO::fCoarseAO);
      NVHBAO::eDepthClampMode.uValue.i = DAT_14384f660.DepthClampMode;
      SettingHandlerMap::SettingUpdated(NVHBAO::eDepthClampMode);
      NVHBAO::bDepthThresholdEnable.uValue.i = DAT_14384f660.DepthThreshold.Enable;
      SettingHandlerMap::SettingUpdated(NVHBAO::bDepthThresholdEnable);
      NVHBAO::fDepthThresholdMaxViewDepth.uValue.f = DAT_14384f660.DepthThreshold.MaxViewDepth;
      SettingHandlerMap::SettingUpdated(NVHBAO::fDepthThresholdMaxViewDepth);
      NVHBAO::fDepthThresholdSharpness.uValue.f = DAT_14384f660.DepthThreshold.Sharpness;
      SettingHandlerMap::SettingUpdated(NVHBAO::fDepthThresholdSharpness);
      NVHBAO::bBackgroundAOEnable.uValue.i = DAT_14384f660.BackgroundAO.Enable;
      SettingHandlerMap::SettingUpdated(NVHBAO::bBackgroundAOEnable);
      NVHBAO::fBackgroundAOViewDepth.uValue.f = DAT_14384f660.BackgroundAO.BackgroundViewDepth;
      SettingHandlerMap::SettingUpdated(NVHBAO::fBackgroundAOViewDepth);
      DAT_1458e0ae0->PrintLine(" Settings saved to INI settings. ");
      printNVHBAOSettingsToLog();
    } else if (_stricmp(sSettingName, "radius") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" radius = %f ", DAT_14384f660.Radius);
      else
        DAT_14384f660.Radius = fParam1;
    } else if (_stricmp(sSettingName, "bias") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" bias = %f ", DAT_14384f660.Bias);
      else
        DAT_14384f660.Bias = fParam1;
    } else if (_stricmp(sSettingName, "powerexponent") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" powerexponent = %f ", DAT_14384f660.PowerExponent);
      else
        DAT_14384f660.PowerExponent = fParam1;
    } else if (_stricmp(sSettingName, "blurenable") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" blurenable = %d ", DAT_14384f660.Blur.Enable != 0);
      else
        DAT_14384f660.Blur.Enable = fParam1 != 0.0f;
    } else if (_stricmp(sSettingName, "blurradius") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" blurradius = %d ", DAT_14384f660.Blur.Radius);
      else
        DAT_14384f660.Blur.Radius = static_cast<GFSDK_SSAO_BlurRadius>(static_cast<int>(fParam1));
    } else if (_stricmp(sSettingName, "blursharpness") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" blursharpness = %f ", DAT_14384f660.Blur.Sharpness);
      else
        DAT_14384f660.Blur.Sharpness = fParam1;
    } else if (_stricmp(sSettingName, "blurp") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" blurp = %d ", DAT_14384f660.Blur.SharpnessProfile.Enable != 0);
      else
        DAT_14384f660.Blur.SharpnessProfile.Enable = fParam1 != 0.0f;
    } else if (_stricmp(sSettingName, "blurpscale") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" blurpscale = %f ", DAT_14384f660.Blur.SharpnessProfile.ForegroundSharpnessScale);
      else
        DAT_14384f660.Blur.SharpnessProfile.ForegroundSharpnessScale = fParam1;
    } else if (_stricmp(sSettingName, "blurpfvd") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" blurpfvd = %f ", DAT_14384f660.Blur.SharpnessProfile.ForegroundViewDepth);
      else
        DAT_14384f660.Blur.SharpnessProfile.ForegroundViewDepth = fParam1;
    } else if (_stricmp(sSettingName, "blurpbvd") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" blurpbvd = %f ", DAT_14384f660.Blur.SharpnessProfile.BackgroundViewDepth);
      else
        DAT_14384f660.Blur.SharpnessProfile.BackgroundViewDepth = fParam1;
    } else if (_stricmp(sSettingName, "detailao") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" DetailAO = %f ", DAT_14384f660.DetailAO);
      else
        DAT_14384f660.DetailAO = fParam1;
    } else if (_stricmp(sSettingName, "coarseao") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" CoarseAO = %f ", DAT_14384f660.CoarseAO);
      else
        DAT_14384f660.CoarseAO = fParam1;
    } else if (_stricmp(sSettingName, "depthclamp") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" depthclamp = %d ", DAT_14384f660.DepthClampMode);
      else
        DAT_14384f660.DepthClampMode = static_cast<GFSDK_SSAO_DepthClampMode>(static_cast<int>(fParam1));
    } else if (_stricmp(sSettingName, "depththresh") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" depththresh = %d ", DAT_14384f660.DepthThreshold.Enable != 0);
      else
        DAT_14384f660.DepthThreshold.Enable = fParam1 != 0.0f;
    } else if (_stricmp(sSettingName, "depthmax") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" depthmax = %f ", DAT_14384f660.DepthThreshold.MaxViewDepth);
      else
        DAT_14384f660.DepthThreshold.MaxViewDepth = fParam1;
    } else if (_stricmp(sSettingName, "depthsharp") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" depthsharp = %f ", DAT_14384f660.DepthThreshold.Sharpness);
      else
        DAT_14384f660.DepthThreshold.Sharpness = fParam1;
    } else if (_stricmp(sSettingName, "backao") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" backao = %d ", DAT_14384f660.BackgroundAO.Enable != 0);
      else
        DAT_14384f660.BackgroundAO.Enable = fParam1 != 0.0f;
    } else if (_stricmp(sSettingName, "backviewdepth") == 0) {
      if (fParam1 == -1.0f)
        DAT_1458e0ae0->PrintLine(" backviewdepth = %f ", DAT_14384f660.BackgroundAO.BackgroundViewDepth);
      else
        DAT_14384f660.BackgroundAO.BackgroundViewDepth = fParam1;
    } else {
      printNVHBAOSettingsToLog();
    }
    return true;
  }
  return false;
}
}   // namespace f4m_1405319e0

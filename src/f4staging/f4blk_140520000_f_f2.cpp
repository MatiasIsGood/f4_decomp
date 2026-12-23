// src/f4staging/f4blk_140520000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "Setting.h"

// @f4 0x14052fac0
namespace f4m_14052fac0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;

class NiColor {
public:
  float r;
  float g;
  float b;

  NiColor() {}
  NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
  NiColor operator*(float fScalar) const {
    NiColor result = *this;
    result.r *= fScalar;
    result.g *= fScalar;
    result.b *= fScalar;
    return result;
  }
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...);
};
extern ConsoleLog *DAT_1458e0ae0;

namespace SettingHandlerMap {
void SettingUpdated(const Setting &arSetting);
}

extern SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters;
extern SettingT<INIPrefSettingCollection> iNVGodraysQuality;

// Shadow cascade tuning for the volumetric lighting pass.
extern float DAT_1438c9ed0;
extern float DAT_1438c9ed4;
extern float DAT_1438c9ed8;
extern unsigned int DAT_1438c9edc;

// The console-controlled volumetric lighting state.
extern bool DAT_146732958;
extern bool DAT_146732959;
extern bool DAT_14673295a;
extern int DAT_14673295c;
extern float DAT_146732960;
extern float DAT_146732964;
extern float DAT_146732968;
extern unsigned int DAT_14673296c;
extern float DAT_146732970;
extern NiColor DAT_146732980;
extern NiColor DAT_146732990;
extern NiColor DAT_14673299c;
extern NiColor DAT_1467329a8;
extern float DAT_1467329b4;
extern float DAT_1467329b8;

static inline float Max(float a, float b) { return a > b ? a : b; }

static inline unsigned int Max(unsigned int a, unsigned int b) { return a > b ? a : b; }

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                              unsigned int &auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                              Script *apScript, ScriptLocals *apScriptLocals, ...);
  static bool UpdateGodraySettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                   TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                   ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x14052fac0
bool Script::UpdateGodraySettings(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  char sSettingName[512] = "";
  float param1 = -1.0f;
  float param2 = -1.0f;
  float param3 = -1.0f;
  float param4 = -1.0f;
  

  if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                      apScriptLocals, sSettingName, &param1, &param2, &param3, &param4)) {
    if (_stricmp(sSettingName, "off") == 0) {
      DAT_146732958 = true;
      return true;
    }
    if (_stricmp(sSettingName, "on") == 0) {
      DAT_146732958 = false;
      return true;
    }
    if (_stricmp(sSettingName, "forcespots") == 0) {
      bNVGodrays_ForceCasters.uValue.b = param1 >= 1.0f;
      SettingHandlerMap::SettingUpdated(bNVGodrays_ForceCasters);
      return true;
    }
    if (_stricmp(sSettingName, "bias") == 0) {
      if (param1 >= 0.0f) {
        DAT_1438c9ed0 = param1;
      }
      return true;
    }
    if (_stricmp(sSettingName, "taa") == 0) {
      if (param1 >= 0.0f) {
        DAT_1438c9ed4 = param1;
      }
      if (param2 >= 0.0f) {
        DAT_1438c9ed8 = param2;
      }
      return true;
    }
    if (_stricmp(sSettingName, "forcespots") == 0) {
      bNVGodrays_ForceCasters.uValue.b = param1 >= 1.0f;
      SettingHandlerMap::SettingUpdated(bNVGodrays_ForceCasters);
      return true;
    }
    if (_stricmp(sSettingName, "auto") == 0) {
      DAT_146732959 = false;
      return true;
    }
    if (_stricmp(sSettingName, "debug") == 0) {
      if (param1 >= 0.0f) {
        DAT_14673295c = (int)param1;
      } else {
        DAT_1458e0ae0->PrintLine("  gr debug <mode>");
        DAT_1458e0ae0->PrintLine("    1 - wireframe");
        DAT_1458e0ae0->PrintLine("    2 - godray-only");
      }
      return true;
    }
    if (_stricmp(sSettingName, "scatter") == 0) {
      if (param1 >= 0.0f && param2 >= 0.0f && param3 >= 0.0f) {
        NiColor air = DAT_146732990;
        NiColor fwd = DAT_14673299c;
        NiColor back = DAT_1467329a8;
        float fmax = Max(air.r, Max(air.g, air.b));
        if (fmax > 0.0f) {
          fmax = 1.0f / fmax;
          air = air * fmax;
        }
        fmax = Max(fwd.r, Max(fwd.g, fwd.b));
        if (fmax > 0.0f) {
          fmax = 1.0f / fmax;
          fwd = fwd * fmax;
        }
        fmax = Max(back.r, Max(back.g, back.b));
        if (fmax > 0.0f) {
          fmax = 1.0f / fmax;
          back = back * fmax;
        }
        DAT_146732990 = air * param1;
        DAT_14673299c = fwd * param2;
        DAT_1467329a8 = back * param3;
        DAT_146732959 = true;
      } else {
        DAT_1458e0ae0->PrintLine("  gr scatter <air> <fwd> <back>");
        DAT_1458e0ae0->PrintLine("    sets the scatter contributions");
      }
      return true;
    }
    if (_stricmp(sSettingName, "phase") == 0) {
      if (param1 > -1.0f && param2 > -1.0f) {
        DAT_1467329b4 = param1;
        DAT_1467329b8 = param2;
        DAT_146732959 = true;
        return false;
      }
      DAT_1458e0ae0->PrintLine("  gr phase <fwd> <back>");
      DAT_1458e0ae0->PrintLine("    sets the anisotropic scattering distributions");
      return false;
    }
    if (_stricmp(sSettingName, "air") == 0) {
      if (param1 >= 0.0f && param2 >= 0.0f && param3 >= 0.0f) {
        NiColor kcolor = DAT_146732990;
        float fmax = Max(kcolor.r, Max(kcolor.g, kcolor.b));
        if (!(fmax > 0.0f)) {
          fmax = 1.0f;
        }
        DAT_146732990 = NiColor(param1, param2, param3) * fmax;
        DAT_146732959 = true;
      } else {
        DAT_1458e0ae0->PrintLine("  gr air <r> <g> <b>");
        DAT_1458e0ae0->PrintLine("    sets the air-scattering component color");
      }
      return true;
    }
    if (_stricmp(sSettingName, "fwd") == 0) {
      if (param1 >= 0.0f && param2 >= 0.0f && param3 >= 0.0f) {
        NiColor kcolor = DAT_14673299c;
        float fmax = Max(kcolor.r, Max(kcolor.g, kcolor.b));
        if (!(fmax > 0.0f)) {
          fmax = 1.0f;
        }
        DAT_14673299c = NiColor(param1, param2, param3) * fmax;
        DAT_146732959 = true;
      } else {
        DAT_1458e0ae0->PrintLine("  gr fwd <r> <g> <b>");
        DAT_1458e0ae0->PrintLine("    sets the forward-scattering component");
      }
      return true;
    }
    if (_stricmp(sSettingName, "back") == 0) {
      if (param1 >= 0.0f && param2 >= 0.0f && param3 >= 0.0f) {
        NiColor kcolor = DAT_1467329a8;
        float fmax = Max(kcolor.r, Max(kcolor.g, kcolor.b));
        if (!(fmax > 0.0f)) {
          fmax = 1.0f;
        }
        DAT_1467329a8 = NiColor(param1, param2, param3) * fmax;
        DAT_146732959 = true;
      } else {
        DAT_1458e0ae0->PrintLine("  gr back <r> <g> <b>");
        DAT_1458e0ae0->PrintLine("    sets the back-scattering component");
      }
      return true;
    }
    if (_stricmp(sSettingName, "intensity") == 0) {
      if (param1 >= 0.0f) {
        DAT_146732960 = param1;
        DAT_146732959 = true;
      } else if (param1 < 0.0f) {
        DAT_1458e0ae0->PrintLine("  gr intensity <factor>");
        DAT_1458e0ae0->PrintLine("    Sets the intensity of the atmospheric effect");
      }
      return true;
    }
    if (_stricmp(sSettingName, "fog") == 0) {
      if (param1 >= 0.0f) {
        DAT_14673295a = (unsigned int)param1 == 1;
        return false;
      }
      DAT_1458e0ae0->PrintLine("  gr fog <0|1>");
      DAT_1458e0ae0->PrintLine("    Turn atmospheric fogging on/off");
      return false;
    }
    if (_stricmp(sSettingName, "fogcolor") == 0) {
      if (param1 >= 0.0f) {
        if (param2 >= 0.0f && param3 >= 0.0f) {
          DAT_146732980 = NiColor(param1, param2, param3);
        } else {
          DAT_146732980 = NiColor(param1, param1, param1);
        }
      } else {
        DAT_1458e0ae0->PrintLine("  gr fogcolor <factor>");
        DAT_1458e0ae0->PrintLine("  gr fogcolor <r> <g> <b>");
        DAT_1458e0ae0->PrintLine("    Sets the fog component");
      }
      return true;
    }
    if (_stricmp(sSettingName, "multiscatter") == 0) {
      if (param1 >= 0.0f) {
        DAT_146732970 = param1;
      } else if (param1 < 0.0f) {
        DAT_1458e0ae0->PrintLine("  gr multiscatter <factor>");
        DAT_1458e0ae0->PrintLine("    Sets the intensity of the fog multiscattering");
      }
      return true;
    }
    if (_stricmp(sSettingName, "scale") == 0) {
      if (param1 >= 0.0f) {
        DAT_146732964 = param1;
      } else {
        DAT_1458e0ae0->PrintLine("  gr scale <factor>");
        DAT_1458e0ae0->PrintLine("    Set the world scale factor");
      }
      return true;
    }
    if (_stricmp(sSettingName, "grid") == 0) {
      if (param1 >= 1.0f) {
        DAT_14673296c = (unsigned int)param1;
      } else {
        DAT_1458e0ae0->PrintLine("  gr grid <size>");
        DAT_1458e0ae0->PrintLine("    Sets the base godray grid resolution");
      }
      return true;
    }
    if (_stricmp(sSettingName, "neardist") == 0) {
      DAT_146732968 = param1;
      return true;
    }
    if (_stricmp(sSettingName, "quality") == 0) {
      if (param1 >= 0.0f) {
        iNVGodraysQuality.uValue.i = (int)param1;
        SettingHandlerMap::SettingUpdated(iNVGodraysQuality);
      } else {
        DAT_1458e0ae0->PrintLine("  gr quality <quality level>");
        DAT_1458e0ae0->PrintLine("    Sets the Godray rendering quality level");
      }
      return true;
    }
    if (_stricmp(sSettingName, "maxcascade") == 0) {
      if (param1 >= 0.0f) {
        DAT_1438c9edc = Max((unsigned int)param1, 1u);
      } else {
        DAT_1458e0ae0->PrintLine("  maxcascade = %u", DAT_1438c9edc);
      }
      return true;
    }
    if (_stricmp(sSettingName, "info") == 0) {
      DAT_1458e0ae0->PrintLine("Godray Settings");
      DAT_1458e0ae0->PrintLine("  phase = %.2f, %.2f", DAT_1467329b4, DAT_1467329b8);
      DAT_1458e0ae0->PrintLine("  air = %.2f, %.2f, %.2f", DAT_146732990.r, DAT_146732990.g, DAT_146732990.b);
      DAT_1458e0ae0->PrintLine("  fwd = %.2f, %.2f, %.2f", DAT_14673299c.r, DAT_14673299c.g, DAT_14673299c.b);
      DAT_1458e0ae0->PrintLine("  back = %.2f, %.2f, %.2f", DAT_1467329a8.r, DAT_1467329a8.g, DAT_1467329a8.b);
      DAT_1458e0ae0->PrintLine("  intensity = %.2f", DAT_146732960);
      DAT_1458e0ae0->PrintLine("  fog = %d | %.2f, %.2f, %.2f", DAT_14673295a, DAT_146732980.r, DAT_146732980.g,
                               DAT_146732980.b);
      DAT_1458e0ae0->PrintLine("  multiscatter = %.2f", DAT_146732970);
      DAT_1458e0ae0->PrintLine("  grid = %d", DAT_14673296c);
      DAT_1458e0ae0->PrintLine("  quality = %d", iNVGodraysQuality.uValue.i);
      DAT_1458e0ae0->PrintLine("  maxcascade = %u", DAT_1438c9edc);
      return true;
    }
    DAT_1458e0ae0->PrintLine("  gr <off|on>");
    DAT_1458e0ae0->PrintLine("  gr info");
    DAT_1458e0ae0->PrintLine("  gr debug <mode>");
    DAT_1458e0ae0->PrintLine("  gr scatter <air> <fwd> <back>");
    DAT_1458e0ae0->PrintLine("  gr phase <fwd> <back>");
    DAT_1458e0ae0->PrintLine("  gr air <r> <g> <b>");
    DAT_1458e0ae0->PrintLine("  gr fwd <r> <g> <b>");
    DAT_1458e0ae0->PrintLine("  gr back <r> <g> <b>");
    DAT_1458e0ae0->PrintLine("  gr fog <0|1>");
    DAT_1458e0ae0->PrintLine("  gr fogcolor <r> <g> <b>");
    DAT_1458e0ae0->PrintLine("  gr multiscatter <factor>");
    DAT_1458e0ae0->PrintLine("  gr intensity <factor>");
    DAT_1458e0ae0->PrintLine("  gr scale <factor>");
    DAT_1458e0ae0->PrintLine("  gr grid <size>");
    DAT_1458e0ae0->PrintLine("  gr quality <level>");
    DAT_1458e0ae0->PrintLine("  gr maxcascade <1-3>");
  }
  return false;
}
}   // namespace f4m_14052fac0

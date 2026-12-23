#include "Setting.h"
#include <stdlib.h>

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *,
                              unsigned &, TESObjectREFR *, TESObjectREFR *,
                              Script *, ScriptLocals *, ...);
  static bool SetINISettingFunction(const SCRIPT_PARAMETER *, const char *,
                                    TESObjectREFR *, TESObjectREFR *, Script *,
                                    ScriptLocals *, float &, unsigned &);
};
class ConsoleLog {
public:
  void PrintLine(const char *, ...);
};
class PlayerCamera {
public:
  char state[0x168];
  float fov;
  void ResetFOVToDefaults();
  bool InFirstPerson() const { return QCameraEquals(0); }

private:
  bool QCameraEquals(unsigned) const;
};
extern ConsoleLog *DAT_1458e0ae0;
extern PlayerCamera *DAT_1458ceb28;
extern __declspec(thread) bool DAT_146a8c830;
extern SettingT<INIPrefSettingCollection> iDifficultySetting_G;
extern SettingT<INISettingCollection> bStroud;
extern SettingT<INISettingCollection> DAT_14384e970, DAT_14384e988;
template <class Collection> struct SettingLookup : SettingT<Collection> {
  static Setting *Find(const char *key) {
    SettingT<Collection>::InitCollection();
    return SettingT<Collection>::pCollection->GetPtr(key);
  }
};
extern Setting &FUN_141c91f50(Setting *, const char *);
enum Setting::SETTING_TYPE : int {
  kBoolean,
  kChar,
  kUnsignedChar,
  kInteger,
  kUnsigned,
  kFloat,
  kString,
  kRGB,
  kRGBA
};
namespace SettingHandlerMap {
void SettingUpdated(const Setting &);
}
// src: PC_PDB_2019 0x1404f1fa0
bool Script::SetINISettingFunction(const SCRIPT_PARAMETER *apParameters,
                                   const char *apCompiledParams,
                                   TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript,
                                   ScriptLocals *apScriptLocals,
                                   float &afReturnValue, unsigned &auiOffset) {
  char settingName[512], settingValue[512];
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                       apContainer, apScript, apScriptLocals, settingName,
                       settingValue))
    return false;
  Setting *setting = SettingLookup<INISettingCollection>::Find(settingName);
  if (!setting) {
    setting = SettingLookup<INIPrefSettingCollection>::Find(settingName);
  }
  if (setting != &iDifficultySetting_G && setting != &bStroud && setting) {
    switch (Setting::DataType(setting->pKey)) {
    case Setting::kBoolean:
      setting->uValue.c = atoi(settingValue) != 0;
      SettingHandlerMap::SettingUpdated(*setting);
      if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("INISetting %s >> %i", settingName,
                                 setting->uValue.c != 0);
      break;
    case Setting::kInteger:
      setting->uValue.i = atoi(settingValue);
      SettingHandlerMap::SettingUpdated(*setting);
      if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("INISetting %s >> %i", settingName,
                                 setting->uValue.i);
      break;
    case Setting::kFloat:
      setting->uValue.f = static_cast<float>(atof(settingValue));
      SettingHandlerMap::SettingUpdated(*setting);
      if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("INISetting %s >> %.2f", settingName,
                                 setting->uValue.f);
      if (setting->pKey == DAT_14384e970.pKey ||
          setting->pKey == DAT_14384e988.pKey) {
        DAT_1458ceb28->ResetFOVToDefaults();
        if (DAT_1458ceb28->InFirstPerson())
          DAT_1458ceb28->fov = DAT_14384e988.uValue.f;
        else
          DAT_1458ceb28->fov = DAT_14384e970.uValue.f;
      }
      break;
    case Setting::kString:
      FUN_141c91f50(setting, settingValue);
      if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("INISetting %s >> '%s'", settingName,
                                 setting->uValue.str);
      break;
    case Setting::kRGB:
      setting->uValue.u = strtoul(settingValue, 0, 16) << 8;
      SettingHandlerMap::SettingUpdated(*setting);
      if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("INISetting %s >> %06x", settingName,
                                 setting->uValue.u >> 8);
      break;
    case Setting::kRGBA:
      setting->uValue.u = strtoul(settingValue, 0, 16);
      SettingHandlerMap::SettingUpdated(*setting);
      if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("INISetting %s >> %08x", settingName,
                                 setting->uValue.u);
      break;
    case Setting::kUnsigned: {
      int value = atoi(settingValue);
      if (value < 0)
        DAT_1458e0ae0->PrintLine("INISetting %s >> Invalid Value", settingName);
      else {
        setting->uValue.u = value;
        SettingHandlerMap::SettingUpdated(*setting);
      }
      if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("INISetting %s >> %u", settingName,
                                 setting->uValue.u);
      break;
    }
    default:
      DAT_1458e0ae0->PrintLine("INISetting %s >> UNKNOWN TYPE", settingName);
    }
  } else {
    DAT_1458e0ae0->PrintLine("INISetting %s >> NOT FOUND", settingName);
  }
  return true;
}

// src/f4staging/f4blk_140510000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x1405186b0
namespace f4m_1405186b0 {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    const char* QString() const;
    const char* pString;
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

class PipboyManager {
public:
    void TriggerLargeBurst();
    void TriggerSmallBurst();
    void TriggerShudder();
    void TriggerVHold();
};

class NiPoint3 {
public:
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float x, y, z;
};

class NiColor {
public:
    NiColor(float ar, float ag, float ab) : r(ar), g(ag), b(ab) {}
    float r, g, b;
};

class RenderTargetManager;

namespace Interface3D {
class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& astrName);
    static void DisableAll(bool abDisable);
    static void Offscreen_SetDebugMode(bool abOn, bool abSmall, unsigned int auiTarget);
    static bool Offscreen_QDebugMode();
    void Disable();
    void Enable(bool aUnhideGeometries);
    void Debug_HighlightFirstObjectInOffscreen3D();
    void MainScreen_ClearLights();
    void MainScreen_AddPointLight(NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal);

    char pad0[0x53];
    bool postAA;
    char pad1[0x208 - 0x54];
    BSFixedString name;
};
}

namespace InterfaceStrings {
const BSFixedString& QExamineMenuItem3D();
const BSFixedString& QBookMenu();
}

extern void FUN_141d328e0(RenderTargetManager* self, int aTarget, const char* apFilename, int eFormat, bool aSaveAlphaChannel);
extern bool FUN_140ae7580();
extern void FUN_140ae7560(bool abValue);
extern bool FUN_140ae7590();
extern void FUN_140ae7570(bool abValue);

struct Callback {
    const void* vtable;
    void* space[2];
    void* implementation;
};

extern char DAT_142ca22c8;
extern unsigned int FUN_140aea570(void* apFn, bool abEnabledOnly);

class Script;
class ScriptLocals;
class TESObjectREFR;
struct SCRIPT_PARAMETER;

namespace SettingHandlerMap {
void SettingUpdated(const Setting& arSetting);
}

extern void FUN_140c209c0(PipboyManager* self);
extern void FUN_140c209f0(PipboyManager* self);
extern PipboyManager* DAT_1459d9dd0;
extern ConsoleLog* DAT_1458e0ae0;
extern RenderTargetManager DAT_14384fd30;
extern SettingT<INISettingCollection> bPipboyDisableFX;

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool TriggerPipboyEffect(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                    ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x1405186b0
bool Script::TriggerPipboyEffect(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                 ScriptLocals* apScriptLocals, double& afReturnValue, unsigned int& auiOffset)
{
    char strparam0[512], param0[512], param1[512], param2[512];
    strparam0[0] = param0[0] = param1[0] = param2[0] = 0;
    if (apParameters &&
        !ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                         strparam0, param0, param1, param2))
        return false;

    BSFixedString input(param0);
    if (!strcmp(strparam0, "burst")) {
        DAT_1459d9dd0->TriggerLargeBurst();
    } else if (!strcmp(strparam0, "smallburst")) {
        DAT_1459d9dd0->TriggerSmallBurst();
    } else if (!strcmp(strparam0, "vscan")) {
        FUN_140c209c0(DAT_1459d9dd0);
    } else if (!strcmp(strparam0, "shudder")) {
        DAT_1459d9dd0->TriggerShudder();
    } else if (!strcmp(strparam0, "vhold")) {
        DAT_1459d9dd0->TriggerVHold();
    } else if (!strcmp(strparam0, "flicker")) {
        FUN_140c209f0(DAT_1459d9dd0);
    } else if (!strcmp(strparam0, "fx")) {
        bPipboyDisableFX.uValue.b = !bPipboyDisableFX.uValue.b;
        SettingHandlerMap::SettingUpdated(bPipboyDisableFX);
    } else if (!strcmp(strparam0, "preaa")) {
        FUN_140ae7560(!FUN_140ae7580());
    } else if (!strcmp(strparam0, "postaa")) {
        FUN_140ae7570(!FUN_140ae7590());
    } else if (!strcmp(strparam0, "debug")) {
        if (!strcmp(param0, "small")) {
            int target = atoi(param1) ? atoi(param1) : 61;
            Interface3D::Renderer::Offscreen_SetDebugMode(true, true, target);
        } else {
            int target = atoi(param0) ? atoi(param0) : 61;
            Interface3D::Renderer::Offscreen_SetDebugMode(!Interface3D::Renderer::Offscreen_QDebugMode(), false, target);
        }
    } else if (!strcmp(strparam0, "list")) {
        DAT_1458e0ae0->PrintLine("Interface3D Renderers:");
        Callback callback;
        callback.vtable = &DAT_142ca22c8;
        callback.implementation = &callback;
        FUN_140aea570(&callback, false);
    } else if (!strcmp(strparam0, "enableall")) {
        Interface3D::Renderer::DisableAll(false);
    } else if (!strcmp(strparam0, "disableall")) {
        Interface3D::Renderer::DisableAll(true);
    } else if (!strcmp(strparam0, "dumphud")) {
        FUN_141d328e0(&DAT_14384fd30, 62, "hud_target.tga", 2, true);
    } else if (!strcmp(strparam0, "disable")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(input);
        if (renderer)
            renderer->Disable();
    } else if (!strcmp(strparam0, "switch")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(input);
        if (renderer) {
            bool postAA = !renderer->postAA;
            renderer->postAA = postAA;
            const char* name = renderer->name.QString();
            DAT_1458e0ae0->PrintLine("%s is now rendering %s.", name, postAA ? "after AA" : "before AA");
        } else {
            DAT_1458e0ae0->PrintLine("usage: pip switch <renderername>");
        }
    } else if (!strcmp(strparam0, "enable")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(input);
        if (renderer)
            renderer->Enable(false);
    } else if (!strcmp(strparam0, "hl")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(InterfaceStrings::QExamineMenuItem3D());
        if (renderer)
            renderer->Debug_HighlightFirstObjectInOffscreen3D();
        else
            DAT_1458e0ae0->PrintLine("couldn't find renderer");
    } else if (!strcmp(strparam0, "testlight")) {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(InterfaceStrings::QBookMenu());
        float x = static_cast<float>(atof(param2));
        float y = static_cast<float>(atof(param1));
        float z = static_cast<float>(atof(param0));
        renderer->MainScreen_ClearLights();
        renderer->MainScreen_AddPointLight(NiPoint3(z, y, x), NiColor(1.0f, 1.0f, 1.0f), 650.0f, 4.0f);
    } else {
        DAT_1458e0ae0->PrintLine("Unknown pipboy command.");
    }
    return true;
}
}   // namespace f4m_1405186b0

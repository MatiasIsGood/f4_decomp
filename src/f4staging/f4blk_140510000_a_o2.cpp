// src/f4staging/f4blk_140510000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x14051a1b0
namespace f4m_14051a1b0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The FXAA effect's settings; only its on/off switch is used here.
struct FXAAEffect {
    uint64_t unk00;
    bool enabled;  // 08
};

// The renderer's effect table; the FXAA effect sits at +0x88.
struct RenderEffects {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    FXAAEffect* fxaa;  // 88
};

// The part of the image-space manager this command touches.
struct ImageSpaceRenderer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RenderEffects* effects;  // 18
};

extern ImageSpaceRenderer* DAT_1467220e8;  // the image-space manager

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

extern float DAT_146732930;  // the motion blur threshold

// src: STRING "ToggleMotionBlur" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Turns motion blur (the switch of the effect at +0x50 of the image-space manager's effect table) on or off, or sets
// its threshold; without an argument prints the usage.
bool Cmd_ToggleMotionBlur_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char option[512];
    char value[512];
    char extra1[512];
    char extra2[512];
    extra2[0] = 0;
    extra1[0] = 0;
    value[0] = 0;
    option[0] = 0;
    if (parameters && !FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                     option, value, extra1, extra2)) {
        return false;
    }
    FXAAEffect* motionBlur = reinterpret_cast<FXAAEffect*>(DAT_1467220e8->effects->unk50);
    if (!_stricmp(option, "")) {
        DAT_1458e0ae0->FUN_141262e90("\nmb - Motion blur settings:\nmb [on | off]\n");
        return true;
    }
    if (!_stricmp(option, "on")) {
        motionBlur->enabled = true;
        DAT_1458e0ae0->FUN_141262e90("Motion blur is now ON.");
        return true;
    }
    if (!_stricmp(option, "off")) {
        motionBlur->enabled = false;
        DAT_1458e0ae0->FUN_141262e90("Motion blur is now OFF.");
        return true;
    }
    if (!_stricmp(option, "Threshold")) {
        const float threshold = static_cast<float>(atof(value));
        DAT_146732930 = threshold;
        DAT_1458e0ae0->FUN_141262e90("Threshold: %f.", threshold);
    }
    return true;
}
}   // namespace f4m_14051a1b0

// @f4 0x14051a380
namespace f4m_14051a380 {
extern bool DAT_146721bd1;
extern bool DAT_1438c4d00;
extern unsigned char DAT_1438c4cf8;
extern void* DAT_1467220e8;
extern void* DAT_1458e0ae0;
extern const char DAT_142c9cab0[];
extern const char DAT_142c9cab4[];
extern void FUN_141c91e10(void* setting);
extern void FUN_1427d6f60();
extern void FUN_141262e90(void* console, const char* format, ...);
// src: executable string Screen Space Reflections are %s identifies the console toggle.
bool ToggleScreenSpaceReflections()
{
    DAT_146721bd1 = !DAT_146721bd1;
    if (!DAT_1438c4d00 && DAT_146721bd1) {
        DAT_1438c4d00 = true;
        FUN_141c91e10(&DAT_1438c4cf8);
    }
    char* renderer = *reinterpret_cast<char**>(static_cast<char*>(DAT_1467220e8) + 0x18);
    char* effect = *reinterpret_cast<char**>(renderer + 0x238);
    if (effect) {
        *(effect + 0x120) = DAT_146721bd1;
        int enabled = DAT_146721bd1 || *(effect + 0x121) ? 1 : 0;
        *(effect + 8) = static_cast<char>(enabled);
    }
    FUN_1427d6f60();
    FUN_141262e90(DAT_1458e0ae0, "Screen Space Reflections are %s",
        DAT_146721bd1 ? DAT_142c9cab0 : DAT_142c9cab4);
    return true;
}
}   // namespace f4m_14051a380

// @f4 0x14051a440
namespace f4m_14051a440 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

extern bool DAT_146721bd2;  // whether screen-space subsurface scattering is enabled

void FUN_1427d6f60();  // applies the subsurface scattering state to the renderer

// src: STRING "ToggleScreenSpaceSubsurfaceScattering" (short name "TSSS"), opcode 0x131; this is the command's
// execute function.
// Turns screen-space subsurface scattering on or off, applies it and reports it on the console.
bool FUN_14051a440(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    DAT_146721bd2 = !DAT_146721bd2;
    FUN_1427d6f60();
    DAT_1458e0ae0->FUN_141262e90("Screen Space Subsurface Scattering is %s", DAT_146721bd2 ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14051a440

// @f4 0x14051a490
namespace f4m_14051a490 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The FXAA effect's settings; only its on/off switch is used here.
struct FXAAEffect {
    uint64_t unk00;
    bool enabled;  // 08
};

// The renderer's effect table; the FXAA effect sits at +0x88.
struct RenderEffects {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    FXAAEffect* fxaa;  // 88
};

// The part of the image-space manager this command touches.
struct ImageSpaceRenderer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RenderEffects* effects;  // 18
};

extern ImageSpaceRenderer* DAT_1467220e8;  // the image-space manager

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ToggleFXAA" (short name "FXAA"), opcode 0x132; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Turns FXAA on or off according to its first argument ("on" or "off") and reports the change on the console.
bool Cmd_ToggleFXAA_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    char fourth[512];
    char third[512];
    char second[512];
    char first[512];
    fourth[0] = 0;
    third[0] = 0;
    second[0] = 0;
    first[0] = 0;
    if (parameters &&
        !FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, first, second,
                       third, fourth)) {
        return false;
    }
    FXAAEffect* fxaa = DAT_1467220e8->effects->fxaa;
    if (_strnicmp(first, "on", 2) == 0) {
        fxaa->enabled = true;
        DAT_1458e0ae0->FUN_141262e90("FXAA is now ON.");
    } else if (_strnicmp(first, "off", 3) == 0) {
        fxaa->enabled = false;
        DAT_1458e0ae0->FUN_141262e90("FXAA is now OFF.");
    }
    return true;
}
}   // namespace f4m_14051a490

// @f4 0x14051a5c0
namespace f4m_14051a5c0 {
struct Console {
    void FUN_141262e90(const char* format, ...);
};
extern Console* DAT_1458e0ae0;
extern bool FUN_1404e37d0(void* params, void* data, unsigned* offset, void* subject,
                          void* containingRef, void* script, void* locals, ...);

struct TemporalSetting {
    const char* name;
    const char* alias;
    float* value;
};
extern const TemporalSetting DAT_142c9d6e0[5];
extern int DAT_146541f98;

bool FUN_14051a5c0(void* params, void* data, void* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned* offset)
{
    char command[512], second[512], third[512], fourth[512];
    command[0] = second[0] = third[0] = fourth[0] = 0;
    if (params && !FUN_1404e37d0(params, data, offset, subject, containingRef, script, locals,
                                 command, second, third, fourth))
        return false;

    if (!strcmp(command, "")) {
        DAT_1458e0ae0->FUN_141262e90("Temporal Anti Aliasing is %s .", DAT_146541f98 == 1 ? "ON" : "OFF");
        for (int i = 0; i < 5; ++i) {
            DAT_1458e0ae0->FUN_141262e90("%s (%s) = %f", DAT_142c9d6e0[i].name, DAT_142c9d6e0[i].alias, *DAT_142c9d6e0[i].value);
        }
    } else if (!_strnicmp(command, "on", 2)) {
        DAT_146541f98 = 1;
        DAT_1458e0ae0->FUN_141262e90("Temporal Anti Aliasing is now NEW.");
    } else if (!_strnicmp(command, "off", 3)) {
        DAT_146541f98 = 0;
        DAT_1458e0ae0->FUN_141262e90("Temporal Anti Aliasing is now OFF.");
    } else {
        for (int i = 0; i < 5; ++i) {
            if (!_stricmp(command, DAT_142c9d6e0[i].alias)) {
                    *DAT_142c9d6e0[i].value = static_cast<float>(atof(second));
                DAT_1458e0ae0->FUN_141262e90("SET %s (%s) = %f", DAT_142c9d6e0[i].name, DAT_142c9d6e0[i].alias, *DAT_142c9d6e0[i].value);
                break;
            }
        }
    }
    return true;
}
}   // namespace f4m_14051a5c0

// @f4 0x14051a830
namespace f4m_14051a830 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// A boolean render setting: slot 8 (vtable offset 0x40) reads it, the byte at +8 holds it.
class RenderBoolSettingVirtuals8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool GetValue();  // 8

    bool value;  // 08
};

// The FXAA effect's settings; only its on/off switch is used here.
struct FXAAEffect {
    uint64_t unk00;
    bool enabled;  // 08
};

// The renderer's effect table; the FXAA effect sits at +0x88.
struct RenderEffects {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    FXAAEffect* fxaa;  // 88
};

// The part of the image-space manager this command touches.
struct ImageSpaceRenderer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RenderEffects* effects;  // 18
};

extern ImageSpaceRenderer* DAT_1467220e8;  // the image-space manager

// src: STRING "ToggleHDRCS" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Without an argument reports whether HDR in the compute shader is on; "on" or "off" (any case) switches between the compute
// shader (effect +0x20) and pixel shader (effect +0x18) HDR settings.
bool Cmd_ToggleHDRCS_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char option[512];
    char extra1[512];
    char extra2[512];
    char extra3[512];
    extra3[0] = 0;
    extra2[0] = 0;
    extra1[0] = 0;
    option[0] = 0;
    if (parameters && !FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                     option, extra1, extra2, extra3)) {
        return false;
    }
    if (!strcmp(option, "")) {
        RenderBoolSettingVirtuals8* computeShaderHDR = reinterpret_cast<RenderBoolSettingVirtuals8*>(DAT_1467220e8->effects->unk20);
        ConsoleLog* console = DAT_1458e0ae0;
        console->FUN_141262e90("HDR in CS %s .\n", computeShaderHDR->GetValue() ? "on" : "off");
    }
    if (!_strnicmp(option, "on", 2)) {
        reinterpret_cast<RenderBoolSettingVirtuals8*>(DAT_1467220e8->effects->unk20)->value = true;
        reinterpret_cast<RenderBoolSettingVirtuals8*>(DAT_1467220e8->effects->unk18)->value = false;
        DAT_1458e0ae0->FUN_141262e90("HDR in CS is now ON (HDR PS in OFF).");
    } else if (!_strnicmp(option, "off", 3)) {
        reinterpret_cast<RenderBoolSettingVirtuals8*>(DAT_1467220e8->effects->unk20)->value = false;
        reinterpret_cast<RenderBoolSettingVirtuals8*>(DAT_1467220e8->effects->unk18)->value = true;
        DAT_1458e0ae0->FUN_141262e90("HDR in CS is now OFF (HDR PS in ON).");
    }
    return true;
}
}   // namespace f4m_14051a830

// @f4 0x14051a9e0
namespace f4m_14051a9e0 {
extern const char DAT_142c9d418[3]; // mv
extern const char DAT_142c9d48c[3]; // ao

struct Console {
    void FUN_141262e90(const char* format, ...);
};
extern Console* DAT_1458e0ae0;
extern bool FUN_1404e37d0(void* params, void* data, unsigned* offset, void* subject,
                          void* containingRef, void* script, void* locals, ...);
extern bool FUN_140ae6b50();
extern void FUN_140ae6b70(bool enabled, unsigned view, unsigned texture);

// src: STRING "ViewGBuffer" command descriptor
bool Cmd_ViewGBuffer_Execute(void* params, void* data, void* subject, void* containingRef,
                   void* script, void* locals, double* result, unsigned* offset)
{
    char texture[512], second[512], third[512], fourth[512];
    texture[0] = second[0] = third[0] = fourth[0] = 0;
    if (params && !FUN_1404e37d0(params, data, offset, subject, containingRef, script, locals,
                                 texture, second, third, fourth))
        return false;

    if (!strcmp(texture, "")) {
        if (FUN_140ae6b50()) {
            FUN_140ae6b70(false, 0, 0);
            DAT_1458e0ae0->FUN_141262e90("\nGbuffer mode disabled");
        } else {
            DAT_1458e0ae0->FUN_141262e90("\nView GBuffer textures\ngbuffer albedo \ngbuffer normal\ngbuffer ambient \ngbuffer emit \ngbuffer mv(Motion Vectors)");
        }
    } else if (!strcmp(texture, "albedo")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 26);
    } else if (!strcmp(texture, "normal")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 27);
    } else if (!strcmp(texture, "envmap")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 29);
    } else if (!strcmp(texture, "ambient")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 30);
    } else if (!strcmp(texture, "emit")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 31);
    } else if (texture[0] == DAT_142c9d418[0] && texture[1] == DAT_142c9d418[1] &&
               texture[2] == DAT_142c9d418[2]) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 32);
    } else if (!strcmp(texture, "ldepth")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 41);
    } else if (!strcmp(texture, "ssrnphit")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 4);
    } else if (!strcmp(texture, "ssrcolor")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 5);
    } else if (!strcmp(texture, "ssrblur")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 7);
    } else if (!strcmp(texture, "ssrdepth")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 8);
    } else if (!strcmp(texture, "diff")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 33);
    } else if (!strcmp(texture, "spec")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 34);
    } else if (!strcmp(texture, "tilediff")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 35);
    } else if (!strcmp(texture, "tilespec")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 36);
    } else if (texture[0] == DAT_142c9d48c[0] && texture[1] == DAT_142c9d48c[1] &&
               texture[2] == DAT_142c9d48c[2]) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 37);
    } else if (!strcmp(texture, "ao2x")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 39);
    } else if (!strcmp(texture, "clocal")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 20);
    } else if (!strcmp(texture, "fogofwar")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 22);
    } else if (!strcmp(texture, "cfogofwar")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 23);
    } else if (!strcmp(texture, "clocalnorm")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 21);
    } else if (!strcmp(texture, "local")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 19);
    } else if (!strcmp(texture, "taa")) {
        FUN_140ae6b70(!FUN_140ae6b50(), 0, 58);
    }
    return true;
}
}   // namespace f4m_14051a9e0

// @f4 0x14051afd0
namespace f4m_14051afd0 {
// Always true (a trivial override).
bool FUN_14051afd0()
{
    return true;
}
}   // namespace f4m_14051afd0

// @f4 0x14051afe0
namespace f4m_14051afe0 {
// Always true (a trivial override).
bool FUN_14051afe0()
{
    return true;
}
}   // namespace f4m_14051afe0

// @f4 0x14051aff0
namespace f4m_14051aff0 {
// Always true (a trivial override).
bool FUN_14051aff0()
{
    return true;
}
}   // namespace f4m_14051aff0

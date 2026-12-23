// src/f4staging/f4blk_140520000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x140523030
namespace f4m_140523030 {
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

// src: reasoned name. Holds whether trees are drawn; the setter stores the flag at +1.
class TreeManager {
public:
    void FUN_140696110(bool visible);  // sets treesVisible

    bool enabled;  // 00
    bool treesVisible;  // 01
};

extern TreeManager* DAT_1458d0890;  // the tree manager

// src: STRING "ToggleTrees" (short name "TT", help "Turn trees on/off"), opcode 0x15b; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Shows or culls every tree and reports the new state on the console.
bool Cmd_ToggleTrees_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    DAT_1458d0890->FUN_140696110(!DAT_1458d0890->treesVisible);
    DAT_1458e0ae0->FUN_141262e90("All trees are now %s.", DAT_1458d0890->treesVisible ? "NOT CULLED" : "CULLED");
    return true;
}
}   // namespace f4m_140523030

// @f4 0x140523210
namespace f4m_140523210 {
struct ScriptParameters;
struct ObjectReference;
struct Script;
struct ScriptLocals;
struct Shader {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void Method10();
    virtual void Reload(bool reportErrors);
    char shaderState[0x110];
};
struct ImageEffect { const void* dispatch; };
struct ImageShader : Shader, ImageEffect {};
struct ImageManager {
    char state[0x18];
    ImageEffect** effects;
};
struct Console;
extern ImageManager* DAT_1467220e8;
extern Console* DAT_1458e0ae0;
typedef void (*ErrorReporter)(const char*);
extern ErrorReporter DAT_146721a60;
void FUN_140535000(const char*);
Shader* FUN_1427d4dd0(unsigned type);
void FUN_1427d6e40(bool reportErrors);
void FUN_1427d9dd0(ImageManager*);
void FUN_141b48090(bool enable);
void FUN_141262e90(Console*, const char* format, ...);
bool FUN_1404e37d0(const ScriptParameters*, const uint8_t*, unsigned* cursor, ObjectReference* subject,
                   ObjectReference* source, Script* script, ScriptLocals* locals, char* name);
void FUN_142860370();
void FUN_14283b040();
void FUN_142860520();
void FUN_14286db50();
void FUN_14286dea0();
void FUN_14286e0f0();

bool FUN_140523210(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* source, Script* script, ScriptLocals* locals, double* result, unsigned* cursor)
{
    char name[512] = {0};
    if (!FUN_1404e37d0(parameters, bytecode, cursor, subject, source, script, locals, name))
        return true;
    FUN_141b48090(true);
    if (name[0]) {
        Shader* shader;
        if (_strnicmp("lighting", name, 4) == 0) {
            shader = FUN_1427d4dd0(8);
        }
        else if (_strnicmp("effect", name, 4) == 0) {
            shader = FUN_1427d4dd0(0);
        }
        else if (_strnicmp("utility", name, 4) == 0) {
            shader = FUN_1427d4dd0(1);
        }
        else if (_strnicmp("water", name, 4) == 0) {
            shader = FUN_1427d4dd0(10);
        }
        else if (_strnicmp("bloodsplatter", name, 4) == 0) {
            shader = FUN_1427d4dd0(9);
        }
        else if (_strnicmp("distanttree", name, 4) == 0) {
            shader = FUN_1427d4dd0(2);
        }
        else if (_strnicmp("particle", name, 4) == 0) {
            shader = FUN_1427d4dd0(3);
        }
        else if (_strnicmp("sky", name, 3) == 0) {
            shader = FUN_1427d4dd0(7);
        }
        else if (_strnicmp("lmap", name, 4) == 0) {
            static_cast<ImageShader*>(DAT_1467220e8->effects[152])->Reload(false);
            return true;
        }
        else if (_strnicmp("imagespace", name, 4) == 0) {
            FUN_1427d9dd0(DAT_1467220e8);
            return true;
        }
        else if (_strnicmp("sao", name, 4) == 0) {
            static_cast<ImageShader*>(DAT_1467220e8->effects[176])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[177])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[178])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[179])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[180])->Reload(false);
            return true;
        }
        else if (_strnicmp("saocs", name, 4) == 0) {
            static_cast<ImageShader*>(DAT_1467220e8->effects[184])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[182])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[183])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[186])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[187])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[188])->Reload(false);
            return true;
        }
        else if (_strnicmp("mb", name, 4) == 0) {
            static_cast<ImageShader*>(DAT_1467220e8->effects[189])->Reload(false);
            return true;
        }
        else if (_strnicmp("taa", name, 4) == 0) {
            static_cast<ImageShader*>(DAT_1467220e8->effects[190])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[191])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[192])->Reload(false);
            return true;
        }
        else if (_strnicmp("ssr", name, 4) == 0) {
            static_cast<ImageShader*>(DAT_1467220e8->effects[195])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[196])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[184])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[185])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[197])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[198])->Reload(false);
            return true;
        }
        else if (_strnicmp("udr", name, 4) == 0) {
            static_cast<ImageShader*>(DAT_1467220e8->effects[204])->Reload(false);
            return true;
        }
        else if (_strnicmp("hdr", name, 4) == 0) {
            static_cast<ImageShader*>(DAT_1467220e8->effects[99])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[100])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[102])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[106])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[105])->Reload(false);
            static_cast<ImageShader*>(DAT_1467220e8->effects[104])->Reload(false);
            return true;
        }
        else if (_strnicmp("dfp", name, 3) == 0) {
            shader = FUN_1427d4dd0(4);
        }
        else if (_strnicmp("dfl", name, 3) == 0) {
            shader = FUN_1427d4dd0(5);
        }
        else if (_strnicmp("dfc", name, 3) == 0) {
            shader = FUN_1427d4dd0(6);
        }
        else if (_strnicmp("dfdecal", name, 7) == 0) {
            FUN_142860370();
            return true;
        }
        else if (_strnicmp("dismem", name, 6) == 0) {
            FUN_14283b040();
            return true;
        }
        else if (_strnicmp("decalcs", name, 6) == 0) {
            FUN_142860520();
            return true;
        }
        else if (_strnicmp("shc", name, 3) == 0) {
            FUN_14286db50();
            return true;
        }
        else if (_strnicmp("dftl", name, 4) == 0) {
            FUN_14286dea0();
            return true;
        }
        else if (_strnicmp("mccs", name, 4) == 0) {
            FUN_14286e0f0();
            return true;
        }
        else if (_strnicmp("fc", name, 2) == 0) {
            shader = FUN_1427d4dd0(11);
        }
        else {
            FUN_141262e90(DAT_1458e0ae0, "Supported shaders (only first 4 chars are significant):");
            FUN_141262e90(DAT_1458e0ae0, "lighting, effect, utility, water, bloodsplatter, grass, distanttree, particle, sky, imagespace, shcompute, dfp, dfl, dfc, shc, dftl");
            return true;
        }
        if (shader) {
            ErrorReporter previous = DAT_146721a60;
            DAT_146721a60 = FUN_140535000;
            shader->Reload(true);
            DAT_146721a60 = previous;
        }
    } else {
        ErrorReporter previous = DAT_146721a60;
        DAT_146721a60 = FUN_140535000;
        FUN_1427d6e40(true);
        DAT_146721a60 = previous;
    }
    return true;
}
}   // namespace f4m_140523210

// @f4 0x140523b80
namespace f4m_140523b80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void FUN_141b48090(bool unk);       // reloads the archive list
void FUN_1427d6ec0(const char* path);  // reloads one fxp archive

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ReloadFXP" (short name "RFXP", help "Reload a single fxp archive"), opcode 0x15f; this is the command's
// execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reloads the archive list and, when a path is given, that fxp archive.
bool Cmd_ReloadFXP_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    char path[512] = "";
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, path)) {
        FUN_141b48090(true);
        if (path[0]) {
            FUN_1427d6ec0(path);
        }
    }
    return true;
}
}   // namespace f4m_140523b80

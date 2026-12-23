// src/f4staging/f4blk_140520000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140523090
namespace f4m_140523090 {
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

class PlayerCamera;
class SetCameraFOVRenderer;

// One INI setting: its value and its "name:section" key.
class Setting {
public:
    virtual ~Setting();

    union Value {
        bool b;
        float f;
        int32_t i;
        uint32_t u;
        const char* s;
    };
    Value value;       // 08
    const char* name;  // 10
};

extern PlayerCamera* DAT_1458ceb28;   // the player camera
extern SetCameraFOVRenderer* DAT_145aa4358;  // the main scene renderer
extern Setting DAT_14384e970;  // the world field of view setting
extern Setting DAT_14384e988;  // the first person field of view setting

void FUN_141c91e10(Setting* changed);  // called after a setting changes

void FUN_1428201f0(SetCameraFOVRenderer* renderer, float fov, void* unk1, void* unk2, bool unk3);  // sets the camera FOV
void FUN_1427d70e0(float fov);                                                                  // updates the culling FOV

// src: STRING "SetCameraFOV" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sets the world and first person fields of view (each capped at 160; 0 means the default, 70 and 80), applies the
// world one to the renderer and the player camera, and stores both in their settings.
bool Cmd_SetCameraFOV_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float worldFOV = 0.0f;
    float firstPersonFOV = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &worldFOV,
                       &firstPersonFOV)) {
        return false;
    }
    if (worldFOV >= 160.0f) {
        worldFOV = 160.0f;
    } else if (worldFOV == 0.0f) {
        worldFOV = 70.0f;
    }
    if (firstPersonFOV >= 160.0f) {
        firstPersonFOV = 160.0f;
    } else if (firstPersonFOV == 0.0f) {
        firstPersonFOV = 80.0f;
    }
    const float world = worldFOV > 0.0f ? worldFOV : -1.0f / worldFOV;
    const float firstPerson = firstPersonFOV > 0.0f ? firstPersonFOV : -1.0f / firstPersonFOV;
    FUN_1428201f0(DAT_145aa4358, world, NULL, NULL, false);
    FUN_1427d70e0(world);
    *reinterpret_cast<float*>(reinterpret_cast<char*>(DAT_1458ceb28) + 0x168) = world;
    *reinterpret_cast<float*>(reinterpret_cast<char*>(DAT_1458ceb28) + 0x16C) = world;
    DAT_14384e970.value.f = world;
    FUN_141c91e10(&DAT_14384e970);
    DAT_14384e988.value.f = firstPerson;
    FUN_141c91e10(&DAT_14384e988);
    return true;
}
}   // namespace f4m_140523090

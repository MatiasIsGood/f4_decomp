// src/f4staging/f4blk_140510000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESObjectREFR.h"

// @f4 0x14051b000
namespace f4m_14051b000 {
// Always true (a trivial override).
bool FUN_14051b000()
{
    return true;
}
}   // namespace f4m_14051b000

// @f4 0x14051b010
namespace f4m_14051b010 {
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

extern uint32_t DAT_1438c99b8;  // exponent of the mesh combiner's threads-per-group count

void FUN_14286e190(int32_t exponent);  // sets the exponent

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetThreadsNumMeshCombiner" (short name "trdmc"), opcode 0x13a; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Sets the mesh combiner's threads-per-group exponent (positive values only) and reports the resulting count.
bool Cmd_SetThreadsNumMeshCombiner_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t exponent = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &exponent)) {
        return false;
    }
    const char* message;
    if (exponent > 0) {
        FUN_14286e190(exponent);
        message = "\n Threads/group number is now %u";
    } else {
        message = "\n Threads/group number exponent must be a positive value. Threads/group number is still %u";
    }
    DAT_1458e0ae0->FUN_141262e90(message, 1u << DAT_1438c99b8);
    return true;
}
}   // namespace f4m_14051b010

// @f4 0x14051b0b0
namespace f4m_14051b0b0 {
// Always true (a trivial override).
bool FUN_14051b0b0()
{
    return true;
}
}   // namespace f4m_14051b0b0

// @f4 0x14051b0c0
namespace f4m_14051b0c0 {
// Always true (a trivial override).
bool FUN_14051b0c0()
{
    return true;
}
}   // namespace f4m_14051b0c0

// @f4 0x14051b0d0
namespace f4m_14051b0d0 {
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

extern Setting DAT_1438c9c88;  // "bScreenSpaceBokeh:ImageSpace"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes

// src: STRING "ToggleBokehDof" (short name "BOK"), opcode 0x13d; this is the command's execute function.
// Flips the screen-space bokeh depth-of-field setting, applies it and reports it on the console.
bool FUN_14051b0d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    DAT_1438c9c88.value.b = !DAT_1438c9c88.value.b;
    FUN_141c91e10(&DAT_1438c9c88);
    DAT_1458e0ae0->FUN_141262e90("Bokeh Depth Of Field is %s", DAT_1438c9c88.value.b ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14051b0d0

// @f4 0x14051b130
namespace f4m_14051b130 {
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

extern Setting DAT_1438c7b20;  // "bLensFlare:ImageSpace"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes

// src: STRING "ToggleLensFlare" (short name "LF"), opcode 0x13e; this is the command's execute function.
// Flips the lens flare setting, applies it and reports it on the console.
bool FUN_14051b130(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    DAT_1438c7b20.value.b = !DAT_1438c7b20.value.b;
    FUN_141c91e10(&DAT_1438c7b20);
    DAT_1458e0ae0->FUN_141262e90("Lens Flare is %s", DAT_1438c7b20.value.b ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14051b130

// @f4 0x14051b190
namespace f4m_14051b190 {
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

extern Setting DAT_1438c9d80;  // "fSSLRIntensity:SSLR"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRIntensity" (short name "ssri", help "Set overall intensity of Screen Space Reflections :
// default 1.0"), opcode 0x2cc; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRIntensity:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRIntensity_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    DAT_1438c9d80.value.f = value;
    FUN_141c91e10(&DAT_1438c9d80);
    DAT_1458e0ae0->FUN_141262e90("Setting SSR Intensity to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b190

// @f4 0x14051b230
namespace f4m_14051b230 {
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

extern Setting DAT_1438c9d98;  // "fSSLRBlendingPower:SSLR"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRBlendingPower" (short name "ssrbp", help "Set blending power of Screen Space Reflections :
// default 1.0"), opcode 0x2cd; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRBlendingPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRBlendingPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    DAT_1438c9d98.value.f = value;
    FUN_141c91e10(&DAT_1438c9d98);
    DAT_1458e0ae0->FUN_141262e90("Setting SSR Blending Power to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b230

// @f4 0x14051b2d0
namespace f4m_14051b2d0 {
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

extern Setting DAT_1438c9db0;  // "fSSLRAngleThreshold:SSLR"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRAngleThreshold" (short name "ssrat", help "Set angle threshold of Screen Space Reflections :
// default 0.2"), opcode 0x2ce; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRAngleThreshold:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRAngleThreshold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    DAT_1438c9db0.value.f = value;
    FUN_141c91e10(&DAT_1438c9db0);
    DAT_1458e0ae0->FUN_141262e90("Setting SSR Angle Threshold to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b2d0

// @f4 0x14051b370
namespace f4m_14051b370 {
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

extern Setting DAT_1438c9dc8;  // "fSSLREdgeFadeFactor:SSLR"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSREdgeFadeFactor" (short name "ssreff", help "Set edge fade factor of Screen Space Reflections :
// default 0.2"), opcode 0x2cf; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLREdgeFadeFactor:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSREdgeFadeFactor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    DAT_1438c9dc8.value.f = value;
    FUN_141c91e10(&DAT_1438c9dc8);
    DAT_1458e0ae0->FUN_141262e90("Setting SSR Edge Fade Factor to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b370

// @f4 0x14051b410
namespace f4m_14051b410 {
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

extern Setting DAT_1438c9de0;  // "fSSLRVerticalBlurPower:SSLR"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRVerticalBlurPower" (short name "ssrvbp", help "Set vertical blur power of Screen Space
// Reflections : default 50"), opcode 0x2d0; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRVerticalBlurPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRVerticalBlurPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    DAT_1438c9de0.value.f = value;
    FUN_141c91e10(&DAT_1438c9de0);
    DAT_1458e0ae0->FUN_141262e90("Setting SSR Vertical Blur Power to %f", value);
    return true;
}
}   // namespace f4m_14051b410

// @f4 0x14051b4b0
namespace f4m_14051b4b0 {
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

extern Setting DAT_1438c9df8;  // "fSSLRVerticalAlignmentPower:SSLR"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRVerticalAlignmentPower" (short name "ssrvap", help "Set vertical alignemnt power of Screen
// Space Reflections : default 2"), opcode 0x2d1; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRVerticalAlignmentPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRVerticalAlignmentPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    DAT_1438c9df8.value.f = value;
    FUN_141c91e10(&DAT_1438c9df8);
    DAT_1458e0ae0->FUN_141262e90("Setting SSR Vertical Alignment Power to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b4b0

// @f4 0x14051b550
namespace f4m_14051b550 {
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

extern Setting DAT_1438c9e10;  // "fSSLRVerticalStretchingPower:SSLR"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRVerticalStretchingPower" (short name "ssrvsp", help "Set vertical streching power of Screen
// Space Reflections(0.0 ~ 1.0) : default 0"), opcode 0x2d2; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRVerticalStretchingPower:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRVerticalStretchingPower_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    DAT_1438c9e10.value.f = value;
    FUN_141c91e10(&DAT_1438c9e10);
    DAT_1458e0ae0->FUN_141262e90("Setting SSR Vertical Stretching Power to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b550

// @f4 0x14051b5f0
namespace f4m_14051b5f0 {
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

extern Setting DAT_1438c9e28;  // "fSSLRRayStepScale:SSLR"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetSSRRayStepScale" (short name "ssrrss", help "Set ray step scale of Screen Space Reflections :
// default 8"), opcode 0x2d3; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets fSSLRRayStepScale:SSLR to its float argument, applies it and reports the new value on the console.
bool Cmd_SetSSRRayStepScale_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    DAT_1438c9e28.value.f = value;
    FUN_141c91e10(&DAT_1438c9e28);
    DAT_1458e0ae0->FUN_141262e90("Setting SSR ray step scale to %0.4f", value);
    return true;
}
}   // namespace f4m_14051b5f0

// @f4 0x14051b690
namespace f4m_14051b690 {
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

extern Setting DAT_1438c9438;  // "bZPrePass:Display"

void FUN_141c91e10(Setting* changed);  // called after an image-space setting changes
void FUN_1427d6f60();                  // pushes the changed render state to the renderer

// src: STRING "ToggleZPrepass" (short name "zpp", help "Toggle Z Prepass : default false"), opcode 0x2d4; this is the command's execute function.
// Flips the depth prepass setting, applies it and reports it on the console.
bool FUN_14051b690(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    DAT_1438c9438.value.b = !DAT_1438c9438.value.b;
    FUN_141c91e10(&DAT_1438c9438);
    FUN_1427d6f60();
    DAT_1458e0ae0->FUN_141262e90("ZPrepass is %s", DAT_1438c9438.value.b ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14051b690

// @f4 0x14051b6f0
namespace f4m_14051b6f0 {
extern "C" uint8_t DAT_146732914;

bool FUN_1404e37d0(void* a1, void* a2, void* a8, void* a3, void* a4, void* a5, void* a6, char* b4, char* b2, char* b1, char* b3);

bool FUN_14051b6f0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8) {
    char buf1[512];
    char buf2[512];
    char buf3[512];
    char buf4[512];
    buf3[0] = 0;
    buf1[0] = 0;
    buf2[0] = 0;
    buf4[0] = 0;
    if (!a1 || FUN_1404e37d0(a1, a2, a8, a3, a4, a5, a6, buf4, buf2, buf1, buf3)) {
        DAT_146732914 = (DAT_146732914 == 0);
        return true;
    }
    return false;
}
}   // namespace f4m_14051b6f0

// @f4 0x14051b7b0
namespace f4m_14051b7b0 {
struct LocalMapCamera
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;

    void FUN_1401dcda0(float minimumHeight, float maximumHeight);
    void FUN_1401dcd60(const NiPoint3* minimum, const NiPoint3* maximum);
    void FUN_1401dcb10();
    void FUN_1401dcb30(const void* rotation);
    void FUN_1401dcba0(float angle);
};

struct LocalMapRenderer
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    LocalMapCamera camera;

    void FUN_1401dcde0(bool forceRender);
    void FUN_1401ddc10();
    void FUN_1401dd040(bool forceRender);
    void FUN_1401dcf80();
};


bool FUN_1404e37d0(void* paramInfo, void* scriptData, void* opcodeOffset, void* thisObject, void* containingObject, void* script, void* locals, ...);
void FUN_140b88bf0(NiPoint3* maximum, NiPoint3* minimum);
float FUN_1403c0960(void* cell);
void FUN_141d0b390(void* renderer);
void FUN_141d0b420(void* renderer, uint32_t flags);
void FUN_141d0b670(void* renderer);
void FUN_141d0b3b0(void* renderer);
void FUN_141d328e0(void* writer, uint32_t target, const char* fileName, uint32_t format, bool raw);
void FUN_141262e90(void* console, const char* format, ...);

struct LocalMapPlayer
{
    void** vtable;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    void* parentCell;
    uint64_t unkC0;
    uint64_t unkC8;
    float rotation[3];
};

extern LocalMapPlayer* DAT_145aa4388;
extern float DAT_143781378;
extern uint8_t DAT_1461e0900;
extern uint8_t DAT_14384fd30;
extern void* DAT_1458e0ae0;

// Console command: renders the local map around the player and writes the pre-effect images to disk.
bool FUN_14051b7b0(void* paramInfo, void* scriptData, void* thisObject, void* containingObject, void* script, void* locals, void* result, void* opcodeOffset)
{
    char arguments[4][0x200];
    arguments[3][0] = 0;
    arguments[0][0] = 0;
    arguments[2][0] = 0;
    arguments[1][0] = 0;
    if (paramInfo && !FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObject, containingObject, script, locals, arguments[1], arguments[2], arguments[0], arguments[3]))
        return false;

    LocalMapRenderer renderer;
    renderer.FUN_1401dcde0(false);
    float height = DAT_143781378;
    renderer.camera.FUN_1401dcda0(height, height * 0.5625F);
    NiPoint3 minimum;
    NiPoint3 maximum;
    FUN_140b88bf0(&maximum, &minimum);
    renderer.camera.FUN_1401dcd60(&minimum, &maximum);
    renderer.FUN_1401ddc10();
    renderer.camera.FUN_1401dcb10();
    renderer.camera.FUN_1401dcb30(DAT_145aa4388->rotation);
    renderer.camera.FUN_1401dcd60(&minimum, &maximum);
    if (DAT_145aa4388->parentCell)
        renderer.camera.FUN_1401dcba0(-FUN_1403c0960(DAT_145aa4388->parentCell));
    FUN_141d0b390(&DAT_1461e0900);
    FUN_141d0b420(&DAT_1461e0900, 0);
    renderer.FUN_1401dd040(false);
    FUN_141d328e0(&DAT_14384fd30, 0x13, "LocalMap-PreFX-NoAlpha.tga", 2, false);
    FUN_141d328e0(&DAT_14384fd30, 0x13, "LocalMap-PreFX-Raw.tga", 2, true);
    FUN_141d0b670(&DAT_1461e0900);
    FUN_141d0b3b0(&DAT_1461e0900);
    FUN_141262e90(DAT_1458e0ae0, "Rendered local map images to LocalMap-*.tga.");
    renderer.FUN_1401dcf80();
    return true;
}
}   // namespace f4m_14051b7b0

// @f4 0x14051b9c0
namespace f4m_14051b9c0 {
struct TES;
struct TESWorldSpace;
struct BGSTerrainManager;
struct PlayerCamera;

extern TES* DAT_145aa4288;
extern SettingT<INIPrefSettingCollection> DAT_1437498b0;
extern SettingT<INIPrefSettingCollection> DAT_1437498c8;
extern SettingT<INIPrefSettingCollection> DAT_1437498f8;
extern float DAT_1437498b8;
extern float DAT_1437498d0;
extern float DAT_143749900;
extern PlayerCamera* DAT_1458ceb28;
extern uint8_t* DAT_145aa4358;
extern void* DAT_1458e0ae0;

bool FUN_1404e37d0(const void*, const char*, unsigned int&, TESObjectREFR*, TESObjectREFR*, void*, void*, ...);
TESWorldSpace* FUN_1400f7a80(const TES*);
BGSTerrainManager* FUN_140493070(TESWorldSpace*, bool);
void FUN_141c91e10(const Setting&);
unsigned char FUN_14124e7f0(PlayerCamera*, int);
void FUN_1407c1800(BGSTerrainManager*, const NiPoint3&, const int&, bool);
void FUN_141262e90(void*, const char*, ...);

bool FUN_14051b9c0(const void* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, void* apScript, void* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    float f0 = 0.0f;
    float f1 = 0.0f;
    float f2 = 0.0f;
    float f3 = 0.0f;

    if (apParameters && !FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &f0, &f1, &f2, &f3))
        return false;

    BGSTerrainManager* terrain = 0;
    if (FUN_1400f7a80(DAT_145aa4288))
        terrain = FUN_140493070(FUN_1400f7a80(DAT_145aa4288), false);

    if (!terrain)
        return true;

    DAT_1437498b8 = f0;
    FUN_141c91e10(DAT_1437498b0);
    DAT_1437498d0 = f1;
    FUN_141c91e10(DAT_1437498c8);
    DAT_143749900 = f3;
    FUN_141c91e10(DAT_1437498f8);
    FUN_14124e7f0(DAT_1458ceb28, 3);
    int updateType = 2;
    FUN_1407c1800(terrain, *(NiPoint3*)(*(uint8_t**)(DAT_145aa4358 + 0x140) + 0xa0), updateType, false);
    FUN_141262e90(DAT_1458e0ae0, "Changed LOD object distance.");
    return true;
}
}   // namespace f4m_14051b9c0

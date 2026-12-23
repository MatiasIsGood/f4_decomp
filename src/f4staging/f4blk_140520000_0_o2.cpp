// src/f4staging/f4blk_140520000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140520060
namespace f4m_140520060 {
uint64_t FUN_141262e90(uint64_t, uint64_t);

extern __declspec(thread) uint8_t DAT_146a8c830;
extern uint64_t DAT_1458e0ae0;
extern unsigned char DAT_142c9c760[];

uint8_t FUN_140520060()
{
    const uint8_t value281 = DAT_146a8c830;
    if (!(value281 == 0)) {
        const uint64_t value341 = DAT_1458e0ae0;
        FUN_141262e90(value341, reinterpret_cast<uintptr_t>(DAT_142c9c760));
    }
    return 1;
}
}   // namespace f4m_140520060

// @f4 0x1405200b0
namespace f4m_1405200b0 {
// Always true (a trivial override).
bool FUN_1405200b0()
{
    return true;
}
}   // namespace f4m_1405200b0

// @f4 0x1405200c0
namespace f4m_1405200c0 {
extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* log, const char* format, ...);
bool FUN_1404e37d0(void* a, void* b, void* c, void* d, void* e, void* f, void* g, float* h);

bool FUN_1405200c0(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h)
{
    float value = 0.0f;
    bool result = FUN_1404e37d0(a, b, h, c, d, e, f, &value);
    if (!result) {
        return result;
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "This function not supported");
    }
    return true;
}
}   // namespace f4m_1405200c0

// @f4 0x140520150
namespace f4m_140520150 {
class NiAVObject;

// src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 TESObjectREFR (the virtual function this function calls)
class TESObjectREFR {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Unk460() const;
};

// src: PC_PDB_2019 bhkUtilFunctions, f4decomp_symbols.json
namespace bhkUtilFunctions {
void AddVelocity(NiAVObject* apObject, const NiPoint3& arVelocity, bool abRecurse);
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetVelFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140520150
bool Script::SetVelFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    char cAxis;
    float fPos = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &cAxis, &fPos)) {
        return false;
    }
    if (apRefObject) {
        NiPoint3 pos(0.0f, 0.0f, 0.0f);
        switch (cAxis) {
        case 'X':
            pos.x = fPos;
            break;
        case 'Y':
            pos.y = fPos;
            break;
        case 'Z':
            pos.z = fPos;
            break;
        }
        bhkUtilFunctions::AddVelocity(apRefObject->Unk460(), pos, true);
    }
    return true;
}
}   // namespace f4m_140520150

// @f4 0x1405204a0
namespace f4m_1405204a0 {
extern bool DAT_146723031; // a debug toggle

// Reasoned: a console command that flips the toggle.
bool FUN_1405204a0()
{
    DAT_146723031 = !DAT_146723031;
    return true;
}
}   // namespace f4m_1405204a0

// @f4 0x1405204c0
namespace f4m_1405204c0 {
struct ConsoleLogger;

extern bool DAT_1437559f0;
extern __declspec(thread) bool DAT_146a8c830;
extern ConsoleLogger* DAT_1458e0ae0;

void FUN_141262e90(ConsoleLogger* logger, const char* format, ...);

bool FUN_1405204c0()
{
    DAT_1437559f0 = !DAT_1437559f0;
    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "All Combat AI processing is %s",
                      DAT_1437559f0 ? "On" : "Off");
    }
    return true;
}
}   // namespace f4m_1405204c0

// @f4 0x140520530
namespace f4m_140520530 {
struct FUN_140520530_State
{
    uint8_t unk00[0x2a];
    bool    flag; // 0x2a
};

extern FUN_140520530_State* DAT_145aa4278;

// Reasoned: a console command that flips a flag of the global state.
bool FUN_140520530()
{
    FUN_140520530_State* state = DAT_145aa4278;
    state->flag = !state->flag;
    return true;
}
}   // namespace f4m_140520530

// @f4 0x140520550
namespace f4m_140520550 {
extern uint64_t DAT_145aa4278;

uint8_t FUN_140520550()
{
    const uint64_t value1 = DAT_145aa4278;
    *reinterpret_cast<uint8_t*>(value1 + 0x2b) = 1;
    const uint64_t value3 = DAT_145aa4278;
    *reinterpret_cast<uint8_t*>(value3 + 0x2a) = 0;
    return 1;
}
}   // namespace f4m_140520550

// @f4 0x140520570
namespace f4m_140520570 {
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

extern bool DAT_1459da130;            // whether the FX camera is active
extern char* DAT_145aa4278;           // an object whose byte at +0x2A is cleared by mode 99
extern PlayerCamera* DAT_1458ceb28;   // the player camera
extern bool DAT_1436f1283;            // a camera flag saved before entering the fly camera
extern void* DAT_1459da210;           // the input layer toggled with the fly camera

// The camera's virtual functions up to slot 2 (vtable offset 0x10); the earlier slots are not used here.
class PlayerCameraVirtuals2 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02(bool unk);  // 2
};

bool FUN_14124e7f0(PlayerCamera* camera, uint32_t state);   // whether the camera is in a state
void FUN_14124ae60(PlayerCamera* camera, bool unk);         // toggles the fly camera
void FUN_141b285a0(void* layer, uint32_t flags);            // enables input for a layer
void FUN_141b28690(void* layer, uint32_t flags);            // disables input for a layer

// src: STRING "ToggleFlyCam" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Toggles the free-flying camera (camera state 3), refusing while the FX camera is active. Mode 99 only clears a flag;
// modes 4, 6 and 41 do nothing.
bool Cmd_ToggleFlyCam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t mode = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &mode)) {
        return false;
    }
    if (DAT_1459da130) {
        DAT_1458e0ae0->FUN_141262e90("Exit FX cam (tfxc) before using fly cam.");
        return false;
    }
    if (mode == 99) {
        DAT_145aa4278[0x2A] = 0;
        return true;
    }
    switch (mode) {
    case 4:
    case 6:
    case 41:
        return true;
    }
    if (!FUN_14124e7f0(DAT_1458ceb28, 3)) {
        DAT_1436f1283 = reinterpret_cast<bool*>(DAT_1458ceb28)[0x30];
    }
    FUN_14124ae60(DAT_1458ceb28, mode == 1 || mode == 2 || mode == 5);
    const bool flying = FUN_14124e7f0(DAT_1458ceb28, 3);
    reinterpret_cast<PlayerCameraVirtuals2*>(DAT_1458ceb28)->Unk02(flying || DAT_1436f1283);
    if (flying) {
        FUN_141b285a0(DAT_1459da210, 10);
    } else {
        FUN_141b28690(DAT_1459da210, 10);
    }
    return true;
}
}   // namespace f4m_140520570

// @f4 0x1405206d0
namespace f4m_1405206d0 {
// Parses the command's arguments into the supplied outputs.  src: reasoned name
extern "C" bool FUN_1404e37d0(void* pArgs, void* pStream, void* pCursor,
                              void* pOut0, void* pOut1, void* pOut2, void* pOut3);

// The water-shader object whose byte at +0x30 is saved and restored.
// src: reasoned name
struct WaterShader {
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10(uint8_t ucValue);
};

// The FX camera state.  src: reasoned name
extern "C" uint8_t DAT_1459da130;
// The saved water-shader value.  src: reasoned name
extern "C" uint8_t DAT_1459da131;
// The water-shader object.  src: reasoned name
extern "C" WaterShader* DAT_1458ceb28;
// The shader-define manager.  src: reasoned name
extern "C" void* DAT_1459da210;
// The water shader settings block.  src: reasoned name
extern "C" float DAT_145b5b6c0[];
// The modifier value used when the effect is disabled.  src: reasoned name
extern "C" float DAT_142c48d60;
// The delta time applied after the change.  src: reasoned name
extern "C" float DAT_145b5b6d0;

// Switches the shader define on.  src: reasoned name
extern "C" void FUN_141b285a0(void* pManager, int32_t iDefine);
// Switches the shader define off.  src: reasoned name
extern "C" void FUN_141b28690(void* pManager, int32_t iDefine);
// Applies a setting change to the shader manager.  src: reasoned name
extern "C" void FUN_14124ae60(WaterShader* pShader, uint8_t ucFlag);

// Sets the water shader strength and pushes it to the renderer.
// src: reasoned name
extern "C" void FUN_141b139a0(float* pSettings, float fValue, bool bApply);
// Advances the renderer by the given delta time.  src: reasoned name
extern "C" void FUN_141d6ea00(float fDelta, int32_t iArg, int32_t iArg2);

// ModWaterShader (mws): toggles the water shader settings.
// src: console command table ("ModWaterShader", "Modifies water shader settings")
bool FUN_1405206d0(void* pArgs, void* pStream, void* pOut0, void* pOut1,
                   void* pOut2, void* pOut3, void* pUnused, void* pCursor)
{
    if (!FUN_1404e37d0(pArgs, pStream, pCursor, pOut0, pOut1, pOut2, pOut3))
        return false;

    DAT_1459da130 = (DAT_1459da130 == 0);
    FUN_14124ae60(DAT_1458ceb28, 0);

    if (DAT_1459da130 != 0)
    {
        FUN_141b285a0(DAT_1459da210, 0x0a);
        DAT_1459da131 = ((uint8_t*)DAT_1458ceb28)[0x30];
        DAT_1458ceb28->Unknown10(1);
    }
    else
    {
        FUN_141b28690(DAT_1459da210, 0x0a);
        DAT_1458ceb28->Unknown10(DAT_1459da131);
    }

    FUN_141b139a0(DAT_145b5b6c0, DAT_1459da130 != 0 ? 0.0f : DAT_142c48d60, true);
    FUN_141d6ea00(DAT_145b5b6d0, 0, 0);

    return true;
}
}   // namespace f4m_1405206d0

// @f4 0x1405207b0
namespace f4m_1405207b0 {
// Always true (a trivial override).
bool FUN_1405207b0()
{
    return true;
}
}   // namespace f4m_1405207b0

// @f4 0x1405207c0
namespace f4m_1405207c0 {
// Always true (a trivial override).
bool FUN_1405207c0()
{
    return true;
}
}   // namespace f4m_1405207c0

// @f4 0x1405207d0
namespace f4m_1405207d0 {
// Always true (a trivial override).
bool FUN_1405207d0()
{
    return true;
}
}   // namespace f4m_1405207d0

// @f4 0x1405207e0
namespace f4m_1405207e0 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptLocals;

struct FloatSetting
{
    const void* dispatch;
    float value;
    const char* name;
};

extern FloatSetting DAT_1438048e8;
extern FloatSetting DAT_143804900;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* container, Script* script,
                   ScriptLocals* locals, ...);
void FUN_141c91e10(FloatSetting* setting);

bool FUN_1405207e0(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* container, Script* script,
                   ScriptLocals* locals, double* result, uint32_t* offset)
{
    float secondValue = DAT_143804900.value;
    float firstValue;
    bool extracted = FUN_1404e37d0(parameters, bytecode, offset, subject, container, script, locals,
                                  &firstValue, &secondValue);
    if (!extracted)
        return extracted;

    DAT_1438048e8.value = firstValue;
    FUN_141c91e10(&DAT_1438048e8);
    DAT_143804900.value = secondValue;
    FUN_141c91e10(&DAT_143804900);
    return true;
}
}   // namespace f4m_1405207e0

// @f4 0x140520880
namespace f4m_140520880 {
// src: PC_PDB_2019 0x140520880
// Script::ToggleTestLight -- shared console command that toggles a test light.

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class NiCamera;

class ShadowSceneNode {
public:
    void EnableTestLight(unsigned int, NiCamera*, float, float);
};

extern "C" {
    extern char DAT_145aa4358[];
    extern char DAT_146721b70[];
}

namespace FUN_1404e37d0 {
    struct Params { int a; };
}

class Script {
public:
    static bool ParseParameters(SCRIPT_PARAMETER const*, char const*, unsigned int&,
        TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool ToggleTestLight(SCRIPT_PARAMETER const*, char const*,
        TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned int&);
};

bool Script::ToggleTestLight(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    unsigned int uiindex = 0;
    float fradius = -1.0f;
    float fmagnitude = -1.0f;

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
        apContainer, apScript, apScriptLocals, &uiindex, &fradius, &fmagnitude))
        return false;

    ShadowSceneNode* node = *(ShadowSceneNode**)DAT_146721b70;
    void* scene = *(void**)DAT_145aa4358;
    NiCamera* camera = *(NiCamera**)((char*)scene + 0x140);
    node->EnableTestLight(uiindex, camera, fradius, fmagnitude);
    return true;
}
}   // namespace f4m_140520880

// @f4 0x140520930
namespace f4m_140520930 {
// Always true (a trivial override).
bool FUN_140520930()
{
    return true;
}
}   // namespace f4m_140520930

// @f4 0x140520cb0
namespace f4m_140520cb0 {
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
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes command results to the console

// A running image-space modifier instance; only its flags are touched here.
struct NiPoint2 {
    float x;
    float y;

    NiPoint2(float initialX, float initialY) : x(initialX), y(initialY) {}
};

struct ImageSpaceModifierInstance {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t flags;  // 24
};

void FUN_140396340(ImageSpaceModifierInstance* instance);  // stops a modifier instance

// Starts a radial blur modifier instance.
ImageSpaceModifierInstance* FUN_140397d70(float strength, float rampUp, float start, float rampDown, float downStart,
                                          const NiPoint2& center, float unk);

extern ImageSpaceModifierInstance* DAT_1459da1e8;  // the radial blur started from the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetGlobalRadialBlur" (short name "sgrb", help "Set parameters for the global radial blur"), opcode
// 0x1d4; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Replaces the console's global radial blur with one built from the five arguments, centred on the screen (0.5, 0.5).
bool Cmd_SetGlobalRadialBlur_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (DAT_1459da1e8) {
        FUN_140396340(DAT_1459da1e8);
        DAT_1459da1e8 = NULL;
    }
    float strength;
    float rampUp;
    float start;
    float rampDown;
    float downStart;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &strength,
                       &rampUp, &start, &rampDown, &downStart)) {
        if (DAT_146a8c830) {
            DAT_1458e0ae0->FUN_141262e90("SetGlobalRadialBlur strength rampup start rampdown downstart");
        }
        return false;
    }
    DAT_1459da1e8 = FUN_140397d70(strength, rampUp, start, rampDown, downStart, NiPoint2(0.5f, 0.5f), 0.0f);
    if (DAT_1459da1e8) {
        DAT_1459da1e8->flags |= 1;
    }
    return true;
}
}   // namespace f4m_140520cb0

// @f4 0x140520e10
namespace f4m_140520e10 {
// Always true (a trivial override).
bool FUN_140520e10()
{
    return true;
}
}   // namespace f4m_140520e10

// @f4 0x140520e20
namespace f4m_140520e20 {
extern bool DAT_1438c5200; // a debug toggle

// Reasoned: a console command that flips the toggle.
bool FUN_140520e20()
{
    DAT_1438c5200 = !DAT_1438c5200;
    return true;
}
}   // namespace f4m_140520e20

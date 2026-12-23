// src/f4staging/f4blk_140520000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405245b0
namespace f4m_1405245b0 {
// Always true (a trivial override).
bool FUN_1405245b0()
{
    return true;
}
}   // namespace f4m_1405245b0

// @f4 0x1405245c0
namespace f4m_1405245c0 {
// Always true (a trivial override).
bool FUN_1405245c0()
{
    return true;
}
}   // namespace f4m_1405245c0

// @f4 0x1405247b0
namespace f4m_1405247b0 {
// Always true (a trivial override).
bool FUN_1405247b0()
{
    return true;
}
}   // namespace f4m_1405247b0

// @f4 0x1405247c0
namespace f4m_1405247c0 {
// Always true (a trivial override).
bool FUN_1405247c0()
{
    return true;
}
}   // namespace f4m_1405247c0

// @f4 0x1405247d0
namespace f4m_1405247d0 {
// Always true (a trivial override).
bool FUN_1405247d0()
{
    return true;
}
}   // namespace f4m_1405247d0

// @f4 0x1405247e0
namespace f4m_1405247e0 {
// Always true (a trivial override).
bool FUN_1405247e0()
{
    return true;
}
}   // namespace f4m_1405247e0

// @f4 0x1405247f0
namespace f4m_1405247f0 {
extern "C" void* DAT_145aa4388;
extern "C" void* DAT_1458e0ae0;
extern "C" char DAT_142c9e7f0;
extern "C" void FUN_1403bea10(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_141262e90(void* self, const char* msg);

extern "C" bool FUN_1405247f0()
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(DAT_145aa4388) + 0xb8);
    if (p != nullptr) {
        FUN_1403bea10(p, 0, 0);
        FUN_141262e90(DAT_1458e0ae0, &DAT_142c9e7f0);
        return true;
    }
    FUN_141262e90(DAT_1458e0ae0, "RenderTestCell failed: no cell");
    return true;
}
}   // namespace f4m_1405247f0

// @f4 0x140524850
namespace f4m_140524850 {
// src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// One row of a rotation matrix (padded to 16 bytes).
struct Unknown140524850MatrixRow {
    float x;
    float y;
    float z;
    float w;
};

// src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    Unknown140524850MatrixRow entry0;
    Unknown140524850MatrixRow entry1;
    Unknown140524850MatrixRow entry2;
};

// src: PC_PDB_2019 NiTransform
struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiNode;

// src: PC_PDB_2019 NiAVObject (the members this function reads)
class NiAVObject {
public:
    virtual ~NiAVObject();

    uint32_t m_uiRefCount;
    const char* m_kName;
    void* m_spControllers;
    void* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class TESObjectCELL;

// src: PC_PDB_2019 TESForm
class TESForm {
public:
    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// The parent cell at 0xb8.  src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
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
    virtual NiAVObject* Unk460();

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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    TESObjectCELL* parentCell;
};

// src: f4decomp_symbols.json (TESObjectCELL::RenderTestCell)
class TESObjectCELL {
public:
    struct RENDER_TEST_DATA;

    static void RenderTestCell(TESObjectCELL* apCell, RENDER_TEST_DATA* apTestData, NiPoint3* apTestCoord);
};

// The player.
extern TESObjectREFR* DAT_145aa4388;

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool RenderTestHereFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x140524850
bool Script::RenderTestHereFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    if (DAT_145aa4388->parentCell) {
        NiPoint3 playerloc = DAT_145aa4388->Unk460()->m_kWorld.m_Translate;
        TESObjectCELL::RenderTestCell(DAT_145aa4388->parentCell, nullptr, &playerloc);
        ConsoleLog::GetSingleton()->PrintLine("RenderTestCell complete. Check warnings file for more info.");
    } else {
        ConsoleLog::GetSingleton()->PrintLine("RenderTestCell failed: no cell");
    }
    return true;
}
}   // namespace f4m_140524850

// @f4 0x1405248f0
namespace f4m_1405248f0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The cinematic part of the active image-space settings; three of its values are set here.
struct ImageSpaceCinematic {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float value24;
    float value28;
    float value2C;
};

// src: reasoned name. The image-space manager; it hands out the current cinematic settings.
class ImageSpaceManager {
public:
    ImageSpaceCinematic* FUN_1427daaa0();  // the current cinematic settings
};

extern ImageSpaceManager* DAT_1467220e8;  // the image-space manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetCinematicParam" (short name "SCP", help "Sets various values for the imagespace cinematics"), opcode
// 0x194; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Writes its three float arguments into the current cinematic image-space settings.
bool Cmd_SetCinematicParam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float second = 0.0f;
    float first = 0.0f;
    float third = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second, &third)) {
        return false;
    }
    ImageSpaceCinematic* cinematic = DAT_1467220e8->FUN_1427daaa0();
    cinematic->value28 = second;
    cinematic->value24 = first;
    cinematic->value2C = third;
    return true;
}
}   // namespace f4m_1405248f0

// @f4 0x1405249a0
namespace f4m_1405249a0 {
class TESObjectREFR;

// src: PC_PDB_2019 ImageSpaceBaseData
struct ImageSpaceBaseData {
    float fHDRDataA[9];
    float fCinematicDataA[3];
    float fTintDataA[4];
    float fDOFDataA[6];
};

// src: PC_PDB_2019 ImageSpaceManager, f4decomp_symbols.json
class ImageSpaceManager {
public:
    ImageSpaceBaseData* GetConsoleBaseData();
};

extern ImageSpaceManager* DAT_1467220e8;

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

struct SCRIPT_PARAMETER;
class ScriptLocals;

// A script.  src: PC_PDB_2019 Script, f4decomp_symbols.json
class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetTintParamFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x1405249a0
bool Script::SetTintParamFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    float fr = 0.0f;
    float fg = 0.0f;
    float fb = 0.0f;
    float fa = 0.0f;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &fr, &fg, &fb, &fa)) {
        ConsoleLog::GetSingleton()->PrintLine("params: R G B A");
        return false;
    }
    ImageSpaceBaseData* pData = DAT_1467220e8->GetConsoleBaseData();
    pData->fTintDataA[1] = fr;
    pData->fTintDataA[2] = fg;
    pData->fTintDataA[3] = fb;
    pData->fTintDataA[0] = fa;
    return true;
}
}   // namespace f4m_1405249a0

// @f4 0x140524a80
namespace f4m_140524a80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The cinematic part of the active image-space settings; three of its values are set here.
struct ImageSpaceCinematic {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float value24;
    float value28;
    float value2C;
};

// src: reasoned name. The image-space manager; it hands out the current cinematic settings.
class ImageSpaceManager {
public:
    ImageSpaceCinematic* FUN_1427daaa0();  // the current cinematic settings
};

extern ImageSpaceManager* DAT_1467220e8;  // the image-space manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetHDRParam" (short name "SHP", help "Sets various values for the HDR shader"), opcode 0x196; this is
// the command's execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Writes its nine float arguments into the current image-space settings block.
bool Cmd_SetHDRParam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    float arg6 = 0.0f;
    float arg7 = 0.0f;
    float arg4 = 0.0f;
    float arg5 = 0.0f;
    float arg1 = 0.0f;
    float arg2 = 0.0f;
    float arg3 = 0.0f;
    float arg8 = 0.0f;
    float arg9 = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &arg1, &arg2,
                       &arg3, &arg4, &arg5, &arg6, &arg7, &arg8, &arg9)) {
        return false;
    }
    ImageSpaceCinematic* settings = DAT_1467220e8->FUN_1427daaa0();
    settings->unk10 = arg6;
    settings->unk14 = arg7;
    settings->unk08 = arg4;
    settings->unk0C = arg5;
    settings->unk00 = arg1;
    settings->unk04 = arg3;
    settings->unk18 = arg8;
    settings->unk1C = arg9;
    settings->unk20 = arg2;
    return true;
}
}   // namespace f4m_140524a80

// @f4 0x140524bc0
namespace f4m_140524bc0 {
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

// HDR, cinematic and tint values of an image space; the field names come from the strings this command prints.
struct ImageSpaceBaseData {
    float eyeAdaptSpeed;       // 00
    float bloomRadius;         // 04
    float bloomThreshold;      // 08
    float bloomScale;          // 0C
    float targetLuminanceMin;  // 10
    float targetLuminanceMax;  // 14
    float sunlightScale;       // 18
    float skyScale;            // 1C
    float eyeAdaptStrength;    // 20
    float saturation;          // 24
    float brightness;          // 28
    float contrast;            // 2C
    float tintAmount;          // 30
    float tintRed;             // 34
    float tintGreen;           // 38
    float tintBlue;            // 3C
};

// The part of the image-space manager this command reads.
struct ImageSpaceManagerState {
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
    ImageSpaceBaseData* baseData;      // 60
    ImageSpaceBaseData* overrideData;  // 68
};

extern ImageSpaceManagerState* DAT_1467220e8;  // the image-space manager

// src: STRING "PrintHDRParam" (short name "PHP", help "Prints current HDR settings."), opcode 0x199; this is the
// command's execute function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Prints the active image-space values (the override when one is set) on the console.
bool Cmd_PrintHDRParam_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                               uint32_t& offset)
{
    const ImageSpaceBaseData* data =
        DAT_1467220e8->overrideData ? DAT_1467220e8->overrideData : DAT_1467220e8->baseData;
    DAT_1458e0ae0->FUN_141262e90("*HDR*  Eye Adapt Speed: %f    Eye Adapt Strength: %f", data->eyeAdaptSpeed,
                                 data->eyeAdaptStrength);
    DAT_1458e0ae0->FUN_141262e90("     Bloom Radius: %f    Bloom Threshold: %f   Bloom Scale: %f", data->bloomRadius,
                                 data->bloomThreshold, data->bloomScale);
    DAT_1458e0ae0->FUN_141262e90("     Target Luminance: %f %f", data->targetLuminanceMin, data->targetLuminanceMax);
    DAT_1458e0ae0->FUN_141262e90("     Sunlight Scale: %f    Sky Scale: %f", data->sunlightScale, data->skyScale);
    DAT_1458e0ae0->FUN_141262e90("*Cinematic*  Saturation: %f   Brightness: %f   Contrast: %f", data->saturation,
                                 data->brightness, data->contrast);
    DAT_1458e0ae0->FUN_141262e90("*Tint*  R: %f   G: %f   B: %f   Amount: %f", data->tintRed, data->tintGreen,
                                 data->tintBlue, data->tintAmount);
    return true;
}
}   // namespace f4m_140524bc0

// @f4 0x140524d40
namespace f4m_140524d40 {
// Always true (a trivial override).
bool FUN_140524d40()
{
    return true;
}
}   // namespace f4m_140524d40

// @f4 0x140524d50
namespace f4m_140524d50 {
// Always true (a trivial override).
bool FUN_140524d50()
{
    return true;
}
}   // namespace f4m_140524d50

// @f4 0x140524d60
namespace f4m_140524d60 {
// Always true (a trivial override).
bool FUN_140524d60()
{
    return true;
}
}   // namespace f4m_140524d60

// @f4 0x140524d70
namespace f4m_140524d70 {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct ObjectReference;
struct ControlMap;

bool FUN_1404e37d0(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);
void FUN_141b20e00(ControlMap* controls, uint32_t mask, bool enabled);
void FUN_141b20e80(ControlMap* controls, uint32_t mask, bool enabled);
extern ControlMap* DAT_1458d0780;

bool FUN_140524d70(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* caller, Script* script, ScriptState* state, double* result, uint32_t* offset)
{
    uint32_t movement = 1;
    uint32_t activate = 1;
    uint32_t fighting = 1;
    uint32_t cameraSwitch = 1;
    uint32_t looking = 1;
    uint32_t sneaking = 1;
    uint32_t menu = 1;
    uint32_t journalTabs = 1;
    uint32_t vats = 1;
    uint32_t favorites = 1;
    uint32_t running = 1;

    if (!FUN_1404e37d0(parameters, bytecode, offset, subject, caller, script, state,
        &movement, &fighting, &cameraSwitch, &looking, &sneaking, &menu,
        &activate, &journalTabs, &vats, &favorites, &running))
    {
        return false;
    }

    uint32_t inputMask = 0;
    uint32_t secondaryMask = 0;
    if (movement) inputMask |= 0x401;
    if (fighting) inputMask |= 0x40;
    if (looking) inputMask |= 0x02;
    if (sneaking) inputMask |= 0x80;
    if (menu) inputMask |= 0x100;

    if (cameraSwitch) secondaryMask |= 0x08;
    if (journalTabs) secondaryMask |= 0x01;
    if (activate) secondaryMask |= 0x02;
    if (vats) secondaryMask |= 0x10;
    if (favorites) secondaryMask |= 0x20;
    if (running) secondaryMask |= 0x100;

    if (inputMask)
    {
        FUN_141b20e00(DAT_1458d0780, inputMask, true);
    }
    if (secondaryMask)
    {
        FUN_141b20e80(DAT_1458d0780, secondaryMask, true);
    }
    return true;
}
}   // namespace f4m_140524d70

// @f4 0x140524f10
namespace f4m_140524f10 {
extern void* DAT_1458d0780;

void FUN_141b20f00(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140524f10(void* context, void* const& item)
{
    FUN_141b20f00(DAT_1458d0780, item);
    return true;
}
}   // namespace f4m_140524f10

// @f4 0x140524f30
namespace f4m_140524f30 {
// src: PC_PDB_2019 0x140524f30

struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class BGSCameraPath;

// A loaded form: its type code sits at +0x1a.
struct Form140524f30 {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool PlayVATSCamerasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

class VATS {
public:
    void SetForceCameraPath(BGSCameraPath* apPath);
};

class ConsoleLog {
public:
    void PrintLine(const char* apFormat, ...);
};

extern VATS* DAT_1458e2a30;
extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

Form140524f30* FUN_140152eb0(const char* apEditorID);

// Queues the named camera path for the next VATS playback and reports it on the console.
bool Script::PlayVATSCamerasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char name[0x200];
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                         apScriptLocals, name))
        return false;

    Form140524f30* form = FUN_140152eb0(name);
    BGSCameraPath* path = (form && form->formType == 0x64) ? (BGSCameraPath*)form : 0;
    DAT_1458e2a30->SetForceCameraPath(path);
    if (DAT_146a8c830) {
        if (path)
            DAT_1458e0ae0->PrintLine("PlayVATSCameras '%s' queued for next VATS playback.", name);
        else
            DAT_1458e0ae0->PrintLine("PlayVATSCameras '%s' not found.", name);
    }
    return true;
}
}   // namespace f4m_140524f30

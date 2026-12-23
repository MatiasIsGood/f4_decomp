// src/f4staging/f4blk_1404f0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1404fa070
namespace f4m_1404fa070 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cb3d0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404fa070(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cb3d0(&state, 0, 0, value);
}
}   // namespace f4m_1404fa070

// @f4 0x1404fa0b0
namespace f4m_1404fa0b0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cb440(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404fa0b0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cb440(&state, 0, 0, value);
}
}   // namespace f4m_1404fa0b0

// @f4 0x1404fa0f0
namespace f4m_1404fa0f0 {
// Zero-initializes the 0x68-byte working state.  src: traced callee
extern "C" void* FUN_14072a720(void* pState);

// Fills the working state and writes the result through pOut.  src: traced
// callee
extern "C" void FUN_1404cd2b0(void* pState, void* pUnused1, void* pUnused2,
                              void* pOut);

// The 0x68-byte working state.  src: reasoned name
struct WorkingState {
    uint8_t m_pad00[0x68];
};

// Evaluates the state into the seventh argument.  src: reasoned name
//
// The live pointer is the seventh argument, so it arrives on the stack at
// E+0x38 (rsp+0xd0 after the 0x98-byte frame); the first six arguments are
// unused.
void FUN_1404fa0f0(void* pUnused1, void* pUnused2, void* pUnused3,
                   void* pUnused4, void* pUnused5, void* pUnused6,
                   void* pOut)
{
    WorkingState kState;

    FUN_14072a720(&kState);
    FUN_1404cd2b0(&kState, NULL, NULL, pOut);
}
}   // namespace f4m_1404fa0f0

// @f4 0x1404fa130
namespace f4m_1404fa130 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404cb4d0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404fa130(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cb4d0(found, 0, context);
}
}   // namespace f4m_1404fa130

// @f4 0x1404fa1d0
namespace f4m_1404fa1d0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: MapMarkerData (the map marker extra data of a reference)
class MapMarkerData {
public:
    bool FUN_1400dea40();               // whether the marker is shown on the map
    void FUN_1400dea50(bool visible);   // shows or hides the marker on the map
    bool FUN_1400dea70();               // whether the player can fast travel to the marker
    void FUN_1400dea80(bool canTravel); // allows or forbids fast travel to the marker
    const char* FUN_1400de9e0();        // the marker's name
};

// stand-in: ObjectRefHandle (returned through memory, so it is not a plain struct)
struct ObjectRefHandle {
    ObjectRefHandle();

    uint32_t m_handle;
};

// stand-in: TESObjectREFR (virtuals up to AddChange)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void AddChange(uint32_t changeFlags);   // 68

    MapMarkerData* FUN_14047fcc0();     // the reference's map marker data
    ObjectRefHandle FUN_140411410();    // a handle to the reference
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void FUN_140ae1e90(const char* message, const char* sound, bool a3, bool a4);   // shows a HUD message
void FUN_140e96e20(const ObjectRefHandle& marker, MapMarkerData* data, uint32_t a3, bool changed);   // reports the marker change

extern const char* DAT_14372f560;       // the format of the "marker added" message

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: AddToMap)
bool Cmd_AddToMap_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    bool changed = false;
    TESObjectREFR* marker = 0;
    uint32_t canTravel = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &marker, &canTravel))
        return false;
    if (marker && marker->FUN_14047fcc0()) {
        if (!marker->FUN_14047fcc0()->FUN_1400dea40())
            changed = true;
        marker->FUN_14047fcc0()->FUN_1400dea50(true);
        marker->AddChange(0x80000000);
        if (canTravel) {
            if (!marker->FUN_14047fcc0()->FUN_1400dea70())
                changed = true;
            marker->FUN_14047fcc0()->FUN_1400dea80(true);
        }
        if (changed) {
            char message[260];
            const char* format = DAT_14372f560;
            FormatTextBuffer(message, sizeof(message), format, marker->FUN_14047fcc0()->FUN_1400de9e0());
            FUN_140ae1e90(message, 0, true, true);
            FUN_140e96e20(marker->FUN_140411410(), marker->FUN_14047fcc0(), 0, changed);
        }
    }
    result = 1.0f;
    return true;
}
}   // namespace f4m_1404fa1d0

// @f4 0x1404fa370
namespace f4m_1404fa370 {
// Starts a dialogue-style interaction between two references once the target query succeeds.

class ActorState {
public:
    virtual void Unk_000();
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_00A();
    virtual void Unk_00B();
    virtual void Unk_00C();
    virtual void Unk_00D();
    virtual void Unk_00E();
    virtual void Unk_00F();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_01A();
    virtual void Unk_01B();
    virtual void Unk_01C();
    virtual void Unk_01D();
    virtual void Unk_01E();
    virtual void Unk_01F();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual int GetLifeState();  // 120
};

class TESObjectREFR {
public:
    virtual void Unk_000();
    virtual void Unk_001();
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
    virtual void Unk_005();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_00A();
    virtual void Unk_00B();
    virtual void Unk_00C();
    virtual void Unk_00D();
    virtual void Unk_00E();
    virtual void Unk_00F();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual void Unk_017();
    virtual void Unk_018();
    virtual void Unk_019();
    virtual void Unk_01A();
    virtual void Unk_01B();
    virtual void Unk_01C();
    virtual void Unk_01D();
    virtual void Unk_01E();
    virtual void Unk_01F();
    virtual void Unk_020();
    virtual void Unk_021();
    virtual void Unk_022();
    virtual void Unk_023();
    virtual void Unk_024();
    virtual void Unk_025();
    virtual void Unk_026();
    virtual void Unk_027();
    virtual void Unk_028();
    virtual void Unk_029();
    virtual void Unk_02A();
    virtual void Unk_02B();
    virtual void Unk_02C();
    virtual void Unk_02D();
    virtual void Unk_02E();
    virtual void Unk_02F();
    virtual void Unk_030();
    virtual void Unk_031();
    virtual void Unk_032();
    virtual void Unk_033();
    virtual void Unk_034();
    virtual void Unk_035();
    virtual void Unk_036();
    virtual void Unk_037();
    virtual void Unk_038();
    virtual void Unk_039();
    virtual void Unk_03A();
    virtual void Unk_03B();
    virtual void Unk_03C();
    virtual void Unk_03D();
    virtual void Unk_03E();
    virtual void Unk_03F();
    virtual void Unk_040();
    virtual void Unk_041();
    virtual void Unk_042();
    virtual void Unk_043();
    virtual void Unk_044();
    virtual void Unk_045();
    virtual void Unk_046();
    virtual void Unk_047();
    virtual void Unk_048();
    virtual void Unk_049();
    virtual void Unk_04A();
    virtual void Unk_04B();
    virtual void Unk_04C();
    virtual void Unk_04D();
    virtual void Unk_04E();
    virtual void Unk_04F();
    virtual void Unk_050();
    virtual void Unk_051();
    virtual void Unk_052();
    virtual void Unk_053();
    virtual void Unk_054();
    virtual void Unk_055();
    virtual void Unk_056();
    virtual void Unk_057();
    virtual void Unk_058();
    virtual void Unk_059();
    virtual void Unk_05A();
    virtual void Unk_05B();
    virtual void Unk_05C();
    virtual void Unk_05D();
    virtual void Unk_05E();
    virtual void Unk_05F();
    virtual void Unk_060();
    virtual void Unk_061();
    virtual void Unk_062();
    virtual void Unk_063();
    virtual void Unk_064();
    virtual void Unk_065();
    virtual void Unk_066();
    virtual void Unk_067();
    virtual void Unk_068();
    virtual void Unk_069();
    virtual void Unk_06A();
    virtual void Unk_06B();
    virtual void Unk_06C();
    virtual void Unk_06D();
    virtual void Unk_06E();
    virtual void Unk_06F();
    virtual void Unk_070();
    virtual void Unk_071();
    virtual void Unk_072();
    virtual void Unk_073();
    virtual void Unk_074();
    virtual void Unk_075();
    virtual void Unk_076();
    virtual void Unk_077();
    virtual void Unk_078();
    virtual void Unk_079();
    virtual void Unk_07A();
    virtual void Unk_07B();
    virtual void Unk_07C();
    virtual void Unk_07D();
    virtual void Unk_07E();
    virtual void Unk_07F();
    virtual void Unk_080();
    virtual void Unk_081();
    virtual void Unk_082();
    virtual void Unk_083();
    virtual void Unk_084();
    virtual void Unk_085();
    virtual void Unk_086();
    virtual void Unk_087();
    virtual void Unk_088();
    virtual void Unk_089();
    virtual void Unk_08A();
    virtual void Unk_08B();
    virtual void Unk_08C();
    virtual void Unk_08D();
    virtual void Unk_08E();
    virtual void Unk_08F();
    virtual void Unk_090();
    virtual void Unk_091();
    virtual void Unk_092();
    virtual void Unk_093();
    virtual void Unk_094();
    virtual void Unk_095();
    virtual void Unk_096();
    virtual void Unk_097();
    virtual void Unk_098();
    virtual void Unk_099();
    virtual void Unk_09A();
    virtual void Unk_09B();
    virtual void Unk_09C();
    virtual void Unk_09D();
    virtual void Unk_09E();
    virtual void Unk_09F();
    virtual void Unk_0A0();
    virtual void Unk_0A1();
    virtual void Unk_0A2();
    virtual void Unk_0A3();
    virtual void Unk_0A4();
    virtual void Unk_0A5();
    virtual void Unk_0A6();
    virtual void Unk_0A7();
    virtual void Unk_0A8();
    virtual void Unk_0A9();
    virtual void Unk_0AA();
    virtual void Unk_0AB();
    virtual void Unk_0AC();
    virtual void Unk_0AD();
    virtual void Unk_0AE();
    virtual void Unk_0AF();
    virtual void Unk_0B0();
    virtual void Unk_0B1();
    virtual void Unk_0B2();
    virtual void Unk_0B3();
    virtual void Unk_0B4();
    virtual void Unk_0B5();
    virtual void Unk_0B6();
    virtual void Unk_0B7();
    virtual void Unk_0B8();
    virtual void Unk_0B9();
    virtual void Unk_0BA();
    virtual void Unk_0BB();
    virtual void Unk_0BC();
    virtual void Unk_0BD();
    virtual void Unk_0BE();
    virtual void Unk_0BF();
    virtual void Unk_0C0();
    virtual void Unk_0C1();
    virtual void Unk_0C2();
    virtual void Unk_0C3();
    virtual void Unk_0C4();
    virtual void Unk_0C5();
    virtual void Unk_0C6();
    virtual void Unk_0C7();
    virtual void Unk_0C8();
    virtual void Unk_0C9();
    virtual void Unk_0CA();
    virtual void Unk_0CB();
    virtual void Unk_0CC();
    virtual void Unk_0CD();
    virtual void Unk_0CE();
    virtual void Unk_0CF();
    virtual void Unk_0D0();
    virtual void Unk_0D1();
    virtual void Unk_0D2();
    virtual void Unk_0D3();
    virtual void Unk_0D4();
    virtual void Unk_0D5();
    virtual void Unk_0D6();
    virtual void Unk_0D7();
    virtual void Unk_0D8();
    virtual void Unk_0D9();
    virtual void Unk_0DA();
    virtual void Unk_0DB();
    virtual void Unk_0DC();
    virtual void Unk_0DD();
    virtual void Unk_0DE();
    virtual void Unk_0DF();
    virtual void Unk_0E0();
    virtual void Unk_0E1();
    virtual void Unk_0E2();
    virtual void Unk_0E3();
    virtual void Unk_0E4();
    virtual void Unk_0E5();
    virtual void Unk_0E6();
    virtual void Unk_0E7();
    virtual void Unk_0E8();
    virtual void Unk_0E9();
    virtual void Unk_0EA();
    virtual void Unk_0EB();
    virtual void Unk_0EC();
    virtual void Unk_0ED();
    virtual void Unk_0EE();
    virtual void Unk_0EF();
    virtual void Unk_0F0();
    virtual void Unk_0F1();
    virtual void Unk_0F2();
    virtual void Unk_0F3();
    virtual void Unk_0F4();
    virtual void StartInteraction(TESObjectREFR* other, void* first, void* second);  // 7A8
    void* unk008;
    uint32_t formFlags;    // 10
    uint32_t formID;       // 14
    uint16_t unk018;
    uint8_t formType;      // 1A
    uint8_t unk01B;
    uint32_t unk01C;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    ActorState actorState;  // 128
};

class PlayerCharacter : public TESObjectREFR {
public:
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    void* unk408;
    void* unk410;
    void* unk418;
    void* unk420;
    void* unk428;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* unk5D8;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    void* unk5F8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* unk650;
    void* unk658;
    void* unk660;
    void* unk668;
    void* unk670;
    void* unk678;
    void* unk680;
    void* unk688;
    void* unk690;
    void* unk698;
    void* unk6A0;
    void* unk6A8;
    void* unk6B0;
    void* unk6B8;
    void* unk6C0;
    void* unk6C8;
    void* unk6D0;
    void* unk6D8;
    void* unk6E0;
    void* unk6E8;
    void* unk6F0;
    void* unk6F8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* unk738;
    void* unk740;
    void* unk748;
    void* unk750;
    void* unk758;
    void* unk760;
    void* unk768;
    void* unk770;
    void* unk778;
    void* unk780;
    void* unk788;
    void* unk790;
    void* unk798;
    void* unk7A0;
    void* unk7A8;
    void* unk7B0;
    void* unk7B8;
    void* unk7C0;
    void* unk7C8;
    void* unk7D0;
    void* unk7D8;
    void* unk7E0;
    void* unk7E8;
    void* unk7F0;
    void* unk7F8;
    void* unk800;
    void* unk808;
    void* unk810;
    void* unk818;
    void* unk820;
    void* unk828;
    void* unk830;
    void* unk838;
    void* unk840;
    void* unk848;
    void* unk850;
    void* unk858;
    void* unk860;
    void* unk868;
    void* unk870;
    void* unk878;
    void* unk880;
    void* unk888;
    void* unk890;
    void* unk898;
    void* unk8A0;
    void* unk8A8;
    void* unk8B0;
    void* unk8B8;
    void* unk8C0;
    void* unk8C8;
    void* unk8D0;
    void* unk8D8;
    void* unk8E0;
    void* unk8E8;
    void* unk8F0;
    void* unk8F8;
    void* unk900;
    void* unk908;
    void* unk910;
    void* unk918;
    void* unk920;
    void* unk928;
    void* unk930;
    void* unk938;
    void* unk940;
    void* unk948;
    void* unk950;
    void* unk958;
    void* unk960;
    void* unk968;
    void* unk970;
    void* unk978;
    void* unk980;
    void* unk988;
    void* unk990;
    void* unk998;
    void* unk9A0;
    void* unk9A8;
    void* unk9B0;
    void* unk9B8;
    void* unk9C0;
    void* unk9C8;
    void* unk9D0;
    void* unk9D8;
    void* unk9E0;
    void* unk9E8;
    void* unk9F0;
    void* unk9F8;
    void* lastScene;  // A00
};

struct SceneInfo {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint8_t type;  // 24
};

// Topic data block used while the interaction is set up.
struct TopicState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

extern PlayerCharacter* DAT_145aa4388;

bool FUN_1404e37d0(void* arg1, void* arg2, void* arg8, TESObjectREFR* speaker, void* arg4, void* arg5, void* arg6,
    TESObjectREFR** target, void** unk29, void** firstTopic, void** secondTopic, bool* flag1, bool* flag2);
void FUN_1407264f0(TopicState* state);
void FUN_140726850(TopicState* state, void* topic);
void FUN_1407265f0(TopicState* state);
SceneInfo* FUN_140da8e60(TESObjectREFR* actor);
void FUN_14040c750(TESObjectREFR* speaker, TESObjectREFR* target, void* topic, int mode, bool a, bool b, bool c);

bool FUN_1404fa370(void* arg1, void* arg2, TESObjectREFR* speaker, void* arg4, void* arg5, void* arg6, void* arg7, void* arg8)
{
    TESObjectREFR* target = 0;
    void* unk29 = 0;
    void* firstTopic = 0;
    void* secondTopic = 0;
    bool flag1 = true;
    bool flag2 = false;
    if (!FUN_1404e37d0(arg1, arg2, arg8, speaker, arg4, arg5, arg6, &target, &unk29, &firstTopic, &secondTopic, &flag1, &flag2))
        return false;
    if (speaker && target && !(bool)((speaker->formFlags >> 11) & 1) && !(bool)((target->formFlags >> 11) & 1)) {
        TopicState first;
        TopicState second;
        TopicState* firstState = 0;
        TopicState* secondState = 0;
        FUN_1407264f0(&first);
        FUN_1407264f0(&second);
        if (firstTopic) {
            firstState = &first;
            FUN_140726850(&first, firstTopic);
        }
        if (secondTopic) {
            secondState = &second;
            FUN_140726850(&second, secondTopic);
        }
        TESObjectREFR* actor = speaker->formType == 0x41 ? speaker : 0;
        TESObjectREFR* other = 0;
        if (target && target->formType == 0x41)
            other = target;
        if (actor && other && !(bool)((actor->formFlags >> 11) & 1) && !(bool)((other->formFlags >> 11) & 1) &&
            actor->actorState.GetLifeState() != 7) {
            PlayerCharacter* player = DAT_145aa4388;
            if (actor == player) {
                FUN_14040c750(other, player, 0, 1, false, false, false);
            } else {
                actor->StartInteraction(other, firstState, secondState);
                SceneInfo* scene = FUN_140da8e60(actor);
                if (scene && scene->type == 0x1c)
                    DAT_145aa4388->lastScene = scene;
            }
        } else {
            FUN_14040c750(speaker, target, 0, 1, false, false, false);
        }
        FUN_1407265f0(&second);
        FUN_1407265f0(&first);
    }
    return true;
}
}   // namespace f4m_1404fa370

// @f4 0x1404fa590
namespace f4m_1404fa590 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the dialogue data a topic points to (only the flags are used here)
struct TopicData {
    uint8_t pad00[0x20];
    uint32_t m_flags;                   // 20 (bit 0: known to the player)
};

// stand-in: TESTopic (only the data pointer is used here)
struct TESTopic {
    uint8_t pad00[0x38];
    TopicData* m_data;                  // 38
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: AddTopic)
bool Cmd_AddTopic_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESTopic* topic = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &topic))
        return false;
    if (topic)
        topic->m_data->m_flags |= 1;
    return true;
}
}   // namespace f4m_1404fa590

// @f4 0x1404fa600
namespace f4m_1404fa600 {
class AIProcess;
class Actor;
class BGSDefaultObjectManager;
class BGSSoundCategory;
class BGSSoundOutput;
class BSSoundHandle;
class DialogueItem;
class NiPoint3;
class PlayerCharacter;
class Script;
class ScriptLocals;
class TESForm;
class TESObjectREFR;
class TESTopic;
class TESTopicInfo;
struct SCRIPT_PARAMETER;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &h) throw() { this->handle = h.handle; }
  BSPointerHandle(unsigned n) throw() { this->handle = n; }
  BSPointerHandle() throw() { this->handle = 0; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&refCount));
  }
  void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
    if ((count & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned refCount;
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[8];
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  char pad1b[5];
  bool IsDeleted() const { return (formFlags >> 5) & 1; }
  bool IsDisabled() const { return (formFlags >> 11) & 1; }
};

class TESBoundObject : public TESForm {};
class TESNPC : public TESBoundObject {};
class NiPoint3 {
public:
  float x, y, z;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void RefSlot01();
  virtual void RefSlot02();
  virtual void RefSlot03();
  virtual void RefSlot04();
  virtual void RefSlot05();
  virtual void RefSlot06();
  virtual void RefSlot07();
  virtual void RefSlot08();
  virtual void RefSlot09();
  virtual void RefSlot0a();
  virtual void RefSlot0b();
  virtual void RefSlot0c();
  virtual void RefSlot0d();
  virtual void RefSlot0e();
  virtual void RefSlot0f();
  virtual void RefSlot10();
  virtual void RefSlot11();
  virtual void RefSlot12();
  virtual void RefSlot13();
  virtual void RefSlot14();
  virtual void RefSlot15();
  virtual void RefSlot16();
  virtual void RefSlot17();
  virtual void RefSlot18();
  virtual void RefSlot19();
  virtual void RefSlot1a();
  virtual void RefSlot1b();
  virtual void RefSlot1c();
  virtual void RefSlot1d();
  virtual void RefSlot1e();
  virtual void RefSlot1f();
  virtual void RefSlot20();
  virtual void RefSlot21();
  virtual void RefSlot22();
  virtual void RefSlot23();
  virtual void RefSlot24();
  virtual void RefSlot25();
  virtual void RefSlot26();
  virtual void RefSlot27();
  virtual void RefSlot28();
  virtual void RefSlot29();
  virtual void RefSlot2a();
  virtual void RefSlot2b();
  virtual void RefSlot2c();
  virtual void RefSlot2d();
  virtual void RefSlot2e();
  virtual void RefSlot2f();
  virtual void RefSlot30();
  virtual void RefSlot31();
  virtual void RefSlot32();
  virtual void RefSlot33();
  virtual void RefSlot34();
  virtual void RefSlot35();
  virtual void RefSlot36();
  virtual void RefSlot37();
  virtual void RefSlot38();
  virtual void RefSlot39();
  virtual void RefSlot3a();
  virtual void RefSlot3b();
  virtual void RefSlot3c();
  virtual void RefSlot3d();
  virtual void RefSlot3e();
  virtual void RefSlot3f();
  virtual void RefSlot40();
  virtual void RefSlot41();
  virtual void RefSlot42();
  virtual void RefSlot43();
  virtual void RefSlot44();
  virtual void RefSlot45();
  virtual void RefSlot46();
  virtual void RefSlot47();
  virtual void RefSlot48();
  virtual void RefSlot49();
  virtual void RefSlot4a();
  virtual void RefSlot4b();
  virtual void RefSlot4c();
  virtual void RefSlot4d();
  virtual void RefSlot4e();
  virtual void RefSlot4f();
  virtual void RefSlot50();
  virtual void UpdateSoundCallBack(bool);
  virtual void RefSlot52();
  virtual void RefSlot53();
  virtual void RefSlot54();
  virtual void RefSlot55();
  virtual void RefSlot56();
  virtual void RefSlot57();
  virtual void RefSlot58();
  virtual void RefSlot59();
  virtual void RefSlot5a();
  virtual void RefSlot5b();
  virtual void RefSlot5c();
  virtual void RefSlot5d();
  virtual void RefSlot5e();
  virtual void RefSlot5f();
  virtual void RefSlot60();
  virtual void RefSlot61();
  virtual void RefSlot62();
  virtual void RefSlot63();
  virtual void RefSlot64();
  virtual void RefSlot65();
  virtual void RefSlot66();
  virtual void RefSlot67();
  virtual void RefSlot68();
  virtual void RefSlot69();
  virtual void RefSlot6a();
  virtual void RefSlot6b();
  virtual void RefSlot6c();
  virtual void RefSlot6d();
  virtual void RefSlot6e();
  virtual void RefSlot6f();
  virtual void RefSlot70();
  virtual void RefSlot71();
  virtual void RefSlot72();
  virtual void RefSlot73();
  virtual void RefSlot74();
  virtual void RefSlot75();
  virtual void RefSlot76();
  virtual void RefSlot77();
  virtual void RefSlot78();
  virtual void RefSlot79();
  virtual void RefSlot7a();
  virtual void RefSlot7b();
  virtual void RefSlot7c();
  virtual void RefSlot7d();
  virtual void RefSlot7e();
  virtual void RefSlot7f();
  virtual void RefSlot80();
  virtual void RefSlot81();
  virtual void RefSlot82();
  virtual void RefSlot83();
  virtual void RefSlot84();
  virtual void RefSlot85();
  virtual void RefSlot86();
  virtual void RefSlot87();
  virtual void RefSlot88();
  virtual void RefSlot89();
  virtual void RefSlot8a();
  virtual void RefSlot8b();
  virtual void *Get3D() const;
  virtual void RefSlot8d();
  virtual void RefSlot8e();
  virtual void RefSlot8f();
  virtual void RefSlot90();
  virtual void RefSlot91();
  virtual void RefSlot92();
  virtual void RefSlot93();
  virtual void RefSlot94();
  virtual void RefSlot95();
  virtual void RefSlot96();
  virtual void RefSlot97();
  virtual void RefSlot98();
  virtual void RefSlot99();
  virtual void RefSlot9a();
  virtual void RefSlot9b();
  virtual void RefSlot9c();
  virtual void RefSlot9d();
  virtual void RefSlot9e();
  virtual void RefSlot9f();
  virtual void RefSlota0();
  virtual void RefSlota1();
  virtual void RefSlota2();
  virtual void RefSlota3();
  virtual void RefSlota4();
  virtual void RefSlota5();
  virtual void RefSlota6();
  virtual void RefSlota7();
  virtual void RefSlota8();
  virtual void RefSlota9();
  virtual void SetObjectReference(TESBoundObject *);
  virtual void RefSlotab();
  virtual void RefSlotac();
  virtual void RefSlotad();
  virtual void RefSlotae();
  virtual void RefSlotaf();
  virtual void RefSlotb0();
  virtual void RefSlotb1();
  virtual void RefSlotb2();
  virtual void RefSlotb3();
  virtual void RefSlotb4();
  virtual void RefSlotb5();
  virtual void RefSlotb6();
  virtual void RefSlotb7();
  virtual void RefSlotb8();
  virtual void RefSlotb9();
  virtual void RefSlotba();
  virtual void RefSlotbb();
  virtual void RefSlotbc();
  virtual void RefSlotbd();
  virtual void RefSlotbe();
  virtual void RefSlotbf();
  virtual bool IsDead(bool) const;
  void SetBaseObject(TESBoundObject *obj) throw() { SetObjectReference(obj); }
  char referenceData[0xd0 - 0x30];
  NiPoint3 location;
  static ObjectHandle CreateReference(unsigned char, bool) throw();
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x130 - sizeof(TESObjectREFR)];
  unsigned int actorState;
  char processState[0x300 - 0x134];
  AIProcess *currentProcess;
  char voiceState[0x38c - 0x308];
  float voiceTimer;
};
class PlayerCharacter : public Actor {};
class AIProcess {
public:
  enum HEAD_TRACK_TYPE { ScriptTarget = 4 };
  ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE) const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(const ObjectHandle &h) throw();
  NiPointer() throw() : ptr(0) {}
  NiPointer(const NiPointer &o) throw() : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

// One slot of the handle manager's table.
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // Resolves a handle; a stale handle is cleared.
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.handle = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

extern PlayerCharacter *DAT_145aa4388;
extern unsigned DAT_1438cce04;
extern ObjectHandle FUN_14000a8a0(TESObjectREFR *) throw();
struct SCRIPT_PARAMETER;
class BGSDefaultObjectManager {
public:
  char objectData[0x628];
  BGSSoundOutput *playerVoice;
};
class DialogueItem {
public:
  DialogueItem() throw();
  ~DialogueItem() throw();
  BSTArrayHeapAllocator responseBuffer;
  BSTArrayBase responses;
  TESTopicInfo *pInfo;
  TESTopic *topic;
  void *speakerData;
  void *response;
  int responseIndex;
  unsigned short flags;
  bool state;
};
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() throw() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
};
extern bool FUN_1404e37d0(struct SCRIPT_PARAMETER const *arg0, char const *arg1,
                          unsigned int &arg2, class TESObjectREFR *arg3,
                          class TESObjectREFR *arg4, class Script *arg5,
                          class ScriptLocals *arg6, ...) throw();
extern class BGSDefaultObjectManager &FUN_14006b2a0() throw();
extern void FUN_140e3c2b0(AIProcess *self, class Actor *apActor) throw();
extern void FUN_140e37830(AIProcess *self) throw();
extern int FUN_140d73dd0(Actor const *self) throw();
extern void FUN_140e45500(AIProcess *self, class Actor *apForActor) throw();
extern void FUN_140e45250(AIProcess *self, class Actor *apForActor,
                          class TESObjectREFR *apRef) throw();
extern void FUN_140e39fa0(AIProcess *self) throw();
extern bool FUN_140e99520(PlayerCharacter *self) throw();
extern int FUN_140db8920(Actor const *self) throw();
extern bool FUN_140d71fa0(Actor const *self, bool abIncludeProtected) throw();
extern bool FUN_140e2aaa0(AIProcess *self, class Actor *apActor,
                          class TESTopic *apGreetTopic,
                          class TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack) throw();
extern void FUN_140d928f0(Actor *self, class BSSoundHandle &arOutHandle,
                          class TESTopic *apTopic, class Actor *apTarget,
                          class BGSSoundOutput *apOutputModel,
                          bool abNeverSubtitle, bool abForceCorrectDuration,
                          bool abSayTo) throw();
extern void FUN_140da9880(void *apContext, bool abSucceeded) throw();
extern bool FUN_14061a310(TESTopic *self, class DialogueItem &arOutItem,
                          class TESObjectREFR *apSpeaker,
                          class TESObjectREFR *apTarget,
                          class TESTopicInfo *apInfo,
                          class TESTopic *apPreviousTopic,
                          void *apConversationList) throw();
extern bool FUN_140ca0ba0(DialogueItem *self) throw();
extern void FUN_140ca0c40(DialogueItem *self, int aeScript,
                          bool abMenuWaiting) throw();
extern void FUN_140e368f0(AIProcess *self, bool abFlag) throw();
extern void FUN_140153f00(TESForm *self) throw();
extern void FUN_14040c060(TESObjectREFR *self,
                          class NiPoint3 const &arPoint) throw();
extern void FUN_14047f6e0(TESObjectREFR *self, class TESTopic *apTopic) throw();
extern class DialogueItem *FUN_14061a200(TESTopic *self,
                                         class TESObjectREFR *apSpeaker,
                                         class TESObjectREFR *apTarget,
                                         class TESTopicInfo *apInfo,
                                         class TESTopic *apPreviousTopic,
                                         void *apConversationList) throw();
extern bool FUN_14042d1b0(TESTopicInfo const *self) throw();
extern class BGSSoundOutput *FUN_140622bf0(TESTopicInfo const *self) throw();
extern bool FUN_1403ee470(TESObjectREFR *self, class BSSoundHandle &arOutHandle,
                          class TESTopic *apTopic, class Actor *apTarget,
                          class BGSSoundOutput const *apOutputModel,
                          class BGSSoundCategory const *apCategory) throw();
extern void FUN_140127fd0(void *aHandle) throw();
extern void FUN_14047f6b0(TESObjectREFR *, DialogueItem *, BGSSoundOutput *,
                          BGSSoundCategory *) throw();
class Script {
public:
  static bool SayFunction(const SCRIPT_PARAMETER *, const char *,
                          TESObjectREFR *, TESObjectREFR *, Script *,
                          ScriptLocals *, float &, unsigned &);
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

template <>
inline NiPointer<TESObjectREFR>::NiPointer(const ObjectHandle &h) throw()
    : ptr(0) {
  RefrHandles::GetSmartPointer(h, *this);
}
static inline ObjectHandle HandleFor(TESObjectREFR *ref) throw() {
  if (ref && !(ref->refCount & 0x3ff))
    return ObjectHandle(DAT_1438cce04);
  return FUN_14000a8a0(ref);
}
// src: PC_PDB_2019 0x1404fa600
bool Script::SayFunction(const SCRIPT_PARAMETER *apParameters,
                         const char *apCompiledParams,
                         TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
                         Script *apScript, ScriptLocals *apScriptLocals,
                         float &afReturnValue, unsigned &auiOffset) {
  afReturnValue = 0;
  TESTopic *ptopic = 0;
  int isubtitle = 0;
  TESNPC *pNpc = 0;
  int iPCHead = 0, iAlwaysPlay = 0;
  if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &ptopic, &isubtitle,
                     &pNpc, &iPCHead, &iAlwaysPlay))
    return false;
  bool subtitle = isubtitle != 0;
  BGSSoundOutput *output = iPCHead ? FUN_14006b2a0().playerVoice : 0;
  bool alwaysPlay = iAlwaysPlay != 0;
  Actor *actor = dynamic_cast<Actor *>(apRefObject);
  if (ptopic) {
    if (actor) {
      if (actor->currentProcess && !actor->IsDead(true)) {
        actor->voiceTimer = -1.0f;
        FUN_140e3c2b0(actor->currentProcess, actor);
        FUN_140e37830(actor->currentProcess);
        if (FUN_140d73dd0(actor) == 0) {
          NiPointer<TESObjectREFR> spcurrentScriptTarget(
              actor->currentProcess->GetCurrentHeadTrackTarget(
                  AIProcess::ScriptTarget));
          FUN_140e45500(actor->currentProcess, actor);
          FUN_140e45250(actor->currentProcess, actor,
                        spcurrentScriptTarget.ptr);
          FUN_140e39fa0(actor->currentProcess);
        } else if (iPCHead) {
          BSSoundHandle aSoundHand;
          FUN_140d928f0(actor, aSoundHand, ptopic, actor, output, alwaysPlay,
                        false, true);
          FUN_140da9880((void *)(size_t)actor->formID, true);
          actor->UpdateSoundCallBack(true);
          return true;
        }
        if (!FUN_140e99520(DAT_145aa4388) && !FUN_140db8920(actor) &&
            !(FUN_140d71fa0(actor, true) &&
              ((actor->actorState >> 17) & 15) == 7)) {
          FUN_140e2aaa0(actor->currentProcess, actor, ptopic, 0, subtitle,
                        false, true, true);
        } else {
          DialogueItem voice;
          if (FUN_14061a310(ptopic, voice, actor, 0, 0, 0, 0)) {
            FUN_140ca0ba0(&voice);
            FUN_140ca0c40(&voice, 0, false);
            FUN_140ca0c40(&voice, 1, false);
          }
        }
      } else if (actor->currentProcess)
        FUN_140e368f0(actor->currentProcess, false);
    } else if (apRefObject && pNpc) {
      BGSSoundOutput *selected = output;
      ObjectHandle htempactor = TESObjectREFR::CreateReference(0x41, false);
      NiPointer<TESObjectREFR> sptempactor;
      RefrHandles::GetSmartPointer(htempactor, sptempactor);
      Actor *temp = static_cast<Actor *>(sptempactor.ptr);
      FUN_140153f00(temp);
      temp->SetBaseObject(pNpc);
      FUN_14040c060(temp, apRefObject->location);
      FUN_14047f6e0(apRefObject, ptopic);
      DialogueItem *item = FUN_14061a200(ptopic, temp, 0, 0, 0, 0);
      if (item) {
        TESTopicInfo *info;
        if (!selected && (info = item->pInfo) && FUN_14042d1b0(info))
          selected = FUN_140622bf0(info);
        FUN_14047f6b0(apRefObject, item, selected, 0);
      }
      BSSoundHandle aSoundHand;
      FUN_1403ee470(temp, aSoundHand, ptopic, temp, selected, 0);
      ObjectHandle h = HandleFor(temp);
      FUN_140127fd0(&h);
    } else if (apRefObject->Get3D()) {
      FUN_14047f6e0(apRefObject, ptopic);
      DialogueItem *item = FUN_14061a200(ptopic, apRefObject, 0, 0, 0, 0);
      if (item) {
        TESTopicInfo *info = item->pInfo;
        if (info && FUN_14042d1b0(info))
          output = FUN_140622bf0(info);
        FUN_14047f6b0(apRefObject, item, output, 0);
      }
      BSSoundHandle aSoundHand;
      FUN_1403ee470(apRefObject, aSoundHand, ptopic, 0, output, 0);
    }
  }
  return true;
}
}   // namespace f4m_1404fa600

// @f4 0x1404faeb0
namespace f4m_1404faeb0 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_140d7f980(uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_1436cc750[];
extern unsigned char DAT_1436cb328[];

uint8_t FUN_1404faeb0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_142936c62(arg3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb328), reinterpret_cast<uintptr_t>(DAT_1436cc750), 0);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 11)) & 1) != 0)) {
            if (!((static_cast<uint8_t>((value2 >> 5)) & 1) != 0)) {
                FUN_140d7f980(callResult1, 0, 0);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404faeb0

// @f4 0x1404faf10
namespace f4m_1404faf10 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_140d7f980(uint64_t, uint32_t, uint8_t);

extern unsigned char DAT_1436cc750[];
extern unsigned char DAT_1436cb328[];

uint8_t FUN_1404faf10(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = FUN_142936c62(arg3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb328), reinterpret_cast<uintptr_t>(DAT_1436cc750), 0);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 11)) & 1) != 0)) {
            if (!((static_cast<uint8_t>((value2 >> 5)) & 1) != 0)) {
                FUN_140d7f980(callResult1, 0, 1);
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404faf10

// @f4 0x1404faf70
namespace f4m_1404faf70 {
struct ScriptParam;
struct Script;
struct ScriptLocals;
struct AIProcess;
struct TESForm;
struct TESObjectREFR;
struct Actor;
struct ProcessLists;

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TESForm {
    uint8_t headerBytes[0x1A];
    uint8_t formType;
    uint8_t tailBytes[0x05];
};

struct TESObjectREFR : public TESForm {
    BSHandleRefObject handleRefObject;
};

struct Actor : public TESObjectREFR {
    uint8_t actorDataBeforeFlags[0x2D0 - sizeof(TESObjectREFR)];
    uint32_t actorFlags;
    uint8_t actorDataBeforeProcess[0x300 - 0x2D4];
    AIProcess* currentProcess;

    bool IsFlag30Set() const {
        return ((actorFlags >> 30) & 1) != 0;
    }

    static Actor* FromRef(TESObjectREFR* ref) {
        return (ref->formType == 0x41) ? static_cast<Actor*>(ref) : nullptr;
    }
};

template <class T>
class NiPointer {
public:
    T* ptr;

    explicit NiPointer(T* adoptedPtr = nullptr) : ptr(adoptedPtr) {}

    ~NiPointer() {
        if (ptr) {
            ptr->handleRefObject.DecRefCount();
        }
    }

    T* Get() const {
        return ptr;
    }
};

struct ObjectRefHandle {
    uint32_t handle;
};

extern "C" bool FUN_1404e37d0(const ScriptParam* paramInfo,
                              const char* scriptData,
                              uint32_t& opcodeOffsetPtr,
                              TESObjectREFR* thisObj,
                              TESObjectREFR* containingObj,
                              Script* scriptObj,
                              ScriptLocals* locals,
                              ...);
extern "C" void FUN_140d83c20(Actor* actor, Actor* target, bool flag);
extern "C" void FUN_140e3b430(AIProcess* process, Actor* actor, Actor* target, void* extra);
extern "C" bool FUN_140023870(const ObjectRefHandle& handle, Actor** outRef);
extern "C" ObjectRefHandle* FUN_140f08160(ProcessLists* lists,
                                          ObjectRefHandle* outHandle,
                                          TESForm* form,
                                          bool flag1,
                                          bool flag2);

extern "C" Actor* DAT_145aa4388;
extern "C" ProcessLists* DAT_1458cee98;

// Script command execute handler  // src: reasoned
bool FUN_1404faf70(const ScriptParam* paramInfo,
                   const char* scriptData,
                   TESObjectREFR* thisObj,
                   TESObjectREFR* containingObj,
                   Script* scriptObj,
                   ScriptLocals* locals,
                   double&,
                   uint32_t& opcodeOffsetPtr) {
    Actor* targetActor = nullptr;
    TESForm* targetForm = nullptr;

    FUN_1404e37d0(paramInfo,
                  scriptData,
                  opcodeOffsetPtr,
                  thisObj,
                  containingObj,
                  scriptObj,
                  locals,
                  &targetActor,
                  &targetForm);

    if (!thisObj) {
        return true;
    }

    Actor* selfActor = Actor::FromRef(thisObj);
    if (!selfActor) {
        return true;
    }

    if (!targetActor && !targetForm) {
        FUN_140d83c20(selfActor, DAT_145aa4388, false);
        if (!selfActor->IsFlag30Set()) {
            FUN_140e3b430(selfActor->currentProcess, selfActor, DAT_145aa4388, nullptr);
        }
        return true;
    }

    if (targetActor && targetActor != DAT_145aa4388) {
        FUN_140d83c20(targetActor, DAT_145aa4388, false);
        if (!targetActor->IsFlag30Set()) {
            FUN_140e3b430(targetActor->currentProcess, targetActor, DAT_145aa4388, nullptr);
        }
        return true;
    }

    if (targetForm) {
        ObjectRefHandle handle;
        const ObjectRefHandle* resolvedHandle =
            FUN_140f08160(DAT_1458cee98, &handle, targetForm, true, true);
        Actor* foundRaw = nullptr;
        FUN_140023870(*resolvedHandle, &foundRaw);
        NiPointer<Actor> foundActor(foundRaw);
        if (foundActor.Get()) {
            FUN_140d83c20(foundActor.Get(), DAT_145aa4388, false);
            if (!foundActor.Get()->IsFlag30Set()) {
                FUN_140e3b430(foundActor.Get()->currentProcess,
                              foundActor.Get(),
                              DAT_145aa4388,
                              nullptr);
            }
        }
    }

    return true;
}
}   // namespace f4m_1404faf70

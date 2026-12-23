// src/f4staging/f4blk_142ac0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x142ac90f0
namespace f4m_142ac90f0 {
extern float DAT_145adb7d0;
extern float DAT_145adb7d4;

void FUN_142ac90f0()
{
    DAT_145adb7d4 = DAT_145adb7d0;
}
}   // namespace f4m_142ac90f0

// @f4 0x142ac9110
namespace f4m_142ac9110 {
extern float DAT_145adb7d0;
extern float DAT_145adb7d8;

void FUN_142ac9110()
{
    DAT_145adb7d8 = DAT_145adb7d0;
}
}   // namespace f4m_142ac9110

// @f4 0x142ac93d0
namespace f4m_142ac93d0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_141284fc0();

uint64_t FUN_142ac93d0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "HUDMenu", (void*)&FUN_141284fc0, 0);
}
}   // namespace f4m_142ac93d0

// @f4 0x142ac9410
namespace f4m_142ac9410 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_141285040();

uint64_t FUN_142ac9410()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "PowerArmorHUDMenu", (void*)&FUN_141285040, 0);
}
}   // namespace f4m_142ac9410

// @f4 0x142ac9570
namespace f4m_142ac9570 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1438067c0;   // INISetting "iHUDColorAltWarningR:Interface"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bf2290();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iHUDColorAltWarningR:Interface": registers it with the INISettingCollection.
// src: STRING "iHUDColorAltWarningR:Interface" (the key of the setting at DAT_1438067c0)
void InitINISetting_iHUDColorAltWarningR_Interface()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438067c0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf2290);
}
}   // namespace f4m_142ac9570

// @f4 0x142ac95d0
namespace f4m_142ac95d0 {
// Per-thread memory context id; 0x63 while static settings are being registered.
extern __declspec(thread) int DAT_146a8c9c0;

struct Setting142ac95d0;
// The INIPrefSettingCollection singleton; slot 1 adds a setting.
struct SettingCollection142ac95d0 {
    virtual void Slot0();
    virtual void AddSetting(Setting142ac95d0* setting);
};
extern SettingCollection142ac95d0* DAT_145b5be58;
extern Setting142ac95d0 DAT_143806760;
extern uint32_t DAT_143806768;        // the setting's value
extern const uint32_t DAT_142cde4f8;  // its default
// Makes sure the collection singleton exists.
void FUN_14010a0a0();
void FUN_142bf22d0();
int FUN_142936bcc(void (*function)());

// Static initializer: give the setting at DAT_143806760 its default, register it under memory context 0x63,
// then schedule its destructor.
void FUN_142ac95d0()
{
    DAT_143806768 = DAT_142cde4f8;
    int savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->AddSetting(&DAT_143806760);
    DAT_146a8c9c0 = savedContext;
    FUN_142936bcc(FUN_142bf22d0);
}
}   // namespace f4m_142ac95d0

// @f4 0x142ac9640
namespace f4m_142ac9640 {
// Per-thread memory context id; 0x63 while static settings are being registered.
extern __declspec(thread) int DAT_146a8c9c0;

struct Setting142ac9640;
// The INIPrefSettingCollection singleton; slot 1 adds a setting.
struct SettingCollection142ac9640 {
    virtual void Slot0();
    virtual void AddSetting(Setting142ac9640* setting);
};
extern SettingCollection142ac9640* DAT_145b5be58;
extern Setting142ac9640 DAT_143806748;
extern uint32_t DAT_143806750;        // the setting's value
extern const uint32_t DAT_142cde4f4;  // its default
// Makes sure the collection singleton exists.
void FUN_14010a0a0();
void FUN_142bf2310();
int FUN_142936bcc(void (*function)());

// Static initializer: give the setting at DAT_143806748 its default, register it under memory context 0x63,
// then schedule its destructor.
void FUN_142ac9640()
{
    DAT_143806750 = DAT_142cde4f4;
    int savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->AddSetting(&DAT_143806748);
    DAT_146a8c9c0 = savedContext;
    FUN_142936bcc(FUN_142bf2310);
}
}   // namespace f4m_142ac9640

// @f4 0x142ac96b0
namespace f4m_142ac96b0 {
// Per-thread memory context id; 0x63 while static settings are being registered.
extern __declspec(thread) int DAT_146a8c9c0;

struct Setting142ac96b0;
// The INIPrefSettingCollection singleton; slot 1 adds a setting.
struct SettingCollection142ac96b0 {
    virtual void Slot0();
    virtual void AddSetting(Setting142ac96b0* setting);
};
extern SettingCollection142ac96b0* DAT_145b5be58;
extern Setting142ac96b0 DAT_143806730;
extern uint32_t DAT_143806738;        // the setting's value
extern const uint32_t DAT_142cde4f0;  // its default
// Makes sure the collection singleton exists.
void FUN_14010a0a0();
void FUN_142bf2350();
int FUN_142936bcc(void (*function)());

// Static initializer: give the setting at DAT_143806730 its default, register it under memory context 0x63,
// then schedule its destructor.
void FUN_142ac96b0()
{
    DAT_143806738 = DAT_142cde4f0;
    int savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->AddSetting(&DAT_143806730);
    DAT_146a8c9c0 = savedContext;
    FUN_142936bcc(FUN_142bf2350);
}
}   // namespace f4m_142ac96b0

// @f4 0x142ac97e0
namespace f4m_142ac97e0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143806778;   // INISetting "iHUDColorWarningR:Interface"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bf2410();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iHUDColorWarningR:Interface": registers it with the INISettingCollection.
// src: STRING "iHUDColorWarningR:Interface" (the key of the setting at DAT_143806778)
void InitINISetting_iHUDColorWarningR_Interface()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143806778);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf2410);
}
}   // namespace f4m_142ac97e0

// @f4 0x142ac98a0
namespace f4m_142ac98a0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern GameSettingCollection* DAT_1458e1030;   // the GameSettingCollection singleton
extern Setting DAT_143806880;   // GameSetting "iHUDElementDisplayTimeShort"
void FUN_1400240b0();   // creates the GameSettingCollection singleton on first use
void FUN_142bf2490();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "iHUDElementDisplayTimeShort": registers it with the GameSettingCollection.
// src: STRING "iHUDElementDisplayTimeShort" (the key of the setting at DAT_143806880)
void InitGameSetting_iHUDElementDisplayTimeShort()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_143806880);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf2490);
}
}   // namespace f4m_142ac98a0

// @f4 0x142ac9900
namespace f4m_142ac9900 {
// Fills the table of HUD body-part colour entries (head, torso, arms, legs): each entry takes its part
// from the owner FUN_14006b1f0 returns and points at the two setting names (fHUD_c*Color, fHUD_c*Lamp),
// which are function-local static strings constructed once and destroyed at exit.

// The object FUN_14006b1f0 returns: it holds one part per body region.
struct BodyPartOwner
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    void* head;   // 0x198
    void* torso;   // 0x1a0
    void* leftArm;   // 0x1a8
    void* rightArm;   // 0x1b0
    void* leftLeg;   // 0x1b8
    void* rightLeg;   // 0x1c0
};

// One entry of the table.
struct BodyPartColorEntry
{
    void* part;                      // 0x00
    BSFixedString* colorSetting;     // 0x08
    BSFixedString* lampSetting;      // 0x10
    int32_t unk18;                   // 0x18
};

extern BSFixedString DAT_145adb970;
extern uint32_t DAT_145adb978;
void FUN_142bf1f10();
extern BSFixedString DAT_145adb980;
extern uint32_t DAT_145adb988;
void FUN_142bf1f20();
extern BSFixedString DAT_145adb9d0;
extern uint32_t DAT_145adb9d8;
void FUN_142bf1f70();
extern BSFixedString DAT_145adb9e0;
extern uint32_t DAT_145adb9e8;
void FUN_142bf1f80();
extern BSFixedString DAT_145adb930;
extern uint32_t DAT_145adb938;
void FUN_142bf1ed0();
extern BSFixedString DAT_145adb940;
extern uint32_t DAT_145adb948;
void FUN_142bf1ee0();
extern BSFixedString DAT_145adb950;
extern uint32_t DAT_145adb958;
void FUN_142bf1ef0();
extern BSFixedString DAT_145adb960;
extern uint32_t DAT_145adb968;
void FUN_142bf1f00();
extern BSFixedString DAT_145adb990;
extern uint32_t DAT_145adb998;
void FUN_142bf1f30();
extern BSFixedString DAT_145adb9a0;
extern uint32_t DAT_145adb9a8;
void FUN_142bf1f40();
extern BSFixedString DAT_145adb9b0;
extern uint32_t DAT_145adb9b8;
void FUN_142bf1f50();
extern BSFixedString DAT_145adb9c0;
extern uint32_t DAT_145adb9c8;
void FUN_142bf1f60();
extern BodyPartColorEntry DAT_1438068e8[6];

BodyPartOwner* FUN_14006b1f0();
BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
int FUN_142936bcc(void (*function)());

void FUN_142ac9900()
{
    DAT_1438068e8[0].part = FUN_14006b1f0()->head;
    if (!(DAT_145adb978 & 1))
    {
        DAT_145adb978 |= 1;
        FUN_141b41d40(&DAT_145adb970, "fHUD_cHeadColor");
        FUN_142936bcc(FUN_142bf1f10);
    }
    DAT_1438068e8[0].colorSetting = &DAT_145adb970;
    if (!(DAT_145adb988 & 1))
    {
        DAT_145adb988 |= 1;
        FUN_141b41d40(&DAT_145adb980, "fHUD_cHeadLamp");
        FUN_142936bcc(FUN_142bf1f20);
    }
    DAT_1438068e8[0].lampSetting = &DAT_145adb980;
    DAT_1438068e8[0].unk18 = 0;
    DAT_1438068e8[1].part = FUN_14006b1f0()->torso;
    if (!(DAT_145adb9d8 & 1))
    {
        DAT_145adb9d8 |= 1;
        FUN_141b41d40(&DAT_145adb9d0, "fHUD_cTorsoColor");
        FUN_142936bcc(FUN_142bf1f70);
    }
    DAT_1438068e8[1].colorSetting = &DAT_145adb9d0;
    if (!(DAT_145adb9e8 & 1))
    {
        DAT_145adb9e8 |= 1;
        FUN_141b41d40(&DAT_145adb9e0, "fHUD_cTorsoLamp");
        FUN_142936bcc(FUN_142bf1f80);
    }
    DAT_1438068e8[1].lampSetting = &DAT_145adb9e0;
    DAT_1438068e8[1].unk18 = 6;
    DAT_1438068e8[2].part = FUN_14006b1f0()->leftArm;
    if (!(DAT_145adb938 & 1))
    {
        DAT_145adb938 |= 1;
        FUN_141b41d40(&DAT_145adb930, "fHUD_cArmLColor");
        FUN_142936bcc(FUN_142bf1ed0);
    }
    DAT_1438068e8[2].colorSetting = &DAT_145adb930;
    if (!(DAT_145adb948 & 1))
    {
        DAT_145adb948 |= 1;
        FUN_141b41d40(&DAT_145adb940, "fHUD_cArmLLamp");
        FUN_142936bcc(FUN_142bf1ee0);
    }
    DAT_1438068e8[2].lampSetting = &DAT_145adb940;
    DAT_1438068e8[2].unk18 = 8;
    DAT_1438068e8[3].part = FUN_14006b1f0()->rightArm;
    if (!(DAT_145adb958 & 1))
    {
        DAT_145adb958 |= 1;
        FUN_141b41d40(&DAT_145adb950, "fHUD_cArmRColor");
        FUN_142936bcc(FUN_142bf1ef0);
    }
    DAT_1438068e8[3].colorSetting = &DAT_145adb950;
    if (!(DAT_145adb968 & 1))
    {
        DAT_145adb968 |= 1;
        FUN_141b41d40(&DAT_145adb960, "fHUD_cArmRLamp");
        FUN_142936bcc(FUN_142bf1f00);
    }
    DAT_1438068e8[3].lampSetting = &DAT_145adb960;
    DAT_1438068e8[3].unk18 = 10;
    DAT_1438068e8[4].part = FUN_14006b1f0()->leftLeg;
    if (!(DAT_145adb998 & 1))
    {
        DAT_145adb998 |= 1;
        FUN_141b41d40(&DAT_145adb990, "fHUD_cLegLColor");
        FUN_142936bcc(FUN_142bf1f30);
    }
    DAT_1438068e8[4].colorSetting = &DAT_145adb990;
    if (!(DAT_145adb9a8 & 1))
    {
        DAT_145adb9a8 |= 1;
        FUN_141b41d40(&DAT_145adb9a0, "fHUD_cLegLLamp");
        FUN_142936bcc(FUN_142bf1f40);
    }
    DAT_1438068e8[4].lampSetting = &DAT_145adb9a0;
    DAT_1438068e8[4].unk18 = 13;
    DAT_1438068e8[5].part = FUN_14006b1f0()->rightLeg;
    if (!(DAT_145adb9b8 & 1))
    {
        DAT_145adb9b8 |= 1;
        FUN_141b41d40(&DAT_145adb9b0, "fHUD_cLegRColor");
        FUN_142936bcc(FUN_142bf1f50);
    }
    DAT_1438068e8[5].colorSetting = &DAT_145adb9b0;
    if (!(DAT_145adb9c8 & 1))
    {
        DAT_145adb9c8 |= 1;
        FUN_141b41d40(&DAT_145adb9c0, "fHUD_cLegRLamp");
        FUN_142936bcc(FUN_142bf1f60);
    }
    DAT_1438068e8[5].lampSetting = &DAT_145adb9c0;
}
}   // namespace f4m_142ac9900

// @f4 0x142ac9da0
namespace f4m_142ac9da0 {
extern float DAT_145adb7e4;
extern float DAT_145adb830;
extern float DAT_145adb834;
extern float DAT_145adb838;

void FUN_142ac9da0()
{
	DAT_145adb830 = DAT_145adb7e4;
	DAT_145adb834 = DAT_145adb7e4;
	DAT_145adb838 = DAT_145adb7e4;
}
}   // namespace f4m_142ac9da0

// @f4 0x142ac9dd0
namespace f4m_142ac9dd0 {
extern float DAT_14380667c;
extern float DAT_145adb820;
extern float DAT_145adb824;
extern float DAT_145adb828;

void FUN_142ac9dd0()
{
	DAT_145adb820 = DAT_14380667c;
	DAT_145adb824 = DAT_14380667c;
	DAT_145adb828 = DAT_14380667c;
}
}   // namespace f4m_142ac9dd0

// @f4 0x142ac9e00
namespace f4m_142ac9e00 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf2590();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac9e00() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf2590);
}
}   // namespace f4m_142ac9e00

// @f4 0x142ac9e30
namespace f4m_142ac9e30 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac9e30()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac9e30

// @f4 0x142ac9e40
namespace f4m_142ac9e40 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac9e40()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac9e40

// @f4 0x142ac9e90
namespace f4m_142ac9e90 {
void FUN_142bf25f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac9e90()
{
    FUN_142936bcc(FUN_142bf25f0);
}
}   // namespace f4m_142ac9e90

// @f4 0x142ac9ea0
namespace f4m_142ac9ea0 {
void FUN_142bf2600();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac9ea0()
{
    FUN_142936bcc(FUN_142bf2600);
}
}   // namespace f4m_142ac9ea0

// @f4 0x142ac9eb0
namespace f4m_142ac9eb0 {
void FUN_142bf2610();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac9eb0()
{
    FUN_142936bcc(FUN_142bf2610);
}
}   // namespace f4m_142ac9eb0

// @f4 0x142ac9ec0
namespace f4m_142ac9ec0 {
void FUN_142bf2620();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac9ec0()
{
    FUN_142936bcc(FUN_142bf2620);
}
}   // namespace f4m_142ac9ec0

// @f4 0x142ac9ed0
namespace f4m_142ac9ed0 {
void FUN_142bf2630();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac9ed0()
{
    FUN_142936bcc(FUN_142bf2630);
}
}   // namespace f4m_142ac9ed0

// @f4 0x142ac9ee0
namespace f4m_142ac9ee0 {
void FUN_142bf2640();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac9ee0()
{
    FUN_142936bcc(FUN_142bf2640);
}
}   // namespace f4m_142ac9ee0

// @f4 0x142ac9ef0
namespace f4m_142ac9ef0 {
extern float DAT_145adbdc0;
extern float DAT_142c494e8;
extern float DAT_145adbdcc;

void FUN_142ac9ef0()
{
	DAT_145adbdcc = DAT_142c494e8 * DAT_145adbdc0;
}
}   // namespace f4m_142ac9ef0

// @f4 0x142ac9f10
namespace f4m_142ac9f10 {
extern float DAT_143807ac0;
extern float DAT_145adbdc0;

void FUN_142ac9f10()
{
    DAT_145adbdc0 = DAT_143807ac0;
}
}   // namespace f4m_142ac9f10

// @f4 0x142ac9f30
namespace f4m_142ac9f30 {
extern unsigned char DAT_145adbdb8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac9f30()
{
	FUN_1414a5bf0(DAT_145adbdb8, 0);
}
}   // namespace f4m_142ac9f30

// @f4 0x142ac9fa0
namespace f4m_142ac9fa0 {
extern float DAT_143807af4;
extern float DAT_145adbdd4;

float FUN_142ac9fa0()
{
    DAT_145adbdd4 = 1.0f / DAT_143807af4;
    return 1.0f / DAT_143807af4;
}
}   // namespace f4m_142ac9fa0

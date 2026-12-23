// src/f4staging/f4blk_142ac0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ac7090
namespace f4m_142ac7090 {
extern unsigned char DAT_145adb4b0[];
extern unsigned char DAT_145adb4c0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf0a70();

void FUN_142ac7090()
{
    FUN_141b10fd0(DAT_145adb4b0);
    FUN_141b10d00(DAT_145adb4c0);
    FUN_142936bcc(FUN_142bf0a70);
}
}   // namespace f4m_142ac7090

// @f4 0x142ac70c0
namespace f4m_142ac70c0 {
extern int DAT_1438cce04;
extern int DAT_145adb4a8;

void FUN_142ac70c0()
{
	DAT_145adb4a8 = DAT_1438cce04;
}
}   // namespace f4m_142ac70c0

// @f4 0x142ac70d0
namespace f4m_142ac70d0 {
void FUN_142bf0af0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac70d0()
{
    FUN_142936bcc(FUN_142bf0af0);
}
}   // namespace f4m_142ac70d0

// @f4 0x142ac70e0
namespace f4m_142ac70e0 {
extern unsigned char DAT_145adb468[];
extern unsigned char DAT_145adb478[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf0b10();

void FUN_142ac70e0()
{
    FUN_141b10fd0(DAT_145adb468);
    FUN_141b10d00(DAT_145adb478);
    FUN_142936bcc(FUN_142bf0b10);
}
}   // namespace f4m_142ac70e0

// @f4 0x142ac7110
namespace f4m_142ac7110 {
extern unsigned char DAT_145adb450[];
extern unsigned char DAT_145adb460[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf0b80();

void FUN_142ac7110()
{
    FUN_141b10fd0(DAT_145adb450);
    FUN_141b10d00(DAT_145adb460);
    FUN_142936bcc(FUN_142bf0b80);
}
}   // namespace f4m_142ac7110

// @f4 0x142ac7140
namespace f4m_142ac7140 {
extern float DAT_145adb438;
extern float DAT_142c494e8;
extern float DAT_145adb42c;

void FUN_142ac7140()
{
	DAT_145adb42c = DAT_142c494e8 * DAT_145adb438;
}
}   // namespace f4m_142ac7140

// @f4 0x142ac7160
namespace f4m_142ac7160 {
extern float DAT_1438057bc;
extern float DAT_145adb438;

void FUN_142ac7160()
{
    DAT_145adb438 = DAT_1438057bc;
}
}   // namespace f4m_142ac7160

// @f4 0x142ac7180
namespace f4m_142ac7180 {
extern unsigned char DAT_145adb430[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac7180()
{
	FUN_1414a5bf0(DAT_145adb430, 0);
}
}   // namespace f4m_142ac7180

// @f4 0x142ac7190
namespace f4m_142ac7190 {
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
extern Setting DAT_1438058d8;   // INISetting "bUseConsoleHotkeys:Menu"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bf0c10();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseConsoleHotkeys:Menu": registers it with the INISettingCollection.
// src: STRING "bUseConsoleHotkeys:Menu" (the key of the setting at DAT_1438058d8)
void InitINISetting_bUseConsoleHotkeys_Menu()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438058d8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf0c10);
}
}   // namespace f4m_142ac7190

// @f4 0x142ac71f0
namespace f4m_142ac71f0 {
extern float DAT_1438057f0;
extern float DAT_145adb44c;

float FUN_142ac71f0()
{
    DAT_145adb44c = 1.0f / DAT_1438057f0;
    return 1.0f / DAT_1438057f0;
}
}   // namespace f4m_142ac71f0

// @f4 0x142ac7210
namespace f4m_142ac7210 {
extern float DAT_145adb42c;
extern float DAT_145adb448;

void FUN_142ac7210()
{
    DAT_145adb448 = DAT_145adb42c;
}
}   // namespace f4m_142ac7210

// @f4 0x142ac7230
namespace f4m_142ac7230 {
extern float DAT_145adb42c;
extern float DAT_145adb43c;

void FUN_142ac7230()
{
    DAT_145adb43c = DAT_145adb42c;
}
}   // namespace f4m_142ac7230

// @f4 0x142ac7250
namespace f4m_142ac7250 {
extern float DAT_145adb438;
extern float DAT_145adb440;

void FUN_142ac7250()
{
    DAT_145adb440 = DAT_145adb438;
}
}   // namespace f4m_142ac7250

// @f4 0x142ac7270
namespace f4m_142ac7270 {
extern float DAT_145adb438;
extern float DAT_145adb444;

void FUN_142ac7270()
{
    DAT_145adb444 = DAT_145adb438;
}
}   // namespace f4m_142ac7270

// @f4 0x142ac7290
namespace f4m_142ac7290 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_141262380();

uint64_t FUN_142ac7290()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "Console", (void*)&FUN_141262380, 0);
}
}   // namespace f4m_142ac7290

// @f4 0x142ac72d0
namespace f4m_142ac72d0 {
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
extern Setting DAT_143805860;   // INISetting "iConsoleHistoryCharBufferSize:Menu"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bf0c50();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iConsoleHistoryCharBufferSize:Menu": registers it with the INISettingCollection.
// src: STRING "iConsoleHistoryCharBufferSize:Menu" (the key of the setting at DAT_143805860)
void InitINISetting_iConsoleHistoryCharBufferSize_Menu()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143805860);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf0c50);
}
}   // namespace f4m_142ac72d0

// @f4 0x142ac7330
namespace f4m_142ac7330 {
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
extern Setting DAT_143805878;   // INISetting "iConsoleSelectedRefColor:Menu"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bf0c90();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iConsoleSelectedRefColor:Menu": registers it with the INISettingCollection.
// src: STRING "iConsoleSelectedRefColor:Menu" (the key of the setting at DAT_143805878)
void InitINISetting_iConsoleSelectedRefColor_Menu()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143805878);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf0c90);
}
}   // namespace f4m_142ac7330

// @f4 0x142ac7390
namespace f4m_142ac7390 {
struct IniSetting;

struct SettingCollection
{
    virtual void Destroy();
    virtual void Add(IniSetting* setting);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern SettingCollection* DAT_145edb528;
extern IniSetting DAT_143805800;

void FUN_140024120();
void FUN_142bf0cd0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142ac7390()
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143805800);
    *context = previous;

    return FUN_142936bcc(FUN_142bf0cd0);
}
}   // namespace f4m_142ac7390

// @f4 0x142ac73f0
namespace f4m_142ac73f0 {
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
extern Setting DAT_143805830;   // INISetting "iConsoleTextSize:Menu"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bf0d10();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iConsoleTextSize:Menu": registers it with the INISettingCollection.
// src: STRING "iConsoleTextSize:Menu" (the key of the setting at DAT_143805830)
void InitINISetting_iConsoleTextSize_Menu()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143805830);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf0d10);
}
}   // namespace f4m_142ac73f0

// @f4 0x142ac7450
namespace f4m_142ac7450 {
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
extern Setting DAT_143805848;   // INISetting "rConsoleHistoryTextColor:Menu"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bf0d50();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "rConsoleHistoryTextColor:Menu": registers it with the INISettingCollection.
// src: STRING "rConsoleHistoryTextColor:Menu" (the key of the setting at DAT_143805848)
void InitINISetting_rConsoleHistoryTextColor_Menu()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143805848);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf0d50);
}
}   // namespace f4m_142ac7450

// @f4 0x142ac74b0
namespace f4m_142ac74b0 {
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
extern Setting DAT_143805818;   // INISetting "rConsoleTextColor:Menu"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bf0d90();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "rConsoleTextColor:Menu": registers it with the INISettingCollection.
// src: STRING "rConsoleTextColor:Menu" (the key of the setting at DAT_143805818)
void InitINISetting_rConsoleTextColor_Menu()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143805818);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf0d90);
}
}   // namespace f4m_142ac74b0

// @f4 0x142ac7510
namespace f4m_142ac7510 {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Destroy();
    virtual void Register(IniSetting* setting);
};

extern IniSetting DAT_1438058a8;
extern IniSettingCollection* DAT_145edb528;
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_140024120();
void FUN_142bf0dd0();
void FUN_142936bcc(void (*cleanup)());

void FUN_142ac7510()
{
    int32_t* context = &DAT_146a8c9c0;
    const int32_t previous = DAT_146a8c9c0;
    *context = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(&DAT_1438058a8);
    *context = previous;
    return FUN_142936bcc(FUN_142bf0dd0);
}
}   // namespace f4m_142ac7510

// @f4 0x142ac7570
namespace f4m_142ac7570 {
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
extern Setting DAT_143805890;   // INISetting "sConsoleINI:Menu"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bf0e10();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sConsoleINI:Menu": registers it with the INISettingCollection.
// src: STRING "sConsoleINI:Menu" (the key of the setting at DAT_143805890)
void InitINISetting_sConsoleINI_Menu()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143805890);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf0e10);
}
}   // namespace f4m_142ac7570

// @f4 0x142ac75d0
namespace f4m_142ac75d0 {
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
extern Setting DAT_1438058c0;   // INISetting "sConsoleNetworkPath:Menu"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bf0e50();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sConsoleNetworkPath:Menu": registers it with the INISettingCollection.
// src: STRING "sConsoleNetworkPath:Menu" (the key of the setting at DAT_1438058c0)
void InitINISetting_sConsoleNetworkPath_Menu()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438058c0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bf0e50);
}
}   // namespace f4m_142ac75d0

// @f4 0x142ac7630
namespace f4m_142ac7630 {
extern float DAT_145adb44c;
extern float DAT_145adb4e0;
extern float DAT_145adb4e4;
extern float DAT_145adb4e8;

void FUN_142ac7630()
{
	DAT_145adb4e0 = DAT_145adb44c;
	DAT_145adb4e4 = DAT_145adb44c;
	DAT_145adb4e8 = DAT_145adb44c;
}
}   // namespace f4m_142ac7630

// @f4 0x142ac7660
namespace f4m_142ac7660 {
extern float DAT_1438057f0;
extern float DAT_145adb4d0;
extern float DAT_145adb4d4;
extern float DAT_145adb4d8;

void FUN_142ac7660()
{
	DAT_145adb4d0 = DAT_1438057f0;
	DAT_145adb4d4 = DAT_1438057f0;
	DAT_145adb4d8 = DAT_1438057f0;
}
}   // namespace f4m_142ac7660

// @f4 0x142ac7690
namespace f4m_142ac7690 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf0e90();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac7690() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf0e90);
}
}   // namespace f4m_142ac7690

// @f4 0x142ac76c0
namespace f4m_142ac76c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac76c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac76c0

// @f4 0x142ac76d0
namespace f4m_142ac76d0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac76d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac76d0

// @f4 0x142ac7720
namespace f4m_142ac7720 {
void FUN_142bf0ef0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac7720()
{
    FUN_142936bcc(FUN_142bf0ef0);
}
}   // namespace f4m_142ac7720

// @f4 0x142ac7730
namespace f4m_142ac7730 {
void FUN_142bf0f00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac7730()
{
    FUN_142936bcc(FUN_142bf0f00);
}
}   // namespace f4m_142ac7730

// @f4 0x142ac7740
namespace f4m_142ac7740 {
extern int DAT_145adb544;

void FUN_142ac7740()
{
    DAT_145adb544 = 0;
}
}   // namespace f4m_142ac7740

// @f4 0x142ac7750
namespace f4m_142ac7750 {
extern unsigned char DAT_145adb538[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac7750()
{
	FUN_1414a5bf0(DAT_145adb538, 0);
}
}   // namespace f4m_142ac7750

// @f4 0x142ac7760
namespace f4m_142ac7760 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac7760()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac7760

// @f4 0x142ac77b0
namespace f4m_142ac77b0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_141263490();

uint64_t FUN_142ac77b0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "ConsoleNativeUIMenu", (void*)&FUN_141263490, 0);
}
}   // namespace f4m_142ac77b0

// @f4 0x142ac78e0
namespace f4m_142ac78e0 {
extern float DAT_145adb558;
extern float DAT_142c494e8;
extern float DAT_145adb564;

void FUN_142ac78e0()
{
	DAT_145adb564 = DAT_142c494e8 * DAT_145adb558;
}
}   // namespace f4m_142ac78e0

// @f4 0x142ac7900
namespace f4m_142ac7900 {
extern float DAT_143805c70;
extern float DAT_145adb558;

void FUN_142ac7900()
{
    DAT_145adb558 = DAT_143805c70;
}
}   // namespace f4m_142ac7900

// @f4 0x142ac7920
namespace f4m_142ac7920 {
extern unsigned char DAT_145adb550[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac7920()
{
	FUN_1414a5bf0(DAT_145adb550, 0);
}
}   // namespace f4m_142ac7920

// @f4 0x142ac7930
namespace f4m_142ac7930 {
extern float DAT_143805ca4;
extern float DAT_145adb56c;

float FUN_142ac7930()
{
    DAT_145adb56c = 1.0f / DAT_143805ca4;
    return 1.0f / DAT_143805ca4;
}
}   // namespace f4m_142ac7930

// @f4 0x142ac7950
namespace f4m_142ac7950 {
extern float DAT_145adb564;
extern float DAT_145adb568;

void FUN_142ac7950()
{
    DAT_145adb568 = DAT_145adb564;
}
}   // namespace f4m_142ac7950

// @f4 0x142ac7970
namespace f4m_142ac7970 {
extern float DAT_145adb564;
extern float DAT_145adb570;

void FUN_142ac7970()
{
    DAT_145adb570 = DAT_145adb564;
}
}   // namespace f4m_142ac7970

// @f4 0x142ac7a00
namespace f4m_142ac7a00 {
extern float DAT_145adb558;
extern float DAT_145adb55c;

void FUN_142ac7a00()
{
    DAT_145adb55c = DAT_145adb558;
}
}   // namespace f4m_142ac7a00

// @f4 0x142ac7a20
namespace f4m_142ac7a20 {
extern float DAT_145adb558;
extern float DAT_145adb560;

void FUN_142ac7a20()
{
    DAT_145adb560 = DAT_145adb558;
}
}   // namespace f4m_142ac7a20

// @f4 0x142ac7a40
namespace f4m_142ac7a40 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_141269b10();

uint64_t FUN_142ac7a40()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "ContainerMenu", (void*)&FUN_141269b10, 0);
}
}   // namespace f4m_142ac7a40

// @f4 0x142ac7a80
namespace f4m_142ac7a80 {
class BSFixedString;

extern BSFixedString DAT_145adb578;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf1010();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac7a80()
{
    FUN_141b41d40(&DAT_145adb578, "Switch Left");
    FUN_142936bcc(FUN_142bf1010);
}
}   // namespace f4m_142ac7a80

// @f4 0x142ac7ab0
namespace f4m_142ac7ab0 {
class BSFixedString;

extern BSFixedString DAT_145adb580;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf1020();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac7ab0()
{
    FUN_141b41d40(&DAT_145adb580, "Switch Right");
    FUN_142936bcc(FUN_142bf1020);
}
}   // namespace f4m_142ac7ab0

// @f4 0x142ac7ae0
namespace f4m_142ac7ae0 {
class BSFixedString;

extern BSFixedString DAT_145adb588;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf1030();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac7ae0()
{
    FUN_141b41d40(&DAT_145adb588, "Take All");
    FUN_142936bcc(FUN_142bf1030);
}
}   // namespace f4m_142ac7ae0

// @f4 0x142ac7b70
namespace f4m_142ac7b70 {
extern float DAT_145adb56c;
extern float DAT_145adb5a0;
extern float DAT_145adb5a4;
extern float DAT_145adb5a8;

void FUN_142ac7b70()
{
	DAT_145adb5a0 = DAT_145adb56c;
	DAT_145adb5a4 = DAT_145adb56c;
	DAT_145adb5a8 = DAT_145adb56c;
}
}   // namespace f4m_142ac7b70

// @f4 0x142ac7ba0
namespace f4m_142ac7ba0 {
extern float DAT_143805ca4;
extern float DAT_145adb590;
extern float DAT_145adb594;
extern float DAT_145adb598;

void FUN_142ac7ba0()
{
	DAT_145adb590 = DAT_143805ca4;
	DAT_145adb594 = DAT_143805ca4;
	DAT_145adb598 = DAT_143805ca4;
}
}   // namespace f4m_142ac7ba0

// @f4 0x142ac7bd0
namespace f4m_142ac7bd0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf1080();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac7bd0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf1080);
}
}   // namespace f4m_142ac7bd0

// @f4 0x142ac7c00
namespace f4m_142ac7c00 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac7c00()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac7c00

// @f4 0x142ac7c10
namespace f4m_142ac7c10 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac7c10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac7c10

// @f4 0x142ac7c60
namespace f4m_142ac7c60 {
void FUN_142bf10e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac7c60()
{
    FUN_142936bcc(FUN_142bf10e0);
}
}   // namespace f4m_142ac7c60

// @f4 0x142ac7c70
namespace f4m_142ac7c70 {
void FUN_142bf10f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac7c70()
{
    FUN_142936bcc(FUN_142bf10f0);
}
}   // namespace f4m_142ac7c70

// @f4 0x142ac7c80
namespace f4m_142ac7c80 {
extern unsigned char DAT_145adb5b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac7c80()
{
	FUN_1414a5bf0(DAT_145adb5b0, 0);
}
}   // namespace f4m_142ac7c80

// @f4 0x142ac7c90
namespace f4m_142ac7c90 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_14126aa90();

uint64_t FUN_142ac7c90()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "CreditsMenu", (void*)&FUN_14126aa90, 0);
}
}   // namespace f4m_142ac7c90

// @f4 0x142ac7d80
namespace f4m_142ac7d80 {
struct MenuRegistry;
struct MenuRegistryStorage;
struct CursorMenu;

extern MenuRegistry* DAT_1458d0898;
extern MenuRegistryStorage DAT_145a66dd0;

MenuRegistry* FUN_1420419c0(MenuRegistryStorage* storage);
CursorMenu* FUN_14126aff0();
void FUN_142043cf0(MenuRegistry* registry, const char* name, CursorMenu* (*create)(), void* context);

void FUN_142ac7d80()
{
    MenuRegistry* registry = DAT_1458d0898;
    if (!registry)
        DAT_1458d0898 = registry = FUN_1420419c0(&DAT_145a66dd0);

    FUN_142043cf0(registry, "CursorMenu", FUN_14126aff0, 0);
}
}   // namespace f4m_142ac7d80

// @f4 0x142ac7e80
namespace f4m_142ac7e80 {
extern float DAT_145adb5c8;
extern float DAT_142c494e8;
extern float DAT_145adb5d4;

void FUN_142ac7e80()
{
	DAT_145adb5d4 = DAT_142c494e8 * DAT_145adb5c8;
}
}   // namespace f4m_142ac7e80

// @f4 0x142ac7ea0
namespace f4m_142ac7ea0 {
extern float DAT_143805ee0;
extern float DAT_145adb5c8;

void FUN_142ac7ea0()
{
    DAT_145adb5c8 = DAT_143805ee0;
}
}   // namespace f4m_142ac7ea0

// @f4 0x142ac7ec0
namespace f4m_142ac7ec0 {
extern unsigned char DAT_145adb5c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac7ec0()
{
	FUN_1414a5bf0(DAT_145adb5c0, 0);
}
}   // namespace f4m_142ac7ec0

// @f4 0x142ac7f30
namespace f4m_142ac7f30 {
extern float DAT_143805f14;
extern float DAT_145adb5dc;

float FUN_142ac7f30()
{
    DAT_145adb5dc = 1.0f / DAT_143805f14;
    return 1.0f / DAT_143805f14;
}
}   // namespace f4m_142ac7f30

// src/f4staging/f4blk_142a80000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142a8c1a0
namespace f4m_142a8c1a0 {
extern unsigned char DAT_145a68df0[];
extern unsigned char DAT_142bd0e20[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_142a8c1a0()
{
    InitializeCriticalSection(&DAT_145a68df0);
    FUN_142936bcc((void (*)())&DAT_142bd0e20);
}
}   // namespace f4m_142a8c1a0

// @f4 0x142a8c1d0
namespace f4m_142a8c1d0 {
class BSFixedString;

extern BSFixedString DAT_145a68d88;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd0e30();

// src: The initializer's string literal supplies the name.
void InitializeTerminalRunResultsFixedString()
{
    FUN_141b41d40(&DAT_145a68d88, "TerminalRunResults");
    FUN_142936bcc(FUN_142bd0e30);
}
}   // namespace f4m_142a8c1d0

// @f4 0x142a8c200
namespace f4m_142a8c200 {
extern unsigned char DAT_145a68e80[];
extern unsigned char DAT_145a68e90[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd0e40();

void FUN_142a8c200()
{
    FUN_141b10fd0(DAT_145a68e80);
    FUN_141b10d00(DAT_145a68e90);
    FUN_142936bcc(FUN_142bd0e40);
}
}   // namespace f4m_142a8c200

// @f4 0x142a8c230
namespace f4m_142a8c230 {
extern float DAT_145a68d68;
extern float DAT_145a68d74;

// Derives one global setting from another at startup.
void FUN_142a8c230()
{
    DAT_145a68d74 = DAT_145a68d68 * 15.0f;
}
}   // namespace f4m_142a8c230

// @f4 0x142a8c250
namespace f4m_142a8c250 {
extern float DAT_143782944;
extern float DAT_145a68d68;

void FUN_142a8c250()
{
    DAT_145a68d68 = DAT_143782944;
}
}   // namespace f4m_142a8c250

// @f4 0x142a8c270
namespace f4m_142a8c270 {
extern unsigned char DAT_145a68d60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8c270()
{
	FUN_1414a5bf0(DAT_145a68d60, 0);
}
}   // namespace f4m_142a8c270

// @f4 0x142a8c280
namespace f4m_142a8c280 {
extern unsigned char DAT_145a68e98[];
extern unsigned char DAT_145a68ea8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd0f10();

void FUN_142a8c280()
{
    FUN_141b10fd0(DAT_145a68e98);
    FUN_141b10d00(DAT_145a68ea8);
    FUN_142936bcc(FUN_142bd0f10);
}
}   // namespace f4m_142a8c280

// @f4 0x142a8c2b0
namespace f4m_142a8c2b0 {
extern unsigned char DAT_145a68eb0[];
extern unsigned char DAT_145a68ec0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd0f80();

void FUN_142a8c2b0()
{
    FUN_141b10fd0(DAT_145a68eb0);
    FUN_141b10d00(DAT_145a68ec0);
    FUN_142936bcc(FUN_142bd0f80);
}
}   // namespace f4m_142a8c2b0

// @f4 0x142a8c2e0
namespace f4m_142a8c2e0 {
void FUN_142936bcc(void (*)());
void FUN_142bd0fe0();

void FUN_142a8c2e0()
{
    FUN_142936bcc(FUN_142bd0fe0);
}
}   // namespace f4m_142a8c2e0

// @f4 0x142a8c2f0
namespace f4m_142a8c2f0 {
const char* FUN_141b41fe0(void* name);
void FUN_140434400(void* factory);
int FUN_142936bcc(void (*handler)());
void FUN_142bd1030();

extern char DAT_145a68d88;
extern void* DAT_145a68d90;
extern char DAT_145a68d98[0x50];
extern void* DAT_145a68de8;
extern void* DAT_142d26d30[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void FUN_142a8c2f0()
{
    const char* name = FUN_141b41fe0(&DAT_145a68d88);
    DAT_145a68d90 = DAT_142d26d30;
    DAT_145a68de8 = 0;
    strncpy_s(DAT_145a68d98, 0x50, name, 0x4f);
    FUN_140434400(&DAT_145a68d90);
    FUN_142936bcc(FUN_142bd1030);
}
}   // namespace f4m_142a8c2f0

// @f4 0x142a8c350
namespace f4m_142a8c350 {
extern unsigned char DAT_145a68ec8[];
extern unsigned char DAT_145a68ed8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd1060();

void FUN_142a8c350()
{
    FUN_141b10fd0(DAT_145a68ec8);
    FUN_141b10d00(DAT_145a68ed8);
    FUN_142936bcc(FUN_142bd1060);
}
}   // namespace f4m_142a8c350

// @f4 0x142a8c380
namespace f4m_142a8c380 {
extern float DAT_143782978;
extern float DAT_145a68d7c;

// Derives one global setting from another at startup.
void FUN_142a8c380()
{
    DAT_145a68d7c = 1.0f / DAT_143782978;
}
}   // namespace f4m_142a8c380

// @f4 0x142a8c3a0
namespace f4m_142a8c3a0 {
extern float DAT_145a68d74;
extern float DAT_145a68d78;

void FUN_142a8c3a0()
{
    DAT_145a68d78 = DAT_145a68d74;
}
}   // namespace f4m_142a8c3a0

// @f4 0x142a8c3c0
namespace f4m_142a8c3c0 {
extern float DAT_145a68d74;
extern float DAT_145a68d80;

void FUN_142a8c3c0()
{
    DAT_145a68d80 = DAT_145a68d74;
}
}   // namespace f4m_142a8c3c0

// @f4 0x142a8c3e0
namespace f4m_142a8c3e0 {
extern float DAT_145a68d68;
extern float DAT_145a68d6c;

void FUN_142a8c3e0()
{
    DAT_145a68d6c = DAT_145a68d68;
}
}   // namespace f4m_142a8c3e0

// @f4 0x142a8c400
namespace f4m_142a8c400 {
extern float DAT_145a68d68;
extern float DAT_145a68d70;

void FUN_142a8c400()
{
    DAT_145a68d70 = DAT_145a68d68;
}
}   // namespace f4m_142a8c400

// @f4 0x142a8c420
namespace f4m_142a8c420 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_140bd2660();

uint64_t FUN_142a8c420()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "TerminalMenuButtons", (void*)&FUN_140bd2660, 0);
}
}   // namespace f4m_142a8c420

// @f4 0x142a8c460
namespace f4m_142a8c460 {
struct UI142a8c460;
// The UI singleton, its storage and creator.
extern UI142a8c460* DAT_1458d0898;
extern char DAT_145a66dd0[];
UI142a8c460* FUN_1420419c0(void* storage);
// UI::RegisterMenu(name, create function, optional callback).
void FUN_142043cf0(UI142a8c460* ui, const char* menuName, void* (*create)(void*), void* callback);
// TerminalMenu's create function.
void* FUN_140bd25e0(void* message);

// src: string "TerminalMenu" - static initializer: register the menu with the UI.
void FUN_142a8c460()
{
    UI142a8c460* ui = DAT_1458d0898;
    if (ui == NULL)
    {
        ui = FUN_1420419c0(DAT_145a66dd0);
        DAT_1458d0898 = ui;
    }
    FUN_142043cf0(ui, "TerminalMenu", FUN_140bd25e0, NULL);
}
}   // namespace f4m_142a8c460

// @f4 0x142a8c4a0
namespace f4m_142a8c4a0 {
struct GlobalObject;
extern GlobalObject DAT_145a68e18;
void FUN_140306f10(GlobalObject* object);
void FUN_142bd10c0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a8c4a0()
{
    FUN_140306f10(&DAT_145a68e18);
    return FUN_142936bcc(FUN_142bd10c0);
}
}   // namespace f4m_142a8c4a0

// @f4 0x142a8c4c0
namespace f4m_142a8c4c0 {
void FUN_142936bcc(void (*)());
void FUN_142bd10d0();

void FUN_142a8c4c0()
{
    FUN_142936bcc(FUN_142bd10d0);
}
}   // namespace f4m_142a8c4c0

// @f4 0x142a8c4d0
namespace f4m_142a8c4d0 {
void FUN_142936bcc(void (*)());
void FUN_142bd10f0();

void FUN_142a8c4d0()
{
    FUN_142936bcc(FUN_142bd10f0);
}
}   // namespace f4m_142a8c4d0

// @f4 0x142a8c4e0
namespace f4m_142a8c4e0 {
class BSFixedString;

extern BSFixedString DAT_145a68e50;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd1120();

// src: The initializer's string literal supplies the name.
void InitializeBackLevelFixedString()
{
    FUN_141b41d40(&DAT_145a68e50, "BackLevel");
    FUN_142936bcc(FUN_142bd1120);
}
}   // namespace f4m_142a8c4e0

// @f4 0x142a8c510
namespace f4m_142a8c510 {
void FUN_142936bcc(void (*)());
void FUN_142bd1130();

void FUN_142a8c510()
{
    FUN_142936bcc(FUN_142bd1130);
}
}   // namespace f4m_142a8c510

// @f4 0x142a8c520
namespace f4m_142a8c520 {
class BSFixedString;

extern BSFixedString DAT_145a68e58;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd1190();

// src: The initializer's string literal supplies the name.
void InitializeHolotapeActivateFixedString()
{
    FUN_141b41d40(&DAT_145a68e58, "HolotapeActivate");
    FUN_142936bcc(FUN_142bd1190);
}
}   // namespace f4m_142a8c520

// @f4 0x142a8c550
namespace f4m_142a8c550 {
extern float DAT_145a68d7c;
extern float DAT_145a68f00;
extern float DAT_145a68f04;
extern float DAT_145a68f08;

// Fills three global settings from one at startup.
void FUN_142a8c550()
{
    DAT_145a68f00 = DAT_145a68d7c;
    DAT_145a68f04 = DAT_145a68d7c;
    DAT_145a68f08 = DAT_145a68d7c;
}
}   // namespace f4m_142a8c550

// @f4 0x142a8c580
namespace f4m_142a8c580 {
extern float DAT_143782978;
extern float DAT_145a68ef0;
extern float DAT_145a68ef4;
extern float DAT_145a68ef8;

// Fills three global settings from one at startup.
void FUN_142a8c580()
{
    DAT_145a68ef0 = DAT_143782978;
    DAT_145a68ef4 = DAT_143782978;
    DAT_145a68ef8 = DAT_143782978;
}
}   // namespace f4m_142a8c580

// @f4 0x142a8c5b0
namespace f4m_142a8c5b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd11c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8c5b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd11c0);
}
}   // namespace f4m_142a8c5b0

// @f4 0x142a8c5e0
namespace f4m_142a8c5e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8c5e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8c5e0

// @f4 0x142a8c5f0
namespace f4m_142a8c5f0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8c5f0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8c5f0

// @f4 0x142a8c640
namespace f4m_142a8c640 {
void FUN_142936bcc(void (*)());
void FUN_142bd1220();

void FUN_142a8c640()
{
    FUN_142936bcc(FUN_142bd1220);
}
}   // namespace f4m_142a8c640

// @f4 0x142a8c650
namespace f4m_142a8c650 {
void FUN_142936bcc(void (*)());
void FUN_142bd1230();

void FUN_142a8c650()
{
    FUN_142936bcc(FUN_142bd1230);
}
}   // namespace f4m_142a8c650

// @f4 0x142a8c660
namespace f4m_142a8c660 {
void FUN_142936bcc(void (*)());
void FUN_142bd1240();

void FUN_142a8c660()
{
    FUN_142936bcc(FUN_142bd1240);
}
}   // namespace f4m_142a8c660

// @f4 0x142a8c670
namespace f4m_142a8c670 {
void FUN_142936bcc(void (*)());
void FUN_142bd1250();

void FUN_142a8c670()
{
    FUN_142936bcc(FUN_142bd1250);
}
}   // namespace f4m_142a8c670

// @f4 0x142a8c680
namespace f4m_142a8c680 {
void FUN_142936bcc(void (*)());
void FUN_142bd1260();

void FUN_142a8c680()
{
    FUN_142936bcc(FUN_142bd1260);
}
}   // namespace f4m_142a8c680

// @f4 0x142a8c690
namespace f4m_142a8c690 {
void FUN_142936bcc(void (*)());
void FUN_142bd1270();

void FUN_142a8c690()
{
    FUN_142936bcc(FUN_142bd1270);
}
}   // namespace f4m_142a8c690

// @f4 0x142a8c6a0
namespace f4m_142a8c6a0 {
void FUN_142936bcc(void (*)());
void FUN_142bd1280();

void FUN_142a8c6a0()
{
    FUN_142936bcc(FUN_142bd1280);
}
}   // namespace f4m_142a8c6a0

// @f4 0x142a8c6b0
namespace f4m_142a8c6b0 {
void FUN_142936bcc(void (*)());
void FUN_142bd1290();

void FUN_142a8c6b0()
{
    FUN_142936bcc(FUN_142bd1290);
}
}   // namespace f4m_142a8c6b0

// @f4 0x142a8c6c0
namespace f4m_142a8c6c0 {
void FUN_142936bcc(void (*)());
void FUN_142bd12b0();

void FUN_142a8c6c0()
{
    FUN_142936bcc(FUN_142bd12b0);
}
}   // namespace f4m_142a8c6c0

// @f4 0x142a8c6d0
namespace f4m_142a8c6d0 {
extern float DAT_145a68f90;
extern float DAT_145a68f8c;

// Derives one global setting from another at startup.
void FUN_142a8c6d0()
{
    DAT_145a68f8c = DAT_145a68f90 * 15.0f;
}
}   // namespace f4m_142a8c6d0

// @f4 0x142a8c6f0
namespace f4m_142a8c6f0 {
extern float DAT_143782c20;
extern float DAT_145a68f90;

void FUN_142a8c6f0()
{
    DAT_145a68f90 = DAT_143782c20;
}
}   // namespace f4m_142a8c6f0

// @f4 0x142a8c710
namespace f4m_142a8c710 {
extern unsigned char DAT_145a68f80[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8c710()
{
	FUN_1414a5bf0(DAT_145a68f80, 0);
}
}   // namespace f4m_142a8c710

// @f4 0x142a8c720
namespace f4m_142a8c720 {
extern unsigned char DAT_145a68fa8[];
extern unsigned char DAT_145a68fb8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd1320();

void FUN_142a8c720()
{
    FUN_141b10fd0(DAT_145a68fa8);
    FUN_141b10d00(DAT_145a68fb8);
    FUN_142936bcc(FUN_142bd1320);
}
}   // namespace f4m_142a8c720

// @f4 0x142a8c750
namespace f4m_142a8c750 {
extern unsigned char DAT_143782c10[];
extern void* DAT_1458d0898;
extern unsigned char DAT_145a66dd0[];

void FUN_140bd4530();
void FUN_140be6330();
void* FUN_1420419c0(void*);
void FUN_142043cf0(void*, void*, void (*)(), void (*)());

void FUN_142a8c750()
{
    if (DAT_1458d0898 == 0) {
        DAT_1458d0898 = FUN_1420419c0(DAT_145a66dd0);
    }
    FUN_142043cf0(DAT_1458d0898, DAT_143782c10, FUN_140be6330, FUN_140bd4530);
}
}   // namespace f4m_142a8c750

// @f4 0x142a8c7a0
namespace f4m_142a8c7a0 {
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
extern Setting DAT_143782da0;   // INISetting "bVATSMovementEvents:VATS"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bd1400();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bVATSMovementEvents:VATS": registers it with the INISettingCollection.
// src: STRING "bVATSMovementEvents:VATS" (the key of the setting at DAT_143782da0)
void InitINISetting_bVATSMovementEvents_VATS()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143782da0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bd1400);
}
}   // namespace f4m_142a8c7a0

// @f4 0x142a8c800
namespace f4m_142a8c800 {
extern float DAT_143782c28;
extern float DAT_145a68f88;

// Derives one global setting from another at startup.
void FUN_142a8c800()
{
    DAT_145a68f88 = 1.0f / DAT_143782c28;
}
}   // namespace f4m_142a8c800

// @f4 0x142a8c820
namespace f4m_142a8c820 {
extern float DAT_145a68f8c;
extern float DAT_145a68fa0;

void FUN_142a8c820()
{
    DAT_145a68fa0 = DAT_145a68f8c;
}
}   // namespace f4m_142a8c820

// @f4 0x142a8c840
namespace f4m_142a8c840 {
extern float DAT_145a68f8c;
extern float DAT_145a68f94;

void FUN_142a8c840()
{
    DAT_145a68f94 = DAT_145a68f8c;
}
}   // namespace f4m_142a8c840

// @f4 0x142a8c860
namespace f4m_142a8c860 {
extern float DAT_145a68f90;
extern float DAT_145a68f98;

void FUN_142a8c860()
{
    DAT_145a68f98 = DAT_145a68f90;
}
}   // namespace f4m_142a8c860

// @f4 0x142a8c880
namespace f4m_142a8c880 {
extern float DAT_145a68f90;
extern float DAT_145a68f9c;

void FUN_142a8c880()
{
    DAT_145a68f9c = DAT_145a68f90;
}
}   // namespace f4m_142a8c880

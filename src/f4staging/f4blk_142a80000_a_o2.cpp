// src/f4staging/f4blk_142a80000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a8a000
namespace f4m_142a8a000 {
extern float DAT_145a686d8;
extern float DAT_145a686e0;

void FUN_142a8a000()
{
    DAT_145a686e0 = DAT_145a686d8;
}
}   // namespace f4m_142a8a000

// @f4 0x142a8a020
namespace f4m_142a8a020 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_140ba7f10();

uint64_t FUN_142a8a020()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "PowerArmorModMenu", (void*)&FUN_140ba7f10, 0);
}
}   // namespace f4m_142a8a020

// @f4 0x142a8a060
namespace f4m_142a8a060 {
extern float DAT_145a686ec;
extern float DAT_145a68710;
extern float DAT_145a68714;
extern float DAT_145a68718;

// Fills three global settings from one at startup.
void FUN_142a8a060()
{
    DAT_145a68710 = DAT_145a686ec;
    DAT_145a68714 = DAT_145a686ec;
    DAT_145a68718 = DAT_145a686ec;
}
}   // namespace f4m_142a8a060

// @f4 0x142a8a090
namespace f4m_142a8a090 {
extern float DAT_143781f04;
extern float DAT_145a68700;
extern float DAT_145a68704;
extern float DAT_145a68708;

// Fills three global settings from one at startup.
void FUN_142a8a090()
{
    DAT_145a68700 = DAT_143781f04;
    DAT_145a68704 = DAT_143781f04;
    DAT_145a68708 = DAT_143781f04;
}
}   // namespace f4m_142a8a090

// @f4 0x142a8a0c0
namespace f4m_142a8a0c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcfbc0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8a0c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcfbc0);
}
}   // namespace f4m_142a8a0c0

// @f4 0x142a8a0f0
namespace f4m_142a8a0f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8a0f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8a0f0

// @f4 0x142a8a100
namespace f4m_142a8a100 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8a100()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8a100

// @f4 0x142a8a150
namespace f4m_142a8a150 {
void FUN_142936bcc(void (*)());
void FUN_142bcfc20();

void FUN_142a8a150()
{
    FUN_142936bcc(FUN_142bcfc20);
}
}   // namespace f4m_142a8a150

// @f4 0x142a8a160
namespace f4m_142a8a160 {
void FUN_142936bcc(void (*)());
void FUN_142bcfc30();

void FUN_142a8a160()
{
    FUN_142936bcc(FUN_142bcfc30);
}
}   // namespace f4m_142a8a160

// @f4 0x142a8a170
namespace f4m_142a8a170 {
extern unsigned char DAT_145a68720[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8a170()
{
	FUN_1414a5bf0(DAT_145a68720, 0);
}
}   // namespace f4m_142a8a170

// @f4 0x142a8a260
namespace f4m_142a8a260 {
struct Menu;
struct MenuContext;
struct MenuRegistry;
struct MenuRegistryStorage;

typedef Menu* (*MenuCreator)(const MenuContext&);
typedef void (*MenuInitializer)(Menu&);

extern MenuRegistry* DAT_1458d0898;
extern MenuRegistryStorage DAT_145a66dd0;
MenuRegistry* FUN_1420419c0(MenuRegistryStorage* storage);
void FUN_142043cf0(MenuRegistry* registry, const char* name, MenuCreator create, MenuInitializer initialize);
Menu* FUN_140ba9db0(const MenuContext& context);

void FUN_142a8a260()
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);

    return FUN_142043cf0(DAT_1458d0898, "PromptMenu", FUN_140ba9db0, 0);
}
}   // namespace f4m_142a8a260

// @f4 0x142a8a390
namespace f4m_142a8a390 {
extern float DAT_145a68758;
extern float DAT_145a68764;

// Derives one global setting from another at startup.
void FUN_142a8a390()
{
    DAT_145a68764 = DAT_145a68758 * 15.0f;
}
}   // namespace f4m_142a8a390

// @f4 0x142a8a3b0
namespace f4m_142a8a3b0 {
extern float DAT_143782048;
extern float DAT_145a68758;

void FUN_142a8a3b0()
{
    DAT_145a68758 = DAT_143782048;
}
}   // namespace f4m_142a8a3b0

// @f4 0x142a8a3d0
namespace f4m_142a8a3d0 {
extern unsigned char DAT_145a68750[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8a3d0()
{
	FUN_1414a5bf0(DAT_145a68750, 0);
}
}   // namespace f4m_142a8a3d0

// @f4 0x142a8a3e0
namespace f4m_142a8a3e0 {
void FUN_142936bcc(void (*)());
void FUN_142bcfde0();

void FUN_142a8a3e0()
{
    FUN_142936bcc(FUN_142bcfde0);
}
}   // namespace f4m_142a8a3e0

// @f4 0x142a8a3f0
namespace f4m_142a8a3f0 {
extern unsigned char DAT_145a68778[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bcfdf0();

void FUN_142a8a3f0()
{
    FUN_1402d1b70(DAT_145a68778, "RobotRenamed_AV", 0x62, "Actor value to indicate a renamed robot.");
    FUN_142936bcc(FUN_142bcfdf0);
}
}   // namespace f4m_142a8a3f0

// @f4 0x142a8a430
namespace f4m_142a8a430 {
extern float DAT_14378207c;
extern float DAT_145a6876c;

// Derives one global setting from another at startup.
void FUN_142a8a430()
{
    DAT_145a6876c = 1.0f / DAT_14378207c;
}
}   // namespace f4m_142a8a430

// @f4 0x142a8a450
namespace f4m_142a8a450 {
extern float DAT_145a68764;
extern float DAT_145a68768;

void FUN_142a8a450()
{
    DAT_145a68768 = DAT_145a68764;
}
}   // namespace f4m_142a8a450

// @f4 0x142a8a470
namespace f4m_142a8a470 {
extern float DAT_145a68764;
extern float DAT_145a68770;

void FUN_142a8a470()
{
    DAT_145a68770 = DAT_145a68764;
}
}   // namespace f4m_142a8a470

// @f4 0x142a8a490
namespace f4m_142a8a490 {
extern float DAT_145a68758;
extern float DAT_145a6875c;

void FUN_142a8a490()
{
    DAT_145a6875c = DAT_145a68758;
}
}   // namespace f4m_142a8a490

// @f4 0x142a8a4b0
namespace f4m_142a8a4b0 {
extern float DAT_145a68758;
extern float DAT_145a68760;

void FUN_142a8a4b0()
{
    DAT_145a68760 = DAT_145a68758;
}
}   // namespace f4m_142a8a4b0

// @f4 0x142a8a4d0
namespace f4m_142a8a4d0 {
// Registers the "RobotModMenu" menu and its creation function with the UI, creating the UI singleton first if needed.
// src: reasoned name unknown; kept as the placeholder (string "RobotModMenu").

struct UI142a8a4d0;

extern UI142a8a4d0* DAT_1458d0898;   // the UI singleton
extern uint8_t DAT_145a66dd0[];      // its storage

UI142a8a4d0* FUN_1420419c0(void* storage);
void* FUN_140bb5780();               // creates the menu
void FUN_142043cf0(UI142a8a4d0* ui, const char* name, void* (*create)(), void* unknown);

void FUN_142a8a4d0()
{
    UI142a8a4d0* ui = DAT_1458d0898;
    if (!ui) {
        ui = FUN_1420419c0(DAT_145a66dd0);
        DAT_1458d0898 = ui;
    }
    FUN_142043cf0(ui, "RobotModMenu", FUN_140bb5780, 0);
}
}   // namespace f4m_142a8a4d0

// @f4 0x142a8a510
namespace f4m_142a8a510 {
extern float DAT_145a6876c;
extern float DAT_145a687c0;
extern float DAT_145a687c4;
extern float DAT_145a687c8;

// Fills three global settings from one at startup.
void FUN_142a8a510()
{
    DAT_145a687c0 = DAT_145a6876c;
    DAT_145a687c4 = DAT_145a6876c;
    DAT_145a687c8 = DAT_145a6876c;
}
}   // namespace f4m_142a8a510

// @f4 0x142a8a540
namespace f4m_142a8a540 {
extern float DAT_14378207c;
extern float DAT_145a687b0;
extern float DAT_145a687b4;
extern float DAT_145a687b8;

// Fills three global settings from one at startup.
void FUN_142a8a540()
{
    DAT_145a687b0 = DAT_14378207c;
    DAT_145a687b4 = DAT_14378207c;
    DAT_145a687b8 = DAT_14378207c;
}
}   // namespace f4m_142a8a540

// @f4 0x142a8a570
namespace f4m_142a8a570 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcfe10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8a570() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcfe10);
}
}   // namespace f4m_142a8a570

// @f4 0x142a8a5a0
namespace f4m_142a8a5a0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8a5a0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8a5a0

// @f4 0x142a8a5b0
namespace f4m_142a8a5b0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8a5b0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8a5b0

// @f4 0x142a8a600
namespace f4m_142a8a600 {
void FUN_142936bcc(void (*)());
void FUN_142bcfe70();

void FUN_142a8a600()
{
    FUN_142936bcc(FUN_142bcfe70);
}
}   // namespace f4m_142a8a600

// @f4 0x142a8a610
namespace f4m_142a8a610 {
void FUN_142936bcc(void (*)());
void FUN_142bcfe80();

void FUN_142a8a610()
{
    FUN_142936bcc(FUN_142bcfe80);
}
}   // namespace f4m_142a8a610

// @f4 0x142a8a620
namespace f4m_142a8a620 {
void FUN_142936bcc(void (*)());
void FUN_142bcfe90();

void FUN_142a8a620()
{
    FUN_142936bcc(FUN_142bcfe90);
}
}   // namespace f4m_142a8a620

// @f4 0x142a8a630
namespace f4m_142a8a630 {
extern float DAT_145a687e8;
extern float DAT_145a687f4;

// Derives one global setting from another at startup.
void FUN_142a8a630()
{
    DAT_145a687f4 = DAT_145a687e8 * 15.0f;
}
}   // namespace f4m_142a8a630

// @f4 0x142a8a650
namespace f4m_142a8a650 {
extern float DAT_1437821d4;
extern float DAT_145a687e8;

void FUN_142a8a650()
{
    DAT_145a687e8 = DAT_1437821d4;
}
}   // namespace f4m_142a8a650

// @f4 0x142a8a670
namespace f4m_142a8a670 {
extern unsigned char DAT_145a687e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8a670()
{
	FUN_1414a5bf0(DAT_145a687e0, 0);
}
}   // namespace f4m_142a8a670

// @f4 0x142a8a680
namespace f4m_142a8a680 {
extern float DAT_143782208;
extern float DAT_145a687fc;

// Derives one global setting from another at startup.
void FUN_142a8a680()
{
    DAT_145a687fc = 1.0f / DAT_143782208;
}
}   // namespace f4m_142a8a680

// @f4 0x142a8a6a0
namespace f4m_142a8a6a0 {
extern float DAT_145a687f4;
extern float DAT_145a687f8;

void FUN_142a8a6a0()
{
    DAT_145a687f8 = DAT_145a687f4;
}
}   // namespace f4m_142a8a6a0

// @f4 0x142a8a6c0
namespace f4m_142a8a6c0 {
extern float DAT_145a687e8;
extern float DAT_145a687ec;

void FUN_142a8a6c0()
{
    DAT_145a687ec = DAT_145a687e8;
}
}   // namespace f4m_142a8a6c0

// @f4 0x142a8a6e0
namespace f4m_142a8a6e0 {
extern float DAT_145a687e8;
extern float DAT_145a687f0;

void FUN_142a8a6e0()
{
    DAT_145a687f0 = DAT_145a687e8;
}
}   // namespace f4m_142a8a6e0

// @f4 0x142a8a700
namespace f4m_142a8a700 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_140bb80b0();

uint64_t FUN_142a8a700()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "ScopeMenu", (void*)&FUN_140bb80b0, 0);
}
}   // namespace f4m_142a8a700

// @f4 0x142a8a740
namespace f4m_142a8a740 {
extern float DAT_145a687fc;
extern float DAT_145a68820;
extern float DAT_145a68824;
extern float DAT_145a68828;

// Fills three global settings from one at startup.
void FUN_142a8a740()
{
    DAT_145a68820 = DAT_145a687fc;
    DAT_145a68824 = DAT_145a687fc;
    DAT_145a68828 = DAT_145a687fc;
}
}   // namespace f4m_142a8a740

// @f4 0x142a8a770
namespace f4m_142a8a770 {
extern float DAT_143782208;
extern float DAT_145a68810;
extern float DAT_145a68814;
extern float DAT_145a68818;

// Fills three global settings from one at startup.
void FUN_142a8a770()
{
    DAT_145a68810 = DAT_143782208;
    DAT_145a68814 = DAT_143782208;
    DAT_145a68818 = DAT_143782208;
}
}   // namespace f4m_142a8a770

// @f4 0x142a8a7a0
namespace f4m_142a8a7a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcfeb0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8a7a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcfeb0);
}
}   // namespace f4m_142a8a7a0

// @f4 0x142a8a7d0
namespace f4m_142a8a7d0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8a7d0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8a7d0

// @f4 0x142a8a7e0
namespace f4m_142a8a7e0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8a7e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8a7e0

// @f4 0x142a8a830
namespace f4m_142a8a830 {
void FUN_142936bcc(void (*)());
void FUN_142bcff10();

void FUN_142a8a830()
{
    FUN_142936bcc(FUN_142bcff10);
}
}   // namespace f4m_142a8a830

// @f4 0x142a8a840
namespace f4m_142a8a840 {
void FUN_142936bcc(void (*)());
void FUN_142bcff20();

void FUN_142a8a840()
{
    FUN_142936bcc(FUN_142bcff20);
}
}   // namespace f4m_142a8a840

// @f4 0x142a8a850
namespace f4m_142a8a850 {
void FUN_142936bcc(void (*)());
void FUN_142bcff30();

void FUN_142a8a850()
{
    FUN_142936bcc(FUN_142bcff30);
}
}   // namespace f4m_142a8a850

// @f4 0x142a8a860
namespace f4m_142a8a860 {
extern float DAT_145a68a48;
extern float DAT_145a68a54;

// Derives one global setting from another at startup.
void FUN_142a8a860()
{
    DAT_145a68a54 = DAT_145a68a48 * 15.0f;
}
}   // namespace f4m_142a8a860

// @f4 0x142a8a880
namespace f4m_142a8a880 {
extern float DAT_14378228c;
extern float DAT_145a68a48;

void FUN_142a8a880()
{
    DAT_145a68a48 = DAT_14378228c;
}
}   // namespace f4m_142a8a880

// @f4 0x142a8a8a0
namespace f4m_142a8a8a0 {
extern unsigned char DAT_145a68a40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8a8a0()
{
	FUN_1414a5bf0(DAT_145a68a40, 0);
}
}   // namespace f4m_142a8a8a0

// @f4 0x142a8a8b0
namespace f4m_142a8a8b0 {
extern float DAT_1437822c0;
extern float DAT_145a68a5c;

// Derives one global setting from another at startup.
void FUN_142a8a8b0()
{
    DAT_145a68a5c = 1.0f / DAT_1437822c0;
}
}   // namespace f4m_142a8a8b0

// @f4 0x142a8a8d0
namespace f4m_142a8a8d0 {
extern float DAT_145a68a54;
extern float DAT_145a68a58;

void FUN_142a8a8d0()
{
    DAT_145a68a58 = DAT_145a68a54;
}
}   // namespace f4m_142a8a8d0

// @f4 0x142a8a8f0
namespace f4m_142a8a8f0 {
extern float DAT_145a68a48;
extern float DAT_145a68a4c;

void FUN_142a8a8f0()
{
    DAT_145a68a4c = DAT_145a68a48;
}
}   // namespace f4m_142a8a8f0

// @f4 0x142a8a910
namespace f4m_142a8a910 {
extern float DAT_145a68a48;
extern float DAT_145a68a50;

void FUN_142a8a910()
{
    DAT_145a68a50 = DAT_145a68a48;
}
}   // namespace f4m_142a8a910

// @f4 0x142a8a930
namespace f4m_142a8a930 {
// InitSPECIALMenuUI: lazily create the shared UI object in its static storage,
// then register the SPECIAL menu page with its callback.
// src: reasoned name from the "SPECIALMenu" argument and the registration callee.
extern "C" {
extern void* DAT_1458d0898;   // singleton instance pointer
extern char  DAT_145a66dd0[]; // in-place storage for the singleton
void* FUN_1420419c0(void* p); // construct the object at p
void  FUN_142043cf0(void* obj, const char* page, void (*cb)(void*), int flags);
void  FUN_140bbb180(void* obj); // callback invoked for the menu page
}

void InitSPECIALMenuUI()
{
    void* obj = DAT_1458d0898;
    if (!obj)
    {
        obj = FUN_1420419c0(DAT_145a66dd0);
        DAT_1458d0898 = obj;
    }
    FUN_142043cf0(obj, "SPECIALMenu", FUN_140bbb180, 0);
}
}   // namespace f4m_142a8a930

// @f4 0x142a8a970
namespace f4m_142a8a970 {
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
extern Setting DAT_1437822c8;   // INISetting "sSalesmanActorID:Interface"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bd0030();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sSalesmanActorID:Interface": registers it with the INISettingCollection.
// src: STRING "sSalesmanActorID:Interface" (the key of the setting at DAT_1437822c8)
void InitINISetting_sSalesmanActorID_Interface()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437822c8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bd0030);
}
}   // namespace f4m_142a8a970

// @f4 0x142a8a9d0
namespace f4m_142a8a9d0 {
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
extern Setting DAT_1437822e0;   // INISetting "sValidNameCharsFile:General"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bd0070();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sValidNameCharsFile:General": registers it with the INISettingCollection.
// src: STRING "sValidNameCharsFile:General" (the key of the setting at DAT_1437822e0)
void InitINISetting_sValidNameCharsFile_General()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437822e0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bd0070);
}
}   // namespace f4m_142a8a9d0

// @f4 0x142a8aa30
namespace f4m_142a8aa30 {
extern float DAT_145a68a5c;
extern float DAT_145a68a80;
extern float DAT_145a68a84;
extern float DAT_145a68a88;

// Fills three global settings from one at startup.
void FUN_142a8aa30()
{
    DAT_145a68a80 = DAT_145a68a5c;
    DAT_145a68a84 = DAT_145a68a5c;
    DAT_145a68a88 = DAT_145a68a5c;
}
}   // namespace f4m_142a8aa30

// @f4 0x142a8aa60
namespace f4m_142a8aa60 {
extern float DAT_1437822c0;
extern float DAT_145a68a70;
extern float DAT_145a68a74;
extern float DAT_145a68a78;

// Fills three global settings from one at startup.
void FUN_142a8aa60()
{
    DAT_145a68a70 = DAT_1437822c0;
    DAT_145a68a74 = DAT_1437822c0;
    DAT_145a68a78 = DAT_1437822c0;
}
}   // namespace f4m_142a8aa60

// @f4 0x142a8aa90
namespace f4m_142a8aa90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd00b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8aa90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd00b0);
}
}   // namespace f4m_142a8aa90

// @f4 0x142a8aac0
namespace f4m_142a8aac0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8aac0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8aac0

// @f4 0x142a8aad0
namespace f4m_142a8aad0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8aad0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8aad0

// @f4 0x142a8ab20
namespace f4m_142a8ab20 {
void FUN_142936bcc(void (*)());
void FUN_142bd0110();

void FUN_142a8ab20()
{
    FUN_142936bcc(FUN_142bd0110);
}
}   // namespace f4m_142a8ab20

// @f4 0x142a8ab30
namespace f4m_142a8ab30 {
void FUN_142936bcc(void (*)());
void FUN_142bd0120();

void FUN_142a8ab30()
{
    FUN_142936bcc(FUN_142bd0120);
}
}   // namespace f4m_142a8ab30

// @f4 0x142a8ab40
namespace f4m_142a8ab40 {
void FUN_142936bcc(void (*)());
void FUN_142bd0130();

void FUN_142a8ab40()
{
    FUN_142936bcc(FUN_142bd0130);
}
}   // namespace f4m_142a8ab40

// @f4 0x142a8ab50
namespace f4m_142a8ab50 {
extern float DAT_145a68b08;
extern float DAT_145a68b14;

// Static initializer: derives a scaled value from another static float.
void FUN_142a8ab50()
{
    DAT_145a68b14 = DAT_145a68b08 * 15.0f;
}
}   // namespace f4m_142a8ab50

// @f4 0x142a8ab70
namespace f4m_142a8ab70 {
extern float DAT_143782378;
extern float DAT_145a68b08;

void FUN_142a8ab70()
{
    DAT_145a68b08 = DAT_143782378;
}
}   // namespace f4m_142a8ab70

// @f4 0x142a8ab90
namespace f4m_142a8ab90 {
extern unsigned char DAT_145a68b00[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8ab90()
{
	FUN_1414a5bf0(DAT_145a68b00, 0);
}
}   // namespace f4m_142a8ab90

// @f4 0x142a8aba0
namespace f4m_142a8aba0 {
extern float DAT_1437823ac;
extern float DAT_145a68b1c;

// Derives one global setting from another at startup.
void FUN_142a8aba0()
{
    DAT_145a68b1c = 1.0f / DAT_1437823ac;
}
}   // namespace f4m_142a8aba0

// @f4 0x142a8abc0
namespace f4m_142a8abc0 {
extern float DAT_145a68b14;
extern float DAT_145a68b18;

void FUN_142a8abc0()
{
    DAT_145a68b18 = DAT_145a68b14;
}
}   // namespace f4m_142a8abc0

// @f4 0x142a8abe0
namespace f4m_142a8abe0 {
extern float DAT_145a68b08;
extern float DAT_145a68b0c;

void FUN_142a8abe0()
{
    DAT_145a68b0c = DAT_145a68b08;
}
}   // namespace f4m_142a8abe0

// @f4 0x142a8ac00
namespace f4m_142a8ac00 {
extern float DAT_145a68b08;
extern float DAT_145a68b10;

void FUN_142a8ac00()
{
    DAT_145a68b10 = DAT_145a68b08;
}
}   // namespace f4m_142a8ac00

// @f4 0x142a8ae60
namespace f4m_142a8ae60 {
extern float DAT_145a68b1c;
extern float DAT_145a68b30;
extern float DAT_145a68b34;
extern float DAT_145a68b38;

// Fills three global settings from one at startup.
void FUN_142a8ae60()
{
    DAT_145a68b30 = DAT_145a68b1c;
    DAT_145a68b34 = DAT_145a68b1c;
    DAT_145a68b38 = DAT_145a68b1c;
}
}   // namespace f4m_142a8ae60

// @f4 0x142a8ae90
namespace f4m_142a8ae90 {
extern float DAT_1437823ac;
extern float DAT_145a68b20;
extern float DAT_145a68b24;
extern float DAT_145a68b28;

// Fills three global settings from one at startup.
void FUN_142a8ae90()
{
    DAT_145a68b20 = DAT_1437823ac;
    DAT_145a68b24 = DAT_1437823ac;
    DAT_145a68b28 = DAT_1437823ac;
}
}   // namespace f4m_142a8ae90

// @f4 0x142a8aec0
namespace f4m_142a8aec0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd02c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8aec0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd02c0);
}
}   // namespace f4m_142a8aec0

// @f4 0x142a8aef0
namespace f4m_142a8aef0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8aef0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8aef0

// @f4 0x142a8af00
namespace f4m_142a8af00 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8af00()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8af00

// @f4 0x142a8af50
namespace f4m_142a8af50 {
void FUN_142936bcc(void (*)());
void FUN_142bd0320();

void FUN_142a8af50()
{
    FUN_142936bcc(FUN_142bd0320);
}
}   // namespace f4m_142a8af50

// @f4 0x142a8af60
namespace f4m_142a8af60 {
void FUN_142936bcc(void (*)());
void FUN_142bd0330();

void FUN_142a8af60()
{
    FUN_142936bcc(FUN_142bd0330);
}
}   // namespace f4m_142a8af60

// @f4 0x142a8af70
namespace f4m_142a8af70 {
void FUN_142936bcc(void (*)());
void FUN_142bd0340();

void FUN_142a8af70()
{
    FUN_142936bcc(FUN_142bd0340);
}
}   // namespace f4m_142a8af70

// @f4 0x142a8af80
namespace f4m_142a8af80 {
extern uint8_t DAT_145a68b40[];
extern void* FUN_1414a5bf0(void* object, void* value);

// Static initializer: constructs the global holder with a null value.
void FUN_142a8af80()
{
    FUN_1414a5bf0(DAT_145a68b40, 0);
}
}   // namespace f4m_142a8af80

// @f4 0x142a8af90
namespace f4m_142a8af90 {
void FUN_142936bcc(void (*)());
void FUN_142bd0350();

void FUN_142a8af90()
{
    FUN_142936bcc(FUN_142bd0350);
}
}   // namespace f4m_142a8af90

// @f4 0x142a8afa0
namespace f4m_142a8afa0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd03e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8afa0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd03e0);
}
}   // namespace f4m_142a8afa0

// @f4 0x142a8afd0
namespace f4m_142a8afd0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8afd0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8afd0

// @f4 0x142a8afe0
namespace f4m_142a8afe0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8afe0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8afe0

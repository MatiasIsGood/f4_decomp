// src/f4staging/f4blk_142040000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14204b010
namespace f4m_14204b010 {
extern int DAT_146577848;
extern unsigned char DAT_146577840[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00c30();

void* FUN_14204b010()
{
    if ((DAT_146577848 & 1) == 0)
    {
        DAT_146577848 = DAT_146577848 | 1;
        FUN_141b41d40(DAT_146577840, "DialogueShowButtons");
        FUN_142936bcc(FUN_142c00c30);
    }
    return DAT_146577840;
}
}   // namespace f4m_14204b010

// @f4 0x14204b070
namespace f4m_14204b070 {
extern int DAT_146577858;
extern unsigned char DAT_146577850[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00c40();

void* FUN_14204b070()
{
    if ((DAT_146577858 & 1) == 0)
    {
        DAT_146577858 = DAT_146577858 | 1;
        FUN_141b41d40(DAT_146577850, "DialogueShowSpeechChallenge");
        FUN_142936bcc(FUN_142c00c40);
    }
    return DAT_146577850;
}
}   // namespace f4m_14204b070

// @f4 0x14204b0d0
namespace f4m_14204b0d0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_146577868;
extern FixedString DAT_146577860;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142c00c50();

// The menu name, built on first use and released at exit.
const FixedString* FUN_14204b0d0()
{
    if (!(DAT_146577868 & 1))
    {
        DAT_146577868 |= 1;
        FUN_141b41d40(&DAT_146577860, "ExamineConfirmMenu");
        FUN_142936bcc(DAT_142c00c50);
    }
    return &DAT_146577860;
}
}   // namespace f4m_14204b0d0

// @f4 0x14204b130
namespace f4m_14204b130 {
extern int DAT_146577878;
extern unsigned char DAT_146577870[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00c70();

void* FUN_14204b130()
{
    if ((DAT_146577878 & 1) == 0)
    {
        DAT_146577878 = DAT_146577878 | 1;
        FUN_141b41d40(DAT_146577870, "ExamineMenu");
        FUN_142936bcc(FUN_142c00c70);
    }
    return DAT_146577870;
}
}   // namespace f4m_14204b130

// @f4 0x14204b190
namespace f4m_14204b190 {
extern int DAT_146577888;
extern unsigned char DAT_146577880[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00c60();

void* FUN_14204b190()
{
    if ((DAT_146577888 & 1) == 0)
    {
        DAT_146577888 = DAT_146577888 | 1;
        FUN_141b41d40(DAT_146577880, "ExamineMenuItem3D");
        FUN_142936bcc(FUN_142c00c60);
    }
    return DAT_146577880;
}
}   // namespace f4m_14204b190

// @f4 0x14204b1f0
namespace f4m_14204b1f0 {
extern int DAT_146577898;
extern unsigned char DAT_146577890[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00c80();

void* FUN_14204b1f0()
{
    if ((DAT_146577898 & 1) == 0)
    {
        DAT_146577898 = DAT_146577898 | 1;
        FUN_141b41d40(DAT_146577890, "FaderMenu");
        FUN_142936bcc(FUN_142c00c80);
    }
    return DAT_146577890;
}
}   // namespace f4m_14204b1f0

// @f4 0x14204b250
namespace f4m_14204b250 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_1465778a8;
extern FixedString DAT_1465778a0;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142c00c90();

// The "FavoritesMenu" name, built on first use and released at exit.
const FixedString* FUN_14204b250()
{
    if (!(DAT_1465778a8 & 1))
    {
        DAT_1465778a8 |= 1;
        FUN_141b41d40(&DAT_1465778a0, "FavoritesMenu");
        FUN_142936bcc(DAT_142c00c90);
    }
    return &DAT_1465778a0;
}
}   // namespace f4m_14204b250

// @f4 0x14204b2b0
namespace f4m_14204b2b0 {
extern int DAT_1465778b8;
extern unsigned char DAT_1465778b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00ca0();

void* FUN_14204b2b0()
{
    if ((DAT_1465778b8 & 1) == 0)
    {
        DAT_1465778b8 = DAT_1465778b8 | 1;
        FUN_141b41d40(DAT_1465778b0, "FlatScreenModel");
        FUN_142936bcc(FUN_142c00ca0);
    }
    return DAT_1465778b0;
}
}   // namespace f4m_14204b2b0

// @f4 0x14204b310
namespace f4m_14204b310 {
extern int DAT_1465778c8;
extern unsigned char DAT_1465778c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00cb0();

void* FUN_14204b310()
{
    if ((DAT_1465778c8 & 1) == 0)
    {
        DAT_1465778c8 = DAT_1465778c8 | 1;
        FUN_141b41d40(DAT_1465778c0, "FloatingQuestMarkers");
        FUN_142936bcc(FUN_142c00cb0);
    }
    return DAT_1465778c0;
}
}   // namespace f4m_14204b310

// @f4 0x14204b370
namespace f4m_14204b370 {
extern int DAT_1465778d8;
extern unsigned char DAT_1465778d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00cc0();

void* FUN_14204b370()
{
    if ((DAT_1465778d8 & 1) == 0)
    {
        DAT_1465778d8 = DAT_1465778d8 | 1;
        FUN_141b41d40(DAT_1465778d0, "GenericMenu");
        FUN_142936bcc(FUN_142c00cc0);
    }
    return DAT_1465778d0;
}
}   // namespace f4m_14204b370

// @f4 0x14204b3d0
namespace f4m_14204b3d0 {
extern int DAT_1465778e8;
extern unsigned char DAT_1465778e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00cd0();

void* FUN_14204b3d0()
{
    if ((DAT_1465778e8 & 1) == 0)
    {
        DAT_1465778e8 = DAT_1465778e8 | 1;
        FUN_141b41d40(DAT_1465778e0, "GraphWidget");
        FUN_142936bcc(FUN_142c00cd0);
    }
    return DAT_1465778e0;
}
}   // namespace f4m_14204b3d0

// @f4 0x14204b430
namespace f4m_14204b430 {
extern const char DAT_142eae9c8[];     // "HUDCamData"
extern unsigned char DAT_1465778f0[]; // the lazily constructed HUDCamData string
extern unsigned DAT_1465778f8;        // one-bit initialization guard

extern "C" {
    void __fastcall FUN_141b41d40(void* string, const char* value); // BSFixedString::BSFixedString
    int __cdecl FUN_142936bcc(void (__cdecl* callback)());          // register an atexit callback
    void __cdecl FUN_142c00ce0();                                   // destructor for the static string
}

// InterfaceStrings::QHUDCamData  // src: PDB 1.10.155
extern "C" unsigned char* FUN_14204b430()
{
    unsigned int guard = DAT_1465778f8;
    if ((guard & 1) == 0)
    {
        DAT_1465778f8 = guard | 1;
        FUN_141b41d40(DAT_1465778f0, DAT_142eae9c8);
        FUN_142936bcc(FUN_142c00ce0);
    }
    return DAT_1465778f0;
}
}   // namespace f4m_14204b430

// @f4 0x14204b490
namespace f4m_14204b490 {
extern int DAT_146577918;
extern unsigned char DAT_146577910[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00d00();

void* FUN_14204b490()
{
    if ((DAT_146577918 & 1) == 0)
    {
        DAT_146577918 = DAT_146577918 | 1;
        FUN_141b41d40(DAT_146577910, "HUDScreenModel");
        FUN_142936bcc(FUN_142c00d00);
    }
    return DAT_146577910;
}
}   // namespace f4m_14204b490

// @f4 0x14204b4f0
namespace f4m_14204b4f0 {
extern int DAT_146577908;
extern unsigned char DAT_146577900[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00cf0();

void* FUN_14204b4f0()
{
    if ((DAT_146577908 & 1) == 0)
    {
        DAT_146577908 = DAT_146577908 | 1;
        FUN_141b41d40(DAT_146577900, "HUDMenu");
        FUN_142936bcc(FUN_142c00cf0);
    }
    return DAT_146577900;
}
}   // namespace f4m_14204b4f0

// @f4 0x14204b550
namespace f4m_14204b550 {
extern int DAT_146577928;
extern unsigned char DAT_146577920[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00d10();

void* FUN_14204b550()
{
    if ((DAT_146577928 & 1) == 0)
    {
        DAT_146577928 = DAT_146577928 | 1;
        FUN_141b41d40(DAT_146577920, "InventoryMenu");
        FUN_142936bcc(FUN_142c00d10);
    }
    return DAT_146577920;
}
}   // namespace f4m_14204b550

// @f4 0x14204b5b0
namespace f4m_14204b5b0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_146577930;
extern uint32_t DAT_146577938;
void FUN_142c00d20();
int FUN_142936bcc(void (*cleanup)());
FixedString* FUN_141b41d40(FixedString* string, const char* text);

const FixedString* FUN_14204b5b0()
{
    if (!(DAT_146577938 & 1))
    {
        DAT_146577938 |= 1;
        FUN_141b41d40(&DAT_146577930, "JournalSetttingsSaved");
        FUN_142936bcc(FUN_142c00d20);
    }
    return &DAT_146577930;
}
}   // namespace f4m_14204b5b0

// @f4 0x14204b610
namespace f4m_14204b610 {
extern int DAT_146577948;
extern unsigned char DAT_146577940[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00d30();

void* FUN_14204b610()
{
    if ((DAT_146577948 & 1) == 0)
    {
        DAT_146577948 = DAT_146577948 | 1;
        FUN_141b41d40(DAT_146577940, "KinectMenu");
        FUN_142936bcc(FUN_142c00d30);
    }
    return DAT_146577940;
}
}   // namespace f4m_14204b610

// @f4 0x14204b670
namespace f4m_14204b670 {
extern int DAT_146577958;
extern unsigned char DAT_146577950[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00d40();

void* FUN_14204b670()
{
    if ((DAT_146577958 & 1) == 0)
    {
        DAT_146577958 = DAT_146577958 | 1;
        FUN_141b41d40(DAT_146577950, "LevelUpMenu");
        FUN_142936bcc(FUN_142c00d40);
    }
    return DAT_146577950;
}
}   // namespace f4m_14204b670

// @f4 0x14204b6d0
namespace f4m_14204b6d0 {
extern int DAT_146577968;
extern unsigned char DAT_146577960[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00d70();

void* FUN_14204b6d0()
{
    if ((DAT_146577968 & 1) == 0)
    {
        DAT_146577968 = DAT_146577968 | 1;
        FUN_141b41d40(DAT_146577960, "LoadingMenu");
        FUN_142936bcc(FUN_142c00d70);
    }
    return DAT_146577960;
}
}   // namespace f4m_14204b6d0

// @f4 0x14204b730
namespace f4m_14204b730 {
extern int DAT_146577978;
extern unsigned char DAT_146577970[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00d50();

void* FUN_14204b730()
{
    if ((DAT_146577978 & 1) == 0)
    {
        DAT_146577978 = DAT_146577978 | 1;
        FUN_141b41d40(DAT_146577970, "LoadingMenuFadeIn");
        FUN_142936bcc(FUN_142c00d50);
    }
    return DAT_146577970;
}
}   // namespace f4m_14204b730

// @f4 0x14204b790
namespace f4m_14204b790 {
extern int DAT_146577988;
extern unsigned char DAT_146577980[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00d60();

void* FUN_14204b790()
{
    if ((DAT_146577988 & 1) == 0)
    {
        DAT_146577988 = DAT_146577988 | 1;
        FUN_141b41d40(DAT_146577980, "LoadingMenuNewLocation");
        FUN_142936bcc(FUN_142c00d60);
    }
    return DAT_146577980;
}
}   // namespace f4m_14204b790

// @f4 0x14204b7f0
namespace f4m_14204b7f0 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_146577990;
extern uint32_t DAT_146577998;
void FUN_142c00d90();
int FUN_142936bcc(void (*cleanup)());
FixedString* FUN_141b41d40(FixedString* string, const char* text);

const FixedString* FUN_14204b7f0()
{
    if (!(DAT_146577998 & 1))
    {
        DAT_146577998 |= 1;
        FUN_141b41d40(&DAT_146577990, "LockpickingMenu");
        FUN_142936bcc(FUN_142c00d90);
    }
    return &DAT_146577990;
}
}   // namespace f4m_14204b7f0

// @f4 0x14204b850
namespace f4m_14204b850 {
extern int DAT_1465779a8;
extern unsigned char DAT_1465779a0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00d80();

void* FUN_14204b850()
{
    if ((DAT_1465779a8 & 1) == 0)
    {
        DAT_1465779a8 = DAT_1465779a8 | 1;
        FUN_141b41d40(DAT_1465779a0, "LockpickingMenu3D");
        FUN_142936bcc(FUN_142c00d80);
    }
    return DAT_1465779a0;
}
}   // namespace f4m_14204b850

// @f4 0x14204b8b0
namespace f4m_14204b8b0 {
extern int DAT_1465779b8;
extern unsigned char DAT_1465779b0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00da0();

void* FUN_14204b8b0()
{
    if ((DAT_1465779b8 & 1) == 0)
    {
        DAT_1465779b8 = DAT_1465779b8 | 1;
        FUN_141b41d40(DAT_1465779b0, "LooksMenu");
        FUN_142936bcc(FUN_142c00da0);
    }
    return DAT_1465779b0;
}
}   // namespace f4m_14204b8b0

// @f4 0x14204b910
namespace f4m_14204b910 {
extern int DAT_1465779c8;
extern unsigned char DAT_1465779c0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00db0();

void* FUN_14204b910()
{
    if ((DAT_1465779c8 & 1) == 0)
    {
        DAT_1465779c8 = DAT_1465779c8 | 1;
        FUN_141b41d40(DAT_1465779c0, "MagicMenu");
        FUN_142936bcc(FUN_142c00db0);
    }
    return DAT_1465779c0;
}
}   // namespace f4m_14204b910

// @f4 0x14204b970
namespace f4m_14204b970 {
extern int DAT_1465779d8;
extern unsigned char DAT_1465779d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00dc0();

void* FUN_14204b970()
{
    if ((DAT_1465779d8 & 1) == 0)
    {
        DAT_1465779d8 = DAT_1465779d8 | 1;
        FUN_141b41d40(DAT_1465779d0, "MainMenu");
        FUN_142936bcc(FUN_142c00dc0);
    }
    return DAT_1465779d0;
}
}   // namespace f4m_14204b970

// @f4 0x14204b9d0
namespace f4m_14204b9d0 {
extern int DAT_1465779e8;
extern unsigned char DAT_1465779e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00dd0();

void* FUN_14204b9d0()
{
    if ((DAT_1465779e8 & 1) == 0)
    {
        DAT_1465779e8 = DAT_1465779e8 | 1;
        FUN_141b41d40(DAT_1465779e0, "MapMenu");
        FUN_142936bcc(FUN_142c00dd0);
    }
    return DAT_1465779e0;
}
}   // namespace f4m_14204b9d0

// @f4 0x14204ba30
namespace f4m_14204ba30 {
extern int DAT_1465779f8;
extern unsigned char DAT_1465779f0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00de0();

void* FUN_14204ba30()
{
    if ((DAT_1465779f8 & 1) == 0)
    {
        DAT_1465779f8 = DAT_1465779f8 | 1;
        FUN_141b41d40(DAT_1465779f0, "MenuTextureDegradeEvent");
        FUN_142936bcc(FUN_142c00de0);
    }
    return DAT_1465779f0;
}
}   // namespace f4m_14204ba30

// @f4 0x14204ba90
namespace f4m_14204ba90 {
extern int DAT_146577a08;
extern unsigned char DAT_146577a00[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00df0();

void* FUN_14204ba90()
{
    if ((DAT_146577a08 & 1) == 0)
    {
        DAT_146577a08 = DAT_146577a08 | 1;
        FUN_141b41d40(DAT_146577a00, "MessageBoxMenu");
        FUN_142936bcc(FUN_142c00df0);
    }
    return DAT_146577a00;
}
}   // namespace f4m_14204ba90

// @f4 0x14204baf0
namespace f4m_14204baf0 {
extern int DAT_146577a18;
extern unsigned char DAT_146577a10[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00e00();

void* FUN_14204baf0()
{
    if ((DAT_146577a18 & 1) == 0)
    {
        DAT_146577a18 = DAT_146577a18 | 1;
        FUN_141b41d40(DAT_146577a10, "MultiActivateMenu");
        FUN_142936bcc(FUN_142c00e00);
    }
    return DAT_146577a10;
}
}   // namespace f4m_14204baf0

// @f4 0x14204bb50
namespace f4m_14204bb50 {
extern int DAT_146577a28;
extern unsigned char DAT_146577a20[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00e10();

void* FUN_14204bb50()
{
    if ((DAT_146577a28 & 1) == 0)
    {
        DAT_146577a28 = DAT_146577a28 | 1;
        FUN_141b41d40(DAT_146577a20, "NoMenu");
        FUN_142936bcc(FUN_142c00e10);
    }
    return DAT_146577a20;
}
}   // namespace f4m_14204bb50

// @f4 0x14204bbb0
namespace f4m_14204bbb0 {
extern int DAT_146577a38;
extern unsigned char DAT_146577a30[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00e20();

void* FUN_14204bbb0()
{
    if ((DAT_146577a38 & 1) == 0)
    {
        DAT_146577a38 = DAT_146577a38 | 1;
        FUN_141b41d40(DAT_146577a30, "OnPipboyOpening");
        FUN_142936bcc(FUN_142c00e20);
    }
    return DAT_146577a30;
}
}   // namespace f4m_14204bbb0

// @f4 0x14204bc10
namespace f4m_14204bc10 {
extern int DAT_146577a48;
extern unsigned char DAT_146577a40[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00e40();

void* FUN_14204bc10()
{
    if ((DAT_146577a48 & 1) == 0)
    {
        DAT_146577a48 = DAT_146577a48 | 1;
        FUN_141b41d40(DAT_146577a40, "PauseMenu");
        FUN_142936bcc(FUN_142c00e40);
    }
    return DAT_146577a40;
}
}   // namespace f4m_14204bc10

// @f4 0x14204bc70
namespace f4m_14204bc70 {
extern int DAT_146577a58;
extern unsigned char DAT_146577a50[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00e30();

void* FUN_14204bc70()
{
    if ((DAT_146577a58 & 1) == 0)
    {
        DAT_146577a58 = DAT_146577a58 | 1;
        FUN_141b41d40(DAT_146577a50, "PauseMenuBackOutFromLoadGame");
        FUN_142936bcc(FUN_142c00e30);
    }
    return DAT_146577a50;
}
}   // namespace f4m_14204bc70

// @f4 0x14204bcd0
namespace f4m_14204bcd0 {
extern int DAT_146577a68;
extern unsigned char DAT_146577a60[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00e50();

void* FUN_14204bcd0()
{
    if ((DAT_146577a68 & 1) == 0)
    {
        DAT_146577a68 = DAT_146577a68 | 1;
        FUN_141b41d40(DAT_146577a60, "PipboyHolotapeMenu");
        FUN_142936bcc(FUN_142c00e50);
    }
    return DAT_146577a60;
}
}   // namespace f4m_14204bcd0

// @f4 0x14204bd30
namespace f4m_14204bd30 {
extern int DAT_146577a78;
extern unsigned char DAT_146577a70[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00e60();

void* FUN_14204bd30()
{
    if ((DAT_146577a78 & 1) == 0)
    {
        DAT_146577a78 = DAT_146577a78 | 1;
        FUN_141b41d40(DAT_146577a70, "PipboyMenu");
        FUN_142936bcc(FUN_142c00e60);
    }
    return DAT_146577a70;
}
}   // namespace f4m_14204bd30

// @f4 0x14204bd90
namespace f4m_14204bd90 {
extern int DAT_146577a88;
extern unsigned char DAT_146577a80[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00e70();

void* FUN_14204bd90()
{
    if ((DAT_146577a88 & 1) == 0)
    {
        DAT_146577a88 = DAT_146577a88 | 1;
        FUN_141b41d40(DAT_146577a80, "PipboyOpeningSequenceMenu");
        FUN_142936bcc(FUN_142c00e70);
    }
    return DAT_146577a80;
}
}   // namespace f4m_14204bd90

// @f4 0x14204bdf0
namespace f4m_14204bdf0 {
extern int DAT_146577a98;
extern unsigned char DAT_146577a90[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00e80();

void* FUN_14204bdf0()
{
    if ((DAT_146577a98 & 1) == 0)
    {
        DAT_146577a98 = DAT_146577a98 | 1;
        FUN_141b41d40(DAT_146577a90, "PlayBinkMenu");
        FUN_142936bcc(FUN_142c00e80);
    }
    return DAT_146577a90;
}
}   // namespace f4m_14204bdf0

// @f4 0x14204be50
namespace f4m_14204be50 {
extern int DAT_146577aa8;
extern unsigned char DAT_146577aa0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00e90();

void* FUN_14204be50()
{
    if ((DAT_146577aa8 & 1) == 0)
    {
        DAT_146577aa8 = DAT_146577aa8 | 1;
        FUN_141b41d40(DAT_146577aa0, "PowerArmorHUDMenu");
        FUN_142936bcc(FUN_142c00e90);
    }
    return DAT_146577aa0;
}
}   // namespace f4m_14204be50

// @f4 0x14204beb0
namespace f4m_14204beb0 {
extern int DAT_146577ab8;
extern unsigned char DAT_146577ab0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00ea0();

void* FUN_14204beb0()
{
    if ((DAT_146577ab8 & 1) == 0)
    {
        DAT_146577ab8 = DAT_146577ab8 | 1;
        FUN_141b41d40(DAT_146577ab0, "PowerArmorModMenu");
        FUN_142936bcc(FUN_142c00ea0);
    }
    return DAT_146577ab0;
}
}   // namespace f4m_14204beb0

// @f4 0x14204bf10
namespace f4m_14204bf10 {
extern uint32_t DAT_146577ac8;
extern void* DAT_146577ac0;
extern void DAT_142c00eb0();
void FUN_141b41d40(void** str, const char* text);
int FUN_142936bcc(void (*func)());

// src: STRING "PreviousMod": returns the lazily constructed cached string.
void** GetPreviousModString()
{
    if (!(DAT_146577ac8 & 1)) {
        DAT_146577ac8 |= 1;
        FUN_141b41d40(&DAT_146577ac0, "PreviousMod");
        FUN_142936bcc(DAT_142c00eb0);
    }
    return &DAT_146577ac0;
}
}   // namespace f4m_14204bf10

// @f4 0x14204bf70
namespace f4m_14204bf70 {
extern int DAT_146577ad8;
extern unsigned char DAT_146577ad0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00ec0();

void* FUN_14204bf70()
{
    if ((DAT_146577ad8 & 1) == 0)
    {
        DAT_146577ad8 = DAT_146577ad8 | 1;
        FUN_141b41d40(DAT_146577ad0, "PreviousSelect");
        FUN_142936bcc(FUN_142c00ec0);
    }
    return DAT_146577ad0;
}
}   // namespace f4m_14204bf70

// @f4 0x14204bfd0
namespace f4m_14204bfd0 {
extern int DAT_146577ae8;
extern unsigned char DAT_146577ae0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c00ed0();

void* FUN_14204bfd0()
{
    if ((DAT_146577ae8 & 1) == 0)
    {
        DAT_146577ae8 = DAT_146577ae8 | 1;
        FUN_141b41d40(DAT_146577ae0, "PromptMenu");
        FUN_142936bcc(FUN_142c00ed0);
    }
    return DAT_146577ae0;
}
}   // namespace f4m_14204bfd0

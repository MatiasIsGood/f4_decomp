// src/f4staging/f4blk_142a70000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a7d110
namespace f4m_142a7d110 {
extern int DAT_145a621d8;
extern int DAT_145a622a8;
extern int DAT_145a62338;
extern int DAT_145a62348;
extern unsigned char DAT_145a621d0[];
extern unsigned char DAT_145a622a0[];
extern unsigned char DAT_145a62330[];
extern unsigned char DAT_145a62340[];
extern unsigned char DAT_145a62780[];
extern unsigned char DAT_145a62788[];
extern unsigned char DAT_145a62790[];
extern unsigned char DAT_145a62798[];
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41d70(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142bc9770();
void FUN_142bc9860();
void FUN_142bc98f0();
void FUN_142bc9970();
void FUN_142bc9de0();

void FUN_142a7d110()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        FUN_141b41d40(DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(DAT_145a62780, DAT_145a621d0);
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        FUN_141b41d40(DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(DAT_145a62788, DAT_145a62330);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        FUN_141b41d40(DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(DAT_145a62790, DAT_145a622a0);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        FUN_141b41d40(DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(DAT_145a62798, DAT_145a62340);
    FUN_142936bcc(FUN_142bc9de0);
}
}   // namespace f4m_142a7d110

// @f4 0x142a7d240
namespace f4m_142a7d240 {
extern int DAT_145a621d8;
extern int DAT_145a62238;
extern int DAT_145a62248;
extern int DAT_145a622a8;
extern int DAT_145a62338;
extern int DAT_145a62348;
extern unsigned char DAT_145a621d0[];
extern unsigned char DAT_145a62230[];
extern unsigned char DAT_145a62240[];
extern unsigned char DAT_145a622a0[];
extern unsigned char DAT_145a62330[];
extern unsigned char DAT_145a62340[];
extern unsigned char DAT_145a62750[];
extern unsigned char DAT_145a62758[];
extern unsigned char DAT_145a62760[];
extern unsigned char DAT_145a62768[];
extern unsigned char DAT_145a62770[];
extern unsigned char DAT_145a62778[];
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41d70(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142bc9770();
void FUN_142bc97d0();
void FUN_142bc97e0();
void FUN_142bc9860();
void FUN_142bc98f0();
void FUN_142bc9970();
void FUN_142bc9e20();

void FUN_142a7d240()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        FUN_141b41d40(DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(DAT_145a62750, DAT_145a621d0);
    if ((DAT_145a62248 & 1) == 0)
    {
        DAT_145a62248 = DAT_145a62248 | 1;
        FUN_141b41d40(DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(DAT_145a62758, DAT_145a62240);
    if ((DAT_145a62238 & 1) == 0)
    {
        DAT_145a62238 = DAT_145a62238 | 1;
        FUN_141b41d40(DAT_145a62230, "DialogueCameraMode");
        FUN_142936bcc(FUN_142bc97d0);
    }
    FUN_141b41d70(DAT_145a62760, DAT_145a62230);
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        FUN_141b41d40(DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(DAT_145a62768, DAT_145a62330);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        FUN_141b41d40(DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(DAT_145a62770, DAT_145a622a0);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        FUN_141b41d40(DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(DAT_145a62778, DAT_145a62340);
    FUN_142936bcc(FUN_142bc9e20);
}
}   // namespace f4m_142a7d240

// @f4 0x142a7d400
namespace f4m_142a7d400 {
class BSFixedString;

void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_141b41d70(BSFixedString* string, const BSFixedString* other);
int FUN_142936bcc(void (*func)());

extern uint32_t DAT_145a621d8;
extern BSFixedString DAT_145a621d0;
void FUN_142bc9770();
extern BSFixedString DAT_145a62478;
extern uint32_t DAT_145a621c8;
extern BSFixedString DAT_145a621c0;
void FUN_142bc9760();
extern BSFixedString DAT_145a62480;
extern uint32_t DAT_145a62358;
extern BSFixedString DAT_145a62350;
void FUN_142bc9980();
extern BSFixedString DAT_145a62488;
extern uint32_t DAT_145a623b8;
extern BSFixedString DAT_145a623b0;
void FUN_142bc99e0();
extern BSFixedString DAT_145a62490;
extern uint32_t DAT_145a62248;
extern BSFixedString DAT_145a62240;
void FUN_142bc97e0();
extern BSFixedString DAT_145a62498;
extern uint32_t DAT_145a62238;
extern BSFixedString DAT_145a62230;
void FUN_142bc97d0();
extern BSFixedString DAT_145a624a0;
extern uint32_t DAT_145a62338;
extern BSFixedString DAT_145a62330;
void FUN_142bc98f0();
extern BSFixedString DAT_145a624a8;
void FUN_142bc9e60();

// Copies seven guarded static mode-name strings (each created on first use) into this unit's strings and registers
// their cleanup.
void FUN_142a7d400()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a62478, &DAT_145a621d0);
    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a62480, &DAT_145a621c0);
    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a62488, &DAT_145a62350);
    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a62490, &DAT_145a623b0);
    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a62498, &DAT_145a62240);
    if (!(DAT_145a62238 & 1)) {
        DAT_145a62238 |= 1;
        FUN_141b41d40(&DAT_145a62230, "DialogueCameraMode");
        FUN_142936bcc(FUN_142bc97d0);
    }
    FUN_141b41d70(&DAT_145a624a0, &DAT_145a62230);
    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        FUN_141b41d40(&DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(&DAT_145a624a8, &DAT_145a62330);
    FUN_142936bcc(FUN_142bc9e60);
}
}   // namespace f4m_142a7d400

// @f4 0x142a7d600
namespace f4m_142a7d600 {
// Builds a table of interface mode names (VATS, VATSPlayback, ActivateTypeMode, ...): each name is a function-local static
// string (constructed once, destroyed at exit) copied into its slot, and the table itself is destroyed at exit.

// A pooled, reference-counted string handle.
struct BSFixedString;

extern const char DAT_142d16da4[];
extern BSFixedString DAT_145a621d0;
extern uint32_t DAT_145a621d8;
void FUN_142bc9770();
extern BSFixedString DAT_145a62390;
extern uint32_t DAT_145a62398;
void FUN_142bc99c0();
extern BSFixedString DAT_145a623a0;
extern uint32_t DAT_145a623a8;
void FUN_142bc99d0();
extern BSFixedString DAT_145a621c0;
extern uint32_t DAT_145a621c8;
void FUN_142bc9760();
extern BSFixedString DAT_145a62350;
extern uint32_t DAT_145a62358;
void FUN_142bc9980();
extern BSFixedString DAT_145a623b0;
extern uint32_t DAT_145a623b8;
void FUN_142bc99e0();
extern BSFixedString DAT_145a62240;
extern uint32_t DAT_145a62248;
void FUN_142bc97e0();
extern BSFixedString DAT_145a62230;
extern uint32_t DAT_145a62238;
void FUN_142bc97d0();
extern BSFixedString DAT_145a62270;
extern uint32_t DAT_145a62278;
void FUN_142bc9820();
extern BSFixedString DAT_145a62320;
extern uint32_t DAT_145a62328;
void FUN_142bc98e0();
extern BSFixedString DAT_145a62380;
extern uint32_t DAT_145a62388;
void FUN_142bc99b0();
extern BSFixedString DAT_145a62330;
extern uint32_t DAT_145a62338;
void FUN_142bc98f0();
extern BSFixedString DAT_145a622a0;
extern uint32_t DAT_145a622a8;
void FUN_142bc9860();
extern BSFixedString DAT_145a62340;
extern uint32_t DAT_145a62348;
void FUN_142bc9970();
extern BSFixedString DAT_145a623c0;
extern uint32_t DAT_145a623c8;
void FUN_142bc9a00();
extern BSFixedString DAT_145a62280;
extern uint32_t DAT_145a62288;
void FUN_142bc9840();
extern BSFixedString DAT_145a62220;
extern uint32_t DAT_145a62228;
void FUN_142bc97c0();
extern BSFixedString DAT_145a62200;
extern uint32_t DAT_145a62208;
void FUN_142bc97a0();
extern BSFixedString DAT_145a62210;
extern uint32_t DAT_145a62218;
void FUN_142bc97b0();
extern BSFixedString DAT_145a62590;
extern BSFixedString DAT_145a62598;
extern BSFixedString DAT_145a625a0;
extern BSFixedString DAT_145a625a8;
extern BSFixedString DAT_145a625b0;
extern BSFixedString DAT_145a625b8;
extern BSFixedString DAT_145a625c0;
extern BSFixedString DAT_145a625c8;
extern BSFixedString DAT_145a625d0;
extern BSFixedString DAT_145a625d8;
extern BSFixedString DAT_145a625e0;
extern BSFixedString DAT_145a625e8;
extern BSFixedString DAT_145a625f0;
extern BSFixedString DAT_145a625f8;
extern BSFixedString DAT_145a62600;
extern BSFixedString DAT_145a62608;
extern BSFixedString DAT_145a62610;
extern BSFixedString DAT_145a62618;
extern BSFixedString DAT_145a62620;
extern BSFixedString DAT_145a62628;
extern BSFixedString DAT_145a62630;

BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
BSFixedString* FUN_141b41d70(BSFixedString* string, const BSFixedString* other);
int FUN_142936bcc(void (*function)());
void FUN_142bc9ea0();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        FUN_141b41d40(&name, text);
        FUN_142936bcc(cleanup);
    }
    FUN_141b41d70(&destination, &name);
}

int FUN_142a7d600()
{
    InstallName(DAT_145a62590, DAT_145a621d0, DAT_145a621d8, DAT_142d16da4, FUN_142bc9770);
    InstallName(DAT_145a62598, DAT_145a62390, DAT_145a62398, "VATS", FUN_142bc99c0);
    InstallName(DAT_145a625a0, DAT_145a623a0, DAT_145a623a8, "VATSPlayback", FUN_142bc99d0);
    InstallName(DAT_145a625a8, DAT_145a621c0, DAT_145a621c8, "ActivateTypeMode", FUN_142bc9760);
    InstallName(DAT_145a625b0, DAT_145a62350, DAT_145a62358, "SitWaitMode", FUN_142bc9980);
    InstallName(DAT_145a625b8, DAT_145a623b0, DAT_145a623b8, "VertibirdMode", FUN_142bc99e0);
    InstallName(DAT_145a625c0, DAT_145a62240, DAT_145a62248, "DialogueMode", FUN_142bc97e0);
    InstallName(DAT_145a625c8, DAT_145a62230, DAT_145a62238, "DialogueCameraMode", FUN_142bc97d0);
    InstallName(DAT_145a625d0, DAT_145a62390, DAT_145a62398, "VATS", FUN_142bc99c0);
    InstallName(DAT_145a625d8, DAT_145a623a0, DAT_145a623a8, "VATSPlayback", FUN_142bc99d0);
    InstallName(DAT_145a625e0, DAT_145a62270, DAT_145a62278, "Holotape", FUN_142bc9820);
    InstallName(DAT_145a625e8, DAT_145a62320, DAT_145a62328, "Pipboy", FUN_142bc98e0);
    InstallName(DAT_145a625f0, DAT_145a62380, DAT_145a62388, "TerminalMode", FUN_142bc99b0);
    InstallName(DAT_145a625f8, DAT_145a62330, DAT_145a62338, "PowerArmor", FUN_142bc98f0);
    InstallName(DAT_145a62600, DAT_145a622a0, DAT_145a622a8, "IronSights", FUN_142bc9860);
    InstallName(DAT_145a62608, DAT_145a62340, DAT_145a62348, "ScopeMenu", FUN_142bc9970);
    InstallName(DAT_145a62610, DAT_145a623c0, DAT_145a623c8, "WorkshopMode", FUN_142bc9a00);
    InstallName(DAT_145a62618, DAT_145a62280, DAT_145a62288, "InspectMode", FUN_142bc9840);
    InstallName(DAT_145a62620, DAT_145a62220, DAT_145a62228, "ContainerMode", FUN_142bc97c0);
    InstallName(DAT_145a62628, DAT_145a62200, DAT_145a62208, "CharGen_Init", FUN_142bc97a0);
    InstallName(DAT_145a62630, DAT_145a62210, DAT_145a62218, "CharGen_WalkingToVault", FUN_142bc97b0);
    return FUN_142936bcc(FUN_142bc9ea0);
}
}   // namespace f4m_142a7d600

// @f4 0x142a7dbc0
namespace f4m_142a7dbc0 {
struct BSFixedString;
BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
BSFixedString* FUN_141b41d70(BSFixedString* string, const BSFixedString* other);
int FUN_142936bcc(void (*cleanup)());

extern BSFixedString DAT_145a621c0;
extern BSFixedString DAT_145a621d0;
extern BSFixedString DAT_145a62220;
extern BSFixedString DAT_145a62230;
extern BSFixedString DAT_145a62240;
extern BSFixedString DAT_145a62260;
extern BSFixedString DAT_145a62270;
extern BSFixedString DAT_145a62290;
extern BSFixedString DAT_145a622a0;
extern BSFixedString DAT_145a622c0;
extern BSFixedString DAT_145a622f0;
extern BSFixedString DAT_145a62320;
extern BSFixedString DAT_145a62330;
extern BSFixedString DAT_145a62340;
extern BSFixedString DAT_145a62350;
extern BSFixedString DAT_145a62380;
extern BSFixedString DAT_145a62390;
extern BSFixedString DAT_145a623a0;
extern BSFixedString DAT_145a623b0;
extern BSFixedString DAT_145a623c0;
extern BSFixedString DAT_145a62810;
extern BSFixedString DAT_145a62818;
extern BSFixedString DAT_145a62820;
extern BSFixedString DAT_145a62828;
extern BSFixedString DAT_145a62830;
extern BSFixedString DAT_145a62838;
extern BSFixedString DAT_145a62840;
extern BSFixedString DAT_145a62848;
extern BSFixedString DAT_145a62850;
extern BSFixedString DAT_145a62858;
extern BSFixedString DAT_145a62860;
extern BSFixedString DAT_145a62868;
extern BSFixedString DAT_145a62870;
extern BSFixedString DAT_145a62878;
extern BSFixedString DAT_145a62880;
extern BSFixedString DAT_145a62888;
extern BSFixedString DAT_145a62890;
extern BSFixedString DAT_145a62898;
extern BSFixedString DAT_145a628a0;
extern BSFixedString DAT_145a628a8;
extern const char DAT_142d16da4[];
extern uint32_t DAT_145a621c8;
extern uint32_t DAT_145a621d8;
extern uint32_t DAT_145a62228;
extern uint32_t DAT_145a62238;
extern uint32_t DAT_145a62248;
extern uint32_t DAT_145a62268;
extern uint32_t DAT_145a62278;
extern uint32_t DAT_145a62298;
extern uint32_t DAT_145a622a8;
extern uint32_t DAT_145a622c8;
extern uint32_t DAT_145a622f8;
extern uint32_t DAT_145a62328;
extern uint32_t DAT_145a62338;
extern uint32_t DAT_145a62348;
extern uint32_t DAT_145a62358;
extern uint32_t DAT_145a62388;
extern uint32_t DAT_145a62398;
extern uint32_t DAT_145a623a8;
extern uint32_t DAT_145a623b8;
extern uint32_t DAT_145a623c8;
void FUN_142bc9760();
void FUN_142bc9770();
void FUN_142bc97c0();
void FUN_142bc97d0();
void FUN_142bc97e0();
void FUN_142bc9810();
void FUN_142bc9820();
void FUN_142bc9830();
void FUN_142bc9860();
void FUN_142bc9880();
void FUN_142bc98b0();
void FUN_142bc98e0();
void FUN_142bc98f0();
void FUN_142bc9970();
void FUN_142bc9980();
void FUN_142bc99b0();
void FUN_142bc99c0();
void FUN_142bc99d0();
void FUN_142bc99e0();
void FUN_142bc9a00();
void FUN_142bc9ee0();

static inline void InstallName(BSFixedString& destination, BSFixedString& name,
                               uint32_t& initialized, const char* text, void (*cleanup)())
{
    if (!(initialized & 1)) {
        initialized |= 1;
        FUN_141b41d40(&name, text);
        FUN_142936bcc(cleanup);
    }
    FUN_141b41d70(&destination, &name);
}

int FUN_142a7dbc0()
{
    InstallName(DAT_145a62810, DAT_145a621d0, DAT_145a621d8, DAT_142d16da4, FUN_142bc9770);
    InstallName(DAT_145a62818, DAT_145a62390, DAT_145a62398, "VATS", FUN_142bc99c0);
    InstallName(DAT_145a62820, DAT_145a623a0, DAT_145a623a8, "VATSPlayback", FUN_142bc99d0);
    InstallName(DAT_145a62828, DAT_145a62220, DAT_145a62228, "ContainerMode", FUN_142bc97c0);
    InstallName(DAT_145a62830, DAT_145a62240, DAT_145a62248, "DialogueMode", FUN_142bc97e0);
    InstallName(DAT_145a62838, DAT_145a62230, DAT_145a62238, "DialogueCameraMode", FUN_142bc97d0);
    InstallName(DAT_145a62840, DAT_145a621c0, DAT_145a621c8, "ActivateTypeMode", FUN_142bc9760);
    InstallName(DAT_145a62848, DAT_145a62350, DAT_145a62358, "SitWaitMode", FUN_142bc9980);
    InstallName(DAT_145a62850, DAT_145a623b0, DAT_145a623b8, "VertibirdMode", FUN_142bc99e0);
    InstallName(DAT_145a62858, DAT_145a62380, DAT_145a62388, "TerminalMode", FUN_142bc99b0);
    InstallName(DAT_145a62860, DAT_145a622f0, DAT_145a622f8, "MovementDisabled", FUN_142bc98b0);
    InstallName(DAT_145a62868, DAT_145a622c0, DAT_145a622c8, "LockpickingMode", FUN_142bc9880);
    InstallName(DAT_145a62870, DAT_145a62330, DAT_145a62338, "PowerArmor", FUN_142bc98f0);
    InstallName(DAT_145a62878, DAT_145a622a0, DAT_145a622a8, "IronSights", FUN_142bc9860);
    InstallName(DAT_145a62880, DAT_145a62340, DAT_145a62348, "ScopeMenu", FUN_142bc9970);
    InstallName(DAT_145a62888, DAT_145a623c0, DAT_145a623c8, "WorkshopMode", FUN_142bc9a00);
    InstallName(DAT_145a62890, DAT_145a62270, DAT_145a62278, "Holotape", FUN_142bc9820);
    InstallName(DAT_145a62898, DAT_145a62320, DAT_145a62328, "Pipboy", FUN_142bc98e0);
    InstallName(DAT_145a628a0, DAT_145a62260, DAT_145a62268, "FurnitureEnterExit", FUN_142bc9810);
    InstallName(DAT_145a628a8, DAT_145a62290, DAT_145a62298, "InsideMemory", FUN_142bc9830);
    return FUN_142936bcc(FUN_142bc9ee0);
}
}   // namespace f4m_142a7dbc0

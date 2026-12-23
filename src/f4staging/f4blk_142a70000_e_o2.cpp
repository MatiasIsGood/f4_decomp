// src/f4staging/f4blk_142a70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x142a7e140
namespace f4m_142a7e140 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9f20();
extern FixedString DAT_145a62430[9];

extern FixedString DAT_145a62330;
extern unsigned DAT_145a62338;
extern void FUN_142bc98f0();

extern FixedString DAT_145a621c0;
extern unsigned DAT_145a621c8;
extern void FUN_142bc9760();

extern FixedString DAT_145a62240;
extern unsigned DAT_145a62248;
extern void FUN_142bc97e0();

extern FixedString DAT_145a62270;
extern unsigned DAT_145a62278;
extern void FUN_142bc9820();

extern FixedString DAT_145a622f0;
extern unsigned DAT_145a622f8;
extern void FUN_142bc98b0();

extern FixedString DAT_145a62320;
extern unsigned DAT_145a62328;
extern void FUN_142bc98e0();

extern FixedString DAT_145a622a0;
extern unsigned DAT_145a622a8;
extern void FUN_142bc9860();

extern FixedString DAT_145a623b0;
extern unsigned DAT_145a623b8;
extern void FUN_142bc99e0();

extern FixedString DAT_145a62260;
extern unsigned DAT_145a62268;
extern void FUN_142bc9810();

void FUN_142a7e140()
{
    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        FUN_141b41d40(&DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(&DAT_145a62430[0], &DAT_145a62330);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a62430[1], &DAT_145a621c0);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a62430[2], &DAT_145a62240);

    if (!(DAT_145a62278 & 1)) {
        DAT_145a62278 |= 1;
        FUN_141b41d40(&DAT_145a62270, "Holotape");
        FUN_142936bcc(FUN_142bc9820);
    }
    FUN_141b41d70(&DAT_145a62430[3], &DAT_145a62270);

    if (!(DAT_145a622f8 & 1)) {
        DAT_145a622f8 |= 1;
        FUN_141b41d40(&DAT_145a622f0, "MovementDisabled");
        FUN_142936bcc(FUN_142bc98b0);
    }
    FUN_141b41d70(&DAT_145a62430[4], &DAT_145a622f0);

    if (!(DAT_145a62328 & 1)) {
        DAT_145a62328 |= 1;
        FUN_141b41d40(&DAT_145a62320, "Pipboy");
        FUN_142936bcc(FUN_142bc98e0);
    }
    FUN_141b41d70(&DAT_145a62430[5], &DAT_145a62320);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a62430[6], &DAT_145a622a0);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a62430[7], &DAT_145a623b0);

    if (!(DAT_145a62268 & 1)) {
        DAT_145a62268 |= 1;
        FUN_141b41d40(&DAT_145a62260, "FurnitureEnterExit");
        FUN_142936bcc(FUN_142bc9810);
    }
    FUN_141b41d70(&DAT_145a62430[8], &DAT_145a62260);

    FUN_142936bcc(FUN_142bc9f20);
}
}   // namespace f4m_142a7e140

// @f4 0x142a7e3d0
namespace f4m_142a7e3d0 {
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
extern BSFixedString DAT_145a628b0;
extern BSFixedString DAT_145a628b8;
extern BSFixedString DAT_145a628c0;
extern BSFixedString DAT_145a628c8;
extern BSFixedString DAT_145a628d0;
extern BSFixedString DAT_145a628d8;
extern BSFixedString DAT_145a628e0;
extern BSFixedString DAT_145a628e8;
extern BSFixedString DAT_145a628f0;
extern BSFixedString DAT_145a628f8;
extern BSFixedString DAT_145a62900;
extern BSFixedString DAT_145a62908;
extern BSFixedString DAT_145a62910;
extern BSFixedString DAT_145a62918;
extern BSFixedString DAT_145a62920;
extern BSFixedString DAT_145a62928;
extern BSFixedString DAT_145a62930;
extern BSFixedString DAT_145a62938;
extern BSFixedString DAT_145a62940;
extern BSFixedString DAT_145a62948;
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
void FUN_142bc9f60();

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

int FUN_142a7e3d0()
{
    InstallName(DAT_145a628b0, DAT_145a621d0, DAT_145a621d8, DAT_142d16da4, FUN_142bc9770);
    InstallName(DAT_145a628b8, DAT_145a62390, DAT_145a62398, "VATS", FUN_142bc99c0);
    InstallName(DAT_145a628c0, DAT_145a623a0, DAT_145a623a8, "VATSPlayback", FUN_142bc99d0);
    InstallName(DAT_145a628c8, DAT_145a62220, DAT_145a62228, "ContainerMode", FUN_142bc97c0);
    InstallName(DAT_145a628d0, DAT_145a62240, DAT_145a62248, "DialogueMode", FUN_142bc97e0);
    InstallName(DAT_145a628d8, DAT_145a62230, DAT_145a62238, "DialogueCameraMode", FUN_142bc97d0);
    InstallName(DAT_145a628e0, DAT_145a621c0, DAT_145a621c8, "ActivateTypeMode", FUN_142bc9760);
    InstallName(DAT_145a628e8, DAT_145a62350, DAT_145a62358, "SitWaitMode", FUN_142bc9980);
    InstallName(DAT_145a628f0, DAT_145a623b0, DAT_145a623b8, "VertibirdMode", FUN_142bc99e0);
    InstallName(DAT_145a628f8, DAT_145a62380, DAT_145a62388, "TerminalMode", FUN_142bc99b0);
    InstallName(DAT_145a62900, DAT_145a622f0, DAT_145a622f8, "MovementDisabled", FUN_142bc98b0);
    InstallName(DAT_145a62908, DAT_145a622c0, DAT_145a622c8, "LockpickingMode", FUN_142bc9880);
    InstallName(DAT_145a62910, DAT_145a62330, DAT_145a62338, "PowerArmor", FUN_142bc98f0);
    InstallName(DAT_145a62918, DAT_145a622a0, DAT_145a622a8, "IronSights", FUN_142bc9860);
    InstallName(DAT_145a62920, DAT_145a62340, DAT_145a62348, "ScopeMenu", FUN_142bc9970);
    InstallName(DAT_145a62928, DAT_145a623c0, DAT_145a623c8, "WorkshopMode", FUN_142bc9a00);
    InstallName(DAT_145a62930, DAT_145a62270, DAT_145a62278, "Holotape", FUN_142bc9820);
    InstallName(DAT_145a62938, DAT_145a62320, DAT_145a62328, "Pipboy", FUN_142bc98e0);
    InstallName(DAT_145a62940, DAT_145a62260, DAT_145a62268, "FurnitureEnterExit", FUN_142bc9810);
    InstallName(DAT_145a62948, DAT_145a62290, DAT_145a62298, "InsideMemory", FUN_142bc9830);
    return FUN_142936bcc(FUN_142bc9f60);
}
}   // namespace f4m_142a7e3d0

// @f4 0x142a7e950
namespace f4m_142a7e950 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9fa0();

extern FixedString DAT_145a62b90[10];

extern FixedString DAT_145a621d0;
extern unsigned DAT_145a621d8;
extern void FUN_142bc9770();

extern FixedString DAT_145a621c0;
extern unsigned DAT_145a621c8;
extern void FUN_142bc9760();

extern FixedString DAT_145a62350;
extern unsigned DAT_145a62358;
extern void FUN_142bc9980();

extern FixedString DAT_145a623b0;
extern unsigned DAT_145a623b8;
extern void FUN_142bc99e0();

extern FixedString DAT_145a62240;
extern unsigned DAT_145a62248;
extern void FUN_142bc97e0();

extern FixedString DAT_145a62390;
extern unsigned DAT_145a62398;
extern void FUN_142bc99c0();

extern FixedString DAT_145a622a0;
extern unsigned DAT_145a622a8;
extern void FUN_142bc9860();

extern FixedString DAT_145a62340;
extern unsigned DAT_145a62348;
extern void FUN_142bc9970();

extern FixedString DAT_145a62320;
extern unsigned DAT_145a62328;
extern void FUN_142bc98e0();

extern FixedString DAT_145a623c0;
extern unsigned DAT_145a623c8;
extern void FUN_142bc9a00();

void FUN_142a7e950()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a62b90[0], &DAT_145a621d0);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a62b90[1], &DAT_145a621c0);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a62b90[2], &DAT_145a62350);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a62b90[3], &DAT_145a623b0);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a62b90[4], &DAT_145a62240);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        FUN_141b41d40(&DAT_145a62390, "VATS");
        FUN_142936bcc(FUN_142bc99c0);
    }
    FUN_141b41d70(&DAT_145a62b90[5], &DAT_145a62390);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a62b90[6], &DAT_145a622a0);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a62b90[7], &DAT_145a62340);

    if (!(DAT_145a62328 & 1)) {
        DAT_145a62328 |= 1;
        FUN_141b41d40(&DAT_145a62320, "Pipboy");
        FUN_142936bcc(FUN_142bc98e0);
    }
    FUN_141b41d70(&DAT_145a62b90[8], &DAT_145a62320);

    if (!(DAT_145a623c8 & 1)) {
        DAT_145a623c8 |= 1;
        FUN_141b41d40(&DAT_145a623c0, "WorkshopMode");
        FUN_142936bcc(FUN_142bc9a00);
    }
    FUN_141b41d70(&DAT_145a62b90[9], &DAT_145a623c0);

    FUN_142936bcc(FUN_142bc9fa0);
}
}   // namespace f4m_142a7e950

// @f4 0x142a7ec20
namespace f4m_142a7ec20 {
extern int DAT_145a621c8;
extern int DAT_145a621d8;
extern int DAT_145a622a8;
extern int DAT_145a62338;
extern int DAT_145a62348;
extern unsigned char DAT_145a621c0[];
extern unsigned char DAT_145a621d0[];
extern unsigned char DAT_145a622a0[];
extern unsigned char DAT_145a62330[];
extern unsigned char DAT_145a62340[];
extern unsigned char DAT_145a62408[];
extern unsigned char DAT_145a62410[];
extern unsigned char DAT_145a62418[];
extern unsigned char DAT_145a62420[];
extern unsigned char DAT_145a62428[];
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41d70(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142bc9760();
void FUN_142bc9770();
void FUN_142bc9860();
void FUN_142bc98f0();
void FUN_142bc9970();
void FUN_142bc9fe0();

void FUN_142a7ec20()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        FUN_141b41d40(DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(DAT_145a62408, DAT_145a621d0);
    if ((DAT_145a621c8 & 1) == 0)
    {
        DAT_145a621c8 = DAT_145a621c8 | 1;
        FUN_141b41d40(DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(DAT_145a62410, DAT_145a621c0);
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        FUN_141b41d40(DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(DAT_145a62418, DAT_145a62330);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        FUN_141b41d40(DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(DAT_145a62420, DAT_145a622a0);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        FUN_141b41d40(DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(DAT_145a62428, DAT_145a62340);
    FUN_142936bcc(FUN_142bc9fe0);
}
}   // namespace f4m_142a7ec20

// @f4 0x142a7ed90
namespace f4m_142a7ed90 {
// Builds the table of interface mode names (MovementDisabled, DialogueMode, VATS, ...): each name is a function-local static string
// (constructed once, destroyed at exit) copied into its slot, and the table itself is destroyed at exit.

extern const char DAT_142d16da4[];
extern BSFixedString DAT_145a621d0;
extern uint32_t DAT_145a621d8;
void FUN_142bc9770();
extern BSFixedString DAT_145a622f0;
extern uint32_t DAT_145a622f8;
void FUN_142bc98b0();
extern BSFixedString DAT_145a62200;
extern uint32_t DAT_145a62208;
void FUN_142bc97a0();
extern BSFixedString DAT_145a62210;
extern uint32_t DAT_145a62218;
void FUN_142bc97b0();
extern BSFixedString DAT_145a62240;
extern uint32_t DAT_145a62248;
void FUN_142bc97e0();
extern BSFixedString DAT_145a62230;
extern uint32_t DAT_145a62238;
void FUN_142bc97d0();
extern BSFixedString DAT_145a621c0;
extern uint32_t DAT_145a621c8;
void FUN_142bc9760();
extern BSFixedString DAT_145a62350;
extern uint32_t DAT_145a62358;
void FUN_142bc9980();
extern BSFixedString DAT_145a623b0;
extern uint32_t DAT_145a623b8;
void FUN_142bc99e0();
extern BSFixedString DAT_145a62390;
extern uint32_t DAT_145a62398;
void FUN_142bc99c0();
extern BSFixedString DAT_145a62330;
extern uint32_t DAT_145a62338;
void FUN_142bc98f0();
extern BSFixedString DAT_145a622a0;
extern uint32_t DAT_145a622a8;
void FUN_142bc9860();
extern BSFixedString DAT_145a62340;
extern uint32_t DAT_145a62348;
void FUN_142bc9970();
extern BSFixedString DAT_145a62290;
extern uint32_t DAT_145a62298;
void FUN_142bc9830();
extern BSFixedString DAT_145a62260;
extern uint32_t DAT_145a62268;
void FUN_142bc9810();
extern BSFixedString DAT_145a62670[15];

BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
BSFixedString* FUN_141b41d70(BSFixedString* string, const BSFixedString* other);
int FUN_142936bcc(void (*function)());
void FUN_142bca020();

int FUN_142a7ed90()
{
    if (!(DAT_145a621d8 & 1))
    {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, DAT_142d16da4);
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a62670[0], &DAT_145a621d0);
    if (!(DAT_145a622f8 & 1))
    {
        DAT_145a622f8 |= 1;
        FUN_141b41d40(&DAT_145a622f0, "MovementDisabled");
        FUN_142936bcc(FUN_142bc98b0);
    }
    FUN_141b41d70(&DAT_145a62670[1], &DAT_145a622f0);
    if (!(DAT_145a62208 & 1))
    {
        DAT_145a62208 |= 1;
        FUN_141b41d40(&DAT_145a62200, "CharGen_Init");
        FUN_142936bcc(FUN_142bc97a0);
    }
    FUN_141b41d70(&DAT_145a62670[2], &DAT_145a62200);
    if (!(DAT_145a62218 & 1))
    {
        DAT_145a62218 |= 1;
        FUN_141b41d40(&DAT_145a62210, "CharGen_WalkingToVault");
        FUN_142936bcc(FUN_142bc97b0);
    }
    FUN_141b41d70(&DAT_145a62670[3], &DAT_145a62210);
    if (!(DAT_145a62248 & 1))
    {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a62670[4], &DAT_145a62240);
    if (!(DAT_145a62238 & 1))
    {
        DAT_145a62238 |= 1;
        FUN_141b41d40(&DAT_145a62230, "DialogueCameraMode");
        FUN_142936bcc(FUN_142bc97d0);
    }
    FUN_141b41d70(&DAT_145a62670[5], &DAT_145a62230);
    if (!(DAT_145a621c8 & 1))
    {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a62670[6], &DAT_145a621c0);
    if (!(DAT_145a62358 & 1))
    {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a62670[7], &DAT_145a62350);
    if (!(DAT_145a623b8 & 1))
    {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a62670[8], &DAT_145a623b0);
    if (!(DAT_145a62398 & 1))
    {
        DAT_145a62398 |= 1;
        FUN_141b41d40(&DAT_145a62390, "VATS");
        FUN_142936bcc(FUN_142bc99c0);
    }
    FUN_141b41d70(&DAT_145a62670[9], &DAT_145a62390);
    if (!(DAT_145a62338 & 1))
    {
        DAT_145a62338 |= 1;
        FUN_141b41d40(&DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(&DAT_145a62670[10], &DAT_145a62330);
    if (!(DAT_145a622a8 & 1))
    {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a62670[11], &DAT_145a622a0);
    if (!(DAT_145a62348 & 1))
    {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a62670[12], &DAT_145a62340);
    if (!(DAT_145a62298 & 1))
    {
        DAT_145a62298 |= 1;
        FUN_141b41d40(&DAT_145a62290, "InsideMemory");
        FUN_142936bcc(FUN_142bc9830);
    }
    FUN_141b41d70(&DAT_145a62670[13], &DAT_145a62290);
    if (!(DAT_145a62268 & 1))
    {
        DAT_145a62268 |= 1;
        FUN_141b41d40(&DAT_145a62260, "FurnitureEnterExit");
        FUN_142936bcc(FUN_142bc9810);
    }
    FUN_141b41d70(&DAT_145a62670[14], &DAT_145a62260);
    return FUN_142936bcc(FUN_142bca020);
}
}   // namespace f4m_142a7ed90

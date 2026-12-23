// src/f4staging/f4blk_142a70000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a7c1e0
namespace f4m_142a7c1e0 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9c60();

extern FixedString DAT_145a62be0[14];

extern FixedString DAT_145a621d0;
extern unsigned DAT_145a621d8;
extern void FUN_142bc9770();

extern FixedString DAT_145a62390;
extern unsigned DAT_145a62398;
extern void FUN_142bc99c0();

extern FixedString DAT_145a623a0;
extern unsigned DAT_145a623a8;
extern void FUN_142bc99d0();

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

extern FixedString DAT_145a62230;
extern unsigned DAT_145a62238;
extern void FUN_142bc97d0();

extern FixedString DAT_145a62380;
extern unsigned DAT_145a62388;
extern void FUN_142bc99b0();

extern FixedString DAT_145a62330;
extern unsigned DAT_145a62338;
extern void FUN_142bc98f0();

extern FixedString DAT_145a622a0;
extern unsigned DAT_145a622a8;
extern void FUN_142bc9860();

extern FixedString DAT_145a62340;
extern unsigned DAT_145a62348;
extern void FUN_142bc9970();

extern FixedString DAT_145a62280;
extern unsigned DAT_145a62288;
extern void FUN_142bc9840();

extern FixedString DAT_145a623c0;
extern unsigned DAT_145a623c8;
extern void FUN_142bc9a00();

void FUN_142a7c1e0()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a62be0[0], &DAT_145a621d0);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        FUN_141b41d40(&DAT_145a62390, "VATS");
        FUN_142936bcc(FUN_142bc99c0);
    }
    FUN_141b41d70(&DAT_145a62be0[1], &DAT_145a62390);

    if (!(DAT_145a623a8 & 1)) {
        DAT_145a623a8 |= 1;
        FUN_141b41d40(&DAT_145a623a0, "VATSPlayback");
        FUN_142936bcc(FUN_142bc99d0);
    }
    FUN_141b41d70(&DAT_145a62be0[2], &DAT_145a623a0);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a62be0[3], &DAT_145a621c0);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a62be0[4], &DAT_145a62350);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a62be0[5], &DAT_145a623b0);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a62be0[6], &DAT_145a62240);

    if (!(DAT_145a62238 & 1)) {
        DAT_145a62238 |= 1;
        FUN_141b41d40(&DAT_145a62230, "DialogueCameraMode");
        FUN_142936bcc(FUN_142bc97d0);
    }
    FUN_141b41d70(&DAT_145a62be0[7], &DAT_145a62230);

    if (!(DAT_145a62388 & 1)) {
        DAT_145a62388 |= 1;
        FUN_141b41d40(&DAT_145a62380, "TerminalMode");
        FUN_142936bcc(FUN_142bc99b0);
    }
    FUN_141b41d70(&DAT_145a62be0[8], &DAT_145a62380);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        FUN_141b41d40(&DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(&DAT_145a62be0[9], &DAT_145a62330);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a62be0[10], &DAT_145a622a0);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a62be0[11], &DAT_145a62340);

    if (!(DAT_145a62288 & 1)) {
        DAT_145a62288 |= 1;
        FUN_141b41d40(&DAT_145a62280, "InspectMode");
        FUN_142936bcc(FUN_142bc9840);
    }
    FUN_141b41d70(&DAT_145a62be0[12], &DAT_145a62280);

    if (!(DAT_145a623c8 & 1)) {
        DAT_145a623c8 |= 1;
        FUN_141b41d40(&DAT_145a623c0, "WorkshopMode");
        FUN_142936bcc(FUN_142bc9a00);
    }
    FUN_141b41d70(&DAT_145a62be0[13], &DAT_145a623c0);

    FUN_142936bcc(FUN_142bc9c60);
}
}   // namespace f4m_142a7c1e0

// @f4 0x142a7c5c0
namespace f4m_142a7c5c0 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9ca0();
extern FixedString DAT_145a62a00[9];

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

extern FixedString DAT_145a62330;
extern unsigned DAT_145a62338;
extern void FUN_142bc98f0();

void FUN_142a7c5c0()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a62a00[0], &DAT_145a621d0);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a62a00[1], &DAT_145a621c0);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a62a00[2], &DAT_145a62350);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a62a00[3], &DAT_145a623b0);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a62a00[4], &DAT_145a62240);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        FUN_141b41d40(&DAT_145a62390, "VATS");
        FUN_142936bcc(FUN_142bc99c0);
    }
    FUN_141b41d70(&DAT_145a62a00[5], &DAT_145a62390);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a62a00[6], &DAT_145a622a0);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a62a00[7], &DAT_145a62340);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        FUN_141b41d40(&DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(&DAT_145a62a00[8], &DAT_145a62330);

    FUN_142936bcc(FUN_142bc9ca0);
}
}   // namespace f4m_142a7c5c0

// @f4 0x142a7c850
namespace f4m_142a7c850 {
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
extern unsigned char DAT_145a62998[];
extern unsigned char DAT_145a629a0[];
extern unsigned char DAT_145a629a8[];
extern unsigned char DAT_145a629b0[];
extern unsigned char DAT_145a629b8[];
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41d70(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142bc9760();
void FUN_142bc9770();
void FUN_142bc9860();
void FUN_142bc98f0();
void FUN_142bc9970();
void FUN_142bc9ce0();

void FUN_142a7c850()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        FUN_141b41d40(DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(DAT_145a62998, DAT_145a621d0);
    if ((DAT_145a621c8 & 1) == 0)
    {
        DAT_145a621c8 = DAT_145a621c8 | 1;
        FUN_141b41d40(DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(DAT_145a629a0, DAT_145a621c0);
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        FUN_141b41d40(DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(DAT_145a629a8, DAT_145a62330);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        FUN_141b41d40(DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(DAT_145a629b0, DAT_145a622a0);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        FUN_141b41d40(DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(DAT_145a629b8, DAT_145a62340);
    FUN_142936bcc(FUN_142bc9ce0);
}
}   // namespace f4m_142a7c850

// @f4 0x142a7c9c0
namespace f4m_142a7c9c0 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9d20();
extern FixedString DAT_145a627c0[10];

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

extern FixedString DAT_145a62330;
extern unsigned DAT_145a62338;
extern void FUN_142bc98f0();

extern FixedString DAT_145a622a0;
extern unsigned DAT_145a622a8;
extern void FUN_142bc9860();

extern FixedString DAT_145a62340;
extern unsigned DAT_145a62348;
extern void FUN_142bc9970();

extern FixedString DAT_145a62210;
extern unsigned DAT_145a62218;
extern void FUN_142bc97b0();

extern FixedString DAT_145a62290;
extern unsigned DAT_145a62298;
extern void FUN_142bc9830();

extern FixedString DAT_145a623c0;
extern unsigned DAT_145a623c8;
extern void FUN_142bc9a00();

void FUN_142a7c9c0()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a627c0[0], &DAT_145a621d0);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a627c0[1], &DAT_145a621c0);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a627c0[2], &DAT_145a62350);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a627c0[3], &DAT_145a623b0);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        FUN_141b41d40(&DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(&DAT_145a627c0[4], &DAT_145a62330);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a627c0[5], &DAT_145a622a0);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a627c0[6], &DAT_145a62340);

    if (!(DAT_145a62218 & 1)) {
        DAT_145a62218 |= 1;
        FUN_141b41d40(&DAT_145a62210, "CharGen_WalkingToVault");
        FUN_142936bcc(FUN_142bc97b0);
    }
    FUN_141b41d70(&DAT_145a627c0[7], &DAT_145a62210);

    if (!(DAT_145a62298 & 1)) {
        DAT_145a62298 |= 1;
        FUN_141b41d40(&DAT_145a62290, "InsideMemory");
        FUN_142936bcc(FUN_142bc9830);
    }
    FUN_141b41d70(&DAT_145a627c0[8], &DAT_145a62290);

    if (!(DAT_145a623c8 & 1)) {
        DAT_145a623c8 |= 1;
        FUN_141b41d40(&DAT_145a623c0, "WorkshopMode");
        FUN_142936bcc(FUN_142bc9a00);
    }
    FUN_141b41d70(&DAT_145a627c0[9], &DAT_145a623c0);

    FUN_142936bcc(FUN_142bc9d20);
}
}   // namespace f4m_142a7c9c0

// @f4 0x142a7cc90
namespace f4m_142a7cc90 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9d60();
extern FixedString DAT_145a62a70[8];

extern FixedString DAT_145a621c0;
extern unsigned DAT_145a621c8;
extern void FUN_142bc9760();

extern FixedString DAT_145a621d0;
extern unsigned DAT_145a621d8;
extern void FUN_142bc9770();

extern FixedString DAT_145a62240;
extern unsigned DAT_145a62248;
extern void FUN_142bc97e0();

extern FixedString DAT_145a622a0;
extern unsigned DAT_145a622a8;
extern void FUN_142bc9860();

extern FixedString DAT_145a62340;
extern unsigned DAT_145a62348;
extern void FUN_142bc9970();

extern FixedString DAT_145a62350;
extern unsigned DAT_145a62358;
extern void FUN_142bc9980();

extern FixedString DAT_145a62390;
extern unsigned DAT_145a62398;
extern void FUN_142bc99c0();

extern FixedString DAT_145a623b0;
extern unsigned DAT_145a623b8;
extern void FUN_142bc99e0();

void FUN_142a7cc90()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a62a70[0], &DAT_145a621d0);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a62a70[1], &DAT_145a621c0);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a62a70[2], &DAT_145a62350);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a62a70[3], &DAT_145a623b0);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a62a70[4], &DAT_145a62240);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        FUN_141b41d40(&DAT_145a62390, "VATS");
        FUN_142936bcc(FUN_142bc99c0);
    }
    FUN_141b41d70(&DAT_145a62a70[5], &DAT_145a62390);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a62a70[6], &DAT_145a622a0);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a62a70[7], &DAT_145a62340);

    FUN_142936bcc(FUN_142bc9d60);
}
}   // namespace f4m_142a7cc90

// @f4 0x142a7ced0
namespace f4m_142a7ced0 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9da0();
extern FixedString DAT_145a624b0[8];

extern FixedString DAT_145a621c0;
extern unsigned DAT_145a621c8;
extern void FUN_142bc9760();

extern FixedString DAT_145a621d0;
extern unsigned DAT_145a621d8;
extern void FUN_142bc9770();

extern FixedString DAT_145a62240;
extern unsigned DAT_145a62248;
extern void FUN_142bc97e0();

extern FixedString DAT_145a622a0;
extern unsigned DAT_145a622a8;
extern void FUN_142bc9860();

extern FixedString DAT_145a62340;
extern unsigned DAT_145a62348;
extern void FUN_142bc9970();

extern FixedString DAT_145a62350;
extern unsigned DAT_145a62358;
extern void FUN_142bc9980();

extern FixedString DAT_145a62390;
extern unsigned DAT_145a62398;
extern void FUN_142bc99c0();

extern FixedString DAT_145a623b0;
extern unsigned DAT_145a623b8;
extern void FUN_142bc99e0();

void FUN_142a7ced0()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a624b0[0], &DAT_145a621d0);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a624b0[1], &DAT_145a621c0);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a624b0[2], &DAT_145a62350);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a624b0[3], &DAT_145a623b0);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a624b0[4], &DAT_145a62240);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        FUN_141b41d40(&DAT_145a62390, "VATS");
        FUN_142936bcc(FUN_142bc99c0);
    }
    FUN_141b41d70(&DAT_145a624b0[5], &DAT_145a62390);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a624b0[6], &DAT_145a622a0);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a624b0[7], &DAT_145a62340);

    FUN_142936bcc(FUN_142bc9da0);
}
}   // namespace f4m_142a7ced0

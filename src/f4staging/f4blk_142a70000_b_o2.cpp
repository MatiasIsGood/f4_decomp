// src/f4staging/f4blk_142a70000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a7b0b0
namespace f4m_142a7b0b0 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9a50();
extern FixedString DAT_145a62700[10];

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

extern FixedString DAT_145a62200;
extern unsigned DAT_145a62208;
extern void FUN_142bc97a0();

extern FixedString DAT_145a62210;
extern unsigned DAT_145a62218;
extern void FUN_142bc97b0();

extern FixedString DAT_145a62290;
extern unsigned DAT_145a62298;
extern void FUN_142bc9830();

void FUN_142a7b0b0()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a62700[0], &DAT_145a621d0);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a62700[1], &DAT_145a621c0);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a62700[2], &DAT_145a62350);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a62700[3], &DAT_145a623b0);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        FUN_141b41d40(&DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(&DAT_145a62700[4], &DAT_145a62330);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a62700[5], &DAT_145a622a0);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a62700[6], &DAT_145a62340);

    if (!(DAT_145a62208 & 1)) {
        DAT_145a62208 |= 1;
        FUN_141b41d40(&DAT_145a62200, "CharGen_Init");
        FUN_142936bcc(FUN_142bc97a0);
    }
    FUN_141b41d70(&DAT_145a62700[7], &DAT_145a62200);

    if (!(DAT_145a62218 & 1)) {
        DAT_145a62218 |= 1;
        FUN_141b41d40(&DAT_145a62210, "CharGen_WalkingToVault");
        FUN_142936bcc(FUN_142bc97b0);
    }
    FUN_141b41d70(&DAT_145a62700[8], &DAT_145a62210);

    if (!(DAT_145a62298 & 1)) {
        DAT_145a62298 |= 1;
        FUN_141b41d40(&DAT_145a62290, "InsideMemory");
        FUN_142936bcc(FUN_142bc9830);
    }
    FUN_141b41d70(&DAT_145a62700[9], &DAT_145a62290);

    FUN_142936bcc(FUN_142bc9a50);
}
}   // namespace f4m_142a7b0b0

// @f4 0x142a7b380
namespace f4m_142a7b380 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9a90();
extern FixedString DAT_145a62950[9];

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

extern FixedString DAT_145a62330;
extern unsigned DAT_145a62338;
extern void FUN_142bc98f0();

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

void FUN_142a7b380()
{
    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a62950[0], &DAT_145a621c0);

    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a62950[1], &DAT_145a621d0);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a62950[2], &DAT_145a62240);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a62950[3], &DAT_145a622a0);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        FUN_141b41d40(&DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(&DAT_145a62950[4], &DAT_145a62330);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a62950[5], &DAT_145a62340);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a62950[6], &DAT_145a62350);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        FUN_141b41d40(&DAT_145a62390, "VATS");
        FUN_142936bcc(FUN_142bc99c0);
    }
    FUN_141b41d70(&DAT_145a62950[7], &DAT_145a62390);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a62950[8], &DAT_145a623b0);

    FUN_142936bcc(FUN_142bc9a90);
}
}   // namespace f4m_142a7b380

// @f4 0x142a7b610
namespace f4m_142a7b610 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9ad0();
extern FixedString DAT_145a629c0[8];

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

void FUN_142a7b610()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a629c0[0], &DAT_145a621d0);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a629c0[1], &DAT_145a621c0);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a629c0[2], &DAT_145a62350);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a629c0[3], &DAT_145a623b0);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a629c0[4], &DAT_145a62240);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        FUN_141b41d40(&DAT_145a62390, "VATS");
        FUN_142936bcc(FUN_142bc99c0);
    }
    FUN_141b41d70(&DAT_145a629c0[5], &DAT_145a62390);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a629c0[6], &DAT_145a622a0);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a629c0[7], &DAT_145a62340);

    FUN_142936bcc(FUN_142bc9ad0);
}
}   // namespace f4m_142a7b610

// @f4 0x142a7b850
namespace f4m_142a7b850 {
// Callees
void __fastcall FUN_141b41d40(void* dst, const char* text);  // BSFixedString ctor from const char*
void __fastcall FUN_141b41d70(void* dst, const void* src);   // BSFixedString copy ctor
void __fastcall FUN_142936bcc(void* func);                   // atexit

// Mode name literals
extern const char DAT_142d16da4[];  // "All"
extern const char DAT_142d16d90[];  // "ActivateTypeMode"
extern const char DAT_142d16e60[];  // "IronSights"
extern const char DAT_142d16dd8[];  // "CharGen_WalkingToVault"

// Mode string storage and its once-only guard
extern unsigned char DAT_145a621d0[];
extern unsigned DAT_145a621d8;
extern unsigned char DAT_145a621c0[];
extern unsigned DAT_145a621c8;
extern unsigned char DAT_145a622a0[];
extern unsigned DAT_145a622a8;
extern unsigned char DAT_145a62210[];
extern unsigned DAT_145a62218;

// Entries of the mode table this initializer fills
extern unsigned char DAT_145a627a0[];
extern unsigned char DAT_145a627a8[];
extern unsigned char DAT_145a627b0[];
extern unsigned char DAT_145a627b8[];

// Per-mode destructors registered with atexit, and the table's own destructor
extern void FUN_142bc9770(void);
extern void FUN_142bc9760(void);
extern void FUN_142bc9860(void);
extern void FUN_142bc97b0(void);
extern void FUN_142bc9b10(void);

// Dynamic initializer for the compass HUD mode table (pCompassModesA).  // src: PDB 1.10.155
void __fastcall FUN_142a7b850(void)
{
    // All
    if ((DAT_145a621d8 & 1) == 0) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(DAT_145a621d0, DAT_142d16da4);
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(DAT_145a627a0, DAT_145a621d0);

    // ActivateTypeMode
    if ((DAT_145a621c8 & 1) == 0) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(DAT_145a621c0, DAT_142d16d90);
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(DAT_145a627a8, DAT_145a621c0);

    // IronSights
    if ((DAT_145a622a8 & 1) == 0) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(DAT_145a622a0, DAT_142d16e60);
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(DAT_145a627b0, DAT_145a622a0);

    // CharGen_WalkingToVault
    if ((DAT_145a62218 & 1) == 0) {
        DAT_145a62218 |= 1;
        FUN_141b41d40(DAT_145a62210, DAT_142d16dd8);
        FUN_142936bcc(FUN_142bc97b0);
    }
    FUN_141b41d70(DAT_145a627b8, DAT_145a62210);

    // Register the table's destructor; the epilogue folds into this tail call.
    FUN_142936bcc(FUN_142bc9b10);
}
}   // namespace f4m_142a7b850

// @f4 0x142a7b980
namespace f4m_142a7b980 {
// Static initializer: sets the three camera state names ("All", "VATS", "VATSPlayback") from their lazily created
// constant strings, then registers the names' exit-time teardown.

struct BSFixedString
{
	void FUN_141b41d40(const char* a_text);             // construct from text
	void FUN_141b41d70(const BSFixedString& a_other);   // assign

	void* data;  // 00
};

int FUN_142936bcc(void (*a_func)());

extern uint32_t DAT_145a621d8;
extern BSFixedString DAT_145a621d0;
void FUN_142bc9770();
extern uint32_t DAT_145a62398;
extern BSFixedString DAT_145a62390;
void FUN_142bc99c0();
extern uint32_t DAT_145a623a8;
extern BSFixedString DAT_145a623a0;
void FUN_142bc99d0();

extern BSFixedString DAT_145a626e8;
extern BSFixedString DAT_145a626f0;
extern BSFixedString DAT_145a626f8;
void FUN_142bc9b50();

void FUN_142a7b980()
{
	uint32_t guard = DAT_145a621d8;
	if (!(guard & 1)) {
		DAT_145a621d8 = guard | 1;
		DAT_145a621d0.FUN_141b41d40("All");
		FUN_142936bcc(FUN_142bc9770);
	}
	DAT_145a626e8.FUN_141b41d70(DAT_145a621d0);

	guard = DAT_145a62398;
	if (!(guard & 1)) {
		DAT_145a62398 = guard | 1;
		DAT_145a62390.FUN_141b41d40("VATS");
		FUN_142936bcc(FUN_142bc99c0);
	}
	DAT_145a626f0.FUN_141b41d70(DAT_145a62390);

	guard = DAT_145a623a8;
	if (!(guard & 1)) {
		DAT_145a623a8 = guard | 1;
		DAT_145a623a0.FUN_141b41d40("VATSPlayback");
		FUN_142936bcc(FUN_142bc99d0);
	}
	DAT_145a626f8.FUN_141b41d70(DAT_145a623a0);

	FUN_142936bcc(FUN_142bc9b50);
}
}   // namespace f4m_142a7b980

// @f4 0x142a7ba70
namespace f4m_142a7ba70 {
// Forward declarations for callees
void __fastcall FUN_141b41d40(void* dst, const char* src);  // BSFixedString ctor from const char*
void __fastcall FUN_141b41d70(void* dst, const void* src);  // BSFixedString copy ctor
void __fastcall FUN_142936bcc(void* func);  // atexit wrapper

// String literals
extern const char DAT_142d16d90[];  // "ActivateTypeMode"
extern const char DAT_142d16da4[];  // "All"
extern const char DAT_142d16dc8[];  // "CharGen_Init"
extern const char DAT_142d16dd8[];  // "CharGen_WalkingToVault"
extern const char DAT_142d16e50[];  // "InsideMemory"
extern const char DAT_142d16e60[];  // "IronSights"
extern const char DAT_142d16ed8[];  // "PowerArmor"
extern const char DAT_142d16ef8[];  // "SitWaitMode"
extern const char DAT_142d16f50[];  // "VertibirdMode"
extern const char DAT_142d16f60[];  // "WorkshopMode"

// Guard flags
extern unsigned DAT_145a621c8;
extern unsigned DAT_145a621d8;
extern unsigned DAT_145a62208;
extern unsigned DAT_145a62218;
extern unsigned DAT_145a62298;
extern unsigned DAT_145a622a8;
extern unsigned DAT_145a62338;
extern unsigned DAT_145a62358;
extern unsigned DAT_145a623b8;
extern unsigned DAT_145a623c8;

// Local BSFixedString buffers (8 bytes each)
extern unsigned char DAT_145a621c0[];
extern unsigned char DAT_145a621d0[];
extern unsigned char DAT_145a62200[];
extern unsigned char DAT_145a62210[];
extern unsigned char DAT_145a62290[];
extern unsigned char DAT_145a622a0[];
extern unsigned char DAT_145a62330[];
extern unsigned char DAT_145a62350[];
extern unsigned char DAT_145a623b0[];
extern unsigned char DAT_145a623c0[];

// Target array entries (pCrosshairModesA)
extern unsigned char DAT_145a62540[];
extern unsigned char DAT_145a62548[];
extern unsigned char DAT_145a62550[];
extern unsigned char DAT_145a62558[];
extern unsigned char DAT_145a62560[];
extern unsigned char DAT_145a62568[];
extern unsigned char DAT_145a62570[];
extern unsigned char DAT_145a62578[];
extern unsigned char DAT_145a62580[];
extern unsigned char DAT_145a62588[];

// Destructor functions
extern void FUN_142bc9760(void);
extern void FUN_142bc9770(void);
extern void FUN_142bc97a0(void);
extern void FUN_142bc97b0(void);
extern void FUN_142bc9830(void);
extern void FUN_142bc9860(void);
extern void FUN_142bc98f0(void);
extern void FUN_142bc9980(void);
extern void FUN_142bc99e0(void);
extern void FUN_142bc9a00(void);
extern void FUN_142bc9b90(void);

void __fastcall FUN_142a7ba70(void)
{
    // All
    if ((DAT_145a621d8 & 1) == 0) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(DAT_145a621d0, DAT_142d16da4);
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(DAT_145a62540, DAT_145a621d0);

    // ActivateTypeMode
    if ((DAT_145a621c8 & 1) == 0) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(DAT_145a621c0, DAT_142d16d90);
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(DAT_145a62548, DAT_145a621c0);

    // SitWaitMode
    if ((DAT_145a62358 & 1) == 0) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(DAT_145a62350, DAT_142d16ef8);
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(DAT_145a62550, DAT_145a62350);

    // VertibirdMode
    if ((DAT_145a623b8 & 1) == 0) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(DAT_145a623b0, DAT_142d16f50);
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(DAT_145a62558, DAT_145a623b0);

    // IronSights
    if ((DAT_145a622a8 & 1) == 0) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(DAT_145a622a0, DAT_142d16e60);
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(DAT_145a62560, DAT_145a622a0);

    // PowerArmor
    if ((DAT_145a62338 & 1) == 0) {
        DAT_145a62338 |= 1;
        FUN_141b41d40(DAT_145a62330, DAT_142d16ed8);
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(DAT_145a62568, DAT_145a62330);

    // WorkshopMode
    if ((DAT_145a623c8 & 1) == 0) {
        DAT_145a623c8 |= 1;
        FUN_141b41d40(DAT_145a623c0, DAT_142d16f60);
        FUN_142936bcc(FUN_142bc9a00);
    }
    FUN_141b41d70(DAT_145a62570, DAT_145a623c0);

    // CharGen_Init
    if ((DAT_145a62208 & 1) == 0) {
        DAT_145a62208 |= 1;
        FUN_141b41d40(DAT_145a62200, DAT_142d16dc8);
        FUN_142936bcc(FUN_142bc97a0);
    }
    FUN_141b41d70(DAT_145a62578, DAT_145a62200);

    // CharGen_WalkingToVault
    if ((DAT_145a62218 & 1) == 0) {
        DAT_145a62218 |= 1;
        FUN_141b41d40(DAT_145a62210, DAT_142d16dd8);
        FUN_142936bcc(FUN_142bc97b0);
    }
    FUN_141b41d70(DAT_145a62580, DAT_145a62210);

    // InsideMemory
    if ((DAT_145a62298 & 1) == 0) {
        DAT_145a62298 |= 1;
        FUN_141b41d40(DAT_145a62290, DAT_142d16e50);
        FUN_142936bcc(FUN_142bc9830);
    }
    FUN_141b41d70(DAT_145a62588, DAT_145a62290);

    // Register atexit for the array itself (tail call)
    FUN_142936bcc(FUN_142bc9b90);
}
}   // namespace f4m_142a7ba70

// @f4 0x142a7bd40
namespace f4m_142a7bd40 {
extern int DAT_145a621d8;
extern unsigned char DAT_145a621d0[];
extern unsigned char DAT_145a62400[];
void FUN_141b41d40(void*, const char*);
void FUN_141b41d70(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bc9770();
void FUN_142bc9bd0();

void FUN_142a7bd40()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        FUN_141b41d40(DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(DAT_145a62400, DAT_145a621d0);
    FUN_142936bcc(FUN_142bc9bd0);
}
}   // namespace f4m_142a7bd40

// @f4 0x142a7bda0
namespace f4m_142a7bda0 {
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
extern unsigned char DAT_145a62a48[];
extern unsigned char DAT_145a62a50[];
extern unsigned char DAT_145a62a58[];
extern unsigned char DAT_145a62a60[];
extern unsigned char DAT_145a62a68[];
void* FUN_141b41d40(void*, const char*);
void* FUN_141b41d70(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142bc9760();
void FUN_142bc9770();
void FUN_142bc9860();
void FUN_142bc98f0();
void FUN_142bc9970();
void FUN_142bc9be0();

void FUN_142a7bda0()
{
    if ((DAT_145a621d8 & 1) == 0)
    {
        DAT_145a621d8 = DAT_145a621d8 | 1;
        FUN_141b41d40(DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(DAT_145a62a48, DAT_145a621d0);
    if ((DAT_145a621c8 & 1) == 0)
    {
        DAT_145a621c8 = DAT_145a621c8 | 1;
        FUN_141b41d40(DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(DAT_145a62a50, DAT_145a621c0);
    if ((DAT_145a62338 & 1) == 0)
    {
        DAT_145a62338 = DAT_145a62338 | 1;
        FUN_141b41d40(DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(DAT_145a62a58, DAT_145a62330);
    if ((DAT_145a622a8 & 1) == 0)
    {
        DAT_145a622a8 = DAT_145a622a8 | 1;
        FUN_141b41d40(DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(DAT_145a62a60, DAT_145a622a0);
    if ((DAT_145a62348 & 1) == 0)
    {
        DAT_145a62348 = DAT_145a62348 | 1;
        FUN_141b41d40(DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(DAT_145a62a68, DAT_145a62340);
    FUN_142936bcc(FUN_142bc9be0);
}
}   // namespace f4m_142a7bda0

// @f4 0x142a7bf10
namespace f4m_142a7bf10 {
struct FixedString { const char* value; };

extern FixedString* FUN_141b41d40(FixedString* result, const char* name);
extern FixedString* FUN_141b41d70(FixedString* result, const FixedString* source);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bc9c20();

extern FixedString DAT_145a624f0[10];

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

extern FixedString DAT_145a62330;
extern unsigned DAT_145a62338;
extern void FUN_142bc98f0();

extern FixedString DAT_145a622a0;
extern unsigned DAT_145a622a8;
extern void FUN_142bc9860();

extern FixedString DAT_145a62340;
extern unsigned DAT_145a62348;
extern void FUN_142bc9970();

void FUN_142a7bf10()
{
    if (!(DAT_145a621d8 & 1)) {
        DAT_145a621d8 |= 1;
        FUN_141b41d40(&DAT_145a621d0, "All");
        FUN_142936bcc(FUN_142bc9770);
    }
    FUN_141b41d70(&DAT_145a624f0[0], &DAT_145a621d0);

    if (!(DAT_145a621c8 & 1)) {
        DAT_145a621c8 |= 1;
        FUN_141b41d40(&DAT_145a621c0, "ActivateTypeMode");
        FUN_142936bcc(FUN_142bc9760);
    }
    FUN_141b41d70(&DAT_145a624f0[1], &DAT_145a621c0);

    if (!(DAT_145a62358 & 1)) {
        DAT_145a62358 |= 1;
        FUN_141b41d40(&DAT_145a62350, "SitWaitMode");
        FUN_142936bcc(FUN_142bc9980);
    }
    FUN_141b41d70(&DAT_145a624f0[2], &DAT_145a62350);

    if (!(DAT_145a623b8 & 1)) {
        DAT_145a623b8 |= 1;
        FUN_141b41d40(&DAT_145a623b0, "VertibirdMode");
        FUN_142936bcc(FUN_142bc99e0);
    }
    FUN_141b41d70(&DAT_145a624f0[3], &DAT_145a623b0);

    if (!(DAT_145a62248 & 1)) {
        DAT_145a62248 |= 1;
        FUN_141b41d40(&DAT_145a62240, "DialogueMode");
        FUN_142936bcc(FUN_142bc97e0);
    }
    FUN_141b41d70(&DAT_145a624f0[4], &DAT_145a62240);

    if (!(DAT_145a62398 & 1)) {
        DAT_145a62398 |= 1;
        FUN_141b41d40(&DAT_145a62390, "VATS");
        FUN_142936bcc(FUN_142bc99c0);
    }
    FUN_141b41d70(&DAT_145a624f0[5], &DAT_145a62390);

    if (!(DAT_145a623a8 & 1)) {
        DAT_145a623a8 |= 1;
        FUN_141b41d40(&DAT_145a623a0, "VATSPlayback");
        FUN_142936bcc(FUN_142bc99d0);
    }
    FUN_141b41d70(&DAT_145a624f0[6], &DAT_145a623a0);

    if (!(DAT_145a62338 & 1)) {
        DAT_145a62338 |= 1;
        FUN_141b41d40(&DAT_145a62330, "PowerArmor");
        FUN_142936bcc(FUN_142bc98f0);
    }
    FUN_141b41d70(&DAT_145a624f0[7], &DAT_145a62330);

    if (!(DAT_145a622a8 & 1)) {
        DAT_145a622a8 |= 1;
        FUN_141b41d40(&DAT_145a622a0, "IronSights");
        FUN_142936bcc(FUN_142bc9860);
    }
    FUN_141b41d70(&DAT_145a624f0[8], &DAT_145a622a0);

    if (!(DAT_145a62348 & 1)) {
        DAT_145a62348 |= 1;
        FUN_141b41d40(&DAT_145a62340, "ScopeMenu");
        FUN_142936bcc(FUN_142bc9970);
    }
    FUN_141b41d70(&DAT_145a624f0[9], &DAT_145a62340);

    FUN_142936bcc(FUN_142bc9c20);
}
}   // namespace f4m_142a7bf10

// src/f4staging/f4blk_142a90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a92010
namespace f4m_142a92010 {
extern float DAT_145a69838;
extern float DAT_145a6983c;

void FUN_142a92010()
{
    DAT_145a6983c = DAT_145a69838;
}
}   // namespace f4m_142a92010

// @f4 0x142a92030
namespace f4m_142a92030 {
extern float DAT_145a69838;
extern float DAT_145a69840;

void FUN_142a92030()
{
    DAT_145a69840 = DAT_145a69838;
}
}   // namespace f4m_142a92030

// @f4 0x142a92050
namespace f4m_142a92050 {
extern float DAT_145a6984c;
extern float DAT_145a698a0;
extern float DAT_145a698a4;
extern float DAT_145a698a8;

void FUN_142a92050()
{
	DAT_145a698a0 = DAT_145a6984c;
	DAT_145a698a4 = DAT_145a6984c;
	DAT_145a698a8 = DAT_145a6984c;
}
}   // namespace f4m_142a92050

// @f4 0x142a92080
namespace f4m_142a92080 {
extern float DAT_143785a7c;
extern float DAT_145a69890;
extern float DAT_145a69894;
extern float DAT_145a69898;

void FUN_142a92080()
{
	DAT_145a69890 = DAT_143785a7c;
	DAT_145a69894 = DAT_143785a7c;
	DAT_145a69898 = DAT_143785a7c;
}
}   // namespace f4m_142a92080

// @f4 0x142a920b0
namespace f4m_142a920b0 {
class BSFixedString;

extern BSFixedString DAT_145a698f0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3c30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a920b0()
{
    FUN_141b41d40(&DAT_145a698f0, "active");
    FUN_142936bcc(FUN_142bd3c30);
}
}   // namespace f4m_142a920b0

// @f4 0x142a920e0
namespace f4m_142a920e0 {
class BSFixedString;

extern BSFixedString DAT_145a69900;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3c40();

// src: The initializer's string literal supplies the name.
void InitializeCompletedFixedString()
{
    FUN_141b41d40(&DAT_145a69900, "completed");
    FUN_142936bcc(FUN_142bd3c40);
}
}   // namespace f4m_142a920e0

// @f4 0x142a92110
namespace f4m_142a92110 {
class BSFixedString;

extern BSFixedString DAT_145a69928;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3c50();

// src: The initializer's string literal supplies the name.
void InitializeDescFixedString()
{
    FUN_141b41d40(&DAT_145a69928, "desc");
    FUN_142936bcc(FUN_142bd3c50);
}
}   // namespace f4m_142a92110

// @f4 0x142a92140
namespace f4m_142a92140 {
class BSFixedString;

extern BSFixedString DAT_145a698f8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3c60();

// src: The initializer's string literal supplies the name.
void InitializeEnabledFixedString()
{
    FUN_141b41d40(&DAT_145a698f8, "enabled");
    FUN_142936bcc(FUN_142bd3c60);
}
}   // namespace f4m_142a92140

// @f4 0x142a92170
namespace f4m_142a92170 {
class BSFixedString;

extern BSFixedString DAT_145a69930;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3c70();

// src: The initializer's string literal supplies the name.
void InitializeFailedFixedString()
{
    FUN_141b41d40(&DAT_145a69930, "failed");
    FUN_142936bcc(FUN_142bd3c70);
}
}   // namespace f4m_142a92170

// @f4 0x142a921a0
namespace f4m_142a921a0 {
class BSFixedString;

extern BSFixedString DAT_145a698e0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3c80();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a921a0()
{
    FUN_141b41d40(&DAT_145a698e0, "formID");
    FUN_142936bcc(FUN_142bd3c80);
}
}   // namespace f4m_142a921a0

// @f4 0x142a92210
namespace f4m_142a92210 {
class BSFixedString;

extern BSFixedString DAT_145a698e8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3cf0();

// src: The initializer's string literal supplies the name.
void InitializeInstanceFixedString()
{
    FUN_141b41d40(&DAT_145a698e8, "instance");
    FUN_142936bcc(FUN_142bd3cf0);
}
}   // namespace f4m_142a92210

// @f4 0x142a92270
namespace f4m_142a92270 {
class BSFixedString;

extern BSFixedString DAT_145a69910;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3d30();

// src: The initializer's string literal supplies the name.
void InitializeObjectivesFixedString()
{
    FUN_141b41d40(&DAT_145a69910, "objectives");
    FUN_142936bcc(FUN_142bd3d30);
}
}   // namespace f4m_142a92270

// @f4 0x142a922a0
namespace f4m_142a922a0 {
class BSFixedString;

extern BSFixedString DAT_145a69938;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3d40();

// src: The initializer's string literal supplies the name.
void InitializeOrFixedString()
{
    FUN_141b41d40(&DAT_145a69938, "or");
    FUN_142936bcc(FUN_142bd3d40);
}
}   // namespace f4m_142a922a0

// @f4 0x142a922d0
namespace f4m_142a922d0 {
class BSFixedString;

extern BSFixedString DAT_145a698d8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3d50();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a922d0()
{
    FUN_141b41d40(&DAT_145a698d8, "SWFFile");
    FUN_142936bcc(FUN_142bd3d50);
}
}   // namespace f4m_142a922d0

// @f4 0x142a92300
namespace f4m_142a92300 {
class BSFixedString;

extern BSFixedString DAT_145a69920;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3d60();

// src: The initializer's string literal supplies the name.
void InitializeSortvalFixedString()
{
    FUN_141b41d40(&DAT_145a69920, "sortval");
    FUN_142936bcc(FUN_142bd3d60);
}
}   // namespace f4m_142a92300

// @f4 0x142a92330
namespace f4m_142a92330 {
class BSFixedString;

extern BSFixedString DAT_145a69918;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3d70();

// src: The initializer's string literal supplies the name.
void InitializeQuestTargetIDFixedString()
{
    FUN_141b41d40(&DAT_145a69918, "questTargetID");
    FUN_142936bcc(FUN_142bd3d70);
}
}   // namespace f4m_142a92330

// @f4 0x142a92360
namespace f4m_142a92360 {
class BSFixedString;

extern BSFixedString DAT_145a698d0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3d80();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a92360()
{
    FUN_141b41d40(&DAT_145a698d0, "text");
    FUN_142936bcc(FUN_142bd3d80);
}
}   // namespace f4m_142a92360

// @f4 0x142a92390
namespace f4m_142a92390 {
class BSFixedString;

extern BSFixedString DAT_145a69908;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3d90();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a92390()
{
    FUN_141b41d40(&DAT_145a69908, "type");
    FUN_142936bcc(FUN_142bd3d90);
}
}   // namespace f4m_142a92390

// @f4 0x142a923c0
namespace f4m_142a923c0 {
extern float DAT_145a698b8;
extern float DAT_142c494e8;
extern float DAT_145a698c4;

void FUN_142a923c0()
{
	DAT_145a698c4 = DAT_142c494e8 * DAT_145a698b8;
}
}   // namespace f4m_142a923c0

// @f4 0x142a923e0
namespace f4m_142a923e0 {
extern float DAT_143785aa8;
extern float DAT_145a698b8;

void FUN_142a923e0()
{
    DAT_145a698b8 = DAT_143785aa8;
}
}   // namespace f4m_142a923e0

// @f4 0x142a92400
namespace f4m_142a92400 {
extern unsigned char DAT_145a698b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a92400()
{
	FUN_1414a5bf0(DAT_145a698b0, 0);
}
}   // namespace f4m_142a92400

// @f4 0x142a92410
namespace f4m_142a92410 {
extern float DAT_143785adc;
extern float DAT_145a698cc;

float FUN_142a92410()
{
    DAT_145a698cc = 1.0f / DAT_143785adc;
    return 1.0f / DAT_143785adc;
}
}   // namespace f4m_142a92410

// @f4 0x142a92430
namespace f4m_142a92430 {
extern float DAT_145a698c4;
extern float DAT_145a698c8;

void FUN_142a92430()
{
    DAT_145a698c8 = DAT_145a698c4;
}
}   // namespace f4m_142a92430

// @f4 0x142a92450
namespace f4m_142a92450 {
extern float DAT_145a698b8;
extern float DAT_145a698bc;

void FUN_142a92450()
{
    DAT_145a698bc = DAT_145a698b8;
}
}   // namespace f4m_142a92450

// @f4 0x142a92470
namespace f4m_142a92470 {
extern float DAT_145a698b8;
extern float DAT_145a698c0;

void FUN_142a92470()
{
    DAT_145a698c0 = DAT_145a698b8;
}
}   // namespace f4m_142a92470

// @f4 0x142a92490
namespace f4m_142a92490 {
extern float DAT_145a698cc;
extern float DAT_145a69960;
extern float DAT_145a69964;
extern float DAT_145a69968;

void FUN_142a92490()
{
	DAT_145a69960 = DAT_145a698cc;
	DAT_145a69964 = DAT_145a698cc;
	DAT_145a69968 = DAT_145a698cc;
}
}   // namespace f4m_142a92490

// @f4 0x142a924c0
namespace f4m_142a924c0 {
extern float DAT_143785adc;
extern float DAT_145a69950;
extern float DAT_145a69954;
extern float DAT_145a69958;

void FUN_142a924c0()
{
	DAT_145a69950 = DAT_143785adc;
	DAT_145a69954 = DAT_143785adc;
	DAT_145a69958 = DAT_143785adc;
}
}   // namespace f4m_142a924c0

// @f4 0x142a924f0
namespace f4m_142a924f0 {
class BSFixedString;

extern BSFixedString DAT_145a699c0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3da0();

// src: The initializer's string literal supplies the name.
void InitializeCurrAPFixedString()
{
    FUN_141b41d40(&DAT_145a699c0, "CurrAP");
    FUN_142936bcc(FUN_142bd3da0);
}
}   // namespace f4m_142a924f0

// @f4 0x142a92520
namespace f4m_142a92520 {
class BSFixedString;

extern BSFixedString DAT_145a69a30;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3db0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a92520()
{
    FUN_141b41d40(&DAT_145a69a30, "CurrentHPGain");
    FUN_142936bcc(FUN_142bd3db0);
}
}   // namespace f4m_142a92520

// @f4 0x142a92550
namespace f4m_142a92550 {
class BSFixedString;

extern BSFixedString DAT_145a69990;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3dc0();

// src: The initializer's string literal supplies the name.
void InitializeCurrHPFixedString()
{
    FUN_141b41d40(&DAT_145a69990, "CurrHP");
    FUN_142936bcc(FUN_142bd3dc0);
}
}   // namespace f4m_142a92550

// @f4 0x142a92580
namespace f4m_142a92580 {
class BSFixedString;

extern BSFixedString DAT_145a699f0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3dd0();

// src: The initializer's string literal supplies the name.
void InitializeDateDayFixedString()
{
    FUN_141b41d40(&DAT_145a699f0, "DateDay");
    FUN_142936bcc(FUN_142bd3dd0);
}
}   // namespace f4m_142a92580

// @f4 0x142a925b0
namespace f4m_142a925b0 {
class BSFixedString;

extern BSFixedString DAT_145a699e8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3de0();

// src: The initializer's string literal supplies the name.
void InitializeDateMonthFixedString()
{
    FUN_141b41d40(&DAT_145a699e8, "DateMonth");
    FUN_142936bcc(FUN_142bd3de0);
}
}   // namespace f4m_142a925b0

// @f4 0x142a925e0
namespace f4m_142a925e0 {
class BSFixedString;

extern BSFixedString DAT_145a699f8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3df0();

// src: The initializer's string literal supplies the name.
void InitializeDateYearFixedString()
{
    FUN_141b41d40(&DAT_145a699f8, "DateYear");
    FUN_142936bcc(FUN_142bd3df0);
}
}   // namespace f4m_142a925e0

// @f4 0x142a92610
namespace f4m_142a92610 {
class BSFixedString;

extern BSFixedString DAT_145a699d8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3e00();

// src: The initializer's string literal supplies the name.
void InitializeXPProgressPctFixedString()
{
    FUN_141b41d40(&DAT_145a699d8, "XPProgressPct");
    FUN_142936bcc(FUN_142bd3e00);
}
}   // namespace f4m_142a92610

// @f4 0x142a92640
namespace f4m_142a92640 {
class BSFixedString;

extern BSFixedString DAT_145a699b0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3e10();

// src: The initializer's string literal supplies the name.
void InitializeCapsFixedString()
{
    FUN_141b41d40(&DAT_145a699b0, "Caps");
    FUN_142936bcc(FUN_142bd3e10);
}
}   // namespace f4m_142a92640

// @f4 0x142a92700
namespace f4m_142a92700 {
class BSFixedString;

extern BSFixedString DAT_145a699a0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3e80();

// src: The initializer's string literal supplies the name.
void InitializeCurrWeightFixedString()
{
    FUN_141b41d40(&DAT_145a699a0, "CurrWeight");
    FUN_142936bcc(FUN_142bd3e80);
}
}   // namespace f4m_142a92700

// @f4 0x142a92730
namespace f4m_142a92730 {
class BSFixedString;

extern BSFixedString DAT_145a699d0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3e90();

// src: The initializer's string literal supplies the name.
void InitializeXPLevelFixedString()
{
    FUN_141b41d40(&DAT_145a699d0, "XPLevel");
    FUN_142936bcc(FUN_142bd3e90);
}
}   // namespace f4m_142a92730

// @f4 0x142a92760
namespace f4m_142a92760 {
class BSFixedString;

extern BSFixedString DAT_145a699c8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3ea0();

// src: The initializer's string literal supplies the name.
void InitializeMaxAPFixedString()
{
    FUN_141b41d40(&DAT_145a699c8, "MaxAP");
    FUN_142936bcc(FUN_142bd3ea0);
}
}   // namespace f4m_142a92760

// @f4 0x142a92790
namespace f4m_142a92790 {
class BSFixedString;

extern BSFixedString DAT_145a69998;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3eb0();

// src: The initializer's string literal supplies the name.
void InitializeMaxHPFixedString()
{
    FUN_141b41d40(&DAT_145a69998, "MaxHP");
    FUN_142936bcc(FUN_142bd3eb0);
}
}   // namespace f4m_142a92790

// @f4 0x142a927c0
namespace f4m_142a927c0 {
class BSFixedString;

extern BSFixedString DAT_145a699a8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3ec0();

// src: The initializer's string literal supplies the name.
void InitializeMaxWeightFixedString()
{
    FUN_141b41d40(&DAT_145a699a8, "MaxWeight");
    FUN_142936bcc(FUN_142bd3ec0);
}
}   // namespace f4m_142a927c0

// @f4 0x142a92820
namespace f4m_142a92820 {
class BSFixedString;

extern BSFixedString DAT_145a699b8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3f00();

// src: The initializer's string literal supplies the name.
void InitializePerkPointsFixedString()
{
    FUN_141b41d40(&DAT_145a699b8, "PerkPoints");
    FUN_142936bcc(FUN_142bd3f00);
}
}   // namespace f4m_142a92820

// @f4 0x142a92850
namespace f4m_142a92850 {
class BSFixedString;

extern BSFixedString DAT_145a699e0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3f10();

// src: The initializer's string literal supplies the name.
void InitializePlayerNameFixedString()
{
    FUN_141b41d40(&DAT_145a699e0, "PlayerName");
    FUN_142936bcc(FUN_142bd3f10);
}
}   // namespace f4m_142a92850

// @f4 0x142a92880
namespace f4m_142a92880 {
class BSFixedString;

extern BSFixedString DAT_145a69a18;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3f20();

// src: The initializer's string literal supplies the name.
void InitializeSlotResistsFixedString()
{
    FUN_141b41d40(&DAT_145a69a18, "SlotResists");
    FUN_142936bcc(FUN_142bd3f20);
}
}   // namespace f4m_142a92880

// @f4 0x142a928b0
namespace f4m_142a928b0 {
class BSFixedString;

extern BSFixedString DAT_145a69a00;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3f30();

// src: The initializer's string literal supplies the name.
void InitializeTimeHourFixedString()
{
    FUN_141b41d40(&DAT_145a69a00, "TimeHour");
    FUN_142936bcc(FUN_142bd3f30);
}
}   // namespace f4m_142a928b0

// @f4 0x142a928e0
namespace f4m_142a928e0 {
class BSFixedString;

extern BSFixedString DAT_145a69a08;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3f40();

// src: The initializer's string literal supplies the name.
void InitializeTotalDamagesFixedString()
{
    FUN_141b41d40(&DAT_145a69a08, "TotalDamages");
    FUN_142936bcc(FUN_142bd3f40);
}
}   // namespace f4m_142a928e0

// @f4 0x142a92910
namespace f4m_142a92910 {
class BSFixedString;

extern BSFixedString DAT_145a69a10;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd3f50();

// src: The initializer's string literal supplies the name.
void InitializeTotalResistsFixedString()
{
    FUN_141b41d40(&DAT_145a69a10, "TotalResists");
    FUN_142936bcc(FUN_142bd3f50);
}
}   // namespace f4m_142a92910

// @f4 0x142a92940
namespace f4m_142a92940 {
class BSFixedString;

extern BSFixedString DAT_145a69a20;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3f60();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a92940()
{
    FUN_141b41d40(&DAT_145a69a20, "type");
    FUN_142936bcc(FUN_142bd3f60);
}
}   // namespace f4m_142a92940

// @f4 0x142a92970
namespace f4m_142a92970 {
class BSFixedString;

extern BSFixedString DAT_145a69a28;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd3f70();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a92970()
{
    FUN_141b41d40(&DAT_145a69a28, "value");
    FUN_142936bcc(FUN_142bd3f70);
}
}   // namespace f4m_142a92970

// @f4 0x142a929a0
namespace f4m_142a929a0 {
extern float DAT_145a69978;
extern float DAT_142c494e8;
extern float DAT_145a69984;

void FUN_142a929a0()
{
	DAT_145a69984 = DAT_142c494e8 * DAT_145a69978;
}
}   // namespace f4m_142a929a0

// @f4 0x142a929c0
namespace f4m_142a929c0 {
extern float DAT_143785b68;
extern float DAT_145a69978;

void FUN_142a929c0()
{
    DAT_145a69978 = DAT_143785b68;
}
}   // namespace f4m_142a929c0

// @f4 0x142a929e0
namespace f4m_142a929e0 {
extern unsigned char DAT_145a69970[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a929e0()
{
	FUN_1414a5bf0(DAT_145a69970, 0);
}
}   // namespace f4m_142a929e0

// @f4 0x142a929f0
namespace f4m_142a929f0 {
extern float DAT_143785b9c;
extern float DAT_145a6998c;

float FUN_142a929f0()
{
    DAT_145a6998c = 1.0f / DAT_143785b9c;
    return 1.0f / DAT_143785b9c;
}
}   // namespace f4m_142a929f0

// @f4 0x142a92a10
namespace f4m_142a92a10 {
extern float DAT_145a69984;
extern float DAT_145a69988;

void FUN_142a92a10()
{
    DAT_145a69988 = DAT_145a69984;
}
}   // namespace f4m_142a92a10

// @f4 0x142a92a30
namespace f4m_142a92a30 {
extern float DAT_145a69978;
extern float DAT_145a6997c;

void FUN_142a92a30()
{
    DAT_145a6997c = DAT_145a69978;
}
}   // namespace f4m_142a92a30

// @f4 0x142a92a50
namespace f4m_142a92a50 {
extern float DAT_145a69978;
extern float DAT_145a69980;

void FUN_142a92a50()
{
    DAT_145a69980 = DAT_145a69978;
}
}   // namespace f4m_142a92a50

// @f4 0x142a92a70
namespace f4m_142a92a70 {
extern float DAT_145a6998c;
extern float DAT_145a69a50;
extern float DAT_145a69a54;
extern float DAT_145a69a58;

void FUN_142a92a70()
{
	DAT_145a69a50 = DAT_145a6998c;
	DAT_145a69a54 = DAT_145a6998c;
	DAT_145a69a58 = DAT_145a6998c;
}
}   // namespace f4m_142a92a70

// @f4 0x142a92aa0
namespace f4m_142a92aa0 {
extern float DAT_143785b9c;
extern float DAT_145a69a40;
extern float DAT_145a69a44;
extern float DAT_145a69a48;

void FUN_142a92aa0()
{
	DAT_145a69a40 = DAT_143785b9c;
	DAT_145a69a44 = DAT_143785b9c;
	DAT_145a69a48 = DAT_143785b9c;
}
}   // namespace f4m_142a92aa0

// @f4 0x142a92ad0
namespace f4m_142a92ad0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd3f80();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a92ad0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd3f80);
}
}   // namespace f4m_142a92ad0

// @f4 0x142a92b00
namespace f4m_142a92b00 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a92b00()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a92b00

// @f4 0x142a92b10
namespace f4m_142a92b10 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a92b10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a92b10

// @f4 0x142a92b60
namespace f4m_142a92b60 {
void FUN_142936bcc(void (*)());
void FUN_142bd3fe0();

void FUN_142a92b60()
{
    FUN_142936bcc(FUN_142bd3fe0);
}
}   // namespace f4m_142a92b60

// @f4 0x142a92b70
namespace f4m_142a92b70 {
void FUN_142936bcc(void (*)());
void FUN_142bd3ff0();

void FUN_142a92b70()
{
    FUN_142936bcc(FUN_142bd3ff0);
}
}   // namespace f4m_142a92b70

// @f4 0x142a92b80
namespace f4m_142a92b80 {
void FUN_142936bcc(void (*)());
void FUN_142bd4000();

void FUN_142a92b80()
{
    FUN_142936bcc(FUN_142bd4000);
}
}   // namespace f4m_142a92b80

// @f4 0x142a92b90
namespace f4m_142a92b90 {
extern float DAT_145a69ae8;
extern float DAT_142c494e8;
extern float DAT_145a69af4;

void FUN_142a92b90()
{
	DAT_145a69af4 = DAT_142c494e8 * DAT_145a69ae8;
}
}   // namespace f4m_142a92b90

// @f4 0x142a92bb0
namespace f4m_142a92bb0 {
extern float DAT_143785f50;
extern float DAT_145a69ae8;

void FUN_142a92bb0()
{
    DAT_145a69ae8 = DAT_143785f50;
}
}   // namespace f4m_142a92bb0

// @f4 0x142a92bd0
namespace f4m_142a92bd0 {
extern unsigned char DAT_145a69ae0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a92bd0()
{
	FUN_1414a5bf0(DAT_145a69ae0, 0);
}
}   // namespace f4m_142a92bd0

// @f4 0x142a92be0
namespace f4m_142a92be0 {
extern float DAT_143785f84;
extern float DAT_145a69afc;

float FUN_142a92be0()
{
    DAT_145a69afc = 1.0f / DAT_143785f84;
    return 1.0f / DAT_143785f84;
}
}   // namespace f4m_142a92be0

// @f4 0x142a92c00
namespace f4m_142a92c00 {
extern float DAT_145a69af4;
extern float DAT_145a69af8;

void FUN_142a92c00()
{
    DAT_145a69af8 = DAT_145a69af4;
}
}   // namespace f4m_142a92c00

// @f4 0x142a92d00
namespace f4m_142a92d00 {
extern float DAT_145a69ae8;
extern float DAT_145a69aec;

void FUN_142a92d00()
{
    DAT_145a69aec = DAT_145a69ae8;
}
}   // namespace f4m_142a92d00

// @f4 0x142a92d20
namespace f4m_142a92d20 {
extern float DAT_145a69ae8;
extern float DAT_145a69af0;

void FUN_142a92d20()
{
    DAT_145a69af0 = DAT_145a69ae8;
}
}   // namespace f4m_142a92d20

// @f4 0x142a92d40
namespace f4m_142a92d40 {
extern float DAT_145a69afc;
extern float DAT_145a69b10;
extern float DAT_145a69b14;
extern float DAT_145a69b18;

void FUN_142a92d40()
{
	DAT_145a69b10 = DAT_145a69afc;
	DAT_145a69b14 = DAT_145a69afc;
	DAT_145a69b18 = DAT_145a69afc;
}
}   // namespace f4m_142a92d40

// @f4 0x142a92d70
namespace f4m_142a92d70 {
extern float DAT_143785f84;
extern float DAT_145a69b00;
extern float DAT_145a69b04;
extern float DAT_145a69b08;

void FUN_142a92d70()
{
	DAT_145a69b00 = DAT_143785f84;
	DAT_145a69b04 = DAT_143785f84;
	DAT_145a69b08 = DAT_143785f84;
}
}   // namespace f4m_142a92d70

// @f4 0x142a92da0
namespace f4m_142a92da0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd40a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a92da0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd40a0);
}
}   // namespace f4m_142a92da0

// @f4 0x142a92dd0
namespace f4m_142a92dd0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a92dd0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a92dd0

// @f4 0x142a92de0
namespace f4m_142a92de0 {
void FUN_142936bcc(void (*)());
void FUN_142bd4100();

void FUN_142a92de0()
{
    FUN_142936bcc(FUN_142bd4100);
}
}   // namespace f4m_142a92de0

// @f4 0x142a92df0
namespace f4m_142a92df0 {
void FUN_142936bcc(void (*)());
void FUN_142bd4110();

void FUN_142a92df0()
{
    FUN_142936bcc(FUN_142bd4110);
}
}   // namespace f4m_142a92df0

// @f4 0x142a92e00
namespace f4m_142a92e00 {
// Registers the static singleton at DAT_142bd4120 with its constructor routine.
void FUN_142936bcc(void* object);
extern char DAT_142bd4120;

void FUN_142a92e00()
{
    FUN_142936bcc(&DAT_142bd4120);
}
}   // namespace f4m_142a92e00

// @f4 0x142a92e10
namespace f4m_142a92e10 {
class BSFixedString;

extern BSFixedString DAT_145a69b68;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd4130();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a92e10()
{
    FUN_141b41d40(&DAT_145a69b68, "Description");
    FUN_142936bcc(FUN_142bd4130);
}
}   // namespace f4m_142a92e10

// @f4 0x142a92e40
namespace f4m_142a92e40 {
class BSFixedString;

extern BSFixedString DAT_145a69b60;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd4140();

// src: The initializer's string literal supplies the name.
void InitializeModifierFixedString()
{
    FUN_141b41d40(&DAT_145a69b60, "Modifier");
    FUN_142936bcc(FUN_142bd4140);
}
}   // namespace f4m_142a92e40

// @f4 0x142a92e70
namespace f4m_142a92e70 {
class BSFixedString;

extern BSFixedString DAT_145a69b50;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd4150();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a92e70()
{
    FUN_141b41d40(&DAT_145a69b50, "Name");
    FUN_142936bcc(FUN_142bd4150);
}
}   // namespace f4m_142a92e70

// @f4 0x142a92ea0
namespace f4m_142a92ea0 {
extern void* DAT_145a69b70;
extern void* DAT_145a69b78;
extern void* DAT_145a69b80;
extern void* DAT_145a69b88;
extern void* DAT_145a69b90;
extern void* DAT_145a69b98;
extern void* DAT_145a69ba0;
void* FUN_14006b1f0();

void FUN_142a92ea0()
{
    void* ptr1 = FUN_14006b1f0();
    DAT_145a69b70 = *(void**)((uint8_t*)ptr1 + 0x248);
    void* ptr2 = FUN_14006b1f0();
    DAT_145a69b78 = *(void**)((uint8_t*)ptr2 + 0x170);
    void* ptr3 = FUN_14006b1f0();
    DAT_145a69b80 = *(void**)((uint8_t*)ptr3 + 0xc0);
    void* ptr4 = FUN_14006b1f0();
    DAT_145a69b88 = *(void**)((uint8_t*)ptr4 + 0x88);
    void* ptr5 = FUN_14006b1f0();
    DAT_145a69b90 = *(void**)((uint8_t*)ptr5 + 0x100);
    void* ptr6 = FUN_14006b1f0();
    DAT_145a69b98 = *(void**)((uint8_t*)ptr6 + 0x18);
    void* ptr7 = FUN_14006b1f0();
    DAT_145a69ba0 = *(void**)((uint8_t*)ptr7 + 0x140);
}
}   // namespace f4m_142a92ea0

// @f4 0x142a92f30
namespace f4m_142a92f30 {
class BSFixedString;

extern BSFixedString DAT_145a69b58;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bd4160();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142a92f30()
{
    FUN_141b41d40(&DAT_145a69b58, "Value");
    FUN_142936bcc(FUN_142bd4160);
}
}   // namespace f4m_142a92f30

// @f4 0x142a92f60
namespace f4m_142a92f60 {
extern float DAT_145a69b38;
extern float DAT_142c494e8;
extern float DAT_145a69b44;

void FUN_142a92f60()
{
	DAT_145a69b44 = DAT_142c494e8 * DAT_145a69b38;
}
}   // namespace f4m_142a92f60

// @f4 0x142a92f80
namespace f4m_142a92f80 {
extern float DAT_143785fb8;
extern float DAT_145a69b38;

void FUN_142a92f80()
{
    DAT_145a69b38 = DAT_143785fb8;
}
}   // namespace f4m_142a92f80

// @f4 0x142a92fa0
namespace f4m_142a92fa0 {
extern unsigned char DAT_145a69b30[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a92fa0()
{
	FUN_1414a5bf0(DAT_145a69b30, 0);
}
}   // namespace f4m_142a92fa0

// @f4 0x142a92fb0
namespace f4m_142a92fb0 {
extern unsigned char DAT_143785ff0[];
void FUN_140d3e560(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd4170();

void FUN_142a92fb0()
{
    FUN_140d3e560(DAT_143785ff0);
    FUN_142936bcc(FUN_142bd4170);
}
}   // namespace f4m_142a92fb0

// @f4 0x142a92fd0
namespace f4m_142a92fd0 {
extern float DAT_143785fec;
extern float DAT_145a69b4c;

float FUN_142a92fd0()
{
    DAT_145a69b4c = 1.0f / DAT_143785fec;
    return 1.0f / DAT_143785fec;
}
}   // namespace f4m_142a92fd0

// @f4 0x142a92ff0
namespace f4m_142a92ff0 {
extern float DAT_145a69b44;
extern float DAT_145a69b48;

void FUN_142a92ff0()
{
    DAT_145a69b48 = DAT_145a69b44;
}
}   // namespace f4m_142a92ff0

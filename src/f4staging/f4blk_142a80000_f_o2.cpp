// src/f4staging/f4blk_142a80000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a8f020
namespace f4m_142a8f020 {
class BSFixedString;

extern BSFixedString DAT_145a69458;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd26c0();

// src: The initializer's string literal supplies the name.
void InitializeHolotapePlayingFixedString()
{
    FUN_141b41d40(&DAT_145a69458, "HolotapePlaying");
    FUN_142936bcc(FUN_142bd26c0);
}
}   // namespace f4m_142a8f020

// @f4 0x142a8f0a0
namespace f4m_142a8f0a0 {
class BSFixedString;

extern BSFixedString DAT_145a69450;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd26d0();

// src: The initializer's string literal supplies the name.
void InitializeInvComponentsFixedString()
{
    FUN_141b41d40(&DAT_145a69450, "InvComponents");
    FUN_142936bcc(FUN_142bd26d0);
}
}   // namespace f4m_142a8f0a0

// @f4 0x142a8f0d0
namespace f4m_142a8f0d0 {
class BSFixedString;

extern BSFixedString DAT_145a69488;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd26e0();

// src: The initializer's string literal supplies the name.
void InitializeIsLegendaryFixedString()
{
    FUN_141b41d40(&DAT_145a69488, "isLegendary");
    FUN_142936bcc(FUN_142bd26e0);
}
}   // namespace f4m_142a8f0d0

// @f4 0x142a8f100
namespace f4m_142a8f100 {
class BSFixedString;

extern BSFixedString DAT_145a69490;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd26f0();

// src: The initializer's string literal supplies the name.
void InitializeIsPowerArmorItemFixedString()
{
    FUN_141b41d40(&DAT_145a69490, "isPowerArmorItem");
    FUN_142936bcc(FUN_142bd26f0);
}
}   // namespace f4m_142a8f100

// @f4 0x142a8f130
namespace f4m_142a8f130 {
struct BSFixedString;
extern BSFixedString DAT_145a693f0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bd2700();
int FUN_142936bcc(void (*function)());

// Builds the global "$acc" string and schedules its release.  src: STRING "$acc"
int FUN_142a8f130()
{
    FUN_141b42740(&DAT_145a693f0, "$acc");
    return FUN_142936bcc(FUN_142bd2700);
}
}   // namespace f4m_142a8f130

// @f4 0x142a8f160
namespace f4m_142a8f160 {
struct BSFixedString;
extern BSFixedString DAT_145a69400;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bd2710();
int FUN_142936bcc(void (*function)());

// Builds the global "$speed" string and schedules its release.  src: STRING "$speed"
int FUN_142a8f160()
{
    FUN_141b42740(&DAT_145a69400, "$speed");
    return FUN_142936bcc(FUN_142bd2710);
}
}   // namespace f4m_142a8f160

// @f4 0x142a8f190
namespace f4m_142a8f190 {
// Interned engine string (BSFixedString).
struct FixedString
{
    const char* data;
};

extern FixedString DAT_145a69438;

void FUN_141b42740(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bd2720();

// Static initialiser: interns "$charge" and schedules its release at exit.
void FUN_142a8f190()
{
    FUN_141b42740(&DAT_145a69438, "$charge");
    FUN_142936bcc(DAT_142bd2720);
}
}   // namespace f4m_142a8f190

// @f4 0x142a8f1c0
namespace f4m_142a8f1c0 {
struct BSFixedString;
extern BSFixedString DAT_145a69410;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bd2730();
int FUN_142936bcc(void (*function)());

// Builds the global "$dmg" string and schedules its release.  src: STRING "$dmg"
int FUN_142a8f1c0()
{
    FUN_141b42740(&DAT_145a69410, "$dmg");
    return FUN_142936bcc(FUN_142bd2730);
}
}   // namespace f4m_142a8f1c0

// @f4 0x142a8f1f0
namespace f4m_142a8f1f0 {
struct BSFixedString;
extern BSFixedString DAT_145a69430;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bd2740();
int FUN_142936bcc(void (*function)());

// Builds the global "$dr" string and schedules its release.  src: STRING "$dr"
int FUN_142a8f1f0()
{
    FUN_141b42740(&DAT_145a69430, "$dr");
    return FUN_142936bcc(FUN_142bd2740);
}
}   // namespace f4m_142a8f1f0

// @f4 0x142a8f220
namespace f4m_142a8f220 {
struct BSFixedString;
extern BSFixedString DAT_145a69428;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bd2750();
int FUN_142936bcc(void (*function)());

// Builds the global "$HP" string and schedules its release.  src: STRING "$HP"
int FUN_142a8f220()
{
    FUN_141b42740(&DAT_145a69428, "$HP");
    return FUN_142936bcc(FUN_142bd2750);
}
}   // namespace f4m_142a8f220

// @f4 0x142a8f250
namespace f4m_142a8f250 {
extern const char DAT_142d22820[];     // "$health"
extern unsigned char DAT_145a69420[];  // ItemCardHealthKeySC fixed string

void FUN_141b42740(__int64, __int64);  // BSFixedStringCS::BSFixedStringCS(const char*)  // src: PDB 1.10.155
__int64 FUN_142936bcc(__int64);        // register an atexit callback
void FUN_142bd2760();                  // dynamic atexit destructor for ItemCardHealthKeySC  // src: PDB 1.10.155

// dynamic initializer for 'PipboyInventoryData::ItemCardHealthKeySC'  // src: PDB 1.10.155
__int64 FUN_142a8f250()
{
	FUN_141b42740((__int64)DAT_145a69420, (__int64)DAT_142d22820);
	return FUN_142936bcc((__int64)FUN_142bd2760);
}
}   // namespace f4m_142a8f250

// @f4 0x142a8f280
namespace f4m_142a8f280 {
class BSFixedString;

extern BSFixedString DAT_145a69388;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2770();

// src: The initializer's string literal supplies the name.
void InitializeItemCardInfoListFixedString()
{
    FUN_141b41d40(&DAT_145a69388, "itemCardInfoList");
    FUN_142936bcc(FUN_142bd2770);
}
}   // namespace f4m_142a8f280

// @f4 0x142a8f2b0
namespace f4m_142a8f2b0 {
struct BSFixedString;
extern BSFixedString DAT_145a693f8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bd2780();
int FUN_142936bcc(void (*function)());

// Builds the global "$rng" string and schedules its release.  src: STRING "$rng"
int FUN_142a8f2b0()
{
    FUN_141b42740(&DAT_145a693f8, "$rng");
    return FUN_142936bcc(FUN_142bd2780);
}
}   // namespace f4m_142a8f2b0

// @f4 0x142a8f2e0
namespace f4m_142a8f2e0 {
struct BSFixedString;
extern BSFixedString DAT_145a69418;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bd2790();
int FUN_142936bcc(void (*function)());

// Builds the global "%u/%u" string and schedules its release.  src: STRING "%u/%u"
int FUN_142a8f2e0()
{
    FUN_141b42740(&DAT_145a69418, "%u/%u");
    return FUN_142936bcc(FUN_142bd2790);
}
}   // namespace f4m_142a8f2e0

// @f4 0x142a8f310
namespace f4m_142a8f310 {
struct BSFixedString;
extern BSFixedString DAT_145a69408;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bd27a0();
int FUN_142936bcc(void (*function)());

// Builds the global "$ROF" string and schedules its release.  src: STRING "$ROF"
int FUN_142a8f310()
{
    FUN_141b42740(&DAT_145a69408, "$ROF");
    return FUN_142936bcc(FUN_142bd27a0);
}
}   // namespace f4m_142a8f310

// @f4 0x142a8f340
namespace f4m_142a8f340 {
struct BSFixedString;
extern BSFixedString DAT_145a693e8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bd27b0();
int FUN_142936bcc(void (*function)());

// Builds the global "$val" string and schedules its release.  src: STRING "$val"
int FUN_142a8f340()
{
    FUN_141b42740(&DAT_145a693e8, "$val");
    return FUN_142936bcc(FUN_142bd27b0);
}
}   // namespace f4m_142a8f340

// @f4 0x142a8f370
namespace f4m_142a8f370 {
struct BSFixedString;
extern BSFixedString DAT_145a693e0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bd27c0();
int FUN_142936bcc(void (*function)());

// Builds the global "$wt" string and schedules its release.  src: STRING "$wt"
int FUN_142a8f370()
{
    FUN_141b42740(&DAT_145a693e0, "$wt");
    return FUN_142936bcc(FUN_142bd27c0);
}
}   // namespace f4m_142a8f370

// @f4 0x142a8f3e0
namespace f4m_142a8f3e0 {
class BSFixedString;

extern BSFixedString DAT_145a69440;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2810();

// src: The initializer's string literal supplies the name.
void InitializePaperdollSectionFixedString()
{
    FUN_141b41d40(&DAT_145a69440, "PaperdollSection");
    FUN_142936bcc(FUN_142bd2810);
}
}   // namespace f4m_142a8f3e0

// @f4 0x142a8f410
namespace f4m_142a8f410 {
class BSFixedString;

extern BSFixedString DAT_145a693b0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2820();

// src: The initializer's string literal supplies the name.
void InitializePrecisionFixedString()
{
    FUN_141b41d40(&DAT_145a693b0, "precision");
    FUN_142936bcc(FUN_142bd2820);
}
}   // namespace f4m_142a8f410

// @f4 0x142a8f440
namespace f4m_142a8f440 {
class BSFixedString;

extern BSFixedString DAT_145a694c0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2830();

// src: The initializer's string literal supplies the name.
void InitializeRadawayObjectIDIsValidFixedString()
{
    FUN_141b41d40(&DAT_145a694c0, "radawayObjectIDIsValid");
    FUN_142936bcc(FUN_142bd2830);
}
}   // namespace f4m_142a8f440

// @f4 0x142a8f470
namespace f4m_142a8f470 {
class BSFixedString;

extern BSFixedString DAT_145a694b0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2840();

// src: The initializer's string literal supplies the name.
void InitializeRadawayObjectIDFixedString()
{
    FUN_141b41d40(&DAT_145a694b0, "radawayObjectID");
    FUN_142936bcc(FUN_142bd2840);
}
}   // namespace f4m_142a8f470

// @f4 0x142a8f4a0
namespace f4m_142a8f4a0 {
class BSFixedString;

extern BSFixedString DAT_145a69478;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2850();

// src: The initializer's string literal supplies the name.
void InitializeScaleWithDurationFixedString()
{
    FUN_141b41d40(&DAT_145a69478, "scaleWithDuration");
    FUN_142936bcc(FUN_142bd2850);
}
}   // namespace f4m_142a8f4a0

// @f4 0x142a8f4d0
namespace f4m_142a8f4d0 {
class BSFixedString;

extern BSFixedString DAT_145a69498;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2860();

// src: The initializer's string literal supplies the name.
void InitializeShowAsDescriptionFixedString()
{
    FUN_141b41d40(&DAT_145a69498, "showAsDescription");
    FUN_142936bcc(FUN_142bd2860);
}
}   // namespace f4m_142a8f4d0

// @f4 0x142a8f500
namespace f4m_142a8f500 {
struct BSFixedString;
extern BSFixedString DAT_145a69470;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd2870();
int FUN_142936bcc(void (*function)());

// Builds the global "showAsPercent" string and schedules its release.  src: STRING "showAsPercent"
int FUN_142a8f500()
{
    FUN_141b41d40(&DAT_145a69470, "showAsPercent");
    return FUN_142936bcc(FUN_142bd2870);
}
}   // namespace f4m_142a8f500

// @f4 0x142a8f530
namespace f4m_142a8f530 {
class BSFixedString;

extern BSFixedString DAT_145a694c8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2880();

// src: The initializer's string literal supplies the name.
void InitializeSortModeFixedString()
{
    FUN_141b41d40(&DAT_145a694c8, "sortMode");
    FUN_142936bcc(FUN_142bd2880);
}
}   // namespace f4m_142a8f530

// @f4 0x142a8f560
namespace f4m_142a8f560 {
class BSFixedString;

extern BSFixedString DAT_145a69468;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2890();

// src: The initializer's string literal supplies the name.
void InitializeSortedIDSFixedString()
{
    FUN_141b41d40(&DAT_145a69468, "sortedIDS");
    FUN_142936bcc(FUN_142bd2890);
}
}   // namespace f4m_142a8f560

// @f4 0x142a8f590
namespace f4m_142a8f590 {
class BSFixedString;

extern BSFixedString DAT_145a69380;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd28a0();

// src: The initializer's string literal supplies the name.
void InitializeStackIDFixedString()
{
    FUN_141b41d40(&DAT_145a69380, "StackID");
    FUN_142936bcc(FUN_142bd28a0);
}
}   // namespace f4m_142a8f590

// @f4 0x142a8f5c0
namespace f4m_142a8f5c0 {
class BSFixedString;

extern BSFixedString DAT_145a694b8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd28b0();

// src: The initializer's string literal supplies the name.
void InitializeStimpakObjectIDIsValidFixedString()
{
    FUN_141b41d40(&DAT_145a694b8, "stimpakObjectIDIsValid");
    FUN_142936bcc(FUN_142bd28b0);
}
}   // namespace f4m_142a8f5c0

// @f4 0x142a8f5f0
namespace f4m_142a8f5f0 {
class BSFixedString;

extern BSFixedString DAT_145a694a8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd28c0();

// src: The initializer's string literal supplies the name.
void InitializeStimpakObjectIDFixedString()
{
    FUN_141b41d40(&DAT_145a694a8, "stimpakObjectID");
    FUN_142936bcc(FUN_142bd28c0);
}
}   // namespace f4m_142a8f5f0

// @f4 0x142a8f620
namespace f4m_142a8f620 {
class BSFixedString;

extern BSFixedString DAT_145a69360;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd28d0();

// src: The initializer's string literal supplies the name.
void InitializeTaggedForSearchFixedString()
{
    FUN_141b41d40(&DAT_145a69360, "taggedForSearch");
    FUN_142936bcc(FUN_142bd28d0);
}
}   // namespace f4m_142a8f620

// @f4 0x142a8f650
namespace f4m_142a8f650 {
struct BSFixedString;
extern BSFixedString DAT_145a69338;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd28e0();
int FUN_142936bcc(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int FUN_142a8f650()
{
    FUN_141b41d40(&DAT_145a69338, "text");
    return FUN_142936bcc(FUN_142bd28e0);
}
}   // namespace f4m_142a8f650

// @f4 0x142a8f680
namespace f4m_142a8f680 {
class BSFixedString;

extern BSFixedString DAT_145a69448;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd28f0();

// src: The initializer's string literal supplies the name.
void InitializeUnderwearTypeFixedString()
{
    FUN_141b41d40(&DAT_145a69448, "UnderwearType");
    FUN_142936bcc(FUN_142bd28f0);
}
}   // namespace f4m_142a8f680

// @f4 0x142a8f6b0
namespace f4m_142a8f6b0 {
struct BSFixedString;
extern BSFixedString DAT_145a693a8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd2900();
int FUN_142936bcc(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int FUN_142a8f6b0()
{
    FUN_141b41d40(&DAT_145a693a8, "value");
    return FUN_142936bcc(FUN_142bd2900);
}
}   // namespace f4m_142a8f6b0

// @f4 0x142a8f6e0
namespace f4m_142a8f6e0 {
class BSFixedString;

extern BSFixedString DAT_145a69460;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2910();

// src: The initializer's string literal supplies the name.
void InitializeValueTypeFixedString()
{
    FUN_141b41d40(&DAT_145a69460, "ValueType");
    FUN_142936bcc(FUN_142bd2910);
}
}   // namespace f4m_142a8f6e0

// @f4 0x142a8f710
namespace f4m_142a8f710 {
struct BSFixedString;
extern BSFixedString DAT_145a694a0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd2920();
int FUN_142936bcc(void (*function)());

// Builds the global "version" string and schedules its release.  src: STRING "version"
int FUN_142a8f710()
{
    FUN_141b41d40(&DAT_145a694a0, "version");
    return FUN_142936bcc(FUN_142bd2920);
}
}   // namespace f4m_142a8f710

// @f4 0x142a8f740
namespace f4m_142a8f740 {
extern float DAT_145a69314;
extern float DAT_145a69328;

// Derives one global setting from another at startup.
void FUN_142a8f740()
{
    DAT_145a69328 = DAT_145a69314 * 15.0f;
}
}   // namespace f4m_142a8f740

// @f4 0x142a8f760
namespace f4m_142a8f760 {
extern float DAT_143784510;
extern float DAT_145a69314;

void FUN_142a8f760()
{
    DAT_145a69314 = DAT_143784510;
}
}   // namespace f4m_142a8f760

// @f4 0x142a8f780
namespace f4m_142a8f780 {
extern unsigned char DAT_145a69318[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a8f780()
{
	FUN_1414a5bf0(DAT_145a69318, 0);
}
}   // namespace f4m_142a8f780

// @f4 0x142a8f790
namespace f4m_142a8f790 {
extern float DAT_143784544;
extern float DAT_145a69330;

// Derives one global setting from another at startup.
void FUN_142a8f790()
{
    DAT_145a69330 = 1.0f / DAT_143784544;
}
}   // namespace f4m_142a8f790

// @f4 0x142a8fa50
namespace f4m_142a8fa50 {
extern float DAT_145a69328;
extern float DAT_145a6932c;

void FUN_142a8fa50()
{
    DAT_145a6932c = DAT_145a69328;
}
}   // namespace f4m_142a8fa50

// @f4 0x142a8fa70
namespace f4m_142a8fa70 {
extern float DAT_145a69314;
extern float DAT_145a69320;

void FUN_142a8fa70()
{
    DAT_145a69320 = DAT_145a69314;
}
}   // namespace f4m_142a8fa70

// @f4 0x142a8fa90
namespace f4m_142a8fa90 {
extern float DAT_145a69314;
extern float DAT_145a69324;

void FUN_142a8fa90()
{
    DAT_145a69324 = DAT_145a69314;
}
}   // namespace f4m_142a8fa90

// @f4 0x142a8fb10
namespace f4m_142a8fb10 {
extern float DAT_145a69330;
extern float DAT_145a694e0;
extern float DAT_145a694e4;
extern float DAT_145a694e8;

// Fills three global settings from one at startup.
void FUN_142a8fb10()
{
    DAT_145a694e0 = DAT_145a69330;
    DAT_145a694e4 = DAT_145a69330;
    DAT_145a694e8 = DAT_145a69330;
}
}   // namespace f4m_142a8fb10

// @f4 0x142a8fb40
namespace f4m_142a8fb40 {
extern float DAT_143784544;
extern float DAT_145a694d0;
extern float DAT_145a694d4;
extern float DAT_145a694d8;

// Fills three global settings from one at startup.
void FUN_142a8fb40()
{
    DAT_145a694d0 = DAT_143784544;
    DAT_145a694d4 = DAT_143784544;
    DAT_145a694d8 = DAT_143784544;
}
}   // namespace f4m_142a8fb40

// @f4 0x142a8fb70
namespace f4m_142a8fb70 {
void FUN_142936bcc(void (*)());
void FUN_142bd2af0();

void FUN_142a8fb70()
{
    FUN_142936bcc(FUN_142bd2af0);
}
}   // namespace f4m_142a8fb70

// @f4 0x142a8fb80
namespace f4m_142a8fb80 {
void FUN_142936bcc(void (*)());
void FUN_142bd2b00();

void FUN_142a8fb80()
{
    FUN_142936bcc(FUN_142bd2b00);
}
}   // namespace f4m_142a8fb80

// @f4 0x142a8fb90
namespace f4m_142a8fb90 {
class BSFixedString;

extern BSFixedString DAT_145a69508;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2b10();

// src: The initializer's string literal supplies the name.
void InitializeStatArrayFixedString()
{
    FUN_141b41d40(&DAT_145a69508, "statArray");
    FUN_142936bcc(FUN_142bd2b10);
}
}   // namespace f4m_142a8fb90

// @f4 0x142a8fbc0
namespace f4m_142a8fbc0 {
struct BSFixedString;
extern BSFixedString DAT_145a69510;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd2b20();
int FUN_142936bcc(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int FUN_142a8fbc0()
{
    FUN_141b41d40(&DAT_145a69510, "text");
    return FUN_142936bcc(FUN_142bd2b20);
}
}   // namespace f4m_142a8fbc0

// @f4 0x142a8fbf0
namespace f4m_142a8fbf0 {
class BSFixedString;

extern BSFixedString DAT_145a69518;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bd2b30();

// src: The initializer's string literal supplies the name.
void InitializeShowIfZeroFixedString()
{
    FUN_141b41d40(&DAT_145a69518, "showIfZero");
    FUN_142936bcc(FUN_142bd2b30);
}
}   // namespace f4m_142a8fbf0

// @f4 0x142a8fc20
namespace f4m_142a8fc20 {
struct BSFixedString;
extern BSFixedString DAT_145a69500;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd2b40();
int FUN_142936bcc(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int FUN_142a8fc20()
{
    FUN_141b41d40(&DAT_145a69500, "text");
    return FUN_142936bcc(FUN_142bd2b40);
}
}   // namespace f4m_142a8fc20

// @f4 0x142a8fc50
namespace f4m_142a8fc50 {
struct BSFixedString;
extern BSFixedString DAT_145a69520;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bd2b50();
int FUN_142936bcc(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int FUN_142a8fc50()
{
    FUN_141b41d40(&DAT_145a69520, "value");
    return FUN_142936bcc(FUN_142bd2b50);
}
}   // namespace f4m_142a8fc50

// @f4 0x142a8fc80
namespace f4m_142a8fc80 {
struct SubgraphIdentifier; // src: PDB 1.10.155

extern SubgraphIdentifier *FUN_1414a5bf0(void *a1, int a2); // src: PDB 1.10.155
extern unsigned char DAT_145a694f0[];

SubgraphIdentifier *FUN_142a8fc80(void) // src: PDB 1.10.155
{
    return FUN_1414a5bf0(&DAT_145a694f0, 0);
}
}   // namespace f4m_142a8fc80

// @f4 0x142a8fc90
namespace f4m_142a8fc90 {
extern float DAT_143784740;
extern float DAT_145a694f8;

// Derives one global setting from another at startup.
void FUN_142a8fc90()
{
    DAT_145a694f8 = 1.0f / DAT_143784740;
}
}   // namespace f4m_142a8fc90

// @f4 0x142a8fcb0
namespace f4m_142a8fcb0 {
extern float DAT_145a694f8;
extern float DAT_145a69540;
extern float DAT_145a69544;
extern float DAT_145a69548;

// Fills three global settings from one at startup.
void FUN_142a8fcb0()
{
    DAT_145a69540 = DAT_145a694f8;
    DAT_145a69544 = DAT_145a694f8;
    DAT_145a69548 = DAT_145a694f8;
}
}   // namespace f4m_142a8fcb0

// @f4 0x142a8fce0
namespace f4m_142a8fce0 {
extern float DAT_143784740;
extern float DAT_145a69530;
extern float DAT_145a69534;
extern float DAT_145a69538;

// Fills three global settings from one at startup.
void FUN_142a8fce0()
{
    DAT_145a69530 = DAT_143784740;
    DAT_145a69534 = DAT_143784740;
    DAT_145a69538 = DAT_143784740;
}
}   // namespace f4m_142a8fce0

// @f4 0x142a8fd10
namespace f4m_142a8fd10 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd2b60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a8fd10() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd2b60);
}
}   // namespace f4m_142a8fd10

// @f4 0x142a8fd40
namespace f4m_142a8fd40 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a8fd40()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a8fd40

// @f4 0x142a8fd50
namespace f4m_142a8fd50 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a8fd50()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a8fd50

// @f4 0x142a8fda0
namespace f4m_142a8fda0 {
void FUN_142936bcc(void (*)());
void FUN_142bd2bc0();

void FUN_142a8fda0()
{
    FUN_142936bcc(FUN_142bd2bc0);
}
}   // namespace f4m_142a8fda0

// @f4 0x142a8fdb0
namespace f4m_142a8fdb0 {
void FUN_142936bcc(void (*)());
void FUN_142bd2bd0();

void FUN_142a8fdb0()
{
    FUN_142936bcc(FUN_142bd2bd0);
}
}   // namespace f4m_142a8fdb0

// @f4 0x142a8fdc0
namespace f4m_142a8fdc0 {
void FUN_142936bcc(void (*)());
void FUN_142bd2be0();

void FUN_142a8fdc0()
{
    FUN_142936bcc(FUN_142bd2be0);
}
}   // namespace f4m_142a8fdc0

// @f4 0x142a8fdd0
namespace f4m_142a8fdd0 {
void FUN_142936bcc(void (*)());
void FUN_142bd2bf0();

void FUN_142a8fdd0()
{
    FUN_142936bcc(FUN_142bd2bf0);
}
}   // namespace f4m_142a8fdd0

// @f4 0x142a8fde0
namespace f4m_142a8fde0 {
void FUN_142936bcc(void (*)());
void FUN_142bd2c00();

void FUN_142a8fde0()
{
    FUN_142936bcc(FUN_142bd2c00);
}
}   // namespace f4m_142a8fde0

// @f4 0x142a8fdf0
namespace f4m_142a8fdf0 {
extern char DAT_142bd2c10;
void FUN_142936bcc(void *object);

void FUN_142a8fdf0() { FUN_142936bcc(&DAT_142bd2c10); }
}   // namespace f4m_142a8fdf0

// @f4 0x142a8fe00
namespace f4m_142a8fe00 {
extern float DAT_145a6956c;
extern float DAT_145a69568;

// Derives one global setting from another at startup.
void FUN_142a8fe00()
{
    DAT_145a69568 = DAT_145a6956c * 15.0f;
}
}   // namespace f4m_142a8fe00

// @f4 0x142a8fe20
namespace f4m_142a8fe20 {
extern float DAT_1437847c8;
extern float DAT_145a6956c;

void FUN_142a8fe20()
{
    DAT_145a6956c = DAT_1437847c8;
}
}   // namespace f4m_142a8fe20

// @f4 0x142a8fe40
namespace f4m_142a8fe40 {
extern char DAT_145a69560;
void FUN_1414a5bf0(void *object, int value);

void FUN_142a8fe40() { FUN_1414a5bf0(&DAT_145a69560, 0); }
}   // namespace f4m_142a8fe40

// @f4 0x142a8feb0
namespace f4m_142a8feb0 {
extern float DAT_1437847fc;
extern float DAT_145a69580;

// Derives one global setting from another at startup.
void FUN_142a8feb0()
{
    DAT_145a69580 = 1.0f / DAT_1437847fc;
}
}   // namespace f4m_142a8feb0

// @f4 0x142a8fed0
namespace f4m_142a8fed0 {
extern float DAT_145a69568;
extern float DAT_145a6957c;

void FUN_142a8fed0()
{
    DAT_145a6957c = DAT_145a69568;
}
}   // namespace f4m_142a8fed0

// @f4 0x142a8fef0
namespace f4m_142a8fef0 {
extern float DAT_145a69568;
extern float DAT_145a69570;

void FUN_142a8fef0()
{
    DAT_145a69570 = DAT_145a69568;
}
}   // namespace f4m_142a8fef0

// src/f4staging/f4blk_142a80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a87000
namespace f4m_142a87000 {
extern char DAT_145a67e70;
void FUN_1414a5bf0(void *object, int value);

void FUN_142a87000() { FUN_1414a5bf0(&DAT_145a67e70, 0); }
}   // namespace f4m_142a87000

// @f4 0x142a87010
namespace f4m_142a87010 {
extern float DAT_143781244;
extern float DAT_145a67e8c;

// Derives one global setting from another at startup.
void FUN_142a87010()
{
    DAT_145a67e8c = 1.0f / DAT_143781244;
}
}   // namespace f4m_142a87010

// @f4 0x142a87030
namespace f4m_142a87030 {
extern float DAT_145a67e84;
extern float DAT_145a67e88;

void FUN_142a87030()
{
    DAT_145a67e88 = DAT_145a67e84;
}
}   // namespace f4m_142a87030

// @f4 0x142a87050
namespace f4m_142a87050 {
extern float DAT_145a67e78;
extern float DAT_145a67e7c;

void FUN_142a87050()
{
    DAT_145a67e7c = DAT_145a67e78;
}
}   // namespace f4m_142a87050

// @f4 0x142a87070
namespace f4m_142a87070 {
extern float DAT_145a67e78;
extern float DAT_145a67e80;

void FUN_142a87070()
{
    DAT_145a67e80 = DAT_145a67e78;
}
}   // namespace f4m_142a87070

// @f4 0x142a87090
namespace f4m_142a87090 {
extern float DAT_145a67e8c;
extern float DAT_145a67ea0;
extern float DAT_145a67ea4;
extern float DAT_145a67ea8;

// Fills three global settings from one at startup.
void FUN_142a87090()
{
    DAT_145a67ea0 = DAT_145a67e8c;
    DAT_145a67ea4 = DAT_145a67e8c;
    DAT_145a67ea8 = DAT_145a67e8c;
}
}   // namespace f4m_142a87090

// @f4 0x142a870c0
namespace f4m_142a870c0 {
extern float DAT_143781244;
extern float DAT_145a67e90;
extern float DAT_145a67e94;
extern float DAT_145a67e98;

// Fills three global settings from one at startup.
void FUN_142a870c0()
{
    DAT_145a67e90 = DAT_143781244;
    DAT_145a67e94 = DAT_143781244;
    DAT_145a67e98 = DAT_143781244;
}
}   // namespace f4m_142a870c0

// @f4 0x142a870f0
namespace f4m_142a870f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bce6a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a870f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bce6a0);
}
}   // namespace f4m_142a870f0

// @f4 0x142a87120
namespace f4m_142a87120 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a87120()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a87120

// @f4 0x142a87130
namespace f4m_142a87130 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a87130()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a87130

// @f4 0x142a87180
namespace f4m_142a87180 {
void FUN_142936bcc(void (*)());
void FUN_142bce700();

void FUN_142a87180()
{
    FUN_142936bcc(FUN_142bce700);
}
}   // namespace f4m_142a87180

// @f4 0x142a87190
namespace f4m_142a87190 {
void FUN_142936bcc(void (*)());
void FUN_142bce710();

void FUN_142a87190()
{
    FUN_142936bcc(FUN_142bce710);
}
}   // namespace f4m_142a87190

// @f4 0x142a871a0
namespace f4m_142a871a0 {
void FUN_142936bcc(void (*)());
void FUN_142bce720();

void FUN_142a871a0()
{
    FUN_142936bcc(FUN_142bce720);
}
}   // namespace f4m_142a871a0

// @f4 0x142a871b0
namespace f4m_142a871b0 {
void FUN_142936bcc(void (*)());
void FUN_142bce730();

void FUN_142a871b0()
{
    FUN_142936bcc(FUN_142bce730);
}
}   // namespace f4m_142a871b0

// @f4 0x142a871c0
namespace f4m_142a871c0 {
void FUN_142936bcc(void (*)());
void FUN_142bce740();

void FUN_142a871c0()
{
    FUN_142936bcc(FUN_142bce740);
}
}   // namespace f4m_142a871c0

// @f4 0x142a871d0
namespace f4m_142a871d0 {
void FUN_142936bcc(void (*)());
void FUN_142bce750();

void FUN_142a871d0()
{
    FUN_142936bcc(FUN_142bce750);
}
}   // namespace f4m_142a871d0

// @f4 0x142a871e0
namespace f4m_142a871e0 {
extern float DAT_145a67ed0;
extern float DAT_145a67edc;

// Derives one global setting from another at startup.
void FUN_142a871e0()
{
    DAT_145a67edc = DAT_145a67ed0 * 15.0f;
}
}   // namespace f4m_142a871e0

// @f4 0x142a87200
namespace f4m_142a87200 {
extern float DAT_143781300;
extern float DAT_145a67ed0;

void FUN_142a87200()
{
    DAT_145a67ed0 = DAT_143781300;
}
}   // namespace f4m_142a87200

// @f4 0x142a87220
namespace f4m_142a87220 {
extern unsigned char DAT_145a67ec8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a87220()
{
	FUN_1414a5bf0(DAT_145a67ec8, 0);
}
}   // namespace f4m_142a87220

// @f4 0x142a87230
namespace f4m_142a87230 {
extern uint32_t DAT_145a67eec;

void FUN_142a87230() { DAT_145a67eec = 0; }
}   // namespace f4m_142a87230

// @f4 0x142a87240
namespace f4m_142a87240 {
extern float DAT_143781334;
extern float DAT_145a67ee4;

// Derives one global setting from another at startup.
void FUN_142a87240()
{
    DAT_145a67ee4 = 1.0f / DAT_143781334;
}
}   // namespace f4m_142a87240

// @f4 0x142a876c0
namespace f4m_142a876c0 {
extern float DAT_145a67edc;
extern float DAT_145a67ee0;

void FUN_142a876c0()
{
    DAT_145a67ee0 = DAT_145a67edc;
}
}   // namespace f4m_142a876c0

// @f4 0x142a876e0
namespace f4m_142a876e0 {
extern float DAT_145a67ed0;
extern float DAT_145a67ed4;

void FUN_142a876e0()
{
    DAT_145a67ed4 = DAT_145a67ed0;
}
}   // namespace f4m_142a876e0

// @f4 0x142a87700
namespace f4m_142a87700 {
extern float DAT_145a67ed0;
extern float DAT_145a67ed8;

void FUN_142a87700()
{
    DAT_145a67ed8 = DAT_145a67ed0;
}
}   // namespace f4m_142a87700

// @f4 0x142a87780
namespace f4m_142a87780 {
extern float DAT_145a67ee4;
extern float DAT_145a67f30;
extern float DAT_145a67f34;
extern float DAT_145a67f38;

// Fills three global settings from one at startup.
void FUN_142a87780()
{
    DAT_145a67f30 = DAT_145a67ee4;
    DAT_145a67f34 = DAT_145a67ee4;
    DAT_145a67f38 = DAT_145a67ee4;
}
}   // namespace f4m_142a87780

// @f4 0x142a877b0
namespace f4m_142a877b0 {
extern float DAT_143781334;
extern float DAT_145a67f20;
extern float DAT_145a67f24;
extern float DAT_145a67f28;

// Fills three global settings from one at startup.
void FUN_142a877b0()
{
    DAT_145a67f20 = DAT_143781334;
    DAT_145a67f24 = DAT_143781334;
    DAT_145a67f28 = DAT_143781334;
}
}   // namespace f4m_142a877b0

// @f4 0x142a877e0
namespace f4m_142a877e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bced10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a877e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bced10);
}
}   // namespace f4m_142a877e0

// @f4 0x142a87810
namespace f4m_142a87810 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a87810()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a87810

// @f4 0x142a87820
namespace f4m_142a87820 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a87820()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a87820

// @f4 0x142a87870
namespace f4m_142a87870 {
void FUN_142936bcc(void (*)());
void FUN_142bced70();

void FUN_142a87870()
{
    FUN_142936bcc(FUN_142bced70);
}
}   // namespace f4m_142a87870

// @f4 0x142a87880
namespace f4m_142a87880 {
void FUN_142936bcc(void (*)());
void FUN_142bced80();

void FUN_142a87880()
{
    FUN_142936bcc(FUN_142bced80);
}
}   // namespace f4m_142a87880

// @f4 0x142a87890
namespace f4m_142a87890 {
void FUN_142936bcc(void (*)());
void FUN_142bced90();

void FUN_142a87890()
{
    FUN_142936bcc(FUN_142bced90);
}
}   // namespace f4m_142a87890

// @f4 0x142a878a0
namespace f4m_142a878a0 {
extern char DAT_142bceda0;
void FUN_142936bcc(void *object);

void FUN_142a878a0() { FUN_142936bcc(&DAT_142bceda0); }
}   // namespace f4m_142a878a0

// @f4 0x142a878b0
namespace f4m_142a878b0 {
void FUN_142936bcc(void (*)());
void FUN_142bcedb0();

void FUN_142a878b0()
{
    FUN_142936bcc(FUN_142bcedb0);
}
}   // namespace f4m_142a878b0

// @f4 0x142a878c0
namespace f4m_142a878c0 {
void FUN_142936bcc(void (*)());
void FUN_142bcedc0();

void FUN_142a878c0()
{
    FUN_142936bcc(FUN_142bcedc0);
}
}   // namespace f4m_142a878c0

// @f4 0x142a878d0
namespace f4m_142a878d0 {
struct BSFixedString;
extern BSFixedString DAT_145a68230;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcedd0();
int FUN_142936bcc(void (*function)());

// Builds the global "ammoCount" string and schedules its release.  src: STRING "ammoCount"
int FUN_142a878d0()
{
    FUN_141b42740(&DAT_145a68230, "ammoCount");
    return FUN_142936bcc(FUN_142bcedd0);
}
}   // namespace f4m_142a878d0

// @f4 0x142a87900
namespace f4m_142a87900 {
struct BSFixedString;
extern BSFixedString DAT_145a68228;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcede0();
int FUN_142936bcc(void (*function)());

// Builds the global "ammoText" string and schedules its release.  src: STRING "ammoText"
int FUN_142a87900()
{
    FUN_141b42740(&DAT_145a68228, "ammoText");
    return FUN_142936bcc(FUN_142bcede0);
}
}   // namespace f4m_142a87900

// @f4 0x142a87930
namespace f4m_142a87930 {
struct BSFixedString;
extern BSFixedString DAT_145a68210;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcedf0();
int FUN_142936bcc(void (*function)());

// Builds the global "canFavorite" string and schedules its release.  src: STRING "canFavorite"
int FUN_142a87930()
{
    FUN_141b42740(&DAT_145a68210, "canFavorite");
    return FUN_142936bcc(FUN_142bcedf0);
}
}   // namespace f4m_142a87930

// @f4 0x142a87960
namespace f4m_142a87960 {
struct BSFixedString;
extern BSFixedString DAT_145a681d8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcee00();
int FUN_142936bcc(void (*function)());

// Builds the global "formID" string and schedules its release.  src: STRING "formID"
int FUN_142a87960()
{
    FUN_141b42740(&DAT_145a681d8, "formID");
    return FUN_142936bcc(FUN_142bcee00);
}
}   // namespace f4m_142a87960

// @f4 0x142a87990
namespace f4m_142a87990 {
struct BSFixedString;
extern BSFixedString DAT_145a681d0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcee10();
int FUN_142936bcc(void (*function)());

// Builds the global "componentOwners" string and schedules its release.  src: STRING "componentOwners"
int FUN_142a87990()
{
    FUN_141b42740(&DAT_145a681d0, "componentOwners");
    return FUN_142936bcc(FUN_142bcee10);
}
}   // namespace f4m_142a87990

// @f4 0x142a879c0
namespace f4m_142a879c0 {
struct BSFixedString;
extern BSFixedString DAT_145a68158;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcee20();
int FUN_142936bcc(void (*function)());

// Builds the global "components" string and schedules its release.  src: STRING "components"
int FUN_142a879c0()
{
    FUN_141b42740(&DAT_145a68158, "components");
    return FUN_142936bcc(FUN_142bcee20);
}
}   // namespace f4m_142a879c0

// @f4 0x142a879f0
namespace f4m_142a879f0 {
struct BSFixedString;
extern BSFixedString DAT_145a68100;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcee30();
int FUN_142936bcc(void (*function)());

// Builds the global "count" string and schedules its release.  src: STRING "count"
int FUN_142a879f0()
{
    FUN_141b42740(&DAT_145a68100, "count");
    return FUN_142936bcc(FUN_142bcee30);
}
}   // namespace f4m_142a879f0

// @f4 0x142a87a20
namespace f4m_142a87a20 {
struct BSFixedString;
extern BSFixedString DAT_145a68148;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcee40();
int FUN_142936bcc(void (*function)());

// Builds the global "damageType" string and schedules its release.  src: STRING "damageType"
int FUN_142a87a20()
{
    FUN_141b42740(&DAT_145a68148, "damageType");
    return FUN_142936bcc(FUN_142bcee40);
}
}   // namespace f4m_142a87a20

// @f4 0x142a87a50
namespace f4m_142a87a50 {
struct BSFixedString;
extern BSFixedString DAT_145a68128;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcee50();
int FUN_142936bcc(void (*function)());

// Builds the global "diffRating" string and schedules its release.  src: STRING "diffRating"
int FUN_142a87a50()
{
    FUN_141b42740(&DAT_145a68128, "diffRating");
    return FUN_142936bcc(FUN_142bcee50);
}
}   // namespace f4m_142a87a50

// @f4 0x142a87a80
namespace f4m_142a87a80 {
struct BSFixedString;
extern BSFixedString DAT_145a68120;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcee60();
int FUN_142936bcc(void (*function)());

// Builds the global "difference" string and schedules its release.  src: STRING "difference"
int FUN_142a87a80()
{
    FUN_141b42740(&DAT_145a68120, "difference");
    return FUN_142936bcc(FUN_142bcee60);
}
}   // namespace f4m_142a87a80

// @f4 0x142a87ab0
namespace f4m_142a87ab0 {
struct BSFixedString;
extern BSFixedString DAT_145a68130;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcee70();
int FUN_142936bcc(void (*function)());

// Builds the global "duration" string and schedules its release.  src: STRING "duration"
int FUN_142a87ab0()
{
    FUN_141b42740(&DAT_145a68130, "duration");
    return FUN_142936bcc(FUN_142bcee70);
}
}   // namespace f4m_142a87ab0

// @f4 0x142a87ae0
namespace f4m_142a87ae0 {
struct BSFixedString;
extern BSFixedString DAT_145a68108;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcee80();
int FUN_142936bcc(void (*function)());

// Builds the global "equipState" string and schedules its release.  src: STRING "equipState"
int FUN_142a87ae0()
{
    FUN_141b42740(&DAT_145a68108, "equipState");
    return FUN_142936bcc(FUN_142bcee80);
}
}   // namespace f4m_142a87ae0

// @f4 0x142a87b10
namespace f4m_142a87b10 {
struct BSFixedString;
extern BSFixedString DAT_145a68208;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcee90();
int FUN_142936bcc(void (*function)());

// Builds the global "FavIconType" string and schedules its release.  src: STRING "FavIconType"
int FUN_142a87b10()
{
    FUN_141b42740(&DAT_145a68208, "FavIconType");
    return FUN_142936bcc(FUN_142bcee90);
}
}   // namespace f4m_142a87b10

// @f4 0x142a87b40
namespace f4m_142a87b40 {
struct BSFixedString;
extern BSFixedString DAT_145a68200;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bceea0();
int FUN_142936bcc(void (*function)());

// Builds the global "FavoritesList" string and schedules its release.  src: STRING "FavoritesList"
int FUN_142a87b40()
{
    FUN_141b42740(&DAT_145a68200, "FavoritesList");
    return FUN_142936bcc(FUN_142bceea0);
}
}   // namespace f4m_142a87b40

// @f4 0x142a87b70
namespace f4m_142a87b70 {
struct BSFixedString;
extern BSFixedString DAT_145a68110;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bceeb0();
int FUN_142936bcc(void (*function)());

// Builds the global "favorite" string and schedules its release.  src: STRING "favorite"
int FUN_142a87b70()
{
    FUN_141b42740(&DAT_145a68110, "favorite");
    return FUN_142936bcc(FUN_142bceeb0);
}
}   // namespace f4m_142a87b70

// @f4 0x142a87ba0
namespace f4m_142a87ba0 {
struct BSFixedString;
extern BSFixedString DAT_145a68150;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bceec0();
int FUN_142936bcc(void (*function)());

// Builds the global "filterFlag" string and schedules its release.  src: STRING "filterFlag"
int FUN_142a87ba0()
{
    FUN_141b42740(&DAT_145a68150, "filterFlag");
    return FUN_142936bcc(FUN_142bceec0);
}
}   // namespace f4m_142a87ba0

// @f4 0x142a87bd0
namespace f4m_142a87bd0 {
struct BSFixedString;
extern BSFixedString DAT_145a680f0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bceed0();
int FUN_142936bcc(void (*function)());

// Builds the global "formID" string and schedules its release.  src: STRING "formID"
int FUN_142a87bd0()
{
    FUN_141b42740(&DAT_145a680f0, "formID");
    return FUN_142936bcc(FUN_142bceed0);
}
}   // namespace f4m_142a87bd0

// @f4 0x142a87c00
namespace f4m_142a87c00 {
struct BSFixedString;
extern BSFixedString DAT_145a681e8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bceee0();
int FUN_142936bcc(void (*function)());

// Builds the global "SelectedItemHPGain" string and schedules its release.  src: STRING "SelectedItemHPGain"
int FUN_142a87c00()
{
    FUN_141b42740(&DAT_145a681e8, "SelectedItemHPGain");
    return FUN_142936bcc(FUN_142bceee0);
}
}   // namespace f4m_142a87c00

// @f4 0x142a87c30
namespace f4m_142a87c30 {
struct BSFixedString;
extern BSFixedString DAT_145a681e0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bceef0();
int FUN_142936bcc(void (*function)());

// Builds the global "HolotapePlaying" string and schedules its release.  src: STRING "HolotapePlaying"
int FUN_142a87c30()
{
    FUN_141b42740(&DAT_145a681e0, "HolotapePlaying");
    return FUN_142936bcc(FUN_142bceef0);
}
}   // namespace f4m_142a87c30

// @f4 0x142a87c60
namespace f4m_142a87c60 {
struct BSFixedString;
extern BSFixedString DAT_145a681c8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcef00();
int FUN_142936bcc(void (*function)());

// Builds the global "InvComponents" string and schedules its release.  src: STRING "InvComponents"
int FUN_142a87c60()
{
    FUN_141b42740(&DAT_145a681c8, "InvComponents");
    return FUN_142936bcc(FUN_142bcef00);
}
}   // namespace f4m_142a87c60

// @f4 0x142a87c90
namespace f4m_142a87c90 {
struct BSFixedString;
extern BSFixedString DAT_145a680d0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcef10();
int FUN_142936bcc(void (*function)());

// Builds the global "InvFilter" string and schedules its release.  src: STRING "InvFilter"
int FUN_142a87c90()
{
    FUN_141b42740(&DAT_145a680d0, "InvFilter");
    return FUN_142936bcc(FUN_142bcef10);
}
}   // namespace f4m_142a87c90

// @f4 0x142a87cc0
namespace f4m_142a87cc0 {
struct BSFixedString;
extern BSFixedString DAT_145a680d8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcef20();
int FUN_142936bcc(void (*function)());

// Builds the global "InvSelectedItems" string and schedules its release.  src: STRING "InvSelectedItems"
int FUN_142a87cc0()
{
    FUN_141b42740(&DAT_145a680d8, "InvSelectedItems");
    return FUN_142936bcc(FUN_142bcef20);
}
}   // namespace f4m_142a87cc0

// @f4 0x142a87cf0
namespace f4m_142a87cf0 {
struct BSFixedString;
extern BSFixedString DAT_145a680c8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcef30();
int FUN_142936bcc(void (*function)());

// Builds the global "InvItems" string and schedules its release.  src: STRING "InvItems"
int FUN_142a87cf0()
{
    FUN_141b42740(&DAT_145a680c8, "InvItems");
    return FUN_142936bcc(FUN_142bcef30);
}
}   // namespace f4m_142a87cf0

// @f4 0x142a87d20
namespace f4m_142a87d20 {
struct BSFixedString;
extern BSFixedString DAT_145a68218;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcef40();
int FUN_142936bcc(void (*function)());

// Builds the global "isLegendary" string and schedules its release.  src: STRING "isLegendary"
int FUN_142a87d20()
{
    FUN_141b42740(&DAT_145a68218, "isLegendary");
    return FUN_142936bcc(FUN_142bcef40);
}
}   // namespace f4m_142a87d20

// @f4 0x142a87d50
namespace f4m_142a87d50 {
struct BSFixedString;
extern BSFixedString DAT_145a68170;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcef50();
int FUN_142936bcc(void (*function)());

// Builds the global "$acc" string and schedules its release.  src: STRING "$acc"
int FUN_142a87d50()
{
    FUN_141b42740(&DAT_145a68170, "$acc");
    return FUN_142936bcc(FUN_142bcef50);
}
}   // namespace f4m_142a87d50

// @f4 0x142a87d80
namespace f4m_142a87d80 {
struct BSFixedString;
extern BSFixedString DAT_145a681b0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcef60();
int FUN_142936bcc(void (*function)());

// Builds the global "$charge" string and schedules its release.  src: STRING "$charge"
int FUN_142a87d80()
{
    FUN_141b42740(&DAT_145a681b0, "$charge");
    return FUN_142936bcc(FUN_142bcef60);
}
}   // namespace f4m_142a87d80

// @f4 0x142a87db0
namespace f4m_142a87db0 {
struct BSFixedString;
extern BSFixedString DAT_145a68188;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcef70();
int FUN_142936bcc(void (*function)());

// Builds the global "$dmg" string and schedules its release.  src: STRING "$dmg"
int FUN_142a87db0()
{
    FUN_141b42740(&DAT_145a68188, "$dmg");
    return FUN_142936bcc(FUN_142bcef70);
}
}   // namespace f4m_142a87db0

// @f4 0x142a87de0
namespace f4m_142a87de0 {
struct BSFixedString;
extern BSFixedString DAT_145a681a8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcef80();
int FUN_142936bcc(void (*function)());

// Builds the global "$dr" string and schedules its release.  src: STRING "$dr"
int FUN_142a87de0()
{
    FUN_141b42740(&DAT_145a681a8, "$dr");
    return FUN_142936bcc(FUN_142bcef80);
}
}   // namespace f4m_142a87de0

// @f4 0x142a87e10
namespace f4m_142a87e10 {
struct BSFixedString;
extern BSFixedString DAT_145a681a0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcef90();
int FUN_142936bcc(void (*function)());

// Builds the global "$HP" string and schedules its release.  src: STRING "$HP"
int FUN_142a87e10()
{
    FUN_141b42740(&DAT_145a681a0, "$HP");
    return FUN_142936bcc(FUN_142bcef90);
}
}   // namespace f4m_142a87e10

// @f4 0x142a87e40
namespace f4m_142a87e40 {
struct BSFixedString;
extern BSFixedString DAT_145a68198;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcefa0();
int FUN_142936bcc(void (*function)());

// Builds the global "$health" string and schedules its release.  src: STRING "$health"
int FUN_142a87e40()
{
    FUN_141b42740(&DAT_145a68198, "$health");
    return FUN_142936bcc(FUN_142bcefa0);
}
}   // namespace f4m_142a87e40

// @f4 0x142a87e70
namespace f4m_142a87e70 {
struct BSFixedString;
extern BSFixedString DAT_145a68178;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcefb0();
int FUN_142936bcc(void (*function)());

// Builds the global "$rng" string and schedules its release.  src: STRING "$rng"
int FUN_142a87e70()
{
    FUN_141b42740(&DAT_145a68178, "$rng");
    return FUN_142936bcc(FUN_142bcefb0);
}
}   // namespace f4m_142a87e70

// @f4 0x142a87ea0
namespace f4m_142a87ea0 {
struct BSFixedString;
extern BSFixedString DAT_145a68190;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcefc0();
int FUN_142936bcc(void (*function)());

// Builds the global "%u/%u" string and schedules its release.  src: STRING "%u/%u"
int FUN_142a87ea0()
{
    FUN_141b42740(&DAT_145a68190, "%u/%u");
    return FUN_142936bcc(FUN_142bcefc0);
}
}   // namespace f4m_142a87ea0

// @f4 0x142a87ed0
namespace f4m_142a87ed0 {
struct BSFixedString;
extern BSFixedString DAT_145a68180;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcefd0();
int FUN_142936bcc(void (*function)());

// Builds the global "$ROF" string and schedules its release.  src: STRING "$ROF"
int FUN_142a87ed0()
{
    FUN_141b42740(&DAT_145a68180, "$ROF");
    return FUN_142936bcc(FUN_142bcefd0);
}
}   // namespace f4m_142a87ed0

// @f4 0x142a87f00
namespace f4m_142a87f00 {
struct BSFixedString;
extern BSFixedString DAT_145a68168;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcefe0();
int FUN_142936bcc(void (*function)());

// Builds the global "$val" string and schedules its release.  src: STRING "$val"
int FUN_142a87f00()
{
    FUN_141b42740(&DAT_145a68168, "$val");
    return FUN_142936bcc(FUN_142bcefe0);
}
}   // namespace f4m_142a87f00

// @f4 0x142a87f30
namespace f4m_142a87f30 {
struct FixedString
{
    const char* text;
};

extern FixedString DAT_145a68160;
FixedString* FUN_141b42740(FixedString* destination, const char* text);
void FUN_142bceff0();
void FUN_142936bcc(void (*cleanup)());

void FUN_142a87f30()
{
    FUN_141b42740(&DAT_145a68160, "$wt");
    return FUN_142936bcc(FUN_142bceff0);
}
}   // namespace f4m_142a87f30

// @f4 0x142a87f60
namespace f4m_142a87f60 {
struct BSFixedString;
extern BSFixedString DAT_145a680f8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf000();
int FUN_142936bcc(void (*function)());

// Builds the global "nodeID" string and schedules its release.  src: STRING "nodeID"
int FUN_142a87f60()
{
    FUN_141b42740(&DAT_145a680f8, "nodeID");
    return FUN_142936bcc(FUN_142bcf000);
}
}   // namespace f4m_142a87f60

// @f4 0x142a87f90
namespace f4m_142a87f90 {
struct BSFixedString;
extern BSFixedString DAT_145a681b8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf010();
int FUN_142936bcc(void (*function)());

// Builds the global "PaperdollSection" string and schedules its release.  src: STRING "PaperdollSection"
int FUN_142a87f90()
{
    FUN_141b42740(&DAT_145a681b8, "PaperdollSection");
    return FUN_142936bcc(FUN_142bcf010);
}
}   // namespace f4m_142a87f90

// @f4 0x142a87fc0
namespace f4m_142a87fc0 {
struct BSFixedString;
extern BSFixedString DAT_145a68140;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf020();
int FUN_142936bcc(void (*function)());

// Builds the global "precision" string and schedules its release.  src: STRING "precision"
int FUN_142a87fc0()
{
    FUN_141b42740(&DAT_145a68140, "precision");
    return FUN_142936bcc(FUN_142bcf020);
}
}   // namespace f4m_142a87fc0

// @f4 0x142a87ff0
namespace f4m_142a87ff0 {
struct BSFixedString;
extern BSFixedString DAT_145a681f8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf030();
int FUN_142936bcc(void (*function)());

// Builds the global "scaleWithDuration" string and schedules its release.  src: STRING "scaleWithDuration"
int FUN_142a87ff0()
{
    FUN_141b42740(&DAT_145a681f8, "scaleWithDuration");
    return FUN_142936bcc(FUN_142bcf030);
}
}   // namespace f4m_142a87ff0

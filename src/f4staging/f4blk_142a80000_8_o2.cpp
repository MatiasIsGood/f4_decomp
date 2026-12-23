// src/f4staging/f4blk_142a80000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142a88020
namespace f4m_142a88020 {
struct BSFixedString;
extern BSFixedString DAT_145a68220;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf040();
int FUN_142936bcc(void (*function)());

// Builds the global "showAsDescription" string and schedules its release.  src: STRING "showAsDescription"
int FUN_142a88020()
{
    FUN_141b42740(&DAT_145a68220, "showAsDescription");
    return FUN_142936bcc(FUN_142bcf040);
}
}   // namespace f4m_142a88020

// @f4 0x142a88050
namespace f4m_142a88050 {
struct BSFixedString;
extern BSFixedString DAT_145a681f0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf050();
int FUN_142936bcc(void (*function)());

// Builds the global "showAsPercent" string and schedules its release.  src: STRING "showAsPercent"
int FUN_142a88050()
{
    FUN_141b42740(&DAT_145a681f0, "showAsPercent");
    return FUN_142936bcc(FUN_142bcf050);
}
}   // namespace f4m_142a88050

// @f4 0x142a88080
namespace f4m_142a88080 {
struct BSFixedString;
extern BSFixedString DAT_145a680e0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf060();
int FUN_142936bcc(void (*function)());

// Builds the global "SortMode" string and schedules its release.  src: STRING "SortMode"
int FUN_142a88080()
{
    FUN_141b42740(&DAT_145a680e0, "SortMode");
    return FUN_142936bcc(FUN_142bcf060);
}
}   // namespace f4m_142a88080

// @f4 0x142a880b0
namespace f4m_142a880b0 {
struct BSFixedString;
extern BSFixedString DAT_145a68118;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf070();
int FUN_142936bcc(void (*function)());

// Builds the global "taggedForSearch" string and schedules its release.  src: STRING "taggedForSearch"
int FUN_142a880b0()
{
    FUN_141b42740(&DAT_145a68118, "taggedForSearch");
    return FUN_142936bcc(FUN_142bcf070);
}
}   // namespace f4m_142a880b0

// @f4 0x142a880e0
namespace f4m_142a880e0 {
struct BSFixedString;
extern BSFixedString DAT_145a680e8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf080();
int FUN_142936bcc(void (*function)());

// Builds the global "text" string and schedules its release.  src: STRING "text"
int FUN_142a880e0()
{
    FUN_141b42740(&DAT_145a680e8, "text");
    return FUN_142936bcc(FUN_142bcf080);
}
}   // namespace f4m_142a880e0

// @f4 0x142a88110
namespace f4m_142a88110 {
struct BSFixedString;
extern BSFixedString DAT_145a681c0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf090();
int FUN_142936bcc(void (*function)());

// Builds the global "UnderwearType" string and schedules its release.  src: STRING "UnderwearType"
int FUN_142a88110()
{
    FUN_141b42740(&DAT_145a681c0, "UnderwearType");
    return FUN_142936bcc(FUN_142bcf090);
}
}   // namespace f4m_142a88110

// @f4 0x142a88140
namespace f4m_142a88140 {
struct BSFixedString;
extern BSFixedString DAT_145a68138;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf0a0();
int FUN_142936bcc(void (*function)());

// Builds the global "value" string and schedules its release.  src: STRING "value"
int FUN_142a88140()
{
    FUN_141b42740(&DAT_145a68138, "value");
    return FUN_142936bcc(FUN_142bcf0a0);
}
}   // namespace f4m_142a88140

// @f4 0x142a88170
namespace f4m_142a88170 {
extern float DAT_145a680a8;
extern float DAT_145a680b4;

// Derives one global setting from another at startup.
void FUN_142a88170()
{
    DAT_145a680b4 = DAT_145a680a8 * 15.0f;
}
}   // namespace f4m_142a88170

// @f4 0x142a88190
namespace f4m_142a88190 {
extern float DAT_1437814a8;
extern float DAT_145a680a8;

void FUN_142a88190()
{
    DAT_145a680a8 = DAT_1437814a8;
}
}   // namespace f4m_142a88190

// @f4 0x142a881b0
namespace f4m_142a881b0 {
extern unsigned char DAT_145a680a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a881b0()
{
	FUN_1414a5bf0(DAT_145a680a0, 0);
}
}   // namespace f4m_142a881b0

// @f4 0x142a881c0
namespace f4m_142a881c0 {
extern float DAT_1437814dc;
extern float DAT_145a680bc;

// Derives one global setting from another at startup.
void FUN_142a881c0()
{
    DAT_145a680bc = 1.0f / DAT_1437814dc;
}
}   // namespace f4m_142a881c0

// @f4 0x142a881e0
namespace f4m_142a881e0 {
extern float DAT_145a680b4;
extern float DAT_145a680b8;

void FUN_142a881e0()
{
    DAT_145a680b8 = DAT_145a680b4;
}
}   // namespace f4m_142a881e0

// @f4 0x142a88200
namespace f4m_142a88200 {
extern float DAT_145a680b4;
extern float DAT_145a680c0;

void FUN_142a88200()
{
    DAT_145a680c0 = DAT_145a680b4;
}
}   // namespace f4m_142a88200

// @f4 0x142a88220
namespace f4m_142a88220 {
extern float DAT_145a680a8;
extern float DAT_145a680ac;

void FUN_142a88220()
{
    DAT_145a680ac = DAT_145a680a8;
}
}   // namespace f4m_142a88220

// @f4 0x142a88240
namespace f4m_142a88240 {
extern float DAT_145a680a8;
extern float DAT_145a680b0;

void FUN_142a88240()
{
    DAT_145a680b0 = DAT_145a680a8;
}
}   // namespace f4m_142a88240

// @f4 0x142a88260
namespace f4m_142a88260 {
extern float DAT_145a680bc;
extern float DAT_145a68250;
extern float DAT_145a68254;
extern float DAT_145a68258;

// Fills three global settings from one at startup.
void FUN_142a88260()
{
    DAT_145a68250 = DAT_145a680bc;
    DAT_145a68254 = DAT_145a680bc;
    DAT_145a68258 = DAT_145a680bc;
}
}   // namespace f4m_142a88260

// @f4 0x142a88290
namespace f4m_142a88290 {
extern float DAT_1437814dc;
extern float DAT_145a68240;
extern float DAT_145a68244;
extern float DAT_145a68248;

// Fills three global settings from one at startup.
void FUN_142a88290()
{
    DAT_145a68240 = DAT_1437814dc;
    DAT_145a68244 = DAT_1437814dc;
    DAT_145a68248 = DAT_1437814dc;
}
}   // namespace f4m_142a88290

// @f4 0x142a882c0
namespace f4m_142a882c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcf0b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a882c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcf0b0);
}
}   // namespace f4m_142a882c0

// @f4 0x142a882f0
namespace f4m_142a882f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a882f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a882f0

// @f4 0x142a88300
namespace f4m_142a88300 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a88300()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a88300

// @f4 0x142a88350
namespace f4m_142a88350 {
void FUN_142936bcc(void (*)());
void FUN_142bcf110();

void FUN_142a88350()
{
    FUN_142936bcc(FUN_142bcf110);
}
}   // namespace f4m_142a88350

// @f4 0x142a88360
namespace f4m_142a88360 {
// src: reasoned â€” static-init thunk: hands the object at DAT_142bcf120 to FUN_142936bcc.
extern "C" char DAT_142bcf120;
void FUN_142936bcc(void*);

void FUN_142a88360()
{
    FUN_142936bcc(&DAT_142bcf120);
}
}   // namespace f4m_142a88360

// @f4 0x142a88370
namespace f4m_142a88370 {
// src: reasoned - static-init thunk: hands the object at DAT_142bcf130 to FUN_142936bcc.
extern "C" char DAT_142bcf130;
void FUN_142936bcc(void*);

void FUN_142a88370()
{
    FUN_142936bcc(&DAT_142bcf130);
}
}   // namespace f4m_142a88370

// @f4 0x142a88380
namespace f4m_142a88380 {
// src: reasoned - static-init thunk: hands the object at DAT_142bcf140 to FUN_142936bcc.
extern "C" char DAT_142bcf140;
void FUN_142936bcc(void*);

void FUN_142a88380()
{
    FUN_142936bcc(&DAT_142bcf140);
}
}   // namespace f4m_142a88380

// @f4 0x142a88390
namespace f4m_142a88390 {
// src: reasoned - static-init thunk: hands the object at DAT_142bcf150 to FUN_142936bcc.
extern "C" char DAT_142bcf150;
void FUN_142936bcc(void*);

void FUN_142a88390()
{
    FUN_142936bcc(&DAT_142bcf150);
}
}   // namespace f4m_142a88390

// @f4 0x142a883a0
namespace f4m_142a883a0 {
extern float DAT_145a6827c;
extern float DAT_145a68290;

// Derives one global setting from another at startup.
void FUN_142a883a0()
{
    DAT_145a68290 = DAT_145a6827c * 15.0f;
}
}   // namespace f4m_142a883a0

// @f4 0x142a883c0
namespace f4m_142a883c0 {
extern float DAT_143781540;
extern float DAT_145a6827c;

void FUN_142a883c0()
{
    DAT_145a6827c = DAT_143781540;
}
}   // namespace f4m_142a883c0

// @f4 0x142a883e0
namespace f4m_142a883e0 {
extern unsigned char DAT_145a68280[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a883e0()
{
	FUN_1414a5bf0(DAT_145a68280, 0);
}
}   // namespace f4m_142a883e0

// @f4 0x142a883f0
namespace f4m_142a883f0 {
// src: reasoned - static-init thunk: hands the object at DAT_142bcf160 to FUN_142936bcc.
extern "C" char DAT_142bcf160;
void FUN_142936bcc(void*);

void FUN_142a883f0()
{
    FUN_142936bcc(&DAT_142bcf160);
}
}   // namespace f4m_142a883f0

// @f4 0x142a88400
namespace f4m_142a88400 {
extern float DAT_143781574;
extern float DAT_145a68298;

// Derives one global setting from another at startup.
void FUN_142a88400()
{
    DAT_145a68298 = 1.0f / DAT_143781574;
}
}   // namespace f4m_142a88400

// @f4 0x142a88490
namespace f4m_142a88490 {
extern float DAT_145a68290;
extern float DAT_145a68294;

void FUN_142a88490()
{
    DAT_145a68294 = DAT_145a68290;
}
}   // namespace f4m_142a88490

// @f4 0x142a88590
namespace f4m_142a88590 {
extern float DAT_145a6827c;
extern float DAT_145a68288;

void FUN_142a88590()
{
    DAT_145a68288 = DAT_145a6827c;
}
}   // namespace f4m_142a88590

// @f4 0x142a885b0
namespace f4m_142a885b0 {
extern float DAT_145a6827c;
extern float DAT_145a6828c;

void FUN_142a885b0()
{
    DAT_145a6828c = DAT_145a6827c;
}
}   // namespace f4m_142a885b0

// @f4 0x142a885d0
namespace f4m_142a885d0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_140b979d0();

uint64_t FUN_142a885d0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "PipboyMenu", (void*)&FUN_140b979d0, 0);
}
}   // namespace f4m_142a885d0

// @f4 0x142a88730
namespace f4m_142a88730 {
// src: reasoned - registration thunk: hands the callback FUN_142bcf350 to FUN_142936bcc.
void FUN_142bcf350();
void FUN_142936bcc(void (*fn)());

void FUN_142a88730()
{
    FUN_142936bcc(FUN_142bcf350);
}
}   // namespace f4m_142a88730

// @f4 0x142a88740
namespace f4m_142a88740 {
extern float DAT_145a68298;
extern float DAT_145a682c0;
extern float DAT_145a682c4;
extern float DAT_145a682c8;

// Fills three global settings from one at startup.
void FUN_142a88740()
{
    DAT_145a682c0 = DAT_145a68298;
    DAT_145a682c4 = DAT_145a68298;
    DAT_145a682c8 = DAT_145a68298;
}
}   // namespace f4m_142a88740

// @f4 0x142a88770
namespace f4m_142a88770 {
extern float DAT_143781574;
extern float DAT_145a682b0;
extern float DAT_145a682b4;
extern float DAT_145a682b8;

// Fills three global settings from one at startup.
void FUN_142a88770()
{
    DAT_145a682b0 = DAT_143781574;
    DAT_145a682b4 = DAT_143781574;
    DAT_145a682b8 = DAT_143781574;
}
}   // namespace f4m_142a88770

// @f4 0x142a887a0
namespace f4m_142a887a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcf3c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a887a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcf3c0);
}
}   // namespace f4m_142a887a0

// @f4 0x142a887d0
namespace f4m_142a887d0 {
// src: reasoned - static-init thunk: hands the object at DAT_1438cd028 to FUN_141b10910.
extern "C" char DAT_1438cd028;
void FUN_141b10910(void*);

void FUN_142a887d0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a887d0

// @f4 0x142a887e0
namespace f4m_142a887e0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a887e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a887e0

// @f4 0x142a88830
namespace f4m_142a88830 {
// src: reasoned - static-init thunk: hands the object at DAT_142bcf420 to FUN_142936bcc.
extern "C" char DAT_142bcf420;
void FUN_142936bcc(void*);

void FUN_142a88830()
{
    FUN_142936bcc(&DAT_142bcf420);
}
}   // namespace f4m_142a88830

// @f4 0x142a88840
namespace f4m_142a88840 {
// src: reasoned - static-init thunk: hands the object at DAT_142bcf430 to FUN_142936bcc.
extern "C" char DAT_142bcf430;
void FUN_142936bcc(void*);

void FUN_142a88840()
{
    FUN_142936bcc(&DAT_142bcf430);
}
}   // namespace f4m_142a88840

// @f4 0x142a88850
namespace f4m_142a88850 {
void FUN_142936bcc(void (*)());
void FUN_142bcf440();

void FUN_142a88850()
{
    FUN_142936bcc(FUN_142bcf440);
}
}   // namespace f4m_142a88850

// @f4 0x142a88860
namespace f4m_142a88860 {
extern float DAT_145a68348;
extern float DAT_145a68354;

// Derives one global setting from another at startup.
void FUN_142a88860()
{
    DAT_145a68354 = DAT_145a68348 * 15.0f;
}
}   // namespace f4m_142a88860

// @f4 0x142a88880
namespace f4m_142a88880 {
extern float DAT_1437816b8;
extern float DAT_145a68348;

void FUN_142a88880()
{
    DAT_145a68348 = DAT_1437816b8;
}
}   // namespace f4m_142a88880

// @f4 0x142a888a0
namespace f4m_142a888a0 {
extern unsigned char DAT_145a68340[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a888a0()
{
	FUN_1414a5bf0(DAT_145a68340, 0);
}
}   // namespace f4m_142a888a0

// @f4 0x142a888b0
namespace f4m_142a888b0 {
extern float DAT_1437816ec;
extern float DAT_145a6835c;

// Derives one global setting from another at startup.
void FUN_142a888b0()
{
    DAT_145a6835c = 1.0f / DAT_1437816ec;
}
}   // namespace f4m_142a888b0

// @f4 0x142a888d0
namespace f4m_142a888d0 {
extern float DAT_145a68354;
extern float DAT_145a68358;

void FUN_142a888d0()
{
    DAT_145a68358 = DAT_145a68354;
}
}   // namespace f4m_142a888d0

// @f4 0x142a888f0
namespace f4m_142a888f0 {
extern float DAT_145a68348;
extern float DAT_145a6834c;

void FUN_142a888f0()
{
    DAT_145a6834c = DAT_145a68348;
}
}   // namespace f4m_142a888f0

// @f4 0x142a88910
namespace f4m_142a88910 {
extern float DAT_145a68348;
extern float DAT_145a68350;

void FUN_142a88910()
{
    DAT_145a68350 = DAT_145a68348;
}
}   // namespace f4m_142a88910

// @f4 0x142a88930
namespace f4m_142a88930 {
extern float DAT_145a6835c;
extern float DAT_145a68370;
extern float DAT_145a68374;
extern float DAT_145a68378;

// Fills three global settings from one at startup.
void FUN_142a88930()
{
    DAT_145a68370 = DAT_145a6835c;
    DAT_145a68374 = DAT_145a6835c;
    DAT_145a68378 = DAT_145a6835c;
}
}   // namespace f4m_142a88930

// @f4 0x142a88960
namespace f4m_142a88960 {
extern float DAT_1437816ec;
extern float DAT_145a68360;
extern float DAT_145a68364;
extern float DAT_145a68368;

// Fills three global settings from one at startup.
void FUN_142a88960()
{
    DAT_145a68360 = DAT_1437816ec;
    DAT_145a68364 = DAT_1437816ec;
    DAT_145a68368 = DAT_1437816ec;
}
}   // namespace f4m_142a88960

// @f4 0x142a88990
namespace f4m_142a88990 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcf450();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a88990() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcf450);
}
}   // namespace f4m_142a88990

// @f4 0x142a889c0
namespace f4m_142a889c0 {
// src: reasoned - static-init thunk: hands the object at DAT_1438cd028 to FUN_141b10910.
extern "C" char DAT_1438cd028;
void FUN_141b10910(void*);

void FUN_142a889c0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a889c0

// @f4 0x142a889d0
namespace f4m_142a889d0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a889d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a889d0

// @f4 0x142a88a20
namespace f4m_142a88a20 {
void FUN_142936bcc(void (*)());
void FUN_142bcf4b0();

void FUN_142a88a20()
{
    FUN_142936bcc(FUN_142bcf4b0);
}
}   // namespace f4m_142a88a20

// @f4 0x142a88a30
namespace f4m_142a88a30 {
void FUN_142936bcc(void (*)());
void FUN_142bcf4c0();

void FUN_142a88a30()
{
    FUN_142936bcc(FUN_142bcf4c0);
}
}   // namespace f4m_142a88a30

// @f4 0x142a88a40
namespace f4m_142a88a40 {
void FUN_142936bcc(void (*)());
void FUN_142bcf4d0();

void FUN_142a88a40()
{
    FUN_142936bcc(FUN_142bcf4d0);
}
}   // namespace f4m_142a88a40

// @f4 0x142a88a50
namespace f4m_142a88a50 {
extern float DAT_145a68388;
extern float DAT_145a68394;

// Derives one global setting from another at startup.
void FUN_142a88a50()
{
    DAT_145a68394 = DAT_145a68388 * 15.0f;
}
}   // namespace f4m_142a88a50

// @f4 0x142a88a70
namespace f4m_142a88a70 {
extern float DAT_143781730;
extern float DAT_145a68388;

void FUN_142a88a70()
{
    DAT_145a68388 = DAT_143781730;
}
}   // namespace f4m_142a88a70

// @f4 0x142a88a90
namespace f4m_142a88a90 {
extern unsigned char DAT_145a68380[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a88a90()
{
	FUN_1414a5bf0(DAT_145a68380, 0);
}
}   // namespace f4m_142a88a90

// @f4 0x142a88aa0
namespace f4m_142a88aa0 {
extern float DAT_143781764;
extern float DAT_145a6839c;

// Derives one global setting from another at startup.
void FUN_142a88aa0()
{
    DAT_145a6839c = 1.0f / DAT_143781764;
}
}   // namespace f4m_142a88aa0

// @f4 0x142a88ac0
namespace f4m_142a88ac0 {
extern float DAT_145a68394;
extern float DAT_145a68398;

void FUN_142a88ac0()
{
    DAT_145a68398 = DAT_145a68394;
}
}   // namespace f4m_142a88ac0

// @f4 0x142a88ae0
namespace f4m_142a88ae0 {
extern float DAT_145a68388;
extern float DAT_145a6838c;

void FUN_142a88ae0()
{
    DAT_145a6838c = DAT_145a68388;
}
}   // namespace f4m_142a88ae0

// @f4 0x142a88b00
namespace f4m_142a88b00 {
extern float DAT_145a68388;
extern float DAT_145a68390;

void FUN_142a88b00()
{
    DAT_145a68390 = DAT_145a68388;
}
}   // namespace f4m_142a88b00

// @f4 0x142a88b20
namespace f4m_142a88b20 {
struct Scale3
{
    float x;
    float y;
    float z;
};

extern float DAT_145a6839c;
extern Scale3 DAT_145a683b0;

void FUN_142a88b20()
{
    const float scale = DAT_145a6839c;
    DAT_145a683b0.x = scale;
    DAT_145a683b0.y = scale;
    DAT_145a683b0.z = scale;
}
}   // namespace f4m_142a88b20

// @f4 0x142a88b50
namespace f4m_142a88b50 {
extern float DAT_143781764;
extern float DAT_145a683a0;
extern float DAT_145a683a4;
extern float DAT_145a683a8;

// Fills three global settings from one at startup.
void FUN_142a88b50()
{
    DAT_145a683a0 = DAT_143781764;
    DAT_145a683a4 = DAT_143781764;
    DAT_145a683a8 = DAT_143781764;
}
}   // namespace f4m_142a88b50

// @f4 0x142a88b80
namespace f4m_142a88b80 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcf4e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a88b80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcf4e0);
}
}   // namespace f4m_142a88b80

// @f4 0x142a88bb0
namespace f4m_142a88bb0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a88bb0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a88bb0

// @f4 0x142a88bc0
namespace f4m_142a88bc0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a88bc0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a88bc0

// @f4 0x142a88c10
namespace f4m_142a88c10 {
void FUN_142936bcc(void (*)());
void FUN_142bcf540();

void FUN_142a88c10()
{
    FUN_142936bcc(FUN_142bcf540);
}
}   // namespace f4m_142a88c10

// @f4 0x142a88c20
namespace f4m_142a88c20 {
void FUN_142936bcc(void (*)());
void FUN_142bcf550();

void FUN_142a88c20()
{
    FUN_142936bcc(FUN_142bcf550);
}
}   // namespace f4m_142a88c20

// @f4 0x142a88c30
namespace f4m_142a88c30 {
void FUN_142936bcc(void (*)());
void FUN_142bcf560();

void FUN_142a88c30()
{
    FUN_142936bcc(FUN_142bcf560);
}
}   // namespace f4m_142a88c30

// @f4 0x142a88c40
namespace f4m_142a88c40 {
void FUN_142936bcc(void (*)());
void FUN_142bcf570();

void FUN_142a88c40()
{
    FUN_142936bcc(FUN_142bcf570);
}
}   // namespace f4m_142a88c40

// @f4 0x142a88c50
namespace f4m_142a88c50 {
void FUN_142936bcc(void (*)());
void FUN_142bcf580();

void FUN_142a88c50()
{
    FUN_142936bcc(FUN_142bcf580);
}
}   // namespace f4m_142a88c50

// @f4 0x142a88c60
namespace f4m_142a88c60 {
extern float DAT_145a683c8;
extern float DAT_145a683d4;

// Derives one global setting from another at startup.
void FUN_142a88c60()
{
    DAT_145a683d4 = DAT_145a683c8 * 15.0f;
}
}   // namespace f4m_142a88c60

// @f4 0x142a88c80
namespace f4m_142a88c80 {
extern float DAT_1437817a8;
extern float DAT_145a683c8;

void FUN_142a88c80()
{
    DAT_145a683c8 = DAT_1437817a8;
}
}   // namespace f4m_142a88c80

// @f4 0x142a88ca0
namespace f4m_142a88ca0 {
extern unsigned char DAT_145a683c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a88ca0()
{
	FUN_1414a5bf0(DAT_145a683c0, 0);
}
}   // namespace f4m_142a88ca0

// @f4 0x142a88cb0
namespace f4m_142a88cb0 {
extern float DAT_1437817dc;
extern float DAT_145a683dc;

// Derives one global setting from another at startup.
void FUN_142a88cb0()
{
    DAT_145a683dc = 1.0f / DAT_1437817dc;
}
}   // namespace f4m_142a88cb0

// @f4 0x142a88cd0
namespace f4m_142a88cd0 {
extern float DAT_145a683d4;
extern float DAT_145a683d8;

void FUN_142a88cd0()
{
    DAT_145a683d8 = DAT_145a683d4;
}
}   // namespace f4m_142a88cd0

// @f4 0x142a88cf0
namespace f4m_142a88cf0 {
extern float DAT_145a683c8;
extern float DAT_145a683cc;

void FUN_142a88cf0()
{
    DAT_145a683cc = DAT_145a683c8;
}
}   // namespace f4m_142a88cf0

// @f4 0x142a88d10
namespace f4m_142a88d10 {
extern float DAT_145a683c8;
extern float DAT_145a683d0;

void FUN_142a88d10()
{
    DAT_145a683d0 = DAT_145a683c8;
}
}   // namespace f4m_142a88d10

// @f4 0x142a88d30
namespace f4m_142a88d30 {
extern float DAT_145a683dc;
extern float DAT_145a683f0;
extern float DAT_145a683f4;
extern float DAT_145a683f8;

// Fills three global settings from one at startup.
void FUN_142a88d30()
{
    DAT_145a683f0 = DAT_145a683dc;
    DAT_145a683f4 = DAT_145a683dc;
    DAT_145a683f8 = DAT_145a683dc;
}
}   // namespace f4m_142a88d30

// @f4 0x142a88d60
namespace f4m_142a88d60 {
extern float DAT_1437817dc;
extern float DAT_145a683e0;
extern float DAT_145a683e4;
extern float DAT_145a683e8;

// Fills three global settings from one at startup.
void FUN_142a88d60()
{
    DAT_145a683e0 = DAT_1437817dc;
    DAT_145a683e4 = DAT_1437817dc;
    DAT_145a683e8 = DAT_1437817dc;
}
}   // namespace f4m_142a88d60

// @f4 0x142a88d90
namespace f4m_142a88d90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bcf590();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a88d90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bcf590);
}
}   // namespace f4m_142a88d90

// @f4 0x142a88dc0
namespace f4m_142a88dc0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a88dc0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a88dc0

// @f4 0x142a88dd0
namespace f4m_142a88dd0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a88dd0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a88dd0

// @f4 0x142a88e20
namespace f4m_142a88e20 {
void FUN_142936bcc(void (*)());
void FUN_142bcf5f0();

void FUN_142a88e20()
{
    FUN_142936bcc(FUN_142bcf5f0);
}
}   // namespace f4m_142a88e20

// @f4 0x142a88e30
namespace f4m_142a88e30 {
void FUN_142936bcc(void (*)());
void FUN_142bcf600();

void FUN_142a88e30()
{
    FUN_142936bcc(FUN_142bcf600);
}
}   // namespace f4m_142a88e30

// @f4 0x142a88e40
namespace f4m_142a88e40 {
void FUN_142936bcc(void (*)());
void FUN_142bcf610();

void FUN_142a88e40()
{
    FUN_142936bcc(FUN_142bcf610);
}
}   // namespace f4m_142a88e40

// @f4 0x142a88e50
namespace f4m_142a88e50 {
struct BSFixedString;
extern BSFixedString DAT_145a68460;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf620();
int FUN_142936bcc(void (*function)());

// Builds the global "CurrAP" string and schedules its release.  src: STRING "CurrAP"
int FUN_142a88e50()
{
    FUN_141b42740(&DAT_145a68460, "CurrAP");
    return FUN_142936bcc(FUN_142bcf620);
}
}   // namespace f4m_142a88e50

// @f4 0x142a88e80
namespace f4m_142a88e80 {
struct BSFixedString;
extern BSFixedString DAT_145a684d8;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf630();
int FUN_142936bcc(void (*function)());

// Builds the global "CurrentHPGain" string and schedules its release.  src: STRING "CurrentHPGain"
int FUN_142a88e80()
{
    FUN_141b42740(&DAT_145a684d8, "CurrentHPGain");
    return FUN_142936bcc(FUN_142bcf630);
}
}   // namespace f4m_142a88e80

// @f4 0x142a88eb0
namespace f4m_142a88eb0 {
struct BSFixedString;
extern BSFixedString DAT_145a68420;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf640();
int FUN_142936bcc(void (*function)());

// Builds the global "CurrHP" string and schedules its release.  src: STRING "CurrHP"
int FUN_142a88eb0()
{
    FUN_141b42740(&DAT_145a68420, "CurrHP");
    return FUN_142936bcc(FUN_142bcf640);
}
}   // namespace f4m_142a88eb0

// @f4 0x142a88ee0
namespace f4m_142a88ee0 {
extern char DAT_145a68498;
extern char DAT_142bcf650;
extern void FUN_141b42740(char*, const char*);
extern void FUN_142936bcc(char*);

void FUN_142a88ee0()
{
    FUN_141b42740(&DAT_145a68498, "DateDay");
    FUN_142936bcc(&DAT_142bcf650);
}
}   // namespace f4m_142a88ee0

// @f4 0x142a88f10
namespace f4m_142a88f10 {
struct BSFixedString;
extern BSFixedString DAT_145a68490;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf660();
int FUN_142936bcc(void (*function)());

// Builds the global "DateMonth" string and schedules its release.  src: STRING "DateMonth"
int FUN_142a88f10()
{
    FUN_141b42740(&DAT_145a68490, "DateMonth");
    return FUN_142936bcc(FUN_142bcf660);
}
}   // namespace f4m_142a88f10

// @f4 0x142a88f40
namespace f4m_142a88f40 {
struct BSFixedString;
extern BSFixedString DAT_145a684a0;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf670();
int FUN_142936bcc(void (*function)());

// Builds the global "DateYear" string and schedules its release.  src: STRING "DateYear"
int FUN_142a88f40()
{
    FUN_141b42740(&DAT_145a684a0, "DateYear");
    return FUN_142936bcc(FUN_142bcf670);
}
}   // namespace f4m_142a88f40

// @f4 0x142a88f70
namespace f4m_142a88f70 {
struct BSFixedString;
extern BSFixedString DAT_145a68478;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf680();
int FUN_142936bcc(void (*function)());

// Builds the global "experience" string and schedules its release.  src: STRING "experience"
int FUN_142a88f70()
{
    FUN_141b42740(&DAT_145a68478, "experience");
    return FUN_142936bcc(FUN_142bcf680);
}
}   // namespace f4m_142a88f70

// @f4 0x142a88fa0
namespace f4m_142a88fa0 {
struct BSFixedString;
extern BSFixedString DAT_145a68480;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf690();
int FUN_142936bcc(void (*function)());

// Builds the global "XPProgressPct" string and schedules its release.  src: STRING "XPProgressPct"
int FUN_142a88fa0()
{
    FUN_141b42740(&DAT_145a68480, "XPProgressPct");
    return FUN_142936bcc(FUN_142bcf690);
}
}   // namespace f4m_142a88fa0

// @f4 0x142a88fd0
namespace f4m_142a88fd0 {
struct BSFixedString;
extern BSFixedString DAT_145a68440;
void FUN_141b42740(BSFixedString* string, const char* text);
void FUN_142bcf6a0();
int FUN_142936bcc(void (*function)());

// Builds the global "Caps" string and schedules its release.  src: STRING "Caps"
int FUN_142a88fd0()
{
    FUN_141b42740(&DAT_145a68440, "Caps");
    return FUN_142936bcc(FUN_142bcf6a0);
}
}   // namespace f4m_142a88fd0

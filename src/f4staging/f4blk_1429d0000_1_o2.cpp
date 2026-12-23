// src/f4staging/f4blk_1429d0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429d1040
namespace f4m_1429d1040 {
extern float DAT_1436f074c;
extern float DAT_1459d9d44;

float FUN_1429d1040()
{
    DAT_1459d9d44 = 1.0f / DAT_1436f074c;
    return 1.0f / DAT_1436f074c;
}
}   // namespace f4m_1429d1040

// @f4 0x1429d1060
namespace f4m_1429d1060 {
extern float DAT_1459d9d30;
extern float DAT_1459d9d34;

void FUN_1429d1060()
{
    DAT_1459d9d34 = DAT_1459d9d30;
}
}   // namespace f4m_1429d1060

// @f4 0x1429d1080
namespace f4m_1429d1080 {
extern float DAT_1459d9d30;
extern float DAT_1459d9d40;

void FUN_1429d1080()
{
    DAT_1459d9d40 = DAT_1459d9d30;
}
}   // namespace f4m_1429d1080

// @f4 0x1429d10a0
namespace f4m_1429d10a0 {
extern float DAT_1459d9d24;
extern float DAT_1459d9d28;

void FUN_1429d10a0()
{
    DAT_1459d9d28 = DAT_1459d9d24;
}
}   // namespace f4m_1429d10a0

// @f4 0x1429d10c0
namespace f4m_1429d10c0 {
extern float DAT_1459d9d24;
extern float DAT_1459d9d2c;

void FUN_1429d10c0()
{
    DAT_1459d9d2c = DAT_1459d9d24;
}
}   // namespace f4m_1429d10c0

// @f4 0x1429d10e0
namespace f4m_1429d10e0 {
class BSFixedString;

extern BSFixedString DAT_1459d9d68;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6c2f0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d10e0()
{
    FUN_141b41d40(&DAT_1459d9d68, "ScriptObject");
    FUN_142936bcc(FUN_142b6c2f0);
}
}   // namespace f4m_1429d10e0

// @f4 0x1429d1110
namespace f4m_1429d1110 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1459d9d48[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6c300();

void FUN_1429d1110()
{
    FUN_141b41d40(DAT_1459d9d48, DAT_142c4bb83);
    FUN_142936bcc(FUN_142b6c300);
}
}   // namespace f4m_1429d1110

// @f4 0x1429d1140
namespace f4m_1429d1140 {
class BSFixedString;

extern BSFixedString DAT_1459d9d60;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6c330();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d1140()
{
    FUN_141b41d40(&DAT_1459d9d60, "self");
    FUN_142936bcc(FUN_142b6c330);
}
}   // namespace f4m_1429d1140

// @f4 0x1429d1170
namespace f4m_1429d1170 {
class BSFixedString;

extern BSFixedString DAT_1459d9d58;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6c340();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d1170()
{
    FUN_141b41d40(&DAT_1459d9d58, "::State");
    FUN_142936bcc(FUN_142b6c340);
}
}   // namespace f4m_1429d1170

// @f4 0x1429d11a0
namespace f4m_1429d11a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1459d9d50[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6c350();

void FUN_1429d11a0()
{
    FUN_141b41d40(DAT_1459d9d50, DAT_142c4bb83);
    FUN_142936bcc(FUN_142b6c350);
}
}   // namespace f4m_1429d11a0

// @f4 0x1429d11d0
namespace f4m_1429d11d0 {
class BSFixedString;

extern BSFixedString DAT_1459d9d70;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6c360();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d11d0()
{
    FUN_141b41d40(&DAT_1459d9d70, "conditional");
    FUN_142936bcc(FUN_142b6c360);
}
}   // namespace f4m_1429d11d0

// @f4 0x1429d1200
namespace f4m_1429d1200 {
extern "C" float DAT_1459d9d44;
extern "C" float DAT_1459d9da0;
extern "C" float DAT_1459d9da4;
extern "C" float DAT_1459d9da8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d1200()
{
    float v = DAT_1459d9d44;
    DAT_1459d9da0 = v;
    DAT_1459d9da4 = v;
    DAT_1459d9da8 = v;
}
}   // namespace f4m_1429d1200

// @f4 0x1429d1230
namespace f4m_1429d1230 {
extern "C" float DAT_1436f074c;
extern "C" float DAT_1459d9d90;
extern "C" float DAT_1459d9d94;
extern "C" float DAT_1459d9d98;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d1230()
{
    float v = DAT_1436f074c;
    DAT_1459d9d90 = v;
    DAT_1459d9d94 = v;
    DAT_1459d9d98 = v;
}
}   // namespace f4m_1429d1230

// @f4 0x1429d1260
namespace f4m_1429d1260 {
class BSFixedString;

extern BSFixedString DAT_1459d9de0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6c370();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d1260()
{
    FUN_141b41d40(&DAT_1459d9de0, "ValueInt");
    FUN_142936bcc(FUN_142b6c370);
}
}   // namespace f4m_1429d1260

// @f4 0x1429d1290
namespace f4m_1429d1290 {
class BSFixedString;

extern BSFixedString DAT_1459d9dd8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6c380();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d1290()
{
    FUN_141b41d40(&DAT_1459d9dd8, "Value");
    FUN_142936bcc(FUN_142b6c380);
}
}   // namespace f4m_1429d1290

// @f4 0x1429d12c0
namespace f4m_1429d12c0 {
extern void* DAT_1436f0a10;
extern void* DAT_142c97648[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6c390();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d12c0()
{
	FUN_140151bd0(0xb, &DAT_1436f0a10);
	DAT_1436f0a10 = DAT_142c97648;
	FUN_142936bcc(FUN_142b6c390);
}
}   // namespace f4m_1429d12c0

// @f4 0x1429d1360
namespace f4m_1429d1360 {
extern float DAT_1459d9df8;
extern float DAT_142c494e8;
extern float DAT_1459d9e04;

void FUN_1429d1360()
{
	DAT_1459d9e04 = DAT_142c494e8 * DAT_1459d9df8;
}
}   // namespace f4m_1429d1360

// @f4 0x1429d1380
namespace f4m_1429d1380 {
extern float DAT_1436f0ab0;
extern float DAT_1459d9df8;

void FUN_1429d1380()
{
    DAT_1459d9df8 = DAT_1436f0ab0;
}
}   // namespace f4m_1429d1380

// @f4 0x1429d13a0
namespace f4m_1429d13a0 {
extern unsigned char DAT_1459d9df0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d13a0()
{
	FUN_1414a5bf0(DAT_1459d9df0, 0);
}
}   // namespace f4m_1429d13a0

// @f4 0x1429d13b0
namespace f4m_1429d13b0 {
extern float DAT_1436f0aec;
extern float DAT_1459d9e0c;

float FUN_1429d13b0()
{
    DAT_1459d9e0c = 1.0f / DAT_1436f0aec;
    return 1.0f / DAT_1436f0aec;
}
}   // namespace f4m_1429d13b0

// @f4 0x1429d13d0
namespace f4m_1429d13d0 {
extern float DAT_1459d9e04;
extern float DAT_1459d9e08;

void FUN_1429d13d0()
{
    DAT_1459d9e08 = DAT_1459d9e04;
}
}   // namespace f4m_1429d13d0

// @f4 0x1429d13f0
namespace f4m_1429d13f0 {
extern float DAT_1459d9df8;
extern float DAT_1459d9dfc;

void FUN_1429d13f0()
{
    DAT_1459d9dfc = DAT_1459d9df8;
}
}   // namespace f4m_1429d13f0

// @f4 0x1429d1410
namespace f4m_1429d1410 {
extern float DAT_1459d9df8;
extern float DAT_1459d9e00;

void FUN_1429d1410()
{
    DAT_1459d9e00 = DAT_1459d9df8;
}
}   // namespace f4m_1429d1410

// @f4 0x1429d1430
namespace f4m_1429d1430 {
extern void* DAT_1436f0af0;
extern void* DAT_142c97aa8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6c450();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d1430()
{
	FUN_140151bd0(0x54, &DAT_1436f0af0);
	DAT_1436f0af0 = DAT_142c97aa8;
	FUN_142936bcc(FUN_142b6c450);
}
}   // namespace f4m_1429d1430

// @f4 0x1429d1460
namespace f4m_1429d1460 {
extern "C" float DAT_1459d9e0c;
extern "C" float DAT_1459d9e20;
extern "C" float DAT_1459d9e24;
extern "C" float DAT_1459d9e28;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d1460()
{
    float v = DAT_1459d9e0c;
    DAT_1459d9e20 = v;
    DAT_1459d9e24 = v;
    DAT_1459d9e28 = v;
}
}   // namespace f4m_1429d1460

// @f4 0x1429d1490
namespace f4m_1429d1490 {
extern "C" float DAT_1436f0aec;
extern "C" float DAT_1459d9e10;
extern "C" float DAT_1459d9e14;
extern "C" float DAT_1459d9e18;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d1490()
{
    float v = DAT_1436f0aec;
    DAT_1459d9e10 = v;
    DAT_1459d9e14 = v;
    DAT_1459d9e18 = v;
}
}   // namespace f4m_1429d1490

// @f4 0x1429d14c0
namespace f4m_1429d14c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6c480();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d14c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6c480);
}
}   // namespace f4m_1429d14c0

// @f4 0x1429d14f0
namespace f4m_1429d14f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429d14f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429d14f0

// @f4 0x1429d1500
namespace f4m_1429d1500 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d1500()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429d1500

// @f4 0x1429d1550
namespace f4m_1429d1550 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c4e0();

void FUN_1429d1550()
{
    FUN_142936bcc(FUN_142b6c4e0);
}
}   // namespace f4m_1429d1550

// @f4 0x1429d1560
namespace f4m_1429d1560 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c4f0();

void FUN_1429d1560()
{
    FUN_142936bcc(FUN_142b6c4f0);
}
}   // namespace f4m_1429d1560

// @f4 0x1429d1570
namespace f4m_1429d1570 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c500();

void FUN_1429d1570()
{
    FUN_142936bcc(FUN_142b6c500);
}
}   // namespace f4m_1429d1570

// @f4 0x1429d1580
namespace f4m_1429d1580 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c510();

void FUN_1429d1580()
{
    FUN_142936bcc(FUN_142b6c510);
}
}   // namespace f4m_1429d1580

// @f4 0x1429d1590
namespace f4m_1429d1590 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c520();

void FUN_1429d1590()
{
    FUN_142936bcc(FUN_142b6c520);
}
}   // namespace f4m_1429d1590

// @f4 0x1429d15a0
namespace f4m_1429d15a0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c530();

void FUN_1429d15a0()
{
    FUN_142936bcc(FUN_142b6c530);
}
}   // namespace f4m_1429d15a0

// @f4 0x1429d15b0
namespace f4m_1429d15b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c540();

void FUN_1429d15b0()
{
    FUN_142936bcc(FUN_142b6c540);
}
}   // namespace f4m_1429d15b0

// @f4 0x1429d15c0
namespace f4m_1429d15c0 {
void FUN_142b6c550();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d15c0()
{
    FUN_142936bcc(FUN_142b6c550);
}
}   // namespace f4m_1429d15c0

// @f4 0x1429d15d0
namespace f4m_1429d15d0 {
void FUN_142b6c560();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d15d0()
{
    FUN_142936bcc(FUN_142b6c560);
}
}   // namespace f4m_1429d15d0

// @f4 0x1429d15e0
namespace f4m_1429d15e0 {
extern unsigned char DAT_1459d9f68[];
extern unsigned char DAT_142b6c570[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_1429d15e0()
{
    InitializeCriticalSection(&DAT_1459d9f68);
    FUN_142936bcc((void (*)())&DAT_142b6c570);
}
}   // namespace f4m_1429d15e0

// @f4 0x1429d1610
namespace f4m_1429d1610 {
extern float DAT_1459d9f44;
extern float DAT_142c494e8;
extern float DAT_1459d9f58;

void FUN_1429d1610()
{
	DAT_1459d9f58 = DAT_142c494e8 * DAT_1459d9f44;
}
}   // namespace f4m_1429d1610

// @f4 0x1429d1630
namespace f4m_1429d1630 {
extern float DAT_1436f0be8;
extern float DAT_1459d9f44;

void FUN_1429d1630()
{
    DAT_1459d9f44 = DAT_1436f0be8;
}
}   // namespace f4m_1429d1630

// @f4 0x1429d1650
namespace f4m_1429d1650 {
extern unsigned char DAT_1459d9f48[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d1650()
{
	FUN_1414a5bf0(DAT_1459d9f48, 0);
}
}   // namespace f4m_1429d1650

// @f4 0x1429d1660
namespace f4m_1429d1660 {
extern float DAT_1436f0c24;
extern float DAT_1459d9f60;

float FUN_1429d1660()
{
    DAT_1459d9f60 = 1.0f / DAT_1436f0c24;
    return 1.0f / DAT_1436f0c24;
}
}   // namespace f4m_1429d1660

// @f4 0x1429d1680
namespace f4m_1429d1680 {
extern float DAT_1459d9f58;
extern float DAT_1459d9f5c;

void FUN_1429d1680()
{
    DAT_1459d9f5c = DAT_1459d9f58;
}
}   // namespace f4m_1429d1680

// @f4 0x1429d1710
namespace f4m_1429d1710 {
extern float DAT_1459d9f44;
extern float DAT_1459d9f50;

void FUN_1429d1710()
{
    DAT_1459d9f50 = DAT_1459d9f44;
}
}   // namespace f4m_1429d1710

// @f4 0x1429d1730
namespace f4m_1429d1730 {
extern float DAT_1459d9f44;
extern float DAT_1459d9f54;

void FUN_1429d1730()
{
    DAT_1459d9f54 = DAT_1459d9f44;
}
}   // namespace f4m_1429d1730

// @f4 0x1429d1750
namespace f4m_1429d1750 {
extern void* DAT_1436f0c40;
extern void* DAT_142c97f18[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6c5c0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d1750()
{
	FUN_140151bd0(0x16, &DAT_1436f0c40);
	DAT_1436f0c40 = DAT_142c97f18;
	FUN_142936bcc(FUN_142b6c5c0);
}
}   // namespace f4m_1429d1750

// @f4 0x1429d1780
namespace f4m_1429d1780 {
extern "C" float DAT_1459d9f60;
extern "C" float DAT_1459d9fe0;
extern "C" float DAT_1459d9fe4;
extern "C" float DAT_1459d9fe8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d1780()
{
    float v = DAT_1459d9f60;
    DAT_1459d9fe0 = v;
    DAT_1459d9fe4 = v;
    DAT_1459d9fe8 = v;
}
}   // namespace f4m_1429d1780

// @f4 0x1429d17b0
namespace f4m_1429d17b0 {
extern "C" float DAT_1436f0c24;
extern "C" float DAT_1459d9fd0;
extern "C" float DAT_1459d9fd4;
extern "C" float DAT_1459d9fd8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d17b0()
{
    float v = DAT_1436f0c24;
    DAT_1459d9fd0 = v;
    DAT_1459d9fd4 = v;
    DAT_1459d9fd8 = v;
}
}   // namespace f4m_1429d17b0

// @f4 0x1429d17e0
namespace f4m_1429d17e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6c5f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d17e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6c5f0);
}
}   // namespace f4m_1429d17e0

// @f4 0x1429d1810
namespace f4m_1429d1810 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429d1810()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429d1810

// @f4 0x1429d1820
namespace f4m_1429d1820 {
void FUN_142b6c650();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1820()
{
    FUN_142936bcc(FUN_142b6c650);
}
}   // namespace f4m_1429d1820

// @f4 0x1429d1830
namespace f4m_1429d1830 {
void FUN_142b6c660();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1830()
{
    FUN_142936bcc(FUN_142b6c660);
}
}   // namespace f4m_1429d1830

// @f4 0x1429d1840
namespace f4m_1429d1840 {
void FUN_142b6c670();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1840()
{
    FUN_142936bcc(FUN_142b6c670);
}
}   // namespace f4m_1429d1840

// @f4 0x1429d1850
namespace f4m_1429d1850 {
void FUN_142b6c680();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1850()
{
    FUN_142936bcc(FUN_142b6c680);
}
}   // namespace f4m_1429d1850

// @f4 0x1429d1860
namespace f4m_1429d1860 {
void FUN_142b6c690();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1860()
{
    FUN_142936bcc(FUN_142b6c690);
}
}   // namespace f4m_1429d1860

// @f4 0x1429d1870
namespace f4m_1429d1870 {
extern float DAT_1459da028;
extern float DAT_142c494e8;
extern float DAT_1459da034;

void FUN_1429d1870()
{
	DAT_1459da034 = DAT_142c494e8 * DAT_1459da028;
}
}   // namespace f4m_1429d1870

// @f4 0x1429d1890
namespace f4m_1429d1890 {
extern float DAT_1436f0d00;
extern float DAT_1459da028;

void FUN_1429d1890()
{
    DAT_1459da028 = DAT_1436f0d00;
}
}   // namespace f4m_1429d1890

// @f4 0x1429d18b0
namespace f4m_1429d18b0 {
extern unsigned char DAT_1459da020[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d18b0()
{
	FUN_1414a5bf0(DAT_1459da020, 0);
}
}   // namespace f4m_1429d18b0

// @f4 0x1429d18c0
namespace f4m_1429d18c0 {
extern float DAT_1436f0d34;
extern float DAT_1459da03c;

float FUN_1429d18c0()
{
    DAT_1459da03c = 1.0f / DAT_1436f0d34;
    return 1.0f / DAT_1436f0d34;
}
}   // namespace f4m_1429d18c0

// @f4 0x1429d18e0
namespace f4m_1429d18e0 {
extern float DAT_1459da034;
extern float DAT_1459da038;

void FUN_1429d18e0()
{
    DAT_1459da038 = DAT_1459da034;
}
}   // namespace f4m_1429d18e0

// @f4 0x1429d1900
namespace f4m_1429d1900 {
extern float DAT_1459da028;
extern float DAT_1459da02c;

void FUN_1429d1900()
{
    DAT_1459da02c = DAT_1459da028;
}
}   // namespace f4m_1429d1900

// @f4 0x1429d1920
namespace f4m_1429d1920 {
extern float DAT_1459da028;
extern float DAT_1459da030;

void FUN_1429d1920()
{
    DAT_1459da030 = DAT_1459da028;
}
}   // namespace f4m_1429d1920

// @f4 0x1429d1940
namespace f4m_1429d1940 {
extern "C" float DAT_1459da03c;
extern "C" float DAT_1459da050;
extern "C" float DAT_1459da054;
extern "C" float DAT_1459da058;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d1940()
{
    float v = DAT_1459da03c;
    DAT_1459da050 = v;
    DAT_1459da054 = v;
    DAT_1459da058 = v;
}
}   // namespace f4m_1429d1940

// @f4 0x1429d1970
namespace f4m_1429d1970 {
extern "C" float DAT_1436f0d34;
extern "C" float DAT_1459da040;
extern "C" float DAT_1459da044;
extern "C" float DAT_1459da048;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d1970()
{
    float v = DAT_1436f0d34;
    DAT_1459da040 = v;
    DAT_1459da044 = v;
    DAT_1459da048 = v;
}
}   // namespace f4m_1429d1970

// @f4 0x1429d19a0
namespace f4m_1429d19a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6c6a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d19a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6c6a0);
}
}   // namespace f4m_1429d19a0

// @f4 0x1429d19d0
namespace f4m_1429d19d0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429d19d0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429d19d0

// @f4 0x1429d19e0
namespace f4m_1429d19e0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d19e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429d19e0

// @f4 0x1429d1a30
namespace f4m_1429d1a30 {
void FUN_142b6c700();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1a30()
{
    FUN_142936bcc(FUN_142b6c700);
}
}   // namespace f4m_1429d1a30

// @f4 0x1429d1a40
namespace f4m_1429d1a40 {
void FUN_142b6c710();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1a40()
{
    FUN_142936bcc(FUN_142b6c710);
}
}   // namespace f4m_1429d1a40

// @f4 0x1429d1a50
namespace f4m_1429d1a50 {
void FUN_142b6c720();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1a50()
{
    FUN_142936bcc(FUN_142b6c720);
}
}   // namespace f4m_1429d1a50

// @f4 0x1429d1a60
namespace f4m_1429d1a60 {
void FUN_142b6c730();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1a60()
{
    FUN_142936bcc(FUN_142b6c730);
}
}   // namespace f4m_1429d1a60

// @f4 0x1429d1a70
namespace f4m_1429d1a70 {
void FUN_142b6c740();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1a70()
{
    FUN_142936bcc(FUN_142b6c740);
}
}   // namespace f4m_1429d1a70

// @f4 0x1429d1a80
namespace f4m_1429d1a80 {
void FUN_142b6c750();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1a80()
{
    FUN_142936bcc(FUN_142b6c750);
}
}   // namespace f4m_1429d1a80

// @f4 0x1429d1a90
namespace f4m_1429d1a90 {
void FUN_142b6c760();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1a90()
{
    FUN_142936bcc(FUN_142b6c760);
}
}   // namespace f4m_1429d1a90

// @f4 0x1429d1aa0
namespace f4m_1429d1aa0 {
void FUN_142b6c770();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1aa0()
{
    FUN_142936bcc(FUN_142b6c770);
}
}   // namespace f4m_1429d1aa0

// @f4 0x1429d1ab0
namespace f4m_1429d1ab0 {
void FUN_142b6c780();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1ab0()
{
    FUN_142936bcc(FUN_142b6c780);
}
}   // namespace f4m_1429d1ab0

// @f4 0x1429d1ac0
namespace f4m_1429d1ac0 {
extern float DAT_1459da080;
extern float DAT_142c494e8;
extern float DAT_1459da08c;

void FUN_1429d1ac0()
{
	DAT_1459da08c = DAT_142c494e8 * DAT_1459da080;
}
}   // namespace f4m_1429d1ac0

// @f4 0x1429d1ae0
namespace f4m_1429d1ae0 {
extern float DAT_1459da080;
extern float DAT_142c54434;
extern float DAT_1459da0e4;

void FUN_1429d1ae0()
{
	DAT_1459da0e4 = DAT_142c54434 * DAT_1459da080;
}
}   // namespace f4m_1429d1ae0

// @f4 0x1429d1b00
namespace f4m_1429d1b00 {
extern float DAT_1436f0e08;
extern float DAT_1459da080;

void FUN_1429d1b00()
{
    DAT_1459da080 = DAT_1436f0e08;
}
}   // namespace f4m_1429d1b00

// @f4 0x1429d1b20
namespace f4m_1429d1b20 {
extern float DAT_1459da080;
extern float DAT_142c66a6c;
extern float DAT_1459da0e0;

void FUN_1429d1b20()
{
	DAT_1459da0e0 = DAT_142c66a6c * DAT_1459da080;
}
}   // namespace f4m_1429d1b20

// @f4 0x1429d1b40
namespace f4m_1429d1b40 {
extern float DAT_1459da080;
extern float DAT_142c9737c;
extern float DAT_1459da0e8;

void FUN_1429d1b40()
{
	DAT_1459da0e8 = DAT_142c9737c * DAT_1459da080;
}
}   // namespace f4m_1429d1b40

// @f4 0x1429d1b60
namespace f4m_1429d1b60 {
extern unsigned char DAT_1459da078[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d1b60()
{
	FUN_1414a5bf0(DAT_1459da078, 0);
}
}   // namespace f4m_1429d1b60

// @f4 0x1429d1b70
namespace f4m_1429d1b70 {
extern unsigned char DAT_1459da0c0[];
extern unsigned char DAT_1459da0d0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b6c790();

void FUN_1429d1b70()
{
    FUN_141b10fd0(DAT_1459da0c0);
    FUN_141b10d00(DAT_1459da0d0);
    FUN_142936bcc(FUN_142b6c790);
}
}   // namespace f4m_1429d1b70

// @f4 0x1429d1ba0
namespace f4m_1429d1ba0 {
extern float DAT_1436f0e18;
extern float DAT_1459da074;

void FUN_1429d1ba0()
{
    DAT_1459da074 = 1.0f / DAT_1436f0e18;
}
}   // namespace f4m_1429d1ba0

// @f4 0x1429d1bc0
namespace f4m_1429d1bc0 {
extern float DAT_1459da08c;
extern float DAT_1459da090;

void FUN_1429d1bc0()
{
    DAT_1459da090 = DAT_1459da08c;
}
}   // namespace f4m_1429d1bc0

// @f4 0x1429d1be0
namespace f4m_1429d1be0 {
extern float DAT_1459da08c;
extern float DAT_1459da094;

void FUN_1429d1be0()
{
    DAT_1459da094 = DAT_1459da08c;
}
}   // namespace f4m_1429d1be0

// @f4 0x1429d1c00
namespace f4m_1429d1c00 {
extern float DAT_1459da080;
extern float DAT_1459da084;

void FUN_1429d1c00()
{
    DAT_1459da084 = DAT_1459da080;
}
}   // namespace f4m_1429d1c00

// @f4 0x1429d1c20
namespace f4m_1429d1c20 {
extern float DAT_1459da080;
extern float DAT_1459da088;

void FUN_1429d1c20()
{
    DAT_1459da088 = DAT_1459da080;
}
}   // namespace f4m_1429d1c20

// @f4 0x1429d1c40
namespace f4m_1429d1c40 {
void FUN_142b6c7f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1c40()
{
    FUN_142936bcc(FUN_142b6c7f0);
}
}   // namespace f4m_1429d1c40

// @f4 0x1429d1c50
namespace f4m_1429d1c50 {
class BSFixedString;

extern BSFixedString DAT_1459da0b8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6c850();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d1c50()
{
    FUN_141b41d40(&DAT_1459da0b8, "ScriptObject");
    FUN_142936bcc(FUN_142b6c850);
}
}   // namespace f4m_1429d1c50

// @f4 0x1429d1c80
namespace f4m_1429d1c80 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1459da098[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6c860();

void FUN_1429d1c80()
{
    FUN_141b41d40(DAT_1459da098, DAT_142c4bb83);
    FUN_142936bcc(FUN_142b6c860);
}
}   // namespace f4m_1429d1c80

// @f4 0x1429d1cb0
namespace f4m_1429d1cb0 {
class BSFixedString;

extern BSFixedString DAT_1459da0b0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6c870();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d1cb0()
{
    FUN_141b41d40(&DAT_1459da0b0, "self");
    FUN_142936bcc(FUN_142b6c870);
}
}   // namespace f4m_1429d1cb0

// @f4 0x1429d1ce0
namespace f4m_1429d1ce0 {
class BSFixedString;

extern BSFixedString DAT_1459da0a8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6c880();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d1ce0()
{
    FUN_141b41d40(&DAT_1459da0a8, "::State");
    FUN_142936bcc(FUN_142b6c880);
}
}   // namespace f4m_1429d1ce0

// @f4 0x1429d1d10
namespace f4m_1429d1d10 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1459da0a0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6c890();

void FUN_1429d1d10()
{
    FUN_141b41d40(DAT_1459da0a0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142b6c890);
}
}   // namespace f4m_1429d1d10

// @f4 0x1429d1d40
namespace f4m_1429d1d40 {
extern float DAT_1459da074;
extern float DAT_1459da100;
extern float DAT_1459da104;
extern float DAT_1459da108;

// Stores one shared float constant into three consecutive float globals.
void FUN_1429d1d40()
{
    DAT_1459da100 = DAT_1459da074;
    DAT_1459da104 = DAT_1459da074;
    DAT_1459da108 = DAT_1459da074;
}
}   // namespace f4m_1429d1d40

// @f4 0x1429d1d70
namespace f4m_1429d1d70 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern float DAT_1436f0e18;
extern float DAT_1459da0f0;
extern float DAT_1459da0f4;
extern float DAT_1459da0f8;

void FUN_1429d1d70()
{
    float value = DAT_1436f0e18;
    DAT_1459da0f0 = value;
    DAT_1459da0f4 = value;
    DAT_1459da0f8 = value;
}
}   // namespace f4m_1429d1d70

// @f4 0x1429d1da0
namespace f4m_1429d1da0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6c8a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d1da0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6c8a0);
}
}   // namespace f4m_1429d1da0

// @f4 0x1429d1dd0
namespace f4m_1429d1dd0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429d1dd0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429d1dd0

// @f4 0x1429d1de0
namespace f4m_1429d1de0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d1de0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429d1de0

// @f4 0x1429d1e30
namespace f4m_1429d1e30 {
void FUN_142b6c900();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1e30()
{
    FUN_142936bcc(FUN_142b6c900);
}
}   // namespace f4m_1429d1e30

// @f4 0x1429d1e40
namespace f4m_1429d1e40 {
void FUN_142b6c910();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1e40()
{
    FUN_142936bcc(FUN_142b6c910);
}
}   // namespace f4m_1429d1e40

// @f4 0x1429d1e50
namespace f4m_1429d1e50 {
void FUN_142b6c920();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1e50()
{
    FUN_142936bcc(FUN_142b6c920);
}
}   // namespace f4m_1429d1e50

// @f4 0x1429d1e60
namespace f4m_1429d1e60 {
void FUN_142b6c930();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1e60()
{
    FUN_142936bcc(FUN_142b6c930);
}
}   // namespace f4m_1429d1e60

// @f4 0x1429d1e70
namespace f4m_1429d1e70 {
void FUN_142b6c940();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1e70()
{
    FUN_142936bcc(FUN_142b6c940);
}
}   // namespace f4m_1429d1e70

// @f4 0x1429d1e80
namespace f4m_1429d1e80 {
void FUN_142b6c950();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1e80()
{
    FUN_142936bcc(FUN_142b6c950);
}
}   // namespace f4m_1429d1e80

// @f4 0x1429d1e90
namespace f4m_1429d1e90 {
void FUN_142b6c960();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1e90()
{
    FUN_142936bcc(FUN_142b6c960);
}
}   // namespace f4m_1429d1e90

// @f4 0x1429d1ea0
namespace f4m_1429d1ea0 {
void FUN_142b6c970();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1ea0()
{
    FUN_142936bcc(FUN_142b6c970);
}
}   // namespace f4m_1429d1ea0

// @f4 0x1429d1eb0
namespace f4m_1429d1eb0 {
void FUN_142b6c980();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1eb0()
{
    FUN_142936bcc(FUN_142b6c980);
}
}   // namespace f4m_1429d1eb0

// @f4 0x1429d1ec0
namespace f4m_1429d1ec0 {
void FUN_142b6c990();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1ec0()
{
    FUN_142936bcc(FUN_142b6c990);
}
}   // namespace f4m_1429d1ec0

// @f4 0x1429d1ed0
namespace f4m_1429d1ed0 {
void FUN_142b6c9a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1ed0()
{
    FUN_142936bcc(FUN_142b6c9a0);
}
}   // namespace f4m_1429d1ed0

// @f4 0x1429d1ee0
namespace f4m_1429d1ee0 {
void FUN_142b6c9b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1ee0()
{
    FUN_142936bcc(FUN_142b6c9b0);
}
}   // namespace f4m_1429d1ee0

// @f4 0x1429d1ef0
namespace f4m_1429d1ef0 {
void FUN_142b6c9c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1ef0()
{
    FUN_142936bcc(FUN_142b6c9c0);
}
}   // namespace f4m_1429d1ef0

// @f4 0x1429d1f00
namespace f4m_1429d1f00 {
void FUN_142b6c9d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1f00()
{
    FUN_142936bcc(FUN_142b6c9d0);
}
}   // namespace f4m_1429d1f00

// @f4 0x1429d1f10
namespace f4m_1429d1f10 {
void FUN_142b6c9e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d1f10()
{
    FUN_142936bcc(FUN_142b6c9e0);
}
}   // namespace f4m_1429d1f10

// @f4 0x1429d1f20
namespace f4m_1429d1f20 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6c9f0();
extern uint64_t DAT_1458cd128;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d1f20() {
    FUN_141b41ca0(&DAT_1458cd128);
    FUN_142936bcc(DAT_142b6c9f0);
}
}   // namespace f4m_1429d1f20

// @f4 0x1429d1f40
namespace f4m_1429d1f40 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6ca00();
extern uint64_t DAT_1459da1c0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d1f40() {
    FUN_141b41ca0(&DAT_1459da1c0);
    FUN_142936bcc(DAT_142b6ca00);
}
}   // namespace f4m_1429d1f40

// @f4 0x1429d1f60
namespace f4m_1429d1f60 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6ca10();
extern uint64_t DAT_1438cd008;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d1f60() {
    FUN_141b41ca0(&DAT_1438cd008);
    FUN_142936bcc(DAT_142b6ca10);
}
}   // namespace f4m_1429d1f60

// @f4 0x1429d1f80
namespace f4m_1429d1f80 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6ca20();
extern uint64_t DAT_1458cd050;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d1f80() {
    FUN_141b41ca0(&DAT_1458cd050);
    FUN_142936bcc(DAT_142b6ca20);
}
}   // namespace f4m_1429d1f80

// @f4 0x1429d1fa0
namespace f4m_1429d1fa0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6ca30();
extern uint64_t DAT_1458cd120;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d1fa0() {
    FUN_141b41ca0(&DAT_1458cd120);
    FUN_142936bcc(DAT_142b6ca30);
}
}   // namespace f4m_1429d1fa0

// @f4 0x1429d1fc0
namespace f4m_1429d1fc0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6ca40();
extern uint64_t DAT_1459da1c8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d1fc0() {
    FUN_141b41ca0(&DAT_1459da1c8);
    FUN_142936bcc(DAT_142b6ca40);
}
}   // namespace f4m_1429d1fc0

// @f4 0x1429d1fe0
namespace f4m_1429d1fe0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6ca50();
extern uint64_t DAT_1458cd130;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429d1fe0() {
    FUN_141b41ca0(&DAT_1458cd130);
    FUN_142936bcc(DAT_142b6ca50);
}
}   // namespace f4m_1429d1fe0

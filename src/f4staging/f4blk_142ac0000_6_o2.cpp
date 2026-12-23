// src/f4staging/f4blk_142ac0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142ac6250
namespace f4m_142ac6250 {
extern float DAT_145adb134;
extern float DAT_142c494e8;
extern float DAT_145adb130;

void FUN_142ac6250()
{
	DAT_145adb130 = DAT_142c494e8 * DAT_145adb134;
}
}   // namespace f4m_142ac6250

// @f4 0x142ac6270
namespace f4m_142ac6270 {
extern float DAT_1438054c0;
extern float DAT_145adb134;

void FUN_142ac6270()
{
    DAT_145adb134 = DAT_1438054c0;
}
}   // namespace f4m_142ac6270

// @f4 0x142ac6290
namespace f4m_142ac6290 {
extern unsigned char DAT_145adb140[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac6290()
{
	FUN_1414a5bf0(DAT_145adb140, 0);
}
}   // namespace f4m_142ac6290

// @f4 0x142ac62a0
namespace f4m_142ac62a0 {
extern float DAT_1438054f4;
extern float DAT_145adb150;

float FUN_142ac62a0()
{
    DAT_145adb150 = 1.0f / DAT_1438054f4;
    return 1.0f / DAT_1438054f4;
}
}   // namespace f4m_142ac62a0

// @f4 0x142ac6330
namespace f4m_142ac6330 {
extern float DAT_145adb130;
extern float DAT_145adb14c;

void FUN_142ac6330()
{
    DAT_145adb14c = DAT_145adb130;
}
}   // namespace f4m_142ac6330

// @f4 0x142ac6350
namespace f4m_142ac6350 {
extern float DAT_145adb130;
extern float DAT_145adb138;

void FUN_142ac6350()
{
    DAT_145adb138 = DAT_145adb130;
}
}   // namespace f4m_142ac6350

// @f4 0x142ac6370
namespace f4m_142ac6370 {
extern float DAT_145adb134;
extern float DAT_145adb13c;

void FUN_142ac6370()
{
    DAT_145adb13c = DAT_145adb134;
}
}   // namespace f4m_142ac6370

// @f4 0x142ac6390
namespace f4m_142ac6390 {
extern float DAT_145adb134;
extern float DAT_145adb148;

void FUN_142ac6390()
{
    DAT_145adb148 = DAT_145adb134;
}
}   // namespace f4m_142ac6390

// @f4 0x142ac6420
namespace f4m_142ac6420 {
extern float DAT_145adb150;
extern float DAT_145adb170;
extern float DAT_145adb174;
extern float DAT_145adb178;

void FUN_142ac6420()
{
	DAT_145adb170 = DAT_145adb150;
	DAT_145adb174 = DAT_145adb150;
	DAT_145adb178 = DAT_145adb150;
}
}   // namespace f4m_142ac6420

// @f4 0x142ac6450
namespace f4m_142ac6450 {
extern float DAT_1438054f4;
extern float DAT_145adb160;
extern float DAT_145adb164;
extern float DAT_145adb168;

void FUN_142ac6450()
{
	DAT_145adb160 = DAT_1438054f4;
	DAT_145adb164 = DAT_1438054f4;
	DAT_145adb168 = DAT_1438054f4;
}
}   // namespace f4m_142ac6450

// @f4 0x142ac6480
namespace f4m_142ac6480 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern float DAT_145adb1e0;
extern float DAT_145adb1e4;
extern float DAT_145adb1e8;

void FUN_142ac6480()
{
    DAT_145adb1e0 = DAT_145c08da0;
    DAT_145adb1e4 = DAT_145c08da4;
    DAT_145adb1e8 = DAT_145c08da8;
}
}   // namespace f4m_142ac6480

// @f4 0x142ac64c0
namespace f4m_142ac64c0 {
struct Matrix3_142ac64c0 {
    __m128 rows[3];
};
extern Matrix3_142ac64c0 DAT_145c08e40;
extern Matrix3_142ac64c0 DAT_145adb1f0;

// Copies the 3x4 matrix at 0x145c08e40 into 0x145adb1f0.
void FUN_142ac64c0()
{
    DAT_145adb1f0 = DAT_145c08e40;
}
}   // namespace f4m_142ac64c0

// @f4 0x142ac64f0
namespace f4m_142ac64f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bf0380();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac64f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bf0380);
}
}   // namespace f4m_142ac64f0

// @f4 0x142ac6520
namespace f4m_142ac6520 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac6520()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac6520

// @f4 0x142ac6530
namespace f4m_142ac6530 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac6530()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac6530

// @f4 0x142ac6580
namespace f4m_142ac6580 {
void FUN_142bf03e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac6580()
{
    FUN_142936bcc(FUN_142bf03e0);
}
}   // namespace f4m_142ac6580

// @f4 0x142ac6590
namespace f4m_142ac6590 {
void FUN_142bf03f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac6590()
{
    FUN_142936bcc(FUN_142bf03f0);
}
}   // namespace f4m_142ac6590

// @f4 0x142ac65a0
namespace f4m_142ac65a0 {
void FUN_142bf0400();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac65a0()
{
    FUN_142936bcc(FUN_142bf0400);
}
}   // namespace f4m_142ac65a0

// @f4 0x142ac65b0
namespace f4m_142ac65b0 {
void FUN_142bf0410();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac65b0()
{
    FUN_142936bcc(FUN_142bf0410);
}
}   // namespace f4m_142ac65b0

// @f4 0x142ac65c0
namespace f4m_142ac65c0 {
void FUN_142bf0420();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac65c0()
{
    FUN_142936bcc(FUN_142bf0420);
}
}   // namespace f4m_142ac65c0

// @f4 0x142ac65d0
namespace f4m_142ac65d0 {
void FUN_142bf0430();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac65d0()
{
    FUN_142936bcc(FUN_142bf0430);
}
}   // namespace f4m_142ac65d0

// @f4 0x142ac65e0
namespace f4m_142ac65e0 {
void FUN_142bf0440();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac65e0()
{
    FUN_142936bcc(FUN_142bf0440);
}
}   // namespace f4m_142ac65e0

// @f4 0x142ac65f0
namespace f4m_142ac65f0 {
void FUN_142bf0470();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac65f0()
{
    FUN_142936bcc(FUN_142bf0470);
}
}   // namespace f4m_142ac65f0

// @f4 0x142ac6600
namespace f4m_142ac6600 {
extern unsigned char DAT_145adb250[];
void FUN_141259da0(void*);

void FUN_142ac6600()
{
    FUN_141259da0(DAT_145adb250);
}
}   // namespace f4m_142ac6600

// @f4 0x142ac6610
namespace f4m_142ac6610 {
extern float DAT_145adb1b0;
extern float DAT_142c494e8;
extern float DAT_145adb1bc;

void FUN_142ac6610()
{
	DAT_145adb1bc = DAT_142c494e8 * DAT_145adb1b0;
}
}   // namespace f4m_142ac6610

// @f4 0x142ac6630
namespace f4m_142ac6630 {
extern float DAT_143805578;
extern float DAT_145adb1b0;

void FUN_142ac6630()
{
    DAT_145adb1b0 = DAT_143805578;
}
}   // namespace f4m_142ac6630

// @f4 0x142ac6650
namespace f4m_142ac6650 {
extern unsigned char DAT_145adb1a8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac6650()
{
	FUN_1414a5bf0(DAT_145adb1a8, 0);
}
}   // namespace f4m_142ac6650

// @f4 0x142ac6660
namespace f4m_142ac6660 {
extern float DAT_1438055ac;
extern float DAT_145adb1c4;

float FUN_142ac6660()
{
    DAT_145adb1c4 = 1.0f / DAT_1438055ac;
    return 1.0f / DAT_1438055ac;
}
}   // namespace f4m_142ac6660

// @f4 0x142ac6d10
namespace f4m_142ac6d10 {
extern float DAT_145adb1bc;
extern float DAT_145adb1c0;

void FUN_142ac6d10()
{
    DAT_145adb1c0 = DAT_145adb1bc;
}
}   // namespace f4m_142ac6d10

// @f4 0x142ac6da0
namespace f4m_142ac6da0 {
extern float DAT_145adb1b0;
extern float DAT_145adb1b4;

void FUN_142ac6da0()
{
    DAT_145adb1b4 = DAT_145adb1b0;
}
}   // namespace f4m_142ac6da0

// @f4 0x142ac6dc0
namespace f4m_142ac6dc0 {
extern float DAT_145adb1b0;
extern float DAT_145adb1b8;

void FUN_142ac6dc0()
{
    DAT_145adb1b8 = DAT_145adb1b0;
}
}   // namespace f4m_142ac6dc0

// @f4 0x142ac6de0
namespace f4m_142ac6de0 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_14125a030();

uint64_t FUN_142ac6de0()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "BookMenu", (void*)&FUN_14125a030, 0);
}
}   // namespace f4m_142ac6de0

// @f4 0x142ac6e20
namespace f4m_142ac6e20 {
class BSFixedString;

extern BSFixedString DAT_145adb228;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf0900();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac6e20()
{
    FUN_141b41d40(&DAT_145adb228, "Close");
    FUN_142936bcc(FUN_142bf0900);
}
}   // namespace f4m_142ac6e20

// @f4 0x142ac6e50
namespace f4m_142ac6e50 {
class BSFixedString;

extern BSFixedString DAT_145adb230;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf0910();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac6e50()
{
    FUN_141b41d40(&DAT_145adb230, "PageForward");
    FUN_142936bcc(FUN_142bf0910);
}
}   // namespace f4m_142ac6e50

// @f4 0x142ac6e80
namespace f4m_142ac6e80 {
class BSFixedString;

extern BSFixedString DAT_145adb220;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf0920();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac6e80()
{
    FUN_141b41d40(&DAT_145adb220, "Open");
    FUN_142936bcc(FUN_142bf0920);
}
}   // namespace f4m_142ac6e80

// @f4 0x142ac6eb0
namespace f4m_142ac6eb0 {
class BSFixedString;

extern BSFixedString DAT_145adb240;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf0930();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac6eb0()
{
    FUN_141b41d40(&DAT_145adb240, "bPageFlipping");
    FUN_142936bcc(FUN_142bf0930);
}
}   // namespace f4m_142ac6eb0

// @f4 0x142ac6ee0
namespace f4m_142ac6ee0 {
class BSFixedString;

extern BSFixedString DAT_145adb238;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142bf0940();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142ac6ee0()
{
    FUN_141b41d40(&DAT_145adb238, "PageBack");
    FUN_142936bcc(FUN_142bf0940);
}
}   // namespace f4m_142ac6ee0

// @f4 0x142ac6f10
namespace f4m_142ac6f10 {
extern float DAT_145adb1c4;
extern float DAT_145adb2c0;
extern float DAT_145adb2c4;
extern float DAT_145adb2c8;

void FUN_142ac6f10()
{
	DAT_145adb2c0 = DAT_145adb1c4;
	DAT_145adb2c4 = DAT_145adb1c4;
	DAT_145adb2c8 = DAT_145adb1c4;
}
}   // namespace f4m_142ac6f10

// @f4 0x142ac6f40
namespace f4m_142ac6f40 {
extern float DAT_1438055ac;
extern float DAT_145adb2b0;
extern float DAT_145adb2b4;
extern float DAT_145adb2b8;

void FUN_142ac6f40()
{
	DAT_145adb2b0 = DAT_1438055ac;
	DAT_145adb2b4 = DAT_1438055ac;
	DAT_145adb2b8 = DAT_1438055ac;
}
}   // namespace f4m_142ac6f40

// @f4 0x142ac6f70
namespace f4m_142ac6f70 {
extern unsigned char DAT_145adb488[];
extern unsigned char DAT_145adb498[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf0950();

void FUN_142ac6f70()
{
    FUN_141b10fd0(DAT_145adb488);
    FUN_141b10d00(DAT_145adb498);
    FUN_142936bcc(FUN_142bf0950);
}
}   // namespace f4m_142ac6f70

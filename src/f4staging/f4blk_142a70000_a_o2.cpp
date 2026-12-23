// src/f4staging/f4blk_142a70000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a7a000
namespace f4m_142a7a000 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8b20;

void FUN_142a7a000()
{
    FUN_142936bcc(&DAT_142bc8b20);
}
}   // namespace f4m_142a7a000

// @f4 0x142a7a010
namespace f4m_142a7a010 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8b30;

void FUN_142a7a010()
{
    FUN_142936bcc(&DAT_142bc8b30);
}
}   // namespace f4m_142a7a010

// @f4 0x142a7a020
namespace f4m_142a7a020 {
typedef void (*ExitCallback)();

void DAT_142bc8b40();
int FUN_142936bcc(ExitCallback callback);

int FUN_142a7a020()
{
    return FUN_142936bcc(DAT_142bc8b40);
}
}   // namespace f4m_142a7a020

// @f4 0x142a7a030
namespace f4m_142a7a030 {
extern float DAT_145a61208;
extern float DAT_142c494e8;
extern float DAT_145a61214;

void FUN_142a7a030()
{
	DAT_145a61214 = DAT_142c494e8 * DAT_145a61208;
}
}   // namespace f4m_142a7a030

// @f4 0x142a7a050
namespace f4m_142a7a050 {
extern float DAT_143762518;
extern float DAT_145a61208;

void FUN_142a7a050()
{
    DAT_145a61208 = DAT_143762518;
}
}   // namespace f4m_142a7a050

// @f4 0x142a7a070
namespace f4m_142a7a070 {
extern unsigned char DAT_145a61200[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7a070()
{
	FUN_1414a5bf0(DAT_145a61200, 0);
}
}   // namespace f4m_142a7a070

// @f4 0x142a7a080
namespace f4m_142a7a080 {
extern float DAT_14376254c;
extern float DAT_145a6121c;

float FUN_142a7a080()
{
    DAT_145a6121c = 1.0f / DAT_14376254c;
    return 1.0f / DAT_14376254c;
}
}   // namespace f4m_142a7a080

// @f4 0x142a7a260
namespace f4m_142a7a260 {
extern float DAT_145a61214;
extern float DAT_145a61218;

void FUN_142a7a260()
{
    DAT_145a61218 = DAT_145a61214;
}
}   // namespace f4m_142a7a260

// @f4 0x142a7a280
namespace f4m_142a7a280 {
extern float DAT_145a61208;
extern float DAT_145a6120c;

void FUN_142a7a280()
{
    DAT_145a6120c = DAT_145a61208;
}
}   // namespace f4m_142a7a280

// @f4 0x142a7a2a0
namespace f4m_142a7a2a0 {
extern float DAT_145a61208;
extern float DAT_145a61210;

void FUN_142a7a2a0()
{
    DAT_145a61210 = DAT_145a61208;
}
}   // namespace f4m_142a7a2a0

// @f4 0x142a7a2c0
namespace f4m_142a7a2c0 {
extern float DAT_145a6121c;
extern float DAT_145a61230;
extern float DAT_145a61234;
extern float DAT_145a61238;

void FUN_142a7a2c0()
{
	DAT_145a61230 = DAT_145a6121c;
	DAT_145a61234 = DAT_145a6121c;
	DAT_145a61238 = DAT_145a6121c;
}
}   // namespace f4m_142a7a2c0

// @f4 0x142a7a2f0
namespace f4m_142a7a2f0 {
extern float DAT_14376254c;
extern float DAT_145a61220;
extern float DAT_145a61224;
extern float DAT_145a61228;

void FUN_142a7a2f0()
{
	DAT_145a61220 = DAT_14376254c;
	DAT_145a61224 = DAT_14376254c;
	DAT_145a61228 = DAT_14376254c;
}
}   // namespace f4m_142a7a2f0

// @f4 0x142a7a320
namespace f4m_142a7a320 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc8c50();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a7a320() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc8c50);
}
}   // namespace f4m_142a7a320

// @f4 0x142a7a350
namespace f4m_142a7a350 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a7a350()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a7a350

// @f4 0x142a7a360
namespace f4m_142a7a360 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7a360()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a7a360

// @f4 0x142a7a3b0
namespace f4m_142a7a3b0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8cb0;

void FUN_142a7a3b0()
{
    FUN_142936bcc(&DAT_142bc8cb0);
}
}   // namespace f4m_142a7a3b0

// @f4 0x142a7a3c0
namespace f4m_142a7a3c0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8cc0;

void FUN_142a7a3c0()
{
    FUN_142936bcc(&DAT_142bc8cc0);
}
}   // namespace f4m_142a7a3c0

// @f4 0x142a7a3d0
namespace f4m_142a7a3d0 {
extern unsigned char DAT_145a61328[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7a3d0()
{
	FUN_1414a5bf0(DAT_145a61328, 0);
}
}   // namespace f4m_142a7a3d0

// @f4 0x142a7a500
namespace f4m_142a7a500 {
extern float DAT_145a61428;
extern float DAT_142c494e8;
extern float DAT_145a61434;

void FUN_142a7a500()
{
	DAT_145a61434 = DAT_142c494e8 * DAT_145a61428;
}
}   // namespace f4m_142a7a500

// @f4 0x142a7a520
namespace f4m_142a7a520 {
extern float DAT_1437636e8;
extern float DAT_145a61428;

void FUN_142a7a520()
{
    DAT_145a61428 = DAT_1437636e8;
}
}   // namespace f4m_142a7a520

// @f4 0x142a7a540
namespace f4m_142a7a540 {
extern unsigned char DAT_145a61420[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7a540()
{
	FUN_1414a5bf0(DAT_145a61420, 0);
}
}   // namespace f4m_142a7a540

// @f4 0x142a7a550
namespace f4m_142a7a550 {
extern float DAT_14376371c;
extern float DAT_145a6143c;

float FUN_142a7a550()
{
    DAT_145a6143c = 1.0f / DAT_14376371c;
    return 1.0f / DAT_14376371c;
}
}   // namespace f4m_142a7a550

// @f4 0x142a7a570
namespace f4m_142a7a570 {
extern float DAT_145a61434;
extern float DAT_145a61438;

void FUN_142a7a570()
{
    DAT_145a61438 = DAT_145a61434;
}
}   // namespace f4m_142a7a570

// @f4 0x142a7a590
namespace f4m_142a7a590 {
extern float DAT_145a61428;
extern float DAT_145a6142c;

void FUN_142a7a590()
{
    DAT_145a6142c = DAT_145a61428;
}
}   // namespace f4m_142a7a590

// @f4 0x142a7a5b0
namespace f4m_142a7a5b0 {
extern float DAT_145a61428;
extern float DAT_145a61430;

void FUN_142a7a5b0()
{
    DAT_145a61430 = DAT_145a61428;
}
}   // namespace f4m_142a7a5b0

// @f4 0x142a7a5d0
namespace f4m_142a7a5d0 {
extern float DAT_145a6143c;
extern float DAT_145a61450;
extern float DAT_145a61454;
extern float DAT_145a61458;

void FUN_142a7a5d0()
{
	DAT_145a61450 = DAT_145a6143c;
	DAT_145a61454 = DAT_145a6143c;
	DAT_145a61458 = DAT_145a6143c;
}
}   // namespace f4m_142a7a5d0

// @f4 0x142a7a600
namespace f4m_142a7a600 {
extern float DAT_14376371c;
extern float DAT_145a61440;
extern float DAT_145a61444;
extern float DAT_145a61448;

void FUN_142a7a600()
{
	DAT_145a61440 = DAT_14376371c;
	DAT_145a61444 = DAT_14376371c;
	DAT_145a61448 = DAT_14376371c;
}
}   // namespace f4m_142a7a600

// @f4 0x142a7a630
namespace f4m_142a7a630 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc8da0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a7a630() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc8da0);
}
}   // namespace f4m_142a7a630

// @f4 0x142a7a660
namespace f4m_142a7a660 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a7a660()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a7a660

// @f4 0x142a7a670
namespace f4m_142a7a670 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7a670()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a7a670

// @f4 0x142a7a6c0
namespace f4m_142a7a6c0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8e00;

void FUN_142a7a6c0()
{
    FUN_142936bcc(&DAT_142bc8e00);
}
}   // namespace f4m_142a7a6c0

// @f4 0x142a7a6d0
namespace f4m_142a7a6d0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8e10;

void FUN_142a7a6d0()
{
    FUN_142936bcc(&DAT_142bc8e10);
}
}   // namespace f4m_142a7a6d0

// @f4 0x142a7a6e0
namespace f4m_142a7a6e0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8e20;

void FUN_142a7a6e0()
{
    FUN_142936bcc(&DAT_142bc8e20);
}
}   // namespace f4m_142a7a6e0

// @f4 0x142a7a6f0
namespace f4m_142a7a6f0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8e30;

void FUN_142a7a6f0()
{
    FUN_142936bcc(&DAT_142bc8e30);
}
}   // namespace f4m_142a7a6f0

// @f4 0x142a7a700
namespace f4m_142a7a700 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8e40;

void FUN_142a7a700()
{
    FUN_142936bcc(&DAT_142bc8e40);
}
}   // namespace f4m_142a7a700

// @f4 0x142a7a710
namespace f4m_142a7a710 {
extern int32_t DAT_143730340;
extern float DAT_145a61484;

// Stores the square of the setting at 0x143730340 as a float in 0x145a61484.
void FUN_142a7a710()
{
    DAT_145a61484 = static_cast<float>(DAT_143730340 * DAT_143730340);
}
}   // namespace f4m_142a7a710

// @f4 0x142a7a730
namespace f4m_142a7a730 {
extern int32_t DAT_143730358;
extern float DAT_145a61480;

// Stores the square of the setting at 0x143730358 as a float in 0x145a61480.
void FUN_142a7a730()
{
    DAT_145a61480 = static_cast<float>(DAT_143730358 * DAT_143730358);
}
}   // namespace f4m_142a7a730

// @f4 0x142a7a750
namespace f4m_142a7a750 {
extern float DAT_145a61468;
extern float DAT_142c494e8;
extern float DAT_145a61474;

void FUN_142a7a750()
{
	DAT_145a61474 = DAT_142c494e8 * DAT_145a61468;
}
}   // namespace f4m_142a7a750

// @f4 0x142a7a770
namespace f4m_142a7a770 {
extern float DAT_1437637a8;
extern float DAT_145a61468;

void FUN_142a7a770()
{
    DAT_145a61468 = DAT_1437637a8;
}
}   // namespace f4m_142a7a770

// @f4 0x142a7a790
namespace f4m_142a7a790 {
extern unsigned char DAT_145a61460[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7a790()
{
	FUN_1414a5bf0(DAT_145a61460, 0);
}
}   // namespace f4m_142a7a790

// @f4 0x142a7a7a0
namespace f4m_142a7a7a0 {
extern float DAT_1437637dc;
extern float DAT_145a6147c;

float FUN_142a7a7a0()
{
    DAT_145a6147c = 1.0f / DAT_1437637dc;
    return 1.0f / DAT_1437637dc;
}
}   // namespace f4m_142a7a7a0

// @f4 0x142a7a830
namespace f4m_142a7a830 {
extern float DAT_145a61474;
extern float DAT_145a61478;

void FUN_142a7a830()
{
    DAT_145a61478 = DAT_145a61474;
}
}   // namespace f4m_142a7a830

// @f4 0x142a7a850
namespace f4m_142a7a850 {
extern float DAT_145a61468;
extern float DAT_145a6146c;

void FUN_142a7a850()
{
    DAT_145a6146c = DAT_145a61468;
}
}   // namespace f4m_142a7a850

// @f4 0x142a7a870
namespace f4m_142a7a870 {
extern float DAT_145a61468;
extern float DAT_145a61470;

void FUN_142a7a870()
{
    DAT_145a61470 = DAT_145a61468;
}
}   // namespace f4m_142a7a870

// @f4 0x142a7a890
namespace f4m_142a7a890 {
extern float DAT_145a6147c;
extern float DAT_145a614a0;
extern float DAT_145a614a4;
extern float DAT_145a614a8;

void FUN_142a7a890()
{
	DAT_145a614a0 = DAT_145a6147c;
	DAT_145a614a4 = DAT_145a6147c;
	DAT_145a614a8 = DAT_145a6147c;
}
}   // namespace f4m_142a7a890

// @f4 0x142a7a8c0
namespace f4m_142a7a8c0 {
extern float DAT_1437637dc;
extern float DAT_145a61490;
extern float DAT_145a61494;
extern float DAT_145a61498;

void FUN_142a7a8c0()
{
	DAT_145a61490 = DAT_1437637dc;
	DAT_145a61494 = DAT_1437637dc;
	DAT_145a61498 = DAT_1437637dc;
}
}   // namespace f4m_142a7a8c0

// @f4 0x142a7a8f0
namespace f4m_142a7a8f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc9500();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a7a8f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc9500);
}
}   // namespace f4m_142a7a8f0

// @f4 0x142a7a920
namespace f4m_142a7a920 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a7a920()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a7a920

// @f4 0x142a7a930
namespace f4m_142a7a930 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7a930()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a7a930

// @f4 0x142a7a980
namespace f4m_142a7a980 {
void FUN_142936bcc(void* object);
extern char DAT_142bc9560;

void FUN_142a7a980()
{
    FUN_142936bcc(&DAT_142bc9560);
}
}   // namespace f4m_142a7a980

// @f4 0x142a7a990
namespace f4m_142a7a990 {
void FUN_142936bcc(void* object);
extern char DAT_142bc9570;

void FUN_142a7a990()
{
    FUN_142936bcc(&DAT_142bc9570);
}
}   // namespace f4m_142a7a990

// @f4 0x142a7a9a0
namespace f4m_142a7a9a0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc9580;

void FUN_142a7a9a0()
{
    FUN_142936bcc(&DAT_142bc9580);
}
}   // namespace f4m_142a7a9a0

// @f4 0x142a7a9b0
namespace f4m_142a7a9b0 {
extern float DAT_145a61b28;
extern float DAT_142c494e8;
extern float DAT_145a61b34;

void FUN_142a7a9b0()
{
	DAT_145a61b34 = DAT_142c494e8 * DAT_145a61b28;
}
}   // namespace f4m_142a7a9b0

// @f4 0x142a7a9d0
namespace f4m_142a7a9d0 {
extern float DAT_143763810;
extern float DAT_145a61b28;

void FUN_142a7a9d0()
{
    DAT_145a61b28 = DAT_143763810;
}
}   // namespace f4m_142a7a9d0

// @f4 0x142a7a9f0
namespace f4m_142a7a9f0 {
extern unsigned char DAT_145a61b20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7a9f0()
{
	FUN_1414a5bf0(DAT_145a61b20, 0);
}
}   // namespace f4m_142a7a9f0

// @f4 0x142a7aa00
namespace f4m_142a7aa00 {
extern float DAT_143763844;
extern float DAT_145a61b3c;

float FUN_142a7aa00()
{
    DAT_145a61b3c = 1.0f / DAT_143763844;
    return 1.0f / DAT_143763844;
}
}   // namespace f4m_142a7aa00

// @f4 0x142a7aa20
namespace f4m_142a7aa20 {
extern float DAT_145a61b34;
extern float DAT_145a61b38;

void FUN_142a7aa20()
{
    DAT_145a61b38 = DAT_145a61b34;
}
}   // namespace f4m_142a7aa20

// @f4 0x142a7aa40
namespace f4m_142a7aa40 {
extern float DAT_145a61b28;
extern float DAT_145a61b2c;

void FUN_142a7aa40()
{
    DAT_145a61b2c = DAT_145a61b28;
}
}   // namespace f4m_142a7aa40

// @f4 0x142a7aa60
namespace f4m_142a7aa60 {
extern float DAT_145a61b28;
extern float DAT_145a61b30;

void FUN_142a7aa60()
{
    DAT_145a61b30 = DAT_145a61b28;
}
}   // namespace f4m_142a7aa60

// @f4 0x142a7aa80
namespace f4m_142a7aa80 {
extern float DAT_145a61b3c;
extern float DAT_145a61b50;
extern float DAT_145a61b54;
extern float DAT_145a61b58;

void FUN_142a7aa80()
{
	DAT_145a61b50 = DAT_145a61b3c;
	DAT_145a61b54 = DAT_145a61b3c;
	DAT_145a61b58 = DAT_145a61b3c;
}
}   // namespace f4m_142a7aa80

// @f4 0x142a7aab0
namespace f4m_142a7aab0 {
extern float DAT_143763844;
extern float DAT_145a61b40;
extern float DAT_145a61b44;
extern float DAT_145a61b48;

void FUN_142a7aab0()
{
	DAT_145a61b40 = DAT_143763844;
	DAT_145a61b44 = DAT_143763844;
	DAT_145a61b48 = DAT_143763844;
}
}   // namespace f4m_142a7aab0

// @f4 0x142a7aae0
namespace f4m_142a7aae0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc9590();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a7aae0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc9590);
}
}   // namespace f4m_142a7aae0

// @f4 0x142a7ab10
namespace f4m_142a7ab10 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a7ab10()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a7ab10

// @f4 0x142a7ab20
namespace f4m_142a7ab20 {
union AxisPair
{
    struct Coordinates
    {
        float first;
        float second;
    } coordinates;
    uint64_t packed;
};

struct AffineTransform
{
    AxisPair row0XY;
    AxisPair row0ZW;
    AxisPair row1XY;
    AxisPair row1ZW;
    AxisPair row2XY;
    AxisPair row2ZW;
};

extern AffineTransform DAT_1458d0810;

void FUN_142a7ab20()
{
    AffineTransform& transform = DAT_1458d0810;
    transform.row0XY.packed = 0;
    transform.row1XY.packed = 0;
    transform.row2ZW.packed = 0;

    transform.row0XY.coordinates.first = 1.0f;
    transform.row1XY.coordinates.second = 1.0f;
    transform.row2ZW.coordinates.first = 1.0f;

    transform.row0ZW.packed = 0;
    transform.row1ZW.packed = 0;
    transform.row2XY.packed = 0;
}
}   // namespace f4m_142a7ab20

// @f4 0x142a7ab70
namespace f4m_142a7ab70 {
void FUN_142936bcc(void* object);
extern char DAT_142bc95f0;

void FUN_142a7ab70()
{
    FUN_142936bcc(&DAT_142bc95f0);
}
}   // namespace f4m_142a7ab70

// @f4 0x142a7ab80
namespace f4m_142a7ab80 {
void FUN_142936bcc(void* object);
extern char DAT_142bc9600;

void FUN_142a7ab80()
{
    FUN_142936bcc(&DAT_142bc9600);
}
}   // namespace f4m_142a7ab80

// @f4 0x142a7ab90
namespace f4m_142a7ab90 {
extern unsigned char DAT_145a61b60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7ab90()
{
	FUN_1414a5bf0(DAT_145a61b60, 0);
}
}   // namespace f4m_142a7ab90

// @f4 0x142a7aba0
namespace f4m_142a7aba0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc9610();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a7aba0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc9610);
}
}   // namespace f4m_142a7aba0

// @f4 0x142a7abd0
namespace f4m_142a7abd0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a7abd0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a7abd0

// @f4 0x142a7abe0
namespace f4m_142a7abe0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7abe0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a7abe0

// @f4 0x142a7ac30
namespace f4m_142a7ac30 {
void FUN_142936bcc(void* object);
extern char DAT_142bc9670;

void FUN_142a7ac30()
{
    FUN_142936bcc(&DAT_142bc9670);
}
}   // namespace f4m_142a7ac30

// @f4 0x142a7ac40
namespace f4m_142a7ac40 {
void FUN_142936bcc(void* object);
extern char DAT_142bc9680;

void FUN_142a7ac40()
{
    FUN_142936bcc(&DAT_142bc9680);
}
}   // namespace f4m_142a7ac40

// @f4 0x142a7ac50
namespace f4m_142a7ac50 {
void FUN_142936bcc(void* object);
extern char DAT_142bc9690;

void FUN_142a7ac50()
{
    FUN_142936bcc(&DAT_142bc9690);
}
}   // namespace f4m_142a7ac50

// @f4 0x142a7ac60
namespace f4m_142a7ac60 {
extern float DAT_145a62098;
extern float DAT_142c494e8;
extern float DAT_145a620a4;

void FUN_142a7ac60()
{
	DAT_145a620a4 = DAT_142c494e8 * DAT_145a62098;
}
}   // namespace f4m_142a7ac60

// @f4 0x142a7ac80
namespace f4m_142a7ac80 {
extern float DAT_143766488;
extern float DAT_145a62098;

void FUN_142a7ac80()
{
    DAT_145a62098 = DAT_143766488;
}
}   // namespace f4m_142a7ac80

// @f4 0x142a7aca0
namespace f4m_142a7aca0 {
extern unsigned char DAT_145a62090[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7aca0()
{
	FUN_1414a5bf0(DAT_145a62090, 0);
}
}   // namespace f4m_142a7aca0

// @f4 0x142a7ad10
namespace f4m_142a7ad10 {
extern float DAT_1437664bc;
extern float DAT_145a620ac;

float FUN_142a7ad10()
{
    DAT_145a620ac = 1.0f / DAT_1437664bc;
    return 1.0f / DAT_1437664bc;
}
}   // namespace f4m_142a7ad10

// @f4 0x142a7ad30
namespace f4m_142a7ad30 {
extern float DAT_145a620a4;
extern float DAT_145a620a8;

void FUN_142a7ad30()
{
    DAT_145a620a8 = DAT_145a620a4;
}
}   // namespace f4m_142a7ad30

// @f4 0x142a7ad50
namespace f4m_142a7ad50 {
extern float DAT_145a62098;
extern float DAT_145a6209c;

void FUN_142a7ad50()
{
    DAT_145a6209c = DAT_145a62098;
}
}   // namespace f4m_142a7ad50

// @f4 0x142a7ad70
namespace f4m_142a7ad70 {
extern float DAT_145a62098;
extern float DAT_145a620a0;

void FUN_142a7ad70()
{
    DAT_145a620a0 = DAT_145a62098;
}
}   // namespace f4m_142a7ad70

// @f4 0x142a7ad90
namespace f4m_142a7ad90 {
extern float DAT_145a620ac;
extern float DAT_145a620c0;
extern float DAT_145a620c4;
extern float DAT_145a620c8;

void FUN_142a7ad90()
{
	DAT_145a620c0 = DAT_145a620ac;
	DAT_145a620c4 = DAT_145a620ac;
	DAT_145a620c8 = DAT_145a620ac;
}
}   // namespace f4m_142a7ad90

// @f4 0x142a7adc0
namespace f4m_142a7adc0 {
extern float DAT_1437664bc;
extern float DAT_145a620b0;
extern float DAT_145a620b4;
extern float DAT_145a620b8;

void FUN_142a7adc0()
{
	DAT_145a620b0 = DAT_1437664bc;
	DAT_145a620b4 = DAT_1437664bc;
	DAT_145a620b8 = DAT_1437664bc;
}
}   // namespace f4m_142a7adc0

// @f4 0x142a7adf0
namespace f4m_142a7adf0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc96e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a7adf0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc96e0);
}
}   // namespace f4m_142a7adf0

// @f4 0x142a7ae20
namespace f4m_142a7ae20 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a7ae20()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a7ae20

// @f4 0x142a7ae30
namespace f4m_142a7ae30 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7ae30()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a7ae30

// @f4 0x142a7ae80
namespace f4m_142a7ae80 {
void FUN_142936bcc(void* object);
extern char DAT_142bc9740;

void FUN_142a7ae80()
{
    FUN_142936bcc(&DAT_142bc9740);
}
}   // namespace f4m_142a7ae80

// @f4 0x142a7ae90
namespace f4m_142a7ae90 {
void FUN_142936bcc(void* object);
extern char DAT_142bc9750;

void FUN_142a7ae90()
{
    FUN_142936bcc(&DAT_142bc9750);
}
}   // namespace f4m_142a7ae90

// @f4 0x142a7aea0
namespace f4m_142a7aea0 {
extern unsigned char DAT_145a621b8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a7aea0()
{
	FUN_1414a5bf0(DAT_145a621b8, 0);
}
}   // namespace f4m_142a7aea0

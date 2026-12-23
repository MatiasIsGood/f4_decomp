// src/f4staging/f4blk_142a90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a96000
namespace f4m_142a96000 {
extern float DAT_143786d2c;
extern float DAT_145a6a358;

void FUN_142a96000()
{
    DAT_145a6a358 = DAT_143786d2c;
}
}   // namespace f4m_142a96000

// @f4 0x142a96020
namespace f4m_142a96020 {
extern unsigned char DAT_145a6a350[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a96020()
{
	FUN_1414a5bf0(DAT_145a6a350, 0);
}
}   // namespace f4m_142a96020

// @f4 0x142a96030
namespace f4m_142a96030 {
extern float DAT_143786d60;
extern float DAT_145a6a36c;

float FUN_142a96030()
{
    DAT_145a6a36c = 1.0f / DAT_143786d60;
    return 1.0f / DAT_143786d60;
}
}   // namespace f4m_142a96030

// @f4 0x142a96050
namespace f4m_142a96050 {
extern float DAT_145a6a364;
extern float DAT_145a6a368;

void FUN_142a96050()
{
    DAT_145a6a368 = DAT_145a6a364;
}
}   // namespace f4m_142a96050

// @f4 0x142a96070
namespace f4m_142a96070 {
extern float DAT_145a6a358;
extern float DAT_145a6a35c;

void FUN_142a96070()
{
    DAT_145a6a35c = DAT_145a6a358;
}
}   // namespace f4m_142a96070

// @f4 0x142a96090
namespace f4m_142a96090 {
extern float DAT_145a6a358;
extern float DAT_145a6a360;

void FUN_142a96090()
{
    DAT_145a6a360 = DAT_145a6a358;
}
}   // namespace f4m_142a96090

// @f4 0x142a960b0
namespace f4m_142a960b0 {
extern unsigned char DAT_145a6a370[];

void FUN_140c5e880();
void FUN_140c5f210();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a960b0()
{
    FUN_140c6b080(DAT_145a6a370, 25, FUN_140c5f210, 0, FUN_140c5e880);
}
}   // namespace f4m_142a960b0

// @f4 0x142a960e0
namespace f4m_142a960e0 {
extern float DAT_145a6a36c;
extern float DAT_145a6a390;
extern float DAT_145a6a394;
extern float DAT_145a6a398;

void FUN_142a960e0()
{
	DAT_145a6a390 = DAT_145a6a36c;
	DAT_145a6a394 = DAT_145a6a36c;
	DAT_145a6a398 = DAT_145a6a36c;
}
}   // namespace f4m_142a960e0

// @f4 0x142a96110
namespace f4m_142a96110 {
extern float DAT_143786d60;
extern float DAT_145a6a380;
extern float DAT_145a6a384;
extern float DAT_145a6a388;

void FUN_142a96110()
{
	DAT_145a6a380 = DAT_143786d60;
	DAT_145a6a384 = DAT_143786d60;
	DAT_145a6a388 = DAT_143786d60;
}
}   // namespace f4m_142a96110

// @f4 0x142a96140
namespace f4m_142a96140 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd51a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a96140() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd51a0);
}
}   // namespace f4m_142a96140

// @f4 0x142a96170
namespace f4m_142a96170 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a96170()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a96170

// @f4 0x142a96180
namespace f4m_142a96180 {
void FUN_142bd5200();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96180()
{
    FUN_142936bcc(FUN_142bd5200);
}
}   // namespace f4m_142a96180

// @f4 0x142a96190
namespace f4m_142a96190 {
void FUN_142bd5210();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96190()
{
    FUN_142936bcc(FUN_142bd5210);
}
}   // namespace f4m_142a96190

// @f4 0x142a961a0
namespace f4m_142a961a0 {
void FUN_142bd5220();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a961a0()
{
    FUN_142936bcc(FUN_142bd5220);
}
}   // namespace f4m_142a961a0

// @f4 0x142a961b0
namespace f4m_142a961b0 {
extern float DAT_145a6a3a8;
extern float DAT_142c494e8;
extern float DAT_145a6a3b4;

void FUN_142a961b0()
{
	DAT_145a6a3b4 = DAT_142c494e8 * DAT_145a6a3a8;
}
}   // namespace f4m_142a961b0

// @f4 0x142a961d0
namespace f4m_142a961d0 {
extern float DAT_143786db0;
extern float DAT_145a6a3a8;

void FUN_142a961d0()
{
    DAT_145a6a3a8 = DAT_143786db0;
}
}   // namespace f4m_142a961d0

// @f4 0x142a961f0
namespace f4m_142a961f0 {
extern unsigned char DAT_145a6a3a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a961f0()
{
	FUN_1414a5bf0(DAT_145a6a3a0, 0);
}
}   // namespace f4m_142a961f0

// @f4 0x142a96200
namespace f4m_142a96200 {
extern float DAT_143786de4;
extern float DAT_145a6a3bc;

float FUN_142a96200()
{
    DAT_145a6a3bc = 1.0f / DAT_143786de4;
    return 1.0f / DAT_143786de4;
}
}   // namespace f4m_142a96200

// @f4 0x142a96220
namespace f4m_142a96220 {
extern float DAT_145a6a3b4;
extern float DAT_145a6a3b8;

void FUN_142a96220()
{
    DAT_145a6a3b8 = DAT_145a6a3b4;
}
}   // namespace f4m_142a96220

// @f4 0x142a96240
namespace f4m_142a96240 {
extern float DAT_145a6a3a8;
extern float DAT_145a6a3ac;

void FUN_142a96240()
{
    DAT_145a6a3ac = DAT_145a6a3a8;
}
}   // namespace f4m_142a96240

// @f4 0x142a96260
namespace f4m_142a96260 {
extern float DAT_145a6a3a8;
extern float DAT_145a6a3b0;

void FUN_142a96260()
{
    DAT_145a6a3b0 = DAT_145a6a3a8;
}
}   // namespace f4m_142a96260

// @f4 0x142a96280
namespace f4m_142a96280 {
extern unsigned char DAT_145a6a3c0[];

void FUN_140c4e750();
void FUN_140c5fcd0();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a96280()
{
    FUN_140c6b080(DAT_145a6a3c0, 46, FUN_140c5fcd0, 0, FUN_140c4e750);
}
}   // namespace f4m_142a96280

// @f4 0x142a962b0
namespace f4m_142a962b0 {
extern float DAT_145a6a3bc;
extern float DAT_145a6a3e0;
extern float DAT_145a6a3e4;
extern float DAT_145a6a3e8;

void FUN_142a962b0()
{
	DAT_145a6a3e0 = DAT_145a6a3bc;
	DAT_145a6a3e4 = DAT_145a6a3bc;
	DAT_145a6a3e8 = DAT_145a6a3bc;
}
}   // namespace f4m_142a962b0

// @f4 0x142a962e0
namespace f4m_142a962e0 {
extern float DAT_143786de4;
extern float DAT_145a6a3d0;
extern float DAT_145a6a3d4;
extern float DAT_145a6a3d8;

void FUN_142a962e0()
{
	DAT_145a6a3d0 = DAT_143786de4;
	DAT_145a6a3d4 = DAT_143786de4;
	DAT_145a6a3d8 = DAT_143786de4;
}
}   // namespace f4m_142a962e0

// @f4 0x142a96310
namespace f4m_142a96310 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5230();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a96310() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5230);
}
}   // namespace f4m_142a96310

// @f4 0x142a96340
namespace f4m_142a96340 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a96340()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a96340

// @f4 0x142a96350
namespace f4m_142a96350 {
void FUN_142bd5290();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96350()
{
    FUN_142936bcc(FUN_142bd5290);
}
}   // namespace f4m_142a96350

// @f4 0x142a96360
namespace f4m_142a96360 {
void FUN_142bd52a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96360()
{
    FUN_142936bcc(FUN_142bd52a0);
}
}   // namespace f4m_142a96360

// @f4 0x142a96370
namespace f4m_142a96370 {
void FUN_142bd52b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96370()
{
    FUN_142936bcc(FUN_142bd52b0);
}
}   // namespace f4m_142a96370

// @f4 0x142a96380
namespace f4m_142a96380 {
extern float DAT_145a6a3f8;
extern float DAT_142c494e8;
extern float DAT_145a6a404;

void FUN_142a96380()
{
	DAT_145a6a404 = DAT_142c494e8 * DAT_145a6a3f8;
}
}   // namespace f4m_142a96380

// @f4 0x142a963a0
namespace f4m_142a963a0 {
extern float DAT_143786e10;
extern float DAT_145a6a3f8;

void FUN_142a963a0()
{
    DAT_145a6a3f8 = DAT_143786e10;
}
}   // namespace f4m_142a963a0

// @f4 0x142a963c0
namespace f4m_142a963c0 {
extern unsigned char DAT_145a6a3f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a963c0()
{
	FUN_1414a5bf0(DAT_145a6a3f0, 0);
}
}   // namespace f4m_142a963c0

// @f4 0x142a963d0
namespace f4m_142a963d0 {
extern unsigned char DAT_145a6a411[];

void FUN_140c4e750();
void FUN_140c5ff00();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a963d0()
{
    FUN_140c6b080(DAT_145a6a411, 49, FUN_140c5ff00, 0, FUN_140c4e750);
}
}   // namespace f4m_142a963d0

// @f4 0x142a96400
namespace f4m_142a96400 {
extern float DAT_143786e44;
extern float DAT_145a6a40c;

float FUN_142a96400()
{
    DAT_145a6a40c = 1.0f / DAT_143786e44;
    return 1.0f / DAT_143786e44;
}
}   // namespace f4m_142a96400

// @f4 0x142a96420
namespace f4m_142a96420 {
extern float DAT_145a6a404;
extern float DAT_145a6a408;

void FUN_142a96420()
{
    DAT_145a6a408 = DAT_145a6a404;
}
}   // namespace f4m_142a96420

// @f4 0x142a96440
namespace f4m_142a96440 {
extern float DAT_145a6a3f8;
extern float DAT_145a6a3fc;

void FUN_142a96440()
{
    DAT_145a6a3fc = DAT_145a6a3f8;
}
}   // namespace f4m_142a96440

// @f4 0x142a96460
namespace f4m_142a96460 {
extern float DAT_145a6a3f8;
extern float DAT_145a6a400;

void FUN_142a96460()
{
    DAT_145a6a400 = DAT_145a6a3f8;
}
}   // namespace f4m_142a96460

// @f4 0x142a96480
namespace f4m_142a96480 {
extern unsigned char DAT_145a6a410[];

void FUN_140c4e750();
void FUN_140c5ff00();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a96480()
{
    FUN_140c6b080(DAT_145a6a410, 11, FUN_140c5ff00, 0, FUN_140c4e750);
}
}   // namespace f4m_142a96480

// @f4 0x142a964b0
namespace f4m_142a964b0 {
extern float DAT_145a6a40c;
extern float DAT_145a6a430;
extern float DAT_145a6a434;
extern float DAT_145a6a438;

void FUN_142a964b0()
{
	DAT_145a6a430 = DAT_145a6a40c;
	DAT_145a6a434 = DAT_145a6a40c;
	DAT_145a6a438 = DAT_145a6a40c;
}
}   // namespace f4m_142a964b0

// @f4 0x142a964e0
namespace f4m_142a964e0 {
extern float DAT_143786e44;
extern float DAT_145a6a420;
extern float DAT_145a6a424;
extern float DAT_145a6a428;

void FUN_142a964e0()
{
	DAT_145a6a420 = DAT_143786e44;
	DAT_145a6a424 = DAT_143786e44;
	DAT_145a6a428 = DAT_143786e44;
}
}   // namespace f4m_142a964e0

// @f4 0x142a96510
namespace f4m_142a96510 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd52c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a96510() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd52c0);
}
}   // namespace f4m_142a96510

// @f4 0x142a96540
namespace f4m_142a96540 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a96540()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a96540

// @f4 0x142a96550
namespace f4m_142a96550 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a96550()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a96550

// @f4 0x142a965a0
namespace f4m_142a965a0 {
void FUN_142bd5320();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a965a0()
{
    FUN_142936bcc(FUN_142bd5320);
}
}   // namespace f4m_142a965a0

// @f4 0x142a965b0
namespace f4m_142a965b0 {
void FUN_142bd5330();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a965b0()
{
    FUN_142936bcc(FUN_142bd5330);
}
}   // namespace f4m_142a965b0

// @f4 0x142a965c0
namespace f4m_142a965c0 {
void FUN_142bd5340();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a965c0()
{
    FUN_142936bcc(FUN_142bd5340);
}
}   // namespace f4m_142a965c0

// @f4 0x142a965d0
namespace f4m_142a965d0 {
extern float DAT_145a6a448;
extern float DAT_142c494e8;
extern float DAT_145a6a454;

void FUN_142a965d0()
{
	DAT_145a6a454 = DAT_142c494e8 * DAT_145a6a448;
}
}   // namespace f4m_142a965d0

// @f4 0x142a965f0
namespace f4m_142a965f0 {
extern float DAT_143786e90;
extern float DAT_145a6a448;

void FUN_142a965f0()
{
    DAT_145a6a448 = DAT_143786e90;
}
}   // namespace f4m_142a965f0

// @f4 0x142a96610
namespace f4m_142a96610 {
extern unsigned char DAT_145a6a440[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a96610()
{
	FUN_1414a5bf0(DAT_145a6a440, 0);
}
}   // namespace f4m_142a96610

// @f4 0x142a96620
namespace f4m_142a96620 {
extern unsigned char DAT_145a6a460[];

void FUN_140c4e750();
void FUN_140c60760();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a96620()
{
    FUN_140c6b080(DAT_145a6a460, 48, FUN_140c60760, 0, FUN_140c4e750);
}
}   // namespace f4m_142a96620

// @f4 0x142a96650
namespace f4m_142a96650 {
extern float DAT_143786ec4;
extern float DAT_145a6a45c;

float FUN_142a96650()
{
    DAT_145a6a45c = 1.0f / DAT_143786ec4;
    return 1.0f / DAT_143786ec4;
}
}   // namespace f4m_142a96650

// @f4 0x142a96670
namespace f4m_142a96670 {
extern float DAT_145a6a454;
extern float DAT_145a6a458;

void FUN_142a96670()
{
    DAT_145a6a458 = DAT_145a6a454;
}
}   // namespace f4m_142a96670

// @f4 0x142a96690
namespace f4m_142a96690 {
extern float DAT_145a6a448;
extern float DAT_145a6a44c;

void FUN_142a96690()
{
    DAT_145a6a44c = DAT_145a6a448;
}
}   // namespace f4m_142a96690

// @f4 0x142a966b0
namespace f4m_142a966b0 {
extern float DAT_145a6a448;
extern float DAT_145a6a450;

void FUN_142a966b0()
{
    DAT_145a6a450 = DAT_145a6a448;
}
}   // namespace f4m_142a966b0

// @f4 0x142a966d0
namespace f4m_142a966d0 {
extern float DAT_145a6a45c;
extern float DAT_145a6a480;
extern float DAT_145a6a484;
extern float DAT_145a6a488;

void FUN_142a966d0()
{
	DAT_145a6a480 = DAT_145a6a45c;
	DAT_145a6a484 = DAT_145a6a45c;
	DAT_145a6a488 = DAT_145a6a45c;
}
}   // namespace f4m_142a966d0

// @f4 0x142a96700
namespace f4m_142a96700 {
extern float DAT_143786ec4;
extern float DAT_145a6a470;
extern float DAT_145a6a474;
extern float DAT_145a6a478;

void FUN_142a96700()
{
	DAT_145a6a470 = DAT_143786ec4;
	DAT_145a6a474 = DAT_143786ec4;
	DAT_145a6a478 = DAT_143786ec4;
}
}   // namespace f4m_142a96700

// @f4 0x142a96730
namespace f4m_142a96730 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5350();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a96730() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5350);
}
}   // namespace f4m_142a96730

// @f4 0x142a96760
namespace f4m_142a96760 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a96760()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a96760

// @f4 0x142a96770
namespace f4m_142a96770 {
void FUN_142bd53b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96770()
{
    FUN_142936bcc(FUN_142bd53b0);
}
}   // namespace f4m_142a96770

// @f4 0x142a96780
namespace f4m_142a96780 {
void FUN_142bd53c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96780()
{
    FUN_142936bcc(FUN_142bd53c0);
}
}   // namespace f4m_142a96780

// @f4 0x142a96790
namespace f4m_142a96790 {
void FUN_142bd53d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96790()
{
    FUN_142936bcc(FUN_142bd53d0);
}
}   // namespace f4m_142a96790

// @f4 0x142a967a0
namespace f4m_142a967a0 {
extern float DAT_145a6a494;
extern float DAT_142c494e8;
extern float DAT_145a6a4a8;

void FUN_142a967a0()
{
	DAT_145a6a4a8 = DAT_142c494e8 * DAT_145a6a494;
}
}   // namespace f4m_142a967a0

// @f4 0x142a967c0
namespace f4m_142a967c0 {
extern float DAT_143786ef0;
extern float DAT_145a6a494;

void FUN_142a967c0()
{
    DAT_145a6a494 = DAT_143786ef0;
}
}   // namespace f4m_142a967c0

// @f4 0x142a967e0
namespace f4m_142a967e0 {
extern unsigned char DAT_145a6a498[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a967e0()
{
	FUN_1414a5bf0(DAT_145a6a498, 0);
}
}   // namespace f4m_142a967e0

// @f4 0x142a967f0
namespace f4m_142a967f0 {
extern float DAT_143786f24;
extern float DAT_145a6a4b0;

float FUN_142a967f0()
{
    DAT_145a6a4b0 = 1.0f / DAT_143786f24;
    return 1.0f / DAT_143786f24;
}
}   // namespace f4m_142a967f0

// @f4 0x142a96810
namespace f4m_142a96810 {
extern float DAT_145a6a4a8;
extern float DAT_145a6a4ac;

void FUN_142a96810()
{
    DAT_145a6a4ac = DAT_145a6a4a8;
}
}   // namespace f4m_142a96810

// @f4 0x142a96830
namespace f4m_142a96830 {
extern float DAT_145a6a494;
extern float DAT_145a6a4a0;

void FUN_142a96830()
{
    DAT_145a6a4a0 = DAT_145a6a494;
}
}   // namespace f4m_142a96830

// @f4 0x142a96850
namespace f4m_142a96850 {
extern float DAT_145a6a494;
extern float DAT_145a6a4a4;

void FUN_142a96850()
{
    DAT_145a6a4a4 = DAT_145a6a494;
}
}   // namespace f4m_142a96850

// @f4 0x142a96870
namespace f4m_142a96870 {
extern unsigned char DAT_145a6a4b4[];

void FUN_140c61910();
void FUN_140c61fd0();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a96870()
{
    FUN_140c6b080(DAT_145a6a4b4, 12, FUN_140c61910, 0, FUN_140c61fd0);
}
}   // namespace f4m_142a96870

// @f4 0x142a968a0
namespace f4m_142a968a0 {
extern float DAT_145a6a4b0;
extern float DAT_145a6a4d0;
extern float DAT_145a6a4d4;
extern float DAT_145a6a4d8;

void FUN_142a968a0()
{
	DAT_145a6a4d0 = DAT_145a6a4b0;
	DAT_145a6a4d4 = DAT_145a6a4b0;
	DAT_145a6a4d8 = DAT_145a6a4b0;
}
}   // namespace f4m_142a968a0

// @f4 0x142a968d0
namespace f4m_142a968d0 {
extern float DAT_143786f24;
extern float DAT_145a6a4c0;
extern float DAT_145a6a4c4;
extern float DAT_145a6a4c8;

void FUN_142a968d0()
{
	DAT_145a6a4c0 = DAT_143786f24;
	DAT_145a6a4c4 = DAT_143786f24;
	DAT_145a6a4c8 = DAT_143786f24;
}
}   // namespace f4m_142a968d0

// @f4 0x142a96900
namespace f4m_142a96900 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd53e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a96900() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd53e0);
}
}   // namespace f4m_142a96900

// @f4 0x142a96930
namespace f4m_142a96930 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a96930()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a96930

// @f4 0x142a96940
namespace f4m_142a96940 {
void FUN_142bd5440();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96940()
{
    FUN_142936bcc(FUN_142bd5440);
}
}   // namespace f4m_142a96940

// @f4 0x142a96950
namespace f4m_142a96950 {
void FUN_142bd5450();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96950()
{
    FUN_142936bcc(FUN_142bd5450);
}
}   // namespace f4m_142a96950

// @f4 0x142a96960
namespace f4m_142a96960 {
void FUN_142bd5460();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96960()
{
    FUN_142936bcc(FUN_142bd5460);
}
}   // namespace f4m_142a96960

// @f4 0x142a96970
namespace f4m_142a96970 {
extern unsigned char DAT_145a6a4e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a96970()
{
	FUN_1414a5bf0(DAT_145a6a4e0, 0);
}
}   // namespace f4m_142a96970

// @f4 0x142a96980
namespace f4m_142a96980 {
extern unsigned char DAT_145a6a4e8[];

void FUN_140c627c0();
void FUN_140c62930();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a96980()
{
    FUN_140c6b080(DAT_145a6a4e8, 15, FUN_140c627c0, 0, FUN_140c62930);
}
}   // namespace f4m_142a96980

// @f4 0x142a96a50
namespace f4m_142a96a50 {
extern float DAT_145a6a4fc;
extern float DAT_142c494e8;
extern float DAT_145a6a4f8;

void FUN_142a96a50()
{
	DAT_145a6a4f8 = DAT_142c494e8 * DAT_145a6a4fc;
}
}   // namespace f4m_142a96a50

// @f4 0x142a96a70
namespace f4m_142a96a70 {
extern float DAT_143786fc4;
extern float DAT_145a6a4fc;

void FUN_142a96a70()
{
    DAT_145a6a4fc = DAT_143786fc4;
}
}   // namespace f4m_142a96a70

// @f4 0x142a96a90
namespace f4m_142a96a90 {
extern unsigned char DAT_145a6a4f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a96a90()
{
	FUN_1414a5bf0(DAT_145a6a4f0, 0);
}
}   // namespace f4m_142a96a90

// @f4 0x142a96b00
namespace f4m_142a96b00 {
extern float DAT_143786ff8;
extern float DAT_145a6a510;

float FUN_142a96b00()
{
    DAT_145a6a510 = 1.0f / DAT_143786ff8;
    return 1.0f / DAT_143786ff8;
}
}   // namespace f4m_142a96b00

// @f4 0x142a96c00
namespace f4m_142a96c00 {
extern float DAT_145a6a4f8;
extern float DAT_145a6a50c;

void FUN_142a96c00()
{
    DAT_145a6a50c = DAT_145a6a4f8;
}
}   // namespace f4m_142a96c00

// @f4 0x142a96c20
namespace f4m_142a96c20 {
extern float DAT_145a6a4f8;
extern float DAT_145a6a500;

void FUN_142a96c20()
{
    DAT_145a6a500 = DAT_145a6a4f8;
}
}   // namespace f4m_142a96c20

// @f4 0x142a96c40
namespace f4m_142a96c40 {
extern float DAT_145a6a4fc;
extern float DAT_145a6a504;

void FUN_142a96c40()
{
    DAT_145a6a504 = DAT_145a6a4fc;
}
}   // namespace f4m_142a96c40

// @f4 0x142a96c60
namespace f4m_142a96c60 {
extern float DAT_145a6a4fc;
extern float DAT_145a6a508;

void FUN_142a96c60()
{
    DAT_145a6a508 = DAT_145a6a4fc;
}
}   // namespace f4m_142a96c60

// @f4 0x142a96c80
namespace f4m_142a96c80 {
extern float DAT_145a6a510;
extern float DAT_145a6a530;
extern float DAT_145a6a534;
extern float DAT_145a6a538;

void FUN_142a96c80()
{
	DAT_145a6a530 = DAT_145a6a510;
	DAT_145a6a534 = DAT_145a6a510;
	DAT_145a6a538 = DAT_145a6a510;
}
}   // namespace f4m_142a96c80

// @f4 0x142a96cb0
namespace f4m_142a96cb0 {
extern float DAT_143786ff8;
extern float DAT_145a6a520;
extern float DAT_145a6a524;
extern float DAT_145a6a528;

void FUN_142a96cb0()
{
	DAT_145a6a520 = DAT_143786ff8;
	DAT_145a6a524 = DAT_143786ff8;
	DAT_145a6a528 = DAT_143786ff8;
}
}   // namespace f4m_142a96cb0

// @f4 0x142a96ce0
namespace f4m_142a96ce0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd55f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a96ce0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd55f0);
}
}   // namespace f4m_142a96ce0

// @f4 0x142a96d10
namespace f4m_142a96d10 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a96d10()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a96d10

// @f4 0x142a96d20
namespace f4m_142a96d20 {
void FUN_142bd5650();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96d20()
{
    FUN_142936bcc(FUN_142bd5650);
}
}   // namespace f4m_142a96d20

// @f4 0x142a96d30
namespace f4m_142a96d30 {
void FUN_142bd5660();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96d30()
{
    FUN_142936bcc(FUN_142bd5660);
}
}   // namespace f4m_142a96d30

// @f4 0x142a96d40
namespace f4m_142a96d40 {
void FUN_142bd5670();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96d40()
{
    FUN_142936bcc(FUN_142bd5670);
}
}   // namespace f4m_142a96d40

// @f4 0x142a96d50
namespace f4m_142a96d50 {
extern unsigned char DAT_145a6a540[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a96d50()
{
	FUN_1414a5bf0(DAT_145a6a540, 0);
}
}   // namespace f4m_142a96d50

// @f4 0x142a96d60
namespace f4m_142a96d60 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5680();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a96d60() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5680);
}
}   // namespace f4m_142a96d60

// @f4 0x142a96d90
namespace f4m_142a96d90 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a96d90()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a96d90

// @f4 0x142a96da0
namespace f4m_142a96da0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a96da0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a96da0

// @f4 0x142a96df0
namespace f4m_142a96df0 {
void FUN_142bd56e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96df0()
{
    FUN_142936bcc(FUN_142bd56e0);
}
}   // namespace f4m_142a96df0

// @f4 0x142a96e00
namespace f4m_142a96e00 {
void FUN_142bd56f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96e00()
{
    FUN_142936bcc(FUN_142bd56f0);
}
}   // namespace f4m_142a96e00

// @f4 0x142a96e10
namespace f4m_142a96e10 {
void FUN_142bd5700();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96e10()
{
    FUN_142936bcc(FUN_142bd5700);
}
}   // namespace f4m_142a96e10

// @f4 0x142a96e20
namespace f4m_142a96e20 {
void FUN_142bd5710();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96e20()
{
    FUN_142936bcc(FUN_142bd5710);
}
}   // namespace f4m_142a96e20

// @f4 0x142a96e30
namespace f4m_142a96e30 {
void FUN_142bd5720();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96e30()
{
    FUN_142936bcc(FUN_142bd5720);
}
}   // namespace f4m_142a96e30

// @f4 0x142a96e40
namespace f4m_142a96e40 {
extern float DAT_145a6aa08;
extern float DAT_142c494e8;
extern float DAT_145a6aa14;

void FUN_142a96e40()
{
	DAT_145a6aa14 = DAT_142c494e8 * DAT_145a6aa08;
}
}   // namespace f4m_142a96e40

// @f4 0x142a96e60
namespace f4m_142a96e60 {
extern float DAT_143787100;
extern float DAT_145a6aa08;

void FUN_142a96e60()
{
    DAT_145a6aa08 = DAT_143787100;
}
}   // namespace f4m_142a96e60

// @f4 0x142a96e80
namespace f4m_142a96e80 {
extern unsigned char DAT_145a6aa00[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a96e80()
{
	FUN_1414a5bf0(DAT_145a6aa00, 0);
}
}   // namespace f4m_142a96e80

// @f4 0x142a96e90
namespace f4m_142a96e90 {
extern float DAT_143787134;
extern float DAT_145a6aa1c;

float FUN_142a96e90()
{
    DAT_145a6aa1c = 1.0f / DAT_143787134;
    return 1.0f / DAT_143787134;
}
}   // namespace f4m_142a96e90

// @f4 0x142a96eb0
namespace f4m_142a96eb0 {
extern float DAT_145a6aa14;
extern float DAT_145a6aa18;

void FUN_142a96eb0()
{
    DAT_145a6aa18 = DAT_145a6aa14;
}
}   // namespace f4m_142a96eb0

// @f4 0x142a96ed0
namespace f4m_142a96ed0 {
extern float DAT_145a6aa08;
extern float DAT_145a6aa0c;

void FUN_142a96ed0()
{
    DAT_145a6aa0c = DAT_145a6aa08;
}
}   // namespace f4m_142a96ed0

// @f4 0x142a96ef0
namespace f4m_142a96ef0 {
extern float DAT_145a6aa08;
extern float DAT_145a6aa10;

void FUN_142a96ef0()
{
    DAT_145a6aa10 = DAT_145a6aa08;
}
}   // namespace f4m_142a96ef0

// @f4 0x142a96f10
namespace f4m_142a96f10 {
extern float DAT_145a6aa1c;
extern float DAT_145a6aa30;
extern float DAT_145a6aa34;
extern float DAT_145a6aa38;

void FUN_142a96f10()
{
	DAT_145a6aa30 = DAT_145a6aa1c;
	DAT_145a6aa34 = DAT_145a6aa1c;
	DAT_145a6aa38 = DAT_145a6aa1c;
}
}   // namespace f4m_142a96f10

// @f4 0x142a96f40
namespace f4m_142a96f40 {
extern float DAT_143787134;
extern float DAT_145a6aa20;
extern float DAT_145a6aa24;
extern float DAT_145a6aa28;

void FUN_142a96f40()
{
	DAT_145a6aa20 = DAT_143787134;
	DAT_145a6aa24 = DAT_143787134;
	DAT_145a6aa28 = DAT_143787134;
}
}   // namespace f4m_142a96f40

// @f4 0x142a96f70
namespace f4m_142a96f70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5730();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a96f70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5730);
}
}   // namespace f4m_142a96f70

// @f4 0x142a96fa0
namespace f4m_142a96fa0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a96fa0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a96fa0

// @f4 0x142a96fb0
namespace f4m_142a96fb0 {
extern "C" void FUN_142936bcc(void *callback);
extern "C" char DAT_142bd5790;

// src: reasoned name - registers the static callback with the global registrar.
void RegisterStaticCallback()
{
    FUN_142936bcc(&DAT_142bd5790);
}
}   // namespace f4m_142a96fb0

// @f4 0x142a96fc0
namespace f4m_142a96fc0 {
void FUN_142bd57a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96fc0()
{
    FUN_142936bcc(FUN_142bd57a0);
}
}   // namespace f4m_142a96fc0

// @f4 0x142a96fd0
namespace f4m_142a96fd0 {
void FUN_142bd57b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a96fd0()
{
    FUN_142936bcc(FUN_142bd57b0);
}
}   // namespace f4m_142a96fd0

// @f4 0x142a96fe0
namespace f4m_142a96fe0 {
extern float DAT_145a6aa48;
extern float DAT_142c494e8;
extern float DAT_145a6aa54;

void FUN_142a96fe0()
{
	DAT_145a6aa54 = DAT_142c494e8 * DAT_145a6aa48;
}
}   // namespace f4m_142a96fe0

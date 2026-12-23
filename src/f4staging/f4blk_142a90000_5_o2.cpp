// src/f4staging/f4blk_142a90000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a95010
namespace f4m_142a95010 {
extern float DAT_14378690c;
extern float DAT_145a6a09c;

float FUN_142a95010()
{
    DAT_145a6a09c = 1.0f / DAT_14378690c;
    return 1.0f / DAT_14378690c;
}
}   // namespace f4m_142a95010

// @f4 0x142a95030
namespace f4m_142a95030 {
extern float DAT_145a6a094;
extern float DAT_145a6a098;

void FUN_142a95030()
{
    DAT_145a6a098 = DAT_145a6a094;
}
}   // namespace f4m_142a95030

// @f4 0x142a95050
namespace f4m_142a95050 {
extern float DAT_145a6a088;
extern float DAT_145a6a08c;

void FUN_142a95050()
{
    DAT_145a6a08c = DAT_145a6a088;
}
}   // namespace f4m_142a95050

// @f4 0x142a95070
namespace f4m_142a95070 {
extern float DAT_145a6a088;
extern float DAT_145a6a090;

void FUN_142a95070()
{
    DAT_145a6a090 = DAT_145a6a088;
}
}   // namespace f4m_142a95070

// @f4 0x142a95090
namespace f4m_142a95090 {
extern float DAT_145a6a09c;
extern float DAT_145a6a0c0;
extern float DAT_145a6a0c4;
extern float DAT_145a6a0c8;

void FUN_142a95090()
{
	DAT_145a6a0c0 = DAT_145a6a09c;
	DAT_145a6a0c4 = DAT_145a6a09c;
	DAT_145a6a0c8 = DAT_145a6a09c;
}
}   // namespace f4m_142a95090

// @f4 0x142a950c0
namespace f4m_142a950c0 {
extern float DAT_14378690c;
extern float DAT_145a6a0b0;
extern float DAT_145a6a0b4;
extern float DAT_145a6a0b8;

void FUN_142a950c0()
{
	DAT_145a6a0b0 = DAT_14378690c;
	DAT_145a6a0b4 = DAT_14378690c;
	DAT_145a6a0b8 = DAT_14378690c;
}
}   // namespace f4m_142a950c0

// @f4 0x142a950f0
namespace f4m_142a950f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4c90();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a950f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4c90);
}
}   // namespace f4m_142a950f0

// @f4 0x142a95120
namespace f4m_142a95120 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a95120()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a95120

// @f4 0x142a95130
namespace f4m_142a95130 {
void FUN_142bd4cf0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95130()
{
    FUN_142936bcc(FUN_142bd4cf0);
}
}   // namespace f4m_142a95130

// @f4 0x142a95140
namespace f4m_142a95140 {
void FUN_142bd4d00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95140()
{
    FUN_142936bcc(FUN_142bd4d00);
}
}   // namespace f4m_142a95140

// @f4 0x142a95150
namespace f4m_142a95150 {
void FUN_142bd4d10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95150()
{
    FUN_142936bcc(FUN_142bd4d10);
}
}   // namespace f4m_142a95150

// @f4 0x142a95160
namespace f4m_142a95160 {
extern float DAT_145a6a0d8;
extern float DAT_142c494e8;
extern float DAT_145a6a0e4;

void FUN_142a95160()
{
	DAT_145a6a0e4 = DAT_142c494e8 * DAT_145a6a0d8;
}
}   // namespace f4m_142a95160

// @f4 0x142a95180
namespace f4m_142a95180 {
extern float DAT_143786938;
extern float DAT_145a6a0d8;

void FUN_142a95180()
{
    DAT_145a6a0d8 = DAT_143786938;
}
}   // namespace f4m_142a95180

// @f4 0x142a951a0
namespace f4m_142a951a0 {
extern unsigned char DAT_145a6a0d0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a951a0()
{
	FUN_1414a5bf0(DAT_145a6a0d0, 0);
}
}   // namespace f4m_142a951a0

// @f4 0x142a951b0
namespace f4m_142a951b0 {
extern unsigned char DAT_145a6a0f0[];

void FUN_140c59e60();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c8aa70();

void FUN_142a951b0()
{
    FUN_140c6b080(DAT_145a6a0f0, 45, FUN_140c59e60, 0, FUN_140c8aa70);
}
}   // namespace f4m_142a951b0

// @f4 0x142a951e0
namespace f4m_142a951e0 {
extern float DAT_14378696c;
extern float DAT_145a6a0ec;

float FUN_142a951e0()
{
    DAT_145a6a0ec = 1.0f / DAT_14378696c;
    return 1.0f / DAT_14378696c;
}
}   // namespace f4m_142a951e0

// @f4 0x142a95200
namespace f4m_142a95200 {
extern float DAT_145a6a0e4;
extern float DAT_145a6a0e8;

void FUN_142a95200()
{
    DAT_145a6a0e8 = DAT_145a6a0e4;
}
}   // namespace f4m_142a95200

// @f4 0x142a95220
namespace f4m_142a95220 {
extern float DAT_145a6a0d8;
extern float DAT_145a6a0dc;

void FUN_142a95220()
{
    DAT_145a6a0dc = DAT_145a6a0d8;
}
}   // namespace f4m_142a95220

// @f4 0x142a95240
namespace f4m_142a95240 {
extern float DAT_145a6a0d8;
extern float DAT_145a6a0e0;

void FUN_142a95240()
{
    DAT_145a6a0e0 = DAT_145a6a0d8;
}
}   // namespace f4m_142a95240

// @f4 0x142a95260
namespace f4m_142a95260 {
extern float DAT_145a6a0ec;
extern float DAT_145a6a110;
extern float DAT_145a6a114;
extern float DAT_145a6a118;

void FUN_142a95260()
{
	DAT_145a6a110 = DAT_145a6a0ec;
	DAT_145a6a114 = DAT_145a6a0ec;
	DAT_145a6a118 = DAT_145a6a0ec;
}
}   // namespace f4m_142a95260

// @f4 0x142a95290
namespace f4m_142a95290 {
extern float DAT_14378696c;
extern float DAT_145a6a100;
extern float DAT_145a6a104;
extern float DAT_145a6a108;

void FUN_142a95290()
{
	DAT_145a6a100 = DAT_14378696c;
	DAT_145a6a104 = DAT_14378696c;
	DAT_145a6a108 = DAT_14378696c;
}
}   // namespace f4m_142a95290

// @f4 0x142a952c0
namespace f4m_142a952c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4d20();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a952c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4d20);
}
}   // namespace f4m_142a952c0

// @f4 0x142a952f0
namespace f4m_142a952f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a952f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a952f0

// @f4 0x142a95300
namespace f4m_142a95300 {
void FUN_142bd4d80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95300()
{
    FUN_142936bcc(FUN_142bd4d80);
}
}   // namespace f4m_142a95300

// @f4 0x142a95310
namespace f4m_142a95310 {
void FUN_142bd4d90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95310()
{
    FUN_142936bcc(FUN_142bd4d90);
}
}   // namespace f4m_142a95310

// @f4 0x142a95320
namespace f4m_142a95320 {
void FUN_142bd4da0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95320()
{
    FUN_142936bcc(FUN_142bd4da0);
}
}   // namespace f4m_142a95320

// @f4 0x142a95330
namespace f4m_142a95330 {
extern float DAT_145a6a128;
extern float DAT_142c494e8;
extern float DAT_145a6a134;

void FUN_142a95330()
{
	DAT_145a6a134 = DAT_142c494e8 * DAT_145a6a128;
}
}   // namespace f4m_142a95330

// @f4 0x142a95350
namespace f4m_142a95350 {
extern float DAT_143786998;
extern float DAT_145a6a128;

void FUN_142a95350()
{
    DAT_145a6a128 = DAT_143786998;
}
}   // namespace f4m_142a95350

// @f4 0x142a95370
namespace f4m_142a95370 {
extern unsigned char DAT_145a6a120[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a95370()
{
	FUN_1414a5bf0(DAT_145a6a120, 0);
}
}   // namespace f4m_142a95370

// @f4 0x142a95380
namespace f4m_142a95380 {
extern unsigned char DAT_145a6a140[];

void FUN_140c4e750();
void FUN_140c5a090();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a95380()
{
    FUN_140c6b080(DAT_145a6a140, 13, FUN_140c5a090, 0, FUN_140c4e750);
}
}   // namespace f4m_142a95380

// @f4 0x142a953b0
namespace f4m_142a953b0 {
extern float DAT_1437869cc;
extern float DAT_145a6a13c;

float FUN_142a953b0()
{
    DAT_145a6a13c = 1.0f / DAT_1437869cc;
    return 1.0f / DAT_1437869cc;
}
}   // namespace f4m_142a953b0

// @f4 0x142a953d0
namespace f4m_142a953d0 {
extern float DAT_145a6a134;
extern float DAT_145a6a138;

void FUN_142a953d0()
{
    DAT_145a6a138 = DAT_145a6a134;
}
}   // namespace f4m_142a953d0

// @f4 0x142a953f0
namespace f4m_142a953f0 {
extern float DAT_145a6a128;
extern float DAT_145a6a12c;

void FUN_142a953f0()
{
    DAT_145a6a12c = DAT_145a6a128;
}
}   // namespace f4m_142a953f0

// @f4 0x142a95410
namespace f4m_142a95410 {
extern float DAT_145a6a128;
extern float DAT_145a6a130;

void FUN_142a95410()
{
    DAT_145a6a130 = DAT_145a6a128;
}
}   // namespace f4m_142a95410

// @f4 0x142a95430
namespace f4m_142a95430 {
extern float DAT_145a6a13c;
extern float DAT_145a6a160;
extern float DAT_145a6a164;
extern float DAT_145a6a168;

void FUN_142a95430()
{
	DAT_145a6a160 = DAT_145a6a13c;
	DAT_145a6a164 = DAT_145a6a13c;
	DAT_145a6a168 = DAT_145a6a13c;
}
}   // namespace f4m_142a95430

// @f4 0x142a95460
namespace f4m_142a95460 {
extern float DAT_1437869cc;
extern float DAT_145a6a150;
extern float DAT_145a6a154;
extern float DAT_145a6a158;

void FUN_142a95460()
{
	DAT_145a6a150 = DAT_1437869cc;
	DAT_145a6a154 = DAT_1437869cc;
	DAT_145a6a158 = DAT_1437869cc;
}
}   // namespace f4m_142a95460

// @f4 0x142a95490
namespace f4m_142a95490 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4db0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a95490() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4db0);
}
}   // namespace f4m_142a95490

// @f4 0x142a954c0
namespace f4m_142a954c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a954c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a954c0

// @f4 0x142a954d0
namespace f4m_142a954d0 {
void FUN_142bd4e10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a954d0()
{
    FUN_142936bcc(FUN_142bd4e10);
}
}   // namespace f4m_142a954d0

// @f4 0x142a954e0
namespace f4m_142a954e0 {
void FUN_142bd4e20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a954e0()
{
    FUN_142936bcc(FUN_142bd4e20);
}
}   // namespace f4m_142a954e0

// @f4 0x142a954f0
namespace f4m_142a954f0 {
void FUN_142bd4e30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a954f0()
{
    FUN_142936bcc(FUN_142bd4e30);
}
}   // namespace f4m_142a954f0

// @f4 0x142a95500
namespace f4m_142a95500 {
extern unsigned char DAT_145a6a190[];

void FUN_140c5a970();
void FUN_140c5a9b0();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a95500()
{
    FUN_140c6b080(DAT_145a6a190, 19, FUN_140c5a9b0, 0, FUN_140c5a970);
}
}   // namespace f4m_142a95500

// @f4 0x142a95530
namespace f4m_142a95530 {
extern float DAT_145a6a178;
extern float DAT_142c494e8;
extern float DAT_145a6a184;

void FUN_142a95530()
{
	DAT_145a6a184 = DAT_142c494e8 * DAT_145a6a178;
}
}   // namespace f4m_142a95530

// @f4 0x142a95550
namespace f4m_142a95550 {
extern float DAT_1437869f8;
extern float DAT_145a6a178;

void FUN_142a95550()
{
    DAT_145a6a178 = DAT_1437869f8;
}
}   // namespace f4m_142a95550

// @f4 0x142a95570
namespace f4m_142a95570 {
extern unsigned char DAT_145a6a170[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a95570()
{
	FUN_1414a5bf0(DAT_145a6a170, 0);
}
}   // namespace f4m_142a95570

// @f4 0x142a95580
namespace f4m_142a95580 {
extern float DAT_143786a2c;
extern float DAT_145a6a18c;

float FUN_142a95580()
{
    DAT_145a6a18c = 1.0f / DAT_143786a2c;
    return 1.0f / DAT_143786a2c;
}
}   // namespace f4m_142a95580

// @f4 0x142a955a0
namespace f4m_142a955a0 {
extern float DAT_145a6a184;
extern float DAT_145a6a188;

void FUN_142a955a0()
{
    DAT_145a6a188 = DAT_145a6a184;
}
}   // namespace f4m_142a955a0

// @f4 0x142a955c0
namespace f4m_142a955c0 {
extern float DAT_145a6a178;
extern float DAT_145a6a17c;

void FUN_142a955c0()
{
    DAT_145a6a17c = DAT_145a6a178;
}
}   // namespace f4m_142a955c0

// @f4 0x142a955e0
namespace f4m_142a955e0 {
extern float DAT_145a6a178;
extern float DAT_145a6a180;

void FUN_142a955e0()
{
    DAT_145a6a180 = DAT_145a6a178;
}
}   // namespace f4m_142a955e0

// @f4 0x142a95600
namespace f4m_142a95600 {
extern float DAT_145a6a18c;
extern float DAT_145a6a1b0;
extern float DAT_145a6a1b4;
extern float DAT_145a6a1b8;

void FUN_142a95600()
{
	DAT_145a6a1b0 = DAT_145a6a18c;
	DAT_145a6a1b4 = DAT_145a6a18c;
	DAT_145a6a1b8 = DAT_145a6a18c;
}
}   // namespace f4m_142a95600

// @f4 0x142a95630
namespace f4m_142a95630 {
extern float DAT_143786a2c;
extern float DAT_145a6a1a0;
extern float DAT_145a6a1a4;
extern float DAT_145a6a1a8;

void FUN_142a95630()
{
	DAT_145a6a1a0 = DAT_143786a2c;
	DAT_145a6a1a4 = DAT_143786a2c;
	DAT_145a6a1a8 = DAT_143786a2c;
}
}   // namespace f4m_142a95630

// @f4 0x142a95660
namespace f4m_142a95660 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4e40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a95660() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4e40);
}
}   // namespace f4m_142a95660

// @f4 0x142a95690
namespace f4m_142a95690 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a95690()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a95690

// @f4 0x142a956a0
namespace f4m_142a956a0 {
void FUN_142bd4ea0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a956a0()
{
    FUN_142936bcc(FUN_142bd4ea0);
}
}   // namespace f4m_142a956a0

// @f4 0x142a956b0
namespace f4m_142a956b0 {
void FUN_142bd4eb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a956b0()
{
    FUN_142936bcc(FUN_142bd4eb0);
}
}   // namespace f4m_142a956b0

// @f4 0x142a956c0
namespace f4m_142a956c0 {
void FUN_142bd4ec0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a956c0()
{
    FUN_142936bcc(FUN_142bd4ec0);
}
}   // namespace f4m_142a956c0

// @f4 0x142a956d0
namespace f4m_142a956d0 {
extern float DAT_145a6a1c8;
extern float DAT_142c494e8;
extern float DAT_145a6a1d4;

void FUN_142a956d0()
{
	DAT_145a6a1d4 = DAT_142c494e8 * DAT_145a6a1c8;
}
}   // namespace f4m_142a956d0

// @f4 0x142a956f0
namespace f4m_142a956f0 {
extern float DAT_143786a58;
extern float DAT_145a6a1c8;

void FUN_142a956f0()
{
    DAT_145a6a1c8 = DAT_143786a58;
}
}   // namespace f4m_142a956f0

// @f4 0x142a95710
namespace f4m_142a95710 {
extern unsigned char DAT_145a6a1c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a95710()
{
	FUN_1414a5bf0(DAT_145a6a1c0, 0);
}
}   // namespace f4m_142a95710

// @f4 0x142a95720
namespace f4m_142a95720 {
extern unsigned char DAT_145a6a1e0[];

void FUN_140c5afb0();
void FUN_140c5b010();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a95720()
{
    FUN_140c6b080(DAT_145a6a1e0, 9, FUN_140c5b010, 0, FUN_140c5afb0);
}
}   // namespace f4m_142a95720

// @f4 0x142a95750
namespace f4m_142a95750 {
extern float DAT_143786a8c;
extern float DAT_145a6a1dc;

float FUN_142a95750()
{
    DAT_145a6a1dc = 1.0f / DAT_143786a8c;
    return 1.0f / DAT_143786a8c;
}
}   // namespace f4m_142a95750

// @f4 0x142a95770
namespace f4m_142a95770 {
extern float DAT_145a6a1d4;
extern float DAT_145a6a1d8;

void FUN_142a95770()
{
    DAT_145a6a1d8 = DAT_145a6a1d4;
}
}   // namespace f4m_142a95770

// @f4 0x142a95790
namespace f4m_142a95790 {
extern float DAT_145a6a1c8;
extern float DAT_145a6a1cc;

void FUN_142a95790()
{
    DAT_145a6a1cc = DAT_145a6a1c8;
}
}   // namespace f4m_142a95790

// @f4 0x142a957b0
namespace f4m_142a957b0 {
extern float DAT_145a6a1c8;
extern float DAT_145a6a1d0;

void FUN_142a957b0()
{
    DAT_145a6a1d0 = DAT_145a6a1c8;
}
}   // namespace f4m_142a957b0

// @f4 0x142a957d0
namespace f4m_142a957d0 {
extern float DAT_145a6a1dc;
extern float DAT_145a6a200;
extern float DAT_145a6a204;
extern float DAT_145a6a208;

void FUN_142a957d0()
{
	DAT_145a6a200 = DAT_145a6a1dc;
	DAT_145a6a204 = DAT_145a6a1dc;
	DAT_145a6a208 = DAT_145a6a1dc;
}
}   // namespace f4m_142a957d0

// @f4 0x142a95800
namespace f4m_142a95800 {
extern float DAT_143786a8c;
extern float DAT_145a6a1f0;
extern float DAT_145a6a1f4;
extern float DAT_145a6a1f8;

void FUN_142a95800()
{
	DAT_145a6a1f0 = DAT_143786a8c;
	DAT_145a6a1f4 = DAT_143786a8c;
	DAT_145a6a1f8 = DAT_143786a8c;
}
}   // namespace f4m_142a95800

// @f4 0x142a95830
namespace f4m_142a95830 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4ed0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a95830() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4ed0);
}
}   // namespace f4m_142a95830

// @f4 0x142a95860
namespace f4m_142a95860 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a95860()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a95860

// @f4 0x142a95870
namespace f4m_142a95870 {
void FUN_142bd4f30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95870()
{
    FUN_142936bcc(FUN_142bd4f30);
}
}   // namespace f4m_142a95870

// @f4 0x142a95880
namespace f4m_142a95880 {
void FUN_142bd4f40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95880()
{
    FUN_142936bcc(FUN_142bd4f40);
}
}   // namespace f4m_142a95880

// @f4 0x142a95890
namespace f4m_142a95890 {
void FUN_142bd4f50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95890()
{
    FUN_142936bcc(FUN_142bd4f50);
}
}   // namespace f4m_142a95890

// @f4 0x142a958a0
namespace f4m_142a958a0 {
extern float DAT_145a6a218;
extern float DAT_142c494e8;
extern float DAT_145a6a224;

void FUN_142a958a0()
{
	DAT_145a6a224 = DAT_142c494e8 * DAT_145a6a218;
}
}   // namespace f4m_142a958a0

// @f4 0x142a958c0
namespace f4m_142a958c0 {
extern float DAT_143786ae0;
extern float DAT_145a6a218;

void FUN_142a958c0()
{
    DAT_145a6a218 = DAT_143786ae0;
}
}   // namespace f4m_142a958c0

// @f4 0x142a958e0
namespace f4m_142a958e0 {
extern unsigned char DAT_145a6a210[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a958e0()
{
	FUN_1414a5bf0(DAT_145a6a210, 0);
}
}   // namespace f4m_142a958e0

// @f4 0x142a958f0
namespace f4m_142a958f0 {
extern unsigned char DAT_145a6a230[];

void FUN_140c5b4f0();
void FUN_140c5b5d0();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a958f0()
{
    FUN_140c6b080(DAT_145a6a230, 44, FUN_140c5b4f0, 0, FUN_140c5b5d0);
}
}   // namespace f4m_142a958f0

// @f4 0x142a95920
namespace f4m_142a95920 {
extern float DAT_143786b14;
extern float DAT_145a6a22c;

float FUN_142a95920()
{
    DAT_145a6a22c = 1.0f / DAT_143786b14;
    return 1.0f / DAT_143786b14;
}
}   // namespace f4m_142a95920

// @f4 0x142a95940
namespace f4m_142a95940 {
extern float DAT_145a6a224;
extern float DAT_145a6a228;

void FUN_142a95940()
{
    DAT_145a6a228 = DAT_145a6a224;
}
}   // namespace f4m_142a95940

// @f4 0x142a95960
namespace f4m_142a95960 {
extern float DAT_145a6a218;
extern float DAT_145a6a21c;

void FUN_142a95960()
{
    DAT_145a6a21c = DAT_145a6a218;
}
}   // namespace f4m_142a95960

// @f4 0x142a95980
namespace f4m_142a95980 {
extern float DAT_145a6a218;
extern float DAT_145a6a220;

void FUN_142a95980()
{
    DAT_145a6a220 = DAT_145a6a218;
}
}   // namespace f4m_142a95980

// @f4 0x142a959a0
namespace f4m_142a959a0 {
extern float DAT_145a6a22c;
extern float DAT_145a6a250;
extern float DAT_145a6a254;
extern float DAT_145a6a258;

void FUN_142a959a0()
{
	DAT_145a6a250 = DAT_145a6a22c;
	DAT_145a6a254 = DAT_145a6a22c;
	DAT_145a6a258 = DAT_145a6a22c;
}
}   // namespace f4m_142a959a0

// @f4 0x142a959d0
namespace f4m_142a959d0 {
extern float DAT_143786b14;
extern float DAT_145a6a240;
extern float DAT_145a6a244;
extern float DAT_145a6a248;

void FUN_142a959d0()
{
	DAT_145a6a240 = DAT_143786b14;
	DAT_145a6a244 = DAT_143786b14;
	DAT_145a6a248 = DAT_143786b14;
}
}   // namespace f4m_142a959d0

// @f4 0x142a95a00
namespace f4m_142a95a00 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4f60();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a95a00() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4f60);
}
}   // namespace f4m_142a95a00

// @f4 0x142a95a30
namespace f4m_142a95a30 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a95a30()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a95a30

// @f4 0x142a95a40
namespace f4m_142a95a40 {
void FUN_142bd4fc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95a40()
{
    FUN_142936bcc(FUN_142bd4fc0);
}
}   // namespace f4m_142a95a40

// @f4 0x142a95a50
namespace f4m_142a95a50 {
void FUN_142bd4fd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95a50()
{
    FUN_142936bcc(FUN_142bd4fd0);
}
}   // namespace f4m_142a95a50

// @f4 0x142a95a60
namespace f4m_142a95a60 {
void FUN_142bd4fe0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95a60()
{
    FUN_142936bcc(FUN_142bd4fe0);
}
}   // namespace f4m_142a95a60

// @f4 0x142a95a70
namespace f4m_142a95a70 {
extern float DAT_145a6a268;
extern float DAT_142c494e8;
extern float DAT_145a6a274;

void FUN_142a95a70()
{
	DAT_145a6a274 = DAT_142c494e8 * DAT_145a6a268;
}
}   // namespace f4m_142a95a70

// @f4 0x142a95a90
namespace f4m_142a95a90 {
extern float DAT_143786bd0;
extern float DAT_145a6a268;

void FUN_142a95a90()
{
    DAT_145a6a268 = DAT_143786bd0;
}
}   // namespace f4m_142a95a90

// @f4 0x142a95ab0
namespace f4m_142a95ab0 {
extern unsigned char DAT_145a6a260[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a95ab0()
{
	FUN_1414a5bf0(DAT_145a6a260, 0);
}
}   // namespace f4m_142a95ab0

// @f4 0x142a95ac0
namespace f4m_142a95ac0 {
extern unsigned char DAT_145a6a280[];

void FUN_140c5c0c0();
void FUN_140c5c320();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a95ac0()
{
    FUN_140c6b080(DAT_145a6a280, 2, FUN_140c5c0c0, 0, FUN_140c5c320);
}
}   // namespace f4m_142a95ac0

// @f4 0x142a95af0
namespace f4m_142a95af0 {
extern float DAT_143786c04;
extern float DAT_145a6a27c;

float FUN_142a95af0()
{
    DAT_145a6a27c = 1.0f / DAT_143786c04;
    return 1.0f / DAT_143786c04;
}
}   // namespace f4m_142a95af0

// @f4 0x142a95b10
namespace f4m_142a95b10 {
extern float DAT_145a6a274;
extern float DAT_145a6a278;

void FUN_142a95b10()
{
    DAT_145a6a278 = DAT_145a6a274;
}
}   // namespace f4m_142a95b10

// @f4 0x142a95b30
namespace f4m_142a95b30 {
extern float DAT_145a6a268;
extern float DAT_145a6a26c;

void FUN_142a95b30()
{
    DAT_145a6a26c = DAT_145a6a268;
}
}   // namespace f4m_142a95b30

// @f4 0x142a95b50
namespace f4m_142a95b50 {
extern float DAT_145a6a268;
extern float DAT_145a6a270;

void FUN_142a95b50()
{
    DAT_145a6a270 = DAT_145a6a268;
}
}   // namespace f4m_142a95b50

// @f4 0x142a95b70
namespace f4m_142a95b70 {
extern float DAT_145a6a27c;
extern float DAT_145a6a2a0;
extern float DAT_145a6a2a4;
extern float DAT_145a6a2a8;

void FUN_142a95b70()
{
	DAT_145a6a2a0 = DAT_145a6a27c;
	DAT_145a6a2a4 = DAT_145a6a27c;
	DAT_145a6a2a8 = DAT_145a6a27c;
}
}   // namespace f4m_142a95b70

// @f4 0x142a95ba0
namespace f4m_142a95ba0 {
extern float DAT_143786c04;
extern float DAT_145a6a290;
extern float DAT_145a6a294;
extern float DAT_145a6a298;

void FUN_142a95ba0()
{
	DAT_145a6a290 = DAT_143786c04;
	DAT_145a6a294 = DAT_143786c04;
	DAT_145a6a298 = DAT_143786c04;
}
}   // namespace f4m_142a95ba0

// @f4 0x142a95bd0
namespace f4m_142a95bd0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4ff0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a95bd0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4ff0);
}
}   // namespace f4m_142a95bd0

// @f4 0x142a95c00
namespace f4m_142a95c00 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a95c00()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a95c00

// @f4 0x142a95c10
namespace f4m_142a95c10 {
void FUN_142bd5050();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95c10()
{
    FUN_142936bcc(FUN_142bd5050);
}
}   // namespace f4m_142a95c10

// @f4 0x142a95c20
namespace f4m_142a95c20 {
void FUN_142bd5060();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95c20()
{
    FUN_142936bcc(FUN_142bd5060);
}
}   // namespace f4m_142a95c20

// @f4 0x142a95c30
namespace f4m_142a95c30 {
void FUN_142bd5070();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95c30()
{
    FUN_142936bcc(FUN_142bd5070);
}
}   // namespace f4m_142a95c30

// @f4 0x142a95c40
namespace f4m_142a95c40 {
extern float DAT_145a6a2b8;
extern float DAT_142c494e8;
extern float DAT_145a6a2c4;

void FUN_142a95c40()
{
	DAT_145a6a2c4 = DAT_142c494e8 * DAT_145a6a2b8;
}
}   // namespace f4m_142a95c40

// @f4 0x142a95c60
namespace f4m_142a95c60 {
extern float DAT_143786c58;
extern float DAT_145a6a2b8;

void FUN_142a95c60()
{
    DAT_145a6a2b8 = DAT_143786c58;
}
}   // namespace f4m_142a95c60

// @f4 0x142a95c80
namespace f4m_142a95c80 {
extern unsigned char DAT_145a6a2b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a95c80()
{
	FUN_1414a5bf0(DAT_145a6a2b0, 0);
}
}   // namespace f4m_142a95c80

// @f4 0x142a95c90
namespace f4m_142a95c90 {
extern unsigned char DAT_145a6a2d0[];

void FUN_140c5cc80();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c8aa70();

void FUN_142a95c90()
{
    FUN_140c6b080(DAT_145a6a2d0, 5, FUN_140c5cc80, 0, FUN_140c8aa70);
}
}   // namespace f4m_142a95c90

// @f4 0x142a95cc0
namespace f4m_142a95cc0 {
extern float DAT_143786c8c;
extern float DAT_145a6a2cc;

float FUN_142a95cc0()
{
    DAT_145a6a2cc = 1.0f / DAT_143786c8c;
    return 1.0f / DAT_143786c8c;
}
}   // namespace f4m_142a95cc0

// @f4 0x142a95ce0
namespace f4m_142a95ce0 {
extern float DAT_145a6a2c4;
extern float DAT_145a6a2c8;

void FUN_142a95ce0()
{
    DAT_145a6a2c8 = DAT_145a6a2c4;
}
}   // namespace f4m_142a95ce0

// @f4 0x142a95d00
namespace f4m_142a95d00 {
extern float DAT_145a6a2b8;
extern float DAT_145a6a2bc;

void FUN_142a95d00()
{
    DAT_145a6a2bc = DAT_145a6a2b8;
}
}   // namespace f4m_142a95d00

// @f4 0x142a95d20
namespace f4m_142a95d20 {
extern float DAT_145a6a2b8;
extern float DAT_145a6a2c0;

void FUN_142a95d20()
{
    DAT_145a6a2c0 = DAT_145a6a2b8;
}
}   // namespace f4m_142a95d20

// @f4 0x142a95d40
namespace f4m_142a95d40 {
extern float DAT_145a6a2cc;
extern float DAT_145a6a2f0;
extern float DAT_145a6a2f4;
extern float DAT_145a6a2f8;

void FUN_142a95d40()
{
	DAT_145a6a2f0 = DAT_145a6a2cc;
	DAT_145a6a2f4 = DAT_145a6a2cc;
	DAT_145a6a2f8 = DAT_145a6a2cc;
}
}   // namespace f4m_142a95d40

// @f4 0x142a95d70
namespace f4m_142a95d70 {
extern float DAT_143786c8c;
extern float DAT_145a6a2e0;
extern float DAT_145a6a2e4;
extern float DAT_145a6a2e8;

void FUN_142a95d70()
{
	DAT_145a6a2e0 = DAT_143786c8c;
	DAT_145a6a2e4 = DAT_143786c8c;
	DAT_145a6a2e8 = DAT_143786c8c;
}
}   // namespace f4m_142a95d70

// @f4 0x142a95da0
namespace f4m_142a95da0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5080();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a95da0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5080);
}
}   // namespace f4m_142a95da0

// @f4 0x142a95dd0
namespace f4m_142a95dd0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a95dd0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a95dd0

// @f4 0x142a95de0
namespace f4m_142a95de0 {
void FUN_142bd50e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95de0()
{
    FUN_142936bcc(FUN_142bd50e0);
}
}   // namespace f4m_142a95de0

// @f4 0x142a95df0
namespace f4m_142a95df0 {
void FUN_142bd50f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95df0()
{
    FUN_142936bcc(FUN_142bd50f0);
}
}   // namespace f4m_142a95df0

// @f4 0x142a95e00
namespace f4m_142a95e00 {
void FUN_142bd5100();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95e00()
{
    FUN_142936bcc(FUN_142bd5100);
}
}   // namespace f4m_142a95e00

// @f4 0x142a95e10
namespace f4m_142a95e10 {
extern float DAT_145a6a308;
extern float DAT_142c494e8;
extern float DAT_145a6a314;

void FUN_142a95e10()
{
	DAT_145a6a314 = DAT_142c494e8 * DAT_145a6a308;
}
}   // namespace f4m_142a95e10

// @f4 0x142a95e30
namespace f4m_142a95e30 {
extern float DAT_143786cc0;
extern float DAT_145a6a308;

void FUN_142a95e30()
{
    DAT_145a6a308 = DAT_143786cc0;
}
}   // namespace f4m_142a95e30

// @f4 0x142a95e50
namespace f4m_142a95e50 {
extern unsigned char DAT_145a6a300[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a95e50()
{
	FUN_1414a5bf0(DAT_145a6a300, 0);
}
}   // namespace f4m_142a95e50

// @f4 0x142a95e60
namespace f4m_142a95e60 {
extern unsigned char DAT_145a6a320[];

void FUN_140c4e750();
void FUN_140c5d500();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a95e60()
{
    FUN_140c6b080(DAT_145a6a320, 41, FUN_140c5d500, 0, FUN_140c4e750);
}
}   // namespace f4m_142a95e60

// @f4 0x142a95e90
namespace f4m_142a95e90 {
extern float DAT_143786cf4;
extern float DAT_145a6a31c;

float FUN_142a95e90()
{
    DAT_145a6a31c = 1.0f / DAT_143786cf4;
    return 1.0f / DAT_143786cf4;
}
}   // namespace f4m_142a95e90

// @f4 0x142a95eb0
namespace f4m_142a95eb0 {
extern float DAT_145a6a314;
extern float DAT_145a6a318;

void FUN_142a95eb0()
{
    DAT_145a6a318 = DAT_145a6a314;
}
}   // namespace f4m_142a95eb0

// @f4 0x142a95ed0
namespace f4m_142a95ed0 {
extern float DAT_145a6a308;
extern float DAT_145a6a30c;

void FUN_142a95ed0()
{
    DAT_145a6a30c = DAT_145a6a308;
}
}   // namespace f4m_142a95ed0

// @f4 0x142a95ef0
namespace f4m_142a95ef0 {
extern float DAT_145a6a308;
extern float DAT_145a6a310;

void FUN_142a95ef0()
{
    DAT_145a6a310 = DAT_145a6a308;
}
}   // namespace f4m_142a95ef0

// @f4 0x142a95f10
namespace f4m_142a95f10 {
extern float DAT_145a6a31c;
extern float DAT_145a6a340;
extern float DAT_145a6a344;
extern float DAT_145a6a348;

void FUN_142a95f10()
{
	DAT_145a6a340 = DAT_145a6a31c;
	DAT_145a6a344 = DAT_145a6a31c;
	DAT_145a6a348 = DAT_145a6a31c;
}
}   // namespace f4m_142a95f10

// @f4 0x142a95f40
namespace f4m_142a95f40 {
extern float DAT_143786cf4;
extern float DAT_145a6a330;
extern float DAT_145a6a334;
extern float DAT_145a6a338;

void FUN_142a95f40()
{
	DAT_145a6a330 = DAT_143786cf4;
	DAT_145a6a334 = DAT_143786cf4;
	DAT_145a6a338 = DAT_143786cf4;
}
}   // namespace f4m_142a95f40

// @f4 0x142a95f70
namespace f4m_142a95f70 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5110();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a95f70() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5110);
}
}   // namespace f4m_142a95f70

// @f4 0x142a95fa0
namespace f4m_142a95fa0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a95fa0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a95fa0

// @f4 0x142a95fb0
namespace f4m_142a95fb0 {
void FUN_142bd5170();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95fb0()
{
    FUN_142936bcc(FUN_142bd5170);
}
}   // namespace f4m_142a95fb0

// @f4 0x142a95fc0
namespace f4m_142a95fc0 {
void FUN_142bd5180();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95fc0()
{
    FUN_142936bcc(FUN_142bd5180);
}
}   // namespace f4m_142a95fc0

// @f4 0x142a95fd0
namespace f4m_142a95fd0 {
void FUN_142bd5190();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a95fd0()
{
    FUN_142936bcc(FUN_142bd5190);
}
}   // namespace f4m_142a95fd0

// @f4 0x142a95fe0
namespace f4m_142a95fe0 {
extern float DAT_145a6a358;
extern float DAT_142c494e8;
extern float DAT_145a6a364;

void FUN_142a95fe0()
{
	DAT_145a6a364 = DAT_142c494e8 * DAT_145a6a358;
}
}   // namespace f4m_142a95fe0

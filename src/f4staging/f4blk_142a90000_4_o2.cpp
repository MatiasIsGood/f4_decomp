// src/f4staging/f4blk_142a90000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a94000
namespace f4m_142a94000 {
extern float DAT_143786234;
extern float DAT_145a69e3c;

float FUN_142a94000()
{
    DAT_145a69e3c = 1.0f / DAT_143786234;
    return 1.0f / DAT_143786234;
}
}   // namespace f4m_142a94000

// @f4 0x142a94020
namespace f4m_142a94020 {
extern float DAT_145a69e34;
extern float DAT_145a69e38;

void FUN_142a94020()
{
    DAT_145a69e38 = DAT_145a69e34;
}
}   // namespace f4m_142a94020

// @f4 0x142a94040
namespace f4m_142a94040 {
extern float DAT_145a69e28;
extern float DAT_145a69e2c;

void FUN_142a94040()
{
    DAT_145a69e2c = DAT_145a69e28;
}
}   // namespace f4m_142a94040

// @f4 0x142a94060
namespace f4m_142a94060 {
extern float DAT_145a69e28;
extern float DAT_145a69e30;

void FUN_142a94060()
{
    DAT_145a69e30 = DAT_145a69e28;
}
}   // namespace f4m_142a94060

// @f4 0x142a94080
namespace f4m_142a94080 {
extern float DAT_145a69e3c;
extern float DAT_145a69e60;
extern float DAT_145a69e64;
extern float DAT_145a69e68;

void FUN_142a94080()
{
	DAT_145a69e60 = DAT_145a69e3c;
	DAT_145a69e64 = DAT_145a69e3c;
	DAT_145a69e68 = DAT_145a69e3c;
}
}   // namespace f4m_142a94080

// @f4 0x142a940b0
namespace f4m_142a940b0 {
extern float DAT_143786234;
extern float DAT_145a69e50;
extern float DAT_145a69e54;
extern float DAT_145a69e58;

void FUN_142a940b0()
{
	DAT_145a69e50 = DAT_143786234;
	DAT_145a69e54 = DAT_143786234;
	DAT_145a69e58 = DAT_143786234;
}
}   // namespace f4m_142a940b0

// @f4 0x142a940e0
namespace f4m_142a940e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4710();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a940e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4710);
}
}   // namespace f4m_142a940e0

// @f4 0x142a94110
namespace f4m_142a94110 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a94110()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a94110

// @f4 0x142a94120
namespace f4m_142a94120 {
void FUN_142936bcc(void (*)());
void FUN_142bd4770();

void FUN_142a94120()
{
    FUN_142936bcc(FUN_142bd4770);
}
}   // namespace f4m_142a94120

// @f4 0x142a94130
namespace f4m_142a94130 {
void FUN_142936bcc(void (*)());
void FUN_142bd4780();

void FUN_142a94130()
{
    FUN_142936bcc(FUN_142bd4780);
}
}   // namespace f4m_142a94130

// @f4 0x142a94140
namespace f4m_142a94140 {
void FUN_142936bcc(void (*)());
void FUN_142bd4790();

void FUN_142a94140()
{
    FUN_142936bcc(FUN_142bd4790);
}
}   // namespace f4m_142a94140

// @f4 0x142a94150
namespace f4m_142a94150 {
extern float DAT_145a69e78;
extern float DAT_142c494e8;
extern float DAT_145a69e84;

void FUN_142a94150()
{
	DAT_145a69e84 = DAT_142c494e8 * DAT_145a69e78;
}
}   // namespace f4m_142a94150

// @f4 0x142a94170
namespace f4m_142a94170 {
extern float DAT_1437862b8;
extern float DAT_145a69e78;

void FUN_142a94170()
{
    DAT_145a69e78 = DAT_1437862b8;
}
}   // namespace f4m_142a94170

// @f4 0x142a94190
namespace f4m_142a94190 {
extern unsigned char DAT_145a69e70[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a94190()
{
	FUN_1414a5bf0(DAT_145a69e70, 0);
}
}   // namespace f4m_142a94190

// @f4 0x142a941a0
namespace f4m_142a941a0 {
extern unsigned char DAT_145a69e90[];

void FUN_140c4d180();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c8aa70();

void FUN_142a941a0()
{
    FUN_140c6b080(DAT_145a69e90, 32, FUN_140c4d180, 0, FUN_140c8aa70);
}
}   // namespace f4m_142a941a0

// @f4 0x142a941d0
namespace f4m_142a941d0 {
extern float DAT_1437862ec;
extern float DAT_145a69e8c;

float FUN_142a941d0()
{
    DAT_145a69e8c = 1.0f / DAT_1437862ec;
    return 1.0f / DAT_1437862ec;
}
}   // namespace f4m_142a941d0

// @f4 0x142a941f0
namespace f4m_142a941f0 {
extern float DAT_145a69e84;
extern float DAT_145a69e88;

void FUN_142a941f0()
{
    DAT_145a69e88 = DAT_145a69e84;
}
}   // namespace f4m_142a941f0

// @f4 0x142a94210
namespace f4m_142a94210 {
extern float DAT_145a69e78;
extern float DAT_145a69e7c;

void FUN_142a94210()
{
    DAT_145a69e7c = DAT_145a69e78;
}
}   // namespace f4m_142a94210

// @f4 0x142a94230
namespace f4m_142a94230 {
extern float DAT_145a69e78;
extern float DAT_145a69e80;

void FUN_142a94230()
{
    DAT_145a69e80 = DAT_145a69e78;
}
}   // namespace f4m_142a94230

// @f4 0x142a94250
namespace f4m_142a94250 {
extern float DAT_145a69e8c;
extern float DAT_145a69eb0;
extern float DAT_145a69eb4;
extern float DAT_145a69eb8;

void FUN_142a94250()
{
	DAT_145a69eb0 = DAT_145a69e8c;
	DAT_145a69eb4 = DAT_145a69e8c;
	DAT_145a69eb8 = DAT_145a69e8c;
}
}   // namespace f4m_142a94250

// @f4 0x142a94280
namespace f4m_142a94280 {
extern float DAT_1437862ec;
extern float DAT_145a69ea0;
extern float DAT_145a69ea4;
extern float DAT_145a69ea8;

void FUN_142a94280()
{
	DAT_145a69ea0 = DAT_1437862ec;
	DAT_145a69ea4 = DAT_1437862ec;
	DAT_145a69ea8 = DAT_1437862ec;
}
}   // namespace f4m_142a94280

// @f4 0x142a942b0
namespace f4m_142a942b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd47a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a942b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd47a0);
}
}   // namespace f4m_142a942b0

// @f4 0x142a942e0
namespace f4m_142a942e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a942e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a942e0

// @f4 0x142a942f0
namespace f4m_142a942f0 {
// A 3x3 rotation stored as three padded rows.
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 DAT_1458d0810;

// Sets the static matrix to the identity.
void FUN_142a942f0()
{
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 4; ++column)
            DAT_1458d0810.entry[row][column] = 0.0f;
    DAT_1458d0810.entry[0][0] = 1.0f;
    DAT_1458d0810.entry[1][1] = 1.0f;
    DAT_1458d0810.entry[2][2] = 1.0f;
}
}   // namespace f4m_142a942f0

// @f4 0x142a94340
namespace f4m_142a94340 {
void FUN_142936bcc(void (*)());
void FUN_142bd4800();

void FUN_142a94340()
{
    FUN_142936bcc(FUN_142bd4800);
}
}   // namespace f4m_142a94340

// @f4 0x142a94350
namespace f4m_142a94350 {
void FUN_142936bcc(void (*)());
void FUN_142bd4810();

void FUN_142a94350()
{
    FUN_142936bcc(FUN_142bd4810);
}
}   // namespace f4m_142a94350

// @f4 0x142a94360
namespace f4m_142a94360 {
void FUN_142936bcc(void (*)());
void FUN_142bd4820();

void FUN_142a94360()
{
    FUN_142936bcc(FUN_142bd4820);
}
}   // namespace f4m_142a94360

// @f4 0x142a94370
namespace f4m_142a94370 {
void FUN_142936bcc(void (*)());
void FUN_142bd4830();

void FUN_142a94370()
{
    FUN_142936bcc(FUN_142bd4830);
}
}   // namespace f4m_142a94370

// @f4 0x142a94380
namespace f4m_142a94380 {
void FUN_142936bcc(void (*)());
void FUN_142bd4840();

void FUN_142a94380()
{
    FUN_142936bcc(FUN_142bd4840);
}
}   // namespace f4m_142a94380

// @f4 0x142a94390
namespace f4m_142a94390 {
extern float DAT_145a69ec8;
extern float DAT_142c494e8;
extern float DAT_145a69ed4;

void FUN_142a94390()
{
	DAT_145a69ed4 = DAT_142c494e8 * DAT_145a69ec8;
}
}   // namespace f4m_142a94390

// @f4 0x142a943b0
namespace f4m_142a943b0 {
extern float DAT_143786340;
extern float DAT_145a69ec8;

void FUN_142a943b0()
{
    DAT_145a69ec8 = DAT_143786340;
}
}   // namespace f4m_142a943b0

// @f4 0x142a943d0
namespace f4m_142a943d0 {
extern unsigned char DAT_145a69ec0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a943d0()
{
	FUN_1414a5bf0(DAT_145a69ec0, 0);
}
}   // namespace f4m_142a943d0

// @f4 0x142a943e0
namespace f4m_142a943e0 {
extern float DAT_1437863a4;
extern float DAT_145a69edc;

float FUN_142a943e0()
{
    DAT_145a69edc = 1.0f / DAT_1437863a4;
    return 1.0f / DAT_1437863a4;
}
}   // namespace f4m_142a943e0

// @f4 0x142a94400
namespace f4m_142a94400 {
extern float DAT_145a69ed4;
extern float DAT_145a69ed8;

void FUN_142a94400()
{
    DAT_145a69ed8 = DAT_145a69ed4;
}
}   // namespace f4m_142a94400

// @f4 0x142a94420
namespace f4m_142a94420 {
extern float DAT_145a69ec8;
extern float DAT_145a69ecc;

void FUN_142a94420()
{
    DAT_145a69ecc = DAT_145a69ec8;
}
}   // namespace f4m_142a94420

// @f4 0x142a94440
namespace f4m_142a94440 {
extern float DAT_145a69ec8;
extern float DAT_145a69ed0;

void FUN_142a94440()
{
    DAT_145a69ed0 = DAT_145a69ec8;
}
}   // namespace f4m_142a94440

// @f4 0x142a94460
namespace f4m_142a94460 {
extern float DAT_145a69edc;
extern float DAT_145a69ef0;
extern float DAT_145a69ef4;
extern float DAT_145a69ef8;

void FUN_142a94460()
{
	DAT_145a69ef0 = DAT_145a69edc;
	DAT_145a69ef4 = DAT_145a69edc;
	DAT_145a69ef8 = DAT_145a69edc;
}
}   // namespace f4m_142a94460

// @f4 0x142a94490
namespace f4m_142a94490 {
extern float DAT_1437863a4;
extern float DAT_145a69ee0;
extern float DAT_145a69ee4;
extern float DAT_145a69ee8;

void FUN_142a94490()
{
	DAT_145a69ee0 = DAT_1437863a4;
	DAT_145a69ee4 = DAT_1437863a4;
	DAT_145a69ee8 = DAT_1437863a4;
}
}   // namespace f4m_142a94490

// @f4 0x142a944c0
namespace f4m_142a944c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4850();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a944c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4850);
}
}   // namespace f4m_142a944c0

// @f4 0x142a944f0
namespace f4m_142a944f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a944f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a944f0

// @f4 0x142a94500
namespace f4m_142a94500 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a94500()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a94500

// @f4 0x142a94550
namespace f4m_142a94550 {
void FUN_142936bcc(void (*)());
void FUN_142bd48b0();

void FUN_142a94550()
{
    FUN_142936bcc(FUN_142bd48b0);
}
}   // namespace f4m_142a94550

// @f4 0x142a94560
namespace f4m_142a94560 {
void FUN_142936bcc(void (*)());
void FUN_142bd48c0();

void FUN_142a94560()
{
    FUN_142936bcc(FUN_142bd48c0);
}
}   // namespace f4m_142a94560

// @f4 0x142a94570
namespace f4m_142a94570 {
void FUN_142936bcc(void (*)());
void FUN_142bd48d0();

void FUN_142a94570()
{
    FUN_142936bcc(FUN_142bd48d0);
}
}   // namespace f4m_142a94570

// @f4 0x142a94580
namespace f4m_142a94580 {
void FUN_142936bcc(void (*)());
void FUN_142bd48e0();

void FUN_142a94580()
{
    FUN_142936bcc(FUN_142bd48e0);
}
}   // namespace f4m_142a94580

// @f4 0x142a94590
namespace f4m_142a94590 {
void FUN_142936bcc(void (*)());
void FUN_142bd48f0();

void FUN_142a94590()
{
    FUN_142936bcc(FUN_142bd48f0);
}
}   // namespace f4m_142a94590

// @f4 0x142a945a0
namespace f4m_142a945a0 {
void FUN_142bd4900();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a945a0()
{
    FUN_142936bcc(FUN_142bd4900);
}
}   // namespace f4m_142a945a0

// @f4 0x142a945b0
namespace f4m_142a945b0 {
void FUN_142bd4910();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a945b0()
{
    FUN_142936bcc(FUN_142bd4910);
}
}   // namespace f4m_142a945b0

// @f4 0x142a945c0
namespace f4m_142a945c0 {
extern float DAT_145a69f1c;
extern float DAT_142c494e8;
extern float DAT_145a69f18;

void FUN_142a945c0()
{
	DAT_145a69f18 = DAT_142c494e8 * DAT_145a69f1c;
}
}   // namespace f4m_142a945c0

// @f4 0x142a945e0
namespace f4m_142a945e0 {
extern float DAT_1437864b8;
extern float DAT_145a69f1c;

void FUN_142a945e0()
{
    DAT_145a69f1c = DAT_1437864b8;
}
}   // namespace f4m_142a945e0

// @f4 0x142a94600
namespace f4m_142a94600 {
extern unsigned char DAT_145a69f10[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a94600()
{
	FUN_1414a5bf0(DAT_145a69f10, 0);
}
}   // namespace f4m_142a94600

// @f4 0x142a94610
namespace f4m_142a94610 {
extern float DAT_14378651c;
extern float DAT_145a69f30;

float FUN_142a94610()
{
    DAT_145a69f30 = 1.0f / DAT_14378651c;
    return 1.0f / DAT_14378651c;
}
}   // namespace f4m_142a94610

// @f4 0x142a94630
namespace f4m_142a94630 {
extern float DAT_145a69f18;
extern float DAT_145a69f2c;

void FUN_142a94630()
{
    DAT_145a69f2c = DAT_145a69f18;
}
}   // namespace f4m_142a94630

// @f4 0x142a94650
namespace f4m_142a94650 {
extern float DAT_145a69f18;
extern float DAT_145a69f20;

void FUN_142a94650()
{
    DAT_145a69f20 = DAT_145a69f18;
}
}   // namespace f4m_142a94650

// @f4 0x142a94670
namespace f4m_142a94670 {
extern float DAT_145a69f1c;
extern float DAT_145a69f24;

void FUN_142a94670()
{
    DAT_145a69f24 = DAT_145a69f1c;
}
}   // namespace f4m_142a94670

// @f4 0x142a94690
namespace f4m_142a94690 {
extern float DAT_145a69f1c;
extern float DAT_145a69f28;

void FUN_142a94690()
{
    DAT_145a69f28 = DAT_145a69f1c;
}
}   // namespace f4m_142a94690

// @f4 0x142a946b0
namespace f4m_142a946b0 {
extern unsigned char DAT_143786538[];
extern void* DAT_143786540;
void FUN_141b10d00(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd4920();

void FUN_142a946b0()
{
    FUN_141b10d00(DAT_143786538);
    DAT_143786540 = 0;
    FUN_142936bcc(FUN_142bd4920);
}
}   // namespace f4m_142a946b0

// @f4 0x142a946e0
namespace f4m_142a946e0 {
extern float DAT_145a69f30;
extern float DAT_145a69f50;
extern float DAT_145a69f54;
extern float DAT_145a69f58;

// src: reasoned name (static initializer: fills a uniform three-component value from a scalar)
void InitUniformVector_145a69f50()
{
    DAT_145a69f50 = DAT_145a69f30;
    DAT_145a69f54 = DAT_145a69f30;
    DAT_145a69f58 = DAT_145a69f30;
}
}   // namespace f4m_142a946e0

// @f4 0x142a94710
namespace f4m_142a94710 {
extern float DAT_14378651c;
extern float DAT_145a69f40;
extern float DAT_145a69f44;
extern float DAT_145a69f48;

void FUN_142a94710()
{
	DAT_145a69f40 = DAT_14378651c;
	DAT_145a69f44 = DAT_14378651c;
	DAT_145a69f48 = DAT_14378651c;
}
}   // namespace f4m_142a94710

// @f4 0x142a94740
namespace f4m_142a94740 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4980();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a94740() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4980);
}
}   // namespace f4m_142a94740

// @f4 0x142a94770
namespace f4m_142a94770 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a94770()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a94770

// @f4 0x142a94780
namespace f4m_142a94780 {
void FUN_142bd49e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94780()
{
    FUN_142936bcc(FUN_142bd49e0);
}
}   // namespace f4m_142a94780

// @f4 0x142a94790
namespace f4m_142a94790 {
void FUN_142bd49f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94790()
{
    FUN_142936bcc(FUN_142bd49f0);
}
}   // namespace f4m_142a94790

// @f4 0x142a947a0
namespace f4m_142a947a0 {
void FUN_142bd4a00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a947a0()
{
    FUN_142936bcc(FUN_142bd4a00);
}
}   // namespace f4m_142a947a0

// @f4 0x142a947b0
namespace f4m_142a947b0 {
extern float DAT_145a69f68;
extern float DAT_142c494e8;
extern float DAT_145a69f74;

void FUN_142a947b0()
{
	DAT_145a69f74 = DAT_142c494e8 * DAT_145a69f68;
}
}   // namespace f4m_142a947b0

// @f4 0x142a947d0
namespace f4m_142a947d0 {
extern float DAT_1437866d8;
extern float DAT_145a69f68;

void FUN_142a947d0()
{
    DAT_145a69f68 = DAT_1437866d8;
}
}   // namespace f4m_142a947d0

// @f4 0x142a947f0
namespace f4m_142a947f0 {
extern unsigned char DAT_145a69f60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a947f0()
{
	FUN_1414a5bf0(DAT_145a69f60, 0);
}
}   // namespace f4m_142a947f0

// @f4 0x142a94800
namespace f4m_142a94800 {
extern float DAT_14378670c;
extern float DAT_145a69f7c;

float FUN_142a94800()
{
    DAT_145a69f7c = 1.0f / DAT_14378670c;
    return 1.0f / DAT_14378670c;
}
}   // namespace f4m_142a94800

// @f4 0x142a94820
namespace f4m_142a94820 {
extern float DAT_145a69f74;
extern float DAT_145a69f78;

void FUN_142a94820()
{
    DAT_145a69f78 = DAT_145a69f74;
}
}   // namespace f4m_142a94820

// @f4 0x142a94840
namespace f4m_142a94840 {
extern float DAT_145a69f68;
extern float DAT_145a69f6c;

void FUN_142a94840()
{
    DAT_145a69f6c = DAT_145a69f68;
}
}   // namespace f4m_142a94840

// @f4 0x142a94860
namespace f4m_142a94860 {
extern float DAT_145a69f68;
extern float DAT_145a69f70;

void FUN_142a94860()
{
    DAT_145a69f70 = DAT_145a69f68;
}
}   // namespace f4m_142a94860

// @f4 0x142a94880
namespace f4m_142a94880 {
extern float DAT_145a69f7c;
extern float DAT_145a69f90;
extern float DAT_145a69f94;
extern float DAT_145a69f98;

void FUN_142a94880()
{
	DAT_145a69f90 = DAT_145a69f7c;
	DAT_145a69f94 = DAT_145a69f7c;
	DAT_145a69f98 = DAT_145a69f7c;
}
}   // namespace f4m_142a94880

// @f4 0x142a948b0
namespace f4m_142a948b0 {
extern float DAT_14378670c;
extern float DAT_145a69f80;
extern float DAT_145a69f84;
extern float DAT_145a69f88;

void FUN_142a948b0()
{
	DAT_145a69f80 = DAT_14378670c;
	DAT_145a69f84 = DAT_14378670c;
	DAT_145a69f88 = DAT_14378670c;
}
}   // namespace f4m_142a948b0

// @f4 0x142a948e0
namespace f4m_142a948e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4a10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a948e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4a10);
}
}   // namespace f4m_142a948e0

// @f4 0x142a94910
namespace f4m_142a94910 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a94910()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a94910

// @f4 0x142a94920
namespace f4m_142a94920 {
void FUN_142bd4a70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94920()
{
    FUN_142936bcc(FUN_142bd4a70);
}
}   // namespace f4m_142a94920

// @f4 0x142a94930
namespace f4m_142a94930 {
void FUN_142bd4a80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94930()
{
    FUN_142936bcc(FUN_142bd4a80);
}
}   // namespace f4m_142a94930

// @f4 0x142a94940
namespace f4m_142a94940 {
void FUN_142bd4a90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94940()
{
    FUN_142936bcc(FUN_142bd4a90);
}
}   // namespace f4m_142a94940

// @f4 0x142a94950
namespace f4m_142a94950 {
extern float DAT_145a69fa8;
extern float DAT_142c494e8;
extern float DAT_145a69fb4;

void FUN_142a94950()
{
	DAT_145a69fb4 = DAT_142c494e8 * DAT_145a69fa8;
}
}   // namespace f4m_142a94950

// @f4 0x142a94970
namespace f4m_142a94970 {
extern float DAT_143786718;
extern float DAT_145a69fa8;

void FUN_142a94970()
{
    DAT_145a69fa8 = DAT_143786718;
}
}   // namespace f4m_142a94970

// @f4 0x142a94990
namespace f4m_142a94990 {
extern unsigned char DAT_145a69fa0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a94990()
{
	FUN_1414a5bf0(DAT_145a69fa0, 0);
}
}   // namespace f4m_142a94990

// @f4 0x142a949a0
namespace f4m_142a949a0 {
extern unsigned char DAT_145a69fc0[];

void FUN_140c57160();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, int64_t);

void FUN_142a949a0()
{
    FUN_140c6b080(DAT_145a69fc0, 35, FUN_140c57160, 0, 0);
}
}   // namespace f4m_142a949a0

// @f4 0x142a949d0
namespace f4m_142a949d0 {
extern float DAT_14378674c;
extern float DAT_145a69fbc;

float FUN_142a949d0()
{
    DAT_145a69fbc = 1.0f / DAT_14378674c;
    return 1.0f / DAT_14378674c;
}
}   // namespace f4m_142a949d0

// @f4 0x142a94a60
namespace f4m_142a94a60 {
extern float DAT_145a69fb4;
extern float DAT_145a69fb8;

void FUN_142a94a60()
{
    DAT_145a69fb8 = DAT_145a69fb4;
}
}   // namespace f4m_142a94a60

// @f4 0x142a94a80
namespace f4m_142a94a80 {
extern float DAT_145a69fa8;
extern float DAT_145a69fac;

void FUN_142a94a80()
{
    DAT_145a69fac = DAT_145a69fa8;
}
}   // namespace f4m_142a94a80

// @f4 0x142a94aa0
namespace f4m_142a94aa0 {
extern float DAT_145a69fa8;
extern float DAT_145a69fb0;

void FUN_142a94aa0()
{
    DAT_145a69fb0 = DAT_145a69fa8;
}
}   // namespace f4m_142a94aa0

// @f4 0x142a94ac0
namespace f4m_142a94ac0 {
extern float DAT_145a69fbc;
extern float DAT_145a69fe0;
extern float DAT_145a69fe4;
extern float DAT_145a69fe8;

void FUN_142a94ac0()
{
	DAT_145a69fe0 = DAT_145a69fbc;
	DAT_145a69fe4 = DAT_145a69fbc;
	DAT_145a69fe8 = DAT_145a69fbc;
}
}   // namespace f4m_142a94ac0

// @f4 0x142a94af0
namespace f4m_142a94af0 {
extern float DAT_14378674c;
extern float DAT_145a69fd0;
extern float DAT_145a69fd4;
extern float DAT_145a69fd8;

void FUN_142a94af0()
{
	DAT_145a69fd0 = DAT_14378674c;
	DAT_145a69fd4 = DAT_14378674c;
	DAT_145a69fd8 = DAT_14378674c;
}
}   // namespace f4m_142a94af0

// @f4 0x142a94b20
namespace f4m_142a94b20 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4ae0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a94b20() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4ae0);
}
}   // namespace f4m_142a94b20

// @f4 0x142a94b50
namespace f4m_142a94b50 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a94b50()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a94b50

// @f4 0x142a94b60
namespace f4m_142a94b60 {
void FUN_142bd4b40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94b60()
{
    FUN_142936bcc(FUN_142bd4b40);
}
}   // namespace f4m_142a94b60

// @f4 0x142a94b70
namespace f4m_142a94b70 {
void FUN_142bd4b50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94b70()
{
    FUN_142936bcc(FUN_142bd4b50);
}
}   // namespace f4m_142a94b70

// @f4 0x142a94b80
namespace f4m_142a94b80 {
void FUN_142bd4b60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94b80()
{
    FUN_142936bcc(FUN_142bd4b60);
}
}   // namespace f4m_142a94b80

// @f4 0x142a94b90
namespace f4m_142a94b90 {
extern float DAT_145a69ff8;
extern float DAT_142c494e8;
extern float DAT_145a6a004;

void FUN_142a94b90()
{
	DAT_145a6a004 = DAT_142c494e8 * DAT_145a69ff8;
}
}   // namespace f4m_142a94b90

// @f4 0x142a94bb0
namespace f4m_142a94bb0 {
extern float DAT_143786810;
extern float DAT_145a69ff8;

void FUN_142a94bb0()
{
    DAT_145a69ff8 = DAT_143786810;
}
}   // namespace f4m_142a94bb0

// @f4 0x142a94bd0
namespace f4m_142a94bd0 {
extern unsigned char DAT_145a69ff0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a94bd0()
{
	FUN_1414a5bf0(DAT_145a69ff0, 0);
}
}   // namespace f4m_142a94bd0

// @f4 0x142a94be0
namespace f4m_142a94be0 {
extern float DAT_143786844;
extern float DAT_145a6a00c;

float FUN_142a94be0()
{
    DAT_145a6a00c = 1.0f / DAT_143786844;
    return 1.0f / DAT_143786844;
}
}   // namespace f4m_142a94be0

// @f4 0x142a94c00
namespace f4m_142a94c00 {
extern float DAT_145a6a004;
extern float DAT_145a6a008;

void FUN_142a94c00()
{
    DAT_145a6a008 = DAT_145a6a004;
}
}   // namespace f4m_142a94c00

// @f4 0x142a94c20
namespace f4m_142a94c20 {
extern float DAT_145a69ff8;
extern float DAT_145a69ffc;

void FUN_142a94c20()
{
    DAT_145a69ffc = DAT_145a69ff8;
}
}   // namespace f4m_142a94c20

// @f4 0x142a94c40
namespace f4m_142a94c40 {
extern float DAT_145a69ff8;
extern float DAT_145a6a000;

void FUN_142a94c40()
{
    DAT_145a6a000 = DAT_145a69ff8;
}
}   // namespace f4m_142a94c40

// @f4 0x142a94c60
namespace f4m_142a94c60 {
extern float DAT_145a6a00c;
extern float DAT_145a6a020;
extern float DAT_145a6a024;
extern float DAT_145a6a028;

void FUN_142a94c60()
{
	DAT_145a6a020 = DAT_145a6a00c;
	DAT_145a6a024 = DAT_145a6a00c;
	DAT_145a6a028 = DAT_145a6a00c;
}
}   // namespace f4m_142a94c60

// @f4 0x142a94c90
namespace f4m_142a94c90 {
extern float DAT_143786844;
extern float DAT_145a6a010;
extern float DAT_145a6a014;
extern float DAT_145a6a018;

void FUN_142a94c90()
{
	DAT_145a6a010 = DAT_143786844;
	DAT_145a6a014 = DAT_143786844;
	DAT_145a6a018 = DAT_143786844;
}
}   // namespace f4m_142a94c90

// @f4 0x142a94cc0
namespace f4m_142a94cc0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4b70();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a94cc0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4b70);
}
}   // namespace f4m_142a94cc0

// @f4 0x142a94cf0
namespace f4m_142a94cf0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a94cf0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a94cf0

// @f4 0x142a94d00
namespace f4m_142a94d00 {
void FUN_142bd4bd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94d00()
{
    FUN_142936bcc(FUN_142bd4bd0);
}
}   // namespace f4m_142a94d00

// @f4 0x142a94d10
namespace f4m_142a94d10 {
void FUN_142bd4be0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94d10()
{
    FUN_142936bcc(FUN_142bd4be0);
}
}   // namespace f4m_142a94d10

// @f4 0x142a94d20
namespace f4m_142a94d20 {
void FUN_142bd4bf0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94d20()
{
    FUN_142936bcc(FUN_142bd4bf0);
}
}   // namespace f4m_142a94d20

// @f4 0x142a94d30
namespace f4m_142a94d30 {
extern float DAT_145a6a038;
extern float DAT_142c494e8;
extern float DAT_145a6a044;

void FUN_142a94d30()
{
	DAT_145a6a044 = DAT_142c494e8 * DAT_145a6a038;
}
}   // namespace f4m_142a94d30

// @f4 0x142a94d50
namespace f4m_142a94d50 {
extern float DAT_143786870;
extern float DAT_145a6a038;

void FUN_142a94d50()
{
    DAT_145a6a038 = DAT_143786870;
}
}   // namespace f4m_142a94d50

// @f4 0x142a94d70
namespace f4m_142a94d70 {
extern unsigned char DAT_145a6a030[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a94d70()
{
	FUN_1414a5bf0(DAT_145a6a030, 0);
}
}   // namespace f4m_142a94d70

// @f4 0x142a94d80
namespace f4m_142a94d80 {
extern unsigned char DAT_145a6a050[];

void FUN_140c58a40();
void FUN_140c58b80();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a94d80()
{
    FUN_140c6b080(DAT_145a6a050, 10, FUN_140c58a40, 0, FUN_140c58b80);
}
}   // namespace f4m_142a94d80

// @f4 0x142a94db0
namespace f4m_142a94db0 {
extern float DAT_1437868a4;
extern float DAT_145a6a04c;

float FUN_142a94db0()
{
    DAT_145a6a04c = 1.0f / DAT_1437868a4;
    return 1.0f / DAT_1437868a4;
}
}   // namespace f4m_142a94db0

// @f4 0x142a94dd0
namespace f4m_142a94dd0 {
extern float DAT_145a6a044;
extern float DAT_145a6a048;

void FUN_142a94dd0()
{
    DAT_145a6a048 = DAT_145a6a044;
}
}   // namespace f4m_142a94dd0

// @f4 0x142a94df0
namespace f4m_142a94df0 {
extern float DAT_145a6a038;
extern float DAT_145a6a03c;

void FUN_142a94df0()
{
    DAT_145a6a03c = DAT_145a6a038;
}
}   // namespace f4m_142a94df0

// @f4 0x142a94e10
namespace f4m_142a94e10 {
extern float DAT_145a6a038;
extern float DAT_145a6a040;

void FUN_142a94e10()
{
    DAT_145a6a040 = DAT_145a6a038;
}
}   // namespace f4m_142a94e10

// @f4 0x142a94e30
namespace f4m_142a94e30 {
extern float DAT_145a6a04c;
extern float DAT_145a6a070;
extern float DAT_145a6a074;
extern float DAT_145a6a078;

void FUN_142a94e30()
{
	DAT_145a6a070 = DAT_145a6a04c;
	DAT_145a6a074 = DAT_145a6a04c;
	DAT_145a6a078 = DAT_145a6a04c;
}
}   // namespace f4m_142a94e30

// @f4 0x142a94e60
namespace f4m_142a94e60 {
extern float DAT_1437868a4;
extern float DAT_145a6a060;
extern float DAT_145a6a064;
extern float DAT_145a6a068;

void FUN_142a94e60()
{
	DAT_145a6a060 = DAT_1437868a4;
	DAT_145a6a064 = DAT_1437868a4;
	DAT_145a6a068 = DAT_1437868a4;
}
}   // namespace f4m_142a94e60

// @f4 0x142a94e90
namespace f4m_142a94e90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd4c00();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a94e90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd4c00);
}
}   // namespace f4m_142a94e90

// @f4 0x142a94ec0
namespace f4m_142a94ec0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a94ec0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a94ec0

// @f4 0x142a94ed0
namespace f4m_142a94ed0 {
void FUN_142bd4c60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94ed0()
{
    FUN_142936bcc(FUN_142bd4c60);
}
}   // namespace f4m_142a94ed0

// @f4 0x142a94ee0
namespace f4m_142a94ee0 {
void FUN_142bd4c70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94ee0()
{
    FUN_142936bcc(FUN_142bd4c70);
}
}   // namespace f4m_142a94ee0

// @f4 0x142a94ef0
namespace f4m_142a94ef0 {
void FUN_142bd4c80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a94ef0()
{
    FUN_142936bcc(FUN_142bd4c80);
}
}   // namespace f4m_142a94ef0

// @f4 0x142a94f00
namespace f4m_142a94f00 {
extern float DAT_145a6a088;
extern float DAT_142c494e8;
extern float DAT_145a6a094;

void FUN_142a94f00()
{
	DAT_145a6a094 = DAT_142c494e8 * DAT_145a6a088;
}
}   // namespace f4m_142a94f00

// @f4 0x142a94f20
namespace f4m_142a94f20 {
extern float DAT_1437868d8;
extern float DAT_145a6a088;

void FUN_142a94f20()
{
    DAT_145a6a088 = DAT_1437868d8;
}
}   // namespace f4m_142a94f20

// @f4 0x142a94f40
namespace f4m_142a94f40 {
extern unsigned char DAT_145a6a080[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a94f40()
{
	FUN_1414a5bf0(DAT_145a6a080, 0);
}
}   // namespace f4m_142a94f40

// @f4 0x142a94f50
namespace f4m_142a94f50 {
extern unsigned char DAT_145a6a0a2[];

void FUN_140c4e750();
void FUN_140c59240();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a94f50()
{
    FUN_140c6b080(DAT_145a6a0a2, 28, FUN_140c59240, 0, FUN_140c4e750);
}
}   // namespace f4m_142a94f50

// @f4 0x142a94f80
namespace f4m_142a94f80 {
extern unsigned char DAT_145a6a0a0[];

void FUN_140c4e750();
void FUN_140c59080();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a94f80()
{
    FUN_140c6b080(DAT_145a6a0a0, 3, FUN_140c59080, 0, FUN_140c4e750);
}
}   // namespace f4m_142a94f80

// @f4 0x142a94fb0
namespace f4m_142a94fb0 {
extern unsigned char DAT_145a6a0a1[];

void FUN_140c4e750();
void FUN_140c59160();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a94fb0()
{
    FUN_140c6b080(DAT_145a6a0a1, 27, FUN_140c59160, 0, FUN_140c4e750);
}
}   // namespace f4m_142a94fb0

// @f4 0x142a94fe0
namespace f4m_142a94fe0 {
extern unsigned char DAT_145a6a0a3[];

void FUN_140c4e750();
void FUN_140c59320();
void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());

void FUN_142a94fe0()
{
    FUN_140c6b080(DAT_145a6a0a3, 29, FUN_140c59320, 0, FUN_140c4e750);
}
}   // namespace f4m_142a94fe0

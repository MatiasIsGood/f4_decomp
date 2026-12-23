// src/f4staging/f4blk_142a90000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a99010
namespace f4m_142a99010 {
typedef void (*EffectFn)();

extern "C" {
    void* FUN_140c6b080(void* registrar, int effectId, EffectFn instantiate, void* unused, EffectFn checkTarget);
    void FUN_140c87eb0();
    void FUN_140c880d0();
}
extern unsigned char DAT_145a6af97[];

// Dynamic initializer for the calm active-effect registrar. // src: PDB 1.10.155
void* FUN_142a99010()
{
    return FUN_140c6b080(DAT_145a6af97, 6, FUN_140c87eb0, nullptr, FUN_140c880d0);
}
}   // namespace f4m_142a99010

// @f4 0x142a99040
namespace f4m_142a99040 {
extern unsigned char DAT_145a6af94[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c87eb0();
void FUN_140c880d0();

void FUN_142a99040()
{
    FUN_140c6b080(DAT_145a6af94, 7, FUN_140c87eb0, 0, FUN_140c880d0);
}
}   // namespace f4m_142a99040

// @f4 0x142a99070
namespace f4m_142a99070 {
extern float DAT_143787a54;
extern float DAT_145a6af8c;

float FUN_142a99070()
{
    DAT_145a6af8c = 1.0f / DAT_143787a54;
    return 1.0f / DAT_143787a54;
}
}   // namespace f4m_142a99070

// @f4 0x142a99090
namespace f4m_142a99090 {
extern float DAT_145a6af84;
extern float DAT_145a6af88;

void FUN_142a99090()
{
    DAT_145a6af88 = DAT_145a6af84;
}
}   // namespace f4m_142a99090

// @f4 0x142a990b0
namespace f4m_142a990b0 {
extern float DAT_145a6af84;
extern float DAT_145a6af90;

void FUN_142a990b0()
{
    DAT_145a6af90 = DAT_145a6af84;
}
}   // namespace f4m_142a990b0

// @f4 0x142a990d0
namespace f4m_142a990d0 {
extern float DAT_145a6af78;
extern float DAT_145a6af7c;

void FUN_142a990d0()
{
    DAT_145a6af7c = DAT_145a6af78;
}
}   // namespace f4m_142a990d0

// @f4 0x142a990f0
namespace f4m_142a990f0 {
extern float DAT_145a6af78;
extern float DAT_145a6af80;

void FUN_142a990f0()
{
    DAT_145a6af80 = DAT_145a6af78;
}
}   // namespace f4m_142a990f0

// @f4 0x142a99110
namespace f4m_142a99110 {
extern unsigned char DAT_145a6af98[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c87eb0();
void FUN_140c880d0();

void FUN_142a99110()
{
    FUN_140c6b080(DAT_145a6af98, 8, FUN_140c87eb0, 0, FUN_140c880d0);
}
}   // namespace f4m_142a99110

// @f4 0x142a99140
namespace f4m_142a99140 {
extern unsigned char DAT_145a6af96[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c87eb0();
void FUN_140c880d0();

void FUN_142a99140()
{
    FUN_140c6b080(DAT_145a6af96, 38, FUN_140c87eb0, 0, FUN_140c880d0);
}
}   // namespace f4m_142a99140

// @f4 0x142a99170
namespace f4m_142a99170 {
extern unsigned char DAT_145a6af95[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c87eb0();
void FUN_140c88240();

void FUN_142a99170()
{
    FUN_140c6b080(DAT_145a6af95, 24, FUN_140c87eb0, 0, FUN_140c88240);
}
}   // namespace f4m_142a99170

// @f4 0x142a991a0
namespace f4m_142a991a0 {
extern float DAT_145a6af8c;
extern float DAT_145a6afb0;
extern float DAT_145a6afb4;
extern float DAT_145a6afb8;

void FUN_142a991a0()
{
	DAT_145a6afb0 = DAT_145a6af8c;
	DAT_145a6afb4 = DAT_145a6af8c;
	DAT_145a6afb8 = DAT_145a6af8c;
}
}   // namespace f4m_142a991a0

// @f4 0x142a991d0
namespace f4m_142a991d0 {
extern float DAT_143787a54;
extern float DAT_145a6afa0;
extern float DAT_145a6afa4;
extern float DAT_145a6afa8;

void FUN_142a991d0()
{
	DAT_145a6afa0 = DAT_143787a54;
	DAT_145a6afa4 = DAT_143787a54;
	DAT_145a6afa8 = DAT_143787a54;
}
}   // namespace f4m_142a991d0

// @f4 0x142a99200
namespace f4m_142a99200 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd63d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a99200() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd63d0);
}
}   // namespace f4m_142a99200

// @f4 0x142a99230
namespace f4m_142a99230 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a99230()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a99230

// @f4 0x142a99240
namespace f4m_142a99240 {
void FUN_142bd6430();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99240()
{
    FUN_142936bcc(FUN_142bd6430);
}
}   // namespace f4m_142a99240

// @f4 0x142a99250
namespace f4m_142a99250 {
void FUN_142bd6440();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99250()
{
    FUN_142936bcc(FUN_142bd6440);
}
}   // namespace f4m_142a99250

// @f4 0x142a99260
namespace f4m_142a99260 {
void FUN_142bd6450();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99260()
{
    FUN_142936bcc(FUN_142bd6450);
}
}   // namespace f4m_142a99260

// @f4 0x142a99270
namespace f4m_142a99270 {
void FUN_142bd6460();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99270()
{
    FUN_142936bcc(FUN_142bd6460);
}
}   // namespace f4m_142a99270

// @f4 0x142a99280
namespace f4m_142a99280 {
void FUN_142bd6470();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99280()
{
    FUN_142936bcc(FUN_142bd6470);
}
}   // namespace f4m_142a99280

// @f4 0x142a99290
namespace f4m_142a99290 {
extern float DAT_145a6afc8;
extern float DAT_142c494e8;
extern float DAT_145a6afd4;

void FUN_142a99290()
{
	DAT_145a6afd4 = DAT_142c494e8 * DAT_145a6afc8;
}
}   // namespace f4m_142a99290

// @f4 0x142a992b0
namespace f4m_142a992b0 {
extern float DAT_143787b7c;
extern float DAT_145a6afc8;

void FUN_142a992b0()
{
    DAT_145a6afc8 = DAT_143787b7c;
}
}   // namespace f4m_142a992b0

// @f4 0x142a992d0
namespace f4m_142a992d0 {
extern unsigned char DAT_145a6afc0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a992d0()
{
	FUN_1414a5bf0(DAT_145a6afc0, 0);
}
}   // namespace f4m_142a992d0

// @f4 0x142a992e0
namespace f4m_142a992e0 {
extern float DAT_143787bb0;
extern float DAT_145a6afdc;

float FUN_142a992e0()
{
    DAT_145a6afdc = 1.0f / DAT_143787bb0;
    return 1.0f / DAT_143787bb0;
}
}   // namespace f4m_142a992e0

// @f4 0x142a99300
namespace f4m_142a99300 {
extern float DAT_145a6afd4;
extern float DAT_145a6afd8;

void FUN_142a99300()
{
    DAT_145a6afd8 = DAT_145a6afd4;
}
}   // namespace f4m_142a99300

// @f4 0x142a99320
namespace f4m_142a99320 {
extern float DAT_145a6afc8;
extern float DAT_145a6afcc;

void FUN_142a99320()
{
    DAT_145a6afcc = DAT_145a6afc8;
}
}   // namespace f4m_142a99320

// @f4 0x142a99340
namespace f4m_142a99340 {
extern float DAT_145a6afc8;
extern float DAT_145a6afd0;

void FUN_142a99340()
{
    DAT_145a6afd0 = DAT_145a6afc8;
}
}   // namespace f4m_142a99340

// @f4 0x142a99360
namespace f4m_142a99360 {
extern unsigned char DAT_145a6afe0[];

void FUN_140c6b080(void*, uint32_t, void (*)(), void (*)(), int64_t);
void FUN_140c89b30();
void FUN_140c8a270();

void FUN_142a99360()
{
    FUN_140c6b080(DAT_145a6afe0, 20, FUN_140c8a270, FUN_140c89b30, 0);
}
}   // namespace f4m_142a99360

// @f4 0x142a993a0
namespace f4m_142a993a0 {
extern float DAT_145a6afdc;
extern float DAT_145a6b000;
extern float DAT_145a6b004;
extern float DAT_145a6b008;

void FUN_142a993a0()
{
	DAT_145a6b000 = DAT_145a6afdc;
	DAT_145a6b004 = DAT_145a6afdc;
	DAT_145a6b008 = DAT_145a6afdc;
}
}   // namespace f4m_142a993a0

// @f4 0x142a993d0
namespace f4m_142a993d0 {
extern float DAT_143787bb0;
extern float DAT_145a6aff0;
extern float DAT_145a6aff4;
extern float DAT_145a6aff8;

void FUN_142a993d0()
{
	DAT_145a6aff0 = DAT_143787bb0;
	DAT_145a6aff4 = DAT_143787bb0;
	DAT_145a6aff8 = DAT_143787bb0;
}
}   // namespace f4m_142a993d0

// @f4 0x142a99400
namespace f4m_142a99400 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd6480();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a99400() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd6480);
}
}   // namespace f4m_142a99400

// @f4 0x142a99430
namespace f4m_142a99430 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a99430()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a99430

// @f4 0x142a99440
namespace f4m_142a99440 {
void FUN_142bd64e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99440()
{
    FUN_142936bcc(FUN_142bd64e0);
}
}   // namespace f4m_142a99440

// @f4 0x142a99450
namespace f4m_142a99450 {
void FUN_142bd64f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99450()
{
    FUN_142936bcc(FUN_142bd64f0);
}
}   // namespace f4m_142a99450

// @f4 0x142a99460
namespace f4m_142a99460 {
void FUN_142bd6500();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99460()
{
    FUN_142936bcc(FUN_142bd6500);
}
}   // namespace f4m_142a99460

// @f4 0x142a99470
namespace f4m_142a99470 {
void FUN_142bd6510();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99470()
{
    FUN_142936bcc(FUN_142bd6510);
}
}   // namespace f4m_142a99470

// @f4 0x142a99480
namespace f4m_142a99480 {
extern float DAT_145a6b018;
extern float DAT_142c494e8;
extern float DAT_145a6b024;

void FUN_142a99480()
{
	DAT_145a6b024 = DAT_142c494e8 * DAT_145a6b018;
}
}   // namespace f4m_142a99480

// @f4 0x142a994a0
namespace f4m_142a994a0 {
extern float DAT_143787be0;
extern float DAT_145a6b018;

void FUN_142a994a0()
{
    DAT_145a6b018 = DAT_143787be0;
}
}   // namespace f4m_142a994a0

// @f4 0x142a994c0
namespace f4m_142a994c0 {
extern unsigned char DAT_145a6b010[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a994c0()
{
	FUN_1414a5bf0(DAT_145a6b010, 0);
}
}   // namespace f4m_142a994c0

// @f4 0x142a994d0
namespace f4m_142a994d0 {
extern float DAT_143787c14;
extern float DAT_145a6b02c;

float FUN_142a994d0()
{
    DAT_145a6b02c = 1.0f / DAT_143787c14;
    return 1.0f / DAT_143787c14;
}
}   // namespace f4m_142a994d0

// @f4 0x142a994f0
namespace f4m_142a994f0 {
extern float DAT_145a6b024;
extern float DAT_145a6b028;

void FUN_142a994f0()
{
    DAT_145a6b028 = DAT_145a6b024;
}
}   // namespace f4m_142a994f0

// @f4 0x142a99510
namespace f4m_142a99510 {
extern float DAT_145a6b024;
extern float DAT_145a6b030;

void FUN_142a99510()
{
    DAT_145a6b030 = DAT_145a6b024;
}
}   // namespace f4m_142a99510

// @f4 0x142a99530
namespace f4m_142a99530 {
extern float DAT_145a6b018;
extern float DAT_145a6b01c;

void FUN_142a99530()
{
    DAT_145a6b01c = DAT_145a6b018;
}
}   // namespace f4m_142a99530

// @f4 0x142a99550
namespace f4m_142a99550 {
extern float DAT_145a6b018;
extern float DAT_145a6b020;

void FUN_142a99550()
{
    DAT_145a6b020 = DAT_145a6b018;
}
}   // namespace f4m_142a99550

// @f4 0x142a99570
namespace f4m_142a99570 {
extern float DAT_145a6b02c;
extern float DAT_145a6b050;
extern float DAT_145a6b054;
extern float DAT_145a6b058;

void FUN_142a99570()
{
	DAT_145a6b050 = DAT_145a6b02c;
	DAT_145a6b054 = DAT_145a6b02c;
	DAT_145a6b058 = DAT_145a6b02c;
}
}   // namespace f4m_142a99570

// @f4 0x142a995a0
namespace f4m_142a995a0 {
extern float DAT_143787c14;
extern float DAT_145a6b040;
extern float DAT_145a6b044;
extern float DAT_145a6b048;

void FUN_142a995a0()
{
	DAT_145a6b040 = DAT_143787c14;
	DAT_145a6b044 = DAT_143787c14;
	DAT_145a6b048 = DAT_143787c14;
}
}   // namespace f4m_142a995a0

// @f4 0x142a995d0
namespace f4m_142a995d0 {
// callee and data/function references resolve by their addresses in the symbol names (src: executable addresses).
extern "C" {
void FUN_140c6b080(void* arg0, uintptr_t arg1, void* arg2, uintptr_t arg3, void* arg4);
extern unsigned char DAT_145a6b034;
void FUN_140c8a960();
void FUN_140c8aa70();
}

// src: reasoned name -- registers a handler table with the runtime.
void RegisterHandlerTable()
{
    FUN_140c6b080(&DAT_145a6b034, 0, (void*)&FUN_140c8a960, 0, (void*)&FUN_140c8aa70);
}
}   // namespace f4m_142a995d0

// @f4 0x142a99640
namespace f4m_142a99640 {
extern int DAT_145a6b404;

void FUN_142a99640()
{
    DAT_145a6b404 = 0;
}
}   // namespace f4m_142a99640

// @f4 0x142a99650
namespace f4m_142a99650 {
void FUN_142bd6580();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99650()
{
    FUN_142936bcc(FUN_142bd6580);
}
}   // namespace f4m_142a99650

// @f4 0x142a99660
namespace f4m_142a99660 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a99660()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a99660

// @f4 0x142a996b0
namespace f4m_142a996b0 {
void FUN_142bd6590();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a996b0()
{
    FUN_142936bcc(FUN_142bd6590);
}
}   // namespace f4m_142a996b0

// @f4 0x142a996c0
namespace f4m_142a996c0 {
void FUN_142bd65a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a996c0()
{
    FUN_142936bcc(FUN_142bd65a0);
}
}   // namespace f4m_142a996c0

// @f4 0x142a996d0
namespace f4m_142a996d0 {
void FUN_142bd65b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a996d0()
{
    FUN_142936bcc(FUN_142bd65b0);
}
}   // namespace f4m_142a996d0

// @f4 0x142a996e0
namespace f4m_142a996e0 {
void FUN_142bd65c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a996e0()
{
    FUN_142936bcc(FUN_142bd65c0);
}
}   // namespace f4m_142a996e0

// @f4 0x142a996f0
namespace f4m_142a996f0 {
void FUN_142bd65d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a996f0()
{
    FUN_142936bcc(FUN_142bd65d0);
}
}   // namespace f4m_142a996f0

// @f4 0x142a99700
namespace f4m_142a99700 {
void FUN_142bd65e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99700()
{
    FUN_142936bcc(FUN_142bd65e0);
}
}   // namespace f4m_142a99700

// @f4 0x142a99710
namespace f4m_142a99710 {
extern int DAT_145a6b3bc;

void FUN_142a99710()
{
    DAT_145a6b3bc = 0;
}
}   // namespace f4m_142a99710

// @f4 0x142a99720
namespace f4m_142a99720 {
void FUN_142bd65f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99720()
{
    FUN_142936bcc(FUN_142bd65f0);
}
}   // namespace f4m_142a99720

// @f4 0x142a99730
namespace f4m_142a99730 {
void FUN_142bd6620();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99730()
{
    FUN_142936bcc(FUN_142bd6620);
}
}   // namespace f4m_142a99730

// @f4 0x142a99740
namespace f4m_142a99740 {
extern int DAT_145a6b3b4;

void FUN_142a99740()
{
    DAT_145a6b3b4 = 0;
}
}   // namespace f4m_142a99740

// @f4 0x142a99750
namespace f4m_142a99750 {
void FUN_142bd6630();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99750()
{
    FUN_142936bcc(FUN_142bd6630);
}
}   // namespace f4m_142a99750

// @f4 0x142a99760
namespace f4m_142a99760 {
extern unsigned char DAT_145a6b130[];
void FUN_140c97530(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd6640();

void FUN_142a99760()
{
    void* cur = DAT_145a6b130;
    int cur2 = 7;
    do
    {
        FUN_140c97530(cur);
        cur = (uint8_t*)cur + 0x50;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    FUN_142936bcc(FUN_142bd6640);
}
}   // namespace f4m_142a99760

// @f4 0x142a997a0
namespace f4m_142a997a0 {
void DAT_142bd67c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143787f88 is statically initialised with the `anonymous namespace'::CategoryPrefSettingApplier vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CategoryPrefSettingApplier object.
int RegisterExitDestructor_CategoryPrefSettingApplier()
{
    return FUN_142936bcc(DAT_142bd67c0);
}
}   // namespace f4m_142a997a0

// @f4 0x142a997b0
namespace f4m_142a997b0 {
void DAT_142bd67d0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143787f78 is statically initialised with the `anonymous namespace'::CellAcousticSpaceListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CellAcousticSpaceListener object.
int RegisterExitDestructor_CellAcousticSpaceListener()
{
    return FUN_142936bcc(DAT_142bd67d0);
}
}   // namespace f4m_142a997b0

// @f4 0x142a997c0
namespace f4m_142a997c0 {
void FUN_142bd67e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a997c0()
{
    FUN_142936bcc(FUN_142bd67e0);
}
}   // namespace f4m_142a997c0

// @f4 0x142a997d0
namespace f4m_142a997d0 {
extern float DAT_145a6b0ec;
extern float DAT_142c494e8;
extern float DAT_145a6b100;

void FUN_142a997d0()
{
	DAT_145a6b100 = DAT_142c494e8 * DAT_145a6b0ec;
}
}   // namespace f4m_142a997d0

// @f4 0x142a997f0
namespace f4m_142a997f0 {
extern float DAT_143787c4c;
extern float DAT_145a6b0ec;

void FUN_142a997f0()
{
    DAT_145a6b0ec = DAT_143787c4c;
}
}   // namespace f4m_142a997f0

// @f4 0x142a99810
namespace f4m_142a99810 {
extern unsigned char DAT_145a6b420[];
void FUN_140c97740(void*, const char*, float, float, float, float);
void FUN_142936bcc(void (*)());
void FUN_142bd67f0();

void FUN_142a99810()
{
    FUN_140c97740(DAT_145a6b420, "fDialogue", -12.0f, -12.0f, -12.0f, -12.0f);
    FUN_142936bcc(FUN_142bd67f0);
}
}   // namespace f4m_142a99810

// @f4 0x142a99850
namespace f4m_142a99850 {
extern unsigned char DAT_145a6b408[];
void FUN_141b10910(void*);

void FUN_142a99850()
{
    FUN_141b10910(DAT_145a6b408);
}
}   // namespace f4m_142a99850

// @f4 0x142a99860
namespace f4m_142a99860 {
extern unsigned char DAT_145a6b0f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a99860()
{
	FUN_1414a5bf0(DAT_145a6b0f0, 0);
}
}   // namespace f4m_142a99860

// @f4 0x142a99870
namespace f4m_142a99870 {
extern unsigned char DAT_145a6b760[];

void FUN_140c97740(void*, const char*, float, float, float, float);
void FUN_142936bcc(void (*)());
void FUN_142bd6800();

void FUN_142a99870()
{
    FUN_140c97740(DAT_145a6b760, "fHighlight", -3.0f, 0.0f, -6.0f, 0.0f);
    FUN_142936bcc(FUN_142bd6800);
}
}   // namespace f4m_142a99870

// @f4 0x142a998c0
namespace f4m_142a998c0 {
extern int DAT_143787e78;
extern void* DAT_143787e70;
void FUN_142936bcc(void (*)());
void FUN_142bd6810();

void FUN_142a998c0()
{
    DAT_143787e70 = 0;
    DAT_143787e78 = 0;
    FUN_142936bcc(FUN_142bd6810);
}
}   // namespace f4m_142a998c0

// @f4 0x142a998e0
namespace f4m_142a998e0 {
extern unsigned char DAT_145a6b900[];

void FUN_140c97740(void*, const char*, float, float, float, float);
void FUN_142936bcc(void (*)());
void FUN_142bd6820();

void FUN_142a998e0()
{
    FUN_140c97740(DAT_145a6b900, "fHolotape", -12.0f, 0.0f, -12.0f, -12.0f);
    FUN_142936bcc(FUN_142bd6820);
}
}   // namespace f4m_142a998e0

// @f4 0x142a99920
namespace f4m_142a99920 {
void DAT_142bd6830();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143787f90 is statically initialised with the `anonymous namespace'::TESAudioInitialLoadListener vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TESAudioInitialLoadListener object.
int RegisterExitDestructor_TESAudioInitialLoadListener()
{
    return FUN_142936bcc(DAT_142bd6830);
}
}   // namespace f4m_142a99920

// @f4 0x142a99930
namespace f4m_142a99930 {
extern unsigned char DAT_145a6b5c0[];

void FUN_140c97740(void*, const char*, float, float, float, float);
void FUN_142936bcc(void (*)());
void FUN_142bd6840();

void FUN_142a99930()
{
    FUN_140c97740(DAT_145a6b5c0, "fInteresting", -6.0f, 0.0f, -6.0f, 0.0f);
    FUN_142936bcc(FUN_142bd6840);
}
}   // namespace f4m_142a99930

// @f4 0x142a99970
namespace f4m_142a99970 {
void DAT_142bd6850();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_142a99970()
{
    return FUN_142936bcc(DAT_142bd6850);
}
}   // namespace f4m_142a99970

// @f4 0x142a99980
namespace f4m_142a99980 {
extern int DAT_143787e98;
extern void* DAT_143787e90;
void FUN_142936bcc(void (*)());
void FUN_142bd6860();

void FUN_142a99980()
{
    DAT_143787e90 = 0;
    DAT_143787e98 = 0;
    FUN_142936bcc(FUN_142bd6860);
}
}   // namespace f4m_142a99980

// @f4 0x142a999a0
namespace f4m_142a999a0 {
extern unsigned char DAT_145a6b118[];
extern unsigned char DAT_145a6b128[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd6870();

void FUN_142a999a0()
{
    FUN_141b10fd0(DAT_145a6b118);
    FUN_141b10d00(DAT_145a6b128);
    FUN_142936bcc(FUN_142bd6870);
}
}   // namespace f4m_142a999a0

// @f4 0x142a999d0
namespace f4m_142a999d0 {
void FUN_142bd68d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a999d0()
{
    FUN_142936bcc(FUN_142bd68d0);
}
}   // namespace f4m_142a999d0

// @f4 0x142a999e0
namespace f4m_142a999e0 {
void FUN_142bd68e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a999e0()
{
    FUN_142936bcc(FUN_142bd68e0);
}
}   // namespace f4m_142a999e0

// @f4 0x142a999f0
namespace f4m_142a999f0 {
void FUN_142bd68f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a999f0()
{
    FUN_142936bcc(FUN_142bd68f0);
}
}   // namespace f4m_142a999f0

// @f4 0x142a99a00
namespace f4m_142a99a00 {
void FUN_142bd6900();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99a00()
{
    FUN_142936bcc(FUN_142bd6900);
}
}   // namespace f4m_142a99a00

// @f4 0x142a99a10
namespace f4m_142a99a10 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145a6b3c8[];
extern unsigned char DAT_145a6b3d8[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd6930();

void FUN_142a99a10()
{
    FUN_141b10fd0(DAT_145a6b3c8);
    FUN_141b10d00(DAT_145a6b3d8);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145a6b3c8;
        FUN_141b10d50(DAT_145a6b3d8, &tmp, 0, 0x10);
    }
    FUN_142936bcc(FUN_142bd6930);
}
}   // namespace f4m_142a99a10

// @f4 0x142a99a70
namespace f4m_142a99a70 {
void FUN_142bd6990();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a99a70()
{
    FUN_142936bcc(FUN_142bd6990);
}
}   // namespace f4m_142a99a70

// @f4 0x142a99a80
namespace f4m_142a99a80 {
extern int DAT_145a6b3c4;

void FUN_142a99a80()
{
    DAT_145a6b3c4 = 0;
}
}   // namespace f4m_142a99a80

// @f4 0x142a99a90
namespace f4m_142a99a90 {
extern int DAT_145a6b114;

void FUN_142a99a90()
{
    DAT_145a6b114 = 0;
}
}   // namespace f4m_142a99a90

// @f4 0x142a99aa0
namespace f4m_142a99aa0 {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c4a948[];
extern unsigned char DAT_145a6b3e8[];
extern unsigned char DAT_145a6b3f8[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bd69a0();

void FUN_142a99aa0()
{
    FUN_141b10fd0(DAT_145a6b3e8);
    FUN_141b10d00(DAT_145a6b3f8);
    {
        StackObj20 tmp;
        tmp.m0 = DAT_142c4a948;
        tmp.m8 = DAT_145a6b3e8;
        FUN_141b10d50(DAT_145a6b3f8, &tmp, 8, 8);
    }
    FUN_142936bcc(FUN_142bd69a0);
}
}   // namespace f4m_142a99aa0

// @f4 0x142a99b00
namespace f4m_142a99b00 {
extern int DAT_145a6b3e4;

void FUN_142a99b00()
{
    DAT_145a6b3e4 = 0;
}
}   // namespace f4m_142a99b00

// @f4 0x142a99b10
namespace f4m_142a99b10 {
void DAT_142bd6a60();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143787f70 is statically initialised with the `anonymous namespace'::PlayerOPMMgr::HotloadRefresher vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerOPMMgr::HotloadRefresher object.
int RegisterExitDestructor_PlayerOPMMgr_HotloadRefresher()
{
    return FUN_142936bcc(DAT_142bd6a60);
}
}   // namespace f4m_142a99b10

// @f4 0x142a99b20
namespace f4m_142a99b20 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_143787cc0;   // INISetting "bRegionSoundsEnabled:Audio"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bd6a70();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRegionSoundsEnabled:Audio": registers it with the INISettingCollection.
// src: STRING "bRegionSoundsEnabled:Audio" (the key of the setting at DAT_143787cc0)
void InitINISetting_bRegionSoundsEnabled_Audio()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143787cc0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bd6a70);
}
}   // namespace f4m_142a99b20

// @f4 0x142a99b80
namespace f4m_142a99b80 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_143787d38;
void SettingDestructor_fASFadeInTime_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fASFadeInTime:Audio"
void InitINISetting_fASFadeInTime_Audio()
{
    INISettingCollection::Register(&DAT_143787d38, 1.5f);
    FUN_142936bcc(SettingDestructor_fASFadeInTime_Audio);
}
}   // namespace f4m_142a99b80

// @f4 0x142a99db0
namespace f4m_142a99db0 {
extern float DAT_143787c54;
extern float DAT_145a6b0e8;

float FUN_142a99db0()
{
    DAT_145a6b0e8 = 1.0f / DAT_143787c54;
    return 1.0f / DAT_143787c54;
}
}   // namespace f4m_142a99db0

// @f4 0x142a99f20
namespace f4m_142a99f20 {
extern float DAT_145a6b100;
extern float DAT_145a6b104;

void FUN_142a99f20()
{
    DAT_145a6b104 = DAT_145a6b100;
}
}   // namespace f4m_142a99f20

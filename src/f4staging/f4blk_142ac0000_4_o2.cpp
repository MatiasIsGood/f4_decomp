// src/f4staging/f4blk_142ac0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142ac4000
namespace f4m_142ac4000 {
extern float DAT_145adafe4;
extern float DAT_145adafe8;

void FUN_142ac4000()
{
    DAT_145adafe8 = DAT_145adafe4;
}
}   // namespace f4m_142ac4000

// @f4 0x142ac42c0
namespace f4m_142ac42c0 {
extern float DAT_145adafd8;
extern float DAT_145adafdc;

void FUN_142ac42c0()
{
    DAT_145adafdc = DAT_145adafd8;
}
}   // namespace f4m_142ac42c0

// @f4 0x142ac42e0
namespace f4m_142ac42e0 {
extern float DAT_145adafd8;
extern float DAT_145adafe0;

void FUN_142ac42e0()
{
    DAT_145adafe0 = DAT_145adafd8;
}
}   // namespace f4m_142ac42e0

// @f4 0x142ac4300
namespace f4m_142ac4300 {
// Static initializer: fills the global point at DAT_145adb010 with the scalar at DAT_145adafec in all three components.

extern float DAT_145adafec;
extern NiPoint3 DAT_145adb010;

void FUN_142ac4300()
{
	float value = DAT_145adafec;
	DAT_145adb010.x = value;
	DAT_145adb010.y = value;
	DAT_145adb010.z = value;
}
}   // namespace f4m_142ac4300

// @f4 0x142ac4330
namespace f4m_142ac4330 {
extern float DAT_143804a7c;
extern float DAT_145adb000;
extern float DAT_145adb004;
extern float DAT_145adb008;

void FUN_142ac4330()
{
	DAT_145adb000 = DAT_143804a7c;
	DAT_145adb004 = DAT_143804a7c;
	DAT_145adb008 = DAT_143804a7c;
}
}   // namespace f4m_142ac4330

// @f4 0x142ac4360
namespace f4m_142ac4360 {
extern unsigned char DAT_1438cd038[];
void FUN_142bef240();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac4360() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bef240);
}
}   // namespace f4m_142ac4360

// @f4 0x142ac4390
namespace f4m_142ac4390 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac4390()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac4390

// @f4 0x142ac43a0
namespace f4m_142ac43a0 {
void FUN_142bef2a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac43a0()
{
    FUN_142936bcc(FUN_142bef2a0);
}
}   // namespace f4m_142ac43a0

// @f4 0x142ac43b0
namespace f4m_142ac43b0 {
void FUN_142bef2b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac43b0()
{
    FUN_142936bcc(FUN_142bef2b0);
}
}   // namespace f4m_142ac43b0

// @f4 0x142ac43c0
namespace f4m_142ac43c0 {
void FUN_142bef2c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac43c0()
{
    FUN_142936bcc(FUN_142bef2c0);
}
}   // namespace f4m_142ac43c0

// @f4 0x142ac43d0
namespace f4m_142ac43d0 {
extern float DAT_145adb028;
extern float DAT_142c494e8;
extern float DAT_145adb034;

void FUN_142ac43d0()
{
	DAT_145adb034 = DAT_142c494e8 * DAT_145adb028;
}
}   // namespace f4m_142ac43d0

// @f4 0x142ac43f0
namespace f4m_142ac43f0 {
extern float DAT_143804b68;
extern float DAT_145adb028;

void FUN_142ac43f0()
{
    DAT_145adb028 = DAT_143804b68;
}
}   // namespace f4m_142ac43f0

// @f4 0x142ac4410
namespace f4m_142ac4410 {
extern unsigned char DAT_145adb020[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac4410()
{
	FUN_1414a5bf0(DAT_145adb020, 0);
}
}   // namespace f4m_142ac4410

// @f4 0x142ac4420
namespace f4m_142ac4420 {
extern float DAT_143804b9c;
extern float DAT_145adb03c;

float FUN_142ac4420()
{
    DAT_145adb03c = 1.0f / DAT_143804b9c;
    return 1.0f / DAT_143804b9c;
}
}   // namespace f4m_142ac4420

// @f4 0x142ac4440
namespace f4m_142ac4440 {
extern float DAT_145adb034;
extern float DAT_145adb038;

void FUN_142ac4440()
{
    DAT_145adb038 = DAT_145adb034;
}
}   // namespace f4m_142ac4440

// @f4 0x142ac4460
namespace f4m_142ac4460 {
extern float DAT_145adb028;
extern float DAT_145adb02c;

void FUN_142ac4460()
{
    DAT_145adb02c = DAT_145adb028;
}
}   // namespace f4m_142ac4460

// @f4 0x142ac4480
namespace f4m_142ac4480 {
extern float DAT_145adb028;
extern float DAT_145adb030;

void FUN_142ac4480()
{
    DAT_145adb030 = DAT_145adb028;
}
}   // namespace f4m_142ac4480

// @f4 0x142ac44a0
namespace f4m_142ac44a0 {
extern float DAT_145adb03c;
extern float DAT_145adb050;
extern float DAT_145adb054;
extern float DAT_145adb058;

void FUN_142ac44a0()
{
	DAT_145adb050 = DAT_145adb03c;
	DAT_145adb054 = DAT_145adb03c;
	DAT_145adb058 = DAT_145adb03c;
}
}   // namespace f4m_142ac44a0

// @f4 0x142ac44d0
namespace f4m_142ac44d0 {
extern float DAT_143804b9c;
extern float DAT_145adb040;
extern float DAT_145adb044;
extern float DAT_145adb048;

void FUN_142ac44d0()
{
	DAT_145adb040 = DAT_143804b9c;
	DAT_145adb044 = DAT_143804b9c;
	DAT_145adb048 = DAT_143804b9c;
}
}   // namespace f4m_142ac44d0

// @f4 0x142ac4500
namespace f4m_142ac4500 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142bef2d0();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_142ac4500()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142bef2d0);
}
}   // namespace f4m_142ac4500

// @f4 0x142ac4530
namespace f4m_142ac4530 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac4530()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac4530

// @f4 0x142ac4540
namespace f4m_142ac4540 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac4540()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac4540

// @f4 0x142ac4590
namespace f4m_142ac4590 {
void FUN_142bef330();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac4590()
{
    FUN_142936bcc(FUN_142bef330);
}
}   // namespace f4m_142ac4590

// @f4 0x142ac45a0
namespace f4m_142ac45a0 {
void FUN_142bef340();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac45a0()
{
    FUN_142936bcc(FUN_142bef340);
}
}   // namespace f4m_142ac45a0

// @f4 0x142ac45b0
namespace f4m_142ac45b0 {
void FUN_142bef350();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac45b0()
{
    FUN_142936bcc(FUN_142bef350);
}
}   // namespace f4m_142ac45b0

// @f4 0x142ac45c0
namespace f4m_142ac45c0 {
void FUN_142bef360();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac45c0()
{
    FUN_142936bcc(FUN_142bef360);
}
}   // namespace f4m_142ac45c0

// @f4 0x142ac45d0
namespace f4m_142ac45d0 {
void FUN_142bef370();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac45d0()
{
    FUN_142936bcc(FUN_142bef370);
}
}   // namespace f4m_142ac45d0

// @f4 0x142ac45e0
namespace f4m_142ac45e0 {
void FUN_142bef380();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac45e0()
{
    FUN_142936bcc(FUN_142bef380);
}
}   // namespace f4m_142ac45e0

// @f4 0x142ac45f0
namespace f4m_142ac45f0 {
extern float DAT_145adb068;
extern float DAT_142c494e8;
extern float DAT_145adb074;

void FUN_142ac45f0()
{
	DAT_145adb074 = DAT_142c494e8 * DAT_145adb068;
}
}   // namespace f4m_142ac45f0

// @f4 0x142ac4610
namespace f4m_142ac4610 {
extern float DAT_143804bb8;
extern float DAT_145adb068;

void FUN_142ac4610()
{
    DAT_145adb068 = DAT_143804bb8;
}
}   // namespace f4m_142ac4610

// @f4 0x142ac4630
namespace f4m_142ac4630 {
extern unsigned char DAT_145adb060[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac4630()
{
	FUN_1414a5bf0(DAT_145adb060, 0);
}
}   // namespace f4m_142ac4630

// @f4 0x142ac4700
namespace f4m_142ac4700 {
extern float DAT_143804bec;
extern float DAT_145adb07c;

float FUN_142ac4700()
{
    DAT_145adb07c = 1.0f / DAT_143804bec;
    return 1.0f / DAT_143804bec;
}
}   // namespace f4m_142ac4700

// @f4 0x142ac4b80
namespace f4m_142ac4b80 {
extern float DAT_145adb074;
extern float DAT_145adb078;

void FUN_142ac4b80()
{
    DAT_145adb078 = DAT_145adb074;
}
}   // namespace f4m_142ac4b80

// @f4 0x142ac4ba0
namespace f4m_142ac4ba0 {
extern float DAT_145adb074;
extern float DAT_145adb080;

void FUN_142ac4ba0()
{
    DAT_145adb080 = DAT_145adb074;
}
}   // namespace f4m_142ac4ba0

// @f4 0x142ac4ca0
namespace f4m_142ac4ca0 {
extern float DAT_145adb068;
extern float DAT_145adb06c;

void FUN_142ac4ca0()
{
    DAT_145adb06c = DAT_145adb068;
}
}   // namespace f4m_142ac4ca0

// @f4 0x142ac4cc0
namespace f4m_142ac4cc0 {
extern float DAT_145adb068;
extern float DAT_145adb070;

void FUN_142ac4cc0()
{
    DAT_145adb070 = DAT_145adb068;
}
}   // namespace f4m_142ac4cc0

// @f4 0x142ac4e60
namespace f4m_142ac4e60 {
extern float DAT_145adb07c;
extern float DAT_145adb0a0;
extern float DAT_145adb0a4;
extern float DAT_145adb0a8;

void FUN_142ac4e60()
{
	DAT_145adb0a0 = DAT_145adb07c;
	DAT_145adb0a4 = DAT_145adb07c;
	DAT_145adb0a8 = DAT_145adb07c;
}
}   // namespace f4m_142ac4e60

// @f4 0x142ac4e90
namespace f4m_142ac4e90 {
extern float DAT_143804bec;
extern float DAT_145adb090;
extern float DAT_145adb094;
extern float DAT_145adb098;

void FUN_142ac4e90()
{
	DAT_145adb090 = DAT_143804bec;
	DAT_145adb094 = DAT_143804bec;
	DAT_145adb098 = DAT_143804bec;
}
}   // namespace f4m_142ac4e90

// @f4 0x142ac4ec0
namespace f4m_142ac4ec0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142bef810();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_142ac4ec0()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142bef810);
}
}   // namespace f4m_142ac4ec0

// @f4 0x142ac4ef0
namespace f4m_142ac4ef0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac4ef0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac4ef0

// @f4 0x142ac4f00
namespace f4m_142ac4f00 {
void FUN_142bef870();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac4f00()
{
    FUN_142936bcc(FUN_142bef870);
}
}   // namespace f4m_142ac4f00

// @f4 0x142ac4f10
namespace f4m_142ac4f10 {
void FUN_142bef880();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac4f10()
{
    FUN_142936bcc(FUN_142bef880);
}
}   // namespace f4m_142ac4f10

// @f4 0x142ac4f20
namespace f4m_142ac4f20 {
void FUN_142bef890();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac4f20()
{
    FUN_142936bcc(FUN_142bef890);
}
}   // namespace f4m_142ac4f20

// @f4 0x142ac4f30
namespace f4m_142ac4f30 {
void FUN_142bef8a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac4f30()
{
    FUN_142936bcc(FUN_142bef8a0);
}
}   // namespace f4m_142ac4f30

// @f4 0x142ac4f40
namespace f4m_142ac4f40 {
void FUN_142bef8b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac4f40()
{
    FUN_142936bcc(FUN_142bef8b0);
}
}   // namespace f4m_142ac4f40

// @f4 0x142ac4f50
namespace f4m_142ac4f50 {
void FUN_142bef8c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac4f50()
{
    FUN_142936bcc(FUN_142bef8c0);
}
}   // namespace f4m_142ac4f50

// @f4 0x142ac4f60
namespace f4m_142ac4f60 {
extern float DAT_145adb0b8;
extern float DAT_142c494e8;
extern float DAT_145adb0b4;

void FUN_142ac4f60()
{
	DAT_145adb0b4 = DAT_142c494e8 * DAT_145adb0b8;
}
}   // namespace f4m_142ac4f60

// @f4 0x142ac4f80
namespace f4m_142ac4f80 {
extern float DAT_145adb0b8;
extern float DAT_142c54434;
extern float DAT_145adb0e0;

void FUN_142ac4f80()
{
	DAT_145adb0e0 = DAT_142c54434 * DAT_145adb0b8;
}
}   // namespace f4m_142ac4f80

// @f4 0x142ac4fa0
namespace f4m_142ac4fa0 {
extern float DAT_1438050b4;
extern float DAT_145adb0b8;

void FUN_142ac4fa0()
{
    DAT_145adb0b8 = DAT_1438050b4;
}
}   // namespace f4m_142ac4fa0

// @f4 0x142ac4fc0
namespace f4m_142ac4fc0 {
extern float DAT_145adb0b8;
extern float DAT_142c66a6c;
extern float DAT_145adb0d8;

void FUN_142ac4fc0()
{
	DAT_145adb0d8 = DAT_142c66a6c * DAT_145adb0b8;
}
}   // namespace f4m_142ac4fc0

// @f4 0x142ac4fe0
namespace f4m_142ac4fe0 {
extern float DAT_145adb0b8;
extern float DAT_142c4cd98;
extern float DAT_145adb0dc;

void FUN_142ac4fe0()
{
	DAT_145adb0dc = DAT_142c4cd98 * DAT_145adb0b8;
}
}   // namespace f4m_142ac4fe0

// src/f4staging/f4blk_142aa0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x142aa7020
namespace f4m_142aa7020 {
void FUN_142bded20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7020()
{
    FUN_142936bcc(FUN_142bded20);
}
}   // namespace f4m_142aa7020

// @f4 0x142aa7030
namespace f4m_142aa7030 {
void FUN_142bded30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7030()
{
    FUN_142936bcc(FUN_142bded30);
}
}   // namespace f4m_142aa7030

// @f4 0x142aa7040
namespace f4m_142aa7040 {
void FUN_142bded40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7040()
{
    FUN_142936bcc(FUN_142bded40);
}
}   // namespace f4m_142aa7040

// @f4 0x142aa7050
namespace f4m_142aa7050 {
void FUN_142bded50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7050()
{
    FUN_142936bcc(FUN_142bded50);
}
}   // namespace f4m_142aa7050

// @f4 0x142aa7060
namespace f4m_142aa7060 {
void FUN_142bded60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7060()
{
    FUN_142936bcc(FUN_142bded60);
}
}   // namespace f4m_142aa7060

// @f4 0x142aa7070
namespace f4m_142aa7070 {
void FUN_142bded70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7070()
{
    FUN_142936bcc(FUN_142bded70);
}
}   // namespace f4m_142aa7070

// @f4 0x142aa7080
namespace f4m_142aa7080 {
extern float DAT_145ac7138;
extern float DAT_142c494e8;
extern float DAT_145ac7144;

void FUN_142aa7080()
{
	DAT_145ac7144 = DAT_142c494e8 * DAT_145ac7138;
}
}   // namespace f4m_142aa7080

// @f4 0x142aa70a0
namespace f4m_142aa70a0 {
extern float DAT_143794660;
extern float DAT_145ac7138;

void FUN_142aa70a0()
{
    DAT_145ac7138 = DAT_143794660;
}
}   // namespace f4m_142aa70a0

// @f4 0x142aa70c0
namespace f4m_142aa70c0 {
extern unsigned char DAT_145ac7130[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa70c0()
{
	FUN_1414a5bf0(DAT_145ac7130, 0);
}
}   // namespace f4m_142aa70c0

// @f4 0x142aa70d0
namespace f4m_142aa70d0 {
extern float DAT_143794694;
extern float DAT_145ac714c;

float FUN_142aa70d0()
{
    DAT_145ac714c = 1.0f / DAT_143794694;
    return 1.0f / DAT_143794694;
}
}   // namespace f4m_142aa70d0

// @f4 0x142aa70f0
namespace f4m_142aa70f0 {
extern float DAT_145ac7144;
extern float DAT_145ac7148;

void FUN_142aa70f0()
{
    DAT_145ac7148 = DAT_145ac7144;
}
}   // namespace f4m_142aa70f0

// @f4 0x142aa7110
namespace f4m_142aa7110 {
extern float DAT_145ac7144;
extern float DAT_145ac7150;

void FUN_142aa7110()
{
    DAT_145ac7150 = DAT_145ac7144;
}
}   // namespace f4m_142aa7110

// @f4 0x142aa7130
namespace f4m_142aa7130 {
extern float DAT_145ac7138;
extern float DAT_145ac713c;

void FUN_142aa7130()
{
    DAT_145ac713c = DAT_145ac7138;
}
}   // namespace f4m_142aa7130

// @f4 0x142aa7150
namespace f4m_142aa7150 {
extern float DAT_145ac7138;
extern float DAT_145ac7140;

void FUN_142aa7150()
{
    DAT_145ac7140 = DAT_145ac7138;
}
}   // namespace f4m_142aa7150

// @f4 0x142aa7170
namespace f4m_142aa7170 {
extern float DAT_145ac714c;
extern float DAT_145ac7170;
extern float DAT_145ac7174;
extern float DAT_145ac7178;

void FUN_142aa7170()
{
	DAT_145ac7170 = DAT_145ac714c;
	DAT_145ac7174 = DAT_145ac714c;
	DAT_145ac7178 = DAT_145ac714c;
}
}   // namespace f4m_142aa7170

// @f4 0x142aa71a0
namespace f4m_142aa71a0 {
extern float DAT_143794694;
extern float DAT_145ac7160;
extern float DAT_145ac7164;
extern float DAT_145ac7168;

void FUN_142aa71a0()
{
	DAT_145ac7160 = DAT_143794694;
	DAT_145ac7164 = DAT_143794694;
	DAT_145ac7168 = DAT_143794694;
}
}   // namespace f4m_142aa71a0

// @f4 0x142aa71d0
namespace f4m_142aa71d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bded80();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa71d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bded80);
}
}   // namespace f4m_142aa71d0

// @f4 0x142aa7200
namespace f4m_142aa7200 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa7200()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa7200

// @f4 0x142aa7210
namespace f4m_142aa7210 {
union TransformPair
{
    uint64_t packed;
    float components[2];
};

struct TransformRow
{
    TransformPair xy;
    TransformPair zTranslation;
};

struct Transform
{
    TransformRow xRow;
    TransformRow yRow;
    TransformRow zRow;
};

extern Transform DAT_1458d0810;

void FUN_142aa7210()
{
    Transform& transform = DAT_1458d0810;
    transform.xRow.xy.packed = 0;
    transform.yRow.xy.packed = 0;
    transform.zRow.zTranslation.packed = 0;
    transform.xRow.xy.components[0] = 1.0f;
    transform.yRow.xy.components[1] = 1.0f;
    transform.zRow.zTranslation.components[0] = 1.0f;
    transform.xRow.zTranslation.packed = 0;
    transform.yRow.zTranslation.packed = 0;
    transform.zRow.xy.packed = 0;
}
}   // namespace f4m_142aa7210

// @f4 0x142aa7260
namespace f4m_142aa7260 {
void FUN_142bdede0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7260()
{
    FUN_142936bcc(FUN_142bdede0);
}
}   // namespace f4m_142aa7260

// @f4 0x142aa7270
namespace f4m_142aa7270 {
void FUN_142bdedf0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7270()
{
    FUN_142936bcc(FUN_142bdedf0);
}
}   // namespace f4m_142aa7270

// @f4 0x142aa7280
namespace f4m_142aa7280 {
void FUN_142bdee00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7280()
{
    FUN_142936bcc(FUN_142bdee00);
}
}   // namespace f4m_142aa7280

// @f4 0x142aa7290
namespace f4m_142aa7290 {
void FUN_142bdee10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7290()
{
    FUN_142936bcc(FUN_142bdee10);
}
}   // namespace f4m_142aa7290

// @f4 0x142aa72a0
namespace f4m_142aa72a0 {
void FUN_142bdee20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa72a0()
{
    FUN_142936bcc(FUN_142bdee20);
}
}   // namespace f4m_142aa72a0

// @f4 0x142aa72b0
namespace f4m_142aa72b0 {
extern float DAT_145ac7188;
extern float DAT_142c494e8;
extern float DAT_145ac7194;

void FUN_142aa72b0()
{
	DAT_145ac7194 = DAT_142c494e8 * DAT_145ac7188;
}
}   // namespace f4m_142aa72b0

// @f4 0x142aa72d0
namespace f4m_142aa72d0 {
extern float DAT_1437946b8;
extern float DAT_145ac7188;

void FUN_142aa72d0()
{
    DAT_145ac7188 = DAT_1437946b8;
}
}   // namespace f4m_142aa72d0

// @f4 0x142aa72f0
namespace f4m_142aa72f0 {
extern unsigned char DAT_145ac7180[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa72f0()
{
	FUN_1414a5bf0(DAT_145ac7180, 0);
}
}   // namespace f4m_142aa72f0

// @f4 0x142aa7300
namespace f4m_142aa7300 {
extern float DAT_1437946ec;
extern float DAT_145ac719c;

float FUN_142aa7300()
{
    DAT_145ac719c = 1.0f / DAT_1437946ec;
    return 1.0f / DAT_1437946ec;
}
}   // namespace f4m_142aa7300

// @f4 0x142aa7320
namespace f4m_142aa7320 {
extern float DAT_145ac7194;
extern float DAT_145ac7198;

void FUN_142aa7320()
{
    DAT_145ac7198 = DAT_145ac7194;
}
}   // namespace f4m_142aa7320

// @f4 0x142aa7340
namespace f4m_142aa7340 {
extern float DAT_145ac7194;
extern float DAT_145ac71a0;

void FUN_142aa7340()
{
    DAT_145ac71a0 = DAT_145ac7194;
}
}   // namespace f4m_142aa7340

// @f4 0x142aa7360
namespace f4m_142aa7360 {
extern float DAT_145ac7188;
extern float DAT_145ac718c;

void FUN_142aa7360()
{
    DAT_145ac718c = DAT_145ac7188;
}
}   // namespace f4m_142aa7360

// @f4 0x142aa7380
namespace f4m_142aa7380 {
extern float DAT_145ac7188;
extern float DAT_145ac7190;

void FUN_142aa7380()
{
    DAT_145ac7190 = DAT_145ac7188;
}
}   // namespace f4m_142aa7380

// @f4 0x142aa73a0
namespace f4m_142aa73a0 {
extern float DAT_145ac719c;
extern float DAT_145ac71c0;
extern float DAT_145ac71c4;
extern float DAT_145ac71c8;

void FUN_142aa73a0()
{
	DAT_145ac71c0 = DAT_145ac719c;
	DAT_145ac71c4 = DAT_145ac719c;
	DAT_145ac71c8 = DAT_145ac719c;
}
}   // namespace f4m_142aa73a0

// @f4 0x142aa73d0
namespace f4m_142aa73d0 {
extern float DAT_1437946ec;
extern float DAT_145ac71b0;
extern float DAT_145ac71b4;
extern float DAT_145ac71b8;

void FUN_142aa73d0()
{
	DAT_145ac71b0 = DAT_1437946ec;
	DAT_145ac71b4 = DAT_1437946ec;
	DAT_145ac71b8 = DAT_1437946ec;
}
}   // namespace f4m_142aa73d0

// @f4 0x142aa7400
namespace f4m_142aa7400 {
struct RegistrySlot
{
    void* entry;
    uint64_t state;
};

extern RegistrySlot DAT_1438cd038[];
void FUN_142bdf020();
void FUN_142936bcc(void (*cleanup)());

void FUN_142aa7400()
{
    int32_t remaining = 0x1fffff;
    RegistrySlot* slot = DAT_1438cd038;
    do
    {
        --remaining;
        slot->entry = 0;
        ++slot;
    } while (remaining >= 0);

    FUN_142936bcc(FUN_142bdf020);
}
}   // namespace f4m_142aa7400

// @f4 0x142aa7430
namespace f4m_142aa7430 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa7430()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa7430

// @f4 0x142aa7440
namespace f4m_142aa7440 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa7440()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aa7440

// @f4 0x142aa7490
namespace f4m_142aa7490 {
void FUN_142bdf080();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7490()
{
    FUN_142936bcc(FUN_142bdf080);
}
}   // namespace f4m_142aa7490

// @f4 0x142aa74a0
namespace f4m_142aa74a0 {
void FUN_142bdf090();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa74a0()
{
    FUN_142936bcc(FUN_142bdf090);
}
}   // namespace f4m_142aa74a0

// @f4 0x142aa74b0
namespace f4m_142aa74b0 {
void FUN_142bdf0a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa74b0()
{
    FUN_142936bcc(FUN_142bdf0a0);
}
}   // namespace f4m_142aa74b0

// @f4 0x142aa74c0
namespace f4m_142aa74c0 {
void FUN_142bdf0b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa74c0()
{
    FUN_142936bcc(FUN_142bdf0b0);
}
}   // namespace f4m_142aa74c0

// @f4 0x142aa74d0
namespace f4m_142aa74d0 {
void FUN_142bdf0c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa74d0()
{
    FUN_142936bcc(FUN_142bdf0c0);
}
}   // namespace f4m_142aa74d0

// @f4 0x142aa74e0
namespace f4m_142aa74e0 {
void FUN_142bdf0d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa74e0()
{
    FUN_142936bcc(FUN_142bdf0d0);
}
}   // namespace f4m_142aa74e0

// @f4 0x142aa74f0
namespace f4m_142aa74f0 {
void FUN_142bdf0e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa74f0()
{
    FUN_142936bcc(FUN_142bdf0e0);
}
}   // namespace f4m_142aa74f0

// @f4 0x142aa7500
namespace f4m_142aa7500 {
void FUN_142bdf0f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7500()
{
    FUN_142936bcc(FUN_142bdf0f0);
}
}   // namespace f4m_142aa7500

// @f4 0x142aa7510
namespace f4m_142aa7510 {
extern float DAT_145ac72a4;
extern float DAT_142c494e8;
extern float DAT_145ac72a0;

void FUN_142aa7510()
{
	DAT_145ac72a0 = DAT_142c494e8 * DAT_145ac72a4;
}
}   // namespace f4m_142aa7510

// @f4 0x142aa7530
namespace f4m_142aa7530 {
extern float DAT_143794898;
extern float DAT_145ac72a4;

void FUN_142aa7530()
{
    DAT_145ac72a4 = DAT_143794898;
}
}   // namespace f4m_142aa7530

// @f4 0x142aa7550
namespace f4m_142aa7550 {
extern unsigned char DAT_145ac72b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa7550()
{
	FUN_1414a5bf0(DAT_145ac72b0, 0);
}
}   // namespace f4m_142aa7550

// @f4 0x142aa7560
namespace f4m_142aa7560 {
extern int DAT_145ac72cc;

void FUN_142aa7560()
{
    DAT_145ac72cc = 0;
}
}   // namespace f4m_142aa7560

// @f4 0x142aa7570
namespace f4m_142aa7570 {
extern float DAT_1437948cc;
extern float DAT_145ac72c0;

float FUN_142aa7570()
{
    DAT_145ac72c0 = 1.0f / DAT_1437948cc;
    return 1.0f / DAT_1437948cc;
}
}   // namespace f4m_142aa7570

// @f4 0x142aa7590
namespace f4m_142aa7590 {
extern float DAT_145ac72a0;
extern float DAT_145ac72bc;

void FUN_142aa7590()
{
    DAT_145ac72bc = DAT_145ac72a0;
}
}   // namespace f4m_142aa7590

// @f4 0x142aa75b0
namespace f4m_142aa75b0 {
extern float DAT_145ac72a0;
extern float DAT_145ac72a8;

void FUN_142aa75b0()
{
    DAT_145ac72a8 = DAT_145ac72a0;
}
}   // namespace f4m_142aa75b0

// @f4 0x142aa75d0
namespace f4m_142aa75d0 {
extern float DAT_145ac72a4;
extern float DAT_145ac72ac;

void FUN_142aa75d0()
{
    DAT_145ac72ac = DAT_145ac72a4;
}
}   // namespace f4m_142aa75d0

// @f4 0x142aa75f0
namespace f4m_142aa75f0 {
extern float DAT_145ac72a4;
extern float DAT_145ac72b8;

void FUN_142aa75f0()
{
    DAT_145ac72b8 = DAT_145ac72a4;
}
}   // namespace f4m_142aa75f0

// @f4 0x142aa7610
namespace f4m_142aa7610 {
extern float DAT_145ac72c0;
extern float DAT_145ac72e0;
extern float DAT_145ac72e4;
extern float DAT_145ac72e8;

void FUN_142aa7610()
{
	DAT_145ac72e0 = DAT_145ac72c0;
	DAT_145ac72e4 = DAT_145ac72c0;
	DAT_145ac72e8 = DAT_145ac72c0;
}
}   // namespace f4m_142aa7610

// @f4 0x142aa7640
namespace f4m_142aa7640 {
extern float DAT_1437948cc;
extern NiPoint3 DAT_145ac72d0;

// Dynamic initializer: sets every component of the vector to the shared value.
void FUN_142aa7640()
{
    float value = DAT_1437948cc;
    DAT_145ac72d0.x = value;
    DAT_145ac72d0.y = value;
    DAT_145ac72d0.z = value;
}
}   // namespace f4m_142aa7640

// @f4 0x142aa7670
namespace f4m_142aa7670 {
void FUN_142bdf100();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7670()
{
    FUN_142936bcc(FUN_142bdf100);
}
}   // namespace f4m_142aa7670

// @f4 0x142aa7680
namespace f4m_142aa7680 {
void FUN_142bdf110();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7680()
{
    FUN_142936bcc(FUN_142bdf110);
}
}   // namespace f4m_142aa7680

// @f4 0x142aa7690
namespace f4m_142aa7690 {
void FUN_142bdf120();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7690()
{
    FUN_142936bcc(FUN_142bdf120);
}
}   // namespace f4m_142aa7690

// @f4 0x142aa76a0
namespace f4m_142aa76a0 {
extern unsigned char DAT_145ac72f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa76a0()
{
	FUN_1414a5bf0(DAT_145ac72f0, 0);
}
}   // namespace f4m_142aa76a0

// @f4 0x142aa76b0
namespace f4m_142aa76b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdf130();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa76b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdf130);
}
}   // namespace f4m_142aa76b0

// @f4 0x142aa76e0
namespace f4m_142aa76e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa76e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa76e0

// @f4 0x142aa76f0
namespace f4m_142aa76f0 {
void FUN_142bdf190();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa76f0()
{
    FUN_142936bcc(FUN_142bdf190);
}
}   // namespace f4m_142aa76f0

// @f4 0x142aa7700
namespace f4m_142aa7700 {
void FUN_142bdf1a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7700()
{
    FUN_142936bcc(FUN_142bdf1a0);
}
}   // namespace f4m_142aa7700

// @f4 0x142aa7710
namespace f4m_142aa7710 {
void FUN_142bdf1b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7710()
{
    FUN_142936bcc(FUN_142bdf1b0);
}
}   // namespace f4m_142aa7710

// @f4 0x142aa7720
namespace f4m_142aa7720 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bdf1c0();

void FUN_142aa7720()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bdf1c0);
}
}   // namespace f4m_142aa7720

// @f4 0x142aa7740
namespace f4m_142aa7740 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bdf1d0();

void FUN_142aa7740()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bdf1d0);
}
}   // namespace f4m_142aa7740

// @f4 0x142aa7760
namespace f4m_142aa7760 {
extern float DAT_145ac7308;
extern float DAT_142c494e8;
extern float DAT_145ac7314;

void FUN_142aa7760()
{
	DAT_145ac7314 = DAT_142c494e8 * DAT_145ac7308;
}
}   // namespace f4m_142aa7760

// @f4 0x142aa7780
namespace f4m_142aa7780 {
extern float DAT_143794aa8;
extern float DAT_145ac7308;

void FUN_142aa7780()
{
    DAT_145ac7308 = DAT_143794aa8;
}
}   // namespace f4m_142aa7780

// @f4 0x142aa77a0
namespace f4m_142aa77a0 {
extern unsigned char DAT_145ac7300[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa77a0()
{
	FUN_1414a5bf0(DAT_145ac7300, 0);
}
}   // namespace f4m_142aa77a0

// @f4 0x142aa77b0
namespace f4m_142aa77b0 {
extern float DAT_143794adc;
extern float DAT_145ac731c;

float FUN_142aa77b0()
{
    DAT_145ac731c = 1.0f / DAT_143794adc;
    return 1.0f / DAT_143794adc;
}
}   // namespace f4m_142aa77b0

// @f4 0x142aa77d0
namespace f4m_142aa77d0 {
extern float DAT_145ac7314;
extern float DAT_145ac7318;

void FUN_142aa77d0()
{
    DAT_145ac7318 = DAT_145ac7314;
}
}   // namespace f4m_142aa77d0

// @f4 0x142aa77f0
namespace f4m_142aa77f0 {
extern float DAT_145ac7308;
extern float DAT_145ac730c;

void FUN_142aa77f0()
{
    DAT_145ac730c = DAT_145ac7308;
}
}   // namespace f4m_142aa77f0

// @f4 0x142aa7810
namespace f4m_142aa7810 {
extern float DAT_145ac7308;
extern float DAT_145ac7310;

void FUN_142aa7810()
{
    DAT_145ac7310 = DAT_145ac7308;
}
}   // namespace f4m_142aa7810

// @f4 0x142aa7830
namespace f4m_142aa7830 {
extern float DAT_145ac731c;
extern float DAT_145ac7330;
extern float DAT_145ac7334;
extern float DAT_145ac7338;

void FUN_142aa7830()
{
	DAT_145ac7330 = DAT_145ac731c;
	DAT_145ac7334 = DAT_145ac731c;
	DAT_145ac7338 = DAT_145ac731c;
}
}   // namespace f4m_142aa7830

// @f4 0x142aa7860
namespace f4m_142aa7860 {
extern float DAT_143794adc;
extern float DAT_145ac7320;
extern float DAT_145ac7324;
extern float DAT_145ac7328;

void FUN_142aa7860()
{
	DAT_145ac7320 = DAT_143794adc;
	DAT_145ac7324 = DAT_143794adc;
	DAT_145ac7328 = DAT_143794adc;
}
}   // namespace f4m_142aa7860

// @f4 0x142aa7890
namespace f4m_142aa7890 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdf1e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa7890() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdf1e0);
}
}   // namespace f4m_142aa7890

// @f4 0x142aa78c0
namespace f4m_142aa78c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa78c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa78c0

// @f4 0x142aa78d0
namespace f4m_142aa78d0 {
void FUN_142bdf240();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa78d0()
{
    FUN_142936bcc(FUN_142bdf240);
}
}   // namespace f4m_142aa78d0

// @f4 0x142aa78e0
namespace f4m_142aa78e0 {
void FUN_142bdf250();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa78e0()
{
    FUN_142936bcc(FUN_142bdf250);
}
}   // namespace f4m_142aa78e0

// @f4 0x142aa78f0
namespace f4m_142aa78f0 {
extern unsigned char DAT_145ac7340[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa78f0()
{
	FUN_1414a5bf0(DAT_145ac7340, 0);
}
}   // namespace f4m_142aa78f0

// @f4 0x142aa7900
namespace f4m_142aa7900 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdf260();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa7900() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdf260);
}
}   // namespace f4m_142aa7900

// @f4 0x142aa7930
namespace f4m_142aa7930 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa7930()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa7930

// @f4 0x142aa7940
namespace f4m_142aa7940 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa7940()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aa7940

// @f4 0x142aa7990
namespace f4m_142aa7990 {
void FUN_142bdf2c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7990()
{
    FUN_142936bcc(FUN_142bdf2c0);
}
}   // namespace f4m_142aa7990

// @f4 0x142aa79a0
namespace f4m_142aa79a0 {
void FUN_142bdf2d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa79a0()
{
    FUN_142936bcc(FUN_142bdf2d0);
}
}   // namespace f4m_142aa79a0

// @f4 0x142aa79b0
namespace f4m_142aa79b0 {
void FUN_142bdf2e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa79b0()
{
    FUN_142936bcc(FUN_142bdf2e0);
}
}   // namespace f4m_142aa79b0

// @f4 0x142aa79c0
namespace f4m_142aa79c0 {
void FUN_142bdf2f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa79c0()
{
    FUN_142936bcc(FUN_142bdf2f0);
}
}   // namespace f4m_142aa79c0

// @f4 0x142aa79d0
namespace f4m_142aa79d0 {
void FUN_142bdf300();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa79d0()
{
    FUN_142936bcc(FUN_142bdf300);
}
}   // namespace f4m_142aa79d0

// @f4 0x142aa79e0
namespace f4m_142aa79e0 {
void FUN_142bdf310();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa79e0()
{
    FUN_142936bcc(FUN_142bdf310);
}
}   // namespace f4m_142aa79e0

// @f4 0x142aa79f0
namespace f4m_142aa79f0 {
extern float DAT_145ac7354;
extern float DAT_142c494e8;
extern float DAT_145ac7350;

void FUN_142aa79f0()
{
	DAT_145ac7350 = DAT_142c494e8 * DAT_145ac7354;
}
}   // namespace f4m_142aa79f0

// @f4 0x142aa7a10
namespace f4m_142aa7a10 {
extern float DAT_143794af8;
extern float DAT_145ac7354;

void FUN_142aa7a10()
{
    DAT_145ac7354 = DAT_143794af8;
}
}   // namespace f4m_142aa7a10

// @f4 0x142aa7a30
namespace f4m_142aa7a30 {
extern unsigned char DAT_145ac7360[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa7a30()
{
	FUN_1414a5bf0(DAT_145ac7360, 0);
}
}   // namespace f4m_142aa7a30

// @f4 0x142aa7a40
namespace f4m_142aa7a40 {
extern float DAT_143794b2c;
extern float DAT_145ac7370;

float FUN_142aa7a40()
{
    DAT_145ac7370 = 1.0f / DAT_143794b2c;
    return 1.0f / DAT_143794b2c;
}
}   // namespace f4m_142aa7a40

// @f4 0x142aa7a60
namespace f4m_142aa7a60 {
extern float DAT_145ac7350;
extern float DAT_145ac736c;

void FUN_142aa7a60()
{
    DAT_145ac736c = DAT_145ac7350;
}
}   // namespace f4m_142aa7a60

// @f4 0x142aa7a80
namespace f4m_142aa7a80 {
extern float DAT_145ac7350;
extern float DAT_145ac7358;

void FUN_142aa7a80()
{
    DAT_145ac7358 = DAT_145ac7350;
}
}   // namespace f4m_142aa7a80

// @f4 0x142aa7aa0
namespace f4m_142aa7aa0 {
extern float DAT_145ac7354;
extern float DAT_145ac735c;

void FUN_142aa7aa0()
{
    DAT_145ac735c = DAT_145ac7354;
}
}   // namespace f4m_142aa7aa0

// @f4 0x142aa7ac0
namespace f4m_142aa7ac0 {
extern float DAT_145ac7354;
extern float DAT_145ac7368;

void FUN_142aa7ac0()
{
    DAT_145ac7368 = DAT_145ac7354;
}
}   // namespace f4m_142aa7ac0

// @f4 0x142aa7ae0
namespace f4m_142aa7ae0 {
class BSFixedString;

extern BSFixedString DAT_145ac7380;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdf320();

// src: The initializer's string literal supplies the name.
void InitializeAttackReleaseFixedString()
{
    FUN_141b41d40(&DAT_145ac7380, "attackRelease");
    FUN_142936bcc(FUN_142bdf320);
}
}   // namespace f4m_142aa7ae0

// @f4 0x142aa7b10
namespace f4m_142aa7b10 {
class BSFixedString;

extern BSFixedString DAT_145ac7388;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdf330();

// src: The initializer's string literal supplies the name.
void InitializeAttackStartAutoFixedString()
{
    FUN_141b41d40(&DAT_145ac7388, "attackStartAuto");
    FUN_142936bcc(FUN_142bdf330);
}
}   // namespace f4m_142aa7b10

// @f4 0x142aa7b40
namespace f4m_142aa7b40 {
class BSFixedString;

extern BSFixedString DAT_145ac7390;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdf340();

// src: The initializer's string literal supplies the name.
void InitializeAttackStartAutoOverFixedString()
{
    FUN_141b41d40(&DAT_145ac7390, "attackStartAutoOver");
    FUN_142936bcc(FUN_142bdf340);
}
}   // namespace f4m_142aa7b40

// @f4 0x142aa7b70
namespace f4m_142aa7b70 {
class BSFixedString;

extern BSFixedString DAT_145ac73a8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdf350();

// src: The initializer's string literal supplies the name.
void InitializeBowAttackStartFixedString()
{
    FUN_141b41d40(&DAT_145ac73a8, "bowAttackStart");
    FUN_142936bcc(FUN_142bdf350);
}
}   // namespace f4m_142aa7b70

// @f4 0x142aa7ba0
namespace f4m_142aa7ba0 {
class BSFixedString;

extern BSFixedString DAT_145ac73b0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdf360();

// src: The initializer's string literal supplies the name.
void InitializeReloadStartFixedString()
{
    FUN_141b41d40(&DAT_145ac73b0, "reloadStart");
    FUN_142936bcc(FUN_142bdf360);
}
}   // namespace f4m_142aa7ba0

// @f4 0x142aa7bd0
namespace f4m_142aa7bd0 {
class BSFixedString;

extern BSFixedString DAT_145ac7398;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdf370();

// src: The initializer's string literal supplies the name.
void InitializeBlockStartFixedString()
{
    FUN_141b41d40(&DAT_145ac7398, "blockStart");
    FUN_142936bcc(FUN_142bdf370);
}
}   // namespace f4m_142aa7bd0

// @f4 0x142aa7c00
namespace f4m_142aa7c00 {
class BSFixedString;

extern BSFixedString DAT_145ac73a0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdf380();

// src: The initializer's string literal supplies the name.
void InitializeBlockStopFixedString()
{
    FUN_141b41d40(&DAT_145ac73a0, "blockStop");
    FUN_142936bcc(FUN_142bdf380);
}
}   // namespace f4m_142aa7c00

// @f4 0x142aa7c30
namespace f4m_142aa7c30 {
class BSFixedString;

extern BSFixedString DAT_145ac7378;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bdf390();

// src: The initializer's string literal supplies the name.
void InitializePaKillingBlowFixedString()
{
    FUN_141b41d40(&DAT_145ac7378, "pa_KillingBlow");
    FUN_142936bcc(FUN_142bdf390);
}
}   // namespace f4m_142aa7c30

// @f4 0x142aa7c60
namespace f4m_142aa7c60 {
extern float DAT_145ac7370;
extern float DAT_145ac73d0;
extern float DAT_145ac73d4;
extern float DAT_145ac73d8;

void FUN_142aa7c60()
{
	DAT_145ac73d0 = DAT_145ac7370;
	DAT_145ac73d4 = DAT_145ac7370;
	DAT_145ac73d8 = DAT_145ac7370;
}
}   // namespace f4m_142aa7c60

// @f4 0x142aa7c90
namespace f4m_142aa7c90 {
extern float DAT_143794b2c;
extern float DAT_145ac73c0;
extern float DAT_145ac73c4;
extern float DAT_145ac73c8;

void FUN_142aa7c90()
{
	DAT_145ac73c0 = DAT_143794b2c;
	DAT_145ac73c4 = DAT_143794b2c;
	DAT_145ac73c8 = DAT_143794b2c;
}
}   // namespace f4m_142aa7c90

// @f4 0x142aa7cc0
namespace f4m_142aa7cc0 {
void FUN_142bdf3a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7cc0()
{
    FUN_142936bcc(FUN_142bdf3a0);
}
}   // namespace f4m_142aa7cc0

// @f4 0x142aa7cd0
namespace f4m_142aa7cd0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdf3b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa7cd0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdf3b0);
}
}   // namespace f4m_142aa7cd0

// @f4 0x142aa7d00
namespace f4m_142aa7d00 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa7d00()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa7d00

// @f4 0x142aa7d10
namespace f4m_142aa7d10 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa7d10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aa7d10

// @f4 0x142aa7d60
namespace f4m_142aa7d60 {
void FUN_142bdf410();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7d60()
{
    FUN_142936bcc(FUN_142bdf410);
}
}   // namespace f4m_142aa7d60

// @f4 0x142aa7d70
namespace f4m_142aa7d70 {
void FUN_142bdf420();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7d70()
{
    FUN_142936bcc(FUN_142bdf420);
}
}   // namespace f4m_142aa7d70

// @f4 0x142aa7d80
namespace f4m_142aa7d80 {
void FUN_142bdf430();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7d80()
{
    FUN_142936bcc(FUN_142bdf430);
}
}   // namespace f4m_142aa7d80

// @f4 0x142aa7d90
namespace f4m_142aa7d90 {
void FUN_142bdf440();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7d90()
{
    FUN_142936bcc(FUN_142bdf440);
}
}   // namespace f4m_142aa7d90

// @f4 0x142aa7da0
namespace f4m_142aa7da0 {
void FUN_142bdf450();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7da0()
{
    FUN_142936bcc(FUN_142bdf450);
}
}   // namespace f4m_142aa7da0

// @f4 0x142aa7db0
namespace f4m_142aa7db0 {
void FUN_142bdf460();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7db0()
{
    FUN_142936bcc(FUN_142bdf460);
}
}   // namespace f4m_142aa7db0

// @f4 0x142aa7dc0
namespace f4m_142aa7dc0 {
extern float DAT_145ac73f4;
extern float DAT_142c494e8;
extern float DAT_145ac73f0;

void FUN_142aa7dc0()
{
	DAT_145ac73f0 = DAT_142c494e8 * DAT_145ac73f4;
}
}   // namespace f4m_142aa7dc0

// @f4 0x142aa7de0
namespace f4m_142aa7de0 {
extern float DAT_143794ba4;
extern float DAT_145ac73f4;

void FUN_142aa7de0()
{
    DAT_145ac73f4 = DAT_143794ba4;
}
}   // namespace f4m_142aa7de0

// @f4 0x142aa7e00
namespace f4m_142aa7e00 {
extern unsigned char DAT_145ac7400[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa7e00()
{
	FUN_1414a5bf0(DAT_145ac7400, 0);
}
}   // namespace f4m_142aa7e00

// @f4 0x142aa7e10
namespace f4m_142aa7e10 {
extern float DAT_143794bd8;
extern float DAT_145ac7410;

float FUN_142aa7e10()
{
    DAT_145ac7410 = 1.0f / DAT_143794bd8;
    return 1.0f / DAT_143794bd8;
}
}   // namespace f4m_142aa7e10

// @f4 0x142aa7e30
namespace f4m_142aa7e30 {
extern float DAT_145ac73f0;
extern float DAT_145ac740c;

void FUN_142aa7e30()
{
    DAT_145ac740c = DAT_145ac73f0;
}
}   // namespace f4m_142aa7e30

// @f4 0x142aa7e50
namespace f4m_142aa7e50 {
extern float DAT_145ac73f0;
extern float DAT_145ac73f8;

void FUN_142aa7e50()
{
    DAT_145ac73f8 = DAT_145ac73f0;
}
}   // namespace f4m_142aa7e50

// @f4 0x142aa7e70
namespace f4m_142aa7e70 {
extern float DAT_145ac73f4;
extern float DAT_145ac73fc;

void FUN_142aa7e70()
{
    DAT_145ac73fc = DAT_145ac73f4;
}
}   // namespace f4m_142aa7e70

// @f4 0x142aa7e90
namespace f4m_142aa7e90 {
extern float DAT_145ac73f4;
extern float DAT_145ac7408;

void FUN_142aa7e90()
{
    DAT_145ac7408 = DAT_145ac73f4;
}
}   // namespace f4m_142aa7e90

// @f4 0x142aa7eb0
namespace f4m_142aa7eb0 {
extern float DAT_145ac7410;
extern float DAT_145ac7430;
extern float DAT_145ac7434;
extern float DAT_145ac7438;

void FUN_142aa7eb0()
{
	DAT_145ac7430 = DAT_145ac7410;
	DAT_145ac7434 = DAT_145ac7410;
	DAT_145ac7438 = DAT_145ac7410;
}
}   // namespace f4m_142aa7eb0

// @f4 0x142aa7ee0
namespace f4m_142aa7ee0 {
extern float DAT_143794bd8;
extern float DAT_145ac7420;
extern float DAT_145ac7424;
extern float DAT_145ac7428;

void FUN_142aa7ee0()
{
	DAT_145ac7420 = DAT_143794bd8;
	DAT_145ac7424 = DAT_143794bd8;
	DAT_145ac7428 = DAT_143794bd8;
}
}   // namespace f4m_142aa7ee0

// @f4 0x142aa7f10
namespace f4m_142aa7f10 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdf470();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa7f10() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdf470);
}
}   // namespace f4m_142aa7f10

// @f4 0x142aa7f40
namespace f4m_142aa7f40 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa7f40()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa7f40

// @f4 0x142aa7f50
namespace f4m_142aa7f50 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa7f50()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aa7f50

// @f4 0x142aa7fa0
namespace f4m_142aa7fa0 {
void FUN_142bdf4d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7fa0()
{
    FUN_142936bcc(FUN_142bdf4d0);
}
}   // namespace f4m_142aa7fa0

// @f4 0x142aa7fb0
namespace f4m_142aa7fb0 {
void FUN_142bdf4e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7fb0()
{
    FUN_142936bcc(FUN_142bdf4e0);
}
}   // namespace f4m_142aa7fb0

// @f4 0x142aa7fc0
namespace f4m_142aa7fc0 {
void FUN_142bdf4f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7fc0()
{
    FUN_142936bcc(FUN_142bdf4f0);
}
}   // namespace f4m_142aa7fc0

// @f4 0x142aa7fd0
namespace f4m_142aa7fd0 {
void FUN_142bdf500();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7fd0()
{
    FUN_142936bcc(FUN_142bdf500);
}
}   // namespace f4m_142aa7fd0

// @f4 0x142aa7fe0
namespace f4m_142aa7fe0 {
void FUN_142bdf510();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa7fe0()
{
    FUN_142936bcc(FUN_142bdf510);
}
}   // namespace f4m_142aa7fe0

// @f4 0x142aa7ff0
namespace f4m_142aa7ff0 {
// At-exit destructor of a global.
void DAT_142bdf520();
// atexit
int FUN_142936bcc(void (*function)());

// Static initializer: schedule the destructor of a global that needs no dynamic construction.
void FUN_142aa7ff0()
{
    FUN_142936bcc(DAT_142bdf520);
}
}   // namespace f4m_142aa7ff0

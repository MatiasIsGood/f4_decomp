// src/f4staging/f4blk_142aa0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142aa9030
namespace f4m_142aa9030 {
extern float DAT_145ac7970;
extern float DAT_145ac798c;

void FUN_142aa9030()
{
    DAT_145ac798c = DAT_145ac7970;
}
}   // namespace f4m_142aa9030

// @f4 0x142aa9050
namespace f4m_142aa9050 {
extern float DAT_145ac7970;
extern float DAT_145ac7978;

void FUN_142aa9050()
{
    DAT_145ac7978 = DAT_145ac7970;
}
}   // namespace f4m_142aa9050

// @f4 0x142aa9150
namespace f4m_142aa9150 {
extern float DAT_145ac7974;
extern float DAT_145ac797c;

void FUN_142aa9150()
{
    DAT_145ac797c = DAT_145ac7974;
}
}   // namespace f4m_142aa9150

// @f4 0x142aa9170
namespace f4m_142aa9170 {
extern float DAT_145ac7974;
extern float DAT_145ac7988;

void FUN_142aa9170()
{
    DAT_145ac7988 = DAT_145ac7974;
}
}   // namespace f4m_142aa9170

// @f4 0x142aa9190
namespace f4m_142aa9190 {
void FUN_142bdfe50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9190()
{
    FUN_142936bcc(FUN_142bdfe50);
}
}   // namespace f4m_142aa9190

// @f4 0x142aa91a0
namespace f4m_142aa91a0 {
extern float DAT_145ac7990;
extern float DAT_145ac79f0;
extern float DAT_145ac79f4;
extern float DAT_145ac79f8;

void FUN_142aa91a0()
{
	DAT_145ac79f0 = DAT_145ac7990;
	DAT_145ac79f4 = DAT_145ac7990;
	DAT_145ac79f8 = DAT_145ac7990;
}
}   // namespace f4m_142aa91a0

// @f4 0x142aa91d0
namespace f4m_142aa91d0 {
extern float DAT_1437950ac;
extern float DAT_145ac79e0;
extern float DAT_145ac79e4;
extern float DAT_145ac79e8;

void FUN_142aa91d0()
{
	DAT_145ac79e0 = DAT_1437950ac;
	DAT_145ac79e4 = DAT_1437950ac;
	DAT_145ac79e8 = DAT_1437950ac;
}
}   // namespace f4m_142aa91d0

// @f4 0x142aa9200
namespace f4m_142aa9200 {
void FUN_142bdfeb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9200()
{
    FUN_142936bcc(FUN_142bdfeb0);
}
}   // namespace f4m_142aa9200

// @f4 0x142aa9210
namespace f4m_142aa9210 {
extern unsigned char DAT_145ac7a10[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa9210()
{
	FUN_1414a5bf0(DAT_145ac7a10, 0);
}
}   // namespace f4m_142aa9210

// @f4 0x142aa9220
namespace f4m_142aa9220 {
void FUN_142bdfec0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9220()
{
    FUN_142936bcc(FUN_142bdfec0);
}
}   // namespace f4m_142aa9220

// @f4 0x142aa9230
namespace f4m_142aa9230 {
void FUN_142bdfed0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9230()
{
    FUN_142936bcc(FUN_142bdfed0);
}
}   // namespace f4m_142aa9230

// @f4 0x142aa9240
namespace f4m_142aa9240 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdfee0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa9240() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdfee0);
}
}   // namespace f4m_142aa9240

// @f4 0x142aa9270
namespace f4m_142aa9270 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa9270()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa9270

// @f4 0x142aa9280
namespace f4m_142aa9280 {
void FUN_142bdff40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9280()
{
    FUN_142936bcc(FUN_142bdff40);
}
}   // namespace f4m_142aa9280

// @f4 0x142aa9290
namespace f4m_142aa9290 {
void FUN_142bdff50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9290()
{
    FUN_142936bcc(FUN_142bdff50);
}
}   // namespace f4m_142aa9290

// @f4 0x142aa92a0
namespace f4m_142aa92a0 {
void FUN_142bdff60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa92a0()
{
    FUN_142936bcc(FUN_142bdff60);
}
}   // namespace f4m_142aa92a0

// @f4 0x142aa92b0
namespace f4m_142aa92b0 {
void FUN_142bdff70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa92b0()
{
    FUN_142936bcc(FUN_142bdff70);
}
}   // namespace f4m_142aa92b0

// @f4 0x142aa92c0
namespace f4m_142aa92c0 {
void FUN_142bdff80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa92c0()
{
    FUN_142936bcc(FUN_142bdff80);
}
}   // namespace f4m_142aa92c0

// @f4 0x142aa92d0
namespace f4m_142aa92d0 {
extern float DAT_145ac7a28;
extern float DAT_142c494e8;
extern float DAT_145ac7a34;

void FUN_142aa92d0()
{
	DAT_145ac7a34 = DAT_142c494e8 * DAT_145ac7a28;
}
}   // namespace f4m_142aa92d0

// @f4 0x142aa92f0
namespace f4m_142aa92f0 {
extern float DAT_143795500;
extern float DAT_145ac7a28;

void FUN_142aa92f0()
{
    DAT_145ac7a28 = DAT_143795500;
}
}   // namespace f4m_142aa92f0

// @f4 0x142aa9310
namespace f4m_142aa9310 {
extern unsigned char DAT_145ac7a20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa9310()
{
	FUN_1414a5bf0(DAT_145ac7a20, 0);
}
}   // namespace f4m_142aa9310

// @f4 0x142aa9320
namespace f4m_142aa9320 {
extern float DAT_143795534;
extern float DAT_145ac7a3c;

float FUN_142aa9320()
{
    DAT_145ac7a3c = 1.0f / DAT_143795534;
    return 1.0f / DAT_143795534;
}
}   // namespace f4m_142aa9320

// @f4 0x142aa9340
namespace f4m_142aa9340 {
extern float DAT_145ac7a34;
extern float DAT_145ac7a38;

void FUN_142aa9340()
{
    DAT_145ac7a38 = DAT_145ac7a34;
}
}   // namespace f4m_142aa9340

// @f4 0x142aa9360
namespace f4m_142aa9360 {
extern float DAT_145ac7a28;
extern float DAT_145ac7a2c;

void FUN_142aa9360()
{
    DAT_145ac7a2c = DAT_145ac7a28;
}
}   // namespace f4m_142aa9360

// @f4 0x142aa9380
namespace f4m_142aa9380 {
extern float DAT_145ac7a28;
extern float DAT_145ac7a30;

void FUN_142aa9380()
{
    DAT_145ac7a30 = DAT_145ac7a28;
}
}   // namespace f4m_142aa9380

// @f4 0x142aa93a0
namespace f4m_142aa93a0 {
extern float DAT_145ac7a3c;
extern float DAT_145ac7a50;
extern float DAT_145ac7a54;
extern float DAT_145ac7a58;

void FUN_142aa93a0()
{
	DAT_145ac7a50 = DAT_145ac7a3c;
	DAT_145ac7a54 = DAT_145ac7a3c;
	DAT_145ac7a58 = DAT_145ac7a3c;
}
}   // namespace f4m_142aa93a0

// @f4 0x142aa93d0
namespace f4m_142aa93d0 {
extern float DAT_143795534;
extern float DAT_145ac7a40;
extern float DAT_145ac7a44;
extern float DAT_145ac7a48;

void FUN_142aa93d0()
{
	DAT_145ac7a40 = DAT_143795534;
	DAT_145ac7a44 = DAT_143795534;
	DAT_145ac7a48 = DAT_143795534;
}
}   // namespace f4m_142aa93d0

// @f4 0x142aa9400
namespace f4m_142aa9400 {
extern unsigned char DAT_145ac7a78[];
extern unsigned char DAT_142bdff90[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_142aa9400()
{
    InitializeCriticalSection(&DAT_145ac7a78);
    FUN_142936bcc((void (*)())&DAT_142bdff90);
}
}   // namespace f4m_142aa9400

// @f4 0x142aa9450
namespace f4m_142aa9450 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145ac7aa0;
extern uint8_t DAT_145c08fe8;
}

// src: string BSDoorHavokController; registers this Gamebryo type.
void RegisterType_BSDoorHavokController()
{
    FUN_141ba6400(&DAT_145ac7aa0, "BSDoorHavokController", &DAT_145c08fe8);
}
}   // namespace f4m_142aa9450

// @f4 0x142aa9470
namespace f4m_142aa9470 {
void FUN_142bdffc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9470()
{
    FUN_142936bcc(FUN_142bdffc0);
}
}   // namespace f4m_142aa9470

// @f4 0x142aa9480
namespace f4m_142aa9480 {
extern unsigned char DAT_145ac7a60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa9480()
{
	FUN_1414a5bf0(DAT_145ac7a60, 0);
}
}   // namespace f4m_142aa9480

// @f4 0x142aa9490
namespace f4m_142aa9490 {
extern unsigned char DAT_1438cd038[];
void FUN_142bdffd0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa9490() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bdffd0);
}
}   // namespace f4m_142aa9490

// @f4 0x142aa94c0
namespace f4m_142aa94c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa94c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa94c0

// @f4 0x142aa94d0
namespace f4m_142aa94d0 {
void FUN_142be0030();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa94d0()
{
    FUN_142936bcc(FUN_142be0030);
}
}   // namespace f4m_142aa94d0

// @f4 0x142aa94e0
namespace f4m_142aa94e0 {
void FUN_142be0040();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa94e0()
{
    FUN_142936bcc(FUN_142be0040);
}
}   // namespace f4m_142aa94e0

// @f4 0x142aa94f0
namespace f4m_142aa94f0 {
void FUN_142be0050();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa94f0()
{
    FUN_142936bcc(FUN_142be0050);
}
}   // namespace f4m_142aa94f0

// @f4 0x142aa9500
namespace f4m_142aa9500 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145ac7ad0;
extern uint8_t DAT_145c08fe8;
}

// src: string BSPlayerDistanceCheckController; registers this Gamebryo type.
void RegisterType_BSPlayerDistanceCheckController()
{
    FUN_141ba6400(&DAT_145ac7ad0, "BSPlayerDistanceCheckController", &DAT_145c08fe8);
}
}   // namespace f4m_142aa9500

// @f4 0x142aa9520
namespace f4m_142aa9520 {
extern float DAT_145ac7ab8;
extern float DAT_142c494e8;
extern float DAT_145ac7ac4;

void FUN_142aa9520()
{
	DAT_145ac7ac4 = DAT_142c494e8 * DAT_145ac7ab8;
}
}   // namespace f4m_142aa9520

// @f4 0x142aa9540
namespace f4m_142aa9540 {
extern float DAT_143795568;
extern float DAT_145ac7ab8;

void FUN_142aa9540()
{
    DAT_145ac7ab8 = DAT_143795568;
}
}   // namespace f4m_142aa9540

// @f4 0x142aa9560
namespace f4m_142aa9560 {
extern unsigned char DAT_145ac7ab0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa9560()
{
	FUN_1414a5bf0(DAT_145ac7ab0, 0);
}
}   // namespace f4m_142aa9560

// @f4 0x142aa9570
namespace f4m_142aa9570 {
extern float DAT_14379559c;
extern float DAT_145ac7acc;

float FUN_142aa9570()
{
    DAT_145ac7acc = 1.0f / DAT_14379559c;
    return 1.0f / DAT_14379559c;
}
}   // namespace f4m_142aa9570

// @f4 0x142aa9590
namespace f4m_142aa9590 {
extern float DAT_145ac7ac4;
extern float DAT_145ac7ac8;

void FUN_142aa9590()
{
    DAT_145ac7ac8 = DAT_145ac7ac4;
}
}   // namespace f4m_142aa9590

// @f4 0x142aa95b0
namespace f4m_142aa95b0 {
extern float DAT_145ac7ab8;
extern float DAT_145ac7abc;

void FUN_142aa95b0()
{
    DAT_145ac7abc = DAT_145ac7ab8;
}
}   // namespace f4m_142aa95b0

// @f4 0x142aa95d0
namespace f4m_142aa95d0 {
extern float DAT_145ac7ab8;
extern float DAT_145ac7ac0;

void FUN_142aa95d0()
{
    DAT_145ac7ac0 = DAT_145ac7ab8;
}
}   // namespace f4m_142aa95d0

// @f4 0x142aa95f0
namespace f4m_142aa95f0 {
extern float DAT_145ac7acc;
extern float DAT_145ac7af0;
extern float DAT_145ac7af4;
extern float DAT_145ac7af8;

void FUN_142aa95f0()
{
	DAT_145ac7af0 = DAT_145ac7acc;
	DAT_145ac7af4 = DAT_145ac7acc;
	DAT_145ac7af8 = DAT_145ac7acc;
}
}   // namespace f4m_142aa95f0

// @f4 0x142aa9620
namespace f4m_142aa9620 {
extern float DAT_14379559c;
extern float DAT_145ac7ae0;
extern float DAT_145ac7ae4;
extern float DAT_145ac7ae8;

void FUN_142aa9620()
{
	DAT_145ac7ae0 = DAT_14379559c;
	DAT_145ac7ae4 = DAT_14379559c;
	DAT_145ac7ae8 = DAT_14379559c;
}
}   // namespace f4m_142aa9620

// @f4 0x142aa9650
namespace f4m_142aa9650 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145ac7b00;
extern uint8_t DAT_145c08fe8;
}

// src: string BSSimpleScaleController; registers this Gamebryo type.
void RegisterType_BSSimpleScaleController()
{
    FUN_141ba6400(&DAT_145ac7b00, "BSSimpleScaleController", &DAT_145c08fe8);
}
}   // namespace f4m_142aa9650

// @f4 0x142aa9670
namespace f4m_142aa9670 {
void FUN_142be0060();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9670()
{
    FUN_142936bcc(FUN_142be0060);
}
}   // namespace f4m_142aa9670

// @f4 0x142aa9680
namespace f4m_142aa9680 {
extern unsigned char DAT_1438cd038[];
void FUN_142be0070();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa9680() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be0070);
}
}   // namespace f4m_142aa9680

// @f4 0x142aa96b0
namespace f4m_142aa96b0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa96b0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa96b0

// @f4 0x142aa96c0
namespace f4m_142aa96c0 {
void FUN_142be00d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa96c0()
{
    FUN_142936bcc(FUN_142be00d0);
}
}   // namespace f4m_142aa96c0

// @f4 0x142aa96d0
namespace f4m_142aa96d0 {
void FUN_142be00e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa96d0()
{
    FUN_142936bcc(FUN_142be00e0);
}
}   // namespace f4m_142aa96d0

// @f4 0x142aa96e0
namespace f4m_142aa96e0 {
void FUN_142be00f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa96e0()
{
    FUN_142936bcc(FUN_142be00f0);
}
}   // namespace f4m_142aa96e0

// @f4 0x142aa96f0
namespace f4m_142aa96f0 {
void FUN_142be0100();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa96f0()
{
    FUN_142936bcc(FUN_142be0100);
}
}   // namespace f4m_142aa96f0

// @f4 0x142aa9700
namespace f4m_142aa9700 {
void FUN_142be0110();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9700()
{
    FUN_142936bcc(FUN_142be0110);
}
}   // namespace f4m_142aa9700

// @f4 0x142aa9710
namespace f4m_142aa9710 {
extern float DAT_145ac7b18;
extern float DAT_142c494e8;
extern float DAT_145ac7b24;

void FUN_142aa9710()
{
	DAT_145ac7b24 = DAT_142c494e8 * DAT_145ac7b18;
}
}   // namespace f4m_142aa9710

// @f4 0x142aa9730
namespace f4m_142aa9730 {
extern float DAT_143795608;
extern float DAT_145ac7b18;

void FUN_142aa9730()
{
    DAT_145ac7b18 = DAT_143795608;
}
}   // namespace f4m_142aa9730

// @f4 0x142aa9750
namespace f4m_142aa9750 {
extern unsigned char DAT_145ac7b10[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa9750()
{
	FUN_1414a5bf0(DAT_145ac7b10, 0);
}
}   // namespace f4m_142aa9750

// @f4 0x142aa9760
namespace f4m_142aa9760 {
extern float DAT_14379563c;
extern float DAT_145ac7b2c;

float FUN_142aa9760()
{
    DAT_145ac7b2c = 1.0f / DAT_14379563c;
    return 1.0f / DAT_14379563c;
}
}   // namespace f4m_142aa9760

// @f4 0x142aa9780
namespace f4m_142aa9780 {
extern float DAT_145ac7b24;
extern float DAT_145ac7b28;

void FUN_142aa9780()
{
    DAT_145ac7b28 = DAT_145ac7b24;
}
}   // namespace f4m_142aa9780

// @f4 0x142aa97a0
namespace f4m_142aa97a0 {
extern float DAT_145ac7b18;
extern float DAT_145ac7b1c;

void FUN_142aa97a0()
{
    DAT_145ac7b1c = DAT_145ac7b18;
}
}   // namespace f4m_142aa97a0

// @f4 0x142aa97c0
namespace f4m_142aa97c0 {
extern float DAT_145ac7b18;
extern float DAT_145ac7b20;

void FUN_142aa97c0()
{
    DAT_145ac7b20 = DAT_145ac7b18;
}
}   // namespace f4m_142aa97c0

// @f4 0x142aa97e0
namespace f4m_142aa97e0 {
extern float DAT_145ac7b2c;
extern float DAT_145ac7b40;
extern float DAT_145ac7b44;
extern float DAT_145ac7b48;

void FUN_142aa97e0()
{
	DAT_145ac7b40 = DAT_145ac7b2c;
	DAT_145ac7b44 = DAT_145ac7b2c;
	DAT_145ac7b48 = DAT_145ac7b2c;
}
}   // namespace f4m_142aa97e0

// @f4 0x142aa9810
namespace f4m_142aa9810 {
extern float DAT_14379563c;
extern float DAT_145ac7b30;
extern float DAT_145ac7b34;
extern float DAT_145ac7b38;

void FUN_142aa9810()
{
	DAT_145ac7b30 = DAT_14379563c;
	DAT_145ac7b34 = DAT_14379563c;
	DAT_145ac7b38 = DAT_14379563c;
}
}   // namespace f4m_142aa9810

// @f4 0x142aa9840
namespace f4m_142aa9840 {
extern unsigned char DAT_1438cd038[];
void FUN_142be0120();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa9840() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be0120);
}
}   // namespace f4m_142aa9840

// @f4 0x142aa9870
namespace f4m_142aa9870 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa9870()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa9870

// @f4 0x142aa9880
namespace f4m_142aa9880 {
void FUN_142be0180();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9880()
{
    FUN_142936bcc(FUN_142be0180);
}
}   // namespace f4m_142aa9880

// @f4 0x142aa9890
namespace f4m_142aa9890 {
void FUN_142be0190();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9890()
{
    FUN_142936bcc(FUN_142be0190);
}
}   // namespace f4m_142aa9890

// @f4 0x142aa98a0
namespace f4m_142aa98a0 {
void FUN_142be01a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa98a0()
{
    FUN_142936bcc(FUN_142be01a0);
}
}   // namespace f4m_142aa98a0

// @f4 0x142aa98b0
namespace f4m_142aa98b0 {
void FUN_142be01b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa98b0()
{
    FUN_142936bcc(FUN_142be01b0);
}
}   // namespace f4m_142aa98b0

// @f4 0x142aa98c0
namespace f4m_142aa98c0 {
extern float DAT_145ac7b58;
extern float DAT_142c494e8;
extern float DAT_145ac7b64;

void FUN_142aa98c0()
{
	DAT_145ac7b64 = DAT_142c494e8 * DAT_145ac7b58;
}
}   // namespace f4m_142aa98c0

// @f4 0x142aa98e0
namespace f4m_142aa98e0 {
extern float DAT_143795668;
extern float DAT_145ac7b58;

void FUN_142aa98e0()
{
    DAT_145ac7b58 = DAT_143795668;
}
}   // namespace f4m_142aa98e0

// @f4 0x142aa9900
namespace f4m_142aa9900 {
extern unsigned char DAT_145ac7b50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa9900()
{
	FUN_1414a5bf0(DAT_145ac7b50, 0);
}
}   // namespace f4m_142aa9900

// @f4 0x142aa9910
namespace f4m_142aa9910 {
extern float DAT_14379569c;
extern float DAT_145ac7b6c;

float FUN_142aa9910()
{
    DAT_145ac7b6c = 1.0f / DAT_14379569c;
    return 1.0f / DAT_14379569c;
}
}   // namespace f4m_142aa9910

// @f4 0x142aa99a0
namespace f4m_142aa99a0 {
extern float DAT_145ac7b64;
extern float DAT_145ac7b68;

void FUN_142aa99a0()
{
    DAT_145ac7b68 = DAT_145ac7b64;
}
}   // namespace f4m_142aa99a0

// @f4 0x142aa99c0
namespace f4m_142aa99c0 {
extern float DAT_145ac7b64;
extern float DAT_145ac7b70;

void FUN_142aa99c0()
{
    DAT_145ac7b70 = DAT_145ac7b64;
}
}   // namespace f4m_142aa99c0

// @f4 0x142aa99e0
namespace f4m_142aa99e0 {
extern float DAT_145ac7b58;
extern float DAT_145ac7b5c;

void FUN_142aa99e0()
{
    DAT_145ac7b5c = DAT_145ac7b58;
}
}   // namespace f4m_142aa99e0

// @f4 0x142aa9a00
namespace f4m_142aa9a00 {
extern float DAT_145ac7b58;
extern float DAT_145ac7b60;

void FUN_142aa9a00()
{
    DAT_145ac7b60 = DAT_145ac7b58;
}
}   // namespace f4m_142aa9a00

// @f4 0x142aa9a20
namespace f4m_142aa9a20 {
struct BSTScatterTable_142aa9a20 {
    uint8_t pad[0xd8];
    void* entries;
};

struct BSTFactoryManager_142aa9a20 {
    uint64_t pad;
    BSTScatterTable_142aa9a20 table;
};

struct NoOpPreviousValueFunctor_142aa9a20 {};

extern "C" {
    extern void* DAT_1437956b8;

    extern const void* DAT_142d435a8[];
    void FUN_142be0200();
    int atexit(void (*func)(void));
    BSTFactoryManager_142aa9a20& FUN_1409c8300();
    void FUN_141b107a0(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool FUN_1409c78a0(BSTScatterTable_142aa9a20* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor_142aa9a20& functor);
    void FUN_1409c8460(BSTScatterTable_142aa9a20* tbl);
}

static inline void InsertEntry_142aa9a20(BSTScatterTable_142aa9a20* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    FUN_141b107a0(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142aa9a20 functor;
    if (!FUN_1409c78a0(table, table->entries, hh, key, value, functor)) {
        do {
            FUN_1409c8460(table);
        } while (!FUN_1409c78a0(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142aa9a20
int InitCreator_142aa9a20() {
    {
        uint32_t key = 0;
        void* creator = &DAT_1437956b8;
        BSTFactoryManager_142aa9a20& mgr = FUN_1409c8300();
        InsertEntry_142aa9a20(&mgr.table, key, creator);
        DAT_1437956b8 = const_cast<void*>(static_cast<const void*>(DAT_142d435a8));
    }
    return atexit(FUN_142be0200);
}
}   // namespace f4m_142aa9a20

// @f4 0x142aa9ae0
namespace f4m_142aa9ae0 {
extern float DAT_145ac7b6c;
extern float DAT_145ac7b90;
extern float DAT_145ac7b94;
extern float DAT_145ac7b98;

void FUN_142aa9ae0()
{
	DAT_145ac7b90 = DAT_145ac7b6c;
	DAT_145ac7b94 = DAT_145ac7b6c;
	DAT_145ac7b98 = DAT_145ac7b6c;
}
}   // namespace f4m_142aa9ae0

// @f4 0x142aa9b10
namespace f4m_142aa9b10 {
extern float DAT_14379569c;
extern float DAT_145ac7b80;
extern float DAT_145ac7b84;
extern float DAT_145ac7b88;

void FUN_142aa9b10()
{
	DAT_145ac7b80 = DAT_14379569c;
	DAT_145ac7b84 = DAT_14379569c;
	DAT_145ac7b88 = DAT_14379569c;
}
}   // namespace f4m_142aa9b10

// @f4 0x142aa9b40
namespace f4m_142aa9b40 {
extern unsigned char DAT_1438cd038[];
void FUN_142be0210();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aa9b40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be0210);
}
}   // namespace f4m_142aa9b40

// @f4 0x142aa9b70
namespace f4m_142aa9b70 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aa9b70()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aa9b70

// @f4 0x142aa9b80
namespace f4m_142aa9b80 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa9b80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142aa9b80

// @f4 0x142aa9bd0
namespace f4m_142aa9bd0 {
void FUN_142be0270();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9bd0()
{
    FUN_142936bcc(FUN_142be0270);
}
}   // namespace f4m_142aa9bd0

// @f4 0x142aa9be0
namespace f4m_142aa9be0 {
void FUN_142be0280();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9be0()
{
    FUN_142936bcc(FUN_142be0280);
}
}   // namespace f4m_142aa9be0

// @f4 0x142aa9bf0
namespace f4m_142aa9bf0 {
void FUN_142be0290();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9bf0()
{
    FUN_142936bcc(FUN_142be0290);
}
}   // namespace f4m_142aa9bf0

// @f4 0x142aa9c00
namespace f4m_142aa9c00 {
void FUN_142be02a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9c00()
{
    FUN_142936bcc(FUN_142be02a0);
}
}   // namespace f4m_142aa9c00

// @f4 0x142aa9c10
namespace f4m_142aa9c10 {
void FUN_142be02b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9c10()
{
    FUN_142936bcc(FUN_142be02b0);
}
}   // namespace f4m_142aa9c10

// @f4 0x142aa9c20
namespace f4m_142aa9c20 {
void FUN_142be02c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9c20()
{
    FUN_142936bcc(FUN_142be02c0);
}
}   // namespace f4m_142aa9c20

// @f4 0x142aa9c30
namespace f4m_142aa9c30 {
void FUN_142be02d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9c30()
{
    FUN_142936bcc(FUN_142be02d0);
}
}   // namespace f4m_142aa9c30

// @f4 0x142aa9c40
namespace f4m_142aa9c40 {
void FUN_142be02e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9c40()
{
    FUN_142936bcc(FUN_142be02e0);
}
}   // namespace f4m_142aa9c40

// @f4 0x142aa9c50
namespace f4m_142aa9c50 {
extern int DAT_1438cce04;
extern int DAT_145ac7bf4;

void FUN_142aa9c50()
{
	DAT_145ac7bf4 = DAT_1438cce04;
}
}   // namespace f4m_142aa9c50

// @f4 0x142aa9c60
namespace f4m_142aa9c60 {
void FUN_142be02f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142aa9c60()
{
    FUN_142936bcc(FUN_142be02f0);
}
}   // namespace f4m_142aa9c60

// @f4 0x142aa9c70
namespace f4m_142aa9c70 {
extern unsigned char DAT_145ac7c20[];
void FUN_141b10910(void*);

void FUN_142aa9c70()
{
    FUN_141b10910(DAT_145ac7c20);
}
}   // namespace f4m_142aa9c70

// @f4 0x142aa9c80
namespace f4m_142aa9c80 {
extern int DAT_145ac7c34;

void FUN_142aa9c80()
{
    DAT_145ac7c34 = 0;
}
}   // namespace f4m_142aa9c80

// @f4 0x142aa9c90
namespace f4m_142aa9c90 {
extern float DAT_145ac7bd8;
extern float DAT_142c494e8;
extern float DAT_145ac7be4;

void FUN_142aa9c90()
{
	DAT_145ac7be4 = DAT_142c494e8 * DAT_145ac7bd8;
}
}   // namespace f4m_142aa9c90

// @f4 0x142aa9cb0
namespace f4m_142aa9cb0 {
extern float DAT_145ac7bd8;
extern float DAT_142c54434;
extern float DAT_145ac7c10;

void FUN_142aa9cb0()
{
	DAT_145ac7c10 = DAT_142c54434 * DAT_145ac7bd8;
}
}   // namespace f4m_142aa9cb0

// @f4 0x142aa9cd0
namespace f4m_142aa9cd0 {
extern float DAT_143795a0c;
extern float DAT_145ac7bd8;

void FUN_142aa9cd0()
{
    DAT_145ac7bd8 = DAT_143795a0c;
}
}   // namespace f4m_142aa9cd0

// @f4 0x142aa9cf0
namespace f4m_142aa9cf0 {
extern float DAT_145ac7bd8;
extern float DAT_142c66a6c;
extern float DAT_145ac7c14;

void FUN_142aa9cf0()
{
	DAT_145ac7c14 = DAT_142c66a6c * DAT_145ac7bd8;
}
}   // namespace f4m_142aa9cf0

// @f4 0x142aa9d10
namespace f4m_142aa9d10 {
extern float DAT_145ac7bd8;
extern float DAT_142c9737c;
extern float DAT_145ac7c18;

void FUN_142aa9d10()
{
	DAT_145ac7c18 = DAT_142c9737c * DAT_145ac7bd8;
}
}   // namespace f4m_142aa9d10

// @f4 0x142aa9d30
namespace f4m_142aa9d30 {
extern float DAT_145ac7bd8;
extern float DAT_142c4cd98;
extern float DAT_145ac7c3c;

void FUN_142aa9d30()
{
	DAT_145ac7c3c = DAT_142c4cd98 * DAT_145ac7bd8;
}
}   // namespace f4m_142aa9d30

// @f4 0x142aa9d50
namespace f4m_142aa9d50 {
extern unsigned char DAT_1437962c0[];
void FUN_141b10d00(void*);
void FUN_142936bcc(void (*)());
void FUN_142be0300();

void FUN_142aa9d50()
{
    FUN_141b10d00(DAT_1437962c0);
    FUN_142936bcc(FUN_142be0300);
}
}   // namespace f4m_142aa9d50

// @f4 0x142aa9d70
namespace f4m_142aa9d70 {
extern unsigned char DAT_145ac7bd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aa9d70()
{
	FUN_1414a5bf0(DAT_145ac7bd0, 0);
}
}   // namespace f4m_142aa9d70

// @f4 0x142aa9d80
namespace f4m_142aa9d80 {
extern int DAT_1436e000c;
extern int DAT_145ac7c38;

void FUN_142aa9d80()
{
	DAT_145ac7c38 = DAT_1436e000c;
}
}   // namespace f4m_142aa9d80

// @f4 0x142aa9d90
namespace f4m_142aa9d90 {
class BSFixedString;

extern BSFixedString DAT_145ac7c50;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be0360();

// src: The initializer's string literal supplies the name.
void InitializeGrenadeTrajectoryFixedString()
{
    FUN_141b41d40(&DAT_145ac7c50, "GrenadeTrajectory");
    FUN_142936bcc(FUN_142be0360);
}
}   // namespace f4m_142aa9d90

// @f4 0x142aa9dc0
namespace f4m_142aa9dc0 {
void FUN_142936bcc(void (*)());
void FUN_142be0370();

void FUN_142aa9dc0()
{
    FUN_142936bcc(FUN_142be0370);
}
}   // namespace f4m_142aa9dc0

// @f4 0x142aa9dd0
namespace f4m_142aa9dd0 {
extern int DAT_145ac7c2c;

void FUN_142aa9dd0()
{
    DAT_145ac7c2c = 0;
}
}   // namespace f4m_142aa9dd0

// @f4 0x142aa9de0
namespace f4m_142aa9de0 {
class BSFixedString;

extern BSFixedString DAT_145ac7c08;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142be03a0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142aa9de0()
{
    FUN_141b41d40(&DAT_145ac7c08, "Neck");
    FUN_142936bcc(FUN_142be03a0);
}
}   // namespace f4m_142aa9de0

// @f4 0x142aa9e10
namespace f4m_142aa9e10 {
extern unsigned char DAT_145ac7c58[];
void FUN_141b10910(void*);

void FUN_142aa9e10()
{
    FUN_141b10910(DAT_145ac7c58);
}
}   // namespace f4m_142aa9e10

// @f4 0x142aa9fa0
namespace f4m_142aa9fa0 {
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
extern Setting DAT_143795f90;   // INISetting "bDialogueCameraDrawDebug:Interface"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142be04c0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDialogueCameraDrawDebug:Interface": registers it with the INISettingCollection.
// src: STRING "bDialogueCameraDrawDebug:Interface" (the key of the setting at DAT_143795f90)
void InitINISetting_bDialogueCameraDrawDebug_Interface()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143795f90);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be04c0);
}
}   // namespace f4m_142aa9fa0

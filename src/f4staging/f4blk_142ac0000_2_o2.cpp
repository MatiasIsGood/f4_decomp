// src/f4staging/f4blk_142ac0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ac2010
namespace f4m_142ac2010 {
extern float DAT_1438044f8;
extern float DAT_145adad48;

void FUN_142ac2010()
{
    DAT_145adad48 = DAT_1438044f8;
}
}   // namespace f4m_142ac2010

// @f4 0x142ac2030
namespace f4m_142ac2030 {
extern unsigned char DAT_145adad40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac2030()
{
	FUN_1414a5bf0(DAT_145adad40, 0);
}
}   // namespace f4m_142ac2030

// @f4 0x142ac2040
namespace f4m_142ac2040 {
extern float DAT_14380452c;
extern float DAT_145adad5c;

float FUN_142ac2040()
{
    DAT_145adad5c = 1.0f / DAT_14380452c;
    return 1.0f / DAT_14380452c;
}
}   // namespace f4m_142ac2040

// @f4 0x142ac2060
namespace f4m_142ac2060 {
extern float DAT_145adad54;
extern float DAT_145adad58;

void FUN_142ac2060()
{
    DAT_145adad58 = DAT_145adad54;
}
}   // namespace f4m_142ac2060

// @f4 0x142ac2080
namespace f4m_142ac2080 {
extern float DAT_145adad48;
extern float DAT_145adad4c;

void FUN_142ac2080()
{
    DAT_145adad4c = DAT_145adad48;
}
}   // namespace f4m_142ac2080

// @f4 0x142ac20a0
namespace f4m_142ac20a0 {
extern float DAT_145adad48;
extern float DAT_145adad50;

void FUN_142ac20a0()
{
    DAT_145adad50 = DAT_145adad48;
}
}   // namespace f4m_142ac20a0

// @f4 0x142ac20c0
namespace f4m_142ac20c0 {
extern float DAT_145adad5c;
extern float DAT_145adad70;
extern float DAT_145adad74;
extern float DAT_145adad78;

void FUN_142ac20c0()
{
	DAT_145adad70 = DAT_145adad5c;
	DAT_145adad74 = DAT_145adad5c;
	DAT_145adad78 = DAT_145adad5c;
}
}   // namespace f4m_142ac20c0

// @f4 0x142ac20f0
namespace f4m_142ac20f0 {
extern float DAT_14380452c;
extern float DAT_145adad60;
extern float DAT_145adad64;
extern float DAT_145adad68;

void FUN_142ac20f0()
{
	DAT_145adad60 = DAT_14380452c;
	DAT_145adad64 = DAT_14380452c;
	DAT_145adad68 = DAT_14380452c;
}
}   // namespace f4m_142ac20f0

// @f4 0x142ac2120
namespace f4m_142ac2120 {
extern unsigned char DAT_1438cd038[];
void FUN_142bee290();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac2120() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bee290);
}
}   // namespace f4m_142ac2120

// @f4 0x142ac2150
namespace f4m_142ac2150 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac2150()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac2150

// @f4 0x142ac2160
namespace f4m_142ac2160 {
void FUN_142bee2f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2160()
{
    FUN_142936bcc(FUN_142bee2f0);
}
}   // namespace f4m_142ac2160

// @f4 0x142ac2170
namespace f4m_142ac2170 {
void FUN_142bee300();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2170()
{
    FUN_142936bcc(FUN_142bee300);
}
}   // namespace f4m_142ac2170

// @f4 0x142ac2180
namespace f4m_142ac2180 {
void FUN_142bee310();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2180()
{
    FUN_142936bcc(FUN_142bee310);
}
}   // namespace f4m_142ac2180

// @f4 0x142ac2190
namespace f4m_142ac2190 {
extern float DAT_145adad88;
extern float DAT_142c494e8;
extern float DAT_145adad94;

void FUN_142ac2190()
{
	DAT_145adad94 = DAT_142c494e8 * DAT_145adad88;
}
}   // namespace f4m_142ac2190

// @f4 0x142ac21b0
namespace f4m_142ac21b0 {
extern float DAT_143804530;
extern float DAT_145adad88;

void FUN_142ac21b0()
{
    DAT_145adad88 = DAT_143804530;
}
}   // namespace f4m_142ac21b0

// @f4 0x142ac21d0
namespace f4m_142ac21d0 {
extern unsigned char DAT_145adad80[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac21d0()
{
	FUN_1414a5bf0(DAT_145adad80, 0);
}
}   // namespace f4m_142ac21d0

// @f4 0x142ac21e0
namespace f4m_142ac21e0 {
extern float DAT_143804564;
extern float DAT_145adad9c;

float FUN_142ac21e0()
{
    DAT_145adad9c = 1.0f / DAT_143804564;
    return 1.0f / DAT_143804564;
}
}   // namespace f4m_142ac21e0

// @f4 0x142ac2200
namespace f4m_142ac2200 {
extern float DAT_145adad94;
extern float DAT_145adad98;

void FUN_142ac2200()
{
    DAT_145adad98 = DAT_145adad94;
}
}   // namespace f4m_142ac2200

// @f4 0x142ac2220
namespace f4m_142ac2220 {
extern float DAT_145adad88;
extern float DAT_145adad8c;

void FUN_142ac2220()
{
    DAT_145adad8c = DAT_145adad88;
}
}   // namespace f4m_142ac2220

// @f4 0x142ac2240
namespace f4m_142ac2240 {
extern float DAT_145adad88;
extern float DAT_145adad90;

void FUN_142ac2240()
{
    DAT_145adad90 = DAT_145adad88;
}
}   // namespace f4m_142ac2240

// @f4 0x142ac2260
namespace f4m_142ac2260 {
extern float DAT_145adad9c;
extern float DAT_145adadb0;
extern float DAT_145adadb4;
extern float DAT_145adadb8;

void FUN_142ac2260()
{
	DAT_145adadb0 = DAT_145adad9c;
	DAT_145adadb4 = DAT_145adad9c;
	DAT_145adadb8 = DAT_145adad9c;
}
}   // namespace f4m_142ac2260

// @f4 0x142ac2290
namespace f4m_142ac2290 {
extern float DAT_143804564;
extern float DAT_145adada0;
extern float DAT_145adada4;
extern float DAT_145adada8;

void FUN_142ac2290()
{
	DAT_145adada0 = DAT_143804564;
	DAT_145adada4 = DAT_143804564;
	DAT_145adada8 = DAT_143804564;
}
}   // namespace f4m_142ac2290

// @f4 0x142ac22c0
namespace f4m_142ac22c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bee320();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac22c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bee320);
}
}   // namespace f4m_142ac22c0

// @f4 0x142ac22f0
namespace f4m_142ac22f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac22f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac22f0

// @f4 0x142ac2300
namespace f4m_142ac2300 {
void FUN_142bee380();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2300()
{
    FUN_142936bcc(FUN_142bee380);
}
}   // namespace f4m_142ac2300

// @f4 0x142ac2310
namespace f4m_142ac2310 {
void FUN_142bee390();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2310()
{
    FUN_142936bcc(FUN_142bee390);
}
}   // namespace f4m_142ac2310

// @f4 0x142ac2320
namespace f4m_142ac2320 {
void FUN_142bee3a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2320()
{
    FUN_142936bcc(FUN_142bee3a0);
}
}   // namespace f4m_142ac2320

// @f4 0x142ac2330
namespace f4m_142ac2330 {
void FUN_142bee3b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2330()
{
    FUN_142936bcc(FUN_142bee3b0);
}
}   // namespace f4m_142ac2330

// @f4 0x142ac2340
namespace f4m_142ac2340 {
extern float DAT_145adadc8;
extern float DAT_142c494e8;
extern float DAT_145adadd4;

void FUN_142ac2340()
{
	DAT_145adadd4 = DAT_142c494e8 * DAT_145adadc8;
}
}   // namespace f4m_142ac2340

// @f4 0x142ac2360
namespace f4m_142ac2360 {
extern float DAT_143804568;
extern float DAT_145adadc8;

void FUN_142ac2360()
{
    DAT_145adadc8 = DAT_143804568;
}
}   // namespace f4m_142ac2360

// @f4 0x142ac2380
namespace f4m_142ac2380 {
extern unsigned char DAT_145adadc0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac2380()
{
	FUN_1414a5bf0(DAT_145adadc0, 0);
}
}   // namespace f4m_142ac2380

// @f4 0x142ac2390
namespace f4m_142ac2390 {
extern float DAT_14380459c;
extern float DAT_145adaddc;

float FUN_142ac2390()
{
    DAT_145adaddc = 1.0f / DAT_14380459c;
    return 1.0f / DAT_14380459c;
}
}   // namespace f4m_142ac2390

// @f4 0x142ac23b0
namespace f4m_142ac23b0 {
extern float DAT_145adadd4;
extern float DAT_145adadd8;

void FUN_142ac23b0()
{
    DAT_145adadd8 = DAT_145adadd4;
}
}   // namespace f4m_142ac23b0

// @f4 0x142ac23d0
namespace f4m_142ac23d0 {
extern float DAT_145adadd4;
extern float DAT_145adade0;

void FUN_142ac23d0()
{
    DAT_145adade0 = DAT_145adadd4;
}
}   // namespace f4m_142ac23d0

// @f4 0x142ac23f0
namespace f4m_142ac23f0 {
extern float DAT_145adadc8;
extern float DAT_145adadcc;

void FUN_142ac23f0()
{
    DAT_145adadcc = DAT_145adadc8;
}
}   // namespace f4m_142ac23f0

// @f4 0x142ac2410
namespace f4m_142ac2410 {
extern float DAT_145adadc8;
extern float DAT_145adadd0;

void FUN_142ac2410()
{
    DAT_145adadd0 = DAT_145adadc8;
}
}   // namespace f4m_142ac2410

// @f4 0x142ac2430
namespace f4m_142ac2430 {
extern float DAT_145adaddc;
extern float DAT_145adae00;
extern float DAT_145adae04;
extern float DAT_145adae08;

void FUN_142ac2430()
{
	DAT_145adae00 = DAT_145adaddc;
	DAT_145adae04 = DAT_145adaddc;
	DAT_145adae08 = DAT_145adaddc;
}
}   // namespace f4m_142ac2430

// @f4 0x142ac2460
namespace f4m_142ac2460 {
extern float DAT_14380459c;
extern float DAT_145adadf0;
extern float DAT_145adadf4;
extern float DAT_145adadf8;

void FUN_142ac2460()
{
	DAT_145adadf0 = DAT_14380459c;
	DAT_145adadf4 = DAT_14380459c;
	DAT_145adadf8 = DAT_14380459c;
}
}   // namespace f4m_142ac2460

// @f4 0x142ac2490
namespace f4m_142ac2490 {
extern unsigned char DAT_1438cd038[];
void FUN_142bee3c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac2490() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bee3c0);
}
}   // namespace f4m_142ac2490

// @f4 0x142ac24c0
namespace f4m_142ac24c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac24c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac24c0

// @f4 0x142ac24d0
namespace f4m_142ac24d0 {
void FUN_142bee420();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac24d0()
{
    FUN_142936bcc(FUN_142bee420);
}
}   // namespace f4m_142ac24d0

// @f4 0x142ac24e0
namespace f4m_142ac24e0 {
void FUN_142bee430();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac24e0()
{
    FUN_142936bcc(FUN_142bee430);
}
}   // namespace f4m_142ac24e0

// @f4 0x142ac24f0
namespace f4m_142ac24f0 {
void FUN_142bee440();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac24f0()
{
    FUN_142936bcc(FUN_142bee440);
}
}   // namespace f4m_142ac24f0

// @f4 0x142ac2500
namespace f4m_142ac2500 {
extern float DAT_145adae18;
extern float DAT_142c494e8;
extern float DAT_145adae24;

void FUN_142ac2500()
{
	DAT_145adae24 = DAT_142c494e8 * DAT_145adae18;
}
}   // namespace f4m_142ac2500

// @f4 0x142ac2520
namespace f4m_142ac2520 {
extern float DAT_1438045a0;
extern float DAT_145adae18;

void FUN_142ac2520()
{
    DAT_145adae18 = DAT_1438045a0;
}
}   // namespace f4m_142ac2520

// @f4 0x142ac2540
namespace f4m_142ac2540 {
extern float DAT_145adae18;
extern float DAT_142c4cd98;
extern float DAT_145adae30;

void FUN_142ac2540()
{
	DAT_145adae30 = DAT_142c4cd98 * DAT_145adae18;
}
}   // namespace f4m_142ac2540

// @f4 0x142ac2560
namespace f4m_142ac2560 {
extern unsigned char DAT_145adae10[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac2560()
{
	FUN_1414a5bf0(DAT_145adae10, 0);
}
}   // namespace f4m_142ac2560

// @f4 0x142ac2570
namespace f4m_142ac2570 {
extern float DAT_1438045d4;
extern float DAT_145adae2c;

float FUN_142ac2570()
{
    DAT_145adae2c = 1.0f / DAT_1438045d4;
    return 1.0f / DAT_1438045d4;
}
}   // namespace f4m_142ac2570

// @f4 0x142ac2590
namespace f4m_142ac2590 {
extern float DAT_145adae24;
extern float DAT_145adae28;

void FUN_142ac2590()
{
    DAT_145adae28 = DAT_145adae24;
}
}   // namespace f4m_142ac2590

// @f4 0x142ac25b0
namespace f4m_142ac25b0 {
extern float DAT_145adae18;
extern float DAT_145adae1c;

void FUN_142ac25b0()
{
    DAT_145adae1c = DAT_145adae18;
}
}   // namespace f4m_142ac25b0

// @f4 0x142ac25d0
namespace f4m_142ac25d0 {
extern float DAT_145adae18;
extern float DAT_145adae20;

void FUN_142ac25d0()
{
    DAT_145adae20 = DAT_145adae18;
}
}   // namespace f4m_142ac25d0

// @f4 0x142ac25f0
namespace f4m_142ac25f0 {
extern float DAT_145adae2c;
extern float DAT_145adae50;
extern float DAT_145adae54;
extern float DAT_145adae58;

void FUN_142ac25f0()
{
	DAT_145adae50 = DAT_145adae2c;
	DAT_145adae54 = DAT_145adae2c;
	DAT_145adae58 = DAT_145adae2c;
}
}   // namespace f4m_142ac25f0

// @f4 0x142ac2620
namespace f4m_142ac2620 {
extern float DAT_1438045d4;
extern float DAT_145adae40;
extern float DAT_145adae44;
extern float DAT_145adae48;

void FUN_142ac2620()
{
	DAT_145adae40 = DAT_1438045d4;
	DAT_145adae44 = DAT_1438045d4;
	DAT_145adae48 = DAT_1438045d4;
}
}   // namespace f4m_142ac2620

// @f4 0x142ac2650
namespace f4m_142ac2650 {
extern unsigned char DAT_1438cd038[];
void FUN_142bee450();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac2650() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bee450);
}
}   // namespace f4m_142ac2650

// @f4 0x142ac2680
namespace f4m_142ac2680 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac2680()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac2680

// @f4 0x142ac2690
namespace f4m_142ac2690 {
void FUN_142bee4b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2690()
{
    FUN_142936bcc(FUN_142bee4b0);
}
}   // namespace f4m_142ac2690

// @f4 0x142ac26a0
namespace f4m_142ac26a0 {
void FUN_142bee4c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac26a0()
{
    FUN_142936bcc(FUN_142bee4c0);
}
}   // namespace f4m_142ac26a0

// @f4 0x142ac26b0
namespace f4m_142ac26b0 {
void FUN_142bee4d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac26b0()
{
    FUN_142936bcc(FUN_142bee4d0);
}
}   // namespace f4m_142ac26b0

// @f4 0x142ac26c0
namespace f4m_142ac26c0 {
extern float DAT_145adae68;
extern float DAT_142c494e8;
extern float DAT_145adae74;

void FUN_142ac26c0()
{
	DAT_145adae74 = DAT_142c494e8 * DAT_145adae68;
}
}   // namespace f4m_142ac26c0

// @f4 0x142ac26e0
namespace f4m_142ac26e0 {
extern float DAT_1438045dc;
extern float DAT_145adae68;

void FUN_142ac26e0()
{
    DAT_145adae68 = DAT_1438045dc;
}
}   // namespace f4m_142ac26e0

// @f4 0x142ac2700
namespace f4m_142ac2700 {
extern unsigned char DAT_145adae60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac2700()
{
	FUN_1414a5bf0(DAT_145adae60, 0);
}
}   // namespace f4m_142ac2700

// @f4 0x142ac2780
namespace f4m_142ac2780 {
extern float DAT_143804610;
extern float DAT_145adae7c;

float FUN_142ac2780()
{
    DAT_145adae7c = 1.0f / DAT_143804610;
    return 1.0f / DAT_143804610;
}
}   // namespace f4m_142ac2780

// @f4 0x142ac2810
namespace f4m_142ac2810 {
extern float DAT_145adae74;
extern float DAT_145adae78;

void FUN_142ac2810()
{
    DAT_145adae78 = DAT_145adae74;
}
}   // namespace f4m_142ac2810

// @f4 0x142ac2830
namespace f4m_142ac2830 {
extern float DAT_145adae68;
extern float DAT_145adae6c;

void FUN_142ac2830()
{
    DAT_145adae6c = DAT_145adae68;
}
}   // namespace f4m_142ac2830

// @f4 0x142ac2850
namespace f4m_142ac2850 {
extern float DAT_145adae68;
extern float DAT_145adae70;

void FUN_142ac2850()
{
    DAT_145adae70 = DAT_145adae68;
}
}   // namespace f4m_142ac2850

// @f4 0x142ac28e0
namespace f4m_142ac28e0 {
extern float DAT_145adae7c;
extern float DAT_145adae90;
extern float DAT_145adae94;
extern float DAT_145adae98;

void FUN_142ac28e0()
{
	DAT_145adae90 = DAT_145adae7c;
	DAT_145adae94 = DAT_145adae7c;
	DAT_145adae98 = DAT_145adae7c;
}
}   // namespace f4m_142ac28e0

// @f4 0x142ac2910
namespace f4m_142ac2910 {
extern float DAT_143804610;
extern float DAT_145adae80;
extern float DAT_145adae84;
extern float DAT_145adae88;

void FUN_142ac2910()
{
	DAT_145adae80 = DAT_143804610;
	DAT_145adae84 = DAT_143804610;
	DAT_145adae88 = DAT_143804610;
}
}   // namespace f4m_142ac2910

// @f4 0x142ac2940
namespace f4m_142ac2940 {
extern unsigned char DAT_1438cd038[];
void FUN_142bee5a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac2940() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bee5a0);
}
}   // namespace f4m_142ac2940

// @f4 0x142ac2970
namespace f4m_142ac2970 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac2970()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac2970

// @f4 0x142ac2980
namespace f4m_142ac2980 {
void FUN_142bee600();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2980()
{
    FUN_142936bcc(FUN_142bee600);
}
}   // namespace f4m_142ac2980

// @f4 0x142ac2990
namespace f4m_142ac2990 {
void FUN_142bee610();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2990()
{
    FUN_142936bcc(FUN_142bee610);
}
}   // namespace f4m_142ac2990

// @f4 0x142ac29a0
namespace f4m_142ac29a0 {
void FUN_142bee620();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac29a0()
{
    FUN_142936bcc(FUN_142bee620);
}
}   // namespace f4m_142ac29a0

// @f4 0x142ac29b0
namespace f4m_142ac29b0 {
extern float DAT_145adaea8;
extern float DAT_142c494e8;
extern float DAT_145adaeb4;

void FUN_142ac29b0()
{
	DAT_145adaeb4 = DAT_142c494e8 * DAT_145adaea8;
}
}   // namespace f4m_142ac29b0

// @f4 0x142ac29d0
namespace f4m_142ac29d0 {
extern float DAT_143804660;
extern float DAT_145adaea8;

void FUN_142ac29d0()
{
    DAT_145adaea8 = DAT_143804660;
}
}   // namespace f4m_142ac29d0

// @f4 0x142ac29f0
namespace f4m_142ac29f0 {
extern float DAT_145adaea8;
extern float DAT_142c9737c;
extern float DAT_145adaec0;

void FUN_142ac29f0()
{
	DAT_145adaec0 = DAT_142c9737c * DAT_145adaea8;
}
}   // namespace f4m_142ac29f0

// @f4 0x142ac2a10
namespace f4m_142ac2a10 {
extern unsigned char DAT_145adaea0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac2a10()
{
	FUN_1414a5bf0(DAT_145adaea0, 0);
}
}   // namespace f4m_142ac2a10

// @f4 0x142ac2a20
namespace f4m_142ac2a20 {
extern float DAT_143804694;
extern float DAT_145adaebc;

float FUN_142ac2a20()
{
    DAT_145adaebc = 1.0f / DAT_143804694;
    return 1.0f / DAT_143804694;
}
}   // namespace f4m_142ac2a20

// @f4 0x142ac2a40
namespace f4m_142ac2a40 {
extern float DAT_145adaeb4;
extern float DAT_145adaeb8;

void FUN_142ac2a40()
{
    DAT_145adaeb8 = DAT_145adaeb4;
}
}   // namespace f4m_142ac2a40

// @f4 0x142ac2a60
namespace f4m_142ac2a60 {
extern float DAT_145adaea8;
extern float DAT_145adaeac;

void FUN_142ac2a60()
{
    DAT_145adaeac = DAT_145adaea8;
}
}   // namespace f4m_142ac2a60

// @f4 0x142ac2a80
namespace f4m_142ac2a80 {
extern float DAT_145adaea8;
extern float DAT_145adaeb0;

void FUN_142ac2a80()
{
    DAT_145adaeb0 = DAT_145adaea8;
}
}   // namespace f4m_142ac2a80

// @f4 0x142ac2b00
namespace f4m_142ac2b00 {
extern float DAT_145adaebc;
extern float DAT_145adaee0;
extern float DAT_145adaee4;
extern float DAT_145adaee8;

void FUN_142ac2b00()
{
	DAT_145adaee0 = DAT_145adaebc;
	DAT_145adaee4 = DAT_145adaebc;
	DAT_145adaee8 = DAT_145adaebc;
}
}   // namespace f4m_142ac2b00

// @f4 0x142ac2b30
namespace f4m_142ac2b30 {
extern float DAT_143804694;
extern float DAT_145adaed0;
extern float DAT_145adaed4;
extern float DAT_145adaed8;

void FUN_142ac2b30()
{
	DAT_145adaed0 = DAT_143804694;
	DAT_145adaed4 = DAT_143804694;
	DAT_145adaed8 = DAT_143804694;
}
}   // namespace f4m_142ac2b30

// @f4 0x142ac2b60
namespace f4m_142ac2b60 {
extern unsigned char DAT_1438cd038[];
void FUN_142bee670();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ac2b60() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bee670);
}
}   // namespace f4m_142ac2b60

// @f4 0x142ac2b90
namespace f4m_142ac2b90 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ac2b90()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ac2b90

// @f4 0x142ac2ba0
namespace f4m_142ac2ba0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ac2ba0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ac2ba0

// @f4 0x142ac2bf0
namespace f4m_142ac2bf0 {
void FUN_142bee6d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2bf0()
{
    FUN_142936bcc(FUN_142bee6d0);
}
}   // namespace f4m_142ac2bf0

// @f4 0x142ac2c00
namespace f4m_142ac2c00 {
void FUN_142bee6e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2c00()
{
    FUN_142936bcc(FUN_142bee6e0);
}
}   // namespace f4m_142ac2c00

// @f4 0x142ac2c10
namespace f4m_142ac2c10 {
void FUN_142bee6f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2c10()
{
    FUN_142936bcc(FUN_142bee6f0);
}
}   // namespace f4m_142ac2c10

// @f4 0x142ac2c20
namespace f4m_142ac2c20 {
void FUN_142bee700();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2c20()
{
    FUN_142936bcc(FUN_142bee700);
}
}   // namespace f4m_142ac2c20

// @f4 0x142ac2c30
namespace f4m_142ac2c30 {
void FUN_142bee710();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2c30()
{
    FUN_142936bcc(FUN_142bee710);
}
}   // namespace f4m_142ac2c30

// @f4 0x142ac2c40
namespace f4m_142ac2c40 {
void FUN_142bee720();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142ac2c40()
{
    FUN_142936bcc(FUN_142bee720);
}
}   // namespace f4m_142ac2c40

// @f4 0x142ac2c50
namespace f4m_142ac2c50 {
extern float DAT_145adaef8;
extern float DAT_145adaf04;

void FUN_142ac2c50()
{
    DAT_145adaf04 = DAT_145adaef8 * 15.0f;
}
}   // namespace f4m_142ac2c50

// @f4 0x142ac2c70
namespace f4m_142ac2c70 {
extern float DAT_1438046d8;
extern float DAT_145adaef8;

void FUN_142ac2c70()
{
    DAT_145adaef8 = DAT_1438046d8;
}
}   // namespace f4m_142ac2c70

// @f4 0x142ac2c90
namespace f4m_142ac2c90 {
extern float DAT_145adaef8;
extern float DAT_142c4cd98;
extern float DAT_145adaf14;

void FUN_142ac2c90()
{
	DAT_145adaf14 = DAT_142c4cd98 * DAT_145adaef8;
}
}   // namespace f4m_142ac2c90

// @f4 0x142ac2cb0
namespace f4m_142ac2cb0 {
extern unsigned char DAT_145adaef0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ac2cb0()
{
	FUN_1414a5bf0(DAT_145adaef0, 0);
}
}   // namespace f4m_142ac2cb0

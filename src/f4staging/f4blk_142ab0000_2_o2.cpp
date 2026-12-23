// src/f4staging/f4blk_142ab0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x142ab2000
namespace f4m_142ab2000 {
extern float DAT_145ad4744;
extern float DAT_145ad4750;

void FUN_142ab2000()
{
    DAT_145ad4750 = DAT_145ad4744;
}
}   // namespace f4m_142ab2000

// @f4 0x142ab2020
namespace f4m_142ab2020 {
extern float DAT_145ad4738;
extern float DAT_145ad473c;

void FUN_142ab2020()
{
    DAT_145ad473c = DAT_145ad4738;
}
}   // namespace f4m_142ab2020

// @f4 0x142ab2040
namespace f4m_142ab2040 {
extern float DAT_145ad4738;
extern float DAT_145ad4740;

void FUN_142ab2040()
{
    DAT_145ad4740 = DAT_145ad4738;
}
}   // namespace f4m_142ab2040

// @f4 0x142ab2060
namespace f4m_142ab2060 {
extern float DAT_145ad474c;
extern float DAT_145ad4770;
extern float DAT_145ad4774;
extern float DAT_145ad4778;

// Fills three global settings from one at startup.
void FUN_142ab2060()
{
    DAT_145ad4770 = DAT_145ad474c;
    DAT_145ad4774 = DAT_145ad474c;
    DAT_145ad4778 = DAT_145ad474c;
}
}   // namespace f4m_142ab2060

// @f4 0x142ab2090
namespace f4m_142ab2090 {
extern float DAT_14379b2b4;
extern float DAT_145ad4760;
extern float DAT_145ad4764;
extern float DAT_145ad4768;

// Fills three global settings from one at startup.
void FUN_142ab2090()
{
    DAT_145ad4760 = DAT_14379b2b4;
    DAT_145ad4764 = DAT_14379b2b4;
    DAT_145ad4768 = DAT_14379b2b4;
}
}   // namespace f4m_142ab2090

// @f4 0x142ab20c0
namespace f4m_142ab20c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6900();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab20c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6900);
}
}   // namespace f4m_142ab20c0

// @f4 0x142ab20f0
namespace f4m_142ab20f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab20f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab20f0

// @f4 0x142ab2100
namespace f4m_142ab2100 {
void FUN_142936bcc(void (*)());
void FUN_142be6960();

void FUN_142ab2100()
{
    FUN_142936bcc(FUN_142be6960);
}
}   // namespace f4m_142ab2100

// @f4 0x142ab2110
namespace f4m_142ab2110 {
void FUN_142936bcc(void (*)());
void FUN_142be6970();

void FUN_142ab2110()
{
    FUN_142936bcc(FUN_142be6970);
}
}   // namespace f4m_142ab2110

// @f4 0x142ab2120
namespace f4m_142ab2120 {
void FUN_142936bcc(void (*)());
void FUN_142be6980();

void FUN_142ab2120()
{
    FUN_142936bcc(FUN_142be6980);
}
}   // namespace f4m_142ab2120

// @f4 0x142ab2130
namespace f4m_142ab2130 {
extern float DAT_145ad4788;
extern float DAT_145ad4794;

// Derives one global setting from another at startup.
void FUN_142ab2130()
{
    DAT_145ad4794 = DAT_145ad4788 * 15.0f;
}
}   // namespace f4m_142ab2130

// @f4 0x142ab2150
namespace f4m_142ab2150 {
extern float DAT_14379b310;
extern float DAT_145ad4788;

void FUN_142ab2150()
{
    DAT_145ad4788 = DAT_14379b310;
}
}   // namespace f4m_142ab2150

// @f4 0x142ab2170
namespace f4m_142ab2170 {
extern unsigned char DAT_145ad4780[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab2170()
{
	FUN_1414a5bf0(DAT_145ad4780, 0);
}
}   // namespace f4m_142ab2170

// @f4 0x142ab2180
namespace f4m_142ab2180 {
extern float DAT_14379b344;
extern float DAT_145ad479c;

// Derives one global setting from another at startup.
void FUN_142ab2180()
{
    DAT_145ad479c = 1.0f / DAT_14379b344;
}
}   // namespace f4m_142ab2180

// @f4 0x142ab21a0
namespace f4m_142ab21a0 {
extern float DAT_145ad4794;
extern float DAT_145ad4798;

void FUN_142ab21a0()
{
    DAT_145ad4798 = DAT_145ad4794;
}
}   // namespace f4m_142ab21a0

// @f4 0x142ab21c0
namespace f4m_142ab21c0 {
extern float DAT_145ad4788;
extern float DAT_145ad478c;

void FUN_142ab21c0()
{
    DAT_145ad478c = DAT_145ad4788;
}
}   // namespace f4m_142ab21c0

// @f4 0x142ab21e0
namespace f4m_142ab21e0 {
extern float DAT_145ad4788;
extern float DAT_145ad4790;

void FUN_142ab21e0()
{
    DAT_145ad4790 = DAT_145ad4788;
}
}   // namespace f4m_142ab21e0

// @f4 0x142ab2200
namespace f4m_142ab2200 {
extern float DAT_145ad479c;
extern float DAT_145ad47b0;
extern float DAT_145ad47b4;
extern float DAT_145ad47b8;

// Fills three global settings from one at startup.
void FUN_142ab2200()
{
    DAT_145ad47b0 = DAT_145ad479c;
    DAT_145ad47b4 = DAT_145ad479c;
    DAT_145ad47b8 = DAT_145ad479c;
}
}   // namespace f4m_142ab2200

// @f4 0x142ab2230
namespace f4m_142ab2230 {
extern float DAT_14379b344;
extern float DAT_145ad47a0;
extern float DAT_145ad47a4;
extern float DAT_145ad47a8;

// Fills three global settings from one at startup.
void FUN_142ab2230()
{
    DAT_145ad47a0 = DAT_14379b344;
    DAT_145ad47a4 = DAT_14379b344;
    DAT_145ad47a8 = DAT_14379b344;
}
}   // namespace f4m_142ab2230

// @f4 0x142ab2260
namespace f4m_142ab2260 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6990();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab2260() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6990);
}
}   // namespace f4m_142ab2260

// @f4 0x142ab2290
namespace f4m_142ab2290 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab2290()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab2290

// @f4 0x142ab22a0
namespace f4m_142ab22a0 {
void FUN_142936bcc(void (*)());
void FUN_142be69f0();

void FUN_142ab22a0()
{
    FUN_142936bcc(FUN_142be69f0);
}
}   // namespace f4m_142ab22a0

// @f4 0x142ab22b0
namespace f4m_142ab22b0 {
void FUN_142936bcc(void (*)());
void FUN_142be6a00();

void FUN_142ab22b0()
{
    FUN_142936bcc(FUN_142be6a00);
}
}   // namespace f4m_142ab22b0

// @f4 0x142ab22c0
namespace f4m_142ab22c0 {
void FUN_142936bcc(void (*)());
void FUN_142be6a10();

void FUN_142ab22c0()
{
    FUN_142936bcc(FUN_142be6a10);
}
}   // namespace f4m_142ab22c0

// @f4 0x142ab22d0
namespace f4m_142ab22d0 {
void FUN_142936bcc(void (*)());
void FUN_142be6a20();

void FUN_142ab22d0()
{
    FUN_142936bcc(FUN_142be6a20);
}
}   // namespace f4m_142ab22d0

// @f4 0x142ab22e0
namespace f4m_142ab22e0 {
void FUN_142936bcc(void (*)());
void FUN_142be6a30();

void FUN_142ab22e0()
{
    FUN_142936bcc(FUN_142be6a30);
}
}   // namespace f4m_142ab22e0

// @f4 0x142ab22f0
namespace f4m_142ab22f0 {
void FUN_142936bcc(void (*)());
void FUN_142be6a40();

void FUN_142ab22f0()
{
    FUN_142936bcc(FUN_142be6a40);
}
}   // namespace f4m_142ab22f0

// @f4 0x142ab2300
namespace f4m_142ab2300 {
extern float DAT_145ad47c8;
extern float DAT_145ad47d4;

// Derives one global setting from another at startup.
void FUN_142ab2300()
{
    DAT_145ad47d4 = DAT_145ad47c8 * 15.0f;
}
}   // namespace f4m_142ab2300

// @f4 0x142ab2320
namespace f4m_142ab2320 {
extern float DAT_14379b378;
extern float DAT_145ad47c8;

void FUN_142ab2320()
{
    DAT_145ad47c8 = DAT_14379b378;
}
}   // namespace f4m_142ab2320

// @f4 0x142ab2340
namespace f4m_142ab2340 {
extern unsigned char DAT_145ad47c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab2340()
{
	FUN_1414a5bf0(DAT_145ad47c0, 0);
}
}   // namespace f4m_142ab2340

// @f4 0x142ab23b0
namespace f4m_142ab23b0 {
extern float DAT_14379b3ac;
extern float DAT_145ad47dc;

// Derives one global setting from another at startup.
void FUN_142ab23b0()
{
    DAT_145ad47dc = 1.0f / DAT_14379b3ac;
}
}   // namespace f4m_142ab23b0

// @f4 0x142ab23d0
namespace f4m_142ab23d0 {
extern float DAT_145ad47d4;
extern float DAT_145ad47d8;

void FUN_142ab23d0()
{
    DAT_145ad47d8 = DAT_145ad47d4;
}
}   // namespace f4m_142ab23d0

// @f4 0x142ab23f0
namespace f4m_142ab23f0 {
extern float DAT_145ad47d4;
extern float DAT_145ad47e0;

void FUN_142ab23f0()
{
    DAT_145ad47e0 = DAT_145ad47d4;
}
}   // namespace f4m_142ab23f0

// @f4 0x142ab2410
namespace f4m_142ab2410 {
extern float DAT_145ad47c8;
extern float DAT_145ad47cc;

void FUN_142ab2410()
{
    DAT_145ad47cc = DAT_145ad47c8;
}
}   // namespace f4m_142ab2410

// @f4 0x142ab2430
namespace f4m_142ab2430 {
extern float DAT_145ad47c8;
extern float DAT_145ad47d0;

void FUN_142ab2430()
{
    DAT_145ad47d0 = DAT_145ad47c8;
}
}   // namespace f4m_142ab2430

// @f4 0x142ab2450
namespace f4m_142ab2450 {
// Static initializer: fills the global point at DAT_145ad4800 with the scalar at DAT_145ad47dc in all three components.

extern float DAT_145ad47dc;
extern NiPoint3 DAT_145ad4800;

void FUN_142ab2450()
{
	float value = DAT_145ad47dc;
	DAT_145ad4800.x = value;
	DAT_145ad4800.y = value;
	DAT_145ad4800.z = value;
}
}   // namespace f4m_142ab2450

// @f4 0x142ab2480
namespace f4m_142ab2480 {
extern float DAT_14379b3ac;
extern float DAT_145ad47f0;
extern float DAT_145ad47f4;
extern float DAT_145ad47f8;

// Fills three global settings from one at startup.
void FUN_142ab2480()
{
    DAT_145ad47f0 = DAT_14379b3ac;
    DAT_145ad47f4 = DAT_14379b3ac;
    DAT_145ad47f8 = DAT_14379b3ac;
}
}   // namespace f4m_142ab2480

// @f4 0x142ab24b0
namespace f4m_142ab24b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6a90();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab24b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6a90);
}
}   // namespace f4m_142ab24b0

// @f4 0x142ab24e0
namespace f4m_142ab24e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab24e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab24e0

// @f4 0x142ab24f0
namespace f4m_142ab24f0 {
void FUN_142936bcc(void (*)());
void FUN_142be6af0();

void FUN_142ab24f0()
{
    FUN_142936bcc(FUN_142be6af0);
}
}   // namespace f4m_142ab24f0

// @f4 0x142ab2500
namespace f4m_142ab2500 {
void FUN_142936bcc(void (*)());
void FUN_142be6b00();

void FUN_142ab2500()
{
    FUN_142936bcc(FUN_142be6b00);
}
}   // namespace f4m_142ab2500

// @f4 0x142ab2510
namespace f4m_142ab2510 {
void FUN_142936bcc(void (*)());
void FUN_142be6b10();

void FUN_142ab2510()
{
    FUN_142936bcc(FUN_142be6b10);
}
}   // namespace f4m_142ab2510

// @f4 0x142ab2520
namespace f4m_142ab2520 {
extern char DAT_142be6b20;
void FUN_142936bcc(void *object);

void FUN_142ab2520() { FUN_142936bcc(&DAT_142be6b20); }
}   // namespace f4m_142ab2520

// @f4 0x142ab2530
namespace f4m_142ab2530 {
extern float DAT_145ad4814;
extern float DAT_145ad4810;

// Derives one global setting from another at startup.
void FUN_142ab2530()
{
    DAT_145ad4810 = DAT_145ad4814 * 15.0f;
}
}   // namespace f4m_142ab2530

// @f4 0x142ab2550
namespace f4m_142ab2550 {
extern float DAT_14379b3f0;
extern float DAT_145ad4814;

void FUN_142ab2550()
{
    DAT_145ad4814 = DAT_14379b3f0;
}
}   // namespace f4m_142ab2550

// @f4 0x142ab2570
namespace f4m_142ab2570 {
extern unsigned char DAT_145ad4820[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab2570()
{
	FUN_1414a5bf0(DAT_145ad4820, 0);
}
}   // namespace f4m_142ab2570

// @f4 0x142ab2580
namespace f4m_142ab2580 {
extern float DAT_14379b424;
extern float DAT_145ad4830;

// Derives one global setting from another at startup.
void FUN_142ab2580()
{
    DAT_145ad4830 = 1.0f / DAT_14379b424;
}
}   // namespace f4m_142ab2580

// @f4 0x142ab25a0
namespace f4m_142ab25a0 {
extern float DAT_145ad4810;
extern float DAT_145ad482c;

void FUN_142ab25a0()
{
    DAT_145ad482c = DAT_145ad4810;
}
}   // namespace f4m_142ab25a0

// @f4 0x142ab25c0
namespace f4m_142ab25c0 {
extern float DAT_145ad4810;
extern float DAT_145ad4818;

void FUN_142ab25c0()
{
    DAT_145ad4818 = DAT_145ad4810;
}
}   // namespace f4m_142ab25c0

// @f4 0x142ab25e0
namespace f4m_142ab25e0 {
extern float DAT_145ad4814;
extern float DAT_145ad481c;

void FUN_142ab25e0()
{
    DAT_145ad481c = DAT_145ad4814;
}
}   // namespace f4m_142ab25e0

// @f4 0x142ab2600
namespace f4m_142ab2600 {
extern float DAT_145ad4814;
extern float DAT_145ad4828;

void FUN_142ab2600()
{
    DAT_145ad4828 = DAT_145ad4814;
}
}   // namespace f4m_142ab2600

// @f4 0x142ab2620
namespace f4m_142ab2620 {
extern float DAT_145ad4830;
extern float DAT_145ad4850;
extern float DAT_145ad4854;
extern float DAT_145ad4858;

// Fills three global settings from one at startup.
void FUN_142ab2620()
{
    DAT_145ad4850 = DAT_145ad4830;
    DAT_145ad4854 = DAT_145ad4830;
    DAT_145ad4858 = DAT_145ad4830;
}
}   // namespace f4m_142ab2620

// @f4 0x142ab2650
namespace f4m_142ab2650 {
extern float DAT_14379b424;
extern float DAT_145ad4840;
extern float DAT_145ad4844;
extern float DAT_145ad4848;

// Fills three global settings from one at startup.
void FUN_142ab2650()
{
    DAT_145ad4840 = DAT_14379b424;
    DAT_145ad4844 = DAT_14379b424;
    DAT_145ad4848 = DAT_14379b424;
}
}   // namespace f4m_142ab2650

// @f4 0x142ab2680
namespace f4m_142ab2680 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6c20();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab2680() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6c20);
}
}   // namespace f4m_142ab2680

// @f4 0x142ab26b0
namespace f4m_142ab26b0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab26b0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab26b0

// @f4 0x142ab26c0
namespace f4m_142ab26c0 {
void FUN_142936bcc(void (*)());
void FUN_142be6c80();

void FUN_142ab26c0()
{
    FUN_142936bcc(FUN_142be6c80);
}
}   // namespace f4m_142ab26c0

// @f4 0x142ab26d0
namespace f4m_142ab26d0 {
void FUN_142936bcc(void (*)());
void FUN_142be6c90();

void FUN_142ab26d0()
{
    FUN_142936bcc(FUN_142be6c90);
}
}   // namespace f4m_142ab26d0

// @f4 0x142ab26e0
namespace f4m_142ab26e0 {
void FUN_142936bcc(void (*)());
void FUN_142be6ca0();

void FUN_142ab26e0()
{
    FUN_142936bcc(FUN_142be6ca0);
}
}   // namespace f4m_142ab26e0

// @f4 0x142ab26f0
namespace f4m_142ab26f0 {
void FUN_142936bcc(void (*)());
void FUN_142be6cb0();

void FUN_142ab26f0()
{
    FUN_142936bcc(FUN_142be6cb0);
}
}   // namespace f4m_142ab26f0

// @f4 0x142ab2700
namespace f4m_142ab2700 {
extern unsigned char DAT_145ad48f0[];
extern unsigned char DAT_145ad4900[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142be6cc0();

void FUN_142ab2700()
{
    FUN_141b10fd0(DAT_145ad48f0);
    FUN_141b10d00(DAT_145ad4900);
    FUN_142936bcc(FUN_142be6cc0);
}
}   // namespace f4m_142ab2700

// @f4 0x142ab2730
namespace f4m_142ab2730 {
extern uint32_t DAT_145ad48ec;

void FUN_142ab2730()
{
    DAT_145ad48ec = 0;
}
}   // namespace f4m_142ab2730

// @f4 0x142ab2740
namespace f4m_142ab2740 {
extern float DAT_145ad48c8;
extern float DAT_145ad48d4;

// Derives one global setting from another at startup.
void FUN_142ab2740()
{
    DAT_145ad48d4 = DAT_145ad48c8 * 15.0f;
}
}   // namespace f4m_142ab2740

// @f4 0x142ab2760
namespace f4m_142ab2760 {
extern float DAT_14379b450;
extern float DAT_145ad48c8;

void FUN_142ab2760()
{
    DAT_145ad48c8 = DAT_14379b450;
}
}   // namespace f4m_142ab2760

// @f4 0x142ab2780
namespace f4m_142ab2780 {
extern unsigned char DAT_145ad48c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab2780()
{
	FUN_1414a5bf0(DAT_145ad48c0, 0);
}
}   // namespace f4m_142ab2780

// @f4 0x142ab2790
namespace f4m_142ab2790 {
extern float DAT_14379b484;
extern float DAT_145ad48dc;

// Derives one global setting from another at startup.
void FUN_142ab2790()
{
    DAT_145ad48dc = 1.0f / DAT_14379b484;
}
}   // namespace f4m_142ab2790

// @f4 0x142ab27b0
namespace f4m_142ab27b0 {
extern float DAT_145ad48d4;
extern float DAT_145ad48d8;

void FUN_142ab27b0()
{
    DAT_145ad48d8 = DAT_145ad48d4;
}
}   // namespace f4m_142ab27b0

// @f4 0x142ab27d0
namespace f4m_142ab27d0 {
extern float DAT_145ad48d4;
extern float DAT_145ad48e0;

void FUN_142ab27d0()
{
    DAT_145ad48e0 = DAT_145ad48d4;
}
}   // namespace f4m_142ab27d0

// @f4 0x142ab27f0
namespace f4m_142ab27f0 {
extern float DAT_145ad48c8;
extern float DAT_145ad48cc;

void FUN_142ab27f0()
{
    DAT_145ad48cc = DAT_145ad48c8;
}
}   // namespace f4m_142ab27f0

// @f4 0x142ab2810
namespace f4m_142ab2810 {
extern float DAT_145ad48c8;
extern float DAT_145ad48d0;

void FUN_142ab2810()
{
    DAT_145ad48d0 = DAT_145ad48c8;
}
}   // namespace f4m_142ab2810

// @f4 0x142ab2830
namespace f4m_142ab2830 {
extern float DAT_145ad48dc;
extern float DAT_145ad4920;
extern float DAT_145ad4924;
extern float DAT_145ad4928;

// Fills three global settings from one at startup.
void FUN_142ab2830()
{
    DAT_145ad4920 = DAT_145ad48dc;
    DAT_145ad4924 = DAT_145ad48dc;
    DAT_145ad4928 = DAT_145ad48dc;
}
}   // namespace f4m_142ab2830

// @f4 0x142ab2860
namespace f4m_142ab2860 {
extern float DAT_14379b484;
extern float DAT_145ad4910;
extern float DAT_145ad4914;
extern float DAT_145ad4918;

// Fills three global settings from one at startup.
void FUN_142ab2860()
{
    DAT_145ad4910 = DAT_14379b484;
    DAT_145ad4914 = DAT_14379b484;
    DAT_145ad4918 = DAT_14379b484;
}
}   // namespace f4m_142ab2860

// @f4 0x142ab2890
namespace f4m_142ab2890 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6d40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab2890() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6d40);
}
}   // namespace f4m_142ab2890

// @f4 0x142ab28c0
namespace f4m_142ab28c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6da0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab28c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6da0);
}
}   // namespace f4m_142ab28c0

// @f4 0x142ab28f0
namespace f4m_142ab28f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab28f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab28f0

// @f4 0x142ab2900
namespace f4m_142ab2900 {
void FUN_142936bcc(void (*)());
void FUN_142be6e00();

void FUN_142ab2900()
{
    FUN_142936bcc(FUN_142be6e00);
}
}   // namespace f4m_142ab2900

// @f4 0x142ab2910
namespace f4m_142ab2910 {
void FUN_142936bcc(void (*)());
void FUN_142be6e10();

void FUN_142ab2910()
{
    FUN_142936bcc(FUN_142be6e10);
}
}   // namespace f4m_142ab2910

// @f4 0x142ab2920
namespace f4m_142ab2920 {
void FUN_142936bcc(void (*)());
void FUN_142be6e20();

void FUN_142ab2920()
{
    FUN_142936bcc(FUN_142be6e20);
}
}   // namespace f4m_142ab2920

// @f4 0x142ab2930
namespace f4m_142ab2930 {
void FUN_142936bcc(void (*)());
void FUN_142be6e30();

void FUN_142ab2930()
{
    FUN_142936bcc(FUN_142be6e30);
}
}   // namespace f4m_142ab2930

// @f4 0x142ab2940
namespace f4m_142ab2940 {
extern float DAT_145ad493c;
extern float DAT_145ad4938;

// Derives one global setting from another at startup.
void FUN_142ab2940()
{
    DAT_145ad4938 = DAT_145ad493c * 15.0f;
}
}   // namespace f4m_142ab2940

// @f4 0x142ab2960
namespace f4m_142ab2960 {
extern float DAT_14379b500;
extern float DAT_145ad493c;

void FUN_142ab2960()
{
    DAT_145ad493c = DAT_14379b500;
}
}   // namespace f4m_142ab2960

// @f4 0x142ab2980
namespace f4m_142ab2980 {
extern unsigned char DAT_145ad4948[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab2980()
{
	FUN_1414a5bf0(DAT_145ad4948, 0);
}
}   // namespace f4m_142ab2980

// @f4 0x142ab2990
namespace f4m_142ab2990 {
extern float DAT_14379b534;
extern float DAT_145ad4958;

// Derives one global setting from another at startup.
void FUN_142ab2990()
{
    DAT_145ad4958 = 1.0f / DAT_14379b534;
}
}   // namespace f4m_142ab2990

// @f4 0x142ab29b0
namespace f4m_142ab29b0 {
extern float DAT_145ad4938;
extern float DAT_145ad4954;

void FUN_142ab29b0()
{
    DAT_145ad4954 = DAT_145ad4938;
}
}   // namespace f4m_142ab29b0

// @f4 0x142ab29d0
namespace f4m_142ab29d0 {
extern float DAT_145ad4938;
extern float DAT_145ad4940;

void FUN_142ab29d0()
{
    DAT_145ad4940 = DAT_145ad4938;
}
}   // namespace f4m_142ab29d0

// @f4 0x142ab29f0
namespace f4m_142ab29f0 {
extern float DAT_145ad493c;
extern float DAT_145ad4944;

void FUN_142ab29f0()
{
    DAT_145ad4944 = DAT_145ad493c;
}
}   // namespace f4m_142ab29f0

// @f4 0x142ab2a10
namespace f4m_142ab2a10 {
extern float DAT_145ad493c;
extern float DAT_145ad4950;

void FUN_142ab2a10()
{
    DAT_145ad4950 = DAT_145ad493c;
}
}   // namespace f4m_142ab2a10

// @f4 0x142ab2a30
namespace f4m_142ab2a30 {
extern float DAT_145ad4958;
extern float DAT_145ad4970;
extern float DAT_145ad4974;
extern float DAT_145ad4978;

// Fills three global settings from one at startup.
void FUN_142ab2a30()
{
    DAT_145ad4970 = DAT_145ad4958;
    DAT_145ad4974 = DAT_145ad4958;
    DAT_145ad4978 = DAT_145ad4958;
}
}   // namespace f4m_142ab2a30

// @f4 0x142ab2a60
namespace f4m_142ab2a60 {
extern float DAT_14379b534;
extern float DAT_145ad4960;
extern float DAT_145ad4964;
extern float DAT_145ad4968;

// Fills three global settings from one at startup.
void FUN_142ab2a60()
{
    DAT_145ad4960 = DAT_14379b534;
    DAT_145ad4964 = DAT_14379b534;
    DAT_145ad4968 = DAT_14379b534;
}
}   // namespace f4m_142ab2a60

// @f4 0x142ab2a90
namespace f4m_142ab2a90 {
extern unsigned char DAT_1438cd038[];
void FUN_142be6e40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab2a90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be6e40);
}
}   // namespace f4m_142ab2a90

// @f4 0x142ab2ac0
namespace f4m_142ab2ac0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab2ac0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab2ac0

// @f4 0x142ab2ad0
namespace f4m_142ab2ad0 {
void FUN_142936bcc(void (*)());
void FUN_142be6ea0();

void FUN_142ab2ad0()
{
    FUN_142936bcc(FUN_142be6ea0);
}
}   // namespace f4m_142ab2ad0

// @f4 0x142ab2ae0
namespace f4m_142ab2ae0 {
void FUN_142936bcc(void (*)());
void FUN_142be6eb0();

void FUN_142ab2ae0()
{
    FUN_142936bcc(FUN_142be6eb0);
}
}   // namespace f4m_142ab2ae0

// @f4 0x142ab2af0
namespace f4m_142ab2af0 {
void FUN_142936bcc(void (*)());
void FUN_142be6ec0();

void FUN_142ab2af0()
{
    FUN_142936bcc(FUN_142be6ec0);
}
}   // namespace f4m_142ab2af0

// @f4 0x142ab2b00
namespace f4m_142ab2b00 {
void FUN_142936bcc(void (*)());
void FUN_142be6ed0();

void FUN_142ab2b00()
{
    FUN_142936bcc(FUN_142be6ed0);
}
}   // namespace f4m_142ab2b00

// @f4 0x142ab2b10
namespace f4m_142ab2b10 {
extern float DAT_145ad4988;
extern float DAT_145ad4994;

// Derives one global setting from another at startup.
void FUN_142ab2b10()
{
    DAT_145ad4994 = DAT_145ad4988 * 15.0f;
}
}   // namespace f4m_142ab2b10

// @f4 0x142ab2b30
namespace f4m_142ab2b30 {
extern float DAT_14379b570;
extern float DAT_145ad4988;

void FUN_142ab2b30()
{
    DAT_145ad4988 = DAT_14379b570;
}
}   // namespace f4m_142ab2b30

// @f4 0x142ab2b50
namespace f4m_142ab2b50 {
extern unsigned char DAT_145ad4980[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab2b50()
{
	FUN_1414a5bf0(DAT_145ad4980, 0);
}
}   // namespace f4m_142ab2b50

// @f4 0x142ab2b60
namespace f4m_142ab2b60 {
extern float DAT_14379b5a4;
extern float DAT_145ad499c;

// Derives one global setting from another at startup.
void FUN_142ab2b60()
{
    DAT_145ad499c = 1.0f / DAT_14379b5a4;
}
}   // namespace f4m_142ab2b60

// @f4 0x142ab2fe0
namespace f4m_142ab2fe0 {
extern float DAT_145ad4994;
extern float DAT_145ad4998;

void FUN_142ab2fe0()
{
    DAT_145ad4998 = DAT_145ad4994;
}
}   // namespace f4m_142ab2fe0

// src/f4staging/f4blk_142ab0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ab5000
namespace f4m_142ab5000 {
extern unsigned char DAT_1438cd038[];
void FUN_142be8730();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab5000() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be8730);
}
}   // namespace f4m_142ab5000

// @f4 0x142ab5030
namespace f4m_142ab5030 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab5030()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab5030

// @f4 0x142ab5040
namespace f4m_142ab5040 {
void FUN_142936bcc(void (*)());
void FUN_142be8790();

void FUN_142ab5040()
{
    FUN_142936bcc(FUN_142be8790);
}
}   // namespace f4m_142ab5040

// @f4 0x142ab5050
namespace f4m_142ab5050 {
void FUN_142936bcc(void (*)());
void FUN_142be87a0();

void FUN_142ab5050()
{
    FUN_142936bcc(FUN_142be87a0);
}
}   // namespace f4m_142ab5050

// @f4 0x142ab5060
namespace f4m_142ab5060 {
void FUN_142936bcc(void (*)());
void FUN_142be87b0();

void FUN_142ab5060()
{
    FUN_142936bcc(FUN_142be87b0);
}
}   // namespace f4m_142ab5060

// @f4 0x142ab5070
namespace f4m_142ab5070 {
void FUN_142936bcc(void (*)());
void FUN_142be87c0();

void FUN_142ab5070()
{
    FUN_142936bcc(FUN_142be87c0);
}
}   // namespace f4m_142ab5070

// @f4 0x142ab5080
namespace f4m_142ab5080 {
void FUN_142936bcc(void (*)());
void FUN_142be87d0();

void FUN_142ab5080()
{
    FUN_142936bcc(FUN_142be87d0);
}
}   // namespace f4m_142ab5080

// @f4 0x142ab5090
namespace f4m_142ab5090 {
extern float DAT_145ad6d20;
extern float DAT_145ad6d2c;

// Derives one global setting from another at startup.
void FUN_142ab5090()
{
    DAT_145ad6d2c = DAT_145ad6d20 * 15.0f;
}
}   // namespace f4m_142ab5090

// @f4 0x142ab50b0
namespace f4m_142ab50b0 {
extern float DAT_1437b2c60;
extern float DAT_145ad6d20;

void FUN_142ab50b0()
{
    DAT_145ad6d20 = DAT_1437b2c60;
}
}   // namespace f4m_142ab50b0

// @f4 0x142ab50d0
namespace f4m_142ab50d0 {
extern unsigned char DAT_145ad6d38[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab50d0()
{
	FUN_1414a5bf0(DAT_145ad6d38, 0);
}
}   // namespace f4m_142ab50d0

// @f4 0x142ab50e0
namespace f4m_142ab50e0 {
extern float DAT_1437b2c94;
extern float DAT_145ad6d34;

// Derives one global setting from another at startup.
void FUN_142ab50e0()
{
    DAT_145ad6d34 = 1.0f / DAT_1437b2c94;
}
}   // namespace f4m_142ab50e0

// @f4 0x142ab5100
namespace f4m_142ab5100 {
extern float DAT_145ad6d2c;
extern float DAT_145ad6d30;

void FUN_142ab5100()
{
    DAT_145ad6d30 = DAT_145ad6d2c;
}
}   // namespace f4m_142ab5100

// @f4 0x142ab5120
namespace f4m_142ab5120 {
extern float DAT_145ad6d20;
extern float DAT_145ad6d24;

void FUN_142ab5120()
{
    DAT_145ad6d24 = DAT_145ad6d20;
}
}   // namespace f4m_142ab5120

// @f4 0x142ab5140
namespace f4m_142ab5140 {
extern float DAT_145ad6d20;
extern float DAT_145ad6d28;

void FUN_142ab5140()
{
    DAT_145ad6d28 = DAT_145ad6d20;
}
}   // namespace f4m_142ab5140

// @f4 0x142ab5160
namespace f4m_142ab5160 {
extern float DAT_145ad6d34;
extern float DAT_145ad6d50;
extern float DAT_145ad6d54;
extern float DAT_145ad6d58;

// Fills three global settings from one at startup.
void FUN_142ab5160()
{
    DAT_145ad6d50 = DAT_145ad6d34;
    DAT_145ad6d54 = DAT_145ad6d34;
    DAT_145ad6d58 = DAT_145ad6d34;
}
}   // namespace f4m_142ab5160

// @f4 0x142ab5190
namespace f4m_142ab5190 {
extern float DAT_1437b2c94;
extern float DAT_145ad6d40;
extern float DAT_145ad6d44;
extern float DAT_145ad6d48;

// Fills three global settings from one at startup.
void FUN_142ab5190()
{
    DAT_145ad6d40 = DAT_1437b2c94;
    DAT_145ad6d44 = DAT_1437b2c94;
    DAT_145ad6d48 = DAT_1437b2c94;
}
}   // namespace f4m_142ab5190

// @f4 0x142ab51c0
namespace f4m_142ab51c0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be87e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab51c0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be87e0);
}
}   // namespace f4m_142ab51c0

// @f4 0x142ab51f0
namespace f4m_142ab51f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab51f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab51f0

// @f4 0x142ab5200
namespace f4m_142ab5200 {
void FUN_142936bcc(void (*)());
void FUN_142be8840();

void FUN_142ab5200()
{
    FUN_142936bcc(FUN_142be8840);
}
}   // namespace f4m_142ab5200

// @f4 0x142ab5210
namespace f4m_142ab5210 {
void FUN_142936bcc(void (*)());
void FUN_142be8850();

void FUN_142ab5210()
{
    FUN_142936bcc(FUN_142be8850);
}
}   // namespace f4m_142ab5210

// @f4 0x142ab5220
namespace f4m_142ab5220 {
void FUN_142936bcc(void (*)());
void FUN_142be8860();

void FUN_142ab5220()
{
    FUN_142936bcc(FUN_142be8860);
}
}   // namespace f4m_142ab5220

// @f4 0x142ab5230
namespace f4m_142ab5230 {
void FUN_142936bcc(void (*)());
void FUN_142be8870();

void FUN_142ab5230()
{
    FUN_142936bcc(FUN_142be8870);
}
}   // namespace f4m_142ab5230

// @f4 0x142ab5240
namespace f4m_142ab5240 {
void FUN_142936bcc(void (*)());
void FUN_142be8880();

void FUN_142ab5240()
{
    FUN_142936bcc(FUN_142be8880);
}
}   // namespace f4m_142ab5240

// @f4 0x142ab5250
namespace f4m_142ab5250 {
extern float DAT_145ad6d6c;
extern float DAT_145ad6d78;

// Derives one global setting from another at startup.
void FUN_142ab5250()
{
    DAT_145ad6d78 = DAT_145ad6d6c * 15.0f;
}
}   // namespace f4m_142ab5250

// @f4 0x142ab5270
namespace f4m_142ab5270 {
extern float DAT_1437b2cc8;
extern float DAT_145ad6d6c;

void FUN_142ab5270()
{
    DAT_145ad6d6c = DAT_1437b2cc8;
}
}   // namespace f4m_142ab5270

// @f4 0x142ab5290
namespace f4m_142ab5290 {
extern unsigned char DAT_145ad6d60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab5290()
{
	FUN_1414a5bf0(DAT_145ad6d60, 0);
}
}   // namespace f4m_142ab5290

// @f4 0x142ab52a0
namespace f4m_142ab52a0 {
extern float DAT_1437b2cd0;
extern float DAT_145ad6d68;

// Derives one global setting from another at startup.
void FUN_142ab52a0()
{
    DAT_145ad6d68 = 1.0f / DAT_1437b2cd0;
}
}   // namespace f4m_142ab52a0

// @f4 0x142ab52c0
namespace f4m_142ab52c0 {
extern float DAT_145ad6d78;
extern float DAT_145ad6d7c;

void FUN_142ab52c0()
{
    DAT_145ad6d7c = DAT_145ad6d78;
}
}   // namespace f4m_142ab52c0

// @f4 0x142ab52e0
namespace f4m_142ab52e0 {
extern float DAT_145ad6d6c;
extern float DAT_145ad6d70;

void FUN_142ab52e0()
{
    DAT_145ad6d70 = DAT_145ad6d6c;
}
}   // namespace f4m_142ab52e0

// @f4 0x142ab5300
namespace f4m_142ab5300 {
extern float DAT_145ad6d6c;
extern float DAT_145ad6d74;

void FUN_142ab5300()
{
    DAT_145ad6d74 = DAT_145ad6d6c;
}
}   // namespace f4m_142ab5300

// @f4 0x142ab5320
namespace f4m_142ab5320 {
extern float DAT_145ad6d68;
extern float DAT_145ad6d90;
extern float DAT_145ad6d94;
extern float DAT_145ad6d98;

// Fills three global settings from one at startup.
void FUN_142ab5320()
{
    DAT_145ad6d90 = DAT_145ad6d68;
    DAT_145ad6d94 = DAT_145ad6d68;
    DAT_145ad6d98 = DAT_145ad6d68;
}
}   // namespace f4m_142ab5320

// @f4 0x142ab5350
namespace f4m_142ab5350 {
extern float DAT_1437b2cd0;
extern float DAT_145ad6d80;
extern float DAT_145ad6d84;
extern float DAT_145ad6d88;

// Fills three global settings from one at startup.
void FUN_142ab5350()
{
    DAT_145ad6d80 = DAT_1437b2cd0;
    DAT_145ad6d84 = DAT_1437b2cd0;
    DAT_145ad6d88 = DAT_1437b2cd0;
}
}   // namespace f4m_142ab5350

// @f4 0x142ab5380
namespace f4m_142ab5380 {
extern unsigned char DAT_1438cd038[];
void FUN_142be8890();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab5380() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be8890);
}
}   // namespace f4m_142ab5380

// @f4 0x142ab53b0
namespace f4m_142ab53b0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab53b0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab53b0

// @f4 0x142ab53c0
namespace f4m_142ab53c0 {
void FUN_142936bcc(void (*)());
void FUN_142be88f0();

void FUN_142ab53c0()
{
    FUN_142936bcc(FUN_142be88f0);
}
}   // namespace f4m_142ab53c0

// @f4 0x142ab53d0
namespace f4m_142ab53d0 {
void FUN_142936bcc(void (*)());
void FUN_142be8900();

void FUN_142ab53d0()
{
    FUN_142936bcc(FUN_142be8900);
}
}   // namespace f4m_142ab53d0

// @f4 0x142ab53e0
namespace f4m_142ab53e0 {
void FUN_142936bcc(void (*)());
void FUN_142be8910();

void FUN_142ab53e0()
{
    FUN_142936bcc(FUN_142be8910);
}
}   // namespace f4m_142ab53e0

// @f4 0x142ab53f0
namespace f4m_142ab53f0 {
void FUN_142936bcc(void (*)());
void FUN_142be8920();

void FUN_142ab53f0()
{
    FUN_142936bcc(FUN_142be8920);
}
}   // namespace f4m_142ab53f0

// @f4 0x142ab5400
namespace f4m_142ab5400 {
void FUN_142936bcc(void (*)());
void FUN_142be8930();

void FUN_142ab5400()
{
    FUN_142936bcc(FUN_142be8930);
}
}   // namespace f4m_142ab5400

// @f4 0x142ab5410
namespace f4m_142ab5410 {
void FUN_142936bcc(void (*)());
void FUN_142be8940();

void FUN_142ab5410()
{
    FUN_142936bcc(FUN_142be8940);
}
}   // namespace f4m_142ab5410

// @f4 0x142ab5420
namespace f4m_142ab5420 {
extern float DAT_145ad6db4;
extern float DAT_145ad6dc8;

// Derives one global setting from another at startup.
void FUN_142ab5420()
{
    DAT_145ad6dc8 = DAT_145ad6db4 * 15.0f;
}
}   // namespace f4m_142ab5420

// @f4 0x142ab5440
namespace f4m_142ab5440 {
extern float DAT_1437b2d30;
extern float DAT_145ad6db4;

void FUN_142ab5440()
{
    DAT_145ad6db4 = DAT_1437b2d30;
}
}   // namespace f4m_142ab5440

// @f4 0x142ab5460
namespace f4m_142ab5460 {
extern unsigned char DAT_145ad6db8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab5460()
{
	FUN_1414a5bf0(DAT_145ad6db8, 0);
}
}   // namespace f4m_142ab5460

// @f4 0x142ab54d0
namespace f4m_142ab54d0 {
extern float DAT_1437b2d64;
extern float DAT_145ad6dd0;

// Derives one global setting from another at startup.
void FUN_142ab54d0()
{
    DAT_145ad6dd0 = 1.0f / DAT_1437b2d64;
}
}   // namespace f4m_142ab54d0

// @f4 0x142ab54f0
namespace f4m_142ab54f0 {
extern float DAT_145ad6dc8;
extern float DAT_145ad6dcc;

void FUN_142ab54f0()
{
    DAT_145ad6dcc = DAT_145ad6dc8;
}
}   // namespace f4m_142ab54f0

// @f4 0x142ab5510
namespace f4m_142ab5510 {
extern float DAT_145ad6db4;
extern float DAT_145ad6dc0;

void FUN_142ab5510()
{
    DAT_145ad6dc0 = DAT_145ad6db4;
}
}   // namespace f4m_142ab5510

// @f4 0x142ab5530
namespace f4m_142ab5530 {
extern float DAT_145ad6db4;
extern float DAT_145ad6dc4;

void FUN_142ab5530()
{
    DAT_145ad6dc4 = DAT_145ad6db4;
}
}   // namespace f4m_142ab5530

// @f4 0x142ab5550
namespace f4m_142ab5550 {
extern float DAT_145ad6dd0;
extern float DAT_145ad6df0;
extern float DAT_145ad6df4;
extern float DAT_145ad6df8;

// Fills three global settings from one at startup.
void FUN_142ab5550()
{
    DAT_145ad6df0 = DAT_145ad6dd0;
    DAT_145ad6df4 = DAT_145ad6dd0;
    DAT_145ad6df8 = DAT_145ad6dd0;
}
}   // namespace f4m_142ab5550

// @f4 0x142ab5580
namespace f4m_142ab5580 {
extern float DAT_1437b2d64;
extern float DAT_145ad6de0;
extern float DAT_145ad6de4;
extern float DAT_145ad6de8;

// Fills three global settings from one at startup.
void FUN_142ab5580()
{
    DAT_145ad6de0 = DAT_1437b2d64;
    DAT_145ad6de4 = DAT_1437b2d64;
    DAT_145ad6de8 = DAT_1437b2d64;
}
}   // namespace f4m_142ab5580

// @f4 0x142ab55b0
namespace f4m_142ab55b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142be8990();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab55b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be8990);
}
}   // namespace f4m_142ab55b0

// @f4 0x142ab55e0
namespace f4m_142ab55e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab55e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab55e0

// @f4 0x142ab55f0
namespace f4m_142ab55f0 {
void FUN_142936bcc(void (*)());
void FUN_142be89f0();

void FUN_142ab55f0()
{
    FUN_142936bcc(FUN_142be89f0);
}
}   // namespace f4m_142ab55f0

// @f4 0x142ab5600
namespace f4m_142ab5600 {
void FUN_142936bcc(void (*)());
void FUN_142be8a00();

void FUN_142ab5600()
{
    FUN_142936bcc(FUN_142be8a00);
}
}   // namespace f4m_142ab5600

// @f4 0x142ab5610
namespace f4m_142ab5610 {
void FUN_142936bcc(void (*)());
void FUN_142be8a10();

void FUN_142ab5610()
{
    FUN_142936bcc(FUN_142be8a10);
}
}   // namespace f4m_142ab5610

// @f4 0x142ab5620
namespace f4m_142ab5620 {
void FUN_142936bcc(void (*)());
void FUN_142be8a20();

void FUN_142ab5620()
{
    FUN_142936bcc(FUN_142be8a20);
}
}   // namespace f4m_142ab5620

// @f4 0x142ab5630
namespace f4m_142ab5630 {
extern float DAT_145ad6e0c;
extern float DAT_145ad6e18;

// Derives one global setting from another at startup.
void FUN_142ab5630()
{
    DAT_145ad6e18 = DAT_145ad6e0c * 15.0f;
}
}   // namespace f4m_142ab5630

// @f4 0x142ab5650
namespace f4m_142ab5650 {
extern float DAT_1437b2d90;
extern float DAT_145ad6e0c;

void FUN_142ab5650()
{
    DAT_145ad6e0c = DAT_1437b2d90;
}
}   // namespace f4m_142ab5650

// @f4 0x142ab5670
namespace f4m_142ab5670 {
extern unsigned char DAT_145ad6e00[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab5670()
{
	FUN_1414a5bf0(DAT_145ad6e00, 0);
}
}   // namespace f4m_142ab5670

// @f4 0x142ab5680
namespace f4m_142ab5680 {
extern float DAT_1437b2d98;
extern float DAT_145ad6e08;

// Derives one global setting from another at startup.
void FUN_142ab5680()
{
    DAT_145ad6e08 = 1.0f / DAT_1437b2d98;
}
}   // namespace f4m_142ab5680

// @f4 0x142ab56a0
namespace f4m_142ab56a0 {
extern float DAT_145ad6e18;
extern float DAT_145ad6e1c;

void FUN_142ab56a0()
{
    DAT_145ad6e1c = DAT_145ad6e18;
}
}   // namespace f4m_142ab56a0

// @f4 0x142ab56c0
namespace f4m_142ab56c0 {
extern float DAT_145ad6e18;
extern float DAT_145ad6e20;

void FUN_142ab56c0()
{
    DAT_145ad6e20 = DAT_145ad6e18;
}
}   // namespace f4m_142ab56c0

// @f4 0x142ab56e0
namespace f4m_142ab56e0 {
extern float DAT_145ad6e0c;
extern float DAT_145ad6e10;

void FUN_142ab56e0()
{
    DAT_145ad6e10 = DAT_145ad6e0c;
}
}   // namespace f4m_142ab56e0

// @f4 0x142ab5700
namespace f4m_142ab5700 {
extern float DAT_145ad6e0c;
extern float DAT_145ad6e14;

void FUN_142ab5700()
{
    DAT_145ad6e14 = DAT_145ad6e0c;
}
}   // namespace f4m_142ab5700

// @f4 0x142ab5720
namespace f4m_142ab5720 {
extern float DAT_145ad6e08;
extern float DAT_145ad6e40;
extern float DAT_145ad6e44;
extern float DAT_145ad6e48;

// Fills three global settings from one at startup.
void FUN_142ab5720()
{
    DAT_145ad6e40 = DAT_145ad6e08;
    DAT_145ad6e44 = DAT_145ad6e08;
    DAT_145ad6e48 = DAT_145ad6e08;
}
}   // namespace f4m_142ab5720

// @f4 0x142ab5750
namespace f4m_142ab5750 {
extern float DAT_1437b2d98;
extern float DAT_145ad6e30;
extern float DAT_145ad6e34;
extern float DAT_145ad6e38;

// Fills three global settings from one at startup.
void FUN_142ab5750()
{
    DAT_145ad6e30 = DAT_1437b2d98;
    DAT_145ad6e34 = DAT_1437b2d98;
    DAT_145ad6e38 = DAT_1437b2d98;
}
}   // namespace f4m_142ab5750

// @f4 0x142ab5780
namespace f4m_142ab5780 {
extern unsigned char DAT_1438cd038[];
void FUN_142be8a30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab5780() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be8a30);
}
}   // namespace f4m_142ab5780

// @f4 0x142ab57b0
namespace f4m_142ab57b0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab57b0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab57b0

// @f4 0x142ab57c0
namespace f4m_142ab57c0 {
void FUN_142936bcc(void (*)());
void FUN_142be8a90();

void FUN_142ab57c0()
{
    FUN_142936bcc(FUN_142be8a90);
}
}   // namespace f4m_142ab57c0

// @f4 0x142ab57d0
namespace f4m_142ab57d0 {
void FUN_142936bcc(void (*)());
void FUN_142be8aa0();

void FUN_142ab57d0()
{
    FUN_142936bcc(FUN_142be8aa0);
}
}   // namespace f4m_142ab57d0

// @f4 0x142ab57e0
namespace f4m_142ab57e0 {
void FUN_142936bcc(void (*)());
void FUN_142be8ab0();

void FUN_142ab57e0()
{
    FUN_142936bcc(FUN_142be8ab0);
}
}   // namespace f4m_142ab57e0

// @f4 0x142ab57f0
namespace f4m_142ab57f0 {
void FUN_142936bcc(void (*)());
void FUN_142be8ac0();

void FUN_142ab57f0()
{
    FUN_142936bcc(FUN_142be8ac0);
}
}   // namespace f4m_142ab57f0

// @f4 0x142ab5800
namespace f4m_142ab5800 {
void FUN_142936bcc(void (*)());
void FUN_142be8ad0();

void FUN_142ab5800()
{
    FUN_142936bcc(FUN_142be8ad0);
}
}   // namespace f4m_142ab5800

// @f4 0x142ab5810
namespace f4m_142ab5810 {
void FUN_142936bcc(void (*)());
void FUN_142be8ae0();

void FUN_142ab5810()
{
    FUN_142936bcc(FUN_142be8ae0);
}
}   // namespace f4m_142ab5810

// @f4 0x142ab5820
namespace f4m_142ab5820 {
extern float DAT_145ad6e60;
extern float DAT_145ad6e5c;

// Derives one global setting from another at startup.
void FUN_142ab5820()
{
    DAT_145ad6e5c = DAT_145ad6e60 * 15.0f;
}
}   // namespace f4m_142ab5820

// @f4 0x142ab5840
namespace f4m_142ab5840 {
extern float DAT_1437b2dd0;
extern float DAT_145ad6e60;

void FUN_142ab5840()
{
    DAT_145ad6e60 = DAT_1437b2dd0;
}
}   // namespace f4m_142ab5840

// @f4 0x142ab5860
namespace f4m_142ab5860 {
extern float DAT_145ad6e60;
extern float DAT_145ad6e74;

// Derives one global setting from another at startup.
void FUN_142ab5860()
{
    DAT_145ad6e74 = DAT_145ad6e60 * 45.0f;
}
}   // namespace f4m_142ab5860

// @f4 0x142ab5880
namespace f4m_142ab5880 {
extern unsigned char DAT_145ad6e50[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab5880()
{
	FUN_1414a5bf0(DAT_145ad6e50, 0);
}
}   // namespace f4m_142ab5880

// @f4 0x142ab5890
namespace f4m_142ab5890 {
extern float DAT_1437b2dd8;
extern float DAT_145ad6e58;

// Derives one global setting from another at startup.
void FUN_142ab5890()
{
    DAT_145ad6e58 = 1.0f / DAT_1437b2dd8;
}
}   // namespace f4m_142ab5890

// @f4 0x142ab58b0
namespace f4m_142ab58b0 {
extern float DAT_145ad6e5c;
extern float DAT_145ad6e70;

void FUN_142ab58b0()
{
    DAT_145ad6e70 = DAT_145ad6e5c;
}
}   // namespace f4m_142ab58b0

// @f4 0x142ab58d0
namespace f4m_142ab58d0 {
extern float DAT_145ad6e5c;
extern float DAT_145ad6e64;

void FUN_142ab58d0()
{
    DAT_145ad6e64 = DAT_145ad6e5c;
}
}   // namespace f4m_142ab58d0

// @f4 0x142ab58f0
namespace f4m_142ab58f0 {
extern float DAT_145ad6e60;
extern float DAT_145ad6e68;

void FUN_142ab58f0()
{
    DAT_145ad6e68 = DAT_145ad6e60;
}
}   // namespace f4m_142ab58f0

// @f4 0x142ab5910
namespace f4m_142ab5910 {
extern float DAT_145ad6e60;
extern float DAT_145ad6e6c;

void FUN_142ab5910()
{
    DAT_145ad6e6c = DAT_145ad6e60;
}
}   // namespace f4m_142ab5910

// @f4 0x142ab5930
namespace f4m_142ab5930 {
extern float DAT_145ad6e58;
extern float DAT_145ad6e90;
extern float DAT_145ad6e94;
extern float DAT_145ad6e98;

// Fills three global settings from one at startup.
void FUN_142ab5930()
{
    DAT_145ad6e90 = DAT_145ad6e58;
    DAT_145ad6e94 = DAT_145ad6e58;
    DAT_145ad6e98 = DAT_145ad6e58;
}
}   // namespace f4m_142ab5930

// @f4 0x142ab5960
namespace f4m_142ab5960 {
extern float DAT_1437b2dd8;
extern float DAT_145ad6e80;
extern float DAT_145ad6e84;
extern float DAT_145ad6e88;

// Fills three global settings from one at startup.
void FUN_142ab5960()
{
    DAT_145ad6e80 = DAT_1437b2dd8;
    DAT_145ad6e84 = DAT_1437b2dd8;
    DAT_145ad6e88 = DAT_1437b2dd8;
}
}   // namespace f4m_142ab5960

// @f4 0x142ab5990
namespace f4m_142ab5990 {
extern unsigned char DAT_1438cd038[];
void FUN_142be8af0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab5990() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be8af0);
}
}   // namespace f4m_142ab5990

// @f4 0x142ab59c0
namespace f4m_142ab59c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab59c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab59c0

// @f4 0x142ab59d0
namespace f4m_142ab59d0 {
void FUN_142936bcc(void (*)());
void FUN_142be8b50();

void FUN_142ab59d0()
{
    FUN_142936bcc(FUN_142be8b50);
}
}   // namespace f4m_142ab59d0

// @f4 0x142ab59e0
namespace f4m_142ab59e0 {
extern char DAT_142be8b60;
void FUN_142936bcc(void *object);

void FUN_142ab59e0() { FUN_142936bcc(&DAT_142be8b60); }
}   // namespace f4m_142ab59e0

// @f4 0x142ab59f0
namespace f4m_142ab59f0 {
void FUN_142936bcc(void (*)());
void FUN_142be8b70();

void FUN_142ab59f0()
{
    FUN_142936bcc(FUN_142be8b70);
}
}   // namespace f4m_142ab59f0

// @f4 0x142ab5a00
namespace f4m_142ab5a00 {
void FUN_142936bcc(void (*)());
void FUN_142be8b80();

void FUN_142ab5a00()
{
    FUN_142936bcc(FUN_142be8b80);
}
}   // namespace f4m_142ab5a00

// @f4 0x142ab5a10
namespace f4m_142ab5a10 {
void FUN_142936bcc(void (*)());
void FUN_142be8b90();

void FUN_142ab5a10()
{
    FUN_142936bcc(FUN_142be8b90);
}
}   // namespace f4m_142ab5a10

// @f4 0x142ab5a20
namespace f4m_142ab5a20 {
void FUN_142936bcc(void (*)());
void FUN_142be8ba0();

void FUN_142ab5a20()
{
    FUN_142936bcc(FUN_142be8ba0);
}
}   // namespace f4m_142ab5a20

// @f4 0x142ab5a30
namespace f4m_142ab5a30 {
extern float DAT_145ad6eb0;
extern float DAT_145ad6ea4;

// Derives one global setting from another at startup.
void FUN_142ab5a30()
{
    DAT_145ad6ea4 = DAT_145ad6eb0 * 15.0f;
}
}   // namespace f4m_142ab5a30

// @f4 0x142ab5a50
namespace f4m_142ab5a50 {
extern float DAT_1437b2e18;
extern float DAT_145ad6eb0;

void FUN_142ab5a50()
{
    DAT_145ad6eb0 = DAT_1437b2e18;
}
}   // namespace f4m_142ab5a50

// @f4 0x142ab5a70
namespace f4m_142ab5a70 {
extern unsigned char DAT_145ad6ea8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab5a70()
{
	FUN_1414a5bf0(DAT_145ad6ea8, 0);
}
}   // namespace f4m_142ab5a70

// @f4 0x142ab5a80
namespace f4m_142ab5a80 {
extern float DAT_1437b2e20;
extern float DAT_145ad6ea0;

// Derives one global setting from another at startup.
void FUN_142ab5a80()
{
    DAT_145ad6ea0 = 1.0f / DAT_1437b2e20;
}
}   // namespace f4m_142ab5a80

// @f4 0x142ab5aa0
namespace f4m_142ab5aa0 {
extern float DAT_145ad6ea4;
extern float DAT_145ad6ec0;

void FUN_142ab5aa0()
{
    DAT_145ad6ec0 = DAT_145ad6ea4;
}
}   // namespace f4m_142ab5aa0

// @f4 0x142ab5ac0
namespace f4m_142ab5ac0 {
extern float DAT_145ad6ea4;
extern float DAT_145ad6eb4;

void FUN_142ab5ac0()
{
    DAT_145ad6eb4 = DAT_145ad6ea4;
}
}   // namespace f4m_142ab5ac0

// @f4 0x142ab5ae0
namespace f4m_142ab5ae0 {
extern float DAT_145ad6eb0;
extern float DAT_145ad6eb8;

void FUN_142ab5ae0()
{
    DAT_145ad6eb8 = DAT_145ad6eb0;
}
}   // namespace f4m_142ab5ae0

// @f4 0x142ab5b00
namespace f4m_142ab5b00 {
extern float DAT_145ad6eb0;
extern float DAT_145ad6ebc;

void FUN_142ab5b00()
{
    DAT_145ad6ebc = DAT_145ad6eb0;
}
}   // namespace f4m_142ab5b00

// @f4 0x142ab5b20
namespace f4m_142ab5b20 {
extern float DAT_145ad6ea0;
extern float DAT_145ad6ee0;
extern float DAT_145ad6ee4;
extern float DAT_145ad6ee8;

// Fills three global settings from one at startup.
void FUN_142ab5b20()
{
    DAT_145ad6ee0 = DAT_145ad6ea0;
    DAT_145ad6ee4 = DAT_145ad6ea0;
    DAT_145ad6ee8 = DAT_145ad6ea0;
}
}   // namespace f4m_142ab5b20

// @f4 0x142ab5b50
namespace f4m_142ab5b50 {
extern float DAT_1437b2e20;
extern float DAT_145ad6ed0;
extern float DAT_145ad6ed4;
extern float DAT_145ad6ed8;

// Fills three global settings from one at startup.
void FUN_142ab5b50()
{
    DAT_145ad6ed0 = DAT_1437b2e20;
    DAT_145ad6ed4 = DAT_1437b2e20;
    DAT_145ad6ed8 = DAT_1437b2e20;
}
}   // namespace f4m_142ab5b50

// @f4 0x142ab5b80
namespace f4m_142ab5b80 {
extern unsigned char DAT_1438cd038[];
void FUN_142be8bb0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab5b80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be8bb0);
}
}   // namespace f4m_142ab5b80

// @f4 0x142ab5bb0
namespace f4m_142ab5bb0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab5bb0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab5bb0

// @f4 0x142ab5bc0
namespace f4m_142ab5bc0 {
void FUN_142936bcc(void (*)());
void FUN_142be8c10();

void FUN_142ab5bc0()
{
    FUN_142936bcc(FUN_142be8c10);
}
}   // namespace f4m_142ab5bc0

// @f4 0x142ab5bd0
namespace f4m_142ab5bd0 {
void FUN_142936bcc(void (*)());
void FUN_142be8c20();

void FUN_142ab5bd0()
{
    FUN_142936bcc(FUN_142be8c20);
}
}   // namespace f4m_142ab5bd0

// @f4 0x142ab5be0
namespace f4m_142ab5be0 {
void FUN_142936bcc(void (*)());
void FUN_142be8c30();

void FUN_142ab5be0()
{
    FUN_142936bcc(FUN_142be8c30);
}
}   // namespace f4m_142ab5be0

// @f4 0x142ab5bf0
namespace f4m_142ab5bf0 {
void FUN_142936bcc(void (*)());
void FUN_142be8c40();

void FUN_142ab5bf0()
{
    FUN_142936bcc(FUN_142be8c40);
}
}   // namespace f4m_142ab5bf0

// @f4 0x142ab5c00
namespace f4m_142ab5c00 {
void FUN_142936bcc(void (*)());
void FUN_142be8c50();

void FUN_142ab5c00()
{
    FUN_142936bcc(FUN_142be8c50);
}
}   // namespace f4m_142ab5c00

// @f4 0x142ab5c10
namespace f4m_142ab5c10 {
void FUN_142936bcc(void (*)());
void FUN_142be8c60();

void FUN_142ab5c10()
{
    FUN_142936bcc(FUN_142be8c60);
}
}   // namespace f4m_142ab5c10

// @f4 0x142ab5d70
namespace f4m_142ab5d70 {
void FUN_142936bcc(void (*)());
void FUN_142be8d30();

void FUN_142ab5d70()
{
    FUN_142936bcc(FUN_142be8d30);
}
}   // namespace f4m_142ab5d70

// @f4 0x142ab5d80
namespace f4m_142ab5d80 {
void FUN_142936bcc(void (*)());
void FUN_142be8d90();

void FUN_142ab5d80()
{
    FUN_142936bcc(FUN_142be8d90);
}
}   // namespace f4m_142ab5d80

// @f4 0x142ab5d90
namespace f4m_142ab5d90 {
void FUN_142936bcc(void (*)());
void FUN_142be8df0();

void FUN_142ab5d90()
{
    FUN_142936bcc(FUN_142be8df0);
}
}   // namespace f4m_142ab5d90

// @f4 0x142ab5da0
namespace f4m_142ab5da0 {
void FUN_142936bcc(void (*)());
void FUN_142be8e50();

void FUN_142ab5da0()
{
    FUN_142936bcc(FUN_142be8e50);
}
}   // namespace f4m_142ab5da0

// @f4 0x142ab5db0
namespace f4m_142ab5db0 {
extern float DAT_145ad6f00;
extern float DAT_145ad6efc;

// Derives one global setting from another at startup.
void FUN_142ab5db0()
{
    DAT_145ad6efc = DAT_145ad6f00 * 15.0f;
}
}   // namespace f4m_142ab5db0

// @f4 0x142ab5dd0
namespace f4m_142ab5dd0 {
extern float DAT_1437b2e5c;
extern float DAT_145ad6f00;

void FUN_142ab5dd0()
{
    DAT_145ad6f00 = DAT_1437b2e5c;
}
}   // namespace f4m_142ab5dd0

// @f4 0x142ab5df0
namespace f4m_142ab5df0 {
extern float DAT_145ad6f00;
extern float DAT_145ad6f14;

// Derives one global setting from another at startup.
void FUN_142ab5df0()
{
    DAT_145ad6f14 = DAT_145ad6f00 * 360.0f;
}
}   // namespace f4m_142ab5df0

// @f4 0x142ab5e10
namespace f4m_142ab5e10 {
extern unsigned char DAT_145ad6ef0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab5e10()
{
	FUN_1414a5bf0(DAT_145ad6ef0, 0);
}
}   // namespace f4m_142ab5e10

// @f4 0x142ab5e20
namespace f4m_142ab5e20 {
class BSFixedString;

extern BSFixedString DAT_145ad6f38;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be8eb0();

// src: The initializer's string literal supplies the name.
void InitializeIProjectilePowerFixedString()
{
    FUN_141b41d40(&DAT_145ad6f38, "iProjectilePower");
    FUN_142936bcc(FUN_142be8eb0);
}
}   // namespace f4m_142ab5e20

// @f4 0x142ab5e50
namespace f4m_142ab5e50 {
class BSFixedString;

extern BSFixedString DAT_145ad6f40;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142be8ec0();

// src: The initializer's string literal supplies the name.
void InitializeFProjectilePowerFixedString()
{
    FUN_141b41d40(&DAT_145ad6f40, "fProjectilePower");
    FUN_142936bcc(FUN_142be8ec0);
}
}   // namespace f4m_142ab5e50

// @f4 0x142ab5f40
namespace f4m_142ab5f40 {
struct RegistrationEntry;

struct Registry
{
    virtual void Reset();
    virtual void Register(const RegistrationEntry* entry);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern Registry* DAT_145edb528;
extern RegistrationEntry DAT_1437b2f80;

void FUN_140024120();
void FUN_142be8f50();
int FUN_142936bcc(void (*cleanup)());

struct AllocationContext
{
    int32_t* active;
    int32_t previous;

    void Enter(int32_t selected)
    {
        active = &DAT_146a8c9c0;
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = selected;
    }

    void Leave()
    {
        *active = previous;
    }
};

void FUN_142ab5f40()
{
    AllocationContext context;
    context.Enter(0x63);
    FUN_140024120();
    DAT_145edb528->Register(&DAT_1437b2f80);
    context.Leave();
    FUN_142936bcc(FUN_142be8f50);
}
}   // namespace f4m_142ab5f40

// @f4 0x142ab5fa0
namespace f4m_142ab5fa0 {
extern float DAT_1437b2ee0;
extern float DAT_145ad6ef8;

// Derives one global setting from another at startup.
void FUN_142ab5fa0()
{
    DAT_145ad6ef8 = 1.0f / DAT_1437b2ee0;
}
}   // namespace f4m_142ab5fa0

// @f4 0x142ab5fc0
namespace f4m_142ab5fc0 {
extern float DAT_145ad6efc;
extern float DAT_145ad6f10;

void FUN_142ab5fc0()
{
    DAT_145ad6f10 = DAT_145ad6efc;
}
}   // namespace f4m_142ab5fc0

// @f4 0x142ab5fe0
namespace f4m_142ab5fe0 {
extern float DAT_145ad6efc;
extern float DAT_145ad6f04;

void FUN_142ab5fe0()
{
    DAT_145ad6f04 = DAT_145ad6efc;
}
}   // namespace f4m_142ab5fe0

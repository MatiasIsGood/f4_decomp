// src/f4staging/f4blk_142a70000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a72090
namespace f4m_142a72090 {
extern float DAT_143755a2c;
extern float DAT_145a5cc9c;

float FUN_142a72090()
{
    DAT_145a5cc9c = 1.0f / DAT_143755a2c;
    return 1.0f / DAT_143755a2c;
}
}   // namespace f4m_142a72090

// @f4 0x142a720b0
namespace f4m_142a720b0 {
extern float DAT_145a5cc94;
extern float DAT_145a5cc98;

void FUN_142a720b0()
{
    DAT_145a5cc98 = DAT_145a5cc94;
}
}   // namespace f4m_142a720b0

// @f4 0x142a720d0
namespace f4m_142a720d0 {
extern float DAT_145a5cc94;
extern float DAT_145a5cca0;

void FUN_142a720d0()
{
    DAT_145a5cca0 = DAT_145a5cc94;
}
}   // namespace f4m_142a720d0

// @f4 0x142a720f0
namespace f4m_142a720f0 {
extern float DAT_145a5cc88;
extern float DAT_145a5cc8c;

void FUN_142a720f0()
{
    DAT_145a5cc8c = DAT_145a5cc88;
}
}   // namespace f4m_142a720f0

// @f4 0x142a72110
namespace f4m_142a72110 {
extern float DAT_145a5cc88;
extern float DAT_145a5cc90;

void FUN_142a72110()
{
    DAT_145a5cc90 = DAT_145a5cc88;
}
}   // namespace f4m_142a72110

// @f4 0x142a72130
namespace f4m_142a72130 {
extern float DAT_145a5cc9c;
extern float DAT_145a5ccd0;
extern float DAT_145a5ccd4;
extern float DAT_145a5ccd8;

void FUN_142a72130()
{
	DAT_145a5ccd0 = DAT_145a5cc9c;
	DAT_145a5ccd4 = DAT_145a5cc9c;
	DAT_145a5ccd8 = DAT_145a5cc9c;
}
}   // namespace f4m_142a72130

// @f4 0x142a72160
namespace f4m_142a72160 {
extern float DAT_143755a2c;
extern float DAT_145a5ccc0;
extern float DAT_145a5ccc4;
extern float DAT_145a5ccc8;

void FUN_142a72160()
{
	DAT_145a5ccc0 = DAT_143755a2c;
	DAT_145a5ccc4 = DAT_143755a2c;
	DAT_145a5ccc8 = DAT_143755a2c;
}
}   // namespace f4m_142a72160

// @f4 0x142a72190
namespace f4m_142a72190 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc5940();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a72190() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc5940);
}
}   // namespace f4m_142a72190

// @f4 0x142a721c0
namespace f4m_142a721c0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a721c0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a721c0

// @f4 0x142a721d0
namespace f4m_142a721d0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc59a0;

void FUN_142a721d0()
{
    FUN_142936bcc(&DAT_142bc59a0);
}
}   // namespace f4m_142a721d0

// @f4 0x142a721e0
namespace f4m_142a721e0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc59b0;

void FUN_142a721e0()
{
    FUN_142936bcc(&DAT_142bc59b0);
}
}   // namespace f4m_142a721e0

// @f4 0x142a721f0
namespace f4m_142a721f0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc59c0;

void FUN_142a721f0()
{
    FUN_142936bcc(&DAT_142bc59c0);
}
}   // namespace f4m_142a721f0

// @f4 0x142a72200
namespace f4m_142a72200 {
extern float DAT_145a5cd78;
extern float DAT_142c494e8;
extern float DAT_145a5cd84;

void FUN_142a72200()
{
	DAT_145a5cd84 = DAT_142c494e8 * DAT_145a5cd78;
}
}   // namespace f4m_142a72200

// @f4 0x142a72220
namespace f4m_142a72220 {
extern float DAT_143755b88;
extern float DAT_145a5cd78;

void FUN_142a72220()
{
    DAT_145a5cd78 = DAT_143755b88;
}
}   // namespace f4m_142a72220

// @f4 0x142a72240
namespace f4m_142a72240 {
extern unsigned char DAT_145a5cd70[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a72240()
{
	FUN_1414a5bf0(DAT_145a5cd70, 0);
}
}   // namespace f4m_142a72240

// @f4 0x142a72250
namespace f4m_142a72250 {
extern float DAT_143755bc4;
extern float DAT_145a5cd8c;

float FUN_142a72250()
{
    DAT_145a5cd8c = 1.0f / DAT_143755bc4;
    return 1.0f / DAT_143755bc4;
}
}   // namespace f4m_142a72250

// @f4 0x142a72270
namespace f4m_142a72270 {
extern float DAT_145a5cd84;
extern float DAT_145a5cd88;

void FUN_142a72270()
{
    DAT_145a5cd88 = DAT_145a5cd84;
}
}   // namespace f4m_142a72270

// @f4 0x142a72290
namespace f4m_142a72290 {
extern float DAT_145a5cd78;
extern float DAT_145a5cd7c;

void FUN_142a72290()
{
    DAT_145a5cd7c = DAT_145a5cd78;
}
}   // namespace f4m_142a72290

// @f4 0x142a722b0
namespace f4m_142a722b0 {
extern float DAT_145a5cd78;
extern float DAT_145a5cd80;

void FUN_142a722b0()
{
    DAT_145a5cd80 = DAT_145a5cd78;
}
}   // namespace f4m_142a722b0

// @f4 0x142a722d0
namespace f4m_142a722d0 {
extern float DAT_145a5cd8c;
extern float DAT_145a5cdb0;
extern float DAT_145a5cdb4;
extern float DAT_145a5cdb8;

void FUN_142a722d0()
{
	DAT_145a5cdb0 = DAT_145a5cd8c;
	DAT_145a5cdb4 = DAT_145a5cd8c;
	DAT_145a5cdb8 = DAT_145a5cd8c;
}
}   // namespace f4m_142a722d0

// @f4 0x142a72300
namespace f4m_142a72300 {
extern float DAT_143755bc4;
extern float DAT_145a5cda0;
extern float DAT_145a5cda4;
extern float DAT_145a5cda8;

void FUN_142a72300()
{
	DAT_145a5cda0 = DAT_143755bc4;
	DAT_145a5cda4 = DAT_143755bc4;
	DAT_145a5cda8 = DAT_143755bc4;
}
}   // namespace f4m_142a72300

// @f4 0x142a72330
namespace f4m_142a72330 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc59d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a72330() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc59d0);
}
}   // namespace f4m_142a72330

// @f4 0x142a72360
namespace f4m_142a72360 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a72360()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a72360

// @f4 0x142a72370
namespace f4m_142a72370 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5a30;

void FUN_142a72370()
{
    FUN_142936bcc(&DAT_142bc5a30);
}
}   // namespace f4m_142a72370

// @f4 0x142a72380
namespace f4m_142a72380 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5a40;

void FUN_142a72380()
{
    FUN_142936bcc(&DAT_142bc5a40);
}
}   // namespace f4m_142a72380

// @f4 0x142a72390
namespace f4m_142a72390 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5a50;

void FUN_142a72390()
{
    FUN_142936bcc(&DAT_142bc5a50);
}
}   // namespace f4m_142a72390

// @f4 0x142a723a0
namespace f4m_142a723a0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5c970;

void FUN_142a723a0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5c970 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a723a0

// @f4 0x142a723c0
namespace f4m_142a723c0 {
extern float DAT_145a5cdc0;
extern float DAT_142c494e8;
extern float DAT_145a5cdcc;

void FUN_142a723c0()
{
	DAT_145a5cdcc = DAT_142c494e8 * DAT_145a5cdc0;
}
}   // namespace f4m_142a723c0

// @f4 0x142a723e0
namespace f4m_142a723e0 {
extern float DAT_143755bcc;
extern float DAT_145a5cdc0;

void FUN_142a723e0()
{
    DAT_145a5cdc0 = DAT_143755bcc;
}
}   // namespace f4m_142a723e0

// @f4 0x142a72400
namespace f4m_142a72400 {
extern float DAT_145a5cdc0;
extern float DAT_142c9737c;
extern float DAT_145a5ce04;

void FUN_142a72400()
{
	DAT_145a5ce04 = DAT_142c9737c * DAT_145a5cdc0;
}
}   // namespace f4m_142a72400

// @f4 0x142a72420
namespace f4m_142a72420 {
extern unsigned char DAT_145a5cdd8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a72420()
{
	FUN_1414a5bf0(DAT_145a5cdd8, 0);
}
}   // namespace f4m_142a72420

// @f4 0x142a72430
namespace f4m_142a72430 {
extern int DAT_145a5ce44;
extern int DAT_145a5ce40;
extern unsigned char DAT_145a5cde0[];
void FUN_1408b22f0(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bc5a60();

void FUN_142a72430()
{
    if ((DAT_145a5ce44 & 1) == 0)
    {
        DAT_145a5ce44 = DAT_145a5ce44 | 1;
        int local = 0;
        FUN_141b10470(&local, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = local;
    }
    FUN_1408b22f0(DAT_145a5cde0, DAT_145a5ce40);
    FUN_142936bcc(FUN_142bc5a60);
}
}   // namespace f4m_142a72430

// @f4 0x142a724a0
namespace f4m_142a724a0 {
extern int DAT_145a5ce44;
extern int DAT_145a5ce40;
extern unsigned char DAT_145a5cde8[];
void FUN_1408b2230(void*, int);
void FUN_141b10470(void*, const char*, int, int);
void FUN_142936bcc(void (*)());
void FUN_142bc5a70();

void FUN_142a724a0()
{
    if ((DAT_145a5ce44 & 1) == 0)
    {
        DAT_145a5ce44 = DAT_145a5ce44 | 1;
        int local = 0;
        FUN_141b10470(&local, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = local;
    }
    FUN_1408b2230(DAT_145a5cde8, DAT_145a5ce40);
    FUN_142936bcc(FUN_142bc5a70);
}
}   // namespace f4m_142a724a0

// @f4 0x142a72510
namespace f4m_142a72510 {
extern float DAT_143755c08;
extern float DAT_145a5cdd4;

float FUN_142a72510()
{
    DAT_145a5cdd4 = 1.0f / DAT_143755c08;
    return 1.0f / DAT_143755c08;
}
}   // namespace f4m_142a72510

// @f4 0x142a72530
namespace f4m_142a72530 {
extern float DAT_145a5cdcc;
extern float DAT_145a5cdd0;

void FUN_142a72530()
{
    DAT_145a5cdd0 = DAT_145a5cdcc;
}
}   // namespace f4m_142a72530

// @f4 0x142a72550
namespace f4m_142a72550 {
extern float DAT_145a5cdc0;
extern float DAT_145a5cdc4;

void FUN_142a72550()
{
    DAT_145a5cdc4 = DAT_145a5cdc0;
}
}   // namespace f4m_142a72550

// @f4 0x142a72570
namespace f4m_142a72570 {
extern float DAT_145a5cdc0;
extern float DAT_145a5cdc8;

void FUN_142a72570()
{
    DAT_145a5cdc8 = DAT_145a5cdc0;
}
}   // namespace f4m_142a72570

// @f4 0x142a72590
namespace f4m_142a72590 {
extern unsigned char DAT_145a5cdf8[];
void FUN_1408b1f60(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc5a80();

void FUN_142a72590()
{
    FUN_1408b1f60(DAT_145a5cdf8);
    FUN_142936bcc(FUN_142bc5a80);
}
}   // namespace f4m_142a72590

// @f4 0x142a725b0
namespace f4m_142a725b0 {
extern unsigned char DAT_145a5cdf0[];
void FUN_1408b1ea0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc5a90();

void FUN_142a725b0()
{
    FUN_1408b1ea0(DAT_145a5cdf0);
    FUN_142936bcc(FUN_142bc5a90);
}
}   // namespace f4m_142a725b0

// @f4 0x142a725d0
namespace f4m_142a725d0 {
extern unsigned short DAT_145a5ce00;
unsigned short FUN_14108a550(const char*);

void FUN_142a725d0()
{
    DAT_145a5ce00 = FUN_14108a550("Covered Path Shape");
}
}   // namespace f4m_142a725d0

// @f4 0x142a725f0
namespace f4m_142a725f0 {
extern float DAT_145a5cdd4;
extern float DAT_145a5ce20;
extern float DAT_145a5ce24;
extern float DAT_145a5ce28;

void FUN_142a725f0()
{
	DAT_145a5ce20 = DAT_145a5cdd4;
	DAT_145a5ce24 = DAT_145a5cdd4;
	DAT_145a5ce28 = DAT_145a5cdd4;
}
}   // namespace f4m_142a725f0

// @f4 0x142a72620
namespace f4m_142a72620 {
extern float DAT_143755c08;
extern float DAT_145a5ce10;
extern float DAT_145a5ce14;
extern float DAT_145a5ce18;

void FUN_142a72620()
{
	DAT_145a5ce10 = DAT_143755c08;
	DAT_145a5ce14 = DAT_143755c08;
	DAT_145a5ce18 = DAT_143755c08;
}
}   // namespace f4m_142a72620

// @f4 0x142a72650
namespace f4m_142a72650 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc5aa0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a72650() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc5aa0);
}
}   // namespace f4m_142a72650

// @f4 0x142a72680
namespace f4m_142a72680 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a72680()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a72680

// @f4 0x142a72690
namespace f4m_142a72690 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5b00;

void FUN_142a72690()
{
    FUN_142936bcc(&DAT_142bc5b00);
}
}   // namespace f4m_142a72690

// @f4 0x142a726a0
namespace f4m_142a726a0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5b10;

void FUN_142a726a0()
{
    FUN_142936bcc(&DAT_142bc5b10);
}
}   // namespace f4m_142a726a0

// @f4 0x142a726b0
namespace f4m_142a726b0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5b20;

void FUN_142a726b0()
{
    FUN_142936bcc(&DAT_142bc5b20);
}
}   // namespace f4m_142a726b0

// @f4 0x142a726c0
namespace f4m_142a726c0 {
extern float DAT_145a5ce98;
extern float DAT_142c494e8;
extern float DAT_145a5cea4;

void FUN_142a726c0()
{
	DAT_145a5cea4 = DAT_142c494e8 * DAT_145a5ce98;
}
}   // namespace f4m_142a726c0

// @f4 0x142a726e0
namespace f4m_142a726e0 {
extern float DAT_143756d78;
extern float DAT_145a5ce98;

void FUN_142a726e0()
{
    DAT_145a5ce98 = DAT_143756d78;
}
}   // namespace f4m_142a726e0

// @f4 0x142a72700
namespace f4m_142a72700 {
extern unsigned char DAT_145a5ce90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a72700()
{
	FUN_1414a5bf0(DAT_145a5ce90, 0);
}
}   // namespace f4m_142a72700

// @f4 0x142a72710
namespace f4m_142a72710 {
extern float DAT_143756dac;
extern float DAT_145a5ceac;

float FUN_142a72710()
{
    DAT_145a5ceac = 1.0f / DAT_143756dac;
    return 1.0f / DAT_143756dac;
}
}   // namespace f4m_142a72710

// @f4 0x142a72730
namespace f4m_142a72730 {
extern float DAT_145a5cea4;
extern float DAT_145a5cea8;

void FUN_142a72730()
{
    DAT_145a5cea8 = DAT_145a5cea4;
}
}   // namespace f4m_142a72730

// @f4 0x142a72750
namespace f4m_142a72750 {
extern float DAT_145a5ce98;
extern float DAT_145a5ce9c;

void FUN_142a72750()
{
    DAT_145a5ce9c = DAT_145a5ce98;
}
}   // namespace f4m_142a72750

// @f4 0x142a72770
namespace f4m_142a72770 {
extern float DAT_145a5ce98;
extern float DAT_145a5cea0;

void FUN_142a72770()
{
    DAT_145a5cea0 = DAT_145a5ce98;
}
}   // namespace f4m_142a72770

// @f4 0x142a72790
namespace f4m_142a72790 {
extern float DAT_145a5ceac;
extern float DAT_145a5cec0;
extern float DAT_145a5cec4;
extern float DAT_145a5cec8;

void FUN_142a72790()
{
	DAT_145a5cec0 = DAT_145a5ceac;
	DAT_145a5cec4 = DAT_145a5ceac;
	DAT_145a5cec8 = DAT_145a5ceac;
}
}   // namespace f4m_142a72790

// @f4 0x142a727c0
namespace f4m_142a727c0 {
extern float DAT_143756dac;
extern float DAT_145a5ceb0;
extern float DAT_145a5ceb4;
extern float DAT_145a5ceb8;

void FUN_142a727c0()
{
	DAT_145a5ceb0 = DAT_143756dac;
	DAT_145a5ceb4 = DAT_143756dac;
	DAT_145a5ceb8 = DAT_143756dac;
}
}   // namespace f4m_142a727c0

// @f4 0x142a727f0
namespace f4m_142a727f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc5b30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a727f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc5b30);
}
}   // namespace f4m_142a727f0

// @f4 0x142a72820
namespace f4m_142a72820 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a72820()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a72820

// @f4 0x142a72830
namespace f4m_142a72830 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5b90;

void FUN_142a72830()
{
    FUN_142936bcc(&DAT_142bc5b90);
}
}   // namespace f4m_142a72830

// @f4 0x142a72840
namespace f4m_142a72840 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5ba0;

void FUN_142a72840()
{
    FUN_142936bcc(&DAT_142bc5ba0);
}
}   // namespace f4m_142a72840

// @f4 0x142a72850
namespace f4m_142a72850 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5bb0;

void FUN_142a72850()
{
    FUN_142936bcc(&DAT_142bc5bb0);
}
}   // namespace f4m_142a72850

// @f4 0x142a72860
namespace f4m_142a72860 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5cf38;

void FUN_142a72860()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5cf38 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a72860

// @f4 0x142a72880
namespace f4m_142a72880 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5ccec;

void FUN_142a72880()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5ccec = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a72880

// @f4 0x142a728a0
namespace f4m_142a728a0 {
extern float DAT_145a5ced0;
extern float DAT_142c494e8;
extern float DAT_145a5cedc;

void FUN_142a728a0()
{
	DAT_145a5cedc = DAT_142c494e8 * DAT_145a5ced0;
}
}   // namespace f4m_142a728a0

// @f4 0x142a728c0
namespace f4m_142a728c0 {
extern float DAT_145a5ced0;
extern float DAT_142c54434;
extern float DAT_145a5cf00;

void FUN_142a728c0()
{
	DAT_145a5cf00 = DAT_142c54434 * DAT_145a5ced0;
}
}   // namespace f4m_142a728c0

// @f4 0x142a728e0
namespace f4m_142a728e0 {
extern float DAT_143756db4;
extern float DAT_145a5ced0;

void FUN_142a728e0()
{
    DAT_145a5ced0 = DAT_143756db4;
}
}   // namespace f4m_142a728e0

// @f4 0x142a72900
namespace f4m_142a72900 {
extern float DAT_145a5ced0;
extern float DAT_142c66a6c;
extern float DAT_145a5cefc;

void FUN_142a72900()
{
	DAT_145a5cefc = DAT_142c66a6c * DAT_145a5ced0;
}
}   // namespace f4m_142a72900

// @f4 0x142a72920
namespace f4m_142a72920 {
extern float DAT_145a5ced0;
extern float DAT_142c4cd98;
extern float DAT_145a5cef8;

void FUN_142a72920()
{
	DAT_145a5cef8 = DAT_142c4cd98 * DAT_145a5ced0;
}
}   // namespace f4m_142a72920

// @f4 0x142a72940
namespace f4m_142a72940 {
extern unsigned char DAT_145a5cee8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a72940()
{
	FUN_1414a5bf0(DAT_145a5cee8, 0);
}
}   // namespace f4m_142a72940

// @f4 0x142a729b0
namespace f4m_142a729b0 {
extern float DAT_143756de8;
extern float DAT_145a5cee4;

float FUN_142a729b0()
{
    DAT_145a5cee4 = 1.0f / DAT_143756de8;
    return 1.0f / DAT_143756de8;
}
}   // namespace f4m_142a729b0

// @f4 0x142a729d0
namespace f4m_142a729d0 {
extern float DAT_145a5cedc;
extern float DAT_145a5cee0;

void FUN_142a729d0()
{
    DAT_145a5cee0 = DAT_145a5cedc;
}
}   // namespace f4m_142a729d0

// @f4 0x142a729f0
namespace f4m_142a729f0 {
extern float DAT_145a5ced0;
extern float DAT_145a5ced4;

void FUN_142a729f0()
{
    DAT_145a5ced4 = DAT_145a5ced0;
}
}   // namespace f4m_142a729f0

// @f4 0x142a72a10
namespace f4m_142a72a10 {
extern float DAT_145a5ced0;
extern float DAT_145a5ced8;

void FUN_142a72a10()
{
    DAT_145a5ced8 = DAT_145a5ced0;
}
}   // namespace f4m_142a72a10

// @f4 0x142a72a30
namespace f4m_142a72a30 {
extern unsigned char DAT_145a5cef0[];
void FUN_1408c2e10(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc5c00();

void FUN_142a72a30()
{
    FUN_1408c2e10(DAT_145a5cef0);
    FUN_142936bcc(FUN_142bc5c00);
}
}   // namespace f4m_142a72a30

// @f4 0x142a72a50
namespace f4m_142a72a50 {
extern float DAT_145a5cee4;
extern float DAT_145a5cf20;
extern float DAT_145a5cf24;
extern float DAT_145a5cf28;

void FUN_142a72a50()
{
	DAT_145a5cf20 = DAT_145a5cee4;
	DAT_145a5cf24 = DAT_145a5cee4;
	DAT_145a5cf28 = DAT_145a5cee4;
}
}   // namespace f4m_142a72a50

// @f4 0x142a72a80
namespace f4m_142a72a80 {
extern float DAT_143756de8;
extern float DAT_145a5cf10;
extern float DAT_145a5cf14;
extern float DAT_145a5cf18;

void FUN_142a72a80()
{
	DAT_145a5cf10 = DAT_143756de8;
	DAT_145a5cf14 = DAT_143756de8;
	DAT_145a5cf18 = DAT_143756de8;
}
}   // namespace f4m_142a72a80

// @f4 0x142a72ab0
namespace f4m_142a72ab0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc5c10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a72ab0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc5c10);
}
}   // namespace f4m_142a72ab0

// @f4 0x142a72ae0
namespace f4m_142a72ae0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a72ae0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a72ae0

// @f4 0x142a72af0
namespace f4m_142a72af0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5c70;

void FUN_142a72af0()
{
    FUN_142936bcc(&DAT_142bc5c70);
}
}   // namespace f4m_142a72af0

// @f4 0x142a72b00
namespace f4m_142a72b00 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5c80;

void FUN_142a72b00()
{
    FUN_142936bcc(&DAT_142bc5c80);
}
}   // namespace f4m_142a72b00

// @f4 0x142a72b10
namespace f4m_142a72b10 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5c90;

void FUN_142a72b10()
{
    FUN_142936bcc(&DAT_142bc5c90);
}
}   // namespace f4m_142a72b10

// @f4 0x142a72b20
namespace f4m_142a72b20 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cffc;

void FUN_142a72b20()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cffc = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72b20

// @f4 0x142a72b40
namespace f4m_142a72b40 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfd4;

void FUN_142a72b40()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfd4 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72b40

// @f4 0x142a72b60
namespace f4m_142a72b60 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cff4;

void FUN_142a72b60()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cff4 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72b60

// @f4 0x142a72b80
namespace f4m_142a72b80 {
// FUN_142a72b80: hand out the next sequential slot, remembering the previous one.
// The counter is copied to the "last issued" slot, then advanced and returned.
extern int32_t DAT_145a5cf40;
extern int32_t DAT_145a5cff8;

int32_t FUN_142a72b80()
{
    DAT_145a5cff8 = DAT_145a5cf40;
    return ++DAT_145a5cf40;
}
}   // namespace f4m_142a72b80

// @f4 0x142a72ba0
namespace f4m_142a72ba0 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5d000;

void FUN_142a72ba0()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5d000 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72ba0

// @f4 0x142a72bc0
namespace f4m_142a72bc0 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfec;

void FUN_142a72bc0()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfec = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72bc0

// @f4 0x142a72be0
namespace f4m_142a72be0 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cff0;

void FUN_142a72be0()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cff0 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72be0

// @f4 0x142a72c00
namespace f4m_142a72c00 {
// The next free id.
extern uint32_t DAT_145a5cf40;
// The id taken here.
extern uint32_t DAT_145a5cfe4;

// Start-up step: takes the next free id for this global.
void FUN_142a72c00()
{
    DAT_145a5cfe4 = DAT_145a5cf40++;
}
}   // namespace f4m_142a72c00

// @f4 0x142a72c20
namespace f4m_142a72c20 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfd8;

void FUN_142a72c20()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfd8 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72c20

// @f4 0x142a72c40
namespace f4m_142a72c40 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfdc;

void FUN_142a72c40()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfdc = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72c40

// @f4 0x142a72c60
namespace f4m_142a72c60 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfc4;

void FUN_142a72c60()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfc4 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72c60

// @f4 0x142a72c80
namespace f4m_142a72c80 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfe8;

void FUN_142a72c80()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfe8 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72c80

// @f4 0x142a72ca0
namespace f4m_142a72ca0 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfe0;

void FUN_142a72ca0()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfe0 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72ca0

// @f4 0x142a72cc0
namespace f4m_142a72cc0 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfbc;

void FUN_142a72cc0()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfbc = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72cc0

// @f4 0x142a72ce0
namespace f4m_142a72ce0 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfc8;

void FUN_142a72ce0()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfc8 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72ce0

// @f4 0x142a72d00
namespace f4m_142a72d00 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfcc;

void FUN_142a72d00()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfcc = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72d00

// @f4 0x142a72d20
namespace f4m_142a72d20 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfb8;

void FUN_142a72d20()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfb8 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72d20

// @f4 0x142a72d40
namespace f4m_142a72d40 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfc0;

void FUN_142a72d40()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfc0 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72d40

// @f4 0x142a72d60
namespace f4m_142a72d60 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfd0;

void FUN_142a72d60()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfd0 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72d60

// @f4 0x142a72d80
namespace f4m_142a72d80 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfb0;

void FUN_142a72d80()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfb0 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72d80

// @f4 0x142a72da0
namespace f4m_142a72da0 {
extern uint32_t DAT_145a5cf40;
extern uint32_t DAT_145a5cfb4;

void FUN_142a72da0()
{
    uint32_t value = DAT_145a5cf40;
    DAT_145a5cfb4 = value;
    DAT_145a5cf40 = value + 1;
}
}   // namespace f4m_142a72da0

// @f4 0x142a72dc0
namespace f4m_142a72dc0 {
extern float DAT_145a5cf68;
extern float DAT_142c494e8;
extern float DAT_145a5cf74;

void FUN_142a72dc0()
{
	DAT_145a5cf74 = DAT_142c494e8 * DAT_145a5cf68;
}
}   // namespace f4m_142a72dc0

// @f4 0x142a72de0
namespace f4m_142a72de0 {
extern float DAT_143757028;
extern float DAT_145a5cf68;

void FUN_142a72de0()
{
    DAT_145a5cf68 = DAT_143757028;
}
}   // namespace f4m_142a72de0

// @f4 0x142a72e00
namespace f4m_142a72e00 {
extern float DAT_145a5cf68;
extern float DAT_142c66a6c;
extern float DAT_145a5cf80;

void FUN_142a72e00()
{
	DAT_145a5cf80 = DAT_142c66a6c * DAT_145a5cf68;
}
}   // namespace f4m_142a72e00

// @f4 0x142a72e20
namespace f4m_142a72e20 {
extern unsigned char DAT_145a5cf60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a72e20()
{
	FUN_1414a5bf0(DAT_145a5cf60, 0);
}
}   // namespace f4m_142a72e20

// @f4 0x142a72e30
namespace f4m_142a72e30 {
extern float DAT_14375705c;
extern float DAT_145a5cf7c;

float FUN_142a72e30()
{
    DAT_145a5cf7c = 1.0f / DAT_14375705c;
    return 1.0f / DAT_14375705c;
}
}   // namespace f4m_142a72e30

// @f4 0x142a72e50
namespace f4m_142a72e50 {
extern float DAT_145a5cf74;
extern float DAT_145a5cf78;

void FUN_142a72e50()
{
    DAT_145a5cf78 = DAT_145a5cf74;
}
}   // namespace f4m_142a72e50

// @f4 0x142a72e70
namespace f4m_142a72e70 {
extern float DAT_145a5cf68;
extern float DAT_145a5cf6c;

void FUN_142a72e70()
{
    DAT_145a5cf6c = DAT_145a5cf68;
}
}   // namespace f4m_142a72e70

// @f4 0x142a72e90
namespace f4m_142a72e90 {
extern float DAT_145a5cf68;
extern float DAT_145a5cf70;

void FUN_142a72e90()
{
    DAT_145a5cf70 = DAT_145a5cf68;
}
}   // namespace f4m_142a72e90

// @f4 0x142a72eb0
namespace f4m_142a72eb0 {
extern float DAT_145a5cf7c;
extern float DAT_145a5cfa0;
extern float DAT_145a5cfa4;
extern float DAT_145a5cfa8;

void FUN_142a72eb0()
{
	DAT_145a5cfa0 = DAT_145a5cf7c;
	DAT_145a5cfa4 = DAT_145a5cf7c;
	DAT_145a5cfa8 = DAT_145a5cf7c;
}
}   // namespace f4m_142a72eb0

// @f4 0x142a72ee0
namespace f4m_142a72ee0 {
extern float DAT_14375705c;
extern float DAT_145a5cf90;
extern float DAT_145a5cf94;
extern float DAT_145a5cf98;

void FUN_142a72ee0()
{
	DAT_145a5cf90 = DAT_14375705c;
	DAT_145a5cf94 = DAT_14375705c;
	DAT_145a5cf98 = DAT_14375705c;
}
}   // namespace f4m_142a72ee0

// @f4 0x142a72f10
namespace f4m_142a72f10 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc5ca0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a72f10() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc5ca0);
}
}   // namespace f4m_142a72f10

// @f4 0x142a72f40
namespace f4m_142a72f40 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a72f40()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a72f40

// @f4 0x142a72f50
namespace f4m_142a72f50 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5d00;

void FUN_142a72f50()
{
    FUN_142936bcc(&DAT_142bc5d00);
}
}   // namespace f4m_142a72f50

// @f4 0x142a72f60
namespace f4m_142a72f60 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5d10;

void FUN_142a72f60()
{
    FUN_142936bcc(&DAT_142bc5d10);
}
}   // namespace f4m_142a72f60

// @f4 0x142a72f70
namespace f4m_142a72f70 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5d20;

void FUN_142a72f70()
{
    FUN_142936bcc(&DAT_142bc5d20);
}
}   // namespace f4m_142a72f70

// @f4 0x142a72f80
namespace f4m_142a72f80 {
extern float DAT_145a5d018;
extern float DAT_142c494e8;
extern float DAT_145a5d024;

void FUN_142a72f80()
{
	DAT_145a5d024 = DAT_142c494e8 * DAT_145a5d018;
}
}   // namespace f4m_142a72f80

// @f4 0x142a72fa0
namespace f4m_142a72fa0 {
extern float DAT_143757060;
extern float DAT_145a5d018;

void FUN_142a72fa0()
{
    DAT_145a5d018 = DAT_143757060;
}
}   // namespace f4m_142a72fa0

// @f4 0x142a72fc0
namespace f4m_142a72fc0 {
extern unsigned char DAT_145a5d010[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a72fc0()
{
	FUN_1414a5bf0(DAT_145a5d010, 0);
}
}   // namespace f4m_142a72fc0

// @f4 0x142a72fd0
namespace f4m_142a72fd0 {
extern float DAT_143757094;
extern float DAT_145a5d02c;

float FUN_142a72fd0()
{
    DAT_145a5d02c = 1.0f / DAT_143757094;
    return 1.0f / DAT_143757094;
}
}   // namespace f4m_142a72fd0

// @f4 0x142a72ff0
namespace f4m_142a72ff0 {
extern float DAT_145a5d024;
extern float DAT_145a5d028;

void FUN_142a72ff0()
{
    DAT_145a5d028 = DAT_145a5d024;
}
}   // namespace f4m_142a72ff0

// src/f4staging/f4blk_142a90000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a97000
namespace f4m_142a97000 {
extern float DAT_143787170;
extern float DAT_145a6aa48;

void FUN_142a97000()
{
    DAT_145a6aa48 = DAT_143787170;
}
}   // namespace f4m_142a97000

// @f4 0x142a97020
namespace f4m_142a97020 {
extern unsigned char DAT_145a6aa40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a97020()
{
	FUN_1414a5bf0(DAT_145a6aa40, 0);
}
}   // namespace f4m_142a97020

// @f4 0x142a97030
namespace f4m_142a97030 {
extern float DAT_1437871a4;
extern float DAT_145a6aa5c;

float FUN_142a97030()
{
    DAT_145a6aa5c = 1.0f / DAT_1437871a4;
    return 1.0f / DAT_1437871a4;
}
}   // namespace f4m_142a97030

// @f4 0x142a97050
namespace f4m_142a97050 {
extern float DAT_145a6aa54;
extern float DAT_145a6aa58;

void FUN_142a97050()
{
    DAT_145a6aa58 = DAT_145a6aa54;
}
}   // namespace f4m_142a97050

// @f4 0x142a97070
namespace f4m_142a97070 {
extern float DAT_145a6aa48;
extern float DAT_145a6aa4c;

void FUN_142a97070()
{
    DAT_145a6aa4c = DAT_145a6aa48;
}
}   // namespace f4m_142a97070

// @f4 0x142a97090
namespace f4m_142a97090 {
extern float DAT_145a6aa48;
extern float DAT_145a6aa50;

void FUN_142a97090()
{
    DAT_145a6aa50 = DAT_145a6aa48;
}
}   // namespace f4m_142a97090

// @f4 0x142a970b0
namespace f4m_142a970b0 {
extern float DAT_145a6aa5c;
extern float DAT_145a6aa70;
extern float DAT_145a6aa74;
extern float DAT_145a6aa78;

void FUN_142a970b0()
{
	DAT_145a6aa70 = DAT_145a6aa5c;
	DAT_145a6aa74 = DAT_145a6aa5c;
	DAT_145a6aa78 = DAT_145a6aa5c;
}
}   // namespace f4m_142a970b0

// @f4 0x142a970e0
namespace f4m_142a970e0 {
extern float DAT_1437871a4;
extern float DAT_145a6aa60;
extern float DAT_145a6aa64;
extern float DAT_145a6aa68;

void FUN_142a970e0()
{
	DAT_145a6aa60 = DAT_1437871a4;
	DAT_145a6aa64 = DAT_1437871a4;
	DAT_145a6aa68 = DAT_1437871a4;
}
}   // namespace f4m_142a970e0

// @f4 0x142a97110
namespace f4m_142a97110 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd57c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a97110() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd57c0);
}
}   // namespace f4m_142a97110

// @f4 0x142a97140
namespace f4m_142a97140 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a97140()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a97140

// @f4 0x142a97150
namespace f4m_142a97150 {
void FUN_142bd5820();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97150()
{
    FUN_142936bcc(FUN_142bd5820);
}
}   // namespace f4m_142a97150

// @f4 0x142a97160
namespace f4m_142a97160 {
void FUN_142bd5830();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97160()
{
    FUN_142936bcc(FUN_142bd5830);
}
}   // namespace f4m_142a97160

// @f4 0x142a97170
namespace f4m_142a97170 {
void FUN_142bd5840();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97170()
{
    FUN_142936bcc(FUN_142bd5840);
}
}   // namespace f4m_142a97170

// @f4 0x142a97180
namespace f4m_142a97180 {
void FUN_142bd5850();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97180()
{
    FUN_142936bcc(FUN_142bd5850);
}
}   // namespace f4m_142a97180

// @f4 0x142a97190
namespace f4m_142a97190 {
void FUN_142bd5860();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97190()
{
    FUN_142936bcc(FUN_142bd5860);
}
}   // namespace f4m_142a97190

// @f4 0x142a971a0
namespace f4m_142a971a0 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145a6aab0;
extern uint8_t DAT_145a6ac98;
}

// src: string ModelReferenceEffect; registers this Gamebryo type.
void RegisterType_ModelReferenceEffect()
{
    FUN_141ba6400(&DAT_145a6aab0, "ModelReferenceEffect", &DAT_145a6ac98);
}
}   // namespace f4m_142a971a0

// @f4 0x142a971c0
namespace f4m_142a971c0 {
void FUN_142bd5870();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a971c0()
{
    FUN_142936bcc(FUN_142bd5870);
}
}   // namespace f4m_142a971c0

// @f4 0x142a971d0
namespace f4m_142a971d0 {
extern float DAT_145a6aa98;
extern float DAT_142c494e8;
extern float DAT_145a6aaa4;

void FUN_142a971d0()
{
	DAT_145a6aaa4 = DAT_142c494e8 * DAT_145a6aa98;
}
}   // namespace f4m_142a971d0

// @f4 0x142a971f0
namespace f4m_142a971f0 {
extern float DAT_1437871a8;
extern float DAT_145a6aa98;

void FUN_142a971f0()
{
    DAT_145a6aa98 = DAT_1437871a8;
}
}   // namespace f4m_142a971f0

// @f4 0x142a97210
namespace f4m_142a97210 {
extern unsigned char DAT_145a6aa90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a97210()
{
	FUN_1414a5bf0(DAT_145a6aa90, 0);
}
}   // namespace f4m_142a97210

// @f4 0x142a97220
namespace f4m_142a97220 {
extern float DAT_14378720c;
extern float DAT_145a6aaac;

void FUN_142a97220()
{
    DAT_145a6aaac = 1.0f / DAT_14378720c;
}
}   // namespace f4m_142a97220

// @f4 0x142a97240
namespace f4m_142a97240 {
extern float DAT_145a6aaa4;
extern float DAT_145a6aaa8;

void FUN_142a97240()
{
    DAT_145a6aaa8 = DAT_145a6aaa4;
}
}   // namespace f4m_142a97240

// @f4 0x142a97260
namespace f4m_142a97260 {
extern float DAT_145a6aa98;
extern float DAT_145a6aa9c;

void FUN_142a97260()
{
    DAT_145a6aa9c = DAT_145a6aa98;
}
}   // namespace f4m_142a97260

// @f4 0x142a97280
namespace f4m_142a97280 {
extern float DAT_145a6aa98;
extern float DAT_145a6aaa0;

void FUN_142a97280()
{
    DAT_145a6aaa0 = DAT_145a6aa98;
}
}   // namespace f4m_142a97280

// @f4 0x142a972a0
namespace f4m_142a972a0 {
extern unsigned char DAT_143787218[];
void FUN_14072e470(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd58a0();

void FUN_142a972a0()
{
    FUN_14072e470(9, DAT_143787218);
    FUN_142936bcc(FUN_142bd58a0);
}
}   // namespace f4m_142a972a0

// @f4 0x142a972d0
namespace f4m_142a972d0 {
extern float DAT_145a6aaac;
extern float DAT_145a6aad0;
extern float DAT_145a6aad4;
extern float DAT_145a6aad8;

void FUN_142a972d0()
{
	DAT_145a6aad0 = DAT_145a6aaac;
	DAT_145a6aad4 = DAT_145a6aaac;
	DAT_145a6aad8 = DAT_145a6aaac;
}
}   // namespace f4m_142a972d0

// @f4 0x142a97300
namespace f4m_142a97300 {
extern float DAT_14378720c;
extern float DAT_145a6aac0;
extern float DAT_145a6aac4;
extern float DAT_145a6aac8;

void FUN_142a97300()
{
	DAT_145a6aac0 = DAT_14378720c;
	DAT_145a6aac4 = DAT_14378720c;
	DAT_145a6aac8 = DAT_14378720c;
}
}   // namespace f4m_142a97300

// @f4 0x142a97330
namespace f4m_142a97330 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd58d0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a97330() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd58d0);
}
}   // namespace f4m_142a97330

// @f4 0x142a97360
namespace f4m_142a97360 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a97360()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a97360

// @f4 0x142a97370
namespace f4m_142a97370 {
void FUN_142bd5930();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97370()
{
    FUN_142936bcc(FUN_142bd5930);
}
}   // namespace f4m_142a97370

// @f4 0x142a97380
namespace f4m_142a97380 {
void FUN_142bd5940();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97380()
{
    FUN_142936bcc(FUN_142bd5940);
}
}   // namespace f4m_142a97380

// @f4 0x142a97390
namespace f4m_142a97390 {
extern unsigned char DAT_145a6ab00[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a97390()
{
	FUN_1414a5bf0(DAT_145a6ab00, 0);
}
}   // namespace f4m_142a97390

// @f4 0x142a973a0
namespace f4m_142a973a0 {
void FUN_140c6b080(void* table, uint32_t id, void* first, void* unused, void* second);
void FUN_140c76e20();
void FUN_140c4e750();
extern char DAT_145a6ab08[];

// Registers entry 14 of the table at 0x145a6ab08 with its two handlers; runs once at startup.
void FUN_142a973a0()
{
    FUN_140c6b080(DAT_145a6ab08, 14, FUN_140c76e20, 0, FUN_140c4e750);
}
}   // namespace f4m_142a973a0

// @f4 0x142a97450
namespace f4m_142a97450 {
extern float DAT_145a6ab18;
extern float DAT_142c494e8;
extern float DAT_145a6ab24;

void FUN_142a97450()
{
	DAT_145a6ab24 = DAT_142c494e8 * DAT_145a6ab18;
}
}   // namespace f4m_142a97450

// @f4 0x142a97470
namespace f4m_142a97470 {
extern float DAT_1437872f8;
extern float DAT_145a6ab18;

void FUN_142a97470()
{
    DAT_145a6ab18 = DAT_1437872f8;
}
}   // namespace f4m_142a97470

// @f4 0x142a97490
namespace f4m_142a97490 {
extern unsigned char DAT_145a6ab10[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a97490()
{
	FUN_1414a5bf0(DAT_145a6ab10, 0);
}
}   // namespace f4m_142a97490

// @f4 0x142a974a0
namespace f4m_142a974a0 {
extern int DAT_145a6ab34;

void FUN_142a974a0()
{
    DAT_145a6ab34 = 0;
}
}   // namespace f4m_142a974a0

// @f4 0x142a974b0
namespace f4m_142a974b0 {
extern float DAT_143787334;
extern float DAT_145a6ab2c;

float FUN_142a974b0()
{
    DAT_145a6ab2c = 1.0f / DAT_143787334;
    return 1.0f / DAT_143787334;
}
}   // namespace f4m_142a974b0

// @f4 0x142a974d0
namespace f4m_142a974d0 {
extern float DAT_145a6ab24;
extern float DAT_145a6ab28;

void FUN_142a974d0()
{
    DAT_145a6ab28 = DAT_145a6ab24;
}
}   // namespace f4m_142a974d0

// @f4 0x142a974f0
namespace f4m_142a974f0 {
extern float DAT_145a6ab18;
extern float DAT_145a6ab1c;

void FUN_142a974f0()
{
    DAT_145a6ab1c = DAT_145a6ab18;
}
}   // namespace f4m_142a974f0

// @f4 0x142a97510
namespace f4m_142a97510 {
extern float DAT_145a6ab18;
extern float DAT_145a6ab20;

void FUN_142a97510()
{
    DAT_145a6ab20 = DAT_145a6ab18;
}
}   // namespace f4m_142a97510

// @f4 0x142a97530
namespace f4m_142a97530 {
extern float DAT_145a6ab2c;
extern float DAT_145a6ab50;
extern float DAT_145a6ab54;
extern float DAT_145a6ab58;

void FUN_142a97530()
{
	DAT_145a6ab50 = DAT_145a6ab2c;
	DAT_145a6ab54 = DAT_145a6ab2c;
	DAT_145a6ab58 = DAT_145a6ab2c;
}
}   // namespace f4m_142a97530

// @f4 0x142a97560
namespace f4m_142a97560 {
extern const float DAT_143787334;
extern float DAT_145a6ab40;
extern float DAT_145a6ab44;
extern float DAT_145a6ab48;

// Static initializer: sets three global floats to the same constant.
void FUN_142a97560()
{
    DAT_145a6ab40 = DAT_143787334;
    DAT_145a6ab44 = DAT_143787334;
    DAT_145a6ab48 = DAT_143787334;
}
}   // namespace f4m_142a97560

// @f4 0x142a97590
namespace f4m_142a97590 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd59f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a97590() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd59f0);
}
}   // namespace f4m_142a97590

// @f4 0x142a975c0
namespace f4m_142a975c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a975c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a975c0

// @f4 0x142a975d0
namespace f4m_142a975d0 {
void FUN_142bd5a50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a975d0()
{
    FUN_142936bcc(FUN_142bd5a50);
}
}   // namespace f4m_142a975d0

// @f4 0x142a975e0
namespace f4m_142a975e0 {
void FUN_142bd5a60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a975e0()
{
    FUN_142936bcc(FUN_142bd5a60);
}
}   // namespace f4m_142a975e0

// @f4 0x142a975f0
namespace f4m_142a975f0 {
extern unsigned char DAT_145a6ab68[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a975f0()
{
	FUN_1414a5bf0(DAT_145a6ab68, 0);
}
}   // namespace f4m_142a975f0

// @f4 0x142a97600
namespace f4m_142a97600 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5a70();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a97600() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5a70);
}
}   // namespace f4m_142a97600

// @f4 0x142a97630
namespace f4m_142a97630 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a97630()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a97630

// @f4 0x142a97640
namespace f4m_142a97640 {
void FUN_142bd5ad0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97640()
{
    FUN_142936bcc(FUN_142bd5ad0);
}
}   // namespace f4m_142a97640

// @f4 0x142a97650
namespace f4m_142a97650 {
void FUN_142bd5ae0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97650()
{
    FUN_142936bcc(FUN_142bd5ae0);
}
}   // namespace f4m_142a97650

// @f4 0x142a97660
namespace f4m_142a97660 {
void FUN_142bd5af0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97660()
{
    FUN_142936bcc(FUN_142bd5af0);
}
}   // namespace f4m_142a97660

// @f4 0x142a97670
namespace f4m_142a97670 {
void FUN_142bd5b00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97670()
{
    FUN_142936bcc(FUN_142bd5b00);
}
}   // namespace f4m_142a97670

// @f4 0x142a97680
namespace f4m_142a97680 {
extern float DAT_145a6ab78;
extern float DAT_142c494e8;
extern float DAT_145a6ab84;

void FUN_142a97680()
{
	DAT_145a6ab84 = DAT_142c494e8 * DAT_145a6ab78;
}
}   // namespace f4m_142a97680

// @f4 0x142a976a0
namespace f4m_142a976a0 {
extern float DAT_143787338;
extern float DAT_145a6ab78;

void FUN_142a976a0()
{
    DAT_145a6ab78 = DAT_143787338;
}
}   // namespace f4m_142a976a0

// @f4 0x142a976c0
namespace f4m_142a976c0 {
extern unsigned char DAT_145a6ab70[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a976c0()
{
	FUN_1414a5bf0(DAT_145a6ab70, 0);
}
}   // namespace f4m_142a976c0

// @f4 0x142a976d0
namespace f4m_142a976d0 {
extern float DAT_14378736c;
extern float DAT_145a6ab8c;

float FUN_142a976d0()
{
    DAT_145a6ab8c = 1.0f / DAT_14378736c;
    return 1.0f / DAT_14378736c;
}
}   // namespace f4m_142a976d0

// @f4 0x142a976f0
namespace f4m_142a976f0 {
extern float DAT_145a6ab84;
extern float DAT_145a6ab88;

void FUN_142a976f0()
{
    DAT_145a6ab88 = DAT_145a6ab84;
}
}   // namespace f4m_142a976f0

// @f4 0x142a97710
namespace f4m_142a97710 {
extern float DAT_145a6ab78;
extern float DAT_145a6ab7c;

void FUN_142a97710()
{
    DAT_145a6ab7c = DAT_145a6ab78;
}
}   // namespace f4m_142a97710

// @f4 0x142a97730
namespace f4m_142a97730 {
extern float DAT_145a6ab78;
extern float DAT_145a6ab80;

void FUN_142a97730()
{
    DAT_145a6ab80 = DAT_145a6ab78;
}
}   // namespace f4m_142a97730

// @f4 0x142a97750
namespace f4m_142a97750 {
extern unsigned char DAT_145a6ab90[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c78920();
void FUN_140c78a70();

void FUN_142a97750()
{
    FUN_140c6b080(DAT_145a6ab90, 16, FUN_140c78920, 0, FUN_140c78a70);
}
}   // namespace f4m_142a97750

// @f4 0x142a97780
namespace f4m_142a97780 {
extern float DAT_145a6ab8c;
extern float DAT_145a6abb0;
extern float DAT_145a6abb4;
extern float DAT_145a6abb8;

void FUN_142a97780()
{
	DAT_145a6abb0 = DAT_145a6ab8c;
	DAT_145a6abb4 = DAT_145a6ab8c;
	DAT_145a6abb8 = DAT_145a6ab8c;
}
}   // namespace f4m_142a97780

// @f4 0x142a977b0
namespace f4m_142a977b0 {
extern float DAT_14378736c;
extern float DAT_145a6aba0;
extern float DAT_145a6aba4;
extern float DAT_145a6aba8;

void FUN_142a977b0()
{
	DAT_145a6aba0 = DAT_14378736c;
	DAT_145a6aba4 = DAT_14378736c;
	DAT_145a6aba8 = DAT_14378736c;
}
}   // namespace f4m_142a977b0

// @f4 0x142a977e0
namespace f4m_142a977e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5b10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a977e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5b10);
}
}   // namespace f4m_142a977e0

// @f4 0x142a97810
namespace f4m_142a97810 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a97810()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a97810

// @f4 0x142a97820
namespace f4m_142a97820 {
void FUN_142bd5b70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97820()
{
    FUN_142936bcc(FUN_142bd5b70);
}
}   // namespace f4m_142a97820

// @f4 0x142a97830
namespace f4m_142a97830 {
void FUN_142bd5b80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97830()
{
    FUN_142936bcc(FUN_142bd5b80);
}
}   // namespace f4m_142a97830

// @f4 0x142a97840
namespace f4m_142a97840 {
void FUN_142bd5b90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97840()
{
    FUN_142936bcc(FUN_142bd5b90);
}
}   // namespace f4m_142a97840

// @f4 0x142a97850
namespace f4m_142a97850 {
void FUN_142bd5ba0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97850()
{
    FUN_142936bcc(FUN_142bd5ba0);
}
}   // namespace f4m_142a97850

// @f4 0x142a97860
namespace f4m_142a97860 {
extern float DAT_145a6abc8;
extern float DAT_142c494e8;
extern float DAT_145a6abd4;

void FUN_142a97860()
{
	DAT_145a6abd4 = DAT_142c494e8 * DAT_145a6abc8;
}
}   // namespace f4m_142a97860

// @f4 0x142a97880
namespace f4m_142a97880 {
extern float DAT_1437873a0;
extern float DAT_145a6abc8;

void FUN_142a97880()
{
    DAT_145a6abc8 = DAT_1437873a0;
}
}   // namespace f4m_142a97880

// @f4 0x142a978a0
namespace f4m_142a978a0 {
extern unsigned char DAT_145a6abc0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a978a0()
{
	FUN_1414a5bf0(DAT_145a6abc0, 0);
}
}   // namespace f4m_142a978a0

// @f4 0x142a978b0
namespace f4m_142a978b0 {
extern float DAT_1437873d4;
extern float DAT_145a6abdc;

float FUN_142a978b0()
{
    DAT_145a6abdc = 1.0f / DAT_1437873d4;
    return 1.0f / DAT_1437873d4;
}
}   // namespace f4m_142a978b0

// @f4 0x142a978d0
namespace f4m_142a978d0 {
extern float DAT_145a6abd4;
extern float DAT_145a6abd8;

void FUN_142a978d0()
{
    DAT_145a6abd8 = DAT_145a6abd4;
}
}   // namespace f4m_142a978d0

// @f4 0x142a978f0
namespace f4m_142a978f0 {
extern float DAT_145a6abd4;
extern float DAT_145a6abe0;

void FUN_142a978f0()
{
    DAT_145a6abe0 = DAT_145a6abd4;
}
}   // namespace f4m_142a978f0

// @f4 0x142a97910
namespace f4m_142a97910 {
extern float DAT_145a6abc8;
extern float DAT_145a6abcc;

void FUN_142a97910()
{
    DAT_145a6abcc = DAT_145a6abc8;
}
}   // namespace f4m_142a97910

// @f4 0x142a97930
namespace f4m_142a97930 {
extern float DAT_145a6abc8;
extern float DAT_145a6abd0;

void FUN_142a97930()
{
    DAT_145a6abd0 = DAT_145a6abc8;
}
}   // namespace f4m_142a97930

// @f4 0x142a97950
namespace f4m_142a97950 {
extern unsigned char DAT_145a6abe4[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c79010();
void FUN_140c79240();

void FUN_142a97950()
{
    FUN_140c6b080(DAT_145a6abe4, 21, FUN_140c79010, 0, FUN_140c79240);
}
}   // namespace f4m_142a97950

// @f4 0x142a97980
namespace f4m_142a97980 {
extern float DAT_145a6abdc;
extern float DAT_145a6ac00;
extern float DAT_145a6ac04;
extern float DAT_145a6ac08;

void FUN_142a97980()
{
	DAT_145a6ac00 = DAT_145a6abdc;
	DAT_145a6ac04 = DAT_145a6abdc;
	DAT_145a6ac08 = DAT_145a6abdc;
}
}   // namespace f4m_142a97980

// @f4 0x142a979b0
namespace f4m_142a979b0 {
extern float DAT_1437873d4;
extern float DAT_145a6abf0;
extern float DAT_145a6abf4;
extern float DAT_145a6abf8;

void FUN_142a979b0()
{
	DAT_145a6abf0 = DAT_1437873d4;
	DAT_145a6abf4 = DAT_1437873d4;
	DAT_145a6abf8 = DAT_1437873d4;
}
}   // namespace f4m_142a979b0

// @f4 0x142a979e0
namespace f4m_142a979e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5bb0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a979e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5bb0);
}
}   // namespace f4m_142a979e0

// @f4 0x142a97a10
namespace f4m_142a97a10 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a97a10()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a97a10

// @f4 0x142a97a20
namespace f4m_142a97a20 {
void FUN_142bd5c10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97a20()
{
    FUN_142936bcc(FUN_142bd5c10);
}
}   // namespace f4m_142a97a20

// @f4 0x142a97a30
namespace f4m_142a97a30 {
void FUN_142bd5c20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97a30()
{
    FUN_142936bcc(FUN_142bd5c20);
}
}   // namespace f4m_142a97a30

// @f4 0x142a97a40
namespace f4m_142a97a40 {
void FUN_142bd5c30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97a40()
{
    FUN_142936bcc(FUN_142bd5c30);
}
}   // namespace f4m_142a97a40

// @f4 0x142a97a50
namespace f4m_142a97a50 {
extern unsigned char DAT_145a6ac10[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a97a50()
{
	FUN_1414a5bf0(DAT_145a6ac10, 0);
}
}   // namespace f4m_142a97a50

// @f4 0x142a97a60
namespace f4m_142a97a60 {
extern unsigned char DAT_145a6ac18[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c799b0();
void FUN_140c8aa70();

void FUN_142a97a60()
{
    FUN_140c6b080(DAT_145a6ac18, 34, FUN_140c799b0, 0, FUN_140c8aa70);
}
}   // namespace f4m_142a97a60

// @f4 0x142a97b10
namespace f4m_142a97b10 {
extern float DAT_145a6ac2c;
extern float DAT_142c494e8;
extern float DAT_145a6ac28;

void FUN_142a97b10()
{
	DAT_145a6ac28 = DAT_142c494e8 * DAT_145a6ac2c;
}
}   // namespace f4m_142a97b10

// @f4 0x142a97b30
namespace f4m_142a97b30 {
extern float DAT_143787430;
extern float DAT_145a6ac2c;

void FUN_142a97b30()
{
    DAT_145a6ac2c = DAT_143787430;
}
}   // namespace f4m_142a97b30

// @f4 0x142a97b50
namespace f4m_142a97b50 {
extern unsigned char DAT_145a6ac20[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a97b50()
{
	FUN_1414a5bf0(DAT_145a6ac20, 0);
}
}   // namespace f4m_142a97b50

// @f4 0x142a97b60
namespace f4m_142a97b60 {
extern float DAT_143787464;
extern float DAT_145a6ac40;

float FUN_142a97b60()
{
    DAT_145a6ac40 = 1.0f / DAT_143787464;
    return 1.0f / DAT_143787464;
}
}   // namespace f4m_142a97b60

// @f4 0x142a97b80
namespace f4m_142a97b80 {
extern float DAT_145a6ac28;
extern float DAT_145a6ac3c;

void FUN_142a97b80()
{
    DAT_145a6ac3c = DAT_145a6ac28;
}
}   // namespace f4m_142a97b80

// @f4 0x142a97ba0
namespace f4m_142a97ba0 {
extern float DAT_145a6ac28;
extern float DAT_145a6ac30;

void FUN_142a97ba0()
{
    DAT_145a6ac30 = DAT_145a6ac28;
}
}   // namespace f4m_142a97ba0

// @f4 0x142a97bc0
namespace f4m_142a97bc0 {
extern float DAT_145a6ac2c;
extern float DAT_145a6ac34;

void FUN_142a97bc0()
{
    DAT_145a6ac34 = DAT_145a6ac2c;
}
}   // namespace f4m_142a97bc0

// @f4 0x142a97be0
namespace f4m_142a97be0 {
extern float DAT_145a6ac2c;
extern float DAT_145a6ac38;

void FUN_142a97be0()
{
    DAT_145a6ac38 = DAT_145a6ac2c;
}
}   // namespace f4m_142a97be0

// @f4 0x142a97c00
namespace f4m_142a97c00 {
extern unsigned char DAT_145a6ac45[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c7b130();
void FUN_140c7b3e0();

void FUN_142a97c00()
{
    FUN_140c6b080(DAT_145a6ac45, 47, FUN_140c7b3e0, 0, FUN_140c7b130);
}
}   // namespace f4m_142a97c00

// @f4 0x142a97c30
namespace f4m_142a97c30 {
extern unsigned char DAT_145a6ac44[];

void FUN_140c6b080(void*, uint32_t, void (*)(), int, void (*)());
void FUN_140c7b130();
void FUN_140c7b310();

void FUN_142a97c30()
{
    FUN_140c6b080(DAT_145a6ac44, 22, FUN_140c7b310, 0, FUN_140c7b130);
}
}   // namespace f4m_142a97c30

// @f4 0x142a97c60
namespace f4m_142a97c60 {
extern float DAT_145a6ac40;
extern float DAT_145a6ac60;
extern float DAT_145a6ac64;
extern float DAT_145a6ac68;

void FUN_142a97c60()
{
	DAT_145a6ac60 = DAT_145a6ac40;
	DAT_145a6ac64 = DAT_145a6ac40;
	DAT_145a6ac68 = DAT_145a6ac40;
}
}   // namespace f4m_142a97c60

// @f4 0x142a97c90
namespace f4m_142a97c90 {
extern float DAT_143787464;
extern float DAT_145a6ac50;
extern float DAT_145a6ac54;
extern float DAT_145a6ac58;

void FUN_142a97c90()
{
	DAT_145a6ac50 = DAT_143787464;
	DAT_145a6ac54 = DAT_143787464;
	DAT_145a6ac58 = DAT_143787464;
}
}   // namespace f4m_142a97c90

// @f4 0x142a97cc0
namespace f4m_142a97cc0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5ce0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a97cc0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5ce0);
}
}   // namespace f4m_142a97cc0

// @f4 0x142a97cf0
namespace f4m_142a97cf0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a97cf0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a97cf0

// @f4 0x142a97d00
namespace f4m_142a97d00 {
void FUN_142bd5d40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97d00()
{
    FUN_142936bcc(FUN_142bd5d40);
}
}   // namespace f4m_142a97d00

// @f4 0x142a97d10
namespace f4m_142a97d10 {
void FUN_142bd5d50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97d10()
{
    FUN_142936bcc(FUN_142bd5d50);
}
}   // namespace f4m_142a97d10

// @f4 0x142a97d20
namespace f4m_142a97d20 {
void FUN_142bd5d60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97d20()
{
    FUN_142936bcc(FUN_142bd5d60);
}
}   // namespace f4m_142a97d20

// @f4 0x142a97d30
namespace f4m_142a97d30 {
void FUN_142bd5d70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97d30()
{
    FUN_142936bcc(FUN_142bd5d70);
}
}   // namespace f4m_142a97d30

// @f4 0x142a97d40
namespace f4m_142a97d40 {
void FUN_142bd5d80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a97d40()
{
    FUN_142936bcc(FUN_142bd5d80);
}
}   // namespace f4m_142a97d40

// @f4 0x142a97d50
namespace f4m_142a97d50 {
extern "C" {
void FUN_141ba6400(void* a, const char* name, void* c);
extern uint8_t DAT_145a6ac98;
extern uint8_t DAT_145a05dd8;
}

// src: string ReferenceEffect; registers this Gamebryo type.
void RegisterType_ReferenceEffect()
{
    FUN_141ba6400(&DAT_145a6ac98, "ReferenceEffect", &DAT_145a05dd8);
}
}   // namespace f4m_142a97d50

// @f4 0x142a97d70
namespace f4m_142a97d70 {
void FUN_142936bcc(void (*)());
void FUN_142bd5d90();

void FUN_142a97d70()
{
    FUN_142936bcc(FUN_142bd5d90);
}
}   // namespace f4m_142a97d70

// @f4 0x142a97d80
namespace f4m_142a97d80 {
extern float DAT_145a6ac80;
extern float DAT_142c494e8;
extern float DAT_145a6ac8c;

void FUN_142a97d80()
{
	DAT_145a6ac8c = DAT_142c494e8 * DAT_145a6ac80;
}
}   // namespace f4m_142a97d80

// @f4 0x142a97da0
namespace f4m_142a97da0 {
extern float DAT_143787490;
extern float DAT_145a6ac80;

void FUN_142a97da0()
{
    DAT_145a6ac80 = DAT_143787490;
}
}   // namespace f4m_142a97da0

// @f4 0x142a97dc0
namespace f4m_142a97dc0 {
extern unsigned char DAT_145a6ac78[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a97dc0()
{
	FUN_1414a5bf0(DAT_145a6ac78, 0);
}
}   // namespace f4m_142a97dc0

// @f4 0x142a97dd0
namespace f4m_142a97dd0 {
extern float DAT_1437874f4;
extern float DAT_145a6ac94;

float FUN_142a97dd0()
{
    DAT_145a6ac94 = 1.0f / DAT_1437874f4;
    return 1.0f / DAT_1437874f4;
}
}   // namespace f4m_142a97dd0

// @f4 0x142a97df0
namespace f4m_142a97df0 {
extern float DAT_145a6ac8c;
extern float DAT_145a6ac90;

void FUN_142a97df0()
{
    DAT_145a6ac90 = DAT_145a6ac8c;
}
}   // namespace f4m_142a97df0

// @f4 0x142a97e10
namespace f4m_142a97e10 {
extern float DAT_145a6ac80;
extern float DAT_145a6ac84;

void FUN_142a97e10()
{
    DAT_145a6ac84 = DAT_145a6ac80;
}
}   // namespace f4m_142a97e10

// @f4 0x142a97e30
namespace f4m_142a97e30 {
extern float DAT_145a6ac80;
extern float DAT_145a6ac88;

void FUN_142a97e30()
{
    DAT_145a6ac88 = DAT_145a6ac80;
}
}   // namespace f4m_142a97e30

// @f4 0x142a97e50
namespace f4m_142a97e50 {
extern unsigned char DAT_1437874f8[];
void FUN_14072e470(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142bd5da0();

void FUN_142a97e50()
{
    FUN_14072e470(8, DAT_1437874f8);
    FUN_142936bcc(FUN_142bd5da0);
}
}   // namespace f4m_142a97e50

// @f4 0x142a97e80
namespace f4m_142a97e80 {
extern float DAT_145a6ac94;
extern float DAT_145a6acc0;
extern float DAT_145a6acc4;
extern float DAT_145a6acc8;

void FUN_142a97e80()
{
	DAT_145a6acc0 = DAT_145a6ac94;
	DAT_145a6acc4 = DAT_145a6ac94;
	DAT_145a6acc8 = DAT_145a6ac94;
}
}   // namespace f4m_142a97e80

// @f4 0x142a97eb0
namespace f4m_142a97eb0 {
extern float DAT_1437874f4;
extern float DAT_145a6acb0;
extern float DAT_145a6acb4;
extern float DAT_145a6acb8;

void FUN_142a97eb0()
{
	DAT_145a6acb0 = DAT_1437874f4;
	DAT_145a6acb4 = DAT_1437874f4;
	DAT_145a6acb8 = DAT_1437874f4;
}
}   // namespace f4m_142a97eb0

// @f4 0x142a97ee0
namespace f4m_142a97ee0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bd5dd0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a97ee0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bd5dd0);
}
}   // namespace f4m_142a97ee0

// @f4 0x142a97f10
namespace f4m_142a97f10 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142a97f10()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142a97f10

// @f4 0x142a97f20
namespace f4m_142a97f20 {
void FUN_142936bcc(void (*)());
void FUN_142bd5e30();

void FUN_142a97f20()
{
    FUN_142936bcc(FUN_142bd5e30);
}
}   // namespace f4m_142a97f20

// @f4 0x142a97f30
namespace f4m_142a97f30 {
void FUN_142936bcc(void (*)());
void FUN_142bd5e40();

void FUN_142a97f30()
{
    FUN_142936bcc(FUN_142bd5e40);
}
}   // namespace f4m_142a97f30

// @f4 0x142a97f40
namespace f4m_142a97f40 {
void FUN_142936bcc(void (*)());
void FUN_142bd5e50();

void FUN_142a97f40()
{
    FUN_142936bcc(FUN_142bd5e50);
}
}   // namespace f4m_142a97f40

// @f4 0x142a97f50
namespace f4m_142a97f50 {
void FUN_142936bcc(void (*)());
void FUN_142bd5e60();

void FUN_142a97f50()
{
    FUN_142936bcc(FUN_142bd5e60);
}
}   // namespace f4m_142a97f50

// @f4 0x142a97f60
namespace f4m_142a97f60 {
void FUN_142936bcc(void (*)());
void FUN_142bd5e70();

void FUN_142a97f60()
{
    FUN_142936bcc(FUN_142bd5e70);
}
}   // namespace f4m_142a97f60

// @f4 0x142a97f70
namespace f4m_142a97f70 {
extern float DAT_145a6acdc;
extern float DAT_142c494e8;
extern float DAT_145a6acd8;

void FUN_142a97f70()
{
	DAT_145a6acd8 = DAT_142c494e8 * DAT_145a6acdc;
}
}   // namespace f4m_142a97f70

// @f4 0x142a97f90
namespace f4m_142a97f90 {
extern float DAT_143787548;
extern float DAT_145a6acdc;

void FUN_142a97f90()
{
    DAT_145a6acdc = DAT_143787548;
}
}   // namespace f4m_142a97f90

// @f4 0x142a97fb0
namespace f4m_142a97fb0 {
extern unsigned char DAT_145a6acd0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a97fb0()
{
	FUN_1414a5bf0(DAT_145a6acd0, 0);
}
}   // namespace f4m_142a97fb0

// @f4 0x142a97fc0
namespace f4m_142a97fc0 {
extern float DAT_1437875ac;
extern float DAT_145a6acf0;

float FUN_142a97fc0()
{
    DAT_145a6acf0 = 1.0f / DAT_1437875ac;
    return 1.0f / DAT_1437875ac;
}
}   // namespace f4m_142a97fc0

// @f4 0x142a97fe0
namespace f4m_142a97fe0 {
extern float DAT_145a6acd8;
extern float DAT_145a6acec;

void FUN_142a97fe0()
{
    DAT_145a6acec = DAT_145a6acd8;
}
}   // namespace f4m_142a97fe0

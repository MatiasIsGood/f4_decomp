// src/f4staging/f4blk_142a70000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a73010
namespace f4m_142a73010 {
extern float DAT_145a5d018;
extern float DAT_145a5d01c;

void FUN_142a73010()
{
    DAT_145a5d01c = DAT_145a5d018;
}
}   // namespace f4m_142a73010

// @f4 0x142a73030
namespace f4m_142a73030 {
extern float DAT_145a5d018;
extern float DAT_145a5d020;

void FUN_142a73030()
{
    DAT_145a5d020 = DAT_145a5d018;
}
}   // namespace f4m_142a73030

// @f4 0x142a73050
namespace f4m_142a73050 {
extern float DAT_145a5d02c;
extern float DAT_145a5d040;
extern float DAT_145a5d044;
extern float DAT_145a5d048;

void FUN_142a73050()
{
	DAT_145a5d040 = DAT_145a5d02c;
	DAT_145a5d044 = DAT_145a5d02c;
	DAT_145a5d048 = DAT_145a5d02c;
}
}   // namespace f4m_142a73050

// @f4 0x142a73080
namespace f4m_142a73080 {
extern float DAT_143757094;
extern float DAT_145a5d030;
extern float DAT_145a5d034;
extern float DAT_145a5d038;

void FUN_142a73080()
{
	DAT_145a5d030 = DAT_143757094;
	DAT_145a5d034 = DAT_143757094;
	DAT_145a5d038 = DAT_143757094;
}
}   // namespace f4m_142a73080

// @f4 0x142a730b0
namespace f4m_142a730b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc5d30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a730b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc5d30);
}
}   // namespace f4m_142a730b0

// @f4 0x142a730e0
namespace f4m_142a730e0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a730e0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a730e0

// @f4 0x142a730f0
namespace f4m_142a730f0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5d90;

void FUN_142a730f0()
{
    FUN_142936bcc(&DAT_142bc5d90);
}
}   // namespace f4m_142a730f0

// @f4 0x142a73100
namespace f4m_142a73100 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5da0;

void FUN_142a73100()
{
    FUN_142936bcc(&DAT_142bc5da0);
}
}   // namespace f4m_142a73100

// @f4 0x142a73110
namespace f4m_142a73110 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5db0;

void FUN_142a73110()
{
    FUN_142936bcc(&DAT_142bc5db0);
}
}   // namespace f4m_142a73110

// @f4 0x142a73120
namespace f4m_142a73120 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5c878;

void FUN_142a73120()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5c878 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a73120

// @f4 0x142a73140
namespace f4m_142a73140 {
extern float DAT_145a5d050;
extern float DAT_142c494e8;
extern float DAT_145a5d05c;

void FUN_142a73140()
{
	DAT_145a5d05c = DAT_142c494e8 * DAT_145a5d050;
}
}   // namespace f4m_142a73140

// @f4 0x142a73160
namespace f4m_142a73160 {
extern float DAT_14375709c;
extern float DAT_145a5d050;

void FUN_142a73160()
{
    DAT_145a5d050 = DAT_14375709c;
}
}   // namespace f4m_142a73160

// @f4 0x142a73180
namespace f4m_142a73180 {
extern unsigned char DAT_145a5d068[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a73180()
{
	FUN_1414a5bf0(DAT_145a5d068, 0);
}
}   // namespace f4m_142a73180

// @f4 0x142a73190
namespace f4m_142a73190 {
extern float DAT_1437570d0;
extern float DAT_145a5d064;

float FUN_142a73190()
{
    DAT_145a5d064 = 1.0f / DAT_1437570d0;
    return 1.0f / DAT_1437570d0;
}
}   // namespace f4m_142a73190

// @f4 0x142a731b0
namespace f4m_142a731b0 {
extern float DAT_145a5d05c;
extern float DAT_145a5d060;

void FUN_142a731b0()
{
    DAT_145a5d060 = DAT_145a5d05c;
}
}   // namespace f4m_142a731b0

// @f4 0x142a731d0
namespace f4m_142a731d0 {
extern float DAT_145a5d050;
extern float DAT_145a5d054;

void FUN_142a731d0()
{
    DAT_145a5d054 = DAT_145a5d050;
}
}   // namespace f4m_142a731d0

// @f4 0x142a731f0
namespace f4m_142a731f0 {
extern float DAT_145a5d050;
extern float DAT_145a5d058;

void FUN_142a731f0()
{
    DAT_145a5d058 = DAT_145a5d050;
}
}   // namespace f4m_142a731f0

// @f4 0x142a73210
namespace f4m_142a73210 {
extern float DAT_145a5d064;
extern float DAT_145a5d080;
extern float DAT_145a5d084;
extern float DAT_145a5d088;

void FUN_142a73210()
{
	DAT_145a5d080 = DAT_145a5d064;
	DAT_145a5d084 = DAT_145a5d064;
	DAT_145a5d088 = DAT_145a5d064;
}
}   // namespace f4m_142a73210

// @f4 0x142a73240
namespace f4m_142a73240 {
extern float DAT_1437570d0;
extern float DAT_145a5d070;
extern float DAT_145a5d074;
extern float DAT_145a5d078;

void FUN_142a73240()
{
	DAT_145a5d070 = DAT_1437570d0;
	DAT_145a5d074 = DAT_1437570d0;
	DAT_145a5d078 = DAT_1437570d0;
}
}   // namespace f4m_142a73240

// @f4 0x142a73270
namespace f4m_142a73270 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc5dc0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a73270() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc5dc0);
}
}   // namespace f4m_142a73270

// @f4 0x142a732a0
namespace f4m_142a732a0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a732a0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a732a0

// @f4 0x142a732b0
namespace f4m_142a732b0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5e20;

void FUN_142a732b0()
{
    FUN_142936bcc(&DAT_142bc5e20);
}
}   // namespace f4m_142a732b0

// @f4 0x142a732c0
namespace f4m_142a732c0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5e30;

void FUN_142a732c0()
{
    FUN_142936bcc(&DAT_142bc5e30);
}
}   // namespace f4m_142a732c0

// @f4 0x142a732d0
namespace f4m_142a732d0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5e40;

void FUN_142a732d0()
{
    FUN_142936bcc(&DAT_142bc5e40);
}
}   // namespace f4m_142a732d0

// @f4 0x142a732e0
namespace f4m_142a732e0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5c970;

void FUN_142a732e0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5c970 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a732e0

// @f4 0x142a73300
namespace f4m_142a73300 {
struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145a5d0b0;
extern char DAT_142d0fe88;
extern char DAT_142d0fec8;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bc5e50();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142a73300() {
    FUN_141001360(&DAT_145a5d0b0, &DAT_142d0fec8);
    DAT_145a5d0b0.vtable = &DAT_142d0fe88;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145a5d0b0);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bc5e50);
}
}   // namespace f4m_142a73300

// @f4 0x142a73380
namespace f4m_142a73380 {
extern float DAT_145a5d090;
extern float DAT_142c494e8;
extern float DAT_145a5d09c;

void FUN_142a73380()
{
	DAT_145a5d09c = DAT_142c494e8 * DAT_145a5d090;
}
}   // namespace f4m_142a73380

// @f4 0x142a733a0
namespace f4m_142a733a0 {
extern float DAT_145a5d090;
extern float DAT_142c54434;
extern float DAT_145a5d0cc;

void FUN_142a733a0()
{
	DAT_145a5d0cc = DAT_142c54434 * DAT_145a5d090;
}
}   // namespace f4m_142a733a0

// @f4 0x142a733c0
namespace f4m_142a733c0 {
extern float DAT_1437570e4;
extern float DAT_145a5d090;

void FUN_142a733c0()
{
    DAT_145a5d090 = DAT_1437570e4;
}
}   // namespace f4m_142a733c0

// @f4 0x142a733e0
namespace f4m_142a733e0 {
extern float DAT_145a5d090;
extern float DAT_142c66a6c;
extern float DAT_145a5d0c8;

void FUN_142a733e0()
{
	DAT_145a5d0c8 = DAT_142c66a6c * DAT_145a5d090;
}
}   // namespace f4m_142a733e0

// @f4 0x142a73400
namespace f4m_142a73400 {
extern float DAT_145a5d090;
extern float DAT_142c9737c;
extern float DAT_145a5d0d0;

void FUN_142a73400()
{
	DAT_145a5d0d0 = DAT_142c9737c * DAT_145a5d090;
}
}   // namespace f4m_142a73400

// @f4 0x142a73420
namespace f4m_142a73420 {
extern unsigned char DAT_145a5d0a8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a73420()
{
	FUN_1414a5bf0(DAT_145a5d0a8, 0);
}
}   // namespace f4m_142a73420

// @f4 0x142a73430
namespace f4m_142a73430 {
extern float DAT_143757120;
extern float DAT_145a5d0a4;

float FUN_142a73430()
{
    DAT_145a5d0a4 = 1.0f / DAT_143757120;
    return 1.0f / DAT_143757120;
}
}   // namespace f4m_142a73430

// @f4 0x142a73450
namespace f4m_142a73450 {
extern float DAT_145a5d09c;
extern float DAT_145a5d0a0;

void FUN_142a73450()
{
    DAT_145a5d0a0 = DAT_145a5d09c;
}
}   // namespace f4m_142a73450

// @f4 0x142a73470
namespace f4m_142a73470 {
extern float DAT_145a5d090;
extern float DAT_145a5d094;

void FUN_142a73470()
{
    DAT_145a5d094 = DAT_145a5d090;
}
}   // namespace f4m_142a73470

// @f4 0x142a73490
namespace f4m_142a73490 {
extern float DAT_145a5d090;
extern float DAT_145a5d098;

void FUN_142a73490()
{
    DAT_145a5d098 = DAT_145a5d090;
}
}   // namespace f4m_142a73490

// @f4 0x142a734b0
namespace f4m_142a734b0 {
extern unsigned char DAT_145a5d0c0[];
void FUN_1409b8510(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc5e60();

void FUN_142a734b0()
{
    FUN_1409b8510(DAT_145a5d0c0);
    FUN_142936bcc(FUN_142bc5e60);
}
}   // namespace f4m_142a734b0

// @f4 0x142a734d0
namespace f4m_142a734d0 {
extern float DAT_145a5d0a4;
extern float DAT_145a5d0f0;
extern float DAT_145a5d0f4;
extern float DAT_145a5d0f8;

void FUN_142a734d0()
{
	DAT_145a5d0f0 = DAT_145a5d0a4;
	DAT_145a5d0f4 = DAT_145a5d0a4;
	DAT_145a5d0f8 = DAT_145a5d0a4;
}
}   // namespace f4m_142a734d0

// @f4 0x142a73500
namespace f4m_142a73500 {
extern float DAT_143757120;
extern float DAT_145a5d0e0;
extern float DAT_145a5d0e4;
extern float DAT_145a5d0e8;

void FUN_142a73500()
{
	DAT_145a5d0e0 = DAT_143757120;
	DAT_145a5d0e4 = DAT_143757120;
	DAT_145a5d0e8 = DAT_143757120;
}
}   // namespace f4m_142a73500

// @f4 0x142a73530
namespace f4m_142a73530 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc5e70();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a73530() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc5e70);
}
}   // namespace f4m_142a73530

// @f4 0x142a73560
namespace f4m_142a73560 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a73560()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a73560

// @f4 0x142a73570
namespace f4m_142a73570 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5ed0;

void FUN_142a73570()
{
    FUN_142936bcc(&DAT_142bc5ed0);
}
}   // namespace f4m_142a73570

// @f4 0x142a73580
namespace f4m_142a73580 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5ee0;

void FUN_142a73580()
{
    FUN_142936bcc(&DAT_142bc5ee0);
}
}   // namespace f4m_142a73580

// @f4 0x142a73590
namespace f4m_142a73590 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5ef0;

void FUN_142a73590()
{
    FUN_142936bcc(&DAT_142bc5ef0);
}
}   // namespace f4m_142a73590

// @f4 0x142a735a0
namespace f4m_142a735a0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5ccf0;

void FUN_142a735a0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5ccf0 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a735a0

// @f4 0x142a735c0
namespace f4m_142a735c0 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5d178;

void FUN_142a735c0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5d178 = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a735c0

// @f4 0x142a735e0
namespace f4m_142a735e0 {
extern char DAT_142d10258;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145a5d130;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bc5f00();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142a735e0() {
    FUN_141001360(&DAT_145a5d130, &DAT_142d10258);
    DAT_145a5d130.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145a5d130);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bc5f00);
}
}   // namespace f4m_142a735e0

// @f4 0x142a73660
namespace f4m_142a73660 {
extern float DAT_145a5d110;
extern float DAT_142c494e8;
extern float DAT_145a5d11c;

void FUN_142a73660()
{
	DAT_145a5d11c = DAT_142c494e8 * DAT_145a5d110;
}
}   // namespace f4m_142a73660

// @f4 0x142a73680
namespace f4m_142a73680 {
extern float DAT_143757424;
extern float DAT_145a5d110;

void FUN_142a73680()
{
    DAT_145a5d110 = DAT_143757424;
}
}   // namespace f4m_142a73680

// @f4 0x142a736a0
namespace f4m_142a736a0 {
extern unsigned char DAT_145a5d128[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a736a0()
{
	FUN_1414a5bf0(DAT_145a5d128, 0);
}
}   // namespace f4m_142a736a0

// @f4 0x142a736b0
namespace f4m_142a736b0 {
extern float DAT_143757460;
extern float DAT_145a5d124;

float FUN_142a736b0()
{
    DAT_145a5d124 = 1.0f / DAT_143757460;
    return 1.0f / DAT_143757460;
}
}   // namespace f4m_142a736b0

// @f4 0x142a736d0
namespace f4m_142a736d0 {
extern float DAT_145a5d11c;
extern float DAT_145a5d120;

void FUN_142a736d0()
{
    DAT_145a5d120 = DAT_145a5d11c;
}
}   // namespace f4m_142a736d0

// @f4 0x142a736f0
namespace f4m_142a736f0 {
extern float DAT_145a5d110;
extern float DAT_145a5d114;

void FUN_142a736f0()
{
    DAT_145a5d114 = DAT_145a5d110;
}
}   // namespace f4m_142a736f0

// @f4 0x142a73710
namespace f4m_142a73710 {
extern float DAT_145a5d110;
extern float DAT_145a5d118;

void FUN_142a73710()
{
    DAT_145a5d118 = DAT_145a5d110;
}
}   // namespace f4m_142a73710

// @f4 0x142a73730
namespace f4m_142a73730 {
extern unsigned char DAT_145a5d140[];
void FUN_1409bb2b0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc5f10();

void FUN_142a73730()
{
    FUN_1409bb2b0(DAT_145a5d140);
    FUN_142936bcc(FUN_142bc5f10);
}
}   // namespace f4m_142a73730

// @f4 0x142a73750
namespace f4m_142a73750 {
extern float DAT_145a5d124;
extern float DAT_145a5d160;
extern float DAT_145a5d164;
extern float DAT_145a5d168;

void FUN_142a73750()
{
	DAT_145a5d160 = DAT_145a5d124;
	DAT_145a5d164 = DAT_145a5d124;
	DAT_145a5d168 = DAT_145a5d124;
}
}   // namespace f4m_142a73750

// @f4 0x142a73780
namespace f4m_142a73780 {
extern float DAT_143757460;
extern float DAT_145a5d150;
extern float DAT_145a5d154;
extern float DAT_145a5d158;

void FUN_142a73780()
{
	DAT_145a5d150 = DAT_143757460;
	DAT_145a5d154 = DAT_143757460;
	DAT_145a5d158 = DAT_143757460;
}
}   // namespace f4m_142a73780

// @f4 0x142a737b0
namespace f4m_142a737b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc5f20();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a737b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc5f20);
}
}   // namespace f4m_142a737b0

// @f4 0x142a737e0
namespace f4m_142a737e0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a737e0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a737e0

// @f4 0x142a737f0
namespace f4m_142a737f0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5f80;

void FUN_142a737f0()
{
    FUN_142936bcc(&DAT_142bc5f80);
}
}   // namespace f4m_142a737f0

// @f4 0x142a73800
namespace f4m_142a73800 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5f90;

void FUN_142a73800()
{
    FUN_142936bcc(&DAT_142bc5f90);
}
}   // namespace f4m_142a73800

// @f4 0x142a73810
namespace f4m_142a73810 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5fa0;

void FUN_142a73810()
{
    FUN_142936bcc(&DAT_142bc5fa0);
}
}   // namespace f4m_142a73810

// @f4 0x142a73820
namespace f4m_142a73820 {
extern uint32_t DAT_145a594e0;
extern uint32_t DAT_145a5ccec;

void FUN_142a73820()
{
    uint32_t value = DAT_145a594e0;
    DAT_145a5ccec = value;
    DAT_145a594e0 = value + 1;
}
}   // namespace f4m_142a73820

// @f4 0x142a73840
namespace f4m_142a73840 {
extern float DAT_145a5d190;
extern float DAT_142c494e8;
extern float DAT_145a5d19c;

void FUN_142a73840()
{
	DAT_145a5d19c = DAT_142c494e8 * DAT_145a5d190;
}
}   // namespace f4m_142a73840

// @f4 0x142a73860
namespace f4m_142a73860 {
extern float DAT_143757760;
extern float DAT_145a5d190;

void FUN_142a73860()
{
    DAT_145a5d190 = DAT_143757760;
}
}   // namespace f4m_142a73860

// @f4 0x142a73880
namespace f4m_142a73880 {
extern unsigned char DAT_145a5d1a8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a73880()
{
	FUN_1414a5bf0(DAT_145a5d1a8, 0);
}
}   // namespace f4m_142a73880

// @f4 0x142a73890
namespace f4m_142a73890 {
extern float DAT_143757794;
extern float DAT_145a5d1a4;

float FUN_142a73890()
{
    DAT_145a5d1a4 = 1.0f / DAT_143757794;
    return 1.0f / DAT_143757794;
}
}   // namespace f4m_142a73890

// @f4 0x142a738b0
namespace f4m_142a738b0 {
extern float DAT_145a5d19c;
extern float DAT_145a5d1a0;

void FUN_142a738b0()
{
    DAT_145a5d1a0 = DAT_145a5d19c;
}
}   // namespace f4m_142a738b0

// @f4 0x142a738d0
namespace f4m_142a738d0 {
extern float DAT_145a5d190;
extern float DAT_145a5d194;

void FUN_142a738d0()
{
    DAT_145a5d194 = DAT_145a5d190;
}
}   // namespace f4m_142a738d0

// @f4 0x142a738f0
namespace f4m_142a738f0 {
extern float DAT_145a5d190;
extern float DAT_145a5d198;

void FUN_142a738f0()
{
    DAT_145a5d198 = DAT_145a5d190;
}
}   // namespace f4m_142a738f0

// @f4 0x142a73910
namespace f4m_142a73910 {
extern unsigned char DAT_145a5d1b8[];
void FUN_1409bcf30(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc5fb0();

void FUN_142a73910()
{
    FUN_1409bcf30(DAT_145a5d1b8);
    FUN_142936bcc(FUN_142bc5fb0);
}
}   // namespace f4m_142a73910

// @f4 0x142a73930
namespace f4m_142a73930 {
extern unsigned char DAT_145a5d1c0[];
void FUN_1409bd020(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc5fc0();

void FUN_142a73930()
{
    FUN_1409bd020(DAT_145a5d1c0);
    FUN_142936bcc(FUN_142bc5fc0);
}
}   // namespace f4m_142a73930

// @f4 0x142a73950
namespace f4m_142a73950 {
extern unsigned char DAT_145a5d1b0[];
void FUN_1409bd110(void*);
void FUN_142936bcc(void (*)());
void FUN_142bc5fd0();

void FUN_142a73950()
{
    FUN_1409bd110(DAT_145a5d1b0);
    FUN_142936bcc(FUN_142bc5fd0);
}
}   // namespace f4m_142a73950

// @f4 0x142a73970
namespace f4m_142a73970 {
extern float DAT_145a5d1a4;
extern float DAT_145a5d1e0;
extern float DAT_145a5d1e4;
extern float DAT_145a5d1e8;

void FUN_142a73970()
{
	DAT_145a5d1e0 = DAT_145a5d1a4;
	DAT_145a5d1e4 = DAT_145a5d1a4;
	DAT_145a5d1e8 = DAT_145a5d1a4;
}
}   // namespace f4m_142a73970

// @f4 0x142a739a0
namespace f4m_142a739a0 {
extern float DAT_143757794;
extern float DAT_145a5d1d0;
extern float DAT_145a5d1d4;
extern float DAT_145a5d1d8;

void FUN_142a739a0()
{
	DAT_145a5d1d0 = DAT_143757794;
	DAT_145a5d1d4 = DAT_143757794;
	DAT_145a5d1d8 = DAT_143757794;
}
}   // namespace f4m_142a739a0

// @f4 0x142a739d0
namespace f4m_142a739d0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc5fe0;

void FUN_142a739d0()
{
    FUN_142936bcc(&DAT_142bc5fe0);
}
}   // namespace f4m_142a739d0

// @f4 0x142a739e0
namespace f4m_142a739e0 {
extern "C" void FUN_142bc5ff0();
extern "C" int FUN_142936bcc(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t DAT_145a5d750[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void FUN_142a739e0()
{
    uint64_t* slot = DAT_145a5d750;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    FUN_142936bcc(FUN_142bc5ff0);
}
}   // namespace f4m_142a739e0

// @f4 0x142a73a40
namespace f4m_142a73a40 {
extern int DAT_145a5d56c;

void FUN_142a73a40()
{
    DAT_145a5d56c = 0;
}
}   // namespace f4m_142a73a40

// @f4 0x142a73a50
namespace f4m_142a73a50 {
extern "C" void FUN_142bc6040();
extern "C" int FUN_142936bcc(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t DAT_145a5d660[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void FUN_142a73a50()
{
    uint64_t* slot = DAT_145a5d660;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    FUN_142936bcc(FUN_142bc6040);
}
}   // namespace f4m_142a73a50

// @f4 0x142a73ab0
namespace f4m_142a73ab0 {
extern void* DAT_145a5daa0[30];

void FUN_142bc6090();          // dynamic atexit destructor for FaceAnimationDatas // src: PDB 1.10.155
__int64 FUN_142936bcc(__int64); // atexit

// dynamic initializer for FaceAnimationDatas // src: PDB 1.10.155
__int64 FUN_142a73ab0()
{
    for (int i = 0; i < 30; ++i)
        DAT_145a5daa0[i] = nullptr;
    return FUN_142936bcc((__int64)&FUN_142bc6090);
}
}   // namespace f4m_142a73ab0

// @f4 0x142a73b10
namespace f4m_142a73b10 {
extern "C" void FUN_142bc60e0();
extern "C" int FUN_142936bcc(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t DAT_145a5d570[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void FUN_142a73b10()
{
    uint64_t* slot = DAT_145a5d570;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    FUN_142936bcc(FUN_142bc60e0);
}
}   // namespace f4m_142a73b10

// @f4 0x142a73b70
namespace f4m_142a73b70 {
extern "C" void FUN_142bc6130();
extern "C" int FUN_142936bcc(void (__cdecl*)());

// The engine global zeroed by the initialiser.
// src: reasoned name
extern "C" uint64_t DAT_145a5db90[];

// Zero-initialises the global and registers its destructor.
// src: reasoned name
void FUN_142a73b70()
{
    uint64_t* slot = DAT_145a5db90;
    for (uint32_t i = 0; i < 0x1e; ++i)
        slot[i] = 0;
    FUN_142936bcc(FUN_142bc6130);
}
}   // namespace f4m_142a73b70

// @f4 0x142a73bd0
namespace f4m_142a73bd0 {
extern int DAT_145a5e37c;

void FUN_142a73bd0()
{
    DAT_145a5e37c = 0;
}
}   // namespace f4m_142a73bd0

// @f4 0x142a73be0
namespace f4m_142a73be0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc61c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a73be0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc61c0);
}
}   // namespace f4m_142a73be0

// @f4 0x142a73c10
namespace f4m_142a73c10 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a73c10()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a73c10

// @f4 0x142a73c20
namespace f4m_142a73c20 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6220;

void FUN_142a73c20()
{
    FUN_142936bcc(&DAT_142bc6220);
}
}   // namespace f4m_142a73c20

// @f4 0x142a73c30
namespace f4m_142a73c30 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6230;

void FUN_142a73c30()
{
    FUN_142936bcc(&DAT_142bc6230);
}
}   // namespace f4m_142a73c30

// @f4 0x142a73c40
namespace f4m_142a73c40 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6240;

void FUN_142a73c40()
{
    FUN_142936bcc(&DAT_142bc6240);
}
}   // namespace f4m_142a73c40

// @f4 0x142a73c50
namespace f4m_142a73c50 {
extern float DAT_145a5e3c0;
extern float DAT_142c494e8;
extern float DAT_145a5e3cc;

void FUN_142a73c50()
{
	DAT_145a5e3cc = DAT_142c494e8 * DAT_145a5e3c0;
}
}   // namespace f4m_142a73c50

// @f4 0x142a73c70
namespace f4m_142a73c70 {
extern float DAT_1437584a8;
extern float DAT_145a5e3c0;

void FUN_142a73c70()
{
    DAT_145a5e3c0 = DAT_1437584a8;
}
}   // namespace f4m_142a73c70

// @f4 0x142a73c90
namespace f4m_142a73c90 {
extern unsigned char DAT_145a5e3d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a73c90()
{
	FUN_1414a5bf0(DAT_145a5e3d8, 0);
}
}   // namespace f4m_142a73c90

// @f4 0x142a73ca0
namespace f4m_142a73ca0 {
extern float DAT_1437584dc;
extern float DAT_145a5e3d4;

float FUN_142a73ca0()
{
    DAT_145a5e3d4 = 1.0f / DAT_1437584dc;
    return 1.0f / DAT_1437584dc;
}
}   // namespace f4m_142a73ca0

// @f4 0x142a73cc0
namespace f4m_142a73cc0 {
extern float DAT_145a5e3cc;
extern float DAT_145a5e3d0;

void FUN_142a73cc0()
{
    DAT_145a5e3d0 = DAT_145a5e3cc;
}
}   // namespace f4m_142a73cc0

// @f4 0x142a73ce0
namespace f4m_142a73ce0 {
extern float DAT_145a5e3c0;
extern float DAT_145a5e3c4;

void FUN_142a73ce0()
{
    DAT_145a5e3c4 = DAT_145a5e3c0;
}
}   // namespace f4m_142a73ce0

// @f4 0x142a73d00
namespace f4m_142a73d00 {
extern float DAT_145a5e3c0;
extern float DAT_145a5e3c8;

void FUN_142a73d00()
{
    DAT_145a5e3c8 = DAT_145a5e3c0;
}
}   // namespace f4m_142a73d00

// @f4 0x142a73d20
namespace f4m_142a73d20 {
extern float DAT_145a5e3d4;
extern float DAT_145a5e3f0;
extern float DAT_145a5e3f4;
extern float DAT_145a5e3f8;

void FUN_142a73d20()
{
	DAT_145a5e3f0 = DAT_145a5e3d4;
	DAT_145a5e3f4 = DAT_145a5e3d4;
	DAT_145a5e3f8 = DAT_145a5e3d4;
}
}   // namespace f4m_142a73d20

// @f4 0x142a73d50
namespace f4m_142a73d50 {
extern float DAT_1437584dc;
extern float DAT_145a5e3e0;
extern float DAT_145a5e3e4;
extern float DAT_145a5e3e8;

void FUN_142a73d50()
{
	DAT_145a5e3e0 = DAT_1437584dc;
	DAT_145a5e3e4 = DAT_1437584dc;
	DAT_145a5e3e8 = DAT_1437584dc;
}
}   // namespace f4m_142a73d50

// @f4 0x142a73d80
namespace f4m_142a73d80 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6250;

void FUN_142a73d80()
{
    FUN_142936bcc(&DAT_142bc6250);
}
}   // namespace f4m_142a73d80

// @f4 0x142a73d90
namespace f4m_142a73d90 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6260;

void FUN_142a73d90()
{
    FUN_142936bcc(&DAT_142bc6260);
}
}   // namespace f4m_142a73d90

// @f4 0x142a73da0
namespace f4m_142a73da0 {
extern unsigned char DAT_145a5f430[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a73da0()
{
	FUN_1414a5bf0(DAT_145a5f430, 0);
}
}   // namespace f4m_142a73da0

// @f4 0x142a73db0
namespace f4m_142a73db0 {
extern int DAT_145a5f43c;

void FUN_142a73db0()
{
    DAT_145a5f43c = 0;
}
}   // namespace f4m_142a73db0

// @f4 0x142a73dc0
namespace f4m_142a73dc0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc6270();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a73dc0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc6270);
}
}   // namespace f4m_142a73dc0

// @f4 0x142a73df0
namespace f4m_142a73df0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a73df0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a73df0

// @f4 0x142a73e00
namespace f4m_142a73e00 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a73e00()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a73e00

// @f4 0x142a73e50
namespace f4m_142a73e50 {
void FUN_142936bcc(void* object);
extern char DAT_142bc62d0;

void FUN_142a73e50()
{
    FUN_142936bcc(&DAT_142bc62d0);
}
}   // namespace f4m_142a73e50

// @f4 0x142a73e60
namespace f4m_142a73e60 {
void FUN_142936bcc(void* object);
extern char DAT_142bc62e0;

void FUN_142a73e60()
{
    FUN_142936bcc(&DAT_142bc62e0);
}
}   // namespace f4m_142a73e60

// @f4 0x142a73e70
namespace f4m_142a73e70 {
void FUN_142936bcc(void* object);
extern char DAT_142bc62f0;

void FUN_142a73e70()
{
    FUN_142936bcc(&DAT_142bc62f0);
}
}   // namespace f4m_142a73e70

// @f4 0x142a73e80
namespace f4m_142a73e80 {
void FUN_142936bcc(void* object);
extern char DAT_142bc6300;

void FUN_142a73e80()
{
    FUN_142936bcc(&DAT_142bc6300);
}
}   // namespace f4m_142a73e80

// @f4 0x142a73e90
namespace f4m_142a73e90 {
extern float DAT_145a5f448;
extern float DAT_142c494e8;
extern float DAT_145a5f454;

void FUN_142a73e90()
{
	DAT_145a5f454 = DAT_142c494e8 * DAT_145a5f448;
}
}   // namespace f4m_142a73e90

// @f4 0x142a73eb0
namespace f4m_142a73eb0 {
extern float DAT_143758528;
extern float DAT_145a5f448;

void FUN_142a73eb0()
{
    DAT_145a5f448 = DAT_143758528;
}
}   // namespace f4m_142a73eb0

// @f4 0x142a73ed0
namespace f4m_142a73ed0 {
extern unsigned char DAT_145a5f440[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a73ed0()
{
	FUN_1414a5bf0(DAT_145a5f440, 0);
}
}   // namespace f4m_142a73ed0

// @f4 0x142a73ee0
namespace f4m_142a73ee0 {
extern float DAT_14375855c;
extern float DAT_145a5f45c;

float FUN_142a73ee0()
{
    DAT_145a5f45c = 1.0f / DAT_14375855c;
    return 1.0f / DAT_14375855c;
}
}   // namespace f4m_142a73ee0

// @f4 0x142a73f00
namespace f4m_142a73f00 {
extern float DAT_145a5f454;
extern float DAT_145a5f458;

void FUN_142a73f00()
{
    DAT_145a5f458 = DAT_145a5f454;
}
}   // namespace f4m_142a73f00

// @f4 0x142a73f20
namespace f4m_142a73f20 {
extern float DAT_145a5f454;
extern float DAT_145a5f460;

void FUN_142a73f20()
{
    DAT_145a5f460 = DAT_145a5f454;
}
}   // namespace f4m_142a73f20

// @f4 0x142a73f40
namespace f4m_142a73f40 {
extern float DAT_145a5f448;
extern float DAT_145a5f44c;

void FUN_142a73f40()
{
    DAT_145a5f44c = DAT_145a5f448;
}
}   // namespace f4m_142a73f40

// @f4 0x142a73f60
namespace f4m_142a73f60 {
extern float DAT_145a5f448;
extern float DAT_145a5f450;

void FUN_142a73f60()
{
    DAT_145a5f450 = DAT_145a5f448;
}
}   // namespace f4m_142a73f60

// @f4 0x142a73f80
namespace f4m_142a73f80 {
struct BSTScatterTable_142a73f80 {
    uint8_t pad[0xd8];
    void* entries;
};

struct BSTFactoryManager_142a73f80 {
    uint64_t pad;
    BSTScatterTable_142a73f80 table;
};

struct NoOpPreviousValueFunctor_142a73f80 {};

extern "C" {
    extern void* DAT_143758570;

    extern const void* DAT_142d10d88[];
    void FUN_142bc6320();
    int atexit(void (*func)(void));
    BSTFactoryManager_142a73f80& FUN_1409c8300();
    void FUN_141b107a0(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool FUN_1409c78a0(BSTScatterTable_142a73f80* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor_142a73f80& functor);
    void FUN_1409c8460(BSTScatterTable_142a73f80* tbl);
}

static inline void InsertEntry_142a73f80(BSTScatterTable_142a73f80* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    FUN_141b107a0(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor_142a73f80 functor;
    if (!FUN_1409c78a0(table, table->entries, hh, key, value, functor)) {
        do {
            FUN_1409c8460(table);
        } while (!FUN_1409c78a0(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a73f80
int InitCreator_142a73f80() {
    {
        uint32_t key = 1;
        void* creator = &DAT_143758570;
        BSTFactoryManager_142a73f80& mgr = FUN_1409c8300();
        InsertEntry_142a73f80(&mgr.table, key, creator);
        DAT_143758570 = const_cast<void*>(static_cast<const void*>(DAT_142d10d88));
    }
    return atexit(FUN_142bc6320);
}
}   // namespace f4m_142a73f80

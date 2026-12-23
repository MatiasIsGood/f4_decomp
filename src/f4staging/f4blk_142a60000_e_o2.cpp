// src/f4staging/f4blk_142a60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142a6e010
namespace f4m_142a6e010 {
extern float DAT_145a58fd4;
extern float DAT_145a58fd8;

void FUN_142a6e010()
{
    DAT_145a58fd8 = DAT_145a58fd4;
}
}   // namespace f4m_142a6e010

// @f4 0x142a6e030
namespace f4m_142a6e030 {
extern float DAT_145a58fc8;
extern float DAT_145a58fcc;

void FUN_142a6e030()
{
    DAT_145a58fcc = DAT_145a58fc8;
}
}   // namespace f4m_142a6e030

// @f4 0x142a6e050
namespace f4m_142a6e050 {
extern float DAT_145a58fc8;
extern float DAT_145a58fd0;

void FUN_142a6e050()
{
    DAT_145a58fd0 = DAT_145a58fc8;
}
}   // namespace f4m_142a6e050

// @f4 0x142a6e070
namespace f4m_142a6e070 {
extern float DAT_145a58fdc;
extern float DAT_145a58ff0;
extern float DAT_145a58ff4;
extern float DAT_145a58ff8;

// Fills three global settings from one at startup.
void FUN_142a6e070()
{
    DAT_145a58ff0 = DAT_145a58fdc;
    DAT_145a58ff4 = DAT_145a58fdc;
    DAT_145a58ff8 = DAT_145a58fdc;
}
}   // namespace f4m_142a6e070

// @f4 0x142a6e0a0
namespace f4m_142a6e0a0 {
extern float DAT_14374ca94;
extern float DAT_145a58fe0;
extern float DAT_145a58fe4;
extern float DAT_145a58fe8;

// Fills three global settings from one at startup.
void FUN_142a6e0a0()
{
    DAT_145a58fe0 = DAT_14374ca94;
    DAT_145a58fe4 = DAT_14374ca94;
    DAT_145a58fe8 = DAT_14374ca94;
}
}   // namespace f4m_142a6e0a0

// @f4 0x142a6e0d0
namespace f4m_142a6e0d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc3550();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6e0d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc3550);
}
}   // namespace f4m_142a6e0d0

// @f4 0x142a6e100
namespace f4m_142a6e100 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a6e100(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6e100

// @f4 0x142a6e110
namespace f4m_142a6e110 {
extern uint8_t DAT_142bc35b0;
void* FUN_142936bcc(void*);

void* FUN_142a6e110(void) {
    return FUN_142936bcc(&DAT_142bc35b0);
}
}   // namespace f4m_142a6e110

// @f4 0x142a6e120
namespace f4m_142a6e120 {
extern uint8_t DAT_142bc35c0;
void* FUN_142936bcc(void*);

void* FUN_142a6e120(void) {
    return FUN_142936bcc(&DAT_142bc35c0);
}
}   // namespace f4m_142a6e120

// @f4 0x142a6e130
namespace f4m_142a6e130 {
extern uint8_t DAT_142bc35d0;
void* FUN_142936bcc(void*);

void* FUN_142a6e130(void) {
    return FUN_142936bcc(&DAT_142bc35d0);
}
}   // namespace f4m_142a6e130

// @f4 0x142a6e140
namespace f4m_142a6e140 {
extern uint8_t DAT_142bc35e0;
void* FUN_142936bcc(void*);

void* FUN_142a6e140(void) {
    return FUN_142936bcc(&DAT_142bc35e0);
}
}   // namespace f4m_142a6e140

// @f4 0x142a6e150
namespace f4m_142a6e150 {
extern float DAT_145a59008;
extern float DAT_145a59014;

// Derives one global setting from another at startup.
void FUN_142a6e150()
{
    DAT_145a59014 = DAT_145a59008 * 15.0f;
}
}   // namespace f4m_142a6e150

// @f4 0x142a6e170
namespace f4m_142a6e170 {
extern float DAT_14374ca98;
extern float DAT_145a59008;

void FUN_142a6e170()
{
    DAT_145a59008 = DAT_14374ca98;
}
}   // namespace f4m_142a6e170

// @f4 0x142a6e190
namespace f4m_142a6e190 {
extern unsigned char DAT_145a59000[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6e190()
{
	FUN_1414a5bf0(DAT_145a59000, 0);
}
}   // namespace f4m_142a6e190

// @f4 0x142a6e1a0
namespace f4m_142a6e1a0 {
struct BSFixedString;
extern BSFixedString DAT_145a59030;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bc35f0();
int FUN_142936bcc(void (*function)());

// Builds the global "P-Foregrip" string and schedules its release.  src: STRING "P-Foregrip"
int FUN_142a6e1a0()
{
    FUN_141b41d40(&DAT_145a59030, "P-Foregrip");
    return FUN_142936bcc(FUN_142bc35f0);
}
}   // namespace f4m_142a6e1a0

// @f4 0x142a6e1d0
namespace f4m_142a6e1d0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString DAT_145a59028;

void FUN_141b41d40(FixedString* string, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bc3600();

// Static initializer: builds the "P-Grip" name and registers its release at exit.
void FUN_142a6e1d0()
{
    FUN_141b41d40(&DAT_145a59028, "P-Grip");
    FUN_142936bcc(DAT_142bc3600);
}
}   // namespace f4m_142a6e1d0

// @f4 0x142a6e200
namespace f4m_142a6e200 {
extern float DAT_14374cacc;
extern float DAT_145a5901c;

// Derives one global setting from another at startup.
void FUN_142a6e200()
{
    DAT_145a5901c = 1.0f / DAT_14374cacc;
}
}   // namespace f4m_142a6e200

// @f4 0x142a6e220
namespace f4m_142a6e220 {
extern float DAT_145a59014;
extern float DAT_145a59018;

void FUN_142a6e220()
{
    DAT_145a59018 = DAT_145a59014;
}
}   // namespace f4m_142a6e220

// @f4 0x142a6e240
namespace f4m_142a6e240 {
extern float DAT_145a59014;
extern float DAT_145a59020;

void FUN_142a6e240()
{
    DAT_145a59020 = DAT_145a59014;
}
}   // namespace f4m_142a6e240

// @f4 0x142a6e260
namespace f4m_142a6e260 {
extern float DAT_145a59008;
extern float DAT_145a5900c;

void FUN_142a6e260()
{
    DAT_145a5900c = DAT_145a59008;
}
}   // namespace f4m_142a6e260

// @f4 0x142a6e280
namespace f4m_142a6e280 {
extern float DAT_145a59008;
extern float DAT_145a59010;

void FUN_142a6e280()
{
    DAT_145a59010 = DAT_145a59008;
}
}   // namespace f4m_142a6e280

// @f4 0x142a6e2a0
namespace f4m_142a6e2a0 {
extern float DAT_145a5901c;
extern float DAT_145a59050;
extern float DAT_145a59054;
extern float DAT_145a59058;

// Fills three global settings from one at startup.
void FUN_142a6e2a0()
{
    DAT_145a59050 = DAT_145a5901c;
    DAT_145a59054 = DAT_145a5901c;
    DAT_145a59058 = DAT_145a5901c;
}
}   // namespace f4m_142a6e2a0

// @f4 0x142a6e2d0
namespace f4m_142a6e2d0 {
extern float DAT_14374cacc;
extern float DAT_145a59040;
extern float DAT_145a59044;
extern float DAT_145a59048;

// Fills three global settings from one at startup.
void FUN_142a6e2d0()
{
    DAT_145a59040 = DAT_14374cacc;
    DAT_145a59044 = DAT_14374cacc;
    DAT_145a59048 = DAT_14374cacc;
}
}   // namespace f4m_142a6e2d0

// @f4 0x142a6e300
namespace f4m_142a6e300 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc3610();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6e300() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc3610);
}
}   // namespace f4m_142a6e300

// @f4 0x142a6e330
namespace f4m_142a6e330 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a6e330(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6e330

// @f4 0x142a6e340
namespace f4m_142a6e340 {
extern uint8_t DAT_142bc3670;
void* FUN_142936bcc(void*);

void* FUN_142a6e340(void) {
    return FUN_142936bcc(&DAT_142bc3670);
}
}   // namespace f4m_142a6e340

// @f4 0x142a6e350
namespace f4m_142a6e350 {
extern uint8_t DAT_142bc3680;
void* FUN_142936bcc(void*);

void* FUN_142a6e350(void) {
    return FUN_142936bcc(&DAT_142bc3680);
}
}   // namespace f4m_142a6e350

// @f4 0x142a6e360
namespace f4m_142a6e360 {
extern uint8_t DAT_142bc3690;
void* FUN_142936bcc(void*);

void* FUN_142a6e360(void) {
    return FUN_142936bcc(&DAT_142bc3690);
}
}   // namespace f4m_142a6e360

// @f4 0x142a6e370
namespace f4m_142a6e370 {
extern float DAT_145a59078;
extern float DAT_145a59084;

// Derives one global setting from another at startup.
void FUN_142a6e370()
{
    DAT_145a59084 = DAT_145a59078 * 15.0f;
}
}   // namespace f4m_142a6e370

// @f4 0x142a6e390
namespace f4m_142a6e390 {
extern float DAT_14374cd38;
extern float DAT_145a59078;

void FUN_142a6e390()
{
    DAT_145a59078 = DAT_14374cd38;
}
}   // namespace f4m_142a6e390

// @f4 0x142a6e3b0
namespace f4m_142a6e3b0 {
extern unsigned char DAT_145a59070[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6e3b0()
{
	FUN_1414a5bf0(DAT_145a59070, 0);
}
}   // namespace f4m_142a6e3b0

// @f4 0x142a6e3c0
namespace f4m_142a6e3c0 {
extern float DAT_14374cd6c;
extern float DAT_145a5908c;

// Derives one global setting from another at startup.
void FUN_142a6e3c0()
{
    DAT_145a5908c = 1.0f / DAT_14374cd6c;
}
}   // namespace f4m_142a6e3c0

// @f4 0x142a6e3e0
namespace f4m_142a6e3e0 {
extern float DAT_145a59084;
extern float DAT_145a59088;

void FUN_142a6e3e0()
{
    DAT_145a59088 = DAT_145a59084;
}
}   // namespace f4m_142a6e3e0

// @f4 0x142a6e400
namespace f4m_142a6e400 {
extern float DAT_145a59078;
extern float DAT_145a5907c;

void FUN_142a6e400()
{
    DAT_145a5907c = DAT_145a59078;
}
}   // namespace f4m_142a6e400

// @f4 0x142a6e420
namespace f4m_142a6e420 {
extern float DAT_145a59078;
extern float DAT_145a59080;

void FUN_142a6e420()
{
    DAT_145a59080 = DAT_145a59078;
}
}   // namespace f4m_142a6e420

// @f4 0x142a6e440
namespace f4m_142a6e440 {
extern float DAT_145a5908c;
extern float DAT_145a590a0;
extern float DAT_145a590a4;
extern float DAT_145a590a8;

// Fills three global settings from one at startup.
void FUN_142a6e440()
{
    DAT_145a590a0 = DAT_145a5908c;
    DAT_145a590a4 = DAT_145a5908c;
    DAT_145a590a8 = DAT_145a5908c;
}
}   // namespace f4m_142a6e440

// @f4 0x142a6e470
namespace f4m_142a6e470 {
extern float DAT_14374cd6c;
extern float DAT_145a59090;
extern float DAT_145a59094;
extern float DAT_145a59098;

// Fills three global settings from one at startup.
void FUN_142a6e470()
{
    DAT_145a59090 = DAT_14374cd6c;
    DAT_145a59094 = DAT_14374cd6c;
    DAT_145a59098 = DAT_14374cd6c;
}
}   // namespace f4m_142a6e470

// @f4 0x142a6e4a0
namespace f4m_142a6e4a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc36a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6e4a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc36a0);
}
}   // namespace f4m_142a6e4a0

// @f4 0x142a6e4d0
namespace f4m_142a6e4d0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a6e4d0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6e4d0

// @f4 0x142a6e4e0
namespace f4m_142a6e4e0 {
void FUN_142bc3700();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6e4e0()
{
    FUN_142936bcc(FUN_142bc3700);
}
}   // namespace f4m_142a6e4e0

// @f4 0x142a6e4f0
namespace f4m_142a6e4f0 {
void FUN_142bc3710();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6e4f0()
{
    FUN_142936bcc(FUN_142bc3710);
}
}   // namespace f4m_142a6e4f0

// @f4 0x142a6e500
namespace f4m_142a6e500 {
extern uint8_t DAT_142bc3720;
void* FUN_142936bcc(void*);

void* FUN_142a6e500(void) {
    return FUN_142936bcc(&DAT_142bc3720);
}
}   // namespace f4m_142a6e500

// @f4 0x142a6e510
namespace f4m_142a6e510 {
void FUN_142bc3730();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6e510()
{
    FUN_142936bcc(FUN_142bc3730);
}
}   // namespace f4m_142a6e510

// @f4 0x142a6e520
namespace f4m_142a6e520 {
extern uint8_t DAT_142bc3740;
void* FUN_142936bcc(void*);

void* FUN_142a6e520(void) {
    return FUN_142936bcc(&DAT_142bc3740);
}
}   // namespace f4m_142a6e520

// @f4 0x142a6e530
namespace f4m_142a6e530 {
extern uint32_t DAT_145a590e4;

void FUN_142a6e530()
{
    DAT_145a590e4 = 0;
}
}   // namespace f4m_142a6e530

// @f4 0x142a6e540
namespace f4m_142a6e540 {
extern float DAT_145a590c8;
extern float DAT_145a590d4;

// Derives one global setting from another at startup.
void FUN_142a6e540()
{
    DAT_145a590d4 = DAT_145a590c8 * 15.0f;
}
}   // namespace f4m_142a6e540

// @f4 0x142a6e560
namespace f4m_142a6e560 {
extern float DAT_14374cfd8;
extern float DAT_145a590c8;

void FUN_142a6e560()
{
    DAT_145a590c8 = DAT_14374cfd8;
}
}   // namespace f4m_142a6e560

// @f4 0x142a6e580
namespace f4m_142a6e580 {
extern float DAT_145a590c8;
extern float DAT_145a590e8;

// Derives one global setting from another at startup.
void FUN_142a6e580()
{
    DAT_145a590e8 = DAT_145a590c8 * 360.0f;
}
}   // namespace f4m_142a6e580

// @f4 0x142a6e5a0
namespace f4m_142a6e5a0 {
extern unsigned char DAT_145a590c0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6e5a0()
{
	FUN_1414a5bf0(DAT_145a590c0, 0);
}
}   // namespace f4m_142a6e5a0

// @f4 0x142a6e5b0
namespace f4m_142a6e5b0 {
extern float DAT_14374d00c;
extern float DAT_145a590dc;

// Derives one global setting from another at startup.
void FUN_142a6e5b0()
{
    DAT_145a590dc = 1.0f / DAT_14374d00c;
}
}   // namespace f4m_142a6e5b0

// @f4 0x142a6e5d0
namespace f4m_142a6e5d0 {
extern float DAT_145a590d4;
extern float DAT_145a590d8;

void FUN_142a6e5d0()
{
    DAT_145a590d8 = DAT_145a590d4;
}
}   // namespace f4m_142a6e5d0

// @f4 0x142a6e5f0
namespace f4m_142a6e5f0 {
extern float DAT_145a590c8;
extern float DAT_145a590cc;

void FUN_142a6e5f0()
{
    DAT_145a590cc = DAT_145a590c8;
}
}   // namespace f4m_142a6e5f0

// @f4 0x142a6e610
namespace f4m_142a6e610 {
extern float DAT_145a590c8;
extern float DAT_145a590d0;

void FUN_142a6e610()
{
    DAT_145a590d0 = DAT_145a590c8;
}
}   // namespace f4m_142a6e610

// @f4 0x142a6e630
namespace f4m_142a6e630 {
extern float DAT_145a590dc;
extern float DAT_145a59100;
extern float DAT_145a59104;
extern float DAT_145a59108;

// Fills three global settings from one at startup.
void FUN_142a6e630()
{
    DAT_145a59100 = DAT_145a590dc;
    DAT_145a59104 = DAT_145a590dc;
    DAT_145a59108 = DAT_145a590dc;
}
}   // namespace f4m_142a6e630

// @f4 0x142a6e660
namespace f4m_142a6e660 {
extern float DAT_14374d00c;
extern float DAT_145a590f0;
extern float DAT_145a590f4;
extern float DAT_145a590f8;

// Fills three global settings from one at startup.
void FUN_142a6e660()
{
    DAT_145a590f0 = DAT_14374d00c;
    DAT_145a590f4 = DAT_14374d00c;
    DAT_145a590f8 = DAT_14374d00c;
}
}   // namespace f4m_142a6e660

// @f4 0x142a6e690
namespace f4m_142a6e690 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc3750();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6e690() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc3750);
}
}   // namespace f4m_142a6e690

// @f4 0x142a6e6c0
namespace f4m_142a6e6c0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a6e6c0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6e6c0

// @f4 0x142a6e6d0
namespace f4m_142a6e6d0 {
void FUN_142bc37b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6e6d0()
{
    FUN_142936bcc(FUN_142bc37b0);
}
}   // namespace f4m_142a6e6d0

// @f4 0x142a6e6e0
namespace f4m_142a6e6e0 {
void FUN_142bc37c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6e6e0()
{
    FUN_142936bcc(FUN_142bc37c0);
}
}   // namespace f4m_142a6e6e0

// @f4 0x142a6e6f0
namespace f4m_142a6e6f0 {
void FUN_142bc37d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6e6f0()
{
    FUN_142936bcc(FUN_142bc37d0);
}
}   // namespace f4m_142a6e6f0

// @f4 0x142a6e700
namespace f4m_142a6e700 {
void FUN_142bc37e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6e700()
{
    FUN_142936bcc(FUN_142bc37e0);
}
}   // namespace f4m_142a6e700

// @f4 0x142a6e710
namespace f4m_142a6e710 {
void FUN_142bc37f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6e710()
{
    FUN_142936bcc(FUN_142bc37f0);
}
}   // namespace f4m_142a6e710

// @f4 0x142a6e720
namespace f4m_142a6e720 {
extern float DAT_145a59128;
extern float DAT_145a59134;

// Derives one global setting from another at startup.
void FUN_142a6e720()
{
    DAT_145a59134 = DAT_145a59128 * 15.0f;
}
}   // namespace f4m_142a6e720

// @f4 0x142a6e740
namespace f4m_142a6e740 {
extern float DAT_14374d05c;
extern float DAT_145a59128;

void FUN_142a6e740()
{
    DAT_145a59128 = DAT_14374d05c;
}
}   // namespace f4m_142a6e740

// @f4 0x142a6e760
namespace f4m_142a6e760 {
extern unsigned char DAT_145a59120[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6e760()
{
	FUN_1414a5bf0(DAT_145a59120, 0);
}
}   // namespace f4m_142a6e760

// @f4 0x142a6e830
namespace f4m_142a6e830 {
extern float DAT_14374d090;
extern float DAT_145a5913c;

// Derives one global setting from another at startup.
void FUN_142a6e830()
{
    DAT_145a5913c = 1.0f / DAT_14374d090;
}
}   // namespace f4m_142a6e830

// @f4 0x142a6e930
namespace f4m_142a6e930 {
extern float DAT_145a59134;
extern float DAT_145a59138;

void FUN_142a6e930()
{
    DAT_145a59138 = DAT_145a59134;
}
}   // namespace f4m_142a6e930

// @f4 0x142a6eaa0
namespace f4m_142a6eaa0 {
extern float DAT_145a59128;
extern float DAT_145a5912c;

void FUN_142a6eaa0()
{
    DAT_145a5912c = DAT_145a59128;
}
}   // namespace f4m_142a6eaa0

// @f4 0x142a6eac0
namespace f4m_142a6eac0 {
extern float DAT_145a59128;
extern float DAT_145a59130;

void FUN_142a6eac0()
{
    DAT_145a59130 = DAT_145a59128;
}
}   // namespace f4m_142a6eac0

// @f4 0x142a6eae0
namespace f4m_142a6eae0 {
extern float DAT_145a5913c;
extern float DAT_145a59150;
extern float DAT_145a59154;
extern float DAT_145a59158;

// Fills three global settings from one at startup.
void FUN_142a6eae0()
{
    DAT_145a59150 = DAT_145a5913c;
    DAT_145a59154 = DAT_145a5913c;
    DAT_145a59158 = DAT_145a5913c;
}
}   // namespace f4m_142a6eae0

// @f4 0x142a6eb10
namespace f4m_142a6eb10 {
extern float DAT_14374d090;
extern float DAT_145a59140;
extern float DAT_145a59144;
extern float DAT_145a59148;

// Fills three global settings from one at startup.
void FUN_142a6eb10()
{
    DAT_145a59140 = DAT_14374d090;
    DAT_145a59144 = DAT_14374d090;
    DAT_145a59148 = DAT_14374d090;
}
}   // namespace f4m_142a6eb10

// @f4 0x142a6eb40
namespace f4m_142a6eb40 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc39c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6eb40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc39c0);
}
}   // namespace f4m_142a6eb40

// @f4 0x142a6eb70
namespace f4m_142a6eb70 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a6eb70()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6eb70

// @f4 0x142a6eb80
namespace f4m_142a6eb80 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a6eb80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a6eb80

// @f4 0x142a6ebd0
namespace f4m_142a6ebd0 {
void FUN_142bc3a20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6ebd0()
{
    FUN_142936bcc(FUN_142bc3a20);
}
}   // namespace f4m_142a6ebd0

// @f4 0x142a6ebe0
namespace f4m_142a6ebe0 {
extern uint8_t DAT_142bc3a30;
void* FUN_142936bcc(void*);

void* FUN_142a6ebe0(void) {
    return FUN_142936bcc(&DAT_142bc3a30);
}
}   // namespace f4m_142a6ebe0

// @f4 0x142a6ebf0
namespace f4m_142a6ebf0 {
void FUN_142bc3a40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6ebf0()
{
    FUN_142936bcc(FUN_142bc3a40);
}
}   // namespace f4m_142a6ebf0

// @f4 0x142a6ec00
namespace f4m_142a6ec00 {
void FUN_142bc3a50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6ec00()
{
    FUN_142936bcc(FUN_142bc3a50);
}
}   // namespace f4m_142a6ec00

// @f4 0x142a6ec10
namespace f4m_142a6ec10 {
void FUN_142bc3a60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6ec10()
{
    FUN_142936bcc(FUN_142bc3a60);
}
}   // namespace f4m_142a6ec10

// @f4 0x142a6ec20
namespace f4m_142a6ec20 {
void FUN_142bc3a70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6ec20()
{
    FUN_142936bcc(FUN_142bc3a70);
}
}   // namespace f4m_142a6ec20

// @f4 0x142a6ec30
namespace f4m_142a6ec30 {
extern float DAT_145a59174;
extern float DAT_145a59170;

// Derives one global setting from another at startup.
void FUN_142a6ec30()
{
    DAT_145a59170 = DAT_145a59174 * 15.0f;
}
}   // namespace f4m_142a6ec30

// @f4 0x142a6ec50
namespace f4m_142a6ec50 {
extern float DAT_14374d168;
extern float DAT_145a59174;

void FUN_142a6ec50()
{
    DAT_145a59174 = DAT_14374d168;
}
}   // namespace f4m_142a6ec50

// @f4 0x142a6ec70
namespace f4m_142a6ec70 {
extern unsigned char DAT_145a59180[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6ec70()
{
	FUN_1414a5bf0(DAT_145a59180, 0);
}
}   // namespace f4m_142a6ec70

// @f4 0x142a6ee00
namespace f4m_142a6ee00 {
extern float DAT_14374d19c;
extern float DAT_145a59190;

// Derives one global setting from another at startup.
void FUN_142a6ee00()
{
    DAT_145a59190 = 1.0f / DAT_14374d19c;
}
}   // namespace f4m_142a6ee00

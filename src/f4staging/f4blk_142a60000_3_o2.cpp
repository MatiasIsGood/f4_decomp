// src/f4staging/f4blk_142a60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142a63010
namespace f4m_142a63010 {
extern float DAT_145a05be0;
extern float DAT_145a05bfc;

void FUN_142a63010()
{
    DAT_145a05bfc = DAT_145a05be0;
}
}   // namespace f4m_142a63010

// @f4 0x142a63030
namespace f4m_142a63030 {
extern float DAT_145a05be0;
extern float DAT_145a05be8;

void FUN_142a63030()
{
    DAT_145a05be8 = DAT_145a05be0;
}
}   // namespace f4m_142a63030

// @f4 0x142a63050
namespace f4m_142a63050 {
extern float DAT_145a05be4;
extern float DAT_145a05bec;

void FUN_142a63050()
{
    DAT_145a05bec = DAT_145a05be4;
}
}   // namespace f4m_142a63050

// @f4 0x142a63070
namespace f4m_142a63070 {
extern float DAT_145a05be4;
extern float DAT_145a05bf8;

void FUN_142a63070()
{
    DAT_145a05bf8 = DAT_145a05be4;
}
}   // namespace f4m_142a63070

// @f4 0x142a63090
namespace f4m_142a63090 {
extern float DAT_145a05c00;
extern float DAT_145a05c20;
extern float DAT_145a05c24;
extern float DAT_145a05c28;

// Fills three global settings from one at startup.
void FUN_142a63090()
{
    DAT_145a05c20 = DAT_145a05c00;
    DAT_145a05c24 = DAT_145a05c00;
    DAT_145a05c28 = DAT_145a05c00;
}
}   // namespace f4m_142a63090

// @f4 0x142a630c0
namespace f4m_142a630c0 {
extern float DAT_1437431b4;
extern float DAT_145a05c10;
extern float DAT_145a05c14;
extern float DAT_145a05c18;

// Fills three global settings from one at startup.
void FUN_142a630c0()
{
    DAT_145a05c10 = DAT_1437431b4;
    DAT_145a05c14 = DAT_1437431b4;
    DAT_145a05c18 = DAT_1437431b4;
}
}   // namespace f4m_142a630c0

// @f4 0x142a630f0
namespace f4m_142a630f0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbccd0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a630f0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbccd0);
}
}   // namespace f4m_142a630f0

// @f4 0x142a63120
namespace f4m_142a63120 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a63120()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a63120

// @f4 0x142a63130
namespace f4m_142a63130 {
void FUN_142bbcd30();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63130()
{
    FUN_142936bcc(FUN_142bbcd30);
}
}   // namespace f4m_142a63130

// @f4 0x142a63140
namespace f4m_142a63140 {
void FUN_142bbcd40();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63140()
{
    FUN_142936bcc(FUN_142bbcd40);
}
}   // namespace f4m_142a63140

// @f4 0x142a63150
namespace f4m_142a63150 {
void FUN_142bbcd50();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63150()
{
    FUN_142936bcc(FUN_142bbcd50);
}
}   // namespace f4m_142a63150

// @f4 0x142a63160
namespace f4m_142a63160 {
void FUN_142bbcd60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63160()
{
    FUN_142936bcc(FUN_142bbcd60);
}
}   // namespace f4m_142a63160

// @f4 0x142a63170
namespace f4m_142a63170 {
extern float DAT_145a05c30;
extern float DAT_145a05c34;

// Static initializer: scales the source value by 15.
void FUN_142a63170()
{
    DAT_145a05c30 = DAT_145a05c34 * 15.0f;
}
}   // namespace f4m_142a63170

// @f4 0x142a63190
namespace f4m_142a63190 {
extern float DAT_143743364;
extern float DAT_145a05c34;

void FUN_142a63190()
{
    DAT_145a05c34 = DAT_143743364;
}
}   // namespace f4m_142a63190

// @f4 0x142a631b0
namespace f4m_142a631b0 {
extern char DAT_145a05c40;
void FUN_1414a5bf0(void *object, int value);

void FUN_142a631b0() { FUN_1414a5bf0(&DAT_145a05c40, 0); }
}   // namespace f4m_142a631b0

// @f4 0x142a631c0
namespace f4m_142a631c0 {
extern float DAT_145a05c30;
extern float DAT_145a05c38;

void FUN_142a631c0()
{
    DAT_145a05c38 = DAT_145a05c30;
}
}   // namespace f4m_142a631c0

// @f4 0x142a631e0
namespace f4m_142a631e0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbcd70();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a631e0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbcd70);
}
}   // namespace f4m_142a631e0

// @f4 0x142a63210
namespace f4m_142a63210 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a63210()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a63210

// @f4 0x142a63220
namespace f4m_142a63220 {
void FUN_142bbcdd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63220()
{
    FUN_142936bcc(FUN_142bbcdd0);
}
}   // namespace f4m_142a63220

// @f4 0x142a63230
namespace f4m_142a63230 {
void FUN_142bbcde0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63230()
{
    FUN_142936bcc(FUN_142bbcde0);
}
}   // namespace f4m_142a63230

// @f4 0x142a63240
namespace f4m_142a63240 {
void FUN_142bbcdf0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63240()
{
    FUN_142936bcc(FUN_142bbcdf0);
}
}   // namespace f4m_142a63240

// @f4 0x142a63250
namespace f4m_142a63250 {
void FUN_142bbce00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63250()
{
    FUN_142936bcc(FUN_142bbce00);
}
}   // namespace f4m_142a63250

// @f4 0x142a63260
namespace f4m_142a63260 {
void FUN_142bbce10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63260()
{
    FUN_142936bcc(FUN_142bbce10);
}
}   // namespace f4m_142a63260

// @f4 0x142a63270
namespace f4m_142a63270 {
void FUN_142bbce20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63270()
{
    FUN_142936bcc(FUN_142bbce20);
}
}   // namespace f4m_142a63270

// @f4 0x142a63280
namespace f4m_142a63280 {
struct GlobalObject;
extern GlobalObject DAT_1438ccff0;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbce30();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a63280()
{
    FUN_141b41ca0(&DAT_1438ccff0);
    return FUN_142936bcc(FUN_142bbce30);
}
}   // namespace f4m_142a63280

// @f4 0x142a632a0
namespace f4m_142a632a0 {
// Static initializer: constructs the global at DAT_1438cd008 and registers its teardown to run at exit.

struct GlobalObject
{
	void FUN_141b41ca0();

	uint64_t unk00;  // 00
};

extern GlobalObject DAT_1438cd008;

void FUN_142bbce40();
int FUN_142936bcc(void (*a_func)());

void FUN_142a632a0()
{
	DAT_1438cd008.FUN_141b41ca0();
	FUN_142936bcc(FUN_142bbce40);
}
}   // namespace f4m_142a632a0

// @f4 0x142a632c0
namespace f4m_142a632c0 {
// Registers one factory with the runtime, then hands its teardown record to the
// exit table. Both records are process-wide globals.
void FUN_141b41ca0(void* factory);
void FUN_142936bcc(void* teardown);

extern unsigned char DAT_1458cd030[];
extern unsigned char DAT_142bbce50[];

// src: reasoned name (dynamic initializer that registers a factory object and
// its process-exit teardown record)
void RegisterFactoryAndTeardown()
{
    FUN_141b41ca0(DAT_1458cd030);
    FUN_142936bcc(DAT_142bbce50);
}
}   // namespace f4m_142a632c0

// @f4 0x142a632e0
namespace f4m_142a632e0 {
struct GlobalObject;
extern GlobalObject DAT_1458cd050;
void FUN_141b41ca0(GlobalObject* object);
void FUN_142bbce60();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142a632e0()
{
    FUN_141b41ca0(&DAT_1458cd050);
    return FUN_142936bcc(FUN_142bbce60);
}
}   // namespace f4m_142a632e0

// @f4 0x142a63300
namespace f4m_142a63300 {
extern float DAT_145a05c50;
extern float DAT_145a05c54;

void FUN_142a63300()
{
    const float scale = 15.0f;
    DAT_145a05c50 = DAT_145a05c54 * scale;
}
}   // namespace f4m_142a63300

// @f4 0x142a63320
namespace f4m_142a63320 {
extern float DAT_143743450;
extern float DAT_145a05c54;

void FUN_142a63320()
{
    DAT_145a05c54 = DAT_143743450;
}
}   // namespace f4m_142a63320

// @f4 0x142a63340
namespace f4m_142a63340 {
extern unsigned char DAT_145a05c60[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a63340()
{
	FUN_1414a5bf0(DAT_145a05c60, 0);
}
}   // namespace f4m_142a63340

// @f4 0x142a63350
namespace f4m_142a63350 {
extern float DAT_143743458;
extern float DAT_145a05c5c;

// Derives one global setting from another at startup.
void FUN_142a63350()
{
    DAT_145a05c5c = 1.0f / DAT_143743458;
}
}   // namespace f4m_142a63350

// @f4 0x142a63370
namespace f4m_142a63370 {
extern float DAT_145a05c50;
extern float DAT_145a05c70;

void FUN_142a63370()
{
    DAT_145a05c70 = DAT_145a05c50;
}
}   // namespace f4m_142a63370

// @f4 0x142a63390
namespace f4m_142a63390 {
extern float DAT_145a05c50;
extern float DAT_145a05c58;

void FUN_142a63390()
{
    DAT_145a05c58 = DAT_145a05c50;
}
}   // namespace f4m_142a63390

// @f4 0x142a633b0
namespace f4m_142a633b0 {
extern float DAT_145a05c54;
extern float DAT_145a05c68;

void FUN_142a633b0()
{
    DAT_145a05c68 = DAT_145a05c54;
}
}   // namespace f4m_142a633b0

// @f4 0x142a633d0
namespace f4m_142a633d0 {
extern float DAT_145a05c54;
extern float DAT_145a05c6c;

void FUN_142a633d0()
{
    DAT_145a05c6c = DAT_145a05c54;
}
}   // namespace f4m_142a633d0

// @f4 0x142a633f0
namespace f4m_142a633f0 {
extern float DAT_145a05c5c;
extern float DAT_145a05c90;
extern float DAT_145a05c94;
extern float DAT_145a05c98;

// Fills three global settings from one at startup.
void FUN_142a633f0()
{
    DAT_145a05c90 = DAT_145a05c5c;
    DAT_145a05c94 = DAT_145a05c5c;
    DAT_145a05c98 = DAT_145a05c5c;
}
}   // namespace f4m_142a633f0

// @f4 0x142a63420
namespace f4m_142a63420 {
extern float DAT_143743458;
extern float DAT_145a05c80;
extern float DAT_145a05c84;
extern float DAT_145a05c88;

// Fills three global settings from one at startup.
void FUN_142a63420()
{
    DAT_145a05c80 = DAT_143743458;
    DAT_145a05c84 = DAT_143743458;
    DAT_145a05c88 = DAT_143743458;
}
}   // namespace f4m_142a63420

// @f4 0x142a63450
namespace f4m_142a63450 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbce70();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a63450() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbce70);
}
}   // namespace f4m_142a63450

// @f4 0x142a63480
namespace f4m_142a63480 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a63480()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a63480

// @f4 0x142a63490
namespace f4m_142a63490 {
void FUN_142bbced0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63490()
{
    FUN_142936bcc(FUN_142bbced0);
}
}   // namespace f4m_142a63490

// @f4 0x142a634a0
namespace f4m_142a634a0 {
void FUN_142bbcee0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a634a0()
{
    FUN_142936bcc(FUN_142bbcee0);
}
}   // namespace f4m_142a634a0

// @f4 0x142a634b0
namespace f4m_142a634b0 {
void FUN_142bbcef0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a634b0()
{
    FUN_142936bcc(FUN_142bbcef0);
}
}   // namespace f4m_142a634b0

// @f4 0x142a634c0
namespace f4m_142a634c0 {
void FUN_142bbcf00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a634c0()
{
    FUN_142936bcc(FUN_142bbcf00);
}
}   // namespace f4m_142a634c0

// @f4 0x142a634d0
namespace f4m_142a634d0 {
void FUN_142bbcf10();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a634d0()
{
    FUN_142936bcc(FUN_142bbcf10);
}
}   // namespace f4m_142a634d0

// @f4 0x142a634e0
namespace f4m_142a634e0 {
void FUN_142bbcf20();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a634e0()
{
    FUN_142936bcc(FUN_142bbcf20);
}
}   // namespace f4m_142a634e0

// @f4 0x142a634f0
namespace f4m_142a634f0 {
extern float DAT_145a05ca4;
extern float DAT_145a05ca0;

// Derives one global setting from another at startup.
void FUN_142a634f0()
{
    DAT_145a05ca0 = DAT_145a05ca4 * 15.0f;
}
}   // namespace f4m_142a634f0

// @f4 0x142a63510
namespace f4m_142a63510 {
extern float DAT_143743630;
extern float DAT_145a05ca4;

void FUN_142a63510()
{
    DAT_145a05ca4 = DAT_143743630;
}
}   // namespace f4m_142a63510

// @f4 0x142a63530
namespace f4m_142a63530 {
extern unsigned char DAT_145a05cb0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a63530()
{
	FUN_1414a5bf0(DAT_145a05cb0, 0);
}
}   // namespace f4m_142a63530

// @f4 0x142a63540
namespace f4m_142a63540 {
extern float DAT_143743664;
extern float DAT_145a05cc0;

// Derives one global setting from another at startup.
void FUN_142a63540()
{
    DAT_145a05cc0 = 1.0f / DAT_143743664;
}
}   // namespace f4m_142a63540

// @f4 0x142a63560
namespace f4m_142a63560 {
extern float DAT_145a05ca0;
extern float DAT_145a05cbc;

void FUN_142a63560()
{
    DAT_145a05cbc = DAT_145a05ca0;
}
}   // namespace f4m_142a63560

// @f4 0x142a63580
namespace f4m_142a63580 {
extern float DAT_145a05ca0;
extern float DAT_145a05ca8;

void FUN_142a63580()
{
    DAT_145a05ca8 = DAT_145a05ca0;
}
}   // namespace f4m_142a63580

// @f4 0x142a635a0
namespace f4m_142a635a0 {
extern float DAT_145a05ca4;
extern float DAT_145a05cac;

void FUN_142a635a0()
{
    DAT_145a05cac = DAT_145a05ca4;
}
}   // namespace f4m_142a635a0

// @f4 0x142a635c0
namespace f4m_142a635c0 {
extern float DAT_145a05ca4;
extern float DAT_145a05cb8;

void FUN_142a635c0()
{
    DAT_145a05cb8 = DAT_145a05ca4;
}
}   // namespace f4m_142a635c0

// @f4 0x142a635e0
namespace f4m_142a635e0 {
extern float DAT_145a05cc0;
extern float DAT_145a05ce0;
extern float DAT_145a05ce4;
extern float DAT_145a05ce8;

// Fills three global settings from one at startup.
void FUN_142a635e0()
{
    DAT_145a05ce0 = DAT_145a05cc0;
    DAT_145a05ce4 = DAT_145a05cc0;
    DAT_145a05ce8 = DAT_145a05cc0;
}
}   // namespace f4m_142a635e0

// @f4 0x142a63610
namespace f4m_142a63610 {
extern float DAT_143743664;
extern float DAT_145a05cd0;
extern float DAT_145a05cd4;
extern float DAT_145a05cd8;

// Fills three global settings from one at startup.
void FUN_142a63610()
{
    DAT_145a05cd0 = DAT_143743664;
    DAT_145a05cd4 = DAT_143743664;
    DAT_145a05cd8 = DAT_143743664;
}
}   // namespace f4m_142a63610

// @f4 0x142a63640
namespace f4m_142a63640 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbcf30();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a63640() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbcf30);
}
}   // namespace f4m_142a63640

// @f4 0x142a63670
namespace f4m_142a63670 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a63670()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a63670

// @f4 0x142a63680
namespace f4m_142a63680 {
void FUN_142bbcf90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63680()
{
    FUN_142936bcc(FUN_142bbcf90);
}
}   // namespace f4m_142a63680

// @f4 0x142a63690
namespace f4m_142a63690 {
void FUN_142bbcfa0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63690()
{
    FUN_142936bcc(FUN_142bbcfa0);
}
}   // namespace f4m_142a63690

// @f4 0x142a636a0
namespace f4m_142a636a0 {
void FUN_142bbcfb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a636a0()
{
    FUN_142936bcc(FUN_142bbcfb0);
}
}   // namespace f4m_142a636a0

// @f4 0x142a636b0
namespace f4m_142a636b0 {
void FUN_142bbcfc0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a636b0()
{
    FUN_142936bcc(FUN_142bbcfc0);
}
}   // namespace f4m_142a636b0

// @f4 0x142a636c0
namespace f4m_142a636c0 {
void FUN_142bbcfd0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a636c0()
{
    FUN_142936bcc(FUN_142bbcfd0);
}
}   // namespace f4m_142a636c0

// @f4 0x142a636d0
namespace f4m_142a636d0 {
void FUN_142bbcfe0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a636d0()
{
    FUN_142936bcc(FUN_142bbcfe0);
}
}   // namespace f4m_142a636d0

// @f4 0x142a636e0
namespace f4m_142a636e0 {
extern float DAT_145a05cf4;
extern float DAT_145a05cf0;

// Derives one global setting from another at startup.
void FUN_142a636e0()
{
    DAT_145a05cf0 = DAT_145a05cf4 * 15.0f;
}
}   // namespace f4m_142a636e0

// @f4 0x142a63700
namespace f4m_142a63700 {
extern float DAT_143743698;
extern float DAT_145a05cf4;

void FUN_142a63700()
{
    DAT_145a05cf4 = DAT_143743698;
}
}   // namespace f4m_142a63700

// @f4 0x142a63720
namespace f4m_142a63720 {
extern unsigned char DAT_145a05d00[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a63720()
{
	FUN_1414a5bf0(DAT_145a05d00, 0);
}
}   // namespace f4m_142a63720

// @f4 0x142a63730
namespace f4m_142a63730 {
extern float DAT_1437436cc;
extern float DAT_145a05d10;

// Derives one global setting from another at startup.
void FUN_142a63730()
{
    DAT_145a05d10 = 1.0f / DAT_1437436cc;
}
}   // namespace f4m_142a63730

// @f4 0x142a63750
namespace f4m_142a63750 {
extern float DAT_145a05cf0;
extern float DAT_145a05d0c;

void FUN_142a63750()
{
    DAT_145a05d0c = DAT_145a05cf0;
}
}   // namespace f4m_142a63750

// @f4 0x142a63770
namespace f4m_142a63770 {
extern float DAT_145a05cf0;
extern float DAT_145a05cf8;

void FUN_142a63770()
{
    DAT_145a05cf8 = DAT_145a05cf0;
}
}   // namespace f4m_142a63770

// @f4 0x142a63790
namespace f4m_142a63790 {
extern float DAT_145a05cf4;
extern float DAT_145a05cfc;

void FUN_142a63790()
{
    DAT_145a05cfc = DAT_145a05cf4;
}
}   // namespace f4m_142a63790

// @f4 0x142a637b0
namespace f4m_142a637b0 {
extern float DAT_145a05cf4;
extern float DAT_145a05d08;

void FUN_142a637b0()
{
    DAT_145a05d08 = DAT_145a05cf4;
}
}   // namespace f4m_142a637b0

// @f4 0x142a637d0
namespace f4m_142a637d0 {
extern float DAT_145a05d10;
extern float DAT_145a05d30;
extern float DAT_145a05d34;
extern float DAT_145a05d38;

// Fills three global settings from one at startup.
void FUN_142a637d0()
{
    DAT_145a05d30 = DAT_145a05d10;
    DAT_145a05d34 = DAT_145a05d10;
    DAT_145a05d38 = DAT_145a05d10;
}
}   // namespace f4m_142a637d0

// @f4 0x142a63800
namespace f4m_142a63800 {
extern float DAT_1437436cc;
extern float DAT_145a05d20;
extern float DAT_145a05d24;
extern float DAT_145a05d28;

// Fills three global settings from one at startup.
void FUN_142a63800()
{
    DAT_145a05d20 = DAT_1437436cc;
    DAT_145a05d24 = DAT_1437436cc;
    DAT_145a05d28 = DAT_1437436cc;
}
}   // namespace f4m_142a63800

// @f4 0x142a63830
namespace f4m_142a63830 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbcff0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a63830() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbcff0);
}
}   // namespace f4m_142a63830

// @f4 0x142a63860
namespace f4m_142a63860 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a63860()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a63860

// @f4 0x142a63870
namespace f4m_142a63870 {
void FUN_142bbd050();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63870()
{
    FUN_142936bcc(FUN_142bbd050);
}
}   // namespace f4m_142a63870

// @f4 0x142a63880
namespace f4m_142a63880 {
void FUN_142bbd060();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63880()
{
    FUN_142936bcc(FUN_142bbd060);
}
}   // namespace f4m_142a63880

// @f4 0x142a63890
namespace f4m_142a63890 {
void FUN_142bbd070();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63890()
{
    FUN_142936bcc(FUN_142bbd070);
}
}   // namespace f4m_142a63890

// @f4 0x142a638a0
namespace f4m_142a638a0 {
void FUN_142bbd080();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a638a0()
{
    FUN_142936bcc(FUN_142bbd080);
}
}   // namespace f4m_142a638a0

// @f4 0x142a638b0
namespace f4m_142a638b0 {
void FUN_142bbd090();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a638b0()
{
    FUN_142936bcc(FUN_142bbd090);
}
}   // namespace f4m_142a638b0

// @f4 0x142a638c0
namespace f4m_142a638c0 {
void FUN_142bbd0a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a638c0()
{
    FUN_142936bcc(FUN_142bbd0a0);
}
}   // namespace f4m_142a638c0

// @f4 0x142a638d0
namespace f4m_142a638d0 {
extern float DAT_145a05d4c;
extern float DAT_145a05d48;

// Derives one global setting from another at startup.
void FUN_142a638d0()
{
    DAT_145a05d48 = DAT_145a05d4c * 15.0f;
}
}   // namespace f4m_142a638d0

// @f4 0x142a638f0
namespace f4m_142a638f0 {
extern float DAT_143743780;
extern float DAT_145a05d4c;

void FUN_142a638f0()
{
    DAT_145a05d4c = DAT_143743780;
}
}   // namespace f4m_142a638f0

// @f4 0x142a63910
namespace f4m_142a63910 {
extern unsigned char DAT_145a05d40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a63910()
{
	FUN_1414a5bf0(DAT_145a05d40, 0);
}
}   // namespace f4m_142a63910

// @f4 0x142a63920
namespace f4m_142a63920 {
extern float DAT_1437437b4;
extern float DAT_145a05d60;

// Derives one global setting from another at startup.
void FUN_142a63920()
{
    DAT_145a05d60 = 1.0f / DAT_1437437b4;
}
}   // namespace f4m_142a63920

// @f4 0x142a63940
namespace f4m_142a63940 {
extern float DAT_145a05d48;
extern float DAT_145a05d5c;

void FUN_142a63940()
{
    DAT_145a05d5c = DAT_145a05d48;
}
}   // namespace f4m_142a63940

// @f4 0x142a63960
namespace f4m_142a63960 {
extern float DAT_145a05d48;
extern float DAT_145a05d50;

void FUN_142a63960()
{
    DAT_145a05d50 = DAT_145a05d48;
}
}   // namespace f4m_142a63960

// @f4 0x142a63980
namespace f4m_142a63980 {
extern float DAT_145a05d4c;
extern float DAT_145a05d54;

void FUN_142a63980()
{
    DAT_145a05d54 = DAT_145a05d4c;
}
}   // namespace f4m_142a63980

// @f4 0x142a639a0
namespace f4m_142a639a0 {
extern float DAT_145a05d4c;
extern float DAT_145a05d58;

void FUN_142a639a0()
{
    DAT_145a05d58 = DAT_145a05d4c;
}
}   // namespace f4m_142a639a0

// @f4 0x142a639c0
namespace f4m_142a639c0 {
extern float DAT_145a05d60;
extern float DAT_145a05d80;
extern float DAT_145a05d84;
extern float DAT_145a05d88;

// Fills three global settings from one at startup.
void FUN_142a639c0()
{
    DAT_145a05d80 = DAT_145a05d60;
    DAT_145a05d84 = DAT_145a05d60;
    DAT_145a05d88 = DAT_145a05d60;
}
}   // namespace f4m_142a639c0

// @f4 0x142a639f0
namespace f4m_142a639f0 {
extern float DAT_1437437b4;
extern float DAT_145a05d70;
extern float DAT_145a05d74;
extern float DAT_145a05d78;

// Fills three global settings from one at startup.
void FUN_142a639f0()
{
    DAT_145a05d70 = DAT_1437437b4;
    DAT_145a05d74 = DAT_1437437b4;
    DAT_145a05d78 = DAT_1437437b4;
}
}   // namespace f4m_142a639f0

// @f4 0x142a63a20
namespace f4m_142a63a20 {
void FUN_142bbd0b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63a20()
{
    FUN_142936bcc(FUN_142bbd0b0);
}
}   // namespace f4m_142a63a20

// @f4 0x142a63a30
namespace f4m_142a63a30 {
void FUN_142bbd0c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63a30()
{
    FUN_142936bcc(FUN_142bbd0c0);
}
}   // namespace f4m_142a63a30

// @f4 0x142a63a40
namespace f4m_142a63a40 {
void FUN_142bbd0d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63a40()
{
    FUN_142936bcc(FUN_142bbd0d0);
}
}   // namespace f4m_142a63a40

// @f4 0x142a63a50
namespace f4m_142a63a50 {
void FUN_142bbd0e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63a50()
{
    FUN_142936bcc(FUN_142bbd0e0);
}
}   // namespace f4m_142a63a50

// @f4 0x142a63a60
namespace f4m_142a63a60 {
void FUN_142bbd0f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63a60()
{
    FUN_142936bcc(FUN_142bbd0f0);
}
}   // namespace f4m_142a63a60

// @f4 0x142a63a70
namespace f4m_142a63a70 {
extern unsigned char DAT_145a05d90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a63a70()
{
	FUN_1414a5bf0(DAT_145a05d90, 0);
}
}   // namespace f4m_142a63a70

// @f4 0x142a63a80
namespace f4m_142a63a80 {
struct BSFixedString;
extern BSFixedString DAT_145a05db8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bbd100();
int FUN_142936bcc(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int FUN_142a63a80()
{
    FUN_141b41d40(&DAT_145a05db8, "ScriptObject");
    return FUN_142936bcc(FUN_142bbd100);
}
}   // namespace f4m_142a63a80

// @f4 0x142a63ab0
namespace f4m_142a63ab0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a05d98[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bbd110();

void FUN_142a63ab0()
{
    FUN_141b41d40(DAT_145a05d98, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bbd110);
}
}   // namespace f4m_142a63ab0

// @f4 0x142a63ae0
namespace f4m_142a63ae0 {
struct BSFixedString;
extern BSFixedString DAT_145a05db0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bbd120();
int FUN_142936bcc(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int FUN_142a63ae0()
{
    FUN_141b41d40(&DAT_145a05db0, "self");
    return FUN_142936bcc(FUN_142bbd120);
}
}   // namespace f4m_142a63ae0

// @f4 0x142a63b10
namespace f4m_142a63b10 {
struct BSFixedString;
extern BSFixedString DAT_145a05da8;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bbd130();
int FUN_142936bcc(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int FUN_142a63b10()
{
    FUN_141b41d40(&DAT_145a05da8, "::State");
    return FUN_142936bcc(FUN_142bbd130);
}
}   // namespace f4m_142a63b10

// @f4 0x142a63b40
namespace f4m_142a63b40 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_145a05da0[];
void FUN_141b41d40(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142bbd140();

void FUN_142a63b40()
{
    FUN_141b41d40(DAT_145a05da0, DAT_142c4bb83);
    FUN_142936bcc(FUN_142bbd140);
}
}   // namespace f4m_142a63b40

// @f4 0x142a63b70
namespace f4m_142a63b70 {
struct BSFixedString;
extern BSFixedString DAT_145a05dc0;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142bbd150();
int FUN_142936bcc(void (*function)());

// Builds the global "conditional" string and schedules its release.  src: STRING "conditional"
int FUN_142a63b70()
{
    FUN_141b41d40(&DAT_145a05dc0, "conditional");
    return FUN_142936bcc(FUN_142bbd150);
}
}   // namespace f4m_142a63b70

// @f4 0x142a63bc0
namespace f4m_142a63bc0 {
extern unsigned char DAT_145a05dd8[];
void FUN_141ba6400(void*, const char*, int);

void FUN_142a63bc0()
{
    FUN_141ba6400(DAT_145a05dd8, "BSTempEffect", 0);
}
}   // namespace f4m_142a63bc0

// @f4 0x142a63be0
namespace f4m_142a63be0 {
struct TempEffectRegistry
{
    char state[96];
};
struct TempEffectFactory;

extern bool DAT_145a05dd0;
extern TempEffectRegistry DAT_145a05df0;
extern TempEffectFactory* DAT_145a05e18;
extern TempEffectFactory DAT_1437437d8;

void* FUN_142936d38(void* destination, int value, size_t size);
void FUN_142bbd180();
int FUN_142936bcc(void (*cleanup)());

void FUN_142a63be0()
{
    if (!DAT_145a05dd0)
    {
        FUN_142936d38(&DAT_145a05df0, 0, sizeof(DAT_145a05df0));
        DAT_145a05dd0 = true;
    }
    DAT_145a05e18 = &DAT_1437437d8;
    FUN_142936bcc(FUN_142bbd180);
}
}   // namespace f4m_142a63be0

// @f4 0x142a63c30
namespace f4m_142a63c30 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint8_t DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];
extern unsigned char DAT_1437437c0[];
extern unsigned char* DAT_145a05e28;

void FUN_142bbd1d0();
void FUN_142936bcc(void (*destructor)());

void FUN_142a63c30()
{
    if (DAT_145a05dd0 == 0)
    {
        memset(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05e28 = DAT_1437437c0;
    FUN_142936bcc(FUN_142bbd1d0);
}
}   // namespace f4m_142a63c30

// @f4 0x142a63c80
namespace f4m_142a63c80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint8_t DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];
extern unsigned char DAT_1437437d0[];
extern unsigned char* DAT_145a05e10;

void FUN_142bbd220();
void FUN_142936bcc(void (*destructor)());

void FUN_142a63c80()
{
    if (DAT_145a05dd0 == 0)
    {
        memset(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05e10 = DAT_1437437d0;
    FUN_142936bcc(FUN_142bbd220);
}
}   // namespace f4m_142a63c80

// @f4 0x142a63cd0
namespace f4m_142a63cd0 {
// Dynamic initializer for sWeaponBloodTempEffectFactory // src: PDB 1.10.155

extern unsigned char DAT_145a05dd0;  // bTempEffectFactoriesInitialized
extern unsigned char DAT_145a05df0[];  // pTempEffectFactoriesA
extern __int64 DAT_1437437c8[];  // factory pointer array
extern __int64 DAT_145a05df8;  // sWeaponBloodTempEffectFactory

void FUN_142936d38(__int64 dst, int src, int len);  // memset_0
__int64 FUN_142936bcc(__int64 func);  // atexit
void FUN_142bbd270(void);  // dynamic atexit destructor for sWeaponBloodTempEffectFactory // src: PDB 1.10.155

__int64 FUN_142a63cd0(void)
{
    if (!DAT_145a05dd0)
    {
        FUN_142936d38((__int64)DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05df8 = (__int64)DAT_1437437c8;
    return FUN_142936bcc((__int64)FUN_142bbd270);
}
}   // namespace f4m_142a63cd0

// @f4 0x142a63d20
namespace f4m_142a63d20 {
void FUN_142bbd2c0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_143743920 is statically initialised with the BSList<BSTempEffectDebris*> vtable)
// Registers the exit-time destructor of that BSList<BSTempEffectDebris*> object.
int RegisterExitDestructor_BSList_BSTempEffectDebris()
{
    return FUN_142936bcc(FUN_142bbd2c0);
}
}   // namespace f4m_142a63d20

// @f4 0x142a63d30
namespace f4m_142a63d30 {
extern unsigned char DAT_1438cd038[];
void FUN_142bbd330();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a63d30() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bbd330);
}
}   // namespace f4m_142a63d30

// @f4 0x142a63d60
namespace f4m_142a63d60 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a63d60()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a63d60

// @f4 0x142a63d70
namespace f4m_142a63d70 {
void FUN_142bbd390();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63d70()
{
    FUN_142936bcc(FUN_142bbd390);
}
}   // namespace f4m_142a63d70

// @f4 0x142a63d80
namespace f4m_142a63d80 {
void FUN_142bbd3a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63d80()
{
    FUN_142936bcc(FUN_142bbd3a0);
}
}   // namespace f4m_142a63d80

// @f4 0x142a63d90
namespace f4m_142a63d90 {
void FUN_142bbd3b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63d90()
{
    FUN_142936bcc(FUN_142bbd3b0);
}
}   // namespace f4m_142a63d90

// @f4 0x142a63da0
namespace f4m_142a63da0 {
void FUN_142bbd3c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63da0()
{
    FUN_142936bcc(FUN_142bbd3c0);
}
}   // namespace f4m_142a63da0

// @f4 0x142a63db0
namespace f4m_142a63db0 {
void FUN_142bbd3d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63db0()
{
    FUN_142936bcc(FUN_142bbd3d0);
}
}   // namespace f4m_142a63db0

// @f4 0x142a63dc0
namespace f4m_142a63dc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145a05e70;
extern TypeInfo DAT_145a05dd8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectDebris type by name.  src: STRING "BSTempEffectDebris"
void FUN_142a63dc0()
{
    FUN_141ba6400(&DAT_145a05e70, "BSTempEffectDebris", &DAT_145a05dd8);
}
}   // namespace f4m_142a63dc0

// @f4 0x142a63de0
namespace f4m_142a63de0 {
extern float DAT_145a05e54;
extern float DAT_145a05e68;

// Derives one global setting from another at startup.
void FUN_142a63de0()
{
    DAT_145a05e68 = DAT_145a05e54 * 15.0f;
}
}   // namespace f4m_142a63de0

// @f4 0x142a63e00
namespace f4m_142a63e00 {
extern float DAT_143743918;
extern float DAT_145a05e54;

void FUN_142a63e00()
{
    DAT_145a05e54 = DAT_143743918;
}
}   // namespace f4m_142a63e00

// @f4 0x142a63e20
namespace f4m_142a63e20 {
extern unsigned char DAT_145a05e58[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a63e20()
{
	FUN_1414a5bf0(DAT_145a05e58, 0);
}
}   // namespace f4m_142a63e20

// @f4 0x142a63e30
namespace f4m_142a63e30 {
extern float DAT_143743940;
extern float DAT_145a05e50;

// Derives one global setting from another at startup.
void FUN_142a63e30()
{
    DAT_145a05e50 = 1.0f / DAT_143743940;
}
}   // namespace f4m_142a63e30

// @f4 0x142a63e50
namespace f4m_142a63e50 {
extern float DAT_145a05e68;
extern float DAT_145a05e6c;

void FUN_142a63e50()
{
    DAT_145a05e6c = DAT_145a05e68;
}
}   // namespace f4m_142a63e50

// @f4 0x142a63e70
namespace f4m_142a63e70 {
extern float DAT_145a05e54;
extern float DAT_145a05e60;

void FUN_142a63e70()
{
    DAT_145a05e60 = DAT_145a05e54;
}
}   // namespace f4m_142a63e70

// @f4 0x142a63e90
namespace f4m_142a63e90 {
extern float DAT_145a05e54;
extern float DAT_145a05e64;

void FUN_142a63e90()
{
    DAT_145a05e64 = DAT_145a05e54;
}
}   // namespace f4m_142a63e90

// @f4 0x142a63eb0
namespace f4m_142a63eb0 {
extern float DAT_145a05e50;
extern float DAT_145a05e90;
extern float DAT_145a05e94;
extern float DAT_145a05e98;

// Fills three global settings from one at startup.
void FUN_142a63eb0()
{
    DAT_145a05e90 = DAT_145a05e50;
    DAT_145a05e94 = DAT_145a05e50;
    DAT_145a05e98 = DAT_145a05e50;
}
}   // namespace f4m_142a63eb0

// @f4 0x142a63ee0
namespace f4m_142a63ee0 {
extern float DAT_143743940;
extern float DAT_145a05e80;
extern float DAT_145a05e84;
extern float DAT_145a05e88;

// Fills three global settings from one at startup.
void FUN_142a63ee0()
{
    DAT_145a05e80 = DAT_143743940;
    DAT_145a05e84 = DAT_143743940;
    DAT_145a05e88 = DAT_143743940;
}
}   // namespace f4m_142a63ee0

// @f4 0x142a63f10
namespace f4m_142a63f10 {
void FUN_142bbd3e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63f10()
{
    FUN_142936bcc(FUN_142bbd3e0);
}
}   // namespace f4m_142a63f10

// @f4 0x142a63f20
namespace f4m_142a63f20 {
void FUN_142bbd3f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63f20()
{
    FUN_142936bcc(FUN_142bbd3f0);
}
}   // namespace f4m_142a63f20

// @f4 0x142a63f30
namespace f4m_142a63f30 {
void FUN_142bbd400();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63f30()
{
    FUN_142936bcc(FUN_142bbd400);
}
}   // namespace f4m_142a63f30

// @f4 0x142a63f40
namespace f4m_142a63f40 {
void FUN_142bbd410();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63f40()
{
    FUN_142936bcc(FUN_142bbd410);
}
}   // namespace f4m_142a63f40

// @f4 0x142a63f50
namespace f4m_142a63f50 {
void FUN_142bbd420();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a63f50()
{
    FUN_142936bcc(FUN_142bbd420);
}
}   // namespace f4m_142a63f50

// @f4 0x142a63f60
namespace f4m_142a63f60 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_145a05ea8;
extern TypeInfo DAT_145a05dd8;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectGeometryDecal type by name.  src: STRING "BSTempEffectGeometryDecal"
void FUN_142a63f60()
{
    FUN_141ba6400(&DAT_145a05ea8, "BSTempEffectGeometryDecal", &DAT_145a05dd8);
}
}   // namespace f4m_142a63f60

// @f4 0x142a63f80
namespace f4m_142a63f80 {
extern unsigned char DAT_145a05ea0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a63f80()
{
	FUN_1414a5bf0(DAT_145a05ea0, 0);
}
}   // namespace f4m_142a63f80

// @f4 0x142a63ff0
namespace f4m_142a63ff0 {
extern unsigned char DAT_143743aa8[];
void FUN_14072e470(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142bbd470();

void FUN_142a63ff0()
{
    FUN_14072e470(3, DAT_143743aa8);
    FUN_142936bcc(FUN_142bbd470);
}
}   // namespace f4m_142a63ff0

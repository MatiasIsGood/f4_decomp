// src/f4staging/f4blk_142ab0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142aba010
namespace f4m_142aba010 {
extern char DAT_142d60c80;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7b50;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea7c0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142aba010() {
    FUN_141001360(&DAT_145ad7b50, &DAT_142d60c80);
    DAT_145ad7b50.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7b50);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea7c0);
}
}   // namespace f4m_142aba010

// @f4 0x142aba090
namespace f4m_142aba090 {
extern char DAT_142d60c00;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7b10;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea7d0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142aba090() {
    FUN_141001360(&DAT_145ad7b10, &DAT_142d60c00);
    DAT_145ad7b10.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7b10);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea7d0);
}
}   // namespace f4m_142aba090

// @f4 0x142aba110
namespace f4m_142aba110 {
extern char DAT_142d60be0;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad7b00;
extern char DAT_142d10218;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142bea7e0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142aba110() {
    FUN_141001360(&DAT_145ad7b00, &DAT_142d60be0);
    DAT_145ad7b00.vtable = &DAT_142d10218;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad7b00);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142bea7e0);
}
}   // namespace f4m_142aba110

// @f4 0x142aba190
namespace f4m_142aba190 {
extern float DAT_1437b9b38;
extern float DAT_145ad785c;

// Derives one global setting from another at startup.
void FUN_142aba190()
{
    DAT_145ad785c = 1.0f / DAT_1437b9b38;
}
}   // namespace f4m_142aba190

// @f4 0x142aba1b0
namespace f4m_142aba1b0 {
extern float DAT_145ad7854;
extern float DAT_145ad7858;

void FUN_142aba1b0()
{
    DAT_145ad7858 = DAT_145ad7854;
}
}   // namespace f4m_142aba1b0

// @f4 0x142aba1d0
namespace f4m_142aba1d0 {
extern float DAT_145ad7854;
extern float DAT_145ad7860;

void FUN_142aba1d0()
{
    DAT_145ad7860 = DAT_145ad7854;
}
}   // namespace f4m_142aba1d0

// @f4 0x142aba1f0
namespace f4m_142aba1f0 {
extern float DAT_145ad7848;
extern float DAT_145ad784c;

void FUN_142aba1f0()
{
    DAT_145ad784c = DAT_145ad7848;
}
}   // namespace f4m_142aba1f0

// @f4 0x142aba210
namespace f4m_142aba210 {
extern float DAT_145ad7848;
extern float DAT_145ad7850;

void FUN_142aba210()
{
    DAT_145ad7850 = DAT_145ad7848;
}
}   // namespace f4m_142aba210

// @f4 0x142aba230
namespace f4m_142aba230 {
struct GlobalObject;
extern GlobalObject DAT_145ad7a20;
void FUN_14105d210(GlobalObject* object);
void FUN_142bea7f0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba230()
{
    FUN_14105d210(&DAT_145ad7a20);
    return FUN_142936bcc(FUN_142bea7f0);
}
}   // namespace f4m_142aba230

// @f4 0x142aba250
namespace f4m_142aba250 {
struct GlobalObject;
extern GlobalObject DAT_145ad79f8;
void FUN_14105d2b0(GlobalObject* object);
void FUN_142bea820();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba250()
{
    FUN_14105d2b0(&DAT_145ad79f8);
    return FUN_142936bcc(FUN_142bea820);
}
}   // namespace f4m_142aba250

// @f4 0x142aba270
namespace f4m_142aba270 {
struct GlobalObject;
extern GlobalObject DAT_145ad79d0;
void FUN_14105d350(GlobalObject* object);
void FUN_142bea850();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba270()
{
    FUN_14105d350(&DAT_145ad79d0);
    return FUN_142936bcc(FUN_142bea850);
}
}   // namespace f4m_142aba270

// @f4 0x142aba290
namespace f4m_142aba290 {
struct GlobalObject;
extern GlobalObject DAT_145ad7958;
void FUN_14105d3f0(GlobalObject* object);
void FUN_142bea880();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba290()
{
    FUN_14105d3f0(&DAT_145ad7958);
    return FUN_142936bcc(FUN_142bea880);
}
}   // namespace f4m_142aba290

// @f4 0x142aba2b0
namespace f4m_142aba2b0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7930;
void FUN_14105d490(GlobalObject* object);
void FUN_142bea8b0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba2b0()
{
    FUN_14105d490(&DAT_145ad7930);
    return FUN_142936bcc(FUN_142bea8b0);
}
}   // namespace f4m_142aba2b0

// @f4 0x142aba2d0
namespace f4m_142aba2d0 {
struct GlobalObject;
extern GlobalObject DAT_145ad79a8;
void FUN_14105d530(GlobalObject* object);
void FUN_142bea8e0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba2d0()
{
    FUN_14105d530(&DAT_145ad79a8);
    return FUN_142936bcc(FUN_142bea8e0);
}
}   // namespace f4m_142aba2d0

// @f4 0x142aba2f0
namespace f4m_142aba2f0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7980;
void FUN_14105d5d0(GlobalObject* object);
void FUN_142bea910();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba2f0()
{
    FUN_14105d5d0(&DAT_145ad7980);
    return FUN_142936bcc(FUN_142bea910);
}
}   // namespace f4m_142aba2f0

// @f4 0x142aba310
namespace f4m_142aba310 {
struct GlobalObject;
extern GlobalObject DAT_145ad7868;
void FUN_14105d670(GlobalObject* object);
void FUN_142bea940();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba310()
{
    FUN_14105d670(&DAT_145ad7868);
    return FUN_142936bcc(FUN_142bea940);
}
}   // namespace f4m_142aba310

// @f4 0x142aba330
namespace f4m_142aba330 {
struct GlobalObject;
extern GlobalObject DAT_145ad7a98;
void FUN_14105d710(GlobalObject* object);
void FUN_142bea970();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba330()
{
    FUN_14105d710(&DAT_145ad7a98);
    return FUN_142936bcc(FUN_142bea970);
}
}   // namespace f4m_142aba330

// @f4 0x142aba350
namespace f4m_142aba350 {
struct GlobalObject;
extern GlobalObject DAT_145ad7a70;
void FUN_14105d7b0(GlobalObject* object);
void FUN_142bea9a0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba350()
{
    FUN_14105d7b0(&DAT_145ad7a70);
    return FUN_142936bcc(FUN_142bea9a0);
}
}   // namespace f4m_142aba350

// @f4 0x142aba370
namespace f4m_142aba370 {
struct GlobalObject;
extern GlobalObject DAT_145ad78b8;
void FUN_14105d850(GlobalObject* object);
void FUN_142bea9d0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba370()
{
    FUN_14105d850(&DAT_145ad78b8);
    return FUN_142936bcc(FUN_142bea9d0);
}
}   // namespace f4m_142aba370

// @f4 0x142aba390
namespace f4m_142aba390 {
struct GlobalObject;
extern GlobalObject DAT_145ad7ac0;
void FUN_14105d8f0(GlobalObject* object);
void FUN_142beaa00();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba390()
{
    FUN_14105d8f0(&DAT_145ad7ac0);
    return FUN_142936bcc(FUN_142beaa00);
}
}   // namespace f4m_142aba390

// @f4 0x142aba3b0
namespace f4m_142aba3b0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7908;
void FUN_14105d990(GlobalObject* object);
void FUN_142beaa30();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba3b0()
{
    FUN_14105d990(&DAT_145ad7908);
    return FUN_142936bcc(FUN_142beaa30);
}
}   // namespace f4m_142aba3b0

// @f4 0x142aba3d0
namespace f4m_142aba3d0 {
struct GlobalObject;
extern GlobalObject DAT_145ad78e0;
void FUN_14105da30(GlobalObject* object);
void FUN_142beaa60();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba3d0()
{
    FUN_14105da30(&DAT_145ad78e0);
    return FUN_142936bcc(FUN_142beaa60);
}
}   // namespace f4m_142aba3d0

// @f4 0x142aba3f0
namespace f4m_142aba3f0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7a48;
void FUN_14105dad0(GlobalObject* object);
void FUN_142beaa90();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba3f0()
{
    FUN_14105dad0(&DAT_145ad7a48);
    return FUN_142936bcc(FUN_142beaa90);
}
}   // namespace f4m_142aba3f0

// @f4 0x142aba410
namespace f4m_142aba410 {
struct GlobalObject;
extern GlobalObject DAT_145ad7890;
void FUN_14105db70(GlobalObject* object);
void FUN_142beaac0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142aba410()
{
    FUN_14105db70(&DAT_145ad7890);
    return FUN_142936bcc(FUN_142beaac0);
}
}   // namespace f4m_142aba410

// @f4 0x142aba430
namespace f4m_142aba430 {
extern float DAT_145ad785c;
extern float DAT_145ad7b70;
extern float DAT_145ad7b74;
extern float DAT_145ad7b78;

void FUN_142aba430()
{
	DAT_145ad7b70 = DAT_145ad785c;
	DAT_145ad7b74 = DAT_145ad785c;
	DAT_145ad7b78 = DAT_145ad785c;
}
}   // namespace f4m_142aba430

// @f4 0x142aba460
namespace f4m_142aba460 {
extern float DAT_1437b9b38;
extern float DAT_145ad7b60;
extern float DAT_145ad7b64;
extern float DAT_145ad7b68;

void FUN_142aba460()
{
	DAT_145ad7b60 = DAT_1437b9b38;
	DAT_145ad7b64 = DAT_1437b9b38;
	DAT_145ad7b68 = DAT_1437b9b38;
}
}   // namespace f4m_142aba460

// @f4 0x142aba490
namespace f4m_142aba490 {
extern unsigned char DAT_1438cd038[];
void FUN_142beaaf0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aba490() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beaaf0);
}
}   // namespace f4m_142aba490

// @f4 0x142aba4c0
namespace f4m_142aba4c0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aba4c0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aba4c0

// @f4 0x142aba4d0
namespace f4m_142aba4d0 {
void FUN_142936bcc(void (*)());
void FUN_142beab50();

void FUN_142aba4d0()
{
    FUN_142936bcc(FUN_142beab50);
}
}   // namespace f4m_142aba4d0

// @f4 0x142aba4e0
namespace f4m_142aba4e0 {
void FUN_142936bcc(void (*)());
void FUN_142beab60();

void FUN_142aba4e0()
{
    FUN_142936bcc(FUN_142beab60);
}
}   // namespace f4m_142aba4e0

// @f4 0x142aba4f0
namespace f4m_142aba4f0 {
void FUN_142936bcc(void (*)());
void FUN_142beab70();

void FUN_142aba4f0()
{
    FUN_142936bcc(FUN_142beab70);
}
}   // namespace f4m_142aba4f0

// @f4 0x142aba500
namespace f4m_142aba500 {
void FUN_142936bcc(void (*)());
void FUN_142beab80();

void FUN_142aba500()
{
    FUN_142936bcc(FUN_142beab80);
}
}   // namespace f4m_142aba500

// @f4 0x142aba510
namespace f4m_142aba510 {
extern float DAT_145ad8340;
extern float DAT_145ad834c;

// Derives one global setting from another at startup.
void FUN_142aba510()
{
    DAT_145ad834c = DAT_145ad8340 * 15.0f;
}
}   // namespace f4m_142aba510

// @f4 0x142aba530
namespace f4m_142aba530 {
extern float DAT_1437c9874;
extern float DAT_145ad8340;

void FUN_142aba530()
{
    DAT_145ad8340 = DAT_1437c9874;
}
}   // namespace f4m_142aba530

// @f4 0x142aba550
namespace f4m_142aba550 {
extern float DAT_145ad8340;
extern float DAT_145ad8354;

// Derives one global setting from another at startup.
void FUN_142aba550()
{
    DAT_145ad8354 = DAT_145ad8340 * 360.0f;
}
}   // namespace f4m_142aba550

// @f4 0x142aba570
namespace f4m_142aba570 {
extern unsigned char DAT_145ad8358[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aba570()
{
	FUN_1414a5bf0(DAT_145ad8358, 0);
}
}   // namespace f4m_142aba570

// @f4 0x142aba640
namespace f4m_142aba640 {
extern float DAT_1437c98b0;
extern float DAT_145ad8364;

// Derives one global setting from another at startup.
void FUN_142aba640()
{
    DAT_145ad8364 = 1.0f / DAT_1437c98b0;
}
}   // namespace f4m_142aba640

// @f4 0x142aba660
namespace f4m_142aba660 {
extern float DAT_145ad834c;
extern float DAT_145ad8350;

void FUN_142aba660()
{
    DAT_145ad8350 = DAT_145ad834c;
}
}   // namespace f4m_142aba660

// @f4 0x142aba680
namespace f4m_142aba680 {
extern float DAT_145ad834c;
extern float DAT_145ad8360;

void FUN_142aba680()
{
    DAT_145ad8360 = DAT_145ad834c;
}
}   // namespace f4m_142aba680

// @f4 0x142aba6a0
namespace f4m_142aba6a0 {
extern float DAT_145ad8340;
extern float DAT_145ad8344;

void FUN_142aba6a0()
{
    DAT_145ad8344 = DAT_145ad8340;
}
}   // namespace f4m_142aba6a0

// @f4 0x142aba6c0
namespace f4m_142aba6c0 {
extern float DAT_145ad8340;
extern float DAT_145ad8348;

void FUN_142aba6c0()
{
    DAT_145ad8348 = DAT_145ad8340;
}
}   // namespace f4m_142aba6c0

// @f4 0x142aba6e0
namespace f4m_142aba6e0 {
extern float DAT_145ad8364;
extern float DAT_145ad8380;
extern float DAT_145ad8384;
extern float DAT_145ad8388;

void FUN_142aba6e0()
{
	DAT_145ad8380 = DAT_145ad8364;
	DAT_145ad8384 = DAT_145ad8364;
	DAT_145ad8388 = DAT_145ad8364;
}
}   // namespace f4m_142aba6e0

// @f4 0x142aba710
namespace f4m_142aba710 {
extern float DAT_1437c98b0;
extern float DAT_145ad8370;
extern float DAT_145ad8374;
extern float DAT_145ad8378;

void FUN_142aba710()
{
	DAT_145ad8370 = DAT_1437c98b0;
	DAT_145ad8374 = DAT_1437c98b0;
	DAT_145ad8378 = DAT_1437c98b0;
}
}   // namespace f4m_142aba710

// @f4 0x142aba740
namespace f4m_142aba740 {
extern unsigned char DAT_1438cd038[];
void FUN_142beac10();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142aba740() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beac10);
}
}   // namespace f4m_142aba740

// @f4 0x142aba770
namespace f4m_142aba770 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aba770()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aba770

// @f4 0x142aba780
namespace f4m_142aba780 {
void FUN_142936bcc(void (*)());
void FUN_142beac70();

void FUN_142aba780()
{
    FUN_142936bcc(FUN_142beac70);
}
}   // namespace f4m_142aba780

// @f4 0x142aba790
namespace f4m_142aba790 {
void FUN_142936bcc(void (*)());
void FUN_142beac80();

void FUN_142aba790()
{
    FUN_142936bcc(FUN_142beac80);
}
}   // namespace f4m_142aba790

// @f4 0x142aba7a0
namespace f4m_142aba7a0 {
void FUN_142936bcc(void (*)());
void FUN_142beac90();

void FUN_142aba7a0()
{
    FUN_142936bcc(FUN_142beac90);
}
}   // namespace f4m_142aba7a0

// @f4 0x142aba7b0
namespace f4m_142aba7b0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad85a0;

extern "C" uint32_t FUN_142aba7b0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad85a0 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142aba7b0

// @f4 0x142aba7d0
namespace f4m_142aba7d0 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad85a4;

extern "C" uint32_t FUN_142aba7d0()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad85a4 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142aba7d0

// @f4 0x142aba7f0
namespace f4m_142aba7f0 {
extern char DAT_142d63fa0;

struct KeyObject {
    void* vtable;
};

extern KeyObject DAT_145ad8560;
extern char DAT_142d0ce28;
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141001360(KeyObject* object, const char* name);
void* FUN_14088d9d0();
void FUN_141001b70(void* manager, KeyObject* key);
void FUN_142beaca0();
int FUN_142936bcc(void (*callback)());

// Registers one static key object and returns the registrar's result.
int FUN_142aba7f0() {
    FUN_141001360(&DAT_145ad8560, &DAT_142d63fa0);
    DAT_145ad8560.vtable = &DAT_142d0ce28;
    int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    void* manager = FUN_14088d9d0();
    FUN_141001b70(manager, &DAT_145ad8560);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142beaca0);
}
}   // namespace f4m_142aba7f0

// @f4 0x142aba870
namespace f4m_142aba870 {
extern float DAT_145ad8548;
extern float DAT_145ad8554;

// Derives one global setting from another at startup.
void FUN_142aba870()
{
    DAT_145ad8554 = DAT_145ad8548 * 15.0f;
}
}   // namespace f4m_142aba870

// @f4 0x142aba890
namespace f4m_142aba890 {
extern float DAT_1437c9990;
extern float DAT_145ad8548;

void FUN_142aba890()
{
    DAT_145ad8548 = DAT_1437c9990;
}
}   // namespace f4m_142aba890

// @f4 0x142aba8b0
namespace f4m_142aba8b0 {
extern float DAT_145ad8548;
extern float DAT_145ad8570;

// Derives one global setting from another at startup.
void FUN_142aba8b0()
{
    DAT_145ad8570 = DAT_145ad8548 * 45.0f;
}
}   // namespace f4m_142aba8b0

// @f4 0x142aba8d0
namespace f4m_142aba8d0 {
extern unsigned char DAT_145ad8540[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142aba8d0()
{
	FUN_1414a5bf0(DAT_145ad8540, 0);
}
}   // namespace f4m_142aba8d0

// @f4 0x142aba8e0
namespace f4m_142aba8e0 {
extern float DAT_1437c99c4;
extern float DAT_145ad855c;

// Derives one global setting from another at startup.
void FUN_142aba8e0()
{
    DAT_145ad855c = 1.0f / DAT_1437c99c4;
}
}   // namespace f4m_142aba8e0

// @f4 0x142aba900
namespace f4m_142aba900 {
extern float DAT_145ad8554;
extern float DAT_145ad8558;

void FUN_142aba900()
{
    DAT_145ad8558 = DAT_145ad8554;
}
}   // namespace f4m_142aba900

// @f4 0x142aba920
namespace f4m_142aba920 {
extern float DAT_145ad8548;
extern float DAT_145ad854c;

void FUN_142aba920()
{
    DAT_145ad854c = DAT_145ad8548;
}
}   // namespace f4m_142aba920

// @f4 0x142aba940
namespace f4m_142aba940 {
extern float DAT_145ad8548;
extern float DAT_145ad8550;

void FUN_142aba940()
{
    DAT_145ad8550 = DAT_145ad8548;
}
}   // namespace f4m_142aba940

// @f4 0x142aba960
namespace f4m_142aba960 {
extern float DAT_145ad855c;
extern float DAT_145ad8590;
extern float DAT_145ad8594;
extern float DAT_145ad8598;

void FUN_142aba960()
{
	DAT_145ad8590 = DAT_145ad855c;
	DAT_145ad8594 = DAT_145ad855c;
	DAT_145ad8598 = DAT_145ad855c;
}
}   // namespace f4m_142aba960

// @f4 0x142aba990
namespace f4m_142aba990 {
extern float DAT_1437c99c4;
extern float DAT_145ad8580;
extern float DAT_145ad8584;
extern float DAT_145ad8588;

void FUN_142aba990()
{
	DAT_145ad8580 = DAT_1437c99c4;
	DAT_145ad8584 = DAT_1437c99c4;
	DAT_145ad8588 = DAT_1437c99c4;
}
}   // namespace f4m_142aba990

// @f4 0x142aba9c0
namespace f4m_142aba9c0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142beacb0();
void FUN_142936bcc(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry DAT_1438cd038[];

void FUN_142aba9c0()
{
    int count = 0x1fffff;
    Entry* entry = DAT_1438cd038;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    FUN_142936bcc(FUN_142beacb0);
}
}   // namespace f4m_142aba9c0

// @f4 0x142aba9f0
namespace f4m_142aba9f0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142aba9f0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142aba9f0

// @f4 0x142abaa00
namespace f4m_142abaa00 {
void FUN_142936bcc(void (*)());
void FUN_142bead10();

void FUN_142abaa00()
{
    FUN_142936bcc(FUN_142bead10);
}
}   // namespace f4m_142abaa00

// @f4 0x142abaa10
namespace f4m_142abaa10 {
void FUN_142936bcc(void (*)());
void FUN_142bead20();

void FUN_142abaa10()
{
    FUN_142936bcc(FUN_142bead20);
}
}   // namespace f4m_142abaa10

// @f4 0x142abaa20
namespace f4m_142abaa20 {
void FUN_142936bcc(void (*)());
void FUN_142bead30();

void FUN_142abaa20()
{
    FUN_142936bcc(FUN_142bead30);
}
}   // namespace f4m_142abaa20

// @f4 0x142abaa30
namespace f4m_142abaa30 {
extern float DAT_145ad85b0;
extern float DAT_145ad85bc;

// Derives one global setting from another at startup.
void FUN_142abaa30()
{
    DAT_145ad85bc = DAT_145ad85b0 * 15.0f;
}
}   // namespace f4m_142abaa30

// @f4 0x142abaa50
namespace f4m_142abaa50 {
extern float DAT_145ad85b0;
extern float DAT_145ad85d4;

// Derives one global setting from another at startup.
void FUN_142abaa50()
{
    DAT_145ad85d4 = DAT_145ad85b0 * 180.0f;
}
}   // namespace f4m_142abaa50

// @f4 0x142abaa70
namespace f4m_142abaa70 {
extern float DAT_1437c99cc;
extern float DAT_145ad85b0;

void FUN_142abaa70()
{
    DAT_145ad85b0 = DAT_1437c99cc;
}
}   // namespace f4m_142abaa70

// @f4 0x142abaa90
namespace f4m_142abaa90 {
extern float DAT_145ad85b0;
extern float DAT_145ad85c4;

// Derives one global setting from another at startup.
void FUN_142abaa90()
{
    DAT_145ad85c4 = DAT_145ad85b0 * 360.0f;
}
}   // namespace f4m_142abaa90

// @f4 0x142abaab0
namespace f4m_142abaab0 {
extern float DAT_145ad85b0;
extern float DAT_145ad85f0;

// Derives one global setting from another at startup.
void FUN_142abaab0()
{
    DAT_145ad85f0 = DAT_145ad85b0 * 60.0f;
}
}   // namespace f4m_142abaab0

// @f4 0x142abaad0
namespace f4m_142abaad0 {
extern unsigned char DAT_145ad85c8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abaad0()
{
	FUN_1414a5bf0(DAT_145ad85c8, 0);
}
}   // namespace f4m_142abaad0

// @f4 0x142abaae0
namespace f4m_142abaae0 {
struct StaticSlot {
    void* vtable;
};

int FUN_14109ea90();
void FUN_1410995c0(StaticSlot* slot, int value);
void FUN_141099500(StaticSlot* slot, int value);
void FUN_141098f80(StaticSlot* slot);
int FUN_142936bcc(void (*callback)());
void FUN_142bead40();

extern StaticSlot DAT_145ad85f8;
extern StaticSlot DAT_145ad8600;
extern StaticSlot DAT_145ad8608;
extern StaticSlot DAT_145ad8610;
extern StaticSlot DAT_145ad8618;
extern StaticSlot DAT_145ad8620;
extern char DAT_142d64700;
extern char DAT_142d64720;
extern char DAT_142d64738;
extern char DAT_142d64758;
extern char DAT_142d64778;
extern char DAT_142d64798;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void FUN_142abaae0() {
    FUN_1410995c0(&DAT_145ad85f8, FUN_14109ea90());
    FUN_141099500(&DAT_145ad8600, FUN_14109ea90());
    FUN_141098f80(&DAT_145ad8608);
    DAT_145ad85f8.vtable = &DAT_142d64700;
    DAT_145ad8600.vtable = &DAT_142d64720;
    DAT_145ad8608.vtable = &DAT_142d64738;
    DAT_145ad8610.vtable = &DAT_142d64758;
    DAT_145ad8618.vtable = &DAT_142d64778;
    DAT_145ad8620.vtable = &DAT_142d64798;
    FUN_142936bcc(FUN_142bead40);
}
}   // namespace f4m_142abaae0

// @f4 0x142ababe0
namespace f4m_142ababe0 {
extern float DAT_1437c9a08;
extern float DAT_145ad85d0;

// Derives one global setting from another at startup.
void FUN_142ababe0()
{
    DAT_145ad85d0 = 1.0f / DAT_1437c9a08;
}
}   // namespace f4m_142ababe0

// @f4 0x142abac00
namespace f4m_142abac00 {
extern float DAT_145ad85bc;
extern float DAT_145ad85c0;

void FUN_142abac00()
{
    DAT_145ad85c0 = DAT_145ad85bc;
}
}   // namespace f4m_142abac00

// @f4 0x142abac20
namespace f4m_142abac20 {
extern float DAT_145ad85b0;
extern float DAT_145ad85b4;

void FUN_142abac20()
{
    DAT_145ad85b4 = DAT_145ad85b0;
}
}   // namespace f4m_142abac20

// @f4 0x142abac40
namespace f4m_142abac40 {
extern float DAT_145ad85b0;
extern float DAT_145ad85b8;

void FUN_142abac40()
{
    DAT_145ad85b8 = DAT_145ad85b0;
}
}   // namespace f4m_142abac40

// @f4 0x142abac60
namespace f4m_142abac60 {
struct GlobalObject;
extern GlobalObject DAT_145ad85d8;
void FUN_141098c20(GlobalObject* object);
void FUN_142beadc0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abac60()
{
    FUN_141098c20(&DAT_145ad85d8);
    return FUN_142936bcc(FUN_142beadc0);
}
}   // namespace f4m_142abac60

// @f4 0x142abac80
namespace f4m_142abac80 {
struct GlobalObject;
extern GlobalObject DAT_145ad85e0;
void FUN_141098d10(GlobalObject* object);
void FUN_142beadd0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abac80()
{
    FUN_141098d10(&DAT_145ad85e0);
    return FUN_142936bcc(FUN_142beadd0);
}
}   // namespace f4m_142abac80

// @f4 0x142abaca0
namespace f4m_142abaca0 {
struct GlobalObject;
extern GlobalObject DAT_145ad85e8;
void FUN_141098e00(GlobalObject* object);
void FUN_142beade0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abaca0()
{
    FUN_141098e00(&DAT_145ad85e8);
    return FUN_142936bcc(FUN_142beade0);
}
}   // namespace f4m_142abaca0

// @f4 0x142abacc0
namespace f4m_142abacc0 {
extern float DAT_145ad85d0;
extern float DAT_145ad8640;
extern float DAT_145ad8644;
extern float DAT_145ad8648;

void FUN_142abacc0()
{
	DAT_145ad8640 = DAT_145ad85d0;
	DAT_145ad8644 = DAT_145ad85d0;
	DAT_145ad8648 = DAT_145ad85d0;
}
}   // namespace f4m_142abacc0

// @f4 0x142abacf0
namespace f4m_142abacf0 {
extern float DAT_1437c9a08;
extern float DAT_145ad8630;
extern float DAT_145ad8634;
extern float DAT_145ad8638;

void FUN_142abacf0()
{
	DAT_145ad8630 = DAT_1437c9a08;
	DAT_145ad8634 = DAT_1437c9a08;
	DAT_145ad8638 = DAT_1437c9a08;
}
}   // namespace f4m_142abacf0

// @f4 0x142abad20
namespace f4m_142abad20 {
extern unsigned char DAT_1438cd038[];
void FUN_142beadf0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142abad20() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142beadf0);
}
}   // namespace f4m_142abad20

// @f4 0x142abad50
namespace f4m_142abad50 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142abad50()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142abad50

// @f4 0x142abad60
namespace f4m_142abad60 {
void FUN_142936bcc(void (*)());
void FUN_142beae50();

void FUN_142abad60()
{
    FUN_142936bcc(FUN_142beae50);
}
}   // namespace f4m_142abad60

// @f4 0x142abad70
namespace f4m_142abad70 {
void FUN_142936bcc(void (*)());
void FUN_142beae60();

void FUN_142abad70()
{
    FUN_142936bcc(FUN_142beae60);
}
}   // namespace f4m_142abad70

// @f4 0x142abad80
namespace f4m_142abad80 {
void FUN_142936bcc(void (*)());
void FUN_142beae70();

void FUN_142abad80()
{
    FUN_142936bcc(FUN_142beae70);
}
}   // namespace f4m_142abad80

// @f4 0x142abad90
namespace f4m_142abad90 {
extern "C" uint32_t DAT_145a594e0;
extern "C" uint32_t DAT_145ad85a4;

extern "C" uint32_t FUN_142abad90()
{
    uint32_t value = DAT_145a594e0;
    DAT_145ad85a4 = value;
    value++;
    DAT_145a594e0 = value;

    return value;
}
}   // namespace f4m_142abad90

// @f4 0x142abadb0
namespace f4m_142abadb0 {
extern float DAT_145ad86a8;
extern float DAT_145ad86b4;

// Derives one global setting from another at startup.
void FUN_142abadb0()
{
    DAT_145ad86b4 = DAT_145ad86a8 * 15.0f;
}
}   // namespace f4m_142abadb0

// @f4 0x142abadd0
namespace f4m_142abadd0 {
extern float DAT_1437cbf58;
extern float DAT_145ad86a8;

void FUN_142abadd0()
{
    DAT_145ad86a8 = DAT_1437cbf58;
}
}   // namespace f4m_142abadd0

// @f4 0x142abadf0
namespace f4m_142abadf0 {
extern float DAT_145ad86a8;
extern float DAT_145ad86e0;

// Derives one global setting from another at startup.
void FUN_142abadf0()
{
    DAT_145ad86e0 = DAT_145ad86a8 * 45.0f;
}
}   // namespace f4m_142abadf0

// @f4 0x142abae10
namespace f4m_142abae10 {
extern float DAT_145ad86a8;
extern float DAT_145ad86e4;

// Derives one global setting from another at startup.
void FUN_142abae10()
{
    DAT_145ad86e4 = DAT_145ad86a8 * 90.0f;
}
}   // namespace f4m_142abae10

// @f4 0x142abae30
namespace f4m_142abae30 {
extern unsigned char DAT_145ad86a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142abae30()
{
	FUN_1414a5bf0(DAT_145ad86a0, 0);
}
}   // namespace f4m_142abae30

// @f4 0x142abaea0
namespace f4m_142abaea0 {
extern float DAT_1437cbf8c;
extern float DAT_145ad86bc;

// Derives one global setting from another at startup.
void FUN_142abaea0()
{
    DAT_145ad86bc = 1.0f / DAT_1437cbf8c;
}
}   // namespace f4m_142abaea0

// @f4 0x142abaec0
namespace f4m_142abaec0 {
extern float DAT_145ad86b4;
extern float DAT_145ad86b8;

void FUN_142abaec0()
{
    DAT_145ad86b8 = DAT_145ad86b4;
}
}   // namespace f4m_142abaec0

// @f4 0x142abaee0
namespace f4m_142abaee0 {
extern float DAT_145ad86a8;
extern float DAT_145ad86ac;

void FUN_142abaee0()
{
    DAT_145ad86ac = DAT_145ad86a8;
}
}   // namespace f4m_142abaee0

// @f4 0x142abaf00
namespace f4m_142abaf00 {
extern float DAT_145ad86a8;
extern float DAT_145ad86b0;

void FUN_142abaf00()
{
    DAT_145ad86b0 = DAT_145ad86a8;
}
}   // namespace f4m_142abaf00

// @f4 0x142abaf20
namespace f4m_142abaf20 {
struct GlobalObject;
extern GlobalObject DAT_145ad86d0;
void FUN_1410a4960(GlobalObject* object);
void FUN_142beaec0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abaf20()
{
    FUN_1410a4960(&DAT_145ad86d0);
    return FUN_142936bcc(FUN_142beaec0);
}
}   // namespace f4m_142abaf20

// @f4 0x142abaf40
namespace f4m_142abaf40 {
struct GlobalObject;
extern GlobalObject DAT_145ad86c8;
void FUN_1410a4a50(GlobalObject* object);
void FUN_142beaed0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abaf40()
{
    FUN_1410a4a50(&DAT_145ad86c8);
    return FUN_142936bcc(FUN_142beaed0);
}
}   // namespace f4m_142abaf40

// @f4 0x142abaf60
namespace f4m_142abaf60 {
struct GlobalObject;
extern GlobalObject DAT_145ad86d8;
void FUN_1410a4b40(GlobalObject* object);
void FUN_142beaee0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abaf60()
{
    FUN_1410a4b40(&DAT_145ad86d8);
    return FUN_142936bcc(FUN_142beaee0);
}
}   // namespace f4m_142abaf60

// @f4 0x142abaf80
namespace f4m_142abaf80 {
struct GlobalObject;
extern GlobalObject DAT_145ad86c0;
void FUN_1410a4c30(GlobalObject* object);
void FUN_142beaef0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142abaf80()
{
    FUN_1410a4c30(&DAT_145ad86c0);
    return FUN_142936bcc(FUN_142beaef0);
}
}   // namespace f4m_142abaf80

// @f4 0x142abafa0
namespace f4m_142abafa0 {
extern float DAT_145ad86bc;
extern float DAT_145ad8700;
extern float DAT_145ad8704;
extern float DAT_145ad8708;

void FUN_142abafa0()
{
	DAT_145ad8700 = DAT_145ad86bc;
	DAT_145ad8704 = DAT_145ad86bc;
	DAT_145ad8708 = DAT_145ad86bc;
}
}   // namespace f4m_142abafa0

// @f4 0x142abafd0
namespace f4m_142abafd0 {
extern float DAT_1437cbf8c;
extern float DAT_145ad86f0;
extern float DAT_145ad86f4;
extern float DAT_145ad86f8;

void FUN_142abafd0()
{
	DAT_145ad86f0 = DAT_1437cbf8c;
	DAT_145ad86f4 = DAT_1437cbf8c;
	DAT_145ad86f8 = DAT_1437cbf8c;
}
}   // namespace f4m_142abafd0

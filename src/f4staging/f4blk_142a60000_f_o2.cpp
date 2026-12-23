// src/f4staging/f4blk_142a60000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a6f590
namespace f4m_142a6f590 {
extern float DAT_145a59170;
extern float DAT_145a5918c;

void FUN_142a6f590()
{
    DAT_145a5918c = DAT_145a59170;
}
}   // namespace f4m_142a6f590

// @f4 0x142a6f5b0
namespace f4m_142a6f5b0 {
extern float DAT_145a59170;
extern float DAT_145a59178;

void FUN_142a6f5b0()
{
    DAT_145a59178 = DAT_145a59170;
}
}   // namespace f4m_142a6f5b0

// @f4 0x142a6f5d0
namespace f4m_142a6f5d0 {
extern float DAT_145a59174;
extern float DAT_145a5917c;

void FUN_142a6f5d0()
{
    DAT_145a5917c = DAT_145a59174;
}
}   // namespace f4m_142a6f5d0

// @f4 0x142a6f5f0
namespace f4m_142a6f5f0 {
extern float DAT_145a59174;
extern float DAT_145a59188;

void FUN_142a6f5f0()
{
    DAT_145a59188 = DAT_145a59174;
}
}   // namespace f4m_142a6f5f0

// @f4 0x142a6f610
namespace f4m_142a6f610 {
void FUN_142bc4030();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6f610()
{
    FUN_142936bcc(FUN_142bc4030);
}
}   // namespace f4m_142a6f610

// @f4 0x142a6f620
namespace f4m_142a6f620 {
extern float DAT_145a59190;
extern float DAT_145a591b0;
extern float DAT_145a591b4;
extern float DAT_145a591b8;

// Fills three global settings from one at startup.
void FUN_142a6f620()
{
    DAT_145a591b0 = DAT_145a59190;
    DAT_145a591b4 = DAT_145a59190;
    DAT_145a591b8 = DAT_145a59190;
}
}   // namespace f4m_142a6f620

// @f4 0x142a6f650
namespace f4m_142a6f650 {
extern float DAT_14374d19c;
extern float DAT_145a591a0;
extern float DAT_145a591a4;
extern float DAT_145a591a8;

// Fills three global settings from one at startup.
void FUN_142a6f650()
{
    DAT_145a591a0 = DAT_14374d19c;
    DAT_145a591a4 = DAT_14374d19c;
    DAT_145a591a8 = DAT_14374d19c;
}
}   // namespace f4m_142a6f650

// @f4 0x142a6f680
namespace f4m_142a6f680 {
extern float DAT_145a59240;
extern float DAT_145a5924c;

// Derives one global setting from another at startup.
void FUN_142a6f680()
{
    DAT_145a5924c = DAT_145a59240 * 15.0f;
}
}   // namespace f4m_142a6f680

// @f4 0x142a6f6a0
namespace f4m_142a6f6a0 {
extern float DAT_14374d3f8;
extern float DAT_145a59240;

void FUN_142a6f6a0()
{
    DAT_145a59240 = DAT_14374d3f8;
}
}   // namespace f4m_142a6f6a0

// @f4 0x142a6f6c0
namespace f4m_142a6f6c0 {
extern float DAT_145a5924c;
extern float DAT_145a59250;

void FUN_142a6f6c0()
{
    DAT_145a59250 = DAT_145a5924c;
}
}   // namespace f4m_142a6f6c0

// @f4 0x142a6f6e0
namespace f4m_142a6f6e0 {
extern float DAT_145a59240;
extern float DAT_145a59244;

void FUN_142a6f6e0()
{
    DAT_145a59244 = DAT_145a59240;
}
}   // namespace f4m_142a6f6e0

// @f4 0x142a6f700
namespace f4m_142a6f700 {
extern float DAT_145a59240;
extern float DAT_145a59248;

void FUN_142a6f700()
{
    DAT_145a59248 = DAT_145a59240;
}
}   // namespace f4m_142a6f700

// @f4 0x142a6f720
namespace f4m_142a6f720 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc4090();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6f720() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc4090);
}
}   // namespace f4m_142a6f720

// @f4 0x142a6f750
namespace f4m_142a6f750 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a6f750()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6f750

// @f4 0x142a6f760
namespace f4m_142a6f760 {
void FUN_142bc40f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6f760()
{
    FUN_142936bcc(FUN_142bc40f0);
}
}   // namespace f4m_142a6f760

// @f4 0x142a6f770
namespace f4m_142a6f770 {
void FUN_142bc4100();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6f770()
{
    FUN_142936bcc(FUN_142bc4100);
}
}   // namespace f4m_142a6f770

// @f4 0x142a6f780
namespace f4m_142a6f780 {
void FUN_142bc4110();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6f780()
{
    FUN_142936bcc(FUN_142bc4110);
}
}   // namespace f4m_142a6f780

// @f4 0x142a6f790
namespace f4m_142a6f790 {
void FUN_142bc4120();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6f790()
{
    FUN_142936bcc(FUN_142bc4120);
}
}   // namespace f4m_142a6f790

// @f4 0x142a6f7a0
namespace f4m_142a6f7a0 {
extern float DAT_145a59268;
extern float DAT_145a59274;

// Derives one global setting from another at startup.
void FUN_142a6f7a0()
{
    DAT_145a59274 = DAT_145a59268 * 15.0f;
}
}   // namespace f4m_142a6f7a0

// @f4 0x142a6f7c0
namespace f4m_142a6f7c0 {
extern float DAT_14374d434;
extern float DAT_145a59268;

void FUN_142a6f7c0()
{
    DAT_145a59268 = DAT_14374d434;
}
}   // namespace f4m_142a6f7c0

// @f4 0x142a6f7e0
namespace f4m_142a6f7e0 {
extern unsigned char DAT_145a59260[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6f7e0()
{
	FUN_1414a5bf0(DAT_145a59260, 0);
}
}   // namespace f4m_142a6f7e0

// @f4 0x142a6f7f0
namespace f4m_142a6f7f0 {
extern float DAT_14374d468;
extern float DAT_145a5927c;

// Derives one global setting from another at startup.
void FUN_142a6f7f0()
{
    DAT_145a5927c = 1.0f / DAT_14374d468;
}
}   // namespace f4m_142a6f7f0

// @f4 0x142a6f810
namespace f4m_142a6f810 {
extern float DAT_145a59274;
extern float DAT_145a59278;

void FUN_142a6f810()
{
    DAT_145a59278 = DAT_145a59274;
}
}   // namespace f4m_142a6f810

// @f4 0x142a6f830
namespace f4m_142a6f830 {
extern float DAT_145a59274;
extern float DAT_145a59280;

void FUN_142a6f830()
{
    DAT_145a59280 = DAT_145a59274;
}
}   // namespace f4m_142a6f830

// @f4 0x142a6f850
namespace f4m_142a6f850 {
extern float DAT_145a59268;
extern float DAT_145a5926c;

void FUN_142a6f850()
{
    DAT_145a5926c = DAT_145a59268;
}
}   // namespace f4m_142a6f850

// @f4 0x142a6f870
namespace f4m_142a6f870 {
extern float DAT_145a59268;
extern float DAT_145a59270;

void FUN_142a6f870()
{
    const float currentValue = DAT_145a59268;
    DAT_145a59270 = currentValue;
}
}   // namespace f4m_142a6f870

// @f4 0x142a6fb30
namespace f4m_142a6fb30 {
extern float DAT_145a5927c;
extern float DAT_145a592a0;
extern float DAT_145a592a4;
extern float DAT_145a592a8;

// Fills three global settings from one at startup.
void FUN_142a6fb30()
{
    DAT_145a592a0 = DAT_145a5927c;
    DAT_145a592a4 = DAT_145a5927c;
    DAT_145a592a8 = DAT_145a5927c;
}
}   // namespace f4m_142a6fb30

// @f4 0x142a6fb60
namespace f4m_142a6fb60 {
extern float DAT_14374d468;
extern float DAT_145a59290;
extern float DAT_145a59294;
extern float DAT_145a59298;

// Fills three global settings from one at startup.
void FUN_142a6fb60()
{
    DAT_145a59290 = DAT_14374d468;
    DAT_145a59294 = DAT_14374d468;
    DAT_145a59298 = DAT_14374d468;
}
}   // namespace f4m_142a6fb60

// @f4 0x142a6fb90
namespace f4m_142a6fb90 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc42b0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6fb90() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc42b0);
}
}   // namespace f4m_142a6fb90

// @f4 0x142a6fbc0
namespace f4m_142a6fbc0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a6fbc0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6fbc0

// @f4 0x142a6fbd0
namespace f4m_142a6fbd0 {
extern unsigned char DAT_145a592f0[];
void FUN_141b1a0f0(void* apData, int aiValue);

void FUN_142a6fbd0()
{
	FUN_141b1a0f0(DAT_145a592f0, 0);
}
}   // namespace f4m_142a6fbd0

// @f4 0x142a6fbe0
namespace f4m_142a6fbe0 {
void FUN_142bc4310();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6fbe0()
{
    FUN_142936bcc(FUN_142bc4310);
}
}   // namespace f4m_142a6fbe0

// @f4 0x142a6fbf0
namespace f4m_142a6fbf0 {
void FUN_142bc4320();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6fbf0()
{
    FUN_142936bcc(FUN_142bc4320);
}
}   // namespace f4m_142a6fbf0

// @f4 0x142a6fc00
namespace f4m_142a6fc00 {
void FUN_142bc4330();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6fc00()
{
    FUN_142936bcc(FUN_142bc4330);
}
}   // namespace f4m_142a6fc00

// @f4 0x142a6fc10
namespace f4m_142a6fc10 {
void FUN_142bc4340();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6fc10()
{
    FUN_142936bcc(FUN_142bc4340);
}
}   // namespace f4m_142a6fc10

// @f4 0x142a6fc20
namespace f4m_142a6fc20 {
void FUN_142bc4350();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6fc20()
{
    FUN_142936bcc(FUN_142bc4350);
}
}   // namespace f4m_142a6fc20

// @f4 0x142a6fc30
namespace f4m_142a6fc30 {
void FUN_142bc4360();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6fc30()
{
    FUN_142936bcc(FUN_142bc4360);
}
}   // namespace f4m_142a6fc30

// @f4 0x142a6fc40
namespace f4m_142a6fc40 {
void FUN_142bc4370();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6fc40()
{
    FUN_142936bcc(FUN_142bc4370);
}
}   // namespace f4m_142a6fc40

// @f4 0x142a6fc50
namespace f4m_142a6fc50 {
void FUN_142bc4380();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142a6fc50()
{
    FUN_142936bcc(FUN_142bc4380);
}
}   // namespace f4m_142a6fc50

// @f4 0x142a6fc60
namespace f4m_142a6fc60 {
extern char DAT_142bc4390;
void FUN_142936bcc(void *object);

void FUN_142a6fc60() { FUN_142936bcc(&DAT_142bc4390); }
}   // namespace f4m_142a6fc60

// @f4 0x142a6fc70
namespace f4m_142a6fc70 {
extern float DAT_145a592d0;
extern float DAT_145a592dc;

// Derives one global setting from another at startup.
void FUN_142a6fc70()
{
    DAT_145a592dc = DAT_145a592d0 * 15.0f;
}
}   // namespace f4m_142a6fc70

// @f4 0x142a6fc90
namespace f4m_142a6fc90 {
extern float DAT_14374d888;
extern float DAT_145a592d0;

void FUN_142a6fc90()
{
    DAT_145a592d0 = DAT_14374d888;
}
}   // namespace f4m_142a6fc90

// @f4 0x142a6fcb0
namespace f4m_142a6fcb0 {
extern char DAT_145a592c8;
void FUN_1414a5bf0(void *object, int value);

void FUN_142a6fcb0() { FUN_1414a5bf0(&DAT_145a592c8, 0); }
}   // namespace f4m_142a6fcb0

// @f4 0x142a6fcc0
namespace f4m_142a6fcc0 {
extern float DAT_14374d8bc;
extern float DAT_145a592e4;

// Derives one global setting from another at startup.
void FUN_142a6fcc0()
{
    DAT_145a592e4 = 1.0f / DAT_14374d8bc;
}
}   // namespace f4m_142a6fcc0

// @f4 0x142a6fce0
namespace f4m_142a6fce0 {
extern float DAT_145a592dc;
extern float DAT_145a592e0;

void FUN_142a6fce0()
{
    DAT_145a592e0 = DAT_145a592dc;
}
}   // namespace f4m_142a6fce0

// @f4 0x142a6fec0
namespace f4m_142a6fec0 {
extern float DAT_145a592d0;
extern float DAT_145a592d4;

void FUN_142a6fec0()
{
    DAT_145a592d4 = DAT_145a592d0;
}
}   // namespace f4m_142a6fec0

// @f4 0x142a6fee0
namespace f4m_142a6fee0 {
extern float DAT_145a592d0;
extern float DAT_145a592d8;

void FUN_142a6fee0()
{
    DAT_145a592d8 = DAT_145a592d0;
}
}   // namespace f4m_142a6fee0

// src/f4staging/f4blk_142a60000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142a6b000
namespace f4m_142a6b000 {
extern float DAT_145a57f48;
extern float DAT_145a57f54;

// Derives one global setting from another at startup.
void FUN_142a6b000()
{
    DAT_145a57f54 = DAT_145a57f48 * 15.0f;
}
}   // namespace f4m_142a6b000

// @f4 0x142a6b020
namespace f4m_142a6b020 {
extern float DAT_14374abc0;
extern float DAT_145a57f48;

void FUN_142a6b020()
{
    DAT_145a57f48 = DAT_14374abc0;
}
}   // namespace f4m_142a6b020

// @f4 0x142a6b040
namespace f4m_142a6b040 {
extern unsigned char DAT_145a57f40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6b040()
{
	FUN_1414a5bf0(DAT_145a57f40, 0);
}
}   // namespace f4m_142a6b040

// @f4 0x142a6b0b0
namespace f4m_142a6b0b0 {
extern float DAT_14374ac24;
extern float DAT_145a57f5c;

// Derives one global setting from another at startup.
void FUN_142a6b0b0()
{
    DAT_145a57f5c = 1.0f / DAT_14374ac24;
}
}   // namespace f4m_142a6b0b0

// @f4 0x142a6b0d0
namespace f4m_142a6b0d0 {
extern float DAT_145a57f54;
extern float DAT_145a57f58;

void FUN_142a6b0d0()
{
    DAT_145a57f58 = DAT_145a57f54;
}
}   // namespace f4m_142a6b0d0

// @f4 0x142a6b0f0
namespace f4m_142a6b0f0 {
extern float DAT_145a57f48;
extern float DAT_145a57f4c;

void FUN_142a6b0f0()
{
    DAT_145a57f4c = DAT_145a57f48;
}
}   // namespace f4m_142a6b0f0

// @f4 0x142a6b110
namespace f4m_142a6b110 {
extern float DAT_145a57f48;
extern float DAT_145a57f50;

void FUN_142a6b110()
{
    DAT_145a57f50 = DAT_145a57f48;
}
}   // namespace f4m_142a6b110

// @f4 0x142a6b190
namespace f4m_142a6b190 {
extern float DAT_145a57f5c;
extern float DAT_145a57f70;
extern float DAT_145a57f74;
extern float DAT_145a57f78;

// Fills three global settings from one at startup.
void FUN_142a6b190()
{
    DAT_145a57f70 = DAT_145a57f5c;
    DAT_145a57f74 = DAT_145a57f5c;
    DAT_145a57f78 = DAT_145a57f5c;
}
}   // namespace f4m_142a6b190

// @f4 0x142a6b1c0
namespace f4m_142a6b1c0 {
extern float DAT_14374ac24;
extern float DAT_145a57f60;
extern float DAT_145a57f64;
extern float DAT_145a57f68;

// Fills three global settings from one at startup.
void FUN_142a6b1c0()
{
    DAT_145a57f60 = DAT_14374ac24;
    DAT_145a57f64 = DAT_14374ac24;
    DAT_145a57f68 = DAT_14374ac24;
}
}   // namespace f4m_142a6b1c0

// @f4 0x142a6b1f0
namespace f4m_142a6b1f0 {
extern unsigned char DAT_14374ae80[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142bc2050();

void FUN_142a6b1f0()
{
    FUN_140151bd0(0x74, DAT_14374ae80);
    FUN_142936bcc(FUN_142bc2050);
}
}   // namespace f4m_142a6b1f0

// @f4 0x142a6b220
namespace f4m_142a6b220 {
extern void* DAT_14374aee0;
extern void* DAT_142d03f98[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142bc2080();
int FUN_142936bcc(void (*apFunc)());

void FUN_142a6b220()
{
	FUN_140151bd0(0x76, &DAT_14374aee0);
	DAT_14374aee0 = DAT_142d03f98;
	FUN_142936bcc(FUN_142bc2080);
}
}   // namespace f4m_142a6b220

// @f4 0x142a6b2d0
namespace f4m_142a6b2d0 {
extern float DAT_145a57f90;
extern float DAT_145a57f9c;

// Derives one global setting from another at startup.
void FUN_142a6b2d0()
{
    DAT_145a57f9c = DAT_145a57f90 * 15.0f;
}
}   // namespace f4m_142a6b2d0

// @f4 0x142a6b2f0
namespace f4m_142a6b2f0 {
extern float DAT_14374afd0;
extern float DAT_145a57f90;

void FUN_142a6b2f0()
{
    DAT_145a57f90 = DAT_14374afd0;
}
}   // namespace f4m_142a6b2f0

// @f4 0x142a6b310
namespace f4m_142a6b310 {
extern unsigned char DAT_145a57f88[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6b310()
{
	FUN_1414a5bf0(DAT_145a57f88, 0);
}
}   // namespace f4m_142a6b310

// @f4 0x142a6b320
namespace f4m_142a6b320 {
extern float DAT_14374b004;
extern float DAT_145a57fa4;

// Derives one global setting from another at startup.
void FUN_142a6b320()
{
    DAT_145a57fa4 = 1.0f / DAT_14374b004;
}
}   // namespace f4m_142a6b320

// @f4 0x142a6b340
namespace f4m_142a6b340 {
extern float DAT_145a57f9c;
extern float DAT_145a57fa0;

void FUN_142a6b340()
{
    DAT_145a57fa0 = DAT_145a57f9c;
}
}   // namespace f4m_142a6b340

// @f4 0x142a6b360
namespace f4m_142a6b360 {
extern float DAT_145a57f90;
extern float DAT_145a57f94;

void FUN_142a6b360()
{
    DAT_145a57f94 = DAT_145a57f90;
}
}   // namespace f4m_142a6b360

// @f4 0x142a6b380
namespace f4m_142a6b380 {
extern float DAT_145a57f90;
extern float DAT_145a57f98;

void FUN_142a6b380()
{
    DAT_145a57f98 = DAT_145a57f90;
}
}   // namespace f4m_142a6b380

// @f4 0x142a6b3a0
namespace f4m_142a6b3a0 {
extern float DAT_145a57fa4;
extern float DAT_145a57fc0;
extern float DAT_145a57fc4;
extern float DAT_145a57fc8;

// Fills three global settings from one at startup.
void FUN_142a6b3a0()
{
    DAT_145a57fc0 = DAT_145a57fa4;
    DAT_145a57fc4 = DAT_145a57fa4;
    DAT_145a57fc8 = DAT_145a57fa4;
}
}   // namespace f4m_142a6b3a0

// @f4 0x142a6b3d0
namespace f4m_142a6b3d0 {
extern float DAT_14374b004;
extern float DAT_145a57fb0;
extern float DAT_145a57fb4;
extern float DAT_145a57fb8;

// Fills three global settings from one at startup.
void FUN_142a6b3d0()
{
    DAT_145a57fb0 = DAT_14374b004;
    DAT_145a57fb4 = DAT_14374b004;
    DAT_145a57fb8 = DAT_14374b004;
}
}   // namespace f4m_142a6b3d0

// @f4 0x142a6b400
namespace f4m_142a6b400 {
extern unsigned char DAT_14374b008[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142bc2150();

void FUN_142a6b400()
{
    FUN_140151bd0(0x75, DAT_14374b008);
    FUN_142936bcc(FUN_142bc2150);
}
}   // namespace f4m_142a6b400

// @f4 0x142a6b4a0
namespace f4m_142a6b4a0 {
extern float DAT_145a57fd0;
extern float DAT_145a57fdc;

// Derives one global setting from another at startup.
void FUN_142a6b4a0()
{
    DAT_145a57fdc = DAT_145a57fd0 * 15.0f;
}
}   // namespace f4m_142a6b4a0

// @f4 0x142a6b4c0
namespace f4m_142a6b4c0 {
extern float DAT_14374b0a4;
extern float DAT_145a57fd0;

void FUN_142a6b4c0()
{
    DAT_145a57fd0 = DAT_14374b0a4;
}
}   // namespace f4m_142a6b4c0

// @f4 0x142a6b4e0
namespace f4m_142a6b4e0 {
extern unsigned char DAT_145a57fe8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6b4e0()
{
	FUN_1414a5bf0(DAT_145a57fe8, 0);
}
}   // namespace f4m_142a6b4e0

// @f4 0x142a6b4f0
namespace f4m_142a6b4f0 {
extern uint32_t DAT_145a57ffc;

void FUN_142a6b4f0()
{
    DAT_145a57ffc = 0;
}
}   // namespace f4m_142a6b4f0

// @f4 0x142a6b500
namespace f4m_142a6b500 {
extern uint32_t DAT_145a57ff4;

void FUN_142a6b500()
{
    DAT_145a57ff4 = 0;
}
}   // namespace f4m_142a6b500

// @f4 0x142a6b510
namespace f4m_142a6b510 {
extern float DAT_14374b0d8;
extern float DAT_145a57fe4;

// Derives one global setting from another at startup.
void FUN_142a6b510()
{
    DAT_145a57fe4 = 1.0f / DAT_14374b0d8;
}
}   // namespace f4m_142a6b510

// @f4 0x142a6b530
namespace f4m_142a6b530 {
extern float DAT_145a57fdc;
extern float DAT_145a57fe0;

void FUN_142a6b530()
{
    DAT_145a57fe0 = DAT_145a57fdc;
}
}   // namespace f4m_142a6b530

// @f4 0x142a6b550
namespace f4m_142a6b550 {
extern float DAT_145a57fd0;
extern float DAT_145a57fd4;

void FUN_142a6b550()
{
    DAT_145a57fd4 = DAT_145a57fd0;
}
}   // namespace f4m_142a6b550

// @f4 0x142a6b570
namespace f4m_142a6b570 {
extern float DAT_145a57fd0;
extern float DAT_145a57fd8;

void FUN_142a6b570()
{
    DAT_145a57fd8 = DAT_145a57fd0;
}
}   // namespace f4m_142a6b570

// @f4 0x142a6b600
namespace f4m_142a6b600 {
extern float DAT_145a57fe4;
extern float DAT_145a58010;
extern float DAT_145a58014;
extern float DAT_145a58018;

// Fills three global settings from one at startup.
void FUN_142a6b600()
{
    DAT_145a58010 = DAT_145a57fe4;
    DAT_145a58014 = DAT_145a57fe4;
    DAT_145a58018 = DAT_145a57fe4;
}
}   // namespace f4m_142a6b600

// @f4 0x142a6b630
namespace f4m_142a6b630 {
extern float DAT_14374b0d8;
extern float DAT_145a58000;
extern float DAT_145a58004;
extern float DAT_145a58008;

// Fills three global settings from one at startup.
void FUN_142a6b630()
{
    DAT_145a58000 = DAT_14374b0d8;
    DAT_145a58004 = DAT_14374b0d8;
    DAT_145a58008 = DAT_14374b0d8;
}
}   // namespace f4m_142a6b630

// @f4 0x142a6b660
namespace f4m_142a6b660 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc2250();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a6b660() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc2250);
}
}   // namespace f4m_142a6b660

// @f4 0x142a6b690
namespace f4m_142a6b690 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a6b690(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a6b690

// @f4 0x142a6b6a0
namespace f4m_142a6b6a0 {
extern uint8_t DAT_142bc22b0;
void* FUN_142936bcc(void*);

void* FUN_142a6b6a0(void) {
    return FUN_142936bcc(&DAT_142bc22b0);
}
}   // namespace f4m_142a6b6a0

// @f4 0x142a6b6b0
namespace f4m_142a6b6b0 {
extern uint8_t DAT_142bc22c0;
void* FUN_142936bcc(void*);

void* FUN_142a6b6b0(void) {
    return FUN_142936bcc(&DAT_142bc22c0);
}
}   // namespace f4m_142a6b6b0

// @f4 0x142a6b6c0
namespace f4m_142a6b6c0 {
extern uint8_t DAT_142bc22d0;
void* FUN_142936bcc(void*);

void* FUN_142a6b6c0(void) {
    return FUN_142936bcc(&DAT_142bc22d0);
}
}   // namespace f4m_142a6b6c0

// @f4 0x142a6b6d0
namespace f4m_142a6b6d0 {
extern uint8_t DAT_142bc22e0;
void* FUN_142936bcc(void*);

void* FUN_142a6b6d0(void) {
    return FUN_142936bcc(&DAT_142bc22e0);
}
}   // namespace f4m_142a6b6d0

// @f4 0x142a6b6e0
namespace f4m_142a6b6e0 {
extern uint8_t DAT_142bc22f0;
void* FUN_142936bcc(void*);

void* FUN_142a6b6e0(void) {
    return FUN_142936bcc(&DAT_142bc22f0);
}
}   // namespace f4m_142a6b6e0

// @f4 0x142a6b6f0
namespace f4m_142a6b6f0 {
extern float DAT_145a58038;
extern float DAT_145a58044;

// Derives one global setting from another at startup.
void FUN_142a6b6f0()
{
    DAT_145a58044 = DAT_145a58038 * 15.0f;
}
}   // namespace f4m_142a6b6f0

// @f4 0x142a6b710
namespace f4m_142a6b710 {
extern float DAT_14374b340;
extern float DAT_145a58038;

void FUN_142a6b710()
{
    DAT_145a58038 = DAT_14374b340;
}
}   // namespace f4m_142a6b710

// @f4 0x142a6b730
namespace f4m_142a6b730 {
extern unsigned char DAT_145a58030[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6b730()
{
	FUN_1414a5bf0(DAT_145a58030, 0);
}
}   // namespace f4m_142a6b730

// @f4 0x142a6b740
namespace f4m_142a6b740 {
extern float DAT_14374b374;
extern float DAT_145a5804c;

// Derives one global setting from another at startup.
void FUN_142a6b740()
{
    DAT_145a5804c = 1.0f / DAT_14374b374;
}
}   // namespace f4m_142a6b740

// @f4 0x142a6b760
namespace f4m_142a6b760 {
extern float DAT_145a58044;
extern float DAT_145a58048;

void FUN_142a6b760()
{
    DAT_145a58048 = DAT_145a58044;
}
}   // namespace f4m_142a6b760

// @f4 0x142a6b780
namespace f4m_142a6b780 {
extern float DAT_145a58038;
extern float DAT_145a5803c;

void FUN_142a6b780()
{
    DAT_145a5803c = DAT_145a58038;
}
}   // namespace f4m_142a6b780

// @f4 0x142a6b7a0
namespace f4m_142a6b7a0 {
extern float DAT_145a58038;
extern float DAT_145a58040;

void FUN_142a6b7a0()
{
    DAT_145a58040 = DAT_145a58038;
}
}   // namespace f4m_142a6b7a0

// @f4 0x142a6b7c0
namespace f4m_142a6b7c0 {
extern float DAT_145a5804c;
extern float DAT_145a58060;
extern float DAT_145a58064;
extern float DAT_145a58068;

// Fills three global settings from one at startup.
void FUN_142a6b7c0()
{
    DAT_145a58060 = DAT_145a5804c;
    DAT_145a58064 = DAT_145a5804c;
    DAT_145a58068 = DAT_145a5804c;
}
}   // namespace f4m_142a6b7c0

// @f4 0x142a6b7f0
namespace f4m_142a6b7f0 {
extern float DAT_14374b374;
extern float DAT_145a58050;
extern float DAT_145a58054;
extern float DAT_145a58058;

// Fills three global settings from one at startup.
void FUN_142a6b7f0()
{
    DAT_145a58050 = DAT_14374b374;
    DAT_145a58054 = DAT_14374b374;
    DAT_145a58058 = DAT_14374b374;
}
}   // namespace f4m_142a6b7f0

// @f4 0x142a6b820
namespace f4m_142a6b820 {
extern uint8_t DAT_142bc2300;
void* FUN_142936bcc(void*);

void* FUN_142a6b820(void) {
    return FUN_142936bcc(&DAT_142bc2300);
}
}   // namespace f4m_142a6b820

// @f4 0x142a6b830
namespace f4m_142a6b830 {
extern uint8_t DAT_142bc2310;
void* FUN_142936bcc(void*);

void* FUN_142a6b830(void) {
    return FUN_142936bcc(&DAT_142bc2310);
}
}   // namespace f4m_142a6b830

// @f4 0x142a6b840
namespace f4m_142a6b840 {
extern uint8_t DAT_142bc2320;
void* FUN_142936bcc(void*);

void* FUN_142a6b840(void) {
    return FUN_142936bcc(&DAT_142bc2320);
}
}   // namespace f4m_142a6b840

// @f4 0x142a6b850
namespace f4m_142a6b850 {
extern uint8_t DAT_142bc2330;
void* FUN_142936bcc(void*);

void* FUN_142a6b850(void) {
    return FUN_142936bcc(&DAT_142bc2330);
}
}   // namespace f4m_142a6b850

// @f4 0x142a6b860
namespace f4m_142a6b860 {
extern uint8_t DAT_142bc2340;
void* FUN_142936bcc(void*);

void* FUN_142a6b860(void) {
    return FUN_142936bcc(&DAT_142bc2340);
}
}   // namespace f4m_142a6b860

// @f4 0x142a6b870
namespace f4m_142a6b870 {
extern uint8_t DAT_142bc2350;
void* FUN_142936bcc(void*);

void* FUN_142a6b870(void) {
    return FUN_142936bcc(&DAT_142bc2350);
}
}   // namespace f4m_142a6b870

// @f4 0x142a6b880
namespace f4m_142a6b880 {
extern unsigned char DAT_145a58070[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6b880()
{
	FUN_1414a5bf0(DAT_145a58070, 0);
}
}   // namespace f4m_142a6b880

// @f4 0x142a6b890
namespace f4m_142a6b890 {
extern float DAT_14374b37c;
extern float DAT_145a58078;

// Derives one global setting from another at startup.
void FUN_142a6b890()
{
    DAT_145a58078 = 1.0f / DAT_14374b37c;
}
}   // namespace f4m_142a6b890

// @f4 0x142a6b8b0
namespace f4m_142a6b8b0 {
extern float DAT_145a58078;
extern float DAT_145a58090;
extern float DAT_145a58094;
extern float DAT_145a58098;

// Fills three global settings from one at startup.
void FUN_142a6b8b0()
{
    DAT_145a58090 = DAT_145a58078;
    DAT_145a58094 = DAT_145a58078;
    DAT_145a58098 = DAT_145a58078;
}
}   // namespace f4m_142a6b8b0

// @f4 0x142a6b8e0
namespace f4m_142a6b8e0 {
extern float DAT_14374b37c;
extern float DAT_145a58080;
extern float DAT_145a58084;
extern float DAT_145a58088;

// Fills three global settings from one at startup.
void FUN_142a6b8e0()
{
    DAT_145a58080 = DAT_14374b37c;
    DAT_145a58084 = DAT_14374b37c;
    DAT_145a58088 = DAT_14374b37c;
}
}   // namespace f4m_142a6b8e0

// @f4 0x142a6b910
namespace f4m_142a6b910 {
extern uint8_t DAT_142bc2360;
void* FUN_142936bcc(void*);

void* FUN_142a6b910(void) {
    return FUN_142936bcc(&DAT_142bc2360);
}
}   // namespace f4m_142a6b910

// @f4 0x142a6b920
namespace f4m_142a6b920 {
extern uint8_t DAT_142bc2370;
void* FUN_142936bcc(void*);

void* FUN_142a6b920(void) {
    return FUN_142936bcc(&DAT_142bc2370);
}
}   // namespace f4m_142a6b920

// @f4 0x142a6b930
namespace f4m_142a6b930 {
extern uint8_t DAT_142bc2380;
void* FUN_142936bcc(void*);

void* FUN_142a6b930(void) {
    return FUN_142936bcc(&DAT_142bc2380);
}
}   // namespace f4m_142a6b930

// @f4 0x142a6b940
namespace f4m_142a6b940 {
extern uint8_t DAT_142bc2390;
void* FUN_142936bcc(void*);

void* FUN_142a6b940(void) {
    return FUN_142936bcc(&DAT_142bc2390);
}
}   // namespace f4m_142a6b940

// @f4 0x142a6b950
namespace f4m_142a6b950 {
extern float DAT_14374b390;
extern float DAT_145a580a0;

// Derives one global setting from another at startup.
void FUN_142a6b950()
{
    DAT_145a580a0 = 1.0f / DAT_14374b390;
}
}   // namespace f4m_142a6b950

// @f4 0x142a6b970
namespace f4m_142a6b970 {
extern float DAT_145a580a0;
extern float DAT_145a580c0;
extern float DAT_145a580c4;
extern float DAT_145a580c8;

// Fills three global settings from one at startup.
void FUN_142a6b970()
{
    DAT_145a580c0 = DAT_145a580a0;
    DAT_145a580c4 = DAT_145a580a0;
    DAT_145a580c8 = DAT_145a580a0;
}
}   // namespace f4m_142a6b970

// @f4 0x142a6b9a0
namespace f4m_142a6b9a0 {
extern float DAT_14374b390;
extern float DAT_145a580b0;
extern float DAT_145a580b4;
extern float DAT_145a580b8;

// Fills three global settings from one at startup.
void FUN_142a6b9a0()
{
    DAT_145a580b0 = DAT_14374b390;
    DAT_145a580b4 = DAT_14374b390;
    DAT_145a580b8 = DAT_14374b390;
}
}   // namespace f4m_142a6b9a0

// @f4 0x142a6b9d0
namespace f4m_142a6b9d0 {
extern uint8_t DAT_142bc23a0;
void* FUN_142936bcc(void*);

void* FUN_142a6b9d0(void) {
    return FUN_142936bcc(&DAT_142bc23a0);
}
}   // namespace f4m_142a6b9d0

// @f4 0x142a6b9e0
namespace f4m_142a6b9e0 {
extern uint8_t DAT_142bc23b0;
void* FUN_142936bcc(void*);

void* FUN_142a6b9e0(void) {
    return FUN_142936bcc(&DAT_142bc23b0);
}
}   // namespace f4m_142a6b9e0

// @f4 0x142a6b9f0
namespace f4m_142a6b9f0 {
extern uint8_t DAT_142bc23c0;
void* FUN_142936bcc(void*);

void* FUN_142a6b9f0(void) {
    return FUN_142936bcc(&DAT_142bc23c0);
}
}   // namespace f4m_142a6b9f0

// @f4 0x142a6ba00
namespace f4m_142a6ba00 {
extern uint8_t DAT_142bc23d0;
void* FUN_142936bcc(void*);

void* FUN_142a6ba00(void) {
    return FUN_142936bcc(&DAT_142bc23d0);
}
}   // namespace f4m_142a6ba00

// @f4 0x142a6ba10
namespace f4m_142a6ba10 {
extern float DAT_14374b39c;
extern float DAT_145a580d4;

void FUN_142a6ba10()
{
    DAT_145a580d4 = DAT_14374b39c;
}
}   // namespace f4m_142a6ba10

// @f4 0x142a6ba30
namespace f4m_142a6ba30 {
extern float DAT_145a580d4;
extern float DAT_145a580d0;

// Derives one global setting from another at startup.
void FUN_142a6ba30()
{
    DAT_145a580d0 = DAT_145a580d4 * 360.0f;
}
}   // namespace f4m_142a6ba30

// @f4 0x142a6ba50
namespace f4m_142a6ba50 {
extern uint8_t DAT_142bc23e0;
void* FUN_142936bcc(void*);

void* FUN_142a6ba50(void) {
    return FUN_142936bcc(&DAT_142bc23e0);
}
}   // namespace f4m_142a6ba50

// @f4 0x142a6ba60
namespace f4m_142a6ba60 {
extern uint8_t DAT_142bc23f0;
void* FUN_142936bcc(void*);

void* FUN_142a6ba60(void) {
    return FUN_142936bcc(&DAT_142bc23f0);
}
}   // namespace f4m_142a6ba60

// @f4 0x142a6ba70
namespace f4m_142a6ba70 {
extern uint8_t DAT_142bc2400;
void* FUN_142936bcc(void*);

void* FUN_142a6ba70(void) {
    return FUN_142936bcc(&DAT_142bc2400);
}
}   // namespace f4m_142a6ba70

// @f4 0x142a6ba80
namespace f4m_142a6ba80 {
extern unsigned char DAT_145a580d8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6ba80()
{
	FUN_1414a5bf0(DAT_145a580d8, 0);
}
}   // namespace f4m_142a6ba80

// @f4 0x142a6ba90
namespace f4m_142a6ba90 {
extern uint8_t DAT_142bc2410;
void* FUN_142936bcc(void*);

void* FUN_142a6ba90(void) {
    return FUN_142936bcc(&DAT_142bc2410);
}
}   // namespace f4m_142a6ba90

// @f4 0x142a6baa0
namespace f4m_142a6baa0 {
extern uint8_t DAT_142bc2420;
void* FUN_142936bcc(void*);

void* FUN_142a6baa0(void) {
    return FUN_142936bcc(&DAT_142bc2420);
}
}   // namespace f4m_142a6baa0

// @f4 0x142a6bab0
namespace f4m_142a6bab0 {
extern uint8_t DAT_142bc2430;
void* FUN_142936bcc(void*);

void* FUN_142a6bab0(void) {
    return FUN_142936bcc(&DAT_142bc2430);
}
}   // namespace f4m_142a6bab0

// @f4 0x142a6bac0
namespace f4m_142a6bac0 {
extern unsigned char DAT_145a581b0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2440();

void FUN_142a6bac0()
{
    FUN_1402d1b70(DAT_145a581b0, "ActionChangeAnimArchetype_DO", 6, "The action to get called to transition to a new anim archetype.");
    FUN_142936bcc(FUN_142bc2440);
}
}   // namespace f4m_142a6bac0

// @f4 0x142a6bb00
namespace f4m_142a6bb00 {
extern unsigned char DAT_145a581e8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2450();

void FUN_142a6bb00()
{
    FUN_1402d1b70(DAT_145a581e8, "ActionChangeAnimFlavor_DO", 6, "The action to get called to transition to a new anim flavor type.");
    FUN_142936bcc(FUN_142bc2450);
}
}   // namespace f4m_142a6bb00

// @f4 0x142a6bb40
namespace f4m_142a6bb40 {
extern unsigned char DAT_145a58258[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2460();

void FUN_142a6bb40()
{
    FUN_1402d1b70(DAT_145a58258, "ActionDeferredKill_DO", 6, "The action to get called when a deferred kill occurs.");
    FUN_142936bcc(FUN_142bc2460);
}
}   // namespace f4m_142a6bb40

// @f4 0x142a6bb80
namespace f4m_142a6bb80 {
extern unsigned char DAT_145a58220[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2470();

void FUN_142a6bb80()
{
    FUN_1402d1b70(DAT_145a58220, "ActionEnterDialogueCameraState_DO", 6, "The action to get called when entering the dialogue camera state.");
    FUN_142936bcc(FUN_142bc2470);
}
}   // namespace f4m_142a6bb80

// @f4 0x142a6bbc0
namespace f4m_142a6bbc0 {
extern unsigned char DAT_145a583a8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2480();

void FUN_142a6bbc0()
{
    FUN_1402d1b70(DAT_145a583a8, "ActionFlinchStart_DO", 6, "The action that gets called when an actor has been hit with a basic damaging attack.");
    FUN_142936bcc(FUN_142bc2480);
}
}   // namespace f4m_142a6bbc0

// @f4 0x142a6bc00
namespace f4m_142a6bc00 {
extern unsigned char DAT_145a58178[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2490();

void FUN_142a6bc00()
{
    FUN_1402d1b70(DAT_145a58178, "ActionIdleFlavor_DO", 6, "The action to get called to play a flavor idle.");
    FUN_142936bcc(FUN_142bc2490);
}
}   // namespace f4m_142a6bc00

// @f4 0x142a6bc40
namespace f4m_142a6bc40 {
extern unsigned char DAT_145a58108[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc24a0();

void FUN_142a6bc40()
{
    FUN_1402d1b70(DAT_145a58108, "ActionInitializeToBaseState_DO", 6, "The action to get called to reinitialize the graph into it's current default state.");
    FUN_142936bcc(FUN_142bc24a0);
}
}   // namespace f4m_142a6bc40

// @f4 0x142a6bc80
namespace f4m_142a6bc80 {
extern unsigned char DAT_145a58300[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc24b0();

void FUN_142a6bc80()
{
    FUN_1402d1b70(DAT_145a58300, "ActionInstantAttackReset_DO", 6, "The action to call when you only want to instant reset the graph's attack state.");
    FUN_142936bcc(FUN_142bc24b0);
}
}   // namespace f4m_142a6bc80

// @f4 0x142a6bcc0
namespace f4m_142a6bcc0 {
extern unsigned char DAT_145a58140[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc24c0();

void FUN_142a6bcc0()
{
    FUN_1402d1b70(DAT_145a58140, "ActionInstantInitializeToBaseState_DO", 6, "The action to get called to reinitialize the graph into it's current default state instantly.");
    FUN_142936bcc(FUN_142bc24c0);
}
}   // namespace f4m_142a6bcc0

// @f4 0x142a6bd00
namespace f4m_142a6bd00 {
extern unsigned char DAT_145a58338[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc24d0();

void FUN_142a6bd00()
{
    FUN_1402d1b70(DAT_145a58338, "ActionPerkCannibal_DO", 6, "The action that gets called when beginning the cannibal state.");
    FUN_142936bcc(FUN_142bc24d0);
}
}   // namespace f4m_142a6bd00

// @f4 0x142a6bd40
namespace f4m_142a6bd40 {
extern unsigned char DAT_145a58370[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc24e0();

void FUN_142a6bd40()
{
    FUN_1402d1b70(DAT_145a58370, "ActionPerkSandman_DO", 6, "The action that gets called when beginning a sandman kill.");
    FUN_142936bcc(FUN_142bc24e0);
}
}   // namespace f4m_142a6bd40

// @f4 0x142a6bd80
namespace f4m_142a6bd80 {
extern unsigned char DAT_145a582c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc24f0();

void FUN_142a6bd80()
{
    FUN_1402d1b70(DAT_145a582c8, "ActionUnconsciousStateEnd_DO", 6, "he action that gets called when exiting from the unconscious state.");
    FUN_142936bcc(FUN_142bc24f0);
}
}   // namespace f4m_142a6bd80

// @f4 0x142a6bdc0
namespace f4m_142a6bdc0 {
extern unsigned char DAT_145a58290[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2500();

void FUN_142a6bdc0()
{
    FUN_1402d1b70(DAT_145a58290, "ActionUnconsciousStateStart_DO", 6, "The action that gets called when entering into the unconscious state.");
    FUN_142936bcc(FUN_142bc2500);
}
}   // namespace f4m_142a6bdc0

// @f4 0x142a6be00
namespace f4m_142a6be00 {
extern float DAT_145a580e4;
extern float DAT_145a580e0;

// Derives one global setting from another at startup.
void FUN_142a6be00()
{
    DAT_145a580e0 = DAT_145a580e4 * 15.0f;
}
}   // namespace f4m_142a6be00

// @f4 0x142a6be20
namespace f4m_142a6be20 {
extern float DAT_14374b3f8;
extern float DAT_145a580e4;

void FUN_142a6be20()
{
    DAT_145a580e4 = DAT_14374b3f8;
}
}   // namespace f4m_142a6be20

// @f4 0x142a6be40
namespace f4m_142a6be40 {
extern unsigned char DAT_145a580f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a6be40()
{
	FUN_1414a5bf0(DAT_145a580f0, 0);
}
}   // namespace f4m_142a6be40

// @f4 0x142a6bea0
namespace f4m_142a6bea0 {
extern unsigned char DAT_145a58488[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2510();

void FUN_142a6bea0()
{
    FUN_1402d1b70(DAT_145a58488, "IdleFemaleFrontBodyMenu_DO", 0x51, "Chargen Only: The idle to change the camera/actor into female body modification mode.");
    FUN_142936bcc(FUN_142bc2510);
}
}   // namespace f4m_142a6bea0

// @f4 0x142a6bee0
namespace f4m_142a6bee0 {
extern unsigned char DAT_145a58418[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2520();

void FUN_142a6bee0()
{
    FUN_1402d1b70(DAT_145a58418, "IdleFemaleToMaleSwitch_DO", 0x51, "Chargen Only: The idle to change the female to male");
    FUN_142936bcc(FUN_142bc2520);
}
}   // namespace f4m_142a6bee0

// @f4 0x142a6bf20
namespace f4m_142a6bf20 {
extern unsigned char DAT_145a584c0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2530();

void FUN_142a6bf20()
{
    FUN_1402d1b70(DAT_145a584c0, "IdleMaleFrontBodyMenu_DO", 0x51, "Chargen Only: The idle to change the camera/actor into male body modification mode.");
    FUN_142936bcc(FUN_142bc2530);
}
}   // namespace f4m_142a6bf20

// @f4 0x142a6bf60
namespace f4m_142a6bf60 {
extern unsigned char DAT_145a58450[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2540();

void FUN_142a6bf60()
{
    FUN_1402d1b70(DAT_145a58450, "IdleMaleToFemaleSwitch_DO", 0x51, "Chargen Only: The idle to change the male to female.");
    FUN_142936bcc(FUN_142bc2540);
}
}   // namespace f4m_142a6bf60

// @f4 0x142a6bfa0
namespace f4m_142a6bfa0 {
extern unsigned char DAT_145a58530[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2550();

void FUN_142a6bfa0()
{
    FUN_1402d1b70(DAT_145a58530, "IdleSurgeryMenuBodyCamEnd_DO", 0x51, "Plastic Surgery: The idle to change the camera/actor out of male body modification mode.");
    FUN_142936bcc(FUN_142bc2550);
}
}   // namespace f4m_142a6bfa0

// @f4 0x142a6bfe0
namespace f4m_142a6bfe0 {
extern unsigned char DAT_145a584f8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc2560();

void FUN_142a6bfe0()
{
    FUN_1402d1b70(DAT_145a584f8, "IdleSurgeryMenuBodyCamStart_DO", 0x51, "Plastic Surgery: The idle to change the camera/actor into male body modification mode.");
    FUN_142936bcc(FUN_142bc2560);
}
}   // namespace f4m_142a6bfe0

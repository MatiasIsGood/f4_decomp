// src/f4staging/f4blk_142b30000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b30000
namespace f4m_142b30000 {
extern int DAT_142f32de4;
extern int DAT_143879f58;
extern void* DAT_143879fd8;
extern void* DAT_143879fe0;
extern void* DAT_143879fe8;
extern void* DAT_143879ff0;

int FUN_142b30000()
{
    DAT_143879f58 = DAT_142f32de4;
    DAT_143879fd8 = 0;
    DAT_143879fe0 = 0;
    DAT_143879fe8 = 0;
    DAT_143879ff0 = 0;
    return 0;
}
}   // namespace f4m_142b30000

// @f4 0x142b30030
namespace f4m_142b30030 {
extern int DAT_142f350b8;
extern int DAT_14387a018;
extern void* DAT_14387a098;
extern void* DAT_14387a0a0;
extern void* DAT_14387a0a8;
extern void* DAT_14387a0b0;

int FUN_142b30030()
{
    DAT_14387a018 = DAT_142f350b8;
    DAT_14387a098 = 0;
    DAT_14387a0a0 = 0;
    DAT_14387a0a8 = 0;
    DAT_14387a0b0 = 0;
    return 0;
}
}   // namespace f4m_142b30030

// @f4 0x142b30060
namespace f4m_142b30060 {
extern int DAT_142f487a8;
extern int DAT_14387bd58;
extern void* DAT_14387bdb8;
extern void* DAT_14387bdc0;
extern void* DAT_14387bdc8;
extern void* DAT_14387bdd0;
extern void* DAT_14387bdd8;
extern void* DAT_14387bde0;
extern void* DAT_14387bde8;
extern void* DAT_14387bdf0;

int FUN_142b30060()
{
    DAT_14387bd58 = DAT_142f487a8;
    DAT_14387bdb8 = 0;
    DAT_14387bdc0 = 0;
    DAT_14387bdc8 = 0;
    DAT_14387bdd0 = 0;
    DAT_14387bdd8 = 0;
    DAT_14387bde0 = 0;
    DAT_14387bde8 = 0;
    DAT_14387bdf0 = 0;
    return 0;
}
}   // namespace f4m_142b30060

// @f4 0x142b300b0
namespace f4m_142b300b0 {
extern int DAT_142f487ac;
extern int DAT_14387be18;
extern void* DAT_14387be78;
extern void* DAT_14387be80;
extern void* DAT_14387be88;
extern void* DAT_14387be90;
extern void* DAT_14387be98;
extern void* DAT_14387bea0;
extern void* DAT_14387bea8;
extern void* DAT_14387beb0;

int FUN_142b300b0()
{
    DAT_14387be18 = DAT_142f487ac;
    DAT_14387be78 = 0;
    DAT_14387be80 = 0;
    DAT_14387be88 = 0;
    DAT_14387be90 = 0;
    DAT_14387be98 = 0;
    DAT_14387bea0 = 0;
    DAT_14387bea8 = 0;
    DAT_14387beb0 = 0;
    return 0;
}
}   // namespace f4m_142b300b0

// @f4 0x142b30100
namespace f4m_142b30100 {
extern int DAT_142f46e3c;
extern int DAT_14387bc98;
extern void* DAT_14387bd18;
extern void* DAT_14387bd20;
extern void* DAT_14387bd28;
extern void* DAT_14387bd30;

int FUN_142b30100()
{
    DAT_14387bc98 = DAT_142f46e3c;
    DAT_14387bd18 = 0;
    DAT_14387bd20 = 0;
    DAT_14387bd28 = 0;
    DAT_14387bd30 = 0;
    return 0;
}
}   // namespace f4m_142b30100

// @f4 0x142b30130
namespace f4m_142b30130 {
extern int DAT_142f23aa4;
extern int DAT_143879ad8;
extern void* DAT_143879b38;
extern void* DAT_143879b40;
extern void* DAT_143879b48;
extern void* DAT_143879b50;
extern void* DAT_143879b58;
extern void* DAT_143879b60;
extern void* DAT_143879b68;
extern void* DAT_143879b70;

int FUN_142b30130()
{
    DAT_143879ad8 = DAT_142f23aa4;
    DAT_143879b38 = 0;
    DAT_143879b40 = 0;
    DAT_143879b48 = 0;
    DAT_143879b50 = 0;
    DAT_143879b58 = 0;
    DAT_143879b60 = 0;
    DAT_143879b68 = 0;
    DAT_143879b70 = 0;
    return 0;
}
}   // namespace f4m_142b30130

// @f4 0x142b30180
namespace f4m_142b30180 {
// The module's shared state: one setting dword refreshed from the engine defaults, and
// eight runtime slots cleared to empty before first use.
extern unsigned int DAT_142f27408;
extern unsigned int DAT_143879c58;
extern unsigned long long DAT_143879cb8;
extern unsigned long long DAT_143879cc0;
extern unsigned long long DAT_143879cc8;
extern unsigned long long DAT_143879cd0;
extern unsigned long long DAT_143879cd8;
extern unsigned long long DAT_143879ce0;
extern unsigned long long DAT_143879ce8;
extern unsigned long long DAT_143879cf0;

// One-time reset of the module state: the setting dword is refreshed from its default and
// the eight runtime slots are cleared.
void FUN_142b30180() {
    DAT_143879c58 = DAT_142f27408;
    DAT_143879cb8 = 0;
    DAT_143879cc0 = 0;
    DAT_143879cc8 = 0;
    DAT_143879cd0 = 0;
    DAT_143879cd8 = 0;
    DAT_143879ce0 = 0;
    DAT_143879ce8 = 0;
    DAT_143879cf0 = 0;
}
}   // namespace f4m_142b30180

// @f4 0x142b301d0
namespace f4m_142b301d0 {
extern int DAT_142f290cc;
extern int DAT_143879d18;
extern void* DAT_143879d98;
extern void* DAT_143879da0;
extern void* DAT_143879da8;
extern void* DAT_143879db0;

int FUN_142b301d0()
{
    DAT_143879d18 = DAT_142f290cc;
    DAT_143879d98 = 0;
    DAT_143879da0 = 0;
    DAT_143879da8 = 0;
    DAT_143879db0 = 0;
    return 0;
}
}   // namespace f4m_142b301d0

// @f4 0x142b30200
namespace f4m_142b30200 {
extern int DAT_142f2662c;
extern int DAT_143879b98;
extern void* DAT_143879c18;
extern void* DAT_143879c20;
extern void* DAT_143879c28;
extern void* DAT_143879c30;

int FUN_142b30200()
{
    DAT_143879b98 = DAT_142f2662c;
    DAT_143879c18 = 0;
    DAT_143879c20 = 0;
    DAT_143879c28 = 0;
    DAT_143879c30 = 0;
    return 0;
}
}   // namespace f4m_142b30200

// @f4 0x142b30230
namespace f4m_142b30230 {
extern const uint32_t DAT_142f1bdcc;
extern uint32_t DAT_14387c7d8;
extern char DAT_14387c818[0x60];

void FUN_142b30230()
{
    DAT_14387c7d8 = DAT_142f1bdcc;
    memset(DAT_14387c818, 0, 0x60);
}
}   // namespace f4m_142b30230

// @f4 0x142b30250
namespace f4m_142b30250 {
extern const uint32_t DAT_142f1f484;
extern uint32_t DAT_14387c958;
extern char DAT_14387c998[0x60];

void FUN_142b30250()
{
    DAT_14387c958 = DAT_142f1f484;
    memset(DAT_14387c998, 0, 0x60);
}
}   // namespace f4m_142b30250

// @f4 0x142b30270
namespace f4m_142b30270 {
extern int DAT_142f2071c;
extern int DAT_14387ca18;
extern void* DAT_14387ca78;
extern void* DAT_14387ca80;
extern void* DAT_14387ca88;
extern void* DAT_14387ca90;
extern void* DAT_14387ca98;
extern void* DAT_14387caa0;
extern void* DAT_14387caa8;
extern void* DAT_14387cab0;

int FUN_142b30270()
{
    DAT_14387ca18 = DAT_142f2071c;
    DAT_14387ca78 = 0;
    DAT_14387ca80 = 0;
    DAT_14387ca88 = 0;
    DAT_14387ca90 = 0;
    DAT_14387ca98 = 0;
    DAT_14387caa0 = 0;
    DAT_14387caa8 = 0;
    DAT_14387cab0 = 0;
    return 0;
}
}   // namespace f4m_142b30270

// @f4 0x142b302c0
namespace f4m_142b302c0 {
extern int DAT_142f1d3cc;
extern int DAT_14387c898;
extern void* DAT_14387c8f8;
extern void* DAT_14387c900;
extern void* DAT_14387c908;
extern void* DAT_14387c910;
extern void* DAT_14387c918;
extern void* DAT_14387c920;
extern void* DAT_14387c928;
extern void* DAT_14387c930;

int FUN_142b302c0()
{
    DAT_14387c898 = DAT_142f1d3cc;
    DAT_14387c8f8 = 0;
    DAT_14387c900 = 0;
    DAT_14387c908 = 0;
    DAT_14387c910 = 0;
    DAT_14387c918 = 0;
    DAT_14387c920 = 0;
    DAT_14387c928 = 0;
    DAT_14387c930 = 0;
    return 0;
}
}   // namespace f4m_142b302c0

// @f4 0x142b30310
namespace f4m_142b30310 {
extern int DAT_142f9784c;
extern int DAT_143880258;
extern void* DAT_1438802b8;
extern void* DAT_1438802c0;
extern void* DAT_1438802c8;
extern void* DAT_1438802d0;
extern void* DAT_1438802d8;
extern void* DAT_1438802e0;
extern void* DAT_1438802e8;
extern void* DAT_1438802f0;

int FUN_142b30310()
{
    DAT_143880258 = DAT_142f9784c;
    DAT_1438802b8 = 0;
    DAT_1438802c0 = 0;
    DAT_1438802c8 = 0;
    DAT_1438802d0 = 0;
    DAT_1438802d8 = 0;
    DAT_1438802e0 = 0;
    DAT_1438802e8 = 0;
    DAT_1438802f0 = 0;
    return 0;
}
}   // namespace f4m_142b30310

// @f4 0x142b30360
namespace f4m_142b30360 {
extern int DAT_142f8a0e8;
extern int DAT_14387f058;
extern void* DAT_14387f0b8;
extern void* DAT_14387f0c0;
extern void* DAT_14387f0c8;
extern void* DAT_14387f0d0;
extern void* DAT_14387f0d8;
extern void* DAT_14387f0e0;
extern void* DAT_14387f0e8;
extern void* DAT_14387f0f0;

int FUN_142b30360()
{
    DAT_14387f058 = DAT_142f8a0e8;
    DAT_14387f0b8 = 0;
    DAT_14387f0c0 = 0;
    DAT_14387f0c8 = 0;
    DAT_14387f0d0 = 0;
    DAT_14387f0d8 = 0;
    DAT_14387f0e0 = 0;
    DAT_14387f0e8 = 0;
    DAT_14387f0f0 = 0;
    return 0;
}
}   // namespace f4m_142b30360

// @f4 0x142b303b0
namespace f4m_142b303b0 {
extern int DAT_142f8aeac;
extern int DAT_14387f1d8;
extern void* DAT_14387f238;
extern void* DAT_14387f240;
extern void* DAT_14387f248;
extern void* DAT_14387f250;
extern void* DAT_14387f258;
extern void* DAT_14387f260;
extern void* DAT_14387f268;
extern void* DAT_14387f270;

int FUN_142b303b0()
{
    DAT_14387f1d8 = DAT_142f8aeac;
    DAT_14387f238 = 0;
    DAT_14387f240 = 0;
    DAT_14387f248 = 0;
    DAT_14387f250 = 0;
    DAT_14387f258 = 0;
    DAT_14387f260 = 0;
    DAT_14387f268 = 0;
    DAT_14387f270 = 0;
    return 0;
}
}   // namespace f4m_142b303b0

// @f4 0x142b30400
namespace f4m_142b30400 {
extern int DAT_142f8b268;
extern int DAT_14387f298;
extern void* DAT_14387f2f8;
extern void* DAT_14387f300;
extern void* DAT_14387f308;
extern void* DAT_14387f310;
extern void* DAT_14387f318;
extern void* DAT_14387f320;
extern void* DAT_14387f328;
extern void* DAT_14387f330;

int FUN_142b30400()
{
    DAT_14387f298 = DAT_142f8b268;
    DAT_14387f2f8 = 0;
    DAT_14387f300 = 0;
    DAT_14387f308 = 0;
    DAT_14387f310 = 0;
    DAT_14387f318 = 0;
    DAT_14387f320 = 0;
    DAT_14387f328 = 0;
    DAT_14387f330 = 0;
    return 0;
}
}   // namespace f4m_142b30400

// @f4 0x142b30450
namespace f4m_142b30450 {
extern int DAT_142f8a554;
extern int DAT_14387f118;
extern void* DAT_14387f178;
extern void* DAT_14387f180;
extern void* DAT_14387f188;
extern void* DAT_14387f190;
extern void* DAT_14387f198;
extern void* DAT_14387f1a0;
extern void* DAT_14387f1a8;
extern void* DAT_14387f1b0;

int FUN_142b30450()
{
    DAT_14387f118 = DAT_142f8a554;
    DAT_14387f178 = 0;
    DAT_14387f180 = 0;
    DAT_14387f188 = 0;
    DAT_14387f190 = 0;
    DAT_14387f198 = 0;
    DAT_14387f1a0 = 0;
    DAT_14387f1a8 = 0;
    DAT_14387f1b0 = 0;
    return 0;
}
}   // namespace f4m_142b30450

// @f4 0x142b304a0
namespace f4m_142b304a0 {
extern int DAT_142f8d78c;
extern int DAT_14387f658;
extern void* DAT_14387f6b8;
extern void* DAT_14387f6c0;
extern void* DAT_14387f6c8;
extern void* DAT_14387f6d0;
extern void* DAT_14387f6d8;
extern void* DAT_14387f6e0;
extern void* DAT_14387f6e8;
extern void* DAT_14387f6f0;

int FUN_142b304a0()
{
    DAT_14387f658 = DAT_142f8d78c;
    DAT_14387f6b8 = 0;
    DAT_14387f6c0 = 0;
    DAT_14387f6c8 = 0;
    DAT_14387f6d0 = 0;
    DAT_14387f6d8 = 0;
    DAT_14387f6e0 = 0;
    DAT_14387f6e8 = 0;
    DAT_14387f6f0 = 0;
    return 0;
}
}   // namespace f4m_142b304a0

// @f4 0x142b304f0
namespace f4m_142b304f0 {
extern const uint32_t DAT_142f8db7c;

// Global settings block: a limit taken from the default and eight empty slots.
struct GlobalSlots
{
    uint32_t limit;      // 0x00
    uint8_t pad04[0x5c];
    void* slots[8];      // 0x60
};

extern GlobalSlots DAT_14387f718;

// Initializes the global settings block at startup.
void FUN_142b304f0()
{
    DAT_14387f718.limit = DAT_142f8db7c;
    for (int i = 0; i < 8; ++i)
        DAT_14387f718.slots[i] = 0;
}
}   // namespace f4m_142b304f0

// @f4 0x142b30540
namespace f4m_142b30540 {
extern int DAT_142f8df68;
extern int DAT_14387f7d8;
extern void* DAT_14387f858;
extern void* DAT_14387f860;
extern void* DAT_14387f868;
extern void* DAT_14387f870;

int FUN_142b30540()
{
    DAT_14387f7d8 = DAT_142f8df68;
    DAT_14387f858 = 0;
    DAT_14387f860 = 0;
    DAT_14387f868 = 0;
    DAT_14387f870 = 0;
    return 0;
}
}   // namespace f4m_142b30540

// @f4 0x142b30570
namespace f4m_142b30570 {
extern int DAT_142f8e708;
extern int DAT_14387f898;
extern void* DAT_14387f918;
extern void* DAT_14387f920;
extern void* DAT_14387f928;
extern void* DAT_14387f930;

int FUN_142b30570()
{
    DAT_14387f898 = DAT_142f8e708;
    DAT_14387f918 = 0;
    DAT_14387f920 = 0;
    DAT_14387f928 = 0;
    DAT_14387f930 = 0;
    return 0;
}
}   // namespace f4m_142b30570

// @f4 0x142b305a0
namespace f4m_142b305a0 {
extern int DAT_142f9921c;
extern int DAT_1438803d8;
extern void* DAT_143880458;
extern void* DAT_143880460;
extern void* DAT_143880468;
extern void* DAT_143880470;

int FUN_142b305a0()
{
    DAT_1438803d8 = DAT_142f9921c;
    DAT_143880458 = 0;
    DAT_143880460 = 0;
    DAT_143880468 = 0;
    DAT_143880470 = 0;
    return 0;
}
}   // namespace f4m_142b305a0

// @f4 0x142b305d0
namespace f4m_142b305d0 {
extern int DAT_142f9991c;
extern int DAT_143880498;
extern void* DAT_143880518;
extern void* DAT_143880520;
extern void* DAT_143880528;
extern void* DAT_143880530;

int FUN_142b305d0()
{
    DAT_143880498 = DAT_142f9991c;
    DAT_143880518 = 0;
    DAT_143880520 = 0;
    DAT_143880528 = 0;
    DAT_143880530 = 0;
    return 0;
}
}   // namespace f4m_142b305d0

// @f4 0x142b30600
namespace f4m_142b30600 {
extern int DAT_142f99218;
extern int DAT_143880318;

void FUN_142b30600()
{
	DAT_143880318 = DAT_142f99218;
}
}   // namespace f4m_142b30600

// @f4 0x142b30610
namespace f4m_142b30610 {
extern int DAT_142f8b95c;
extern int DAT_14387f358;
extern void* DAT_14387f3d8;
extern void* DAT_14387f3e0;
extern void* DAT_14387f3e8;
extern void* DAT_14387f3f0;

int FUN_142b30610()
{
    DAT_14387f358 = DAT_142f8b95c;
    DAT_14387f3d8 = 0;
    DAT_14387f3e0 = 0;
    DAT_14387f3e8 = 0;
    DAT_14387f3f0 = 0;
    return 0;
}
}   // namespace f4m_142b30610

// @f4 0x142b30640
namespace f4m_142b30640 {
extern int DAT_142f8d028;
extern int DAT_14387f4d8;
extern void* DAT_14387f558;
extern void* DAT_14387f560;
extern void* DAT_14387f568;
extern void* DAT_14387f570;

int FUN_142b30640()
{
    DAT_14387f4d8 = DAT_142f8d028;
    DAT_14387f558 = 0;
    DAT_14387f560 = 0;
    DAT_14387f568 = 0;
    DAT_14387f570 = 0;
    return 0;
}
}   // namespace f4m_142b30640

// @f4 0x142b30670
namespace f4m_142b30670 {
extern int DAT_142f8d02c;
extern int DAT_14387f598;
extern void* DAT_14387f618;
extern void* DAT_14387f620;
extern void* DAT_14387f628;
extern void* DAT_14387f630;

int FUN_142b30670()
{
    DAT_14387f598 = DAT_142f8d02c;
    DAT_14387f618 = 0;
    DAT_14387f620 = 0;
    DAT_14387f628 = 0;
    DAT_14387f630 = 0;
    return 0;
}
}   // namespace f4m_142b30670

// @f4 0x142b306a0
namespace f4m_142b306a0 {
extern int DAT_142f8c7cc;
extern int DAT_14387f418;
extern void* DAT_14387f498;
extern void* DAT_14387f4a0;
extern void* DAT_14387f4a8;
extern void* DAT_14387f4b0;

int FUN_142b306a0()
{
    DAT_14387f418 = DAT_142f8c7cc;
    DAT_14387f498 = 0;
    DAT_14387f4a0 = 0;
    DAT_14387f4a8 = 0;
    DAT_14387f4b0 = 0;
    return 0;
}
}   // namespace f4m_142b306a0

// @f4 0x142b306d0
namespace f4m_142b306d0 {
extern int DAT_142f8a0e8;
extern int DAT_143880e58;
extern void* DAT_143880eb8;
extern void* DAT_143880ec0;
extern void* DAT_143880ec8;
extern void* DAT_143880ed0;
extern void* DAT_143880ed8;
extern void* DAT_143880ee0;
extern void* DAT_143880ee8;
extern void* DAT_143880ef0;

int FUN_142b306d0()
{
    DAT_143880e58 = DAT_142f8a0e8;
    DAT_143880eb8 = 0;
    DAT_143880ec0 = 0;
    DAT_143880ec8 = 0;
    DAT_143880ed0 = 0;
    DAT_143880ed8 = 0;
    DAT_143880ee0 = 0;
    DAT_143880ee8 = 0;
    DAT_143880ef0 = 0;
    return 0;
}
}   // namespace f4m_142b306d0

// @f4 0x142b30720
namespace f4m_142b30720 {
extern int DAT_142f8aeac;
extern int DAT_143880fd8;
extern void* DAT_143881038;
extern void* DAT_143881040;
extern void* DAT_143881048;
extern void* DAT_143881050;
extern void* DAT_143881058;
extern void* DAT_143881060;
extern void* DAT_143881068;
extern void* DAT_143881070;

int FUN_142b30720()
{
    DAT_143880fd8 = DAT_142f8aeac;
    DAT_143881038 = 0;
    DAT_143881040 = 0;
    DAT_143881048 = 0;
    DAT_143881050 = 0;
    DAT_143881058 = 0;
    DAT_143881060 = 0;
    DAT_143881068 = 0;
    DAT_143881070 = 0;
    return 0;
}
}   // namespace f4m_142b30720

// @f4 0x142b30770
namespace f4m_142b30770 {
extern int DAT_142f8b268;
extern int DAT_143881098;
extern void* DAT_1438810f8;
extern void* DAT_143881100;
extern void* DAT_143881108;
extern void* DAT_143881110;
extern void* DAT_143881118;
extern void* DAT_143881120;
extern void* DAT_143881128;
extern void* DAT_143881130;

int FUN_142b30770()
{
    DAT_143881098 = DAT_142f8b268;
    DAT_1438810f8 = 0;
    DAT_143881100 = 0;
    DAT_143881108 = 0;
    DAT_143881110 = 0;
    DAT_143881118 = 0;
    DAT_143881120 = 0;
    DAT_143881128 = 0;
    DAT_143881130 = 0;
    return 0;
}
}   // namespace f4m_142b30770

// @f4 0x142b307c0
namespace f4m_142b307c0 {
// Initializes the D3D11 vertex shader descriptor's binary size and its unused
// trailing attribute slots.
// src: PDB 1.10.155  ShaderDesc_VS_D3D1xFL93_VBatchPosition3dYUVEAlpha

extern const unsigned DAT_142f8a554;   // shader bytecode header: binary size
extern unsigned DAT_143880f18;         // BinarySize
extern unsigned __int64 DAT_143880f78; // Attributes[2].Name
extern unsigned __int64 DAT_143880f80; // Attributes[2].Attr
extern unsigned __int64 DAT_143880f88; // Attributes[2].SemanticName
extern unsigned __int64 DAT_143880f90; // Attributes[2].SemanticIndex / Format
extern unsigned __int64 DAT_143880f98; // Attributes[3].Name
extern unsigned __int64 DAT_143880fa0; // Attributes[3].Attr
extern unsigned __int64 DAT_143880fa8; // Attributes[3].SemanticName
extern unsigned __int64 DAT_143880fb0; // Attributes[3].SemanticIndex / Format

void FUN_142b307c0()
{
    DAT_143880f18 = DAT_142f8a554;
    DAT_143880f78 = 0;
    DAT_143880f80 = 0;
    DAT_143880f88 = 0;
    DAT_143880f90 = 0;
    DAT_143880f98 = 0;
    DAT_143880fa0 = 0;
    DAT_143880fa8 = 0;
    DAT_143880fb0 = 0;
}
}   // namespace f4m_142b307c0

// @f4 0x142b30810
namespace f4m_142b30810 {
extern int DAT_142f95e7c;
extern int DAT_14387ff58;
extern void* DAT_14387ffb8;
extern void* DAT_14387ffc0;
extern void* DAT_14387ffc8;
extern void* DAT_14387ffd0;
extern void* DAT_14387ffd8;
extern void* DAT_14387ffe0;
extern void* DAT_14387ffe8;
extern void* DAT_14387fff0;

int FUN_142b30810()
{
    DAT_14387ff58 = DAT_142f95e7c;
    DAT_14387ffb8 = 0;
    DAT_14387ffc0 = 0;
    DAT_14387ffc8 = 0;
    DAT_14387ffd0 = 0;
    DAT_14387ffd8 = 0;
    DAT_14387ffe0 = 0;
    DAT_14387ffe8 = 0;
    DAT_14387fff0 = 0;
    return 0;
}
}   // namespace f4m_142b30810

// @f4 0x142b30860
namespace f4m_142b30860 {
extern int DAT_142f87964;
extern int DAT_14387e758;
extern void* DAT_14387e7b8;
extern void* DAT_14387e7c0;
extern void* DAT_14387e7c8;
extern void* DAT_14387e7d0;
extern void* DAT_14387e7d8;
extern void* DAT_14387e7e0;
extern void* DAT_14387e7e8;
extern void* DAT_14387e7f0;

int FUN_142b30860()
{
    DAT_14387e758 = DAT_142f87964;
    DAT_14387e7b8 = 0;
    DAT_14387e7c0 = 0;
    DAT_14387e7c8 = 0;
    DAT_14387e7d0 = 0;
    DAT_14387e7d8 = 0;
    DAT_14387e7e0 = 0;
    DAT_14387e7e8 = 0;
    DAT_14387e7f0 = 0;
    return 0;
}
}   // namespace f4m_142b30860

// @f4 0x142b308b0
namespace f4m_142b308b0 {
extern int DAT_142f880a4;
extern int DAT_14387e8d8;
extern void* DAT_14387e938;
extern void* DAT_14387e940;
extern void* DAT_14387e948;
extern void* DAT_14387e950;
extern void* DAT_14387e958;
extern void* DAT_14387e960;
extern void* DAT_14387e968;
extern void* DAT_14387e970;

int FUN_142b308b0()
{
    DAT_14387e8d8 = DAT_142f880a4;
    DAT_14387e938 = 0;
    DAT_14387e940 = 0;
    DAT_14387e948 = 0;
    DAT_14387e950 = 0;
    DAT_14387e958 = 0;
    DAT_14387e960 = 0;
    DAT_14387e968 = 0;
    DAT_14387e970 = 0;
    return 0;
}
}   // namespace f4m_142b308b0

// @f4 0x142b30900
namespace f4m_142b30900 {
extern int DAT_142f880a8;
extern int DAT_14387e998;
extern void* DAT_14387e9f8;
extern void* DAT_14387ea00;
extern void* DAT_14387ea08;
extern void* DAT_14387ea10;
extern void* DAT_14387ea18;
extern void* DAT_14387ea20;
extern void* DAT_14387ea28;
extern void* DAT_14387ea30;

int FUN_142b30900()
{
    DAT_14387e998 = DAT_142f880a8;
    DAT_14387e9f8 = 0;
    DAT_14387ea00 = 0;
    DAT_14387ea08 = 0;
    DAT_14387ea10 = 0;
    DAT_14387ea18 = 0;
    DAT_14387ea20 = 0;
    DAT_14387ea28 = 0;
    DAT_14387ea30 = 0;
    return 0;
}
}   // namespace f4m_142b30900

// @f4 0x142b30950
namespace f4m_142b30950 {
extern int DAT_142f8796c;
extern int DAT_14387e818;
extern void* DAT_14387e878;
extern void* DAT_14387e880;
extern void* DAT_14387e888;
extern void* DAT_14387e890;
extern void* DAT_14387e898;
extern void* DAT_14387e8a0;
extern void* DAT_14387e8a8;
extern void* DAT_14387e8b0;

int FUN_142b30950()
{
    DAT_14387e818 = DAT_142f8796c;
    DAT_14387e878 = 0;
    DAT_14387e880 = 0;
    DAT_14387e888 = 0;
    DAT_14387e890 = 0;
    DAT_14387e898 = 0;
    DAT_14387e8a0 = 0;
    DAT_14387e8a8 = 0;
    DAT_14387e8b0 = 0;
    return 0;
}
}   // namespace f4m_142b30950

// @f4 0x142b309a0
namespace f4m_142b309a0 {
extern int DAT_142f892b4;
extern int DAT_14387ed58;
extern void* DAT_14387edb8;
extern void* DAT_14387edc0;
extern void* DAT_14387edc8;
extern void* DAT_14387edd0;
extern void* DAT_14387edd8;
extern void* DAT_14387ede0;
extern void* DAT_14387ede8;
extern void* DAT_14387edf0;

int FUN_142b309a0()
{
    DAT_14387ed58 = DAT_142f892b4;
    DAT_14387edb8 = 0;
    DAT_14387edc0 = 0;
    DAT_14387edc8 = 0;
    DAT_14387edd0 = 0;
    DAT_14387edd8 = 0;
    DAT_14387ede0 = 0;
    DAT_14387ede8 = 0;
    DAT_14387edf0 = 0;
    return 0;
}
}   // namespace f4m_142b309a0

// @f4 0x142b309f0
namespace f4m_142b309f0 {
extern int DAT_142f892bc;
extern int DAT_14387ee18;
extern void* DAT_14387ee78;
extern void* DAT_14387ee80;
extern void* DAT_14387ee88;
extern void* DAT_14387ee90;
extern void* DAT_14387ee98;
extern void* DAT_14387eea0;
extern void* DAT_14387eea8;
extern void* DAT_14387eeb0;

int FUN_142b309f0()
{
    DAT_14387ee18 = DAT_142f892bc;
    DAT_14387ee78 = 0;
    DAT_14387ee80 = 0;
    DAT_14387ee88 = 0;
    DAT_14387ee90 = 0;
    DAT_14387ee98 = 0;
    DAT_14387eea0 = 0;
    DAT_14387eea8 = 0;
    DAT_14387eeb0 = 0;
    return 0;
}
}   // namespace f4m_142b309f0

// @f4 0x142b30a40
namespace f4m_142b30a40 {
extern int DAT_142f898f8;
extern int DAT_14387eed8;
extern void* DAT_14387ef58;
extern void* DAT_14387ef60;
extern void* DAT_14387ef68;
extern void* DAT_14387ef70;

int FUN_142b30a40()
{
    DAT_14387eed8 = DAT_142f898f8;
    DAT_14387ef58 = 0;
    DAT_14387ef60 = 0;
    DAT_14387ef68 = 0;
    DAT_14387ef70 = 0;
    return 0;
}
}   // namespace f4m_142b30a40

// @f4 0x142b30a70
namespace f4m_142b30a70 {
extern int DAT_142f8a0e4;
extern int DAT_14387ef98;
extern void* DAT_14387f018;
extern void* DAT_14387f020;
extern void* DAT_14387f028;
extern void* DAT_14387f030;

int FUN_142b30a70()
{
    DAT_14387ef98 = DAT_142f8a0e4;
    DAT_14387f018 = 0;
    DAT_14387f020 = 0;
    DAT_14387f028 = 0;
    DAT_14387f030 = 0;
    return 0;
}
}   // namespace f4m_142b30a70

// @f4 0x142b30aa0
namespace f4m_142b30aa0 {
extern int DAT_142f96af8;
extern int DAT_1438800d8;
extern void* DAT_143880158;
extern void* DAT_143880160;
extern void* DAT_143880168;
extern void* DAT_143880170;

int FUN_142b30aa0()
{
    DAT_1438800d8 = DAT_142f96af8;
    DAT_143880158 = 0;
    DAT_143880160 = 0;
    DAT_143880168 = 0;
    DAT_143880170 = 0;
    return 0;
}
}   // namespace f4m_142b30aa0

// @f4 0x142b30ad0
namespace f4m_142b30ad0 {
extern int DAT_142f96e5c;
extern int DAT_143880198;
extern void* DAT_143880218;
extern void* DAT_143880220;
extern void* DAT_143880228;
extern void* DAT_143880230;

int FUN_142b30ad0()
{
    DAT_143880198 = DAT_142f96e5c;
    DAT_143880218 = 0;
    DAT_143880220 = 0;
    DAT_143880228 = 0;
    DAT_143880230 = 0;
    return 0;
}
}   // namespace f4m_142b30ad0

// @f4 0x142b30b00
namespace f4m_142b30b00 {
extern int DAT_142f9667c;
extern int DAT_143880018;

void FUN_142b30b00()
{
	DAT_143880018 = DAT_142f9667c;
}
}   // namespace f4m_142b30b00

// @f4 0x142b30b10
namespace f4m_142b30b10 {
extern int DAT_142f88398;
extern int DAT_14387ea58;
extern void* DAT_14387ead8;
extern void* DAT_14387eae0;
extern void* DAT_14387eae8;
extern void* DAT_14387eaf0;

int FUN_142b30b10()
{
    DAT_14387ea58 = DAT_142f88398;
    DAT_14387ead8 = 0;
    DAT_14387eae0 = 0;
    DAT_14387eae8 = 0;
    DAT_14387eaf0 = 0;
    return 0;
}
}   // namespace f4m_142b30b10

// @f4 0x142b30b40
namespace f4m_142b30b40 {
extern int DAT_142f88ba4;
extern int DAT_14387ebd8;
extern void* DAT_14387ec58;
extern void* DAT_14387ec60;
extern void* DAT_14387ec68;
extern void* DAT_14387ec70;

int FUN_142b30b40()
{
    DAT_14387ebd8 = DAT_142f88ba4;
    DAT_14387ec58 = 0;
    DAT_14387ec60 = 0;
    DAT_14387ec68 = 0;
    DAT_14387ec70 = 0;
    return 0;
}
}   // namespace f4m_142b30b40

// @f4 0x142b30b70
namespace f4m_142b30b70 {
extern int DAT_142f88ba8;
extern int DAT_14387ec98;
extern void* DAT_14387ed18;
extern void* DAT_14387ed20;
extern void* DAT_14387ed28;
extern void* DAT_14387ed30;

int FUN_142b30b70()
{
    DAT_14387ec98 = DAT_142f88ba8;
    DAT_14387ed18 = 0;
    DAT_14387ed20 = 0;
    DAT_14387ed28 = 0;
    DAT_14387ed30 = 0;
    return 0;
}
}   // namespace f4m_142b30b70

// @f4 0x142b30ba0
namespace f4m_142b30ba0 {
extern int DAT_142f88928;
extern int DAT_14387eb18;
extern void* DAT_14387eb98;
extern void* DAT_14387eba0;
extern void* DAT_14387eba8;
extern void* DAT_14387ebb0;

int FUN_142b30ba0()
{
    DAT_14387eb18 = DAT_142f88928;
    DAT_14387eb98 = 0;
    DAT_14387eba0 = 0;
    DAT_14387eba8 = 0;
    DAT_14387ebb0 = 0;
    return 0;
}
}   // namespace f4m_142b30ba0

// @f4 0x142b30bd0
namespace f4m_142b30bd0 {
extern int DAT_142f87964;
extern int DAT_143880b58;
extern void* DAT_143880bb8;
extern void* DAT_143880bc0;
extern void* DAT_143880bc8;
extern void* DAT_143880bd0;
extern void* DAT_143880bd8;
extern void* DAT_143880be0;
extern void* DAT_143880be8;
extern void* DAT_143880bf0;

int FUN_142b30bd0()
{
    DAT_143880b58 = DAT_142f87964;
    DAT_143880bb8 = 0;
    DAT_143880bc0 = 0;
    DAT_143880bc8 = 0;
    DAT_143880bd0 = 0;
    DAT_143880bd8 = 0;
    DAT_143880be0 = 0;
    DAT_143880be8 = 0;
    DAT_143880bf0 = 0;
    return 0;
}
}   // namespace f4m_142b30bd0

// @f4 0x142b30c20
namespace f4m_142b30c20 {
extern int DAT_142f880a4;
extern int DAT_143880cd8;
extern void* DAT_143880d38;
extern void* DAT_143880d40;
extern void* DAT_143880d48;
extern void* DAT_143880d50;
extern void* DAT_143880d58;
extern void* DAT_143880d60;
extern void* DAT_143880d68;
extern void* DAT_143880d70;

int FUN_142b30c20()
{
    DAT_143880cd8 = DAT_142f880a4;
    DAT_143880d38 = 0;
    DAT_143880d40 = 0;
    DAT_143880d48 = 0;
    DAT_143880d50 = 0;
    DAT_143880d58 = 0;
    DAT_143880d60 = 0;
    DAT_143880d68 = 0;
    DAT_143880d70 = 0;
    return 0;
}
}   // namespace f4m_142b30c20

// @f4 0x142b30c70
namespace f4m_142b30c70 {
extern int DAT_142f880a8;
extern int DAT_143880d98;
extern void* DAT_143880df8;
extern void* DAT_143880e00;
extern void* DAT_143880e08;
extern void* DAT_143880e10;
extern void* DAT_143880e18;
extern void* DAT_143880e20;
extern void* DAT_143880e28;
extern void* DAT_143880e30;

int FUN_142b30c70()
{
    DAT_143880d98 = DAT_142f880a8;
    DAT_143880df8 = 0;
    DAT_143880e00 = 0;
    DAT_143880e08 = 0;
    DAT_143880e10 = 0;
    DAT_143880e18 = 0;
    DAT_143880e20 = 0;
    DAT_143880e28 = 0;
    DAT_143880e30 = 0;
    return 0;
}
}   // namespace f4m_142b30c70

// @f4 0x142b30cc0
namespace f4m_142b30cc0 {
extern int DAT_142f8796c;
extern int DAT_143880c18;
extern void* DAT_143880c78;
extern void* DAT_143880c80;
extern void* DAT_143880c88;
extern void* DAT_143880c90;
extern void* DAT_143880c98;
extern void* DAT_143880ca0;
extern void* DAT_143880ca8;
extern void* DAT_143880cb0;

int FUN_142b30cc0()
{
    DAT_143880c18 = DAT_142f8796c;
    DAT_143880c78 = 0;
    DAT_143880c80 = 0;
    DAT_143880c88 = 0;
    DAT_143880c90 = 0;
    DAT_143880c98 = 0;
    DAT_143880ca0 = 0;
    DAT_143880ca8 = 0;
    DAT_143880cb0 = 0;
    return 0;
}
}   // namespace f4m_142b30cc0

// @f4 0x142b30d10
namespace f4m_142b30d10 {
extern int DAT_142fa43d8;
extern int DAT_143881158;
extern void* DAT_1438811b8;
extern void* DAT_1438811c0;
extern void* DAT_1438811c8;
extern void* DAT_1438811d0;
extern void* DAT_1438811d8;
extern void* DAT_1438811e0;
extern void* DAT_1438811e8;
extern void* DAT_1438811f0;

int FUN_142b30d10()
{
    DAT_143881158 = DAT_142fa43d8;
    DAT_1438811b8 = 0;
    DAT_1438811c0 = 0;
    DAT_1438811c8 = 0;
    DAT_1438811d0 = 0;
    DAT_1438811d8 = 0;
    DAT_1438811e0 = 0;
    DAT_1438811e8 = 0;
    DAT_1438811f0 = 0;
    return 0;
}
}   // namespace f4m_142b30d10

// @f4 0x142b30d60
namespace f4m_142b30d60 {
extern int DAT_142fa51fc;
extern int DAT_143881218;
extern void* DAT_143881278;
extern void* DAT_143881280;
extern void* DAT_143881288;
extern void* DAT_143881290;
extern void* DAT_143881298;
extern void* DAT_1438812a0;
extern void* DAT_1438812a8;
extern void* DAT_1438812b0;

int FUN_142b30d60()
{
    DAT_143881218 = DAT_142fa51fc;
    DAT_143881278 = 0;
    DAT_143881280 = 0;
    DAT_143881288 = 0;
    DAT_143881290 = 0;
    DAT_143881298 = 0;
    DAT_1438812a0 = 0;
    DAT_1438812a8 = 0;
    DAT_1438812b0 = 0;
    return 0;
}
}   // namespace f4m_142b30d60

// @f4 0x142b30db0
namespace f4m_142b30db0 {
extern const uint32_t DAT_142f94124;
extern uint32_t DAT_14387fc58;
extern char DAT_14387fc98[0x60];

void FUN_142b30db0()
{
    DAT_14387fc58 = DAT_142f94124;
    memset(DAT_14387fc98, 0, 0x60);
}
}   // namespace f4m_142b30db0

// @f4 0x142b30dd0
namespace f4m_142b30dd0 {
extern const uint32_t DAT_142f83aac;
extern uint32_t DAT_14387de58;
extern char DAT_14387de98[0x60];

void FUN_142b30dd0()
{
    DAT_14387de58 = DAT_142f83aac;
    memset(DAT_14387de98, 0, 0x60);
}
}   // namespace f4m_142b30dd0

// @f4 0x142b30df0
namespace f4m_142b30df0 {
extern const uint32_t DAT_142f84d78;
extern uint32_t DAT_14387dfd8;
extern char DAT_14387e018[0x60];

void FUN_142b30df0()
{
    DAT_14387dfd8 = DAT_142f84d78;
    memset(DAT_14387e018, 0, 0x60);
}
}   // namespace f4m_142b30df0

// @f4 0x142b30e10
namespace f4m_142b30e10 {
extern int DAT_142f85008;
extern int DAT_14387e098;
extern void* DAT_14387e0f8;
extern void* DAT_14387e100;
extern void* DAT_14387e108;
extern void* DAT_14387e110;
extern void* DAT_14387e118;
extern void* DAT_14387e120;
extern void* DAT_14387e128;
extern void* DAT_14387e130;

int FUN_142b30e10()
{
    DAT_14387e098 = DAT_142f85008;
    DAT_14387e0f8 = 0;
    DAT_14387e100 = 0;
    DAT_14387e108 = 0;
    DAT_14387e110 = 0;
    DAT_14387e118 = 0;
    DAT_14387e120 = 0;
    DAT_14387e128 = 0;
    DAT_14387e130 = 0;
    return 0;
}
}   // namespace f4m_142b30e10

// @f4 0x142b30e60
namespace f4m_142b30e60 {
extern int DAT_142f84d74;
extern int DAT_14387df18;
extern void* DAT_14387df78;
extern void* DAT_14387df80;
extern void* DAT_14387df88;
extern void* DAT_14387df90;
extern void* DAT_14387df98;
extern void* DAT_14387dfa0;
extern void* DAT_14387dfa8;
extern void* DAT_14387dfb0;

int FUN_142b30e60()
{
    DAT_14387df18 = DAT_142f84d74;
    DAT_14387df78 = 0;
    DAT_14387df80 = 0;
    DAT_14387df88 = 0;
    DAT_14387df90 = 0;
    DAT_14387df98 = 0;
    DAT_14387dfa0 = 0;
    DAT_14387dfa8 = 0;
    DAT_14387dfb0 = 0;
    return 0;
}
}   // namespace f4m_142b30e60

// @f4 0x142b30eb0
namespace f4m_142b30eb0 {
extern int DAT_142f86b44;
extern int DAT_14387e458;
extern void* DAT_14387e4b8;
extern void* DAT_14387e4c0;
extern void* DAT_14387e4c8;
extern void* DAT_14387e4d0;
extern void* DAT_14387e4d8;
extern void* DAT_14387e4e0;
extern void* DAT_14387e4e8;
extern void* DAT_14387e4f0;

int FUN_142b30eb0()
{
    DAT_14387e458 = DAT_142f86b44;
    DAT_14387e4b8 = 0;
    DAT_14387e4c0 = 0;
    DAT_14387e4c8 = 0;
    DAT_14387e4d0 = 0;
    DAT_14387e4d8 = 0;
    DAT_14387e4e0 = 0;
    DAT_14387e4e8 = 0;
    DAT_14387e4f0 = 0;
    return 0;
}
}   // namespace f4m_142b30eb0

// @f4 0x142b30f00
namespace f4m_142b30f00 {
extern int DAT_142f86b4c;
extern int DAT_14387e518;
extern void* DAT_14387e578;
extern void* DAT_14387e580;
extern void* DAT_14387e588;
extern void* DAT_14387e590;
extern void* DAT_14387e598;
extern void* DAT_14387e5a0;
extern void* DAT_14387e5a8;
extern void* DAT_14387e5b0;

int FUN_142b30f00()
{
    DAT_14387e518 = DAT_142f86b4c;
    DAT_14387e578 = 0;
    DAT_14387e580 = 0;
    DAT_14387e588 = 0;
    DAT_14387e590 = 0;
    DAT_14387e598 = 0;
    DAT_14387e5a0 = 0;
    DAT_14387e5a8 = 0;
    DAT_14387e5b0 = 0;
    return 0;
}
}   // namespace f4m_142b30f00

// @f4 0x142b30f50
namespace f4m_142b30f50 {
extern int DAT_142f86e1c;
extern int DAT_14387e5d8;
extern void* DAT_14387e658;
extern void* DAT_14387e660;
extern void* DAT_14387e668;
extern void* DAT_14387e670;

int FUN_142b30f50()
{
    DAT_14387e5d8 = DAT_142f86e1c;
    DAT_14387e658 = 0;
    DAT_14387e660 = 0;
    DAT_14387e668 = 0;
    DAT_14387e670 = 0;
    return 0;
}
}   // namespace f4m_142b30f50

// @f4 0x142b30f80
namespace f4m_142b30f80 {
extern int DAT_142f8744c;
extern int DAT_14387e698;
extern void* DAT_14387e718;
extern void* DAT_14387e720;
extern void* DAT_14387e728;
extern void* DAT_14387e730;

int FUN_142b30f80()
{
    DAT_14387e698 = DAT_142f8744c;
    DAT_14387e718 = 0;
    DAT_14387e720 = 0;
    DAT_14387e728 = 0;
    DAT_14387e730 = 0;
    return 0;
}
}   // namespace f4m_142b30f80

// @f4 0x142b30fb0
namespace f4m_142b30fb0 {
// The module's shared state: one setting dword refreshed from the engine defaults, and
// eight runtime slots cleared to empty before first use.
extern unsigned int DAT_142f951ac;
extern unsigned int DAT_14387fdd8;
extern unsigned long long DAT_14387fe38;
extern unsigned long long DAT_14387fe40;
extern unsigned long long DAT_14387fe48;
extern unsigned long long DAT_14387fe50;
extern unsigned long long DAT_14387fe58;
extern unsigned long long DAT_14387fe60;
extern unsigned long long DAT_14387fe68;
extern unsigned long long DAT_14387fe70;

// One-time reset of the module state: the setting dword is refreshed from its default and
// the eight runtime slots are cleared.
void FUN_142b30fb0() {
    DAT_14387fdd8 = DAT_142f951ac;
    DAT_14387fe38 = 0;
    DAT_14387fe40 = 0;
    DAT_14387fe48 = 0;
    DAT_14387fe50 = 0;
    DAT_14387fe58 = 0;
    DAT_14387fe60 = 0;
    DAT_14387fe68 = 0;
    DAT_14387fe70 = 0;
}
}   // namespace f4m_142b30fb0

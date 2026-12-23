// src/f4staging/f4blk_1429d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429d37d0
namespace f4m_1429d37d0 {
extern float DAT_1459da328;
extern float DAT_142c494e8;
extern float DAT_1459da334;

void FUN_1429d37d0()
{
	DAT_1459da334 = DAT_142c494e8 * DAT_1459da328;
}
}   // namespace f4m_1429d37d0

// @f4 0x1429d37f0
namespace f4m_1429d37f0 {
extern float DAT_143711fb0;
extern float DAT_1459da328;

void FUN_1429d37f0()
{
    DAT_1459da328 = DAT_143711fb0;
}
}   // namespace f4m_1429d37f0

// @f4 0x1429d3810
namespace f4m_1429d3810 {
extern unsigned char DAT_1459da320[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d3810()
{
	FUN_1414a5bf0(DAT_1459da320, 0);
}
}   // namespace f4m_1429d3810

// @f4 0x1429d3820
namespace f4m_1429d3820 {
extern float DAT_14371338c;
extern float DAT_1459da33c;

float FUN_1429d3820()
{
    DAT_1459da33c = 1.0f / DAT_14371338c;
    return 1.0f / DAT_14371338c;
}
}   // namespace f4m_1429d3820

// @f4 0x1429d3840
namespace f4m_1429d3840 {
extern float DAT_1459da334;
extern float DAT_1459da338;

void FUN_1429d3840()
{
    DAT_1459da338 = DAT_1459da334;
}
}   // namespace f4m_1429d3840

// @f4 0x1429d3860
namespace f4m_1429d3860 {
extern float DAT_1459da328;
extern float DAT_1459da32c;

void FUN_1429d3860()
{
    DAT_1459da32c = DAT_1459da328;
}
}   // namespace f4m_1429d3860

// @f4 0x1429d3880
namespace f4m_1429d3880 {
extern float DAT_1459da328;
extern float DAT_1459da330;

void FUN_1429d3880()
{
    DAT_1459da330 = DAT_1459da328;
}
}   // namespace f4m_1429d3880

// @f4 0x1429d38a0
namespace f4m_1429d38a0 {
extern float DAT_1459da33c;
extern float DAT_1459da350;
extern float DAT_1459da354;
extern float DAT_1459da358;

void FUN_1429d38a0()
{
	DAT_1459da350 = DAT_1459da33c;
	DAT_1459da354 = DAT_1459da33c;
	DAT_1459da358 = DAT_1459da33c;
}
}   // namespace f4m_1429d38a0

// @f4 0x1429d38d0
namespace f4m_1429d38d0 {
extern float DAT_14371338c;
extern float DAT_1459da340;
extern float DAT_1459da344;
extern float DAT_1459da348;

void FUN_1429d38d0()
{
	DAT_1459da340 = DAT_14371338c;
	DAT_1459da344 = DAT_14371338c;
	DAT_1459da348 = DAT_14371338c;
}
}   // namespace f4m_1429d38d0

// @f4 0x1429d3900
namespace f4m_1429d3900 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6d240();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d3900() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6d240);
}
}   // namespace f4m_1429d3900

// @f4 0x1429d3930
namespace f4m_1429d3930 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429d3930()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429d3930

// @f4 0x1429d3940
namespace f4m_1429d3940 {
void FUN_142b6d2a0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d3940()
{
    FUN_142936bcc(FUN_142b6d2a0);
}
}   // namespace f4m_1429d3940

// @f4 0x1429d3950
namespace f4m_1429d3950 {
void FUN_142b6d2b0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d3950()
{
    FUN_142936bcc(FUN_142b6d2b0);
}
}   // namespace f4m_1429d3950

// @f4 0x1429d3960
namespace f4m_1429d3960 {
void FUN_142b6d2c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d3960()
{
    FUN_142936bcc(FUN_142b6d2c0);
}
}   // namespace f4m_1429d3960

// @f4 0x1429d3970
namespace f4m_1429d3970 {
extern float DAT_1459da368;
extern float DAT_142c494e8;
extern float DAT_1459da374;

void FUN_1429d3970()
{
	DAT_1459da374 = DAT_142c494e8 * DAT_1459da368;
}
}   // namespace f4m_1429d3970

// @f4 0x1429d3990
namespace f4m_1429d3990 {
extern float DAT_1437135bc;
extern float DAT_1459da368;

void FUN_1429d3990()
{
    DAT_1459da368 = DAT_1437135bc;
}
}   // namespace f4m_1429d3990

// @f4 0x1429d39b0
namespace f4m_1429d39b0 {
extern unsigned char DAT_1459da360[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d39b0()
{
	FUN_1414a5bf0(DAT_1459da360, 0);
}
}   // namespace f4m_1429d39b0

// @f4 0x1429d39c0
namespace f4m_1429d39c0 {
extern float DAT_1437135f0;
extern float DAT_1459da37c;

void FUN_1429d39c0()
{
    DAT_1459da37c = 1.0f / DAT_1437135f0;
}
}   // namespace f4m_1429d39c0

// @f4 0x1429d39e0
namespace f4m_1429d39e0 {
extern float DAT_1459da374;
extern float DAT_1459da378;

void FUN_1429d39e0()
{
    DAT_1459da378 = DAT_1459da374;
}
}   // namespace f4m_1429d39e0

// @f4 0x1429d3a00
namespace f4m_1429d3a00 {
extern float DAT_1459da368;
extern float DAT_1459da36c;

void FUN_1429d3a00()
{
    DAT_1459da36c = DAT_1459da368;
}
}   // namespace f4m_1429d3a00

// @f4 0x1429d3a20
namespace f4m_1429d3a20 {
extern float DAT_1459da368;
extern float DAT_1459da370;

void FUN_1429d3a20()
{
    DAT_1459da370 = DAT_1459da368;
}
}   // namespace f4m_1429d3a20

// @f4 0x1429d3a40
namespace f4m_1429d3a40 {
extern float DAT_1459da37c;
extern float DAT_1459da390;
extern float DAT_1459da394;
extern float DAT_1459da398;

void FUN_1429d3a40()
{
	DAT_1459da390 = DAT_1459da37c;
	DAT_1459da394 = DAT_1459da37c;
	DAT_1459da398 = DAT_1459da37c;
}
}   // namespace f4m_1429d3a40

// @f4 0x1429d3a70
namespace f4m_1429d3a70 {
extern float DAT_1437135f0;
extern float DAT_1459da380;
extern float DAT_1459da384;
extern float DAT_1459da388;

void FUN_1429d3a70()
{
	DAT_1459da380 = DAT_1437135f0;
	DAT_1459da384 = DAT_1437135f0;
	DAT_1459da388 = DAT_1437135f0;
}
}   // namespace f4m_1429d3a70

// @f4 0x1429d3aa0
namespace f4m_1429d3aa0 {
void FUN_142b6d2d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d3aa0()
{
    FUN_142936bcc(FUN_142b6d2d0);
}
}   // namespace f4m_1429d3aa0

// @f4 0x1429d3ab0
namespace f4m_1429d3ab0 {
extern void* DAT_143713820;
extern void* DAT_142cb4788[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6d2e0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d3ab0()
{
	FUN_140151bd0(0x7c, &DAT_143713820);
	DAT_143713820 = DAT_142cb4788;
	FUN_142936bcc(FUN_142b6d2e0);
}
}   // namespace f4m_1429d3ab0

// @f4 0x1429d3b10
namespace f4m_1429d3b10 {
extern float DAT_1459da3a0;
extern float DAT_142c494e8;
extern float DAT_1459da3ac;

void FUN_1429d3b10()
{
	DAT_1459da3ac = DAT_142c494e8 * DAT_1459da3a0;
}
}   // namespace f4m_1429d3b10

// @f4 0x1429d3b30
namespace f4m_1429d3b30 {
extern float DAT_1437138f8;
extern float DAT_1459da3a0;

void FUN_1429d3b30()
{
    DAT_1459da3a0 = DAT_1437138f8;
}
}   // namespace f4m_1429d3b30

// @f4 0x1429d3b50
namespace f4m_1429d3b50 {
extern unsigned char DAT_1459da3b8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d3b50()
{
	FUN_1414a5bf0(DAT_1459da3b8, 0);
}
}   // namespace f4m_1429d3b50

// @f4 0x1429d3b60
namespace f4m_1429d3b60 {
extern float DAT_1459da3ac;
extern float DAT_1459da3b0;

void FUN_1429d3b60()
{
    DAT_1459da3b0 = DAT_1459da3ac;
}
}   // namespace f4m_1429d3b60

// @f4 0x1429d3b80
namespace f4m_1429d3b80 {
extern float DAT_1459da3a0;
extern float DAT_1459da3a4;

void FUN_1429d3b80()
{
    DAT_1459da3a4 = DAT_1459da3a0;
}
}   // namespace f4m_1429d3b80

// @f4 0x1429d3ba0
namespace f4m_1429d3ba0 {
extern float DAT_1459da3a0;
extern float DAT_1459da3a8;

void FUN_1429d3ba0()
{
    DAT_1459da3a8 = DAT_1459da3a0;
}
}   // namespace f4m_1429d3ba0

// @f4 0x1429d3bc0
namespace f4m_1429d3bc0 {
extern void* DAT_143713930;
extern void* DAT_142cb4bb8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6d340();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d3bc0()
{
	FUN_140151bd0(0xf, &DAT_143713930);
	DAT_143713930 = DAT_142cb4bb8;
	FUN_142936bcc(FUN_142b6d340);
}
}   // namespace f4m_1429d3bc0

// @f4 0x1429d3bf0
namespace f4m_1429d3bf0 {
extern void* DAT_143713a80;
extern void* DAT_142cb5118[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6d370();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d3bf0()
{
	FUN_140151bd0(0x31, &DAT_143713a80);
	DAT_143713a80 = DAT_142cb5118;
	FUN_142936bcc(FUN_142b6d370);
}
}   // namespace f4m_1429d3bf0

// @f4 0x1429d3c20
namespace f4m_1429d3c20 {
extern unsigned char DAT_1459da3c0[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b6d3a0();

void FUN_1429d3c20()
{
    void* cur = DAT_1459da3c0;
    int cur2 = 0x12;
    do
    {
        FUN_141b10fd0(cur);
        FUN_141b10d00((uint8_t*)cur + 0x10);
        cur = (uint8_t*)cur + 0x18;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    FUN_142936bcc(FUN_142b6d3a0);
}
}   // namespace f4m_1429d3c20

// @f4 0x1429d3c70
namespace f4m_1429d3c70 {
void FUN_142b6d410();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d3c70()
{
    FUN_142936bcc(FUN_142b6d410);
}
}   // namespace f4m_1429d3c70

// @f4 0x1429d3c80
namespace f4m_1429d3c80 {
extern void* DAT_143713b58;
extern void* DAT_142cb5438[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6d420();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d3c80()
{
	FUN_140151bd0(4, &DAT_143713b58);
	DAT_143713b58 = DAT_142cb5438;
	FUN_142936bcc(FUN_142b6d420);
}
}   // namespace f4m_1429d3c80

// @f4 0x1429d3cc0
namespace f4m_1429d3cc0 {
extern unsigned char DAT_1459da588[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6d460();

void FUN_1429d3cc0()
{
    FUN_141b41d40(DAT_1459da588, "Loc");
    FUN_142936bcc(FUN_142b6d460);
}
}   // namespace f4m_1429d3cc0

// @f4 0x1429d3cf0
namespace f4m_1429d3cf0 {
void FUN_142b6d470();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d3cf0()
{
    FUN_142936bcc(FUN_142b6d470);
}
}   // namespace f4m_1429d3cf0

// @f4 0x1429d3d00
namespace f4m_1429d3d00 {
extern float DAT_1459da590;
extern float DAT_142c494e8;
extern float DAT_1459da59c;

void FUN_1429d3d00()
{
	DAT_1459da59c = DAT_142c494e8 * DAT_1459da590;
}
}   // namespace f4m_1429d3d00

// @f4 0x1429d3d20
namespace f4m_1429d3d20 {
extern float DAT_143713c78;
extern float DAT_1459da590;

void FUN_1429d3d20()
{
    DAT_1459da590 = DAT_143713c78;
}
}   // namespace f4m_1429d3d20

// @f4 0x1429d3d40
namespace f4m_1429d3d40 {
extern float DAT_1459da59c;
extern float DAT_1459da5a0;

void FUN_1429d3d40()
{
    DAT_1459da5a0 = DAT_1459da59c;
}
}   // namespace f4m_1429d3d40

// @f4 0x1429d3d60
namespace f4m_1429d3d60 {
extern float DAT_1459da590;
extern float DAT_1459da594;

void FUN_1429d3d60()
{
    DAT_1459da594 = DAT_1459da590;
}
}   // namespace f4m_1429d3d60

// @f4 0x1429d3d80
namespace f4m_1429d3d80 {
extern float DAT_1459da590;
extern float DAT_1459da598;

void FUN_1429d3d80()
{
    DAT_1459da598 = DAT_1459da590;
}
}   // namespace f4m_1429d3d80

// @f4 0x1429d3da0
namespace f4m_1429d3da0 {
extern void* DAT_143713ce8;
extern void* DAT_142cb5808[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6d480();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d3da0()
{
	FUN_140151bd0(0x83, &DAT_143713ce8);
	DAT_143713ce8 = DAT_142cb5808;
	FUN_142936bcc(FUN_142b6d480);
}
}   // namespace f4m_1429d3da0

// @f4 0x1429d3e50
namespace f4m_1429d3e50 {
extern float DAT_1459da5b8;
extern float DAT_142c494e8;
extern float DAT_1459da5c4;

void FUN_1429d3e50()
{
	DAT_1459da5c4 = DAT_142c494e8 * DAT_1459da5b8;
}
}   // namespace f4m_1429d3e50

// @f4 0x1429d3e70
namespace f4m_1429d3e70 {
extern float DAT_143713dd8;
extern float DAT_1459da5b8;

void FUN_1429d3e70()
{
    DAT_1459da5b8 = DAT_143713dd8;
}
}   // namespace f4m_1429d3e70

// @f4 0x1429d3e90
namespace f4m_1429d3e90 {
extern unsigned char DAT_1459da5b0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d3e90()
{
	FUN_1414a5bf0(DAT_1459da5b0, 0);
}
}   // namespace f4m_1429d3e90

// @f4 0x1429d3ea0
namespace f4m_1429d3ea0 {
extern unsigned char DAT_1459da5d0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6d550();

void FUN_1429d3ea0()
{
    FUN_1402d1b70(DAT_1459da5d0, "FutureRetroHolotapes_DO", 0x5e, "A list of holotapes that satisfy the future retro achievement.");
    FUN_142936bcc(FUN_142b6d550);
}
}   // namespace f4m_1429d3ea0

// @f4 0x1429d3ee0
namespace f4m_1429d3ee0 {
extern float DAT_143713e14;
extern float DAT_1459da5cc;

float FUN_1429d3ee0()
{
    DAT_1459da5cc = 1.0f / DAT_143713e14;
    return 1.0f / DAT_143713e14;
}
}   // namespace f4m_1429d3ee0

// @f4 0x1429d3f00
namespace f4m_1429d3f00 {
extern float DAT_1459da5c4;
extern float DAT_1459da5c8;

void FUN_1429d3f00()
{
    DAT_1459da5c8 = DAT_1459da5c4;
}
}   // namespace f4m_1429d3f00

// @f4 0x1429d3f20
namespace f4m_1429d3f20 {
extern float DAT_1459da5b8;
extern float DAT_1459da5bc;

void FUN_1429d3f20()
{
    DAT_1459da5bc = DAT_1459da5b8;
}
}   // namespace f4m_1429d3f20

// @f4 0x1429d3f40
namespace f4m_1429d3f40 {
extern float DAT_1459da5b8;
extern float DAT_1459da5c0;

void FUN_1429d3f40()
{
    DAT_1459da5c0 = DAT_1459da5b8;
}
}   // namespace f4m_1429d3f40

// @f4 0x1429d3f60
namespace f4m_1429d3f60 {
extern void* DAT_143713e18;
extern void* DAT_142cb5f68[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6d560();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d3f60()
{
	FUN_140151bd0(0x32, &DAT_143713e18);
	DAT_143713e18 = DAT_142cb5f68;
	FUN_142936bcc(FUN_142b6d560);
}
}   // namespace f4m_1429d3f60

// @f4 0x1429d3f90
namespace f4m_1429d3f90 {
extern float DAT_1459da5cc;
extern float DAT_1459da620;
extern float DAT_1459da624;
extern float DAT_1459da628;

void FUN_1429d3f90()
{
	DAT_1459da620 = DAT_1459da5cc;
	DAT_1459da624 = DAT_1459da5cc;
	DAT_1459da628 = DAT_1459da5cc;
}
}   // namespace f4m_1429d3f90

// @f4 0x1429d3fc0
namespace f4m_1429d3fc0 {
extern float DAT_143713e14;
extern float DAT_1459da610;
extern float DAT_1459da614;
extern float DAT_1459da618;

void FUN_1429d3fc0()
{
	DAT_1459da610 = DAT_143713e14;
	DAT_1459da614 = DAT_143713e14;
	DAT_1459da618 = DAT_143713e14;
}
}   // namespace f4m_1429d3fc0

// @f4 0x1429d3ff0
namespace f4m_1429d3ff0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6d590();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d3ff0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6d590);
}
}   // namespace f4m_1429d3ff0
